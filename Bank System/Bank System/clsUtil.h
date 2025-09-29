#pragma once
#include <iostream>
#include "clsDate.h"

using namespace std;

class clsUtil
{

public:

	enum enCharType {SmallChar = 1, CapitalCahr = 2, Digit = 3, SpecialChar = 4, MixChars = 5};

	static void Srand()
	{
		srand((unsigned)time(NULL));
	}

	static int RandomNumber(int From, int To)
	{
		//Function to generate a random number
		int randNum = rand() % (To - From + 1) + From;

		return randNum;
	}

	static char GetRandomChar(enCharType CharType)
	{
		if (CharType == MixChars)
		{
			CharType = (enCharType)RandomNumber(1, 3);
		}
	
		switch (CharType)
		{
		case SmallChar:
			return (char)RandomNumber(65, 90);

		case CapitalCahr:
			return (char)RandomNumber(97, 122);

		case Digit:
			return (char)RandomNumber(48, 57);

		case SpecialChar:
			return (char)RandomNumber(33, 47);

		default:
			return (char)RandomNumber(65, 90);
		}
	}

	static string GetRandomWord(enCharType CharType, short Lentgh)
	{
		string Word = "";

		for (int i = 1; i <= Lentgh; i++)
		{
			Word = Word + GetRandomChar(CharType);
		}

		return Word;
	}

	static string GetRandomKey(enCharType CharType, short length)
	{
		string Key = "";

		for (int i = 1; i <= length; i++)
		{
			if (i == length)
			{
				Key = Key + GetRandomWord(CharType, 4);
				return Key;
			}

			Key = Key + GetRandomWord(CharType, 4) + "-";
		}

		return Key;
	}

	static string GetRandomKeys(enCharType CharType, short length)
	{
		for (int i = 1; i <= length; i++)
		{
			cout << GetRandomKey(CharType, length) << endl;
		}
	}

	void Swap(int& Num1, int& Num2)
	{
		int Temp;

		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}

	void Swap(double& Num1, double& Num2)
	{
		double Temp;

		Temp = Num1;
		Num1 = Num2;
		Num2 = Temp;
	}

	void Swap(bool& A, bool& B)
	{
		bool Temp;

		Temp = A;
		A = B;
		B = Temp;
	}

	void Swap(char& C1, char& C2)
	{
		bool Temp;

		Temp = C1;
		C1 = C2;
		C2 = Temp;
	}

	void Swap(string& S1, string& S2)
	{
		string Temp;

		Temp = S1;
		S1 = S2;
		S2 = Temp;
	}

	void Swap(clsDate& Date1, clsDate& Date2)
	{
		clsDate Temp;

		Temp = Date1;
		Date1 = Date2;
		Date2 = Temp;
	}

	static void FillArrayWithRandomNumbers(int Elements[100], int NumberOfElements, int From, int To)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			Elements[i] = RandomNumber(From, To);
		}
	}

	static void FillArrayWithRandomWords(string Elements[100], int NumberOfElements, enCharType CharType, short Wordlength)
	{
		for (short i = 0; i < NumberOfElements; i++)
		{
			Elements[i] = GetRandomWord(CharType, Wordlength);
		}
	}

	static void FillArrayWithRandomKeys(string Elements[100], int NumberOfElements, enCharType CharType)
	{
		for (short i = 0; i < NumberOfElements; i++)
		{
			Elements[i] = GetRandomKey(CharType, 4);
		}
	}

	void Shuffle(int Elements[100], int NumberOfElements)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			Swap(Elements[RandomNumber(1, NumberOfElements) - 1], Elements[RandomNumber(1, NumberOfElements) - 1]);
		}
	}

	void Shuffle(string Elements[100], int NumberOfElements)
	{
		for (int i = 0; i < NumberOfElements; i++)
		{
			Swap(Elements[RandomNumber(1, NumberOfElements) - 1], Elements[RandomNumber(1, NumberOfElements) - 1]);
		}
	}

	static string Encryption(string Text, short EncryptionKey = 3)
	{
		for (int i = 0; i < Text.length(); i++)
		{
			Text[i] = char((int)Text[i] + EncryptionKey);
		}

		return Text;
	}

	static string Decryption(string Text, short EncryptionKey = 3)
	{
		for (int i = 0; i < Text.length(); i++)
		{
			Text[i] = char((int)Text[i] - EncryptionKey);
		}

		return Text;
	}

	string Tabs(short Number)
	{
		string Tabs = "";

		for (short i = 0; i < Number; i++)
		{
			Tabs = Tabs + "\t";
		}

		return Tabs;
	}

	static string NumberToText(long long int Number)
	{
		if (Number == 0)
		{
			return "";
		}

		if (Number >= 1 && Number <= 19)
		{
			string arr[] = { "", "One", "Tow", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten",
			"Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen",
			"Sixteen", " Seventeen", "Eighteen", "Nineteen" };

			return arr[Number];
		}

		if (Number >= 20 && Number <= 99)
		{
			string arr[] = { "", "", "Twenty", "Thirty", "Fourty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety" };

			return arr[Number / 10] + " " + NumberToText(Number % 10);
		}

		if (Number >= 100 && Number <= 999)
		{
			return NumberToText(Number / 100) + " Hundred " + NumberToText(Number % 100);
		}

		if (Number >= 1000 && Number <= 999999)
		{
			return NumberToText(Number / 1000) + " Thousand " + NumberToText(Number % 1000);
		}

		if (Number >= 1000000 && Number <= 999999999)
		{
			return NumberToText(Number / 1000000) + " Million " + NumberToText(Number % 1000000);
		}

		if (Number >= 1000000000 && Number <= 999999999999)
		{
			return NumberToText(Number / 1000000000) + " Billion " + NumberToText(Number % 1000000000);
		}
	}
};

