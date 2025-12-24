#include <iostream>
#include <cmath>
#include <clocale> // Для setlocale
#include <stdexcept> // Для std::invalid_argument

using namespace std;

struct VolumeCalculator {
    static double pyramidVolume(double baseArea, double height)
    {
        if (baseArea < 0 || height < 0) {
            throw invalid_argument("Размеры пирамиды не могут быть отрицательными (S или h < 0).");
        }
        return (1.0 / 3.0) * baseArea * height;
    }

    static double ellipsoidVolume(double a, double b, double c)
    {
        if (a < 0 || b < 0 || c < 0) {
            throw invalid_argument("Полуоси эллипсоида не могут быть отрицательными.");
        }
        return (4.0 / 3.0) * 3.141 * a * b * c;
    }

    static double prismVolume(double baseArea, double height)
    {
        if (baseArea < 0 || height < 0) {
            throw invalid_argument("Размеры призмы не могут быть отрицательными (S или h < 0).");
        }
        return baseArea * height;
    }

    static double torusVolume(double majorRadius, double minorRadius)
    {
        if (majorRadius < 0 || minorRadius < 0) {
            throw invalid_argument("Радиусы тора не могут быть отрицательными.");
        }
        return 2.0 * pow(3.141, 2) * majorRadius * pow(minorRadius, 2);
    }
};

int main()
{
    setlocale(LC_ALL, ""); // Включаем русский язык в консоли

    double baseS, h;
    double axisA, axisB, axisC;
    double bigR, smallR;

    try {
        // --- Ввод данных для Пирамиды и Призмы ---
        cout << "--- Пирамида и Призма ---" << endl;
        cout << "Введите площадь основания: ";
        cin >> baseS;
        cout << "Введите высоту (h): ";
        cin >> h;

        // --- Ввод данных для Эллипсоида ---
        cout << "\n--- Эллипсоид ---" << endl;
        cout << "Введите полуось A: ";
        cin >> axisA;
        cout << "Введите полуось B: ";
        cin >> axisB;
        cout << "Введите полуось C: ";
        cin >> axisC;

        // --- Ввод данных для Тора ---
        cout << "\n--- Тор ---" << endl;
        cout << "Введите большой радиус: ";
        cin >> bigR;
        cout << "Введите малый радиус: ";
        cin >> smallR;

        cout << "\n================ РЕЗУЛЬТАТЫ ================" << endl;

        // Вычисления и вывод
        // Если хоть одна функция выбросит исключение, выполнение прервется 
        // и перейдет в блок catch.

        double pyVol = VolumeCalculator::pyramidVolume(baseS, h);
        cout << "Объём пирамиды (S=" << baseS << ", h=" << h << "): "
            << pyVol << endl;

        double elVol = VolumeCalculator::ellipsoidVolume(axisA, axisB, axisC);
        cout << "Объём эллипсоида (a=" << axisA << ", b=" << axisB << ", c=" << axisC << "): "
            << elVol << endl;

        double prVol = VolumeCalculator::prismVolume(baseS, h);
        cout << "Объём призмы (S=" << baseS << ", h=" << h << "): "
            << prVol << endl;

        double torVol = VolumeCalculator::torusVolume(bigR, smallR);
        cout << "Объём тора (R=" << bigR << ", r=" << smallR << "): "
            << torVol << endl;

    }
    catch (const invalid_argument& e) {
        // Перехват ошибки и вывод сообщения красным (cerr - поток ошибок)
        cerr << "\n!!! ОШИБКА ВЫЧИСЛЕНИЙ !!!" << endl;
        cerr << "Причина: " << e.what() << endl;
    }
    catch (...) {
        // На случай других непредвиденных ошибок
        cerr << "\n!!! ПРОИЗОШЛА НЕИЗВЕСТНАЯ ОШИБКА !!!" << endl;
    }

    // Очистка буфера перед ожиданием нажатия клавиши
    cin.ignore();
    getchar();

    return 0;
}
