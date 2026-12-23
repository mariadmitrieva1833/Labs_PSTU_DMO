#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
using namespace std;

struct VideoCassette 
{
    char title[60]; // название фильма
    char director[50]; // режиссер
    int duration; // продолжительность 
    double price; // цена
};

// ввод записи
VideoCassette inputCassette() 
{
    VideoCassette vc;
    cin.ignore();
    cout << "Введите название фильма: ";
    cin.getline(vc.title, 60);
    cout << "Введите режиссера: ";
    cin.getline(vc.director, 50);
    cout << "Введите продолжительность (мин): ";
    cin >> vc.duration;
    cout << "Введите цену: ";
    cin >> vc.price;
    return vc;
}

void createFile(const char* filename, int n) 
{
    FILE* f = fopen(filename, "wb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии файла для записи");
        exit(1);
    }
    for (int i = 0; i < n; i++) 
    {
        cout << "\n--- Запись №" << i + 1 << " ---\n";
        VideoCassette vc = inputCassette();
        if (fwrite(&vc, sizeof(VideoCassette), 1, f) != 1) 
        {
            perror("Ошибка при записи в файл");
            fclose(f);
            exit(2);
        }
    }
    fclose(f);
}


void printFile(const char* filename) 
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии файла для чтения");
        exit(3);
    }
    VideoCassette vc;
    int i = 1;
    cout << "\nСодержимое файла:\n";
    cout << "-------------------------------------------------------------------------------------\n";
    cout << "№ | Название фильма | Режиссер | Длит. | Цена\n";
    cout << "-------------------------------------------------------------------------------------\n";

    while (fread(&vc, sizeof(VideoCassette), 1, f) == 1) 
    {
        printf("%-2d | %-29s | %-18s | %-5d | %.2f\n",
        i++, vc.title, vc.director, vc.duration, vc.price);
    }

    if (ferror(f)) 
    {
        perror("Ошибка при чтении файла");
    }
    cout << "-------------------------------------------------------------------------------------\n";
    fclose(f);
}

void deleteByPrice(const char* filename, double maxPrice) 
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии исходного файла");
        exit(4);
    }
    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL) 
    {
        perror("Ошибка при создании временного файла");
        fclose(f);
        exit(5);
    }

    VideoCassette vc;
    int deletedCount = 0;
    while (fread(&vc, sizeof(VideoCassette), 1, f) == 1) 
    {

        if (vc.price > maxPrice) 
        {
            deletedCount++;
            continue;
        }
        if (fwrite(&vc, sizeof(VideoCassette), 1, temp) != 1) 
        {
            perror("Ошибка записи во временный файл");
            fclose(f);
            fclose(temp);
            exit(6);
        }
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.dat", filename);
    cout << "\nУдалено элементов с ценой выше " << maxPrice << ": " << deletedCount << "\n";
}


void addThreeToEnd(const char* filename) 
{
    FILE* f = fopen(filename, "ab"); 
    if (f == NULL) 
    {
        perror("Ошибка при открытии файла для добавления");
        exit(7);
    }

    cout << "\nВведите данные для 3 новых видеокассет (в конец файла):\n";
    for (int i = 0; i < 3; i++) 
    {
        cout << "\n--- Новая кассета №" << i + 1 << " ---\n";
        VideoCassette vc = inputCassette();
        if (fwrite(&vc, sizeof(VideoCassette), 1, f) != 1) 
        {
            perror("Ошибка записи в файл");
            fclose(f);
            exit(8);
        }
    }

    fclose(f);
    cout << "\nТри элемента успешно добавлены в конец файла.\n";
}
int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(CP_UTF8);
    const char* filename = "cassettes.dat";
    int n;

    cout << "Введите начальное количество видеокассет (не менее 5): ";
    cin >> n;

    createFile(filename, n);
    printFile(filename);

    double maxPrice;
    cout << "\nВведите максимальную цену (элементы с ценой выше будут удалены): ";
    cin >> maxPrice;
    deleteByPrice(filename, maxPrice);
    printFile(filename);

    addThreeToEnd(filename);
    printFile(filename);

    return 0;
}
