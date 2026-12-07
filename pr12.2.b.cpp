#include <Windows.h>
#include <iostream>
#include <iomanip>
#include "file.h"
using namespace std;

int main()
{
    SetConsoleCP(65001);                        
    SetConsoleOutputCP(65001);

    char fileName[256];                         
    cout << "Введіть ім'я файлу: ";
    cin >> setw(256) >> fileName;               

    int count = InputCount();                   
    if (count <= 0)
    {
        cout << "Не вдалося отримати кількість студентів." << endl;
        return 1;
    }

    if (!CreateStudentFile(fileName, count))    
    {
        cout << "Не вдалося сформувати файл." << endl;
        return 1;
    }

    PrintStudentFile(fileName);                 

    int k5 = 0, k4 = 0, k3 = 0;                 // кількість оцінок 5, 4, 3 з програмування
    if (CountProgGrades(fileName, k5, k4, k3))
    {
        cout << "\nОцінки з програмування (студенти КН): \"5\" - " << k5
            << ", \"4\" - " << k4 << ", \"3\" - " << k3 << endl;
    }

    double percent = 0.0;                       // процент студентів з 4 або 5 з фізики і математики
    if (PercentGoodPhysMath(fileName, percent))
    {
        cout << fixed << setprecision(2)
            << "Процент студентів з оцінками \"4\" або \"5\" і з фізики, і з математики: " << percent << "%" << endl;
    }
    else
    {
        cout << "Файл порожній або не вдалося його опрацювати." << endl;
    }

    return 0;
}