#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"


class clsWithdrawScreen : protected clsScreen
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

    static void ShowWithdrawScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\tDeposit Screen");

        string AccountNumber = clsInputValidate::ReadString("Please Enter Account Number : ");

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            AccountNumber = clsInputValidate::ReadString("Invalid AccountNumber, Please Try Again : ");
        }

        clsBankClient Client = clsBankClient::Find(AccountNumber);
        _PrintClient(Client);

        double Amount = clsInputValidate::ReadPositiveNumber <double> ("\nPlease Enter Withdraw Amount : ");

        cout << "\nAre You Sure You Want To Perform This TransAction : ";
        char Answer;
        cin >> Answer;

        if (Answer == 'Y' || Answer == 'y')
        {
            if (Client.Withdraw(Amount))
            {
                cout << "\nAmount Withdraw Successfully :-)\n";
                cout << "\nNew Balance is : " << Client.AccountBalance << endl;
            }
            else
            {
                cout << "\nAmount Withdraw Successfully :-)\n";
                cout << "\Amount To Withdraw is : " << Client.AccountBalance << endl;
                cout << "\nYuor Balance is : " << Client.AccountBalance << endl;
            }
        }
        else
        {
            cout << "\nOperation Was Cancelled\n";
        }
    }
};

