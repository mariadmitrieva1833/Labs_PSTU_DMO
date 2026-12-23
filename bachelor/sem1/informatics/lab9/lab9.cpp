#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>
#include <cstring>
#include <climits>
using namespace std;

const int MAXLINE = 256;

bool createFileF1(const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << filename << " для записи!" << endl;
        return false;
    }
    const char* lines[10] = {
        "Язык программирования создан Деннисом Ритчи лабораториях Белла.\n",
        "Строковый ввод-вывод осуществляется помощью стандартных функций.\n",
        "Функция fgets считывает строку текста файла.\n",
        "Функция fputs записывает строку символов в выходной поток.\n",
        "Работа текстовыми файлами требует обязательного закрытия потока.\n",
        "Каждый файл операционной системе имеет свой дескриптор.\n",
        "Буферизация ускоряет операции обмена данными внешними носителями.\n",
        "Алгоритм подсчитывает количество слов каждой прочитанной строке.\n",
        "Результирующий файл попадают только строки чётным числом слов.\n",
        "Проверка работы программы выполнена тестовом наборе десяти строк.\n"
    };

    for (int i = 0; i < 10; i++)
    {
        fputs(lines[i], f);
    }

    fclose(f);
    return true;
}

void printFile(const char* filename, const char* title)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << filename << " для чтения!" << endl;
        return;
    }

    cout << "=== " << title << " (" << filename << ") ===" << endl;
    char buf[MAXLINE];
    int lineNum = 1;

    while (fgets(buf, MAXLINE, f) != NULL)
    {
        cout << lineNum << ": " << buf;
        if (buf[strlen(buf) - 1] != '\n')
        {
            cout << endl;
        }
        lineNum++;
    }
    cout << endl;
    fclose(f);
}

int findShortestWordLine(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << filename << "!" << endl;
        return -1;
    }

    char buf[MAXLINE];
    int lineNum = 1;
    int minWordLen = INT_MAX;
    int shortestLine = -1;

    while (fgets(buf, MAXLINE, f) != NULL)
    {
        int wordLen = 0;
        bool inWord = false;

        for (int i = 0; buf[i] != '\0'; i++)
        {
            unsigned char ch = (unsigned char)buf[i];
            if (ch == ' '|| ch == '\t'|| ch == '\n' || ch == '\r')
            {
                if (inWord)
                {
                    if (wordLen < minWordLen)
                    {
                        minWordLen = wordLen;
                        shortestLine = lineNum;
                    }
                    wordLen = 0;
                    inWord = false;
                }
            }
            else
            {
                inWord = true;
                wordLen++;
            }
        }
        if (inWord)
        {
            if (wordLen < minWordLen)
            {
                minWordLen = wordLen;
                shortestLine = lineNum;
            }
        }
        lineNum++;
    }

    fclose(f);
    return shortestLine;
}

bool copyExceptLine(const char* fileIn, const char* fileOut, int excludeLine)
{
    FILE* in = fopen(fileIn, "r");
    if (in == NULL)
    {
        cout << "Ошибка при открытии входного файла " << fileIn << "!" << endl;
        return false;
    }

    FILE* out = fopen(fileOut, "w");
    if (out == NULL)
    {
        cout << "Ошибка при открытии выходного файла " << fileOut << "!" << endl;
        fclose(in);
        return false;
    }

    char buf[MAXLINE];
    int lineNum = 1;
    while (fgets(buf, MAXLINE, in) != NULL)
    {
        if (lineNum != excludeLine)
        {
            fputs(buf, out);
        }
        lineNum++;
    }

    fclose(in);
    fclose(out);
    return true;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";

    if (!createFileF1(file1)) return 1;

    printFile(file1, "Содержимое исходного файла F1");

    int shortestLine = findShortestWordLine(file1);
    if (shortestLine == -1)
    {
        cout << "Не удалось определить строку с самым коротким словом." << endl;
        return 1;
    }

    if (!copyExceptLine(file1, file2, shortestLine)) return 1;

    printFile(file2, "Содержимое результирующего файла F2");

    cout << "Номер строки с самым коротким словом (исключена из F2): " << shortestLine << endl;

    return 0;
}
