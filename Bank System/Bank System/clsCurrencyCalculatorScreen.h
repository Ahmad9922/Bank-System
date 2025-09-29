#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include "clsScreen.h"

class clsCurrencyCalculatorScreen : protected clsScreen
{
private:

    static void _PrintCurrncy(clsCurrency Currency, string Title = "Currency Card")
    {
        cout << Title << endl;
        cout << "\n___________________";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$)   : " << Currency.Rate();
        cout << "\n___________________\n";
    }

    static clsCurrency _GetCurrency(string Message)
    {
        string CurrencyCode = clsInputValidate::ReadString(Message);

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            CurrencyCode = clsInputValidate::ReadString("Invalid Currency Code, Please Try Again : ");
        }

        clsCurrency CurrencyFrom =
            clsCurrency::FindByCode(CurrencyCode);

        return CurrencyFrom;
    }

    static void _PrintCalculationResult(float Amount, clsCurrency CurrencyFrom, clsCurrency CurrencyTo)
    {
        float ExchangeAmount = CurrencyFrom.CurrencyExchangeToUSD(Amount);

        _PrintCurrncy(CurrencyFrom, "\nConvert From :");
        cout << endl << Amount << " " << CurrencyFrom.CurrencyCode() << " = "
            << ExchangeAmount << " " << "USD" << endl;

        if (CurrencyTo.CurrencyCode() == "USD")
        {
            return;
        }

        cout << "\nConverting From USD To : \n";
        _PrintCurrncy(CurrencyTo, "\nTo :");

        ExchangeAmount = CurrencyFrom.CurrencyExchange(Amount, CurrencyTo);

        cout << endl << Amount << " " << CurrencyFrom.CurrencyCode() << " = "
            << ExchangeAmount << " " << CurrencyTo.CurrencyCode() << endl;
    }

    static void _CurrencyCalculator()
    {
        clsCurrency CurrencyFrom =
           _GetCurrency("\nPlease Enter Currency1 Code : ");

        clsCurrency CurrencyTo =
          _GetCurrency("\nPlease Enter Currency2 Code : ");

        cout << "\nEnter Amount To Exchange : ";
        float Amount = clsInputValidate::ReadNumber <float>();

        float ExchangeAmount = CurrencyFrom.CurrencyExchange(Amount, CurrencyTo);

        _PrintCalculationResult(Amount, CurrencyFrom, CurrencyTo);
    }

public:

    static void ShowCurrencyCalculatorScreen()
    {
        do
        {
            system("cls");
            _DrawScreenHeader("\t\t\t\t\t\tCurrency Calculator Screen");
            _CurrencyCalculator();

            cout << "\nDo You Want To Perform Another Calculation ? Y/N : ";

        } while (clsInputValidate::ReadYandN());
       
        
    }
};

