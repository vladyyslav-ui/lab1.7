#include "pch.h"
#include "CppUnitTest.h"
#include "..\pr1.7\Date.h"
#include "..\pr1.7\Account.h"
#include "..\pr1.7\Date.cpp"
#include "..\pr1.7\Account.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(DateTests)
    {
    public:

        TEST_METHOD(TestDateValidation)
        {
            Date d1, d2;
            Assert::IsTrue(d1.Init(2024, 2, 29));  
            Assert::IsFalse(d2.Init(2023, 2, 29));
            Assert::IsTrue(d2.Init(2023, 2, 28)); 
        }

        TEST_METHOD(TestDateFromString)
        {
            Date d3;
            Assert::IsTrue(d3.Init("2004.08.31"));
            Assert::AreEqual(2004u, d3.GetYear()); 
            Assert::AreEqual(8u, d3.GetMonth());
            Assert::AreEqual(31u, d3.GetDay());
        }

        TEST_METHOD(TestDaysBetween)
        {
            Date d4, d5;
            d4.Init(2023, 1, 1);
            d5.Init(2023, 1, 10);
            Assert::AreEqual(9, d4.DaysBetween(d5));
        }
    };

    TEST_CLASS(AccountTests)
    {
    public:

        TEST_METHOD(TestDepositAndWithdraw)
        {
            Account acc;
            Date openDate;
            openDate.Init(2023, 5, 1);
            Assert::IsTrue(acc.Init("Шевченко", "UA123", openDate, 10.0, 1000.0));

            acc.Deposit(500); 

            Assert::IsTrue(acc.Withdraw(200));  
            Assert::IsFalse(acc.Withdraw(5000)); 
        }
    };
}