#pragma once
#include "clsDate.h"
#include <iostream>
#include <iomanip>
#include "clsUser.h"
#include "Global.h"

using namespace std;

class clsScreen
{
protected:

	static void _DrawScreenHeader(string Title, string SubTitle = "")
	{
		cout << "\t\t\t\t\t____________________________________\n\n";
		cout << Title;

		if (SubTitle != "")
		{
			cout << "\n\t\t\t\t\t\t    " << SubTitle;
		}

		cout << "\n\t\t\t\t\t____________________________________\n\n";

		cout << "\t\t\t\t\tUser : " << CurrentUser.UserName << endl;
		cout << "\t\t\t\t\tDate : " << clsDate::DateToString(clsDate()) << endl << endl;
	}

	static bool _CheckAccessRights(clsUser::enPermission Permission)
	{
		if (!CurrentUser.CkeckAccessPermission(Permission))
		{
			_DrawScreenHeader("\t\t\t\t\tAccess Denied! Contact Your Admin");
			return false;
		}
		else
		{
			return true;
		}
	}
};

