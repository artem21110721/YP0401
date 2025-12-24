#include "pch.h"
#include "CppUnitTest.h"
#include <stdexcept>
#include "H:\УП 04.01\Project1\Project1\FileName.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(ArrayOperationsTests)
	{
	public:

		// Тест 1: Проверка конструктора с данными
		TEST_METHOD(TestConstructorValid)
		{
			double input[] = { 1.1, 2.2, 3.3 };
			ArrayOperations arr(input, 3);

			Assert::AreEqual(3, arr.size);
			Assert::AreEqual(1.1, arr.data[0]);
			Assert::AreEqual(3.3, arr.data[2]);
		}

		// Тест 2: Проверка исключения при отрицательном размере (конструктор)
		TEST_METHOD(TestConstructorNegativeSize)
		{
			auto func = [] { ArrayOperations arr(-5); };
			Assert::ExpectException<std::invalid_argument>(func);
		}

		// Тест 3: Проверка исключения при Null Pointer
		TEST_METHOD(TestConstructorNullPointer)
		{
			auto func = [] { ArrayOperations arr(nullptr, 5); };
			Assert::ExpectException<std::invalid_argument>(func);
		}

		// Тест 4: Умножение на скаляр
		TEST_METHOD(TestMultiplyByScalar)
		{
			double input[] = { 2.0, 4.0 };
			ArrayOperations arr(input, 2);

			arr.multiplyByScalar(3.0);

			// Используем дельту 0.0001 для сравнения double
			Assert::AreEqual(6.0, arr.data[0], 0.0001);
			Assert::AreEqual(12.0, arr.data[1], 0.0001);
		}

		// Тест 5: Сложение массивов разной длины
		TEST_METHOD(TestAddArraysDifferentSizes)
		{
			double d1[] = { 1, 2 };
			double d2[] = { 3, 4, 5 };
			ArrayOperations a1(d1, 2);
			ArrayOperations a2(d2, 3);

			ArrayOperations sum = a1.addArrays(a2);

			Assert::AreEqual(3, sum.size); // Размер должен быть по большему
			Assert::AreEqual(4.0, sum.data[0], 0.0001); // 1 + 3
			Assert::AreEqual(6.0, sum.data[1], 0.0001); // 2 + 4
			Assert::AreEqual(5.0, sum.data[2], 0.0001); // 0 (нет элемента) + 5
		}

		// Тест 6: Вычисление произведения
		TEST_METHOD(TestCalculateProduct)
		{
			double input[] = { 2.0, 3.0, 4.0 };
			ArrayOperations arr(input, 3);

			double result = arr.calculateProduct();
			Assert::AreEqual(24.0, result, 0.0001);
		}

		// Тест 7: Исключение при произведении пустого массива
		TEST_METHOD(TestCalculateProductEmpty)
		{
			ArrayOperations arr(0);
			auto func = [&] { arr.calculateProduct(); };
			Assert::ExpectException<std::runtime_error>(func);
		}

		// Тест 8: Медиана (нечетное количество элементов)
		TEST_METHOD(TestMedianOdd)
		{
			// Массив: 5, 1, 3 -> Сортировка: 1, 3, 5 -> Медиана 3
			double input[] = { 5.0, 1.0, 3.0 };
			ArrayOperations arr(input, 3);

			Assert::AreEqual(3.0, arr.findMedian(), 0.0001);
		}

		// Тест 9: Медиана (четное количество элементов)
		TEST_METHOD(TestMedianEven)
		{
			// Массив: 1, 2, 3, 4 -> Сортировка: 1, 2, 3, 4 -> Медиана (2+3)/2 = 2.5
			double input[] = { 1.0, 4.0, 2.0, 3.0 };
			ArrayOperations arr(input, 4);

			Assert::AreEqual(2.5, arr.findMedian(), 0.0001);
		}

		// Тест 10: Глубокое копирование (Deep Copy)
		// Проверяем, что конструктор копирования создает новый массив, а не копирует указатель
		TEST_METHOD(TestDeepCopy)
		{
			double input[] = { 10.0 };
			ArrayOperations original(input, 1);

			// Вызов конструктора копирования
			ArrayOperations copy = original;

			// Меняем копию
			copy.data[0] = 999.0;

			// Оригинал должен остаться прежним
			Assert::AreEqual(10.0, original.data[0], 0.0001);
			Assert::AreEqual(999.0, copy.data[0], 0.0001);
		}
	};
}
