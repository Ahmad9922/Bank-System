#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsCurrency.h"
#include "clsScreen.h"

class clsFindCurrencyScreen : protected clsScreen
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

    static void _ShowResult(clsCurrency Currency)
    {
        if (!Currency.IsEmpty())
        {
            cout << "\nCurrency Found :-)\n";
            _PrintCurrncy(Currency);
        }
        else
        {
            cout << "\nCurrency Not Found :-)\n";
        }
    }

public:

    static void ShowFindCurrencyScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\Find Currency Screen");

        
        cout << "\nFind By : [1] Code or [2] Country : ";
        short Answer = clsInputValidate::ReadNumberBetween <short>(1, 2);

        if (Answer == 1)
        {
            clsCurrency Currency = 
                clsCurrency::FindByCode(clsInputValidate::ReadString("\nPlease Enter CurrencyCode : "));
            _ShowResult(Currency);
        }
        else
        {
            clsCurrency Currency = 
                clsCurrency::FindByCountry(clsInputValidate::ReadString("\nPlease Enter Country : "));
            _ShowResult(Currency);
         
        }
    }
};

