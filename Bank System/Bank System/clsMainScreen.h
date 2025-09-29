#pragma once
#include "clsInputValidate.h"
#include "clsClientListScreen.h"
#include <iostream>
#include "clsScreen.h"
#include "clsAddNewClientScreen.h"
#include "clsDeleteClientScreen.h"
#include "clsUpdateClientScreen.h"
#include "clsFindClientScreen.h"
#include "clsTransActionsScreen.h"
#include "clsManageUserScreen.h"
#include "clsLoginRegisterScreen.h"
#include "Global.h"
#include "clsCurrencyExchangeScreen.h"

using namespace std;

class clsMainScreen : protected clsScreen 
{

private:
	
    enum enMainMenuOptions {
        eListClient = 1, eAddNewClient = 2, eDeleteClient = 3,
        eUpdateClient = 4, eFindClient = 5, eTransActions = 6, eManageUsers = 7,
        eLoginRegisterList = 8, eCurrencyExchange = 9, eLogOut = 10
    };
	
    static short _ReadMainMenuOptions()
    { 
        cout << setw(37) << left << "" << "Chose What do You Want to do ? [1 To 10] : ";
        short MainOption = clsInputValidate::ReadNumberBetween <short> (1, 10);
        
        return MainOption;
    }

    static void _GoBackToMainMenu()
    {
        cout << "\n\t  Press Any Key To Go Back To Main Menu...";
        system("pause>0");
        ShowMainMenuScreen();
    }

    static void _ShowAllClientListScreen()
    {
        clsClientListScreen::ShowClientsListScreen();
    }

    static void _ShowAddNewClientScreen()
    {
        clsAddNewClientScreen::ShowAddNewClientScreen();
    }

    static void _ShowDeleteClientScreen()
    {
        clsDeleteClientScreen::ShowDeleteClientScreen();
    }
    
    static void _ShowUpdateClientScreen()
    {
        clsUpdateClientScreen::ShowUpdateClientScreen();
    }
    
    static void _ShowFindClientScreen()
    {
        clsFindClientScreen::ShowFindClientScreen();
    }
    
    static void _ShowTransActionsMenuScreen()
    {
        //cout << "\nTransActions Menu Screen Will be Here ....\n";
        clsTransActionsScreen::ShowTransActionsScreen();
    }
    
    static void _ShowManageMenuScreen()
    {
        //cout << "\nManage Menu Screen Will be Here ....\n";
        clsManageUserScreen::ShowManageUserMenu();
    }

    static void _ShowLoginRegisterListScreen()
    {
        //cout << "\nLogin Register List Screen Will be Here ....\n";
        clsLoginRegisterListScreen::ShowLoginRegisterListScreen();
    }
    
    static void _ShowCurrencyExchangeMainScreen()
    {
        //cout << "\nCurrency Calculator Screen Will be Here ....\n";
        clsCurrencyExchangeMainScreen::ShowCurrencyCalculatorScreen();
    }

    static void _Logout()
    {
        //cout << "\nLogout Menu Screen Will be Here ....\n";
        CurrentUser = clsUser::Find("", "");
    }

    static void _PerformMainMenuOptions(enMainMenuOptions MainMenuOptions)
    {
        system("cls");

        switch (MainMenuOptions)
        {
        case enMainMenuOptions::eListClient:
            _ShowAllClientListScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eAddNewClient:
            _ShowAddNewClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eDeleteClient:
            _ShowDeleteClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eUpdateClient:
            _ShowUpdateClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eFindClient:
            _ShowFindClientScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eTransActions:
            _ShowTransActionsMenuScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eManageUsers:
            _ShowManageMenuScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eLoginRegisterList:
            _ShowLoginRegisterListScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eCurrencyExchange:
            _ShowCurrencyExchangeMainScreen();
            _GoBackToMainMenu();
            break;
        case enMainMenuOptions::eLogOut:
            _Logout();
        }
    }

public:

	static void ShowMainMenuScreen()
	{
        system("cls");
		_DrawScreenHeader("\t\t\t\t\t\t     Main Screen");

        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t\tMain Menu Screen\n";
        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t[1] Show Client List .\n";
        cout << setw(37) << left << "" << "\t[2] Add New Client .\n";
        cout << setw(37) << left << "" << "\t[3] Delete Client .\n";
        cout << setw(37) << left << "" << "\t[4] Update Client Info .\n";
        cout << setw(37) << left << "" << "\t[5] Find Client .\n";
        cout << setw(37) << left << "" << "\t[6] TransActions .\n";
        cout << setw(37) << left << "" << "\t[7] Manage Menu .\n";
        cout << setw(37) << left << "" << "\t[8] Login Register .\n";
        cout << setw(37) << left << "" << "\t[9] Currency Exchange .\n";
        cout << setw(37) << left << "" << "\t[10] Logout .\n";
        cout << setw(37) << left << "" << "=========================================\n";

        _PerformMainMenuOptions((enMainMenuOptions)_ReadMainMenuOptions());
	}
};

