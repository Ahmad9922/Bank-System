#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsScreen.h"

class clsDeleteUserScreen : protected clsScreen
{
private:

    static void _PrintUser(clsUser User)
    {
        cout << "\nClient Card :";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUserName    : " << User.UserName;
        cout << "\nPassword    : " << User.PassWord;
        cout << "\nPermission  : " << User.Permission;
        cout << "\n___________________\n";
    }

public:

    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\tDelete User Screen");

        string UserName = clsInputValidate::ReadString("Please Enter UserName : ");

        while (!clsUser::IsUserExist(UserName))
        {
            UserName = clsInputValidate::ReadString("Invalid UserName, Please Try Again : ");
        }

        clsUser User = clsUser::Find(UserName);

        _PrintUser(User);

        char Answer = 'n';

        cout << "Are You Sure You Want To Delete This User : ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (User.Delete())
            {
                cout << "\nDone, Account Deleted Successfully :-)\n";
                _PrintUser(User);
            }
            else
            {
                cout << "\nError, Account was not Deleted because Not UserName  :-(\n";
            }
        }
    }
};

