#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

class clsDeleteClientScreen : protected clsScreen
{

private:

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

    static void ShowDeleteClientScreen()
    {
        if (!_CheckAccessRights(clsUser::pDeleteClient))
        {
            return;
        }

        _DrawScreenHeader("\t\t\t\t\t\tDelete Client Screen");

        string AccountNumber = clsInputValidate::ReadString("Please Enter Account Number : ");

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            AccountNumber = clsInputValidate::ReadString("Invalid AccountNumber, Please Try Again : ");
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);

        _PrintClient(Client);

        char Answer = 'n';

        cout << "Are You Sure You Want To Delete This Client : ";
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client.Delete())
            {
                cout << "\nDone, Account Deleted Successfully :-)\n";
                _PrintClient(Client);
            }
            else
            {
                cout << "\nError, Account was not Deleted because Not AccountNumber  :-(\n";
            }
        }
    }
};

