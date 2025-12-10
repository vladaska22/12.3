#include "functions.h"
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm> // Потрібен для std::transform у SearchBySurname

using namespace std;

// Структура для тимчасового зберігання даних (потрібна для пошуку)
struct Record {
    int phone;
    int room;
    int count;
    vector<string> surnames;
};

// === Реалізація функцій ===

// Функція створення/очищення файлу
void CreateDatabase(const char* fname) {
    ofstream fout(fname); // Відкриття для запису (очищує файл)
    if (!fout) {
        cerr << "Помилка: Не вдалося створити файл!" << endl;
        return;
    }
    cout << "Файл успішно створено (попередні дані видалено)." << endl;
    fout.close();
}

// Функція додавання запису
void AppendToFile(const char* fname) {
    ofstream fout(fname, ios::app); // Відкриття для дозапису
    if (!fout) {
        cerr << "Помилка: Не вдалося відкрити файл!" << endl;
        return;
    }

    int phone, room, count;

    cout << "\n--- Додавання запису ---\n";

    // Перевірка на двозначний номер телефону
    do {
        cout << "Введіть номер телефону (2 цифри, 10-99): ";
        cin >> phone;
    } while (phone < 10 || phone > 99);

    cout << "Введіть номер приміщення: ";
    cin >> room;

    // Перевірка кількості людей (1-4)
    do {
        cout << "Введіть кількість службовців (1-4): ";
        cin >> count;
    } while (count < 1 || count > 4);

    // Запис у файл: Телефон Кімната Кількість
    fout << phone << " " << room << " " << count;

    // Зчитування та запис прізвищ
    cout << "Введіть прізвища (" << count << " чол.):" << endl;
    for (int i = 0; i < count; i++) {
        string surname;
        cout << "Службовець #" << (i + 1) << ": ";
        cin >> surname;
        fout << " " << surname;
    }
    fout << endl; // Перехід на новий рядок

    cout << "Запис успішно додано." << endl;
    fout.close();
}

// Функція перегляду
void PrintFile(const char* fname) {
    ifstream fin(fname);
    if (!fin) {
        cerr << "Файл не знайдено або він порожній!" << endl;
        return;
    }

    int phone, room, count;
    cout << "\n--- ВМІСТ БАЗИ ДАНИХ ---\n";
    cout << left << setw(10) << "Тел." << setw(10) << "Кімн." << "Службовці" << endl;
    cout << string(50, '-') << endl;

    while (fin >> phone >> room >> count) {
        cout << left << setw(10) << phone << setw(10) << room;
        // Читаємо і одразу виводимо прізвища
        for (int i = 0; i < count; i++) {
            string surname;
            fin >> surname;
            cout << surname << " ";
        }
        cout << endl;
    }
    cout << endl;
    fin.close();
}

// Допоміжна функція для відображення результатів пошуку
void PrintRecord(int phone, int room, const vector<string>& surnames) {
    cout << left << setw(10) << phone << setw(10) << room;
    for (const string& surname : surnames) {
        cout << surname << " ";
    }
    cout << endl;
}

// Функція пошуку за номером ТЕЛЕФОНУ
void SearchByPhone(const char* fname) {
    ifstream fin(fname);
    if (!fin) {
        cerr << "Помилка: Файл не знайдено!" << endl;
        return;
    }

    int search_phone;
    cout << "Введіть номер телефону для пошуку (2 цифри): ";
    if (!(cin >> search_phone)) return;

    int phone, room, count;
    bool found = false;

    cout << "\n--- Результати пошуку за телефоном " << search_phone << " ---\n";
    cout << left << setw(10) << "Тел." << setw(10) << "Кімн." << "Службовці" << endl;
    cout << string(50, '-') << endl;

    while (fin >> phone >> room >> count) {
        vector<string> surnames(count);
        for (int i = 0; i < count; i++) fin >> surnames[i];

        if (phone == search_phone) {
            PrintRecord(phone, room, surnames);
            found = true;
        }
    }
    if (!found) cout << "Записів із таким номером телефону не знайдено." << endl;
    fin.close();
}

// Функція пошуку за номером ПРИМІЩЕННЯ
void SearchByRoom(const char* fname) {
    ifstream fin(fname);
    if (!fin) {
        cerr << "Помилка: Файл не знайдено!" << endl;
        return;
    }

    int search_room;
    cout << "Введіть номер приміщення для пошуку: ";
    if (!(cin >> search_room)) return;

    int phone, room, count;
    bool found = false;

    cout << "\n--- Результати пошуку за приміщенням " << search_room << " ---\n";
    cout << left << setw(10) << "Тел." << setw(10) << "Кімн." << "Службовці" << endl;
    cout << string(50, '-') << endl;

    while (fin >> phone >> room >> count) {
        vector<string> surnames(count);
        for (int i = 0; i < count; i++) fin >> surnames[i];

        if (room == search_room) {
            PrintRecord(phone, room, surnames);
            found = true;
        }
    }
    if (!found) cout << "Записів із таким номером приміщення не знайдено." << endl;
    fin.close();
}

// Функція пошуку за ПРІЗВИЩЕМ
void SearchBySurname(const char* fname) {
    ifstream fin(fname);
    if (!fin) {
        cerr << "Помилка: Файл не знайдено!" << endl;
        return;
    }

    string search_surname;
    cout << "Введіть прізвище для пошуку: ";
    if (!(cin >> search_surname)) return;

    // Перетворення прізвища для пошуку в нижній регістр для регістронезалежного пошуку
    transform(search_surname.begin(), search_surname.end(), search_surname.begin(), ::tolower);

    int phone, room, count;
    bool found = false;

    cout << "\n--- Результати пошуку за прізвищем " << search_surname << " ---\n";
    cout << left << setw(10) << "Тел." << setw(10) << "Кімн." << "Службовці" << endl;
    cout << string(50, '-') << endl;

    while (fin >> phone >> room >> count) {
        vector<string> surnames(count);
        bool surname_found = false;
        for (int i = 0; i < count; i++) {
            fin >> surnames[i];
            string current_surname = surnames[i];
            transform(current_surname.begin(), current_surname.end(), current_surname.begin(), ::tolower);
            
            if (current_surname == search_surname) {
                surname_found = true;
            }
        }

        if (surname_found) {
            PrintRecord(phone, room, surnames);
            found = true;
        }
    }
    if (!found) cout << "Службовця з таким прізвищем не знайдено." << endl;
    fin.close();
}