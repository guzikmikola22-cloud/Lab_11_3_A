#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../Lab_11_3_A/Lab_11_3_A.cpp" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest113A
{
    TEST_CLASS(UnitTest113A)
    {
    public:

        // Тест 1: Перевірка сортування за середнім балом
        TEST_METHOD(TestCompare_ByAverageMark)
        {
            Student a = { "Ганжа", 1, KN, 3, 3, 3 };
            Student b = { "Батюк", 1, KN, 5, 5, 5 };

            Assert::IsTrue(compareVar15(a, b), L"Студент з меншим середнім балом має йти першим");
            Assert::IsFalse(compareVar15(b, a), L"Студент з більшим середнім балом НЕ має йти першим");
        }

        // Тест 2: Перевірка сортування за оцінкою з математики (при однакових середніх балах)
        TEST_METHOD(TestCompare_ByMathMark)
        {
            Student a = { "Ганжа", 1, KN, 5, 3, 4 };
            Student b = { "Батюк", 1, KN, 3, 5, 4 };

            Assert::IsTrue(compareVar15(a, b), L"При однаковому середньому балі сортуємо за оцінкою з математики");
        }

        // Тест 3: Перевірка сортування за прізвищем (при однакових оцінках)
        TEST_METHOD(TestCompare_ByLastName)
        {
            Student a = { "Батюк", 1, KN, 4, 4, 4 };
            Student b = { "Гузик", 1, KN, 4, 4, 4 };

            Assert::IsTrue(compareVar15(a, b), L"При однакових оцінках сортуємо за прізвищем в алфавітному порядку");
        }
    };
}