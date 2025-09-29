#pragma once
#include "clsInputValidate.h"
#include <iostream>
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsCurrenciesListScreen.h"
#include "clsFindCurrencyScreen.h"
#include "clsUpdateRateScreen.h"
#include "clsCurrencyCalculatorScreen.h"

class clsCurrencyExchangeMainScreen : protected clsScreen
{
private:

    enum enCurrencyOptions {
        eListCurrencies = 1, eFindCurrency = 2, eUpdateRate = 3, eCurrencyCalculator = 4, eMainMenu = 5
    };

    static short _ReadCurrencyOptions()
    {
        cout << setw(37) << left << "" << "Chose What do You Want to do ? [1 To 5] : ";
        short CurrencyOptions = clsInputValidate::ReadNumberBetween <short>(1, 5);

        return CurrencyOptions;
    }

    static void _GoBackToCurrencyMenu()
    {
        cout << "\nPress Any Key To Go Back To TransAction Menu...";
        system("pause>0");
        ShowCurrencyCalculatorScreen();
    }

    static void _ShowListCurrenciesScreen()
    {
        //cout << "\nList Currencies Screen Will be Here ....\n";
        clsCurrenciesListScreen::ShowCurrenciesListScreen();
    }

    static void _ShowFindCurrencyScreen()
    {
        //cout << "\nFind Currency Screen Will be Here ....\n";
        clsFindCurrencyScreen::ShowFindCurrencyScreen();
    }

    static void _ShowUpdateCurrencyScreen()
    {
        //cout << "\nUpdate Currency Screen Will be Here ....\n";
        clsUpdateRateScreen::ShowUpdateRateScreen();
    }

    static void _ShowCurrencyCalculatorScreen()
    {
        //cout << "\nCurrency Calculator Screen Will be Here ....\n";
        clsCurrencyCalculatorScreen::ShowCurrencyCalculatorScreen();
    }

    static void _PerformCurrencyOptions(enCurrencyOptions CurrencyOptions)
    {
        switch (CurrencyOptions)
        {
        case enCurrencyOptions::eListCurrencies:
            system("cls");
            _ShowListCurrenciesScreen();
            _GoBackToCurrencyMenu();
            break;
        case enCurrencyOptions::eFindCurrency:
            system("cls");
            _ShowFindCurrencyScreen();
            _GoBackToCurrencyMenu();
            break;
        case enCurrencyOptions::eUpdateRate:
            system("cls");
            _ShowUpdateCurrencyScreen();
            _GoBackToCurrencyMenu();
            break;
        case enCurrencyOptions::eCurrencyCalculator:
            system("cls");
            _ShowCurrencyCalculatorScreen();
            _GoBackToCurrencyMenu();
            break;
        case enCurrencyOptions::eMainMenu:
        {
            // do nothing here the main screen will handle it :-);
        }

        }
    }

public:

    static void ShowCurrencyCalculatorScreen()
    {
      /*  if (!_CheckAccessRights(clsUser::pTranactions))
        {
            return;
        }*/

        system("cls");
        _DrawScreenHeader("\t\t\t\t\t    Currency Exhange Main Screen");

        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t\tCurrency Exhange Menu\n";
        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Currencies .\n";
        cout << setw(37) << left << "" << "\t[2] Find Currency .\n";
        cout << setw(37) << left << "" << "\t[3] Update Rate .\n";
        cout << setw(37) << left << "" << "\t[4] Currency Calculator .\n";
        cout << setw(37) << left << "" << "\t[5] Main Menu .\n";
        cout << setw(37) << left << "" << "=========================================\n";

        _PerformCurrencyOptions((enCurrencyOptions)_ReadCurrencyOptions());
    }
};

