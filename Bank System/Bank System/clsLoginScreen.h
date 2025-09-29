#pragma once
#include "clsInputValidate.h"
#include <iostream>
#include "clsMainScreen.h"
#include "clsScreen.h"
#include "clsBankClient.h"
#include "Global.h"

class clsLoginScreen : protected clsScreen
{
private:

	static bool _Login()
	{
		bool LoginFail = false;
		short LoginCounter = 0;

		do
		{
			if (LoginFail)
			{
				LoginCounter++;

				cout << "\ninvalid UserName/PassWord\n";
				cout << "You have " << (3 - LoginCounter) << " Trial(s) To Login\n\n";
			}

			if (LoginCounter == 3)
			{
				cout << "\nYou are Locked after 3 Fail trials\n";
				return false;
			}

			string UserName = clsInputValidate::ReadString("Enter UserName : ");
			string PassWord = clsInputValidate::ReadString("Enter PassWord : ");

			CurrentUser = clsUser::Find(UserName, PassWord);

			LoginFail = CurrentUser.IsEmpty();

		} while (LoginFail);

		CurrentUser.RegisterLogin();

		clsMainScreen::ShowMainMenuScreen();
		return true;
	}

public:

	static bool ShowLoginScreen()
	{
		system("cls");
		_DrawScreenHeader("\t\t\t\t\t\t    Login Screen");
		return _Login();
	}
};

