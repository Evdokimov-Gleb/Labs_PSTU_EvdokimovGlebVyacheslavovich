#include <stdio.h>
#include <iostream>
#include <clocale>
using namespace std;

struct student {
    char surname[30];
    char name[30];
    char patronymic[30];
    char address[100];
    char group[20];
    int rating;
};
bool findStudent(student s, int rating) {
    return s.rating < rating;
}
int main() {
    FILE* f;
    FILE* temp;
    setlocale(LC_ALL, ".UTF-8");
    f = fopen("main.dat", "wb");
    if (f == NULL) {
        cout << "Ошибка открытия файла!";
        return 1;
    }
    cout << "Сколько студентов: ";
    int n;
    cin >> n;
    for (int i = 0; i < n; ++i) {
        student s;
        cout << "\nВведите информацию о студенте номер " << i + 1;
        cout << "\nФамилия: ";
        cin >> s.surname;
        cout << "Имя: ";
        cin >> s.name;
        cout << "Отчество: ";
        cin >> s.patronymic;
        cout << "Домашний адрес: ";
        cin.ignore(1000, '\n');
        cin.getline(s.address, 100);
        cout << "Группа: ";
        cin >> s.group;
        cout << "Рейтинг: ";
        cin >> s.rating;
        if (fwrite(&s, sizeof(student), 1, f) != 1) {
            cout << "Ошибка записи!";
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    student s;
    int rating;
    cout << "\nУдалить студентов с рейтингом меньше: ";
    cin >> rating;
    f = fopen("main.dat", "rb");
    temp = fopen("temp.dat", "wb");
    if (f == NULL || temp == NULL) {
        cout << "Ошибка открытия файла!";
        if (f != NULL) fclose(f);
        if (temp != NULL) fclose(temp);
        return 1;
    }
    int deleted = 0;
    while (fread(&s, sizeof(student), 1, f) == 1) {
        if (findStudent(s, rating)) {
            ++deleted;
            continue;
        }
        if (fwrite(&s, sizeof(student), 1, temp) != 1) {
            cout << "Ошибка записи!";
            fclose(f);
            fclose(temp);
            return 1;
        }
    }
    if (ferror(f)) {
        cout << "Ошибка чтения файла!";
        fclose(f);
        fclose(temp);
        return 1;
    }
    fclose(f);
    fclose(temp);
    if (deleted > 0) {
        remove("main.dat");
        rename("temp.dat", "main.dat");
    }
    else {
        remove("temp.dat");
    }
    cout << "Удалено студентов: " << deleted << endl;
    f = fopen("main.dat", "rb");
    if (f == NULL) {
        cout << "Ошибка открытия файла!";
        return 1;
    }
    int i = 1;
    cout << "\n\tИнформация после удаления:\n";
    while (fread(&s, sizeof(student), 1, f) == 1) {
        cout << "\nСтудент номер " << i++;
        cout << "\nФамилия: " << s.surname;
        cout << "\nИмя: " << s.name;
        cout << "\nОтчество: " << s.patronymic;
        cout << "\nДомашний адрес: " << s.address;
        cout << "\nГруппа: " << s.group;
        cout << "\nРейтинг: " << s.rating << endl;
    }
    if (ferror(f)) {
        cout << "Ошибка чтения файла!";
        fclose(f);
        return 1;
    }
    fclose(f);
    f = fopen("main.dat", "ab");
    if (f == NULL) {
        cout << "Ошибка открытия файла!";
        return 1;
    }
    cout << "\nВведите информацию о новом студенте:\n";
    cout << "Фамилия: ";
    cin >> s.surname;
    cout << "Имя: ";
    cin >> s.name;
    cout << "Отчество: ";
    cin >> s.patronymic;
    cout << "Домашний адрес: ";
    cin.ignore(1000, '\n');
    cin.getline(s.address, 100);
    cout << "Группа: ";
    cin >> s.group;
    cout << "Рейтинг: ";
    cin >> s.rating;
    if (fwrite(&s, sizeof(student), 1, f) != 1) {
        cout << "Ошибка добавления студента!";
        fclose(f);
        return 1;
    }
    fclose(f);
    cout << "\nСтудент успешно добавлен!\n";
    return 0;
}