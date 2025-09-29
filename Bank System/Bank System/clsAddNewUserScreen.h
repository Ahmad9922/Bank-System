#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsUser.h"
#include "clsScreen.h"

class clsAddNewUserScreen : protected clsScreen
{
private:

    static void _ReadUserInfo(clsUser& User)
    {
        User.FirstName = clsInputValidate::ReadString("\nPlease Enter FirstName : ");

        User.LastName = clsInputValidate::ReadString("\nPlease Enter LastName : ");

        User.Email = clsInputValidate::ReadString("\nPlease Enter Email : ");

        User.Phone = clsInputValidate::ReadString("\nPlease Enter Phone : ");

        User.PassWord = clsInputValidate::ReadString("\nPlease Enter PassWord : ");

        User.Permission = _ReadPermissionToSet();
    }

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

    static short _ReadPermissionToSet()
    {
        short Permission = 0;
        short Answer = 0;

        cout << "\nDo You Want To Give Full Access ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            return -1;
        }

        cout << "\nDo You Want To Give Access To : \n";

        cout << "\nShow Client List ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pListClients;
        }

        cout << "\nAdd New Client ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pAddNewClient;
        }

        cout << "\nDelete Client ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pDeleteClient;
        }

        cout << "\nUpdate Client ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pUpdateClient;
        }

        cout << "\nFind Client ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pFindClient;
        }

        cout << "\nTransactions ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pTranactions;
        }

        cout << "\nManage Users ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pManageUsers;
        }
        
        cout << "\nLogin Register ? [Y/N] : ";
        if (clsInputValidate::ReadYandN())
        {
            Permission += clsUser::pLoginRegister;
        }

        return Permission;
    }

public:

    static void ShowAddNewUserScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\tAdd New User Screen");

        string UserName = clsInputValidate::ReadString("Please Enter UserName : ");

        while (clsUser::IsUserExist(UserName))
        {
            UserName = clsInputValidate::ReadString("Invalid UserName, Please Try Again : ");
        }

        clsUser NewUser = clsUser::GetAddNewUserObject(UserName);
        _ReadUserInfo(NewUser);

        clsUser::enSaveResult Save = NewUser.Save();

        switch (Save)
        {
        case clsUser::svSacceced:

            cout << "\nDone, Account Added Successfully :-)\n";
            _PrintUser(NewUser);

            break;

        case clsUser::svFaildEmptyObject:

            cout << "\nError Account was not Saved because it's Empty :-(\n";
            break;

        case clsUser::svFaildUserNameExist:

            cout << "\nError Account was not Saved because UserName Not Exist :-(\n";
            break;
        }

    }
};

