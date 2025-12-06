#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include "../LB12/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MyProjectTests
{
	TEST_CLASS(FileProcessingTests)
	{
	public:

		TEST_METHOD(Test_ProcessFile_CorrectlyFindsMinAndMax)
		{
			std::string tempInput = "test_input.bin";
			std::string tempOutput = "test_output.bin";

			std::ofstream fGen(tempInput, std::ios::binary);
			int testData[] = { 10, -50, 25, 100, 0 };
			for (int num : testData) {
				fGen.write(reinterpret_cast<const char*>(&num), sizeof(num));
			}
			fGen.close();
			processFile(tempInput, tempOutput);

			std::ifstream fRes(tempOutput, std::ios::binary);

			int actualMin, actualMax;
			bool readSuccess1 = (bool)fRes.read(reinterpret_cast<char*>(&actualMin), sizeof(actualMin));
			bool readSuccess2 = (bool)fRes.read(reinterpret_cast<char*>(&actualMax), sizeof(actualMax));
			fRes.close();

			Assert::IsTrue(readSuccess1, L"Не вдалося прочитати перше число (Min) з файлу результатів.");
			Assert::IsTrue(readSuccess2, L"Не вдалося прочитати друге число (Max) з файлу результатів.");

			Assert::AreEqual(-50, actualMin, L"Мінімальне значення неправильне.");
			Assert::AreEqual(100, actualMax, L"Максимальне значення неправильне.");

			remove(tempInput.c_str());
			remove(tempOutput.c_str());
		};
	};
}