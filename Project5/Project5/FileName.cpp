#include <iostream>
using namespace std;

class CurrencyConverter {
private:
    double exchangeRate; // Текущий курс валюты к рублю
    double amount;       // Внутренняя переменная суммы

public:
    // Конструктор
    CurrencyConverter() : exchangeRate(1.0), amount(0.0) {}

    // setRate(rate) — установить курс
    void setRate(double rate) {
        if (rate < 0) {
            exchangeRate = 1.0;
        }
        else {
            exchangeRate = rate;
        }
    }

    // Установка суммы во внутреннюю переменную
    void setAmount(double a) {
        amount = a;
    }

    // convertToRub — конвертировать в рубли (умножение)
    double convertToRub(double val) {
        if (val < 0) {
            return 0;
        }
        return val * exchangeRate;
    }

    // convertFromRub — конвертировать из рублей (деление)
    double convertFromRub(double val) {
        if (val < 0) {
            return 0.0;
        }
        return val / exchangeRate;
    }

    // getRate() — вернуть текущий курс
    double getRate() {
        return exchangeRate;
    }
};

int main() {
    setlocale(0, ""); // Включаем русский язык

    CurrencyConverter converter;
    double inputRate;
    cout << "    КОНВЕРТЕР ВАЛЮТ" << endl;

    // --- 1. Установка курса ---
    cout << "\n--- Установка курса ---" << endl;
    cout << "Введите текущий курс валюты (например, 80.05): ";
    cin >> inputRate;

    converter.setRate(inputRate);
    cout << "Установлен курс: 1 ед. валюты = " << converter.getRate() << " RUB" << endl;

    // --- 2. Конвертация в рубли (Ввод пользователя) ---
    cout << "\n--- Конвертация в рубли ---" << endl;

    double amountInCurrency;
    cout << "Введите сумму в валюте: ";
    cin >> amountInCurrency;

    converter.setAmount(amountInCurrency);
    double resultRub = converter.convertToRub(amountInCurrency);

    // Проверка результата на отрицательное значение
    if (resultRub < 0) {
        cout << "Ошибка: Результат в рублях отрицательный!" << endl;
    }
    else {
        cout << "Результат в рублях: " << resultRub << endl;
    }

    // --- 3. Конвертация из рублей (Ввод пользователя) ---
    cout << "\n--- Конвертация из рублей ---" << endl;

    double amountInRub;
    cout << "Введите сумму в рублях: ";
    cin >> amountInRub;

    double resultCurrency = converter.convertFromRub(amountInRub);

    // Проверка результата на отрицательное значение для валюты
    if (resultCurrency < 0) {
        cout << "Ошибка: Результат в валюте отрицательный!" << endl;
    }
    else {
        cout << "Результат в валюте: " << resultCurrency << endl;
    }

    // --- 4. Дополнительные примеры ---
    cout << "\n--- Проверка отрицательных чисел ---" << endl;
    cout << "Попытка перевести -100 валюты в рубли:" << endl;
    converter.convertToRub(-100);

    return 0;
}
