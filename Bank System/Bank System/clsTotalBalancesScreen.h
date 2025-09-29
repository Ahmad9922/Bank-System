#pragma once
#include <iostream>
#include "clsBankClient.h"
#include "clsScreen.h"
#include "clsUtil.h"

class clsTotalBalancesScreen : protected clsScreen
{
private:

	static void _PrintClientRecordBalanceLine(clsBankClient Clients)
    {
        cout << setw(25) << left << "" << "| " << setw(16) << left << Clients.AccountNumber;
        cout << "| " << setw(40) << left << Clients.FullName();
        cout << "| " << setw(5) << left << Clients.AccountBalance << endl;
    }

public:

	static void ShowTotalBalanceScreen()
	{
		vector <clsBankClient> vClients = clsBankClient::GetClientsList();

		string Title = "\t\t\t\t\t\tBalance List Screen";
		string SubTitle = "(" + to_string(vClients.size()) + ") " + "Client(s)";

		_DrawScreenHeader(Title, SubTitle);

		cout << setw(15) << left << "" << "________________________________________________________________________________________\n\n";
		cout << setw(25) << left << "" << "| " << setw(16) << left << "Account Number";
		cout << "| " << setw(40) << left << "Client Name";
		cout << "| " << setw(5) << left << "Balance\n";
		cout << setw(15) << left << "" << "________________________________________________________________________________________\n\n";

		double TotalBalance = clsBankClient::GetTotalBalance();

		if (vClients.size() == 0)
		{
			cout << "\n\t\t\t\tNo Client Available In The System \n\n";
		}
		else
		{
			for (clsBankClient& Clients : vClients)
			{
				_PrintClientRecordBalanceLine(Clients);
			}
		}

		cout << setw(15) << left << "" << "________________________________________________________________________________________\n\n";
		cout << "\t\t\t\t\t\t\t\t\tTotal Balane = " << TotalBalance << endl;
		cout << "\t\t\t\t     ( " << clsUtil::NumberToText(TotalBalance) << ") " << endl;
	}
};

