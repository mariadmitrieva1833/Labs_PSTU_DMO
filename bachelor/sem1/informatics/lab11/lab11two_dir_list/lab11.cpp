#include <iostream>
#include <windows.h>
using namespace std;

struct Node
{
    int key;
    Node* next = nullptr;
    Node* prev = nullptr;
};

struct list
{
    Node* head = nullptr;
    Node* tail = nullptr;   
    int size = 0;
};

void pushfront(list& a, int value)//добавление в начало
{
    Node* newNode = new Node{value};
    if (a.head != nullptr)
    {
        newNode->next = a.head;
        a.head->prev = newNode;
        a.head = newNode;
        a.size++;
        return;
    }
    a.head = a.tail = newNode;
    a.size++;
}

void pushback(list& a, int value)//добавление в конец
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
    int value;
    for (int i = 1; i <= size; i++)
    {
        cin >> value;
        pushback(a, value);
    }
    return a;
}

void ByIndex(int i, list& a, int value)//добавление по индексу
{
    Node* newNode = new Node{value};
    a.size++;
    Node* cur = a.head;
    int p = 0;
    while (p < i - 1) { cur = cur->next; p++; }

    newNode->next = cur->next;
    newNode->prev = cur;
    if (cur->next != nullptr)
        cur->next->prev = newNode;
    else
        a.tail = newNode;     
    cur->next = newNode;
}

void Before(int target, list& a, int value)
{
    Node* newNode = new Node{value};
    a.size++;
    Node* cur = a.head;
    while (cur->key != target) cur = cur->next;

    if (cur == a.head)
    {
        newNode->next = a.head;
        a.head->prev = newNode;
        a.head = newNode;
    }
    else
    {
        newNode->next = cur;
        newNode->prev = cur->prev;
        cur->prev->next = newNode;
        cur->prev = newNode;
    }
}

void After(int target, list& a, int value)
{
    Node* newNode = new Node{value};
    a.size++;
    Node* cur = a.head;
    while (cur->key != target) cur = cur->next;

    newNode->next = cur->next;
    newNode->prev = cur;
    if (cur->next != nullptr)
        cur->next->prev = newNode;
    else
        a.tail = newNode;      
    cur->next = newNode;
}

void AddMultipleByIndex(int i, list& a, int s)
{
    Node* cur = a.head;
    int p = 0;
    while (p < i - 1) { cur = cur->next; p++; }

    for (s; s > 0; s--)
    {
        int value;
        cin >> value;
        Node* newNode = new Node{value};
        newNode->next = cur->next;
        newNode->prev = cur;
        if (cur->next != nullptr)
            cur->next->prev = newNode;
        else
            a.tail = newNode;   // дошли до конца — обновляем хвостик
        cur->next = newNode;
        cur = cur->next;
        a.size++;
    }
}

void DeleteMultipleByIndex(int i, list& a, int s)
{
    Node* cur = a.head;
    int p = 0;
    while (p < i - 1) { cur = cur->next; p++; }

    for (s; s > 0; s--)
    {
        Node* del = cur->next;
        cur->next = del->next;
        if (del->next != nullptr)
            del->next->prev = cur;
        else
            a.tail = cur;     
        delete del;
        a.size--;
    }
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
}

void sort(list& a)
{
    Node*cur = a.head;
    Node*sorted = nullptr;
    while (cur!=nullptr)
    {
        Node*next = cur->next;
        if(sorted == nullptr || cur->key>=sorted->key)
        {
            cur->next=sorted;
            sorted = cur;
        }
        else
        {
            Node* target = sorted;
            while (target->next != nullptr && target->next->key < cur->key)
            {
                target->prev=target;
                target = target->next;
            }
            cur->next = target->next;
            target->next = cur;
            target->prev->next=target;
            print(a);
        }
    }
}

void deletelist(list&a)
{
    Node*cur = a.head;
    while (cur!=nullptr)
    {
        Node*temp = cur;
        cur=cur->next;
        delete temp;
        a.size--;
    }
    a.head = nullptr;
}


int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    cout << "=== 1. СОЗДАНИЕ СПИСКА ===" << endl;
    list a = createlist(3);
    cout << "Исходный список: ";
    print(a);
    cout << endl << endl;

    cout << "=== 2. ДОБАВЛЕНИЕ В НАЧАЛО, КОНЕЦ И ПО ИНДЕКСУ ===" << endl;
    pushfront(a, 10);
    cout << "После pushfront(10): ";
    print(a);
    cout << endl;

    pushback(a, 50);
    cout << "После pushback(50): ";
    print(a);
    cout << endl;

    ByIndex(2, a, 25); 
    cout << "После ByIndex(2, 25): ";
    print(a);
    cout << endl << endl;

    cout << "=== 3. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЭЛЕМЕНТА ===" << endl;
    Before(30, a, 28);
    cout << "После Before(30, 28): ";
    print(a);
    cout << endl;

    After(30, a, 35);
    cout << "После After(30, 35): ";
    print(a);
    cout << endl << endl;

    cout << "=== 4. ДОБАВЛЕНИЕ И УДАЛЕНИЕ K ЭЛЕМЕНТОВ ПО ИНДЕКСУ ===" << endl;
    cout << "Введите 3 числа для добавления с индекса 2 (например: 101 102 103): ";
    AddMultipleByIndex(2, a, 3); 
    cout << "После добавления 3 элементов: ";
    print(a);
    cout << endl;

    DeleteMultipleByIndex(2, a, 3);
    cout << "После удаления 3 элементов с индекса 2: ";
    print(a);
    cout << endl << endl;

    cout << "=== 6. CОРТИРОВКА СПИСКА ===" << endl;
    sort(a);
    print(a);

    cout << "=== 6. УДАЛЕНИЕ СПИСКА ===" << endl;
    deletelist(a);
    print(a);
    cout << endl;

    return 0;
}
