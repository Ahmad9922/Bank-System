#pragma once
#include "clsInputValidate.h"
#include <iostream>
#include "clsScreen.h"
#include "clsListUsersScreen.h"
#include "clsAddNewUserScreen.h"
#include "clsDeleteUserScreen.h"
#include "clsUpdateUserScreen.h"
#include "clsFindUserScreen.h"

class clsManageUserScreen : protected clsScreen
{
private:

    enum enManageMenuOption {
        eListUsers = 1,
        eAddNewUsers = 2,
        eDeleteUsers = 3,
        eUpdateUsers = 4,
        eFindUsers = 5,
        eManageMenuToMainMenu = 6
    };

    static short _ReadManageUserOptions()
    {
        cout << setw(37) << left << "" << "Chose What do You Want to do ? [1 To 6] : ";
        short ManageUserOption = clsInputValidate::ReadNumberBetween <short> (1, 6);

        return ManageUserOption;
    }

    static void _GoBackToManageMenu()
    {
        cout << "\nPress Any Key To Go Back To TransAction Menu...";
        system("pause>0");
        ShowManageUserMenu();
    }

    static void _ShowListUsersScreen()
    {
        //cout << "\nList Users Screen Will be Here ....\n";
        clsListUsersScreen::ShowUsersListScreen();
    }
    
    static void _ShowAddNewUsersScreen()
    {
        //cout << "\nAdd New Users Screen Will be Here ....\n";
        clsAddNewUserScreen::ShowAddNewUserScreen();
    }
    
    static void _ShowDeleteUsersScreen()
    {
        //cout << "\nDelete Users Screen Will be Here ....\n";
        clsDeleteUserScreen::ShowDeleteUserScreen();
    }
    
    static void _ShowUpdateUsersScreen()
    {
        //cout << "\nUpdate Users Screen Will be Here ....\n";
        clsUpdateUserScreen::ShowUpdateUserScreen();
    }
    
    static void _ShowFindUserScreen()
    {
        //cout << "\nFind User Screen Will be Here ....\n";
        clsFindUserScreen::ShowFindUserScreen();

    }

    static void _PerformManageUsersOptions(enManageMenuOption ManageMenuOption)
    {
        switch (ManageMenuOption)
        {
        case enManageMenuOption::eListUsers:
            system("cls");
            _ShowListUsersScreen();
            _GoBackToManageMenu();
            break;

        case enManageMenuOption::eAddNewUsers:
            system("cls");
            _ShowAddNewUsersScreen();
            _GoBackToManageMenu();
            break;

        case enManageMenuOption::eDeleteUsers:
            system("cls");
            _ShowDeleteUsersScreen();
            _GoBackToManageMenu();
            break;

        case enManageMenuOption::eUpdateUsers:
            system("cls");
            _ShowUpdateUsersScreen();
            _GoBackToManageMenu();
            break;

        case enManageMenuOption::eFindUsers:
            system("cls");
            _ShowFindUserScreen();
            _GoBackToManageMenu();
            break;

        case enManageMenuOption::eManageMenuToMainMenu:
        {
            // do nothing here the main screen will handle it :-);
        }
        }
    }

public:

    static void ShowManageUserMenu()
    {
        if (!_CheckAccessRights(clsUser::pManageUsers))
        {
            return;
        }

        system("cls");
        _DrawScreenHeader("\t\t\t\t\t\t  Manage User Screen");

        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(40) << left << "" << "\tManage Users Menu \n";
        cout << setw(37) << left << "" << "=========================================\n";
        cout << setw(37) << left << "" << "\t[1] List Users .\n";
        cout << setw(37) << left << "" << "\t[2] Add New Users .\n";
        cout << setw(37) << left << "" << "\t[3] Delete Users .\n";
        cout << setw(37) << left << "" << "\t[4] Update Users .\n";
        cout << setw(37) << left << "" << "\t[5] Find Users .\n";
        cout << setw(37) << left << "" << "\t[6] Main Menu .\n";
        cout << setw(37) << left << "" << "=========================================\n";
        
        _PerformManageUsersOptions((enManageMenuOption)_ReadManageUserOptions());
    }

};

