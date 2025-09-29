#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"


class clsLoginRegisterListScreen : protected clsScreen
{
private:

    static void _PrintLoginRegisterRecordLine(clsUser::stLoginRegisterRecord User)
    {
        cout << setw(10) << left << "" << "| " << setw(35) << left << User.DateAndTime;
        cout << "| " << setw(20) << left << User.UserName;
        cout << "| " << setw(15) << left << User.PassWord;
        cout << "| " << setw(10) << left << User.Permission << endl;
    }

public:

    static void ShowLoginRegisterListScreen()
    {
        if (!_CheckAccessRights(clsUser::pLoginRegister))
        {
            return;
        }

        vector <clsUser::stLoginRegisterRecord> vLoginRegistersRecord = clsUser::GetLoginRegistersList();

        string Title = "\t\t\t\t\t\t   Login Register List";
        string SubTitle = "(" + to_string(vLoginRegistersRecord.size()) + ") " + "User(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";
        cout << setw(10) << left << "" << "| " << setw(35) << left << "Date/Time";
        cout << "| " << setw(20) << left << "UserName";
        cout << "| " << setw(15) << left << "PassWord";
        cout << "| " << setw(10) << left << "Permission\n";
        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";

        if (vLoginRegistersRecord.size() == 0)
        {
            cout << "\n\t\t\t\tNo Logins Available In The System \n\n";
        }
        else
        {
            for (clsUser::stLoginRegisterRecord& LoginRegister : vLoginRegistersRecord)
            {
                _PrintLoginRegisterRecordLine(LoginRegister);
            }
        }

        cout << setw(10) << left << "" <<
            "____________________________________________________________________________________________________\n\n";
    }
};

