#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

using namespace std;

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand(time(0));

    int rows, cols;
    cout << "Введите количество строк и столбцов исходного массива: ";
    cin >> rows >> cols;

    int** matrix=new int*[rows];
    for (int i=0; i<rows; ++i) 
    {
        matrix[i]=new int[cols];
    }

    cout << "\nИсходный массив:" << endl;
    for (int i=0; i<rows; ++i) 
    {
        for (int j=0; j<cols; ++j) 
        {
            matrix[i][j]=rand() % 100;
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }

    int addRow, addCol;
    cout << "\nВведите номер строки(от 0 до " << rows << "): ";
    cin >> addRow;
    cout << "Введите номер столбца(от 0 до " << cols << "): ";
    cin >> addCol;

    if (addRow<0||addRow>rows||addCol<0||addCol>cols) 
    {
        cout << "Неверно указан номер строки или столбца" << endl;
        return 1;
    }

    int newRows=rows + 1;
    int newCols=cols + 1;
    
    int** newMatrix=new int*[newRows];
    for (int i=0; i<newRows; ++i) 
    {
        newMatrix[i]=new int[newCols];
    }

    for (int i=0; i<newRows; ++i) 
    {
        for (int j=0; j<newCols; ++j) 
        {
            if (i==addRow||j==addCol) 
            {
                newMatrix[i][j]=rand() % 100;
            } else 
            {
                int old_i=(i<addRow) ? i : i - 1;
                int old_j=(j<addCol) ? j : j - 1;
                newMatrix[i][j]=matrix[old_i][old_j];
            }
        }
    }
    cout << "\nМассив после добавления строки " << addRow << " и столбца " << addCol << ":" << endl;
    for (int i=0; i<newRows; ++i) 
    {
        for (int j=0; j<newCols; ++j) 
        {
            cout << newMatrix[i][j] << "\t";
        }
        cout << endl;
    }

    for (int i=0; i<rows; ++i) 
    {
        delete[] matrix[i];
    }
    delete[] matrix;

    for (int i=0; i<newRows; ++i) {
        delete[] newMatrix[i];
    }
    delete[] newMatrix;

    return 0;
}
