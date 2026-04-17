#include "pch.h"
#include "CppUnitTest.h"
#include "../Goods.h" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:

		TEST_METHOD(TestGoodsInitializationAndCost)
		{
			Goods g(10.5, 2);
			Assert::AreEqual(10.5, g.getFirst());
			Assert::AreEqual(2, g.getSecond());
			Assert::AreEqual(21.0, g.cost());
		}

		TEST_METHOD(TestPriceExceptionThrow)
		{
			Goods g;
			auto func = [&] { g.setFirst(-5.0); };
			Assert::ExpectException<PriceException>(func);
		}

		TEST_METHOD(TestQuantityExceptionPointerThrow)
		{
			Goods g;
			auto func = [&] { g.setSecond(0); };
			Assert::ExpectException<QuantityException*>(func);
		}

		TEST_METHOD(TestBadExceptionFromMakeGoods)
		{
			auto func = [&] { makeGoods(0, 0); };

			Assert::ExpectException<std::bad_exception>(func);
		}

		TEST_METHOD(TestPrefixIncrement)
		{
			Goods g(5.0, 3);
			++g;
			Assert::AreEqual(6.0, g.getFirst());
			Assert::AreEqual(3, g.getSecond());
		}

		TEST_METHOD(TestDecrementCausingException)
		{
			Goods g(0.5, 5);
			auto func = [&] { --g; };

			Assert::ExpectException<PriceException>(func);
		}
	};
}