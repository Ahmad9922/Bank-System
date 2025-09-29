#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "clsBankClient.h"
#include "clsScreen.h"

class clsTransferScreen : protected clsScreen
{
private:

    static void _PrintClient(clsBankClient Client)
    {
        cout << "\nClient Card :";
        cout << "\n___________________";
        cout << "\nFull Name   : " << Client.FullName();
        cout << "\nAcc Number  : " << Client.AccountNumber;
        cout << "\nBalance     : " << Client.AccountBalance;
        cout << "\n___________________\n";
    }

    static string _ReadAccountNumber(string Message)
    {
        string AccountNumber = clsInputValidate::ReadString(Message);

        while (!clsBankClient::IsClientExist(AccountNumber))
        {
            AccountNumber = clsInputValidate::ReadString("Invalid AccountNumber, Please Try Again : ");
        }

        return AccountNumber;
    }

    static double _ReadAmount(clsBankClient SourceClient)
    {
        cout << "\nPlease Enter Transfer Amount : ";
        double Amount = clsInputValidate::ReadPositiveNumber <double> ();

        while (Amount > SourceClient.AccountBalance)
        {
            cout << "\nAmount Exceeds The available Balance, Enter Another Amount : ";
            Amount = clsInputValidate::ReadPositiveNumber <double> ();
        }

        return Amount;
    }

public:

    static void ShowTransferScreen()
    {
        _DrawScreenHeader("\t\t\t\t\t\tTransfer Screen");

        clsBankClient SourceClient = clsBankClient::Find(_ReadAccountNumber("Please Enter Account Number To Transfer From : "));
        _PrintClient(SourceClient);

        clsBankClient DestinationClient = clsBankClient::Find(_ReadAccountNumber("Please Enter Account Number To Transfer To : "));
        _PrintClient(DestinationClient);
       
        double Amount = _ReadAmount(SourceClient);
        
        cout << "\nAre You Sure You Want To Perform This Operation Y/N : ";

        if (clsInputValidate::ReadYandN())
        {
            if (SourceClient.Transfer(DestinationClient, Amount, CurrentUser.UserName))
            {
                cout << "\nTransfer Done Successfully\n";
            }
            else
            {
                cout << "\nTransfer Failed\n";
            }

            _PrintClient(SourceClient);
            _PrintClient(DestinationClient);
        }
        else
        {
            cout << "\nOperation Was Cancelled\n";
        }
    }
};

