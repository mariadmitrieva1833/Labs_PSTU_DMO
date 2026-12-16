#include <iostream>
#include <windows.h>
using namespace std;

struct Node
{
    int key;
    Node* next = nullptr;
};

struct list
{
    Node* head = nullptr;
    int size = 0;
};

void pushfront(list& a, int value)//добавление в начало
{
    Node* newNode = new Node{value};
    if (a.head!=nullptr)
    {
        newNode->next = a.head;
        a.head = newNode;
        a.size++;
        return;
    }
    a.head = newNode;
    a.size++;
    return;
}
void pushback(list& a, int value)//добавление в конец
{
    Node* newNode = new Node{value};
    if (a.head!=nullptr)
    {
        a.size++;
        Node* cur = a.head;
        while(cur->next != nullptr)
        {
        cur = cur->next;
        }
        cur->next=newNode;
        return;
    }
    a.head = newNode;
    a.size++;
    return;
}

list createlist(int size)
{
    list a;
    a.size = 0;
    int value;
    for(int i = 1; i <= size; i++)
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
    while(p<i-1)
    {
        cur = cur->next;
        p++;
    }
    newNode->next = cur->next;
    cur->next = newNode;
    return;
}
void Before(int target, list& a, int value)
{
    Node* newNode = new Node{value};
    a.size++;
    Node* cur = a.head;
    Node* prev = nullptr;
    if (cur->key!=target)
    {
        while(cur->key != target)
        {
            prev = cur;
            cur = cur->next;
        }
        newNode->next = cur;
        prev->next = newNode;
    }
    else
    {
        newNode->next = a.head;
        a.head = newNode;
    }
    return;
}
void After(int target, list& a, int value)
{
    Node* newNode = new Node{value};
    a.size++;
    Node* cur = a.head;
    while(cur->key != target)
    {
        cur = cur->next;
    }
    newNode->next = cur->next;
    cur->next = newNode;
    return;
}

void AddMultipleByIndex(int i, list& a,int s)//добавление нескольких по индексу
{
    Node* cur = a.head;
    int p = 0;
    while(p<i-1)
    {
        cur = cur->next;
        p++;
    }
    for (s;s>0;s--)
    {
        int value;
        cin>>value;
        Node* newNode = new Node{value};
        newNode->next = cur->next;
        cur->next = newNode;
        cur = cur->next;
        a.size++;
    }
    
    return;
}
void DeleteMultipleByIndex(int i, list& a,int s)//удаление нескольких по индексу
{
    Node* cur = a.head;
    int p = 0;
    while(p<i-1)
    {
        cur = cur->next;
        p++;
    }
    for (s;s>0;s--)
    {
        Node* del = cur->next;
        cur->next = del->next;
        delete del;
        a.size--;
    }
    return;
}
void print(list& a)
{
    if (a.head == nullptr)
    {
        cout << "Cписок пуст." << endl;
        return;
    }

    Node* cur = a.head;
    while (cur!= nullptr)
    {
        cout << cur->key << " ";
        cur=cur->next;
    }
}


void doublelist(list&a)
{
    int first = a.size;
    Node* cur = a.head;
    for (int i = 0; i<first;i++)
    {
        pushback(a,cur->key);
        cur = cur->next;
    }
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

    ByIndex(2, a, 25); // добавление по индексу 2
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
    AddMultipleByIndex(2, a, 3); // i=2 (индекс), s=3 (сколько добавить)
    cout << "После добавления 3 элементов: ";
    print(a);
    cout << endl;

    DeleteMultipleByIndex(2, a, 3); 
    cout << "После удаления 3 элементов с индекса 2: ";
    print(a);
    cout << endl << endl;

    cout << "=== 6. УДВОЕНИЕ СПИСКА ===" << endl;
    doublelist(a);
    cout << "Удвоенный список: ";
    print(a);
    cout << endl;

    return 0;
}
