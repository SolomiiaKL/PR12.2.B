#ifndef FILE_H
#define FILE_H

const int SURNAME_LEN = 32;     

enum Spec { KN, INF, ME, FI, TN };  

struct Student
{
    char surname[SURNAME_LEN];  
    int course;                
    Spec spec;                  
    int physics;                
    int math;                   
    union                       
    {
        int programming;        //   КН  – програмування
        int numMethods;         //   ІНФ – чисельні методи
        int pedagogy;           //   інші спеціальності – педагогіка
    };
};

// Вводить з клавіатури кількість студентів (додатне ціле).
// Повертає кількість або 0, якщо введення неможливе (кінець вводу)
int InputCount();

// Формує бінарний файл fileName із count записів Student, введених з клавіатури.
// Повертає true при успіху, false при помилці
bool CreateStudentFile(const char* fileName, int count);

// Виводить вміст бінарного файлу fileName на екран у вигляді таблиці
void PrintStudentFile(const char* fileName);

// Підраховує кількість оцінок 5, 4, 3 з програмування (лише студенти КН).
// Результат повертає через k5, k4, k3. Повертає true при успіху, false якщо файл не відкрито
bool CountProgGrades(const char* fileName, int& k5, int& k4, int& k3);

// Обчислює процент студентів, які отримали і з фізики, і з математики оцінки 4 або 5.
// Результат повертає через percent. Повертає true при успіху, false якщо файл не відкрито або порожній
bool PercentGoodPhysMath(const char* fileName, double& percent);

#endif