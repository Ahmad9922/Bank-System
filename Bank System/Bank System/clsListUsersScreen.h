#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsUser.h"

class clsListUsersScreen : protected clsScreen
{
private:

    static void _PrintUserRecordLine(clsUser User)
    {
        cout << setw(10) << left << "" << "| " << setw(16) << left << User.UserName;
        cout << "| " << setw(20) << left << User.FullName();
        cout << "| " << setw(10) << left << User.Phone;
        cout << "| " << setw(22) << left << User.Email;
        cout << "| " << setw(10) << left << User.PassWord;
        cout << "| " << setw(5) << left << User.Permission << endl;
    }

public:

    static void ShowUsersListScreen()
    {
        vector <clsUser> vUsers = clsUser::GetUsersList();

        string Title = "\t\t\t\t\t\t     Users List";
        string SubTitle = "(" + to_string(vUsers.size()) + ") " + "User(s)";

        _DrawScreenHeader(Title, SubTitle);

        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";
        cout << setw(10) << left << "" << "| " << setw(16) << left << "UserName";
        cout << "| " << setw(20) << left << "Full Name";
        cout << "| " << setw(10) << left << "Phone";
        cout << "| " << setw(22) << left << "Email";
        cout << "| " << setw(10) << left << "PassWord";
        cout << "| " << setw(5) << left << "Permission\n";
        cout << setw(10) << left << "" << "____________________________________________________________________________________________________\n\n";

        if (vUsers.size() == 0)
        {
            cout << "\n\t\t\t\tNo Users Available In The System \n\n";
        }
        else
        {
            for (clsUser& Users : vUsers)
            {
                _PrintUserRecordLine(Users);
            }
        }

        cout << setw(10) << left << "" <<
            "____________________________________________________________________________________________________\n\n";
    }
};

