#include <iostream>
using namespace std;

struct Node
{
    int key;
    Node* next = nullptr;
};

struct stack
{
    Node* head = nullptr;
    int size = 0;
};

void push(stack& a, int value)//добавление в вершину
{
    Node* newNode = new Node{value};
    if (a.head != nullptr)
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

void pop(stack& a)//удаление из вершины
{
    if (a.head == nullptr) return;
    Node* del = a.head;
    a.head = a.head->next;
    delete del;
    a.size--;
    return;
}

int top(stack& a)//просмотр вершины
{
    return a.head->key;
}

stack createstack(int size)
{
    stack a;
    a.size = 0;
    int value;
    for (int i = 1; i <= size; i++)
    {
        cin >> value;
        push(a, value);
    }
    return a;
}
void add(int position, stack& a, int value)//-2 - top -1 - bot 0<= - index
{
    if (position == -1)
    {
        stack temp;
        while (a.head != nullptr)
        {
            push(temp, top(a));
            pop(a);
        }
        push(a, value);
        while (temp.head != nullptr)
        {
            push(a, top(temp));
            pop(temp);
        }
        return;
    }
    if (position == -2 || position >= a.size)
    {
        push(a, value);
        return;
    }
    int oldSize = a.size;
    stack temp;
    for (int i = 0; i < oldSize - position; i++)
    {
        push(temp, top(a));
        pop(a);
    }
    push(a, value);
    while (temp.head != nullptr)
    {
        push(a, top(temp));
        pop(temp);
    }
    return;
}


void Before_After(int target, stack& a, int value, bool before)//true - before, false - after
{
    stack temp;
    bool found = false;
    while (a.head != nullptr)
    {
        int cur = top(a);
        pop(a);
        if (cur == target && !found)
        {
            found = true;
            if (before)
            {
                push(a, value);
                push(a, cur);
            }
            else
            {
                push(a, cur);
                push(a, value);
            }
            continue;
        }
        push(temp, cur);
    }
    if (!found)
    {
        cout << "Элемент " << target << " не найден!" << endl;
    }
    while (temp.head != nullptr)
    {
        push(a, top(temp));
        pop(temp);
    }
    return;
}
void MultipleByIndex(int i, stack& a, int s, bool isAdd)
{
    int oldSize = a.size;
    if (isAdd)
    {
        stack temp;
        for (int k = 0; k < oldSize - i; k++)
        {
            push(temp, top(a));
            pop(a);
        }
        for (s; s > 0; s--)
        {
            int value;
            cin >> value;
            push(a, value);
        }
        while (temp.head != nullptr)
        {
            push(a, top(temp));
            pop(temp);
        }
        return;
    }
    if (s > oldSize - i) s = oldSize - i;
    stack temp;
    for (int k = 0; k < oldSize - i; k++)
    {
        push(temp, top(a));
        pop(a);
    }
    for (s; s > 0; s--)
    {
        pop(temp);
    }
    while (temp.head != nullptr)
    {
        push(a, top(temp));
        pop(temp);
    }
    return;
}

void print(stack& a)
{
    if (a.head == nullptr)
    {
        cout << "Стек пуст." << endl;
        return;
    }
    stack temp;
    while (a.head != nullptr)
    {
        push(temp, top(a));
        pop(a);
    }
    while (temp.head != nullptr)
    {
        int value = top(temp);
        pop(temp);
        cout << value << " ";
        push(a, value);
    }
    return;
}
void doublelist(stack& a)
{
    if (a.head == nullptr) return;
    stack temp;
    stack copy;
    while (a.head != nullptr)
    {
        int value = top(a);
        pop(a);
        push(temp, value);
        push(copy, value);
    }
    while (temp.head != nullptr)
    {
        push(a, top(temp));
        pop(temp);
    }
    while (copy.head != nullptr)
    {
        push(a, top(copy));
        pop(copy);
    }
    return;
}

int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "Введите 3 числа для создания стека (например: 20 30 40): ";
    stack a = createstack(3);

    cout << "Исходный стек: ";
    print(a);
    cout << endl << endl;

    cout << "=== ПУНКТ 2. ДОБАВЛЕНИЕ В НАЧАЛО, КОНЕЦ И ПО ИНДЕКСУ ===" << endl;
    add(-1, a, 10);//в начало (дно)
    cout << "После добавления в начало (10): ";
    print(a);
    cout << endl;

    add(-2, a, 50);//в конец (вершина)
    cout << "После добавления в конец (50): ";
    print(a);
    cout << endl;

    add(2, a, 25);//по индексу 2
    cout << "После добавления по индексу 2 (25): ";
    print(a);
    cout << endl << endl;

    cout << "=== ПУНКТ 3. ДОБАВЛЕНИЕ ПЕРЕД И ПОСЛЕ ЭЛЕМЕНТА ===" << endl;
    Before_After(30, a, 28, true);//перед 30
    cout << "После добавления перед 30 (28): ";
    print(a);
    cout << endl;

    Before_After(30, a, 35, false);//после 30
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

    cout << "=== ПУНКТ 7. УДВОЕНИЕ СТЕКА ===" << endl;
    doublelist(a);
    cout << "Удвоенный стек: ";
    print(a);
    cout << endl;

    return 0;
}
