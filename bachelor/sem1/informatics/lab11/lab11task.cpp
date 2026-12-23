#include <iostream>
#include <windows.h>
using namespace std;

struct Node
{
    char key;
    Node* next = nullptr;
    Node* prev = nullptr;
};

struct list
{
    Node* head = nullptr;
    Node* tail = nullptr;   
    int size = 0;
};

void pushback(list& a, char value)
{
    Node* newNode = new Node{value};
    if (a.tail != nullptr)
    {
        a.tail->next = newNode;
        newNode->prev = a.tail;
        a.tail = newNode;
        a.size++;
        return;
    }
    a.head = a.tail = newNode;
    a.size++;
}

list createlist(int size)
{
    list a;
    char value; 
    for (int i = 1; i <= size; i++)
    {
        cin >> value;
        pushback(a, value);
    }
    return a;
}

void AddByIndex(int i, list& a, char value)
{
    if (i < 0 || i > a.size)
    {
        cout << "Ошибка: неверный индекс!" << endl;
        return;
    }

    Node* newNode = new Node{value};

    if (i == 0)
    {
        newNode->next = a.head;
        if (a.head != nullptr)
            a.head->prev = newNode;
        else
            a.tail = newNode;
        a.head = newNode;
        a.size++;
        return;
    }
    Node* cur = a.head;
    int p = 0;
    while (p < i - 1)
    {
        cur = cur->next;
        p++;
    }

    newNode->next = cur->next;
    newNode->prev = cur;

    if (cur->next != nullptr)
        cur->next->prev = newNode;
    else
        a.tail = newNode;

    cur->next = newNode;
    a.size++;
}

void DelByindex(int i, list& a)
{
    if (a.head == nullptr || i < 0 || i >= a.size)
    {
        cout << "Ошибка: неверный индекс!" << endl;
        return;
    }

    Node* del = nullptr;

    if (i == 0)
    {
        del = a.head;
        a.head = a.head->next;
        if (a.head != nullptr)
            a.head->prev = nullptr;
        else
            a.tail = nullptr;
    }
    else
    {
        Node* cur = a.head;
        int p = 0;
        while (p < i - 1)
        {
            cur = cur->next;
            p++;
        }

        del = cur->next;
        cur->next = del->next;

        if (del->next != nullptr)
            del->next->prev = cur;
        else
            a.tail = cur;
    }

    delete del;
    a.size--;
}

void print(list& a)
{
    if (a.head == nullptr)
    {
        cout << "Список пуст." << endl;
        return;
    }
    Node* cur = a.head;
    while (cur != nullptr)
    {
        cout << cur->key << " ";
        cur = cur->next;
    }
    cout << endl;
}

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    list a = createlist(3);
    cout << "Исходный список: ";
    print(a);

    cout << "Введите индекс для добавления (от 0 до " << a.size << "): ";
    int i;
    cin >> i;
    cout << "Введите значение: ";
    char j;
    cin >> j;

    AddByIndex(i, a, j);
    cout << "После добавления: ";
    print(a);

    cout << "Введите индекс для удаления (от 0 до " << a.size - 1 << "): ";
    int q;
    cin >> q;

    DelByindex(q, a);
    cout << "После удаления: ";
    print(a);

    return 0;
}
