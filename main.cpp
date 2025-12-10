#include <iostream>
#include "functions.h" // Підключаємо наш заголовний файл

using namespace std;

int main() {
    // На macOS / Linux кодування зазвичай працює коректно без SetConsoleCP/SetConsoleOutputCP.

    char filename[100];
    cout << "Введіть ім'я файлу (наприклад base.txt): ";
    cin >> filename;

    int choice;
    do {
        cout << "\n=========== МЕНЮ (Варіант 22) ===========" << endl;
        cout << "1. Створити новий файл (очистити базу)" << endl;
        cout << "2. Додати запис" << endl;
        cout << "3. Переглянути всі записи" << endl;
        cout << "4. Пошук за номером ТЕЛЕФОНУ" << endl;
        cout << "5. Пошук за номером ПРИМІЩЕННЯ" << endl;
        cout << "6. Пошук за ПРІЗВИЩЕМ" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";
        // Перевірка на коректний ввід (наприклад, щоб уникнути введення літер)
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = -1; // Примусовий невірний вибір
        }

        switch (choice) {
            case 1: CreateDatabase(filename); break;
            case 2: AppendToFile(filename); break;
            case 3: PrintFile(filename); break;
            case 4: SearchByPhone(filename); break;
            case 5: SearchByRoom(filename); break;
            case 6: SearchBySurname(filename); break;
            case 0: cout << "Робота завершена." << endl; break;
            default: cout << "Невірний вибір." << endl;
        }
    } while (choice != 0);

    return 0;
}