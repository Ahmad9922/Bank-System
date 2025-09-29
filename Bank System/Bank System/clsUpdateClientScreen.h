#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"


class clsUpdateClientScreen : protected clsScreen
{
private:

    static void _ReadClientInfo(clsBankClient& Client)
    {
        Client.FirstName = clsInputValidate::ReadString("\nPlease Enter FirstName : ");

        Client.LastName = clsInputValidate::ReadString("\nPlease Enter LastName : ");

        Client.Email = clsInputValidate::ReadString("\nPlease Enter Email : ");

        Client.Phone = clsInputValidate::ReadString("\nPlease Enter Phone : ");

        Client.PINCode = clsInputValidate::ReadString("\nPlease Enter PINCode : ");
        Client.PINCode = clsInputValidate::ReadString("\nPlease Enter PINCode : ");

        Client.AccountBalance = clsInputValidate::ReadNumber <float> ("\nPlease Enter AccountBalance : ");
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

    static void ShowUpdateClientScreen()
    {
        if (!_CheckAccessRights(clsUser::pUpdateClient))
        {
            return;
        }

        _DrawScreenHeader("\t\t\t\t\t\tUpdate Client Screen");

        string AccountNumber = clsInputValidate::ReadString("Please Enter Account Number : ");

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            AccountNumber = clsInputValidate::ReadString("Invalid AccountNumber, Please Try Again : ");
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        cout << "\nUpdate Client\n";
        cout << "----------------\n";

        _ReadClientInfo(Client);

        clsBankClient::enSaveResult Save = Client.Save();

        switch (Save)
        {
        case clsBankClient::svSacceced:

            cout << "\nDone, Account Updated Successfully :-)\n";
            _PrintClient(Client);

            break;

        case clsBankClient::svFaildEmptyObject:

            cout << "\nError Account was not Saved because it's Empty :-(\n";
            break;

        default:
            break;
        }

    }
};

