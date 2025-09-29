#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsBankClient.h"

class clsTransferLogScreen : protected clsScreen
{
private:

    static void _PrintTransferRecordLine(clsBankClient::stTransferLogRecord Transferlog)
    {
        cout << setw(10) << left << "" << "| " << setw(25) << left << Transferlog.DateAndTime;
        cout << "| " << setw(8) << left << Transferlog.SourceAcc;
        cout << "| " << setw(8) << left << Transferlog.DestinationAcc;
        cout << "| " << setw(10) << left << Transferlog.Amount;
        cout << "| " << setw(10) << left << Transferlog.SourceBalance;
        cout << "| " << setw(10) << left << Transferlog.DestinationBalance;
        cout << "| " << setw(10) << left << Transferlog.UserName << endl;
    }

public:

    static void ShowTransferLogListScreen()
    {
        vector <clsBankClient::stTransferLogRecord> vTransferLogRecord = clsBankClient::GetTransferLogList();

        string Title = "\t\t\t\t\t\t   Transfer Log List";
        string SubTitle = "(" + to_string(vTransferLogRecord.size()) + ") " + "Record(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";
        cout << setw(10) << left << "" << "| " << setw(25) << left << "Date/Time";
        cout << "| " << setw(8) << left << "S.Acc";
        cout << "| " << setw(8) << left << "D.Acc";
        cout << "| " << setw(10) << left << "Amount";
        cout << "| " << setw(10) << left << "S.Balance";
        cout << "| " << setw(10) << left << "D.Balance";
        cout << "| " << setw(10) << left << "UserName\n";
        cout << setw(10) << left << "" << "___________________________________________________________________________________________________\n\n";

        if (vTransferLogRecord.size() == 0)
        {
            cout << "\n\t\t\t\tNo Transfer Available In The System \n\n";
        }
        else
        {
            for (clsBankClient::stTransferLogRecord& TransferLog : vTransferLogRecord)
            {
                _PrintTransferRecordLine(TransferLog);
            }
        }

        cout << setw(10) << left << "" <<
            "____________________________________________________________________________________________________\n\n";
    }
};

