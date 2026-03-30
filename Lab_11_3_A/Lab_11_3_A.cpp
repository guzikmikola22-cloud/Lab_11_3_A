#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cmath>
#include <windows.h>

using namespace std;

// Перелік для спеціальностей згідно з Рівнем А
enum Specialty { KN, INF, ME, FI, TN };

// Структура студента (Рівень А)
struct Student {
    char lastName[50];
    int course;
    Specialty spec;
    int markPhysics;
    int markMath;
    int markInformatics;
};

// Допоміжна функція для конвертації спеціальності у рядок
const char* getSpecialtyName(Specialty s) {
    switch (s) {
    case KN: return "Комп. науки";
    case INF: return "Інформатика";
    case ME: return "Мат. та ек.";
    case FI: return "Фіз. та інф.";
    case TN: return "Труд. навч.";
    default: return "Невідомо";
    }
}

// Допоміжна функція для обчислення середнього балу
double getAverage(const Student& s) {
    return (s.markPhysics + s.markMath + s.markInformatics) / 3.0;
}

// Функція порівняння двох студентів за правилами 15 варіанту
// В першу чергу – за середнім балом, в другу – за математикою, в третю – за прізвищем
bool compareVar15(const Student& a, const Student& b) {
    double avgA = getAverage(a);
    double avgB = getAverage(b);

    // Порівняння чисел з плаваючою комою
    if (abs(avgA - avgB) > 0.001) {
        return avgA < avgB;
    }
    if (a.markMath != b.markMath) {
        return a.markMath < b.markMath;
    }
    return strcmp(a.lastName, b.lastName) < 0;
}

// 1. Формування файлу (додавання студентів)
void addStudent(const char* filename) {
    ofstream f(filename, ios::binary | ios::app);
    if (!f) {
        cerr << "Помилка відкриття файлу для запису!" << endl;
        return;
    }

    Student s;
    cout << "Введіть прізвище: ";
    cin.ignore();
    cin.getline(s.lastName, 50);

    cout << "Введіть курс (ціле число): ";
    cin >> s.course;

    int specInput;
    cout << "Виберіть спеціальність (0-КН, 1-ІНФ, 2-МЕ, 3-ФІ, 4-ТН): ";
    cin >> specInput;
    s.spec = static_cast<Specialty>(specInput);

    cout << "Введіть оцінки з фізики, математики та інформатики (через пробіл): ";
    cin >> s.markPhysics >> s.markMath >> s.markInformatics;

    f.write((char*)&s, sizeof(Student));
    f.close();
    cout << "Студента успішно додано!\n";
}

// --- ДОДАТИ ЦІ ДВІ ФУНКЦІЇ ПЕРЕД printHeader ---

// Допоміжна функція: рахує реальну кількість видимих символів (навіть для кирилиці)
int getVisualLength(const char* str) {
    int len = 0;
    while (*str) {
        // Якщо це не частина багатобайтового символу UTF-8, рахуємо як 1
        if ((*str & 0xC0) != 0x80) len++;
        str++;
    }
    return len;
}

// Допоміжна функція: друкує текст і додає рівно стільки пробілів, скільки треба
void printTextCell(const char* text, int width) {
    cout << text;
    int spaces = width - getVisualLength(text);
    for (int i = 0; i < (spaces > 0 ? spaces : 0); i++) {
        cout << " ";
    }
}

// Виведення шапки таблиці (Рівень А: 7 клітинок)
void printHeader() {
    cout << string(85, '-') << endl;
    cout << "| ";
    printTextCell("№", 4); cout << " | ";
    printTextCell("Прізвище", 15); cout << " | ";
    printTextCell("Курс", 4); cout << " | ";
    printTextCell("Спеціальність", 15); cout << " | ";
    printTextCell("Фізика", 6); cout << " | ";
    printTextCell("Матем.", 6); cout << " | ";
    printTextCell("Інформ.", 7); cout << " |" << endl;
    cout << string(85, '-') << endl;
}

// Виведення одного рядка таблиці
void printStudentRow(const Student& s, int index) {
    cout << "| " << setw(4) << right << index << " | ";

    // Для тексту використовуємо нову функцію
    printTextCell(s.lastName, 15); cout << " | ";
    cout << setw(4) << right << s.course << " | ";
    printTextCell(getSpecialtyName(s.spec), 15); cout << " | ";
    cout << setw(6) << right << s.markPhysics << " | ";
    cout << setw(6) << right << s.markMath << " | ";
    cout << setw(7) << right << s.markInformatics << " |" << endl;
}

// 2. Виведення всього файлу на екран
void printFile(const char* filename) {
    ifstream f(filename, ios::binary);
    if (!f) {
        cerr << "Файл порожній або не існує!" << endl;
        return;
    }

    Student s;
    int count = 1;
    printHeader();
    while (f.read((char*)&s, sizeof(Student))) {
        printStudentRow(s, count++);
    }
    cout << string(85, '-') << endl;
    f.close();
}

// 3. Фізичне впорядкування файлу (Бульбашкою прямо у файлі)
void physicalSort(const char* filename) {
    fstream f(filename, ios::in | ios::out | ios::binary);
    if (!f) {
        cerr << "Помилка відкриття файлу для сортування!" << endl;
        return;
    }

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Student s1, s2;

            f.seekg(j * sizeof(Student));
            f.read((char*)&s1, sizeof(Student));
            f.read((char*)&s2, sizeof(Student));

            // Якщо порушено порядок (s2 < s1), міняємо місцями
            if (compareVar15(s2, s1)) {
                f.seekp(j * sizeof(Student));
                f.write((char*)&s2, sizeof(Student));
                f.write((char*)&s1, sizeof(Student));
            }
        }
    }
    f.close();
    cout << "Файл успішно відсортовано фізично!\n";
}

// 4. Створення індексного файлу
void createIndexFile(const char* dataFilename, const char* indexFilename) {
    ifstream f(dataFilename, ios::binary);
    if (!f) return;

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    // Масив індексів (лише номери позицій, ми не вантажимо всі дані студентів у пам'ять)
    int* indices = new int[n];
    for (int i = 0; i < n; i++) indices[i] = i;

    // Сортуємо масив індексів, зчитуючи дані з файлу для порівняння
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Student s1, s2;
            f.seekg(indices[j] * sizeof(Student));
            f.read((char*)&s1, sizeof(Student));

            f.seekg(indices[j + 1] * sizeof(Student));
            f.read((char*)&s2, sizeof(Student));

            if (compareVar15(s2, s1)) {
                swap(indices[j], indices[j + 1]);
            }
        }
    }
    f.close();

    // Записуємо відсортовані індекси у файл
    ofstream idxF(indexFilename, ios::binary | ios::trunc);
    for (int i = 0; i < n; i++) {
        idxF.write((char*)&indices[i], sizeof(int));
    }
    idxF.close();
    delete[] indices;

    cout << "Індексний файл успішно створено!\n";
}

// Виведення даних через індексний файл
void printByIndex(const char* dataFilename, const char* indexFilename) {
    ifstream dataF(dataFilename, ios::binary);
    ifstream idxF(indexFilename, ios::binary);
    if (!dataF || !idxF) {
        cerr << "Помилка відкриття файлів для індексного виведення!" << endl;
        return;
    }

    printHeader();
    int idx, count = 1;
    while (idxF.read((char*)&idx, sizeof(int))) {
        Student s;
        dataF.seekg(idx * sizeof(Student));
        dataF.read((char*)&s, sizeof(Student));
        printStudentRow(s, count++);
    }
    cout << string(85, '-') << endl;

    dataF.close();
    idxF.close();
}

// 5. Бінарний пошук
void binarySearch(const char* filename) {
    ifstream f(filename, ios::binary);
    if (!f) {
        cerr << "Файл не існує!" << endl;
        return;
    }

    char targetName[50];
    double targetAvg;
    int targetMath;

    cout << "Введіть прізвище для пошуку: ";
    cin.ignore();
    cin.getline(targetName, 50);
    cout << "Введіть цільовий середній бал (напр. 4.33): ";
    cin >> targetAvg;
    cout << "Введіть цільову оцінку з математики: ";
    cin >> targetMath;

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    int left = 0, right = n - 1;
    bool found = false;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        Student s;
        f.seekg(mid * sizeof(Student));
        f.read((char*)&s, sizeof(Student));

        double currentAvg = getAverage(s);

        // Визначаємо відношення поточного елемента до цільового
        bool isLess = false, isGreater = false, isEqual = false;

        if (abs(currentAvg - targetAvg) > 0.001) {
            if (currentAvg < targetAvg) isLess = true;
            else isGreater = true;
        }
        else if (s.markMath != targetMath) {
            if (s.markMath < targetMath) isLess = true;
            else isGreater = true;
        }
        else {
            int cmp = strcmp(s.lastName, targetName);
            if (cmp < 0) isLess = true;
            else if (cmp > 0) isGreater = true;
            else isEqual = true;
        }

        if (isEqual) {
            cout << "\nСтудента знайдено!" << endl;
            printHeader();
            printStudentRow(s, mid + 1);
            cout << string(85, '-') << endl;
            found = true;
            break;
        }
        else if (isLess) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    if (!found) {
        cout << "Студента з такими даними не знайдено (переконайтеся, що файл фізично відсортований!).\n";
    }
    f.close();
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    char dataFilename[100];
    char indexFilename[] = "index.dat";

    cout << "Введіть ім'я файлу даних (наприклад, students.dat): ";
    cin >> dataFilename;

    int choice;
    do {
        cout << "\n--- МЕНЮ ---\n"
            << "1. Додати студента\n"
            << "2. Вивести дані з файлу\n"
            << "3. Фізичне сортування файлу (Варіант 15)\n"
            << "4. Індексне сортування файлу (Варіант 15)\n"
            << "5. Бінарний пошук\n"
            << "0. Вихід\n"
            << "Ваш вибір: ";
        cin >> choice;

        switch (choice) {
        case 1: addStudent(dataFilename); break;
        case 2: printFile(dataFilename); break;
        case 3: physicalSort(dataFilename); break;
        case 4:
            createIndexFile(dataFilename, indexFilename);
            printByIndex(dataFilename, indexFilename);
            break;
        case 5: binarySearch(dataFilename); break;
        case 0: cout << "Роботу завершено.\n"; break;
        default: cout << "Неправильний вибір!\n";
        }
    } while (choice != 0);

    return 0;
}