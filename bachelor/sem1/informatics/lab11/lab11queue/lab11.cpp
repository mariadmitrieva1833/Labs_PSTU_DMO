#include <iostream>
using namespace std;

struct Node
{
    int key;
    Node* next = nullptr;
};

struct queue
{
    Node* head = nullptr;
    int size = 0;
};

void push(queue& a, int value)//добавление в конец очереди
{
    Node* newNode = new Node{value};
    if (a.head != nullptr)
    {
        a.size++;
        Node* cur = a.head;
        while (cur->next != nullptr)
        {
            cur = cur->next;
        }
        cur->next = newNode;
        return;
    }
    a.head = newNode;
    a.size++;
    return;
}

void pop(queue& a)//удаление из начала очереди
{
    if (a.head == nullptr) return;
    Node* del = a.head;
    a.head = a.head->next;
    delete del;
    a.size--;
    return;
}

int front(queue& a)//просмотр первого элемента
{
    return a.head->key;
}

void rotate(queue& a, int k)//прокрутка очереди
{
    for (int i = 0; i < k; i++)
    {
        int value = front(a);
        pop(a);
        push(a, value);
    }
    return;
}

queue createqueue(int size)
{
    queue a;
    a.size = 0;
    int value;
    for (int i = 1; i <= size; i++)
    {
        cin >> value;
        push(a, value);
    }
    return a;
}

void add(int position, queue& a, int value)
{
    if (position == -1)//в начало
    {
        push(a, value);
        rotate(a, a.size - 1);
        return;
    }
    if (position == -2 || position >= a.size)//в конец
    {
        push(a, value);
        return;
    }
    int oldSize = a.size;
    rotate(a, position);
    push(a, value);
    rotate(a, oldSize - position);
    return;
}

void Around(int target, queue& a, int value, bool before)
{
    int n = a.size;
    int pos = -1;
    for (int i = 0; i < n; i++)
    {
        int cur = front(a);
        pop(a);
        if (pos == -1 && cur == target) pos = i;
        push(a, cur);
    }
    if (pos == -1)
    {
        cout << "Элемент " << target << " не найден!" << endl;
        return;
    }
    if (before) add(pos, a, value);
    else add(pos + 1, a, value);
    return;
}

void MultipleByIndex(int i, queue& a, int s, bool isAdd)
{
    if (isAdd)
    {
        int oldSize = a.size;
        rotate(a, i);
        for (s; s > 0; s--)
        {
            int value;
            cin >> value;
            push(a, value);
        }
        rotate(a, oldSize - i);
        return;
    }
    int oldSize = a.size;
    if (s > oldSize - i) s = oldSize - i;
    rotate(a, i);
    for (s; s > 0; s--)
    {
        pop(a);
    }
    rotate(a, oldSize - i - s);
    return;
}

void print(queue& a)
{
    if (a.head == nullptr)
    {
        cout << "Очередь пуста." << endl;
        return;
    }
    int n = a.size;
    for (int i = 0; i < n; i++)
    {
        int value = front(a);
        cout << value << " ";
        pop(a);
        push(a, value);
    }
    return;
}

void doublequeue(queue& a)
{
    if (a.head == nullptr) return;
    int first = a.size;
    queue copy;
    for (int i = 0; i < first; i++)
    {
        int value = front(a);
        pop(a);
        push(copy, value);
        push(a, value);
    }
    while (copy.head != nullptr)
    {
        push(a, front(copy));
        pop(copy);
    }
    return;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Введите 3 числа для создания очереди (например: 20 30 40): ";
    queue a = createqueue(3);

    cout << "Исходная очередь: ";
    print(a);
    cout << endl << endl;

    cout << "=== ПУНКТ 2. ДОБАВЛЕНИЕ В НАЧАЛО, КОНЕЦ И ПО ИНДЕКСУ ===" << endl;
    add(-1, a, 10);
    cout << "После добавления в начало (10): ";
    print(a);
    cout << endl;

    add(-2, a, 50);
    cout << "После добавления в конец (50): ";
    print(a);
    cout << endl;
    add(2, a, 25);
    cout << "После добавления по индексу 2 (25): ";
    print(a);
    cout << endl << endl;

    cout << "=== ПУНКТ 3. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЭЛЕМЕНТА ===" << endl;
    Around(30, a, 28, true);
    cout << "После добавления перед 30 (28): ";
    print(a);
    cout << endl;

    Around(30, a, 35, false);
    cout << "После добавления после 30 (35): ";
    print(a);
    cout << endl << endl;

    cout << "=== ПУНКТ 4. ДОБАВЛЕНИЕ И УДАЛЕНИЕ K ЭЛЕМЕНТОВ ===" << endl;
    cout << "Введите 3 числа для добавления с индекса 2 (например: 101 102 103): ";
    MultipleByIndex(2, a, 3, true);
    cout << "После добавления 3 элементов: ";
    print(a);
    cout << endl;

    MultipleByIndex(2, a, 3, false);
    cout << "После удаления 3 элементов с индекса 2: ";
    print(a);
    cout << endl << endl;

    cout << "=== ПУНКТ 7. УДВОЕНИЕ ОЧЕРЕДИ ===" << endl;
    doublequeue(a);
    cout << "Удвоенная очередь: ";
    print(a);
    cout << endl;

    return 0;
}
