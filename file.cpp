#include "file.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <limits>
#include <string>
#include <cstring>
using namespace std;

// Відкидає решту поточного рядка введення (після некоректного вводу)
static void ClearInputLine()
{
    cin.clear();                                        
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Виводить запрошення prompt і зчитує ціле число з діапазону [lo; hi].
// Повторює запит, поки значення некоректне. Повертає true при успіху, false при кінці вводу
static bool ReadIntInRange(const char* prompt, int lo, int hi, int& value)
{
    cout << prompt;
    while (!(cin >> value) || value < lo || value > hi)
    {
        if (cin.eof())                                  
        {
            return false;
        }
        ClearInputLine();
        cout << "Некоректне значення (допустимо від " << lo << " до " << hi << "). Повторіть: ";
    }
    return true;
}

// Вводить з клавіатури дані одного студента в s. Повертає true при успіху, false при кінці вводу
static bool InputStudent(Student& s)
{
    int v = 0;                                          
    memset(&s, 0, sizeof(s));                           

    cout << "Прізвище: ";
    if (!(cin >> setw(SURNAME_LEN) >> s.surname)) return false;

    if (!ReadIntInRange("Курс (1-6): ", 1, 6, v)) return false;
    s.course = v;

    if (!ReadIntInRange("Спеціальність (0 - Комп'ютерні науки, 1 - Інформатика, 2 - Математика та економіка,\n"
        "                3 - Фізика та інформатика, 4 - Трудове навчання): ", 0, 4, v)) return false;
    s.spec = static_cast<Spec>(v);

    if (!ReadIntInRange("Оцінка з фізики (1-5): ", 1, 5, v)) return false;
    s.physics = v;
    if (!ReadIntInRange("Оцінка з математики (1-5): ", 1, 5, v)) return false;
    s.math = v;

    switch (s.spec)                                     // третя оцінка залежить від спеціальності
    {
    case KN:
        if (!ReadIntInRange("Оцінка з програмування (1-5): ", 1, 5, v)) return false;
        s.programming = v;
        break;
    case INF:
        if (!ReadIntInRange("Оцінка з чисельних методів (1-5): ", 1, 5, v)) return false;
        s.numMethods = v;
        break;
    default:
        if (!ReadIntInRange("Оцінка з педагогіки (1-5): ", 1, 5, v)) return false;
        s.pedagogy = v;
        break;
    }
    return true;
}

// Повертає назву спеціальності для виводу в таблиці
static const char* SpecToStr(Spec spec)
{
    switch (spec)
    {
    case KN:  return "Комп'ютерні науки";
    case INF: return "Інформатика";
    case ME:  return "Математика та економіка";
    case FI:  return "Фізика та інформатика";
    case TN:  return "Трудове навчання";
    default:  return "?";
    }
}

// Повертає довжину рядка text у символах UTF-8 (а не в байтах)
static int Utf8Length(const string& text)
{
    int len = 0;
    for (unsigned char ch : text)
    {
        if ((ch & 0xC0) != 0x80) ++len;                 
    }
    return len;
}

// Доповнює рядок text пробілами праворуч до ширини width (у символах)
static string PadRight(const string& text, int width)
{
    int len = Utf8Length(text);
    return len >= width ? text : text + string(width - len, ' ');
}

int InputCount()
{
    int count = 0;                                      
    if (!ReadIntInRange("Введіть кількість студентів: ", 1, 100000, count))
    {
        return 0;
    }
    return count;
}

bool CreateStudentFile(const char* fileName, int count)
{
    ofstream fout(fileName, ios::binary);               // відкрили файл для запису у бінарному режимі
    if (!fout.is_open())
    {
        cout << "Помилка відкриття файлу для запису: " << fileName << endl;
        return false;
    }

    for (int i = 0; i < count; ++i)
    {
        Student s;                                      
        cout << "\nСтудент " << i + 1 << ":" << endl;
        if (!InputStudent(s))                           
        {
            return false;
        }
        fout.write(reinterpret_cast<const char*>(&s), sizeof(Student));   
    }
    return fout.good();                                 
}

void PrintStudentFile(const char* fileName)
{
    ifstream fin(fileName, ios::binary);                
    if (!fin.is_open())
    {
        cout << "Помилка відкриття файлу для читання: " << fileName << endl;
        return;
    }

    // шапка таблиці: назви стовпців та їх ширина (у символах)
    const char* heads[9] = { "№", "Прізвище", "Курс", "Спеціальність", "Фізика", "Математика",
                             "Програмування", "Чисельні методи", "Педагогіка" };
    const int w[9] = { 3, 16, 4, 23, 6, 10, 13, 15, 10 };
    int total = 28;                                    
    for (int c = 0; c < 9; ++c) total += w[c];

    const string title = "Таблиця студентів";
    cout << endl << string((total - Utf8Length(title)) / 2, ' ') << title << endl;
    cout << string(total, '-') << endl << "| ";
    for (int c = 0; c < 9; ++c)
    {
        cout << PadRight(heads[c], w[c]) << (c < 8 ? " | " : " |\n");
    }
    cout << string(total, '-') << endl;

    Student s;                                          
    int number = 0;                                     
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))   
    {
        ++number;
        cout << "| " << setw(w[0]) << number << " | " << PadRight(s.surname, w[1])
            << " | " << setw(w[2]) << s.course << " | " << PadRight(SpecToStr(s.spec), w[3])
            << " | " << setw(w[4]) << s.physics << " | " << setw(w[5]) << s.math << " | ";

        // заповнена лише одна з трьох клітинок третьої оцінки
        if (s.spec == KN) cout << setw(w[6]) << s.programming; else cout << setw(w[6]) << "-";
        cout << " | ";
        if (s.spec == INF) cout << setw(w[7]) << s.numMethods; else cout << setw(w[7]) << "-";
        cout << " | ";
        if (s.spec != KN && s.spec != INF) cout << setw(w[8]) << s.pedagogy; else cout << setw(w[8]) << "-";
        cout << " |" << endl;
    }
    cout << string(total, '-') << endl;
}

bool CountProgGrades(const char* fileName, int& k5, int& k4, int& k3)
{
    ifstream fin(fileName, ios::binary);                
    if (!fin.is_open())
    {
        return false;
    }

    k5 = 0; k4 = 0; k3 = 0;                             
    Student s;                                          
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))   
    {
        if (s.spec == KN)                               
        {
            switch (s.programming)
            {
            case 5: ++k5; break;
            case 4: ++k4; break;
            case 3: ++k3; break;
            default: break;
            }
        }
    }
    return true;
}

bool PercentGoodPhysMath(const char* fileName, double& percent)
{
    ifstream fin(fileName, ios::binary);                
    if (!fin.is_open())
    {
        return false;
    }

    long total = 0;                                     // кількість студентів у файлі
    long good = 0;                                      // кількість студентів з 4 або 5 і з фізики, і з математики
    Student s;                                          // поточний запис файлу
    while (fin.read(reinterpret_cast<char*>(&s), sizeof(Student)))
    {
        ++total;
        if ((s.physics == 4 || s.physics == 5) && (s.math == 4 || s.math == 5))
        {
            ++good;
        }
    }

    if (total == 0)                                     
    {
        return false;
    }
    percent = 100.0 * good / total;
    return true;
}