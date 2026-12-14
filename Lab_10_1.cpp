// Lab_10_1.cpp
// Лабораторна робота № 10.1
// Послідовний пошук в масиві структур з об'єднаннями
// Варіант 29:
//   1. Обчислити кількість оцінок «відмінно» з кожного предмету.
//   2. Обчислити кількість студентів, які отримали з фізики і математики оцінки «5».

#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ---------- Типи даних ----------

enum Specialty
{
    COMPUTER_SCIENCE,       // Комп'ютерні науки
    INFORMATICS,            // Інформатика
    MATH_ECONOMICS,         // Математика та економіка
    PHYSICS_INFORMATICS,    // Фізика та інформатика
    LABOR_TRAINING          // Трудове навчання
};

const int SPECIALTY_COUNT = 5;
const string specialtyNames[SPECIALTY_COUNT] =
{
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

// Індекси предметів: 0 - фізика, 1 - математика, 2 - програмування,
// 3 - чисельні методи, 4 - педагогіка
const int SUBJECT_COUNT = 5;
const string subjectNames[SUBJECT_COUNT] =
{
    "фізика", "математика", "програмування", "чисельні методи", "педагогіка"
};

// Третя оцінка залежить від спеціальності — зберігається в об'єднанні
union ThirdGrade
{
    int programming;        // для «Комп'ютерні науки»
    int numericalMethods;   // для «Інформатика»
    int pedagogy;           // для решти спеціальностей
};

struct Student
{
    string surname;
    int course;
    Specialty specialty;
    int physics;
    int math;
    ThirdGrade third;
};

// ---------- Введення з контролем помилок ----------

// Повертає ціле число з діапазону [minValue; maxValue], введене користувачем
int ReadInt(const string& prompt, int minValue, int maxValue)
{
    while (true)
    {
        cout << prompt;
        string line;
        if (!getline(cin, line))
            exit(1);                      // кінець вхідного потоку
        try
        {
            size_t pos = 0;
            int value = stoi(line, &pos);
            while (pos < line.size() && isspace((unsigned char)line[pos]))
                pos++;
            if (pos == line.size() && value >= minValue && value <= maxValue)
                return value;
        }
        catch (...) {}
        cout << "Помилка! Введіть ціле число від " << minValue
             << " до " << maxValue << "." << endl;
    }
}

// Повертає непорожній рядок, введений користувачем
string ReadString(const string& prompt)
{
    while (true)
    {
        cout << prompt;
        string s;
        if (!getline(cin, s))
            exit(1);
        if (!s.empty())
            return s;
        cout << "Помилка! Рядок не може бути порожнім." << endl;
    }
}

// ---------- Робота з третьою оцінкою ----------

// Повертає індекс предмету третьої оцінки для заданої спеціальності
int ThirdSubjectIndex(Specialty specialty)
{
    switch (specialty)
    {
    case COMPUTER_SCIENCE: return 2;
    case INFORMATICS:      return 3;
    default:               return 4;
    }
}

// Записує третю оцінку у відповідне поле об'єднання
void SetThirdGrade(Student& s, int grade)
{
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: s.third.programming = grade;      break;
    case INFORMATICS:      s.third.numericalMethods = grade; break;
    default:               s.third.pedagogy = grade;         break;
    }
}

// Повертає третю оцінку зі відповідного поля об'єднання
int GetThirdGrade(const Student& s)
{
    switch (s.specialty)
    {
    case COMPUTER_SCIENCE: return s.third.programming;
    case INFORMATICS:      return s.third.numericalMethods;
    default:               return s.third.pedagogy;
    }
}

// ---------- Формування масиву ----------

// Вводить дані одного студента
void InputStudent(Student& s, int number)
{
    cout << "Студент № " << number << ":" << endl;
    s.surname = ReadString("  Прізвище: ");
    s.course = ReadInt("  Курс (1-6): ", 1, 6);

    for (int i = 0; i < SPECIALTY_COUNT; i++)
        cout << "    " << i << " - " << specialtyNames[i] << endl;
    s.specialty = (Specialty)ReadInt("  Спеціальність (0-4): ", 0, SPECIALTY_COUNT - 1);

    s.physics = ReadInt("  Оцінка з фізики (1-5): ", 1, 5);
    s.math = ReadInt("  Оцінка з математики (1-5): ", 1, 5);

    string prompt = "  Оцінка з предмету «" + subjectNames[ThirdSubjectIndex(s.specialty)] + "» (1-5): ";
    SetThirdGrade(s, ReadInt(prompt, 1, 5));
}

// Вводить дані всіх студентів масиву
void InputStudents(Student* students, int n)
{
    for (int i = 0; i < n; i++)
        InputStudent(students[i], i + 1);
}

// ---------- Вивід таблиці ----------

const int COLUMN_COUNT = 9;
const int columnWidths[COLUMN_COUNT] = { 3, 14, 4, 24, 6, 10, 13, 11, 10 };

// Виводить горизонтальну лінію таблиці
void PrintLine()
{
    for (int i = 0; i < COLUMN_COUNT; i++)
        cout << "+" << string(columnWidths[i] + 2, '-');
    cout << "+" << endl;
}

// Виводить одну клітинку таблиці
void PrintCell(const string& text, int width)
{
    cout << "| " << left << setw(width) << text << " ";
}

// Виводить масив студентів у вигляді таблиці (із заголовком і шапкою)
void PrintTable(const Student* students, int n)
{
    cout << endl << "                         СПИСОК СТУДЕНТІВ" << endl;
    PrintLine();
    const string header[COLUMN_COUNT] =
    {
        "№", "Прізвище", "Курс", "Спеціальність", "Фізика",
        "Математика", "Програмування", "Чис. методи", "Педагогіка"
    };
    for (int i = 0; i < COLUMN_COUNT; i++)
        PrintCell(header[i], columnWidths[i]);
    cout << "|" << endl;
    PrintLine();

    for (int i = 0; i < n; i++)
    {
        const Student& s = students[i];
        int thirdIndex = ThirdSubjectIndex(s.specialty);

        PrintCell(to_string(i + 1), columnWidths[0]);
        PrintCell(s.surname, columnWidths[1]);
        PrintCell(to_string(s.course), columnWidths[2]);
        PrintCell(specialtyNames[s.specialty], columnWidths[3]);
        PrintCell(to_string(s.physics), columnWidths[4]);
        PrintCell(to_string(s.math), columnWidths[5]);
        // заповнена лише одна з трьох клітинок третьої оцінки
        PrintCell(thirdIndex == 2 ? to_string(GetThirdGrade(s)) : "", columnWidths[6]);
        PrintCell(thirdIndex == 3 ? to_string(GetThirdGrade(s)) : "", columnWidths[7]);
        PrintCell(thirdIndex == 4 ? to_string(GetThirdGrade(s)) : "", columnWidths[8]);
        cout << "|" << endl;
    }
    PrintLine();
}

// ---------- Обчислення (послідовний пошук) ----------

// Обчислює кількість оцінок «5» з кожного предмету.
// Результат — у вихідному масиві counts (індекси як у subjectNames)
void CountExcellent(const Student* students, int n, int counts[SUBJECT_COUNT])
{
    for (int i = 0; i < SUBJECT_COUNT; i++)
        counts[i] = 0;

    for (int i = 0; i < n; i++)
    {
        if (students[i].physics == 5)
            counts[0]++;
        if (students[i].math == 5)
            counts[1]++;
        if (GetThirdGrade(students[i]) == 5)
            counts[ThirdSubjectIndex(students[i].specialty)]++;
    }
}

// Повертає кількість студентів, які мають «5» і з фізики, і з математики
int CountPhysicsAndMathExcellent(const Student* students, int n)
{
    int count = 0;
    for (int i = 0; i < n; i++)
        if (students[i].physics == 5 && students[i].math == 5)
            count++;
    return count;
}

// ---------- Головна програма ----------

#ifndef UNIT_TEST
int main()
{
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    int n = ReadInt("Кількість студентів (1-100): ", 1, 100);
    Student* students = new Student[n];

    InputStudents(students, n);
    PrintTable(students, n);

    int counts[SUBJECT_COUNT];
    CountExcellent(students, n, counts);
    cout << endl << "Кількість оцінок «відмінно» з кожного предмету:" << endl;
    for (int i = 0; i < SUBJECT_COUNT; i++)
        cout << "  " << subjectNames[i] << ": " << counts[i] << endl;

    cout << endl << "Кількість студентів з оцінками «5» і з фізики, і з математики: "
         << CountPhysicsAndMathExcellent(students, n) << endl;

    delete[] students;
    return 0;
}
#endif