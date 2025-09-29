#pragma once
#include "clsInputValidate.h"
#include <iostream>
#include "clsScreen.h"
#include "clsMainScreen.h"
#include "clsDepositScreen.h"
#include "clsWithdrawScreen.h"
#include "clsTotalBalancesScreen.h"
#include "clsTransferScreen.h"
#include "clsTransferLogScreen.h"

class clsTransActionsScreen : protected clsScreen
{
private:

    enum enCurrencyOptions {
        eDeposit = 1, eWithDraw = 2, eTotalBalane = 3, eTransfer = 4, eTransferLog = 5, eMainMenu = 6
    };

    static short _ReadTranActionOptions()
    {
        cout << setw(37) << left << "" << "Chose What do You Want to do ? [1 To 6] : ";
        short TranActionOption = clsInputValidate::ReadNumberBetween <short> (1, 6);

        return TranActionOption;
    }

    static void _GoBackToTransActionMenu()
    {
        cout << "\nPress Any Key To Go Back To TransAction Menu...";
        system("pause>0");
        ShowTransActionsScreen();
    }

    static void _ShowDepositScreen()
    {
        //cout << "\nDeposit Screen Will be Here ....\n";
        clsDepositScreen::ShowDepositScreen();
    }
    
    static void _ShowWithdrawScreen()
    {
        //cout << "\nWithdraw Screen Will be Here ....\n";
        clsWithdrawScreen::ShowWithdrawScreen();
    }
    
    static void _ShowTotalBalanceScreen()
    {
        //cout << "\nTotal Balance Screen Will be Here ....\n";
        clsTotalBalancesScreen::ShowTotalBalanceScreen();
    }

    static void _ShowTransferScreen()
    {
        //cout << "\nTransfer Screen Will be Here ....\n";
        clsTransferScreen::ShowTransferScreen();
    }

    static void _ShowTransferLogScreen()
    {
        //cout << "\nTransfer Log Screen Will be Here ....\n";
        clsTransferLogScreen::ShowTransferLogListScreen();
    }

    static void _PerformTransActionsOptions(enCurrencyOptions TranActionsOptions)
    {
        switch (TranActionsOptions)
        {
        case enCurrencyOptions::eDeposit:
            system("cls");
            _ShowDepositScreen();
            _GoBackToTransActionMenu();
            break;
        case enCurrencyOptions::eWithDraw:
            system("cls");
            _ShowWithdrawScreen();
            _GoBackToTransActionMenu();
            break;
        case enCurrencyOptions::eTotalBalane:
            system("cls");
            _ShowTotalBalanceScreen();
            _GoBackToTransActionMenu();
            break;
        case enCurrencyOptions::eTransfer:
            system("cls");
            _ShowTransferScreen();
            _GoBackToTransActionMenu();
            break;
        case enCurrencyOptions::eTransferLog:
            system("cls");
            _ShowTransferLogScreen();
            _GoBackToTransActionMenu();
            break;
        case enCurrencyOptions::eMainMenu:
        {
            // do nothing here the main screen will handle it :-);
        }

        }
    }

public:

    static void ShowTransActionsScreen()
    {
        if (!_CheckAccessRights(clsUser::pTranactions))
        {
            return;
        }

        system("cls");
        _DrawScreenHeader("\t\t\t\t\t\tTransActions Screen");

        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t\tTransActions Menu Screen\n";
        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t[1] Deposit .\n";
        cout << setw(37) << left << "" << "\t[2] Withdraw .\n";
        cout << setw(37) << left << "" << "\t[3] Total Balance .\n";
        cout << setw(37) << left << "" << "\t[4] Transfer .\n";
        cout << setw(37) << left << "" << "\t[5] Transfer Log .\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu .\n";
        cout << setw(37) << left << "" << "=========================================\n";

        _PerformTransActionsOptions((enCurrencyOptions)_ReadTranActionOptions());
    }
};

