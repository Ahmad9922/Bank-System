#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include "clsScreen.h"

class clsUpdateRateScreen : protected clsScreen
{
private:

    static void _PrintCurrncy(clsCurrency Currency)
    {
        cout << "\nCurrency Card :";
        cout << "\n___________________";
        cout << "\nCountry    : " << Currency.Country();
        cout << "\nCode       : " << Currency.CurrencyCode();
        cout << "\nName       : " << Currency.CurrencyName();
        cout << "\nRate(1$)   : " << Currency.Rate();
        cout << "\n___________________\n";
    }

    static void _ShowResult(clsCurrency Currency, float NewRate)
    {
        if (Currency.UpdateRate(NewRate))
        {
            cout << "\nCurrency Rate Updated Successfully :-)\n";
            _PrintCurrncy(Currency);
        }
        else
        {
            cout << "\nCurrency Rate Updated Fail :-(\n";
        }
    }

public:

    static void ShowUpdateRateScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\tUpdate Rate Screen");

       string CurrencyCode = clsInputValidate::ReadString("\nPlease Enter CurrencyCode : ");

        while (!clsCurrency::IsCurrencyExist(CurrencyCode))
        {
            CurrencyCode = clsInputValidate::ReadString("Invalid Currency Code, Please Try Again : ");
        }

        clsCurrency Currency =
            clsCurrency::FindByCode(CurrencyCode);

        _PrintCurrncy(Currency);

        cout << "\nAre You Sure You Want To Update The Rate Of This Currency ? Y/N : ";

        if (clsInputValidate::ReadYandN())
        {
            cout << "\nUpdate Currency Rate\n";
            cout << "----------------\n";

            cout << "Enter New Rate : ";
            float NewRate = clsInputValidate::ReadNumber <float>();

            _ShowResult(Currency, NewRate);
        }
    }
};

