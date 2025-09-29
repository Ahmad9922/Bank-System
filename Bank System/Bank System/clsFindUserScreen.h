#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsScreen.h"

class clsFindUserScreen : protected clsScreen
{
private:

    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card :";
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

    static void ShowFindUserScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\t  Find User Screen");

        string UserName = clsInputValidate::ReadString("Please Enter UserName : ");

        while (!clsUser::IsUserExist(UserName))
        {
            UserName = clsInputValidate::ReadString("Invalid UserName, Please Try Again : ");
        }

        clsUser User = clsUser::Find(UserName);

        if (!User.IsEmpty())
        {
            cout << "\nUser Found :-)\n";
        }
        else
        {
            cout << "\nUser Not Found :-)\n";
        }

        _PrintUser(User);
    }
};

