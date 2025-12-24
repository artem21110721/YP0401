#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib> // Для system()

using namespace std;

// Функция для установки цвета фона
void setConsoleBackgroundColor(const string& color) {
    if (color == "red") {
        system("color 4F");
    }
    else if (color == "blue") {
        system("color 1F");
    }
    else if (color == "green") {
        system("color 2F");
    }
    else if (color == "yellow") {
        system("color 60");
    }
    else if (color == "white") {
        system("color 70");
    }
    else {
        system("color 0F");
    }
}

// === НОВАЯ ФУНКЦИЯ: Сохранение еды и цвета в файл ===
// Она принимает текущую еду и текущий цвет, открывает файл и записывает их.
void saveSettings(const string& food, const string& bgColor) {
    ofstream fout("food_settings.txt"); // Открываем для записи (перезапись)

    if (fout.is_open()) {
        fout << food << " " << bgColor;
        fout.close();
    }
    else {
    }

    int main() {
        setlocale(0, ""); // Включаем кириллицу
        string food;      // Переменная для еды
        string bgColor;   // Переменная для цвета фона

        ifstream fin("food_settings.txt"); // Пытаемся открыть файл для чтения

        if (fin.is_open()) {
            // --- СЦЕНАРИЙ 1: Файл существует (чтение) ---
            fin >> food >> bgColor;
            fin.close();

            setConsoleBackgroundColor(bgColor); // Применяем цвет

            cout << "Привет! Ваши данные загружены." << endl;
            cout << "Любимая еда: " << food << endl;
            cout << "Цвет фона: " << bgColor << endl;

            char choice;
            cout << "\nХотите изменить настройки? (y/n): ";
            cin >> choice;

            if (choice == 'y' || choice == 'Y') {
                cout << "Введите новую любимую еду (одним словом): ";
                cin >> food;
                cout << "Введите цвет фона (red, blue, green, yellow, white): ";
                cin >> bgColor;

                // Вызываем нашу новую функцию сохранения
                saveSettings(food, bgColor);

                setConsoleBackgroundColor(bgColor); // Обновляем цвет в консоли
                cout << "Настройки обновлены!" << endl;
            }
        }
        else {
            // --- СЦЕНАРИЙ 2: Файла нет (первый запуск) ---
            cout << "Файл настроек не найден." << endl;
            cout << "Введите любимую еду (одним словом): ";
            cin >> food;
            cout << "Введите желаемый цвет фона (red, blue, green, yellow, white): ";
            cin >> bgColor;

            // Вызываем нашу новую функцию сохранения
            saveSettings(food, bgColor);

            setConsoleBackgroundColor(bgColor); // Применяем цвет
            cout << "Настройки сохранены!" << endl;
        }

        // Пауза, чтобы консоль не закрылась сразу
        system("pause");
        return 0;
    }
