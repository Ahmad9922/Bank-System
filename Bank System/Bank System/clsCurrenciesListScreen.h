#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsCurrency.h"

class clsCurrenciesListScreen : protected clsScreen
{
private:

    static void _PrintCurrencyRecordLine(clsCurrency Currency)
    {
        cout << setw(10) << left << "" << "| " << setw(30) << left << Currency.Country();
        cout << "| " << setw(5) << left << Currency.CurrencyCode();
        cout << "| " << setw(45) << left << Currency.CurrencyName();    
        cout << "| " << setw(5) << left << Currency.Rate() << endl;
    }

public:

    static void ShowCurrenciesListScreen()
    {
        vector <clsCurrency> vCurrencies = clsCurrency::GetCurrenciesList();

        string Title = "\t\t\t\t\t\t    Currencies List";
        string SubTitle = "(" + to_string(vCurrencies.size()) + ") " + "Currency";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";
        cout << setw(10) << left << "" << "| " << setw(30) << left << "Country";
        cout << "| " << setw(5) << left << "Code";
        cout << "| " << setw(45) << left << "Name";
        cout << "| " << setw(5) << left << "Rate(1$)\n";
        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";

        if (vCurrencies.size() == 0)
        {
            cout << "\n\t\t\t\tNo Currencies Available In The System \n\n";
        }
        else
        {
            for (clsCurrency& Currency : vCurrencies)
            {
                _PrintCurrencyRecordLine(Currency);
            }
        }

        cout << setw(10) << left << "" <<
            "____________________________________________________________________________________________________\n\n";
    }
};

