#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"

using namespace std;

class clsCurrency
{
private:

	enum enMode { EmptyMode = 1, UpdateMode = 2};
	enMode _Mode;

	string _Country;
	string _CurrencyCode;
	string _CurrencyName;
	float _Rate;

	static clsCurrency _ConvertLineToCurrencytObject(string strLine, string Sprating = "#//#")
	{
		vector <string> vCurrencyData = clsString::Split(strLine, Sprating);

		return clsCurrency(UpdateMode, vCurrencyData[0], vCurrencyData[1], vCurrencyData[2],
			 stof(vCurrencyData[3]));
	}

	static vector <clsCurrency> _LoadCurrenciesDataFromFile()
	{
		vector <clsCurrency> vCurrencies;

		fstream CurrenciesFile;

		CurrenciesFile.open("Currencies.text", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line = "";

			while (getline(CurrenciesFile, Line))
			{
				vCurrencies.push_back(_ConvertLineToCurrencytObject(Line));
			}

			CurrenciesFile.close();
		}

		return vCurrencies;
	}

	string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Sprating = "#//#")
	{
		string stCurrencyRecord = "";

		stCurrencyRecord += Currency.Country() + Sprating;
		stCurrencyRecord += Currency.CurrencyCode() + Sprating;
		stCurrencyRecord += Currency.CurrencyName() + Sprating;
		stCurrencyRecord += to_string(Currency.Rate()) + Sprating;

		return stCurrencyRecord;
	}

	void _SaveCurrenciesDataInFile(vector <clsCurrency> vCurrencyData)
	{
		fstream CurrenciesFile;

		CurrenciesFile.open("Currencies.text", ios::out);

		if (CurrenciesFile.is_open())
		{
			for (clsCurrency& C : vCurrencyData)
			{
				CurrenciesFile << _ConvertCurrencyObjectToLine(C) << endl;
			}

			CurrenciesFile.close();
		}
	}

	void _Update()
	{
		vector <clsCurrency> vCurrencies;
		vCurrencies = _LoadCurrenciesDataFromFile();

		for (clsCurrency& C : vCurrencies)
		{
			if (C.CurrencyCode() == CurrencyCode())
			{
				C = *this;
				break;
			}
		}

		_SaveCurrenciesDataInFile(vCurrencies);
	}

	static clsCurrency _GetEmptyCurrencyObject()
	{
		return clsCurrency(EmptyMode, "", "", "", 0);
	}

public:

	clsCurrency(enMode Mode, string Country, string CurrencyCode, string CurrencyName, float Rate)
	{
		_Mode = Mode;

		_Country = Country;
		_CurrencyCode = CurrencyCode;
		_CurrencyName = CurrencyName;
		_Rate = Rate;
	}

	bool IsEmpty()
	{
		return (_Mode == EmptyMode);
	}

	string Country()
	{
		return _Country;
	}

	string CurrencyCode()
	{
		return _CurrencyCode;
	}

	string CurrencyName()
	{
		return _CurrencyName;
	}

	bool UpdateRate(float NewRate)
	{
		if (IsEmpty())
		{
			return false;
		}

		_Rate = NewRate;
		_Update();
		return true;
	}

	float Rate()
	{
		return _Rate;
	}

	static clsCurrency FindByCode(string CurrencyCode)
	{
		CurrencyCode = clsString::UpperAllString(CurrencyCode);

		fstream CurrenciesFile;

		CurrenciesFile.open("Currencies.text", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line = "";

			while (getline(CurrenciesFile, Line))
			{
				clsCurrency Currencies = _ConvertLineToCurrencytObject(Line);

				if (Currencies.CurrencyCode() == CurrencyCode)
				{
					CurrenciesFile.close();
					return Currencies;
				}
			}

			CurrenciesFile.close();
		}

		return _GetEmptyCurrencyObject();
	}

	static clsCurrency FindByCountry(string Country)
	{
		Country = clsString::UpperAllString(Country);

		fstream CurrenciesFile;

		CurrenciesFile.open("Currencies.text", ios::in);

		if (CurrenciesFile.is_open())
		{
			string Line = "";

			while (getline(CurrenciesFile, Line))
			{
				clsCurrency Currencies = _ConvertLineToCurrencytObject(Line);

				if (clsString::UpperAllString(Currencies.Country()) == Country)
				{
					CurrenciesFile.close();
					return Currencies;
				}
			}

			CurrenciesFile.close();
		}

		return _GetEmptyCurrencyObject();
	}

	static bool IsCurrencyExist(string CurrencyCode)
	{
		clsCurrency Currency = FindByCode(CurrencyCode);

		return !Currency.IsEmpty();
	}

	static vector <clsCurrency> GetCurrenciesList()
	{
		return _LoadCurrenciesDataFromFile();
	}

	float CurrencyExchangeToUSD(float Amount)
	{
		return Amount / Rate();
	}

	float CurrencyExchange(float Amount, clsCurrency Currency)
	{
		if (Currency.CurrencyCode() == "USD")
		{
			return CurrencyExchangeToUSD(Amount);
		}
		else
		{
			return (CurrencyExchangeToUSD(Amount)) * Currency.Rate();
		}
	}
};

