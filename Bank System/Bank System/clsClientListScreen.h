#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"

class clsClientListScreen : protected clsScreen
{

private:

    static void _PrintClientRecordLine(clsBankClient Clients)
    {
        cout << setw(10) << left << "" << "| " << setw(16) << left << Clients.AccountNumber;
        cout << "| " << setw(20) << left << Clients.FullName();
        cout << "| " << setw(10) << left << Clients.Phone;
        cout << "| " << setw(25) << left << Clients.Email;
        cout << "| " << setw(10) << left << Clients.PINCode;
        cout << "| " << setw(5) << left << Clients.AccountBalance << endl;
    }

public:

    static void ShowClientsListScreen()
    {
        if (!_CheckAccessRights(clsUser::pListClients))
        {
            return;
        }

        vector <clsBankClient> vClients = clsBankClient::GetClientsList();

        string Title = "\t\t\t\t\t\t     Client List";
        string SubTitle = "(" + to_string(vClients.size()) + ") " + "Client(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";
        cout << setw(10) << left << "" << "| " << setw(16) << left << "Account Number";
        cout << "| " << setw(20) << left << "Client Name";
        cout << "| " << setw(10) << left << "Phone";
        cout << "| " << setw(25) << left << "Email";
        cout << "| " << setw(10) << left << "PIN Code";
        cout << "| " << setw(5) << left << "Balance\n";
        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";

        if (vClients.size() == 0)
        {
            cout << "\n\t\t\t\tNo Client Available In The System \n\n";
        }
        else
        {
            for (clsBankClient& Clients : vClients)
            {
                _PrintClientRecordLine(Clients);
            }
        }

        cout << setw(10) << left << "" << 
            "____________________________________________________________________________________________________\n\n";
    }
};

