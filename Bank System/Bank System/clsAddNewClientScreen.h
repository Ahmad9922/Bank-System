#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

class clsAddNewClientScreen : protected clsScreen
{

private:

    static void _ReadClientInfo(clsBankClient& Client)
    {
        Client.FirstName = clsInputValidate::ReadString("\nPlease Enter FirstName : ");

        Client.LastName = clsInputValidate::ReadString("\nPlease Enter LastName : ");

        Client.Email = clsInputValidate::ReadString("\nPlease Enter Email : ");

        Client.Phone = clsInputValidate::ReadString("\nPlease Enter Phone : ");

        Client.PINCode = clsInputValidate::ReadString("\nPlease Enter PINCode : ");

        cout << "\nPlease Enter AccountBalance : ";
        Client.AccountBalance = clsInputValidate::ReadNumber <float>();
    }

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card :";
        cout << "\n___________________";
        cout << "\nFirstName   : " << Client.FirstName;
        cout << "\nLastName    : " << Client.LastName;
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nEmail       : " << Client.Email;
        cout << "\nPhone       : " << Client.Phone;
        cout << "\nAcc Number  : " << Client.AccountNumber;
        cout << "\nPassword    : " << Client.PINCode;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }

public:

    static void ShowAddNewClientScreen()
    {
        if (!_CheckAccessRights(clsUser::pAddNewClient))
        {
            return;
        }

        _DrawScreenHeader("\t\t\t\t\t\tAdd New Client Screen");

        string AccountNumber = clsInputValidate::ReadString("Please Enter Account Number : ");

        while (clsBankClient::IsClientExist(AccountNumber))
        {
            AccountNumber = clsInputValidate::ReadString("Invalid AccountNumber, Please Try Again : ");
        }

        clsBankClient NewClient = clsBankClient::GetAddNewClientObject(AccountNumber);

        _ReadClientInfo(NewClient);

        clsBankClient::enSaveResult Save = NewClient.Save();

        switch (Save)
        {
        case clsBankClient::svSacceced:

            cout << "\nDone, Account Added Successfully :-)\n";
            _PrintClient(NewClient);

            break;

        case clsBankClient::svFaildEmptyObject:

            cout << "\nError Account was not Saved because it's Empty :-(\n";
            break;

        case clsBankClient::svFaildAccountNumberExist:

            cout << "\nError Account was not Saved because AccountNumber Not Exist :-(\n";
            break;
        }

    }
};

