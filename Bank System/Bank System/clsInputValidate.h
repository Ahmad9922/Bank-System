#pragma once
#include <iostream>
#include "clsDate.h"

class clsInputValidate
{

public:

	template <typename T> static bool IsPositiveNumber(T Number)
	{
		return Number > 0;
	}

	template <typename T> static bool IsNumberBetween(T N, T From, T To)
	{
		return N >= From && N <= To;
	}

	static bool IsDateBetween(clsDate Date1, clsDate From, clsDate To)
	{
		return ((clsDate::IsDate1AfterDate2(Date1, From) || clsDate::IsDate1EqualsDate2(Date1, From))
			&&
			(clsDate::IsDate1BeforeDate2(Date1, To) || clsDate::IsDate1EqualsDate2(Date1, To)))

			|| 

			((clsDate::IsDate1AfterDate2(Date1, To) || clsDate::IsDate1EqualsDate2(Date1, To))
				&&
				(clsDate::IsDate1BeforeDate2(Date1, From) || clsDate::IsDate1EqualsDate2(Date1, From)));
	}

	template <typename T> static T ReadNumber(string WrongMessage = "Invalid Number !, Please try Again : ")
	{
		T Number = 0;

		while (!(cin >> Number))
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << WrongMessage;
		}

		return Number;
	}
	
	template <typename T> static T ReadNumberBetween(T From, T To, string WrongMessage = "Invalid Number !, Please try Again : ")
	{
		T Number = 0;

		cin >> Number;

		while (cin.fail() || !IsNumberBetween <T> (Number, From, To))
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << WrongMessage;
			cin >> Number;
		}

		return Number;
	}

	template <typename T> static T ReadPositiveNumber(string WrongMessage = "Invalid Number !, Please try Again : ")
	{
		T Number = 0;
		cin >> Number;

		while (cin.fail() || !IsPositiveNumber <T> (Number))
		{
			cin.clear();
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

			cout << WrongMessage;
			cin >> Number;
		}

		return Number;
	}

	static string ReadString(string Message)
	{
		string Str = "";

		cout << Message;
		getline(cin >> ws, Str);

		return Str;
	}

	static bool IsValiDate(clsDate Date)
	{
		return clsDate::IsValiDate(Date);
	}

	static bool ReadYandN(string WrongMessage = "\nInvalid Answer !, Please try Again : ")
	{
		char Answer = ' ';
		cin >> Answer;

		while (((toupper(Answer) != 'Y') && (toupper(Answer) != 'N')))
		{
			cout << WrongMessage;
			cin >> Answer;
		}

		if (toupper(Answer) == 'Y')
			return true;

		return false;
	}

};

