#include <iostream>
#include <stdio.h>
#include <clocale>
#include <cstring>
using namespace std;

int main() {
    setlocale(LC_ALL, ".UTF-8");

    FILE *F1, *F2;
    char buf[255];
    F1 = fopen("F1.txt", "w");
    if (F1 == NULL) {
        cout << "Ошибка создания файла F1!";
        return 1;
    }
    fputs("Андрей изучает программирование\n", F1);
    fputs("Иван любит математику\n", F1);
    fputs("Анна учится в университете\n", F1);
    fputs("Петр занимается спортом\n", F1);
    fputs("Александр читает книги\n", F1);
    fputs("Мария изучает информатику\n", F1);
    fputs("Олег пишет программы\n", F1);
    fputs("Артем играет в футбол\n", F1);
    fputs("Дмитрий работает за компьютером\n", F1);
    fputs("Елена изучает английский язык\n", F1);
    fclose(F1);

    F1 = fopen("F1.txt", "r");
    F2 = fopen("F2.txt", "w");

    if (F1 == NULL || F2 == NULL) {
        cout << "Ошибка открытия файлов!";
        return 1;
    }

    while (fgets(buf, 255, F1) != NULL) {
        if (strncmp(buf, "А", 2) != 0) {
            fputs(buf, F2);
        }
    }
    fclose(F1);
    fclose(F2);

    F2 = fopen("F2.txt", "r");
    if (F2 == NULL) {
        cout << "Ошибка открытия F2!";
        return 1;
    }

    if (fscanf(F2, "%254s", buf) == 1) {
        cout << "Первое слово файла F2: " << buf << endl;
        cout << "Количество символов в первом слове: "
             << strlen(buf) << endl;
    }
    else {
        cout << "Файл F2 пуст!";
    }
    fclose(F2);
    cout << "\nФайлы успешно созданы!";
    return 0;
}