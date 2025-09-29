#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"
#include "clsUtil.h"
#include "clsPerson.h"

using namespace std;

class clsUser : public clsPerson
{
private:

	enum enMode { EmptyMode = 1, UpdateMode = 2, AddNewMode = 3 };
	enMode _Mode;

	string _UserName;
	string _PassWord;
	short _Permission;
	string _DateAndTime;

	bool _MarkedForDelete = false;

	static clsUser _ConvertLineToUsertObject(string strLine, string Sprating = "#//#")
	{
		vector <string> vUserData = clsString::Split(strLine, Sprating);

		return clsUser(UpdateMode, vUserData[0], vUserData[1], vUserData[2], vUserData[3],
			vUserData[4], clsUtil::Decryption(vUserData[5]), stoi(vUserData[6]));
	}

	struct stLoginRegisterRecord;
	static stLoginRegisterRecord _ConvertLineRegisterToRecord(string strLine, string Sprating = "#//#")
	{
		stLoginRegisterRecord LoginRegisterRecord;

		vector <string> vLoginRegister = clsString::Split(strLine, Sprating);

		LoginRegisterRecord.DateAndTime = vLoginRegister[0];
		LoginRegisterRecord.UserName = vLoginRegister[1];
		LoginRegisterRecord.PassWord = clsUtil::Decryption(vLoginRegister[2]);
		LoginRegisterRecord.Permission = stoi(vLoginRegister[3]);

		return LoginRegisterRecord;
	}

	static clsUser _GetEmptyUserObject()
	{
		return clsUser(EmptyMode, "", "", "", "", "", "", 0);
	}

	string _ConvertUserObjectToLine(clsUser User, string Sprating = "#//#")
	{
		string stUserRecord = "";

		stUserRecord += User.FirstName + Sprating;
		stUserRecord += User.LastName + Sprating;
		stUserRecord += User.Email + Sprating;
		stUserRecord += User.Phone + Sprating;
		stUserRecord += User.UserName + Sprating;
		stUserRecord += clsUtil::Encryption(User.PassWord) + Sprating;
		stUserRecord += to_string(User.Permission);

		return stUserRecord;
	}

	void _SaveUsersDataInFile(vector <clsUser> vUserData)
	{
		fstream UsersFile;

		UsersFile.open("Users.text", ios::out);

		if (UsersFile.is_open())
		{
			for (clsUser& C : vUserData)
			{
				UsersFile << _ConvertUserObjectToLine(C) << endl;
			}

			UsersFile.close();
		}
	}

	void _SaveUsersDataInFileAndDelete(vector <clsUser> vUserData)
	{
		fstream UsersFile;

		UsersFile.open("Users.text", ios::out);

		if (UsersFile.is_open())
		{
			for (clsUser& C : vUserData)
			{
				if (C.MarkedForDelete() == false)
				{
					UsersFile << _ConvertUserObjectToLine(C) << endl;
				}
			}

			UsersFile.close();
		}
	}

	static vector <clsUser> _LoadUsersDataFromFile()
	{
		vector <clsUser> vUser;

		fstream UsersFile;

		UsersFile.open("Users.text", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";

			while (getline(UsersFile, Line))
			{
				vUser.push_back(_ConvertLineToUsertObject(Line));
			}

			UsersFile.close();
		}

		return vUser;
	}

	void _Update()
	{
		vector <clsUser> _vUser;
		_vUser = _LoadUsersDataFromFile();

		for (clsUser& C : _vUser)
		{
			if (C.UserName == UserName)
			{
				C = *this;
				break;
			}
		}

		_SaveUsersDataInFile(_vUser);
	}

	void _AddDataLineToFile(string stDataLine)
	{
		fstream UsersFile;

		UsersFile.open("Users.text", ios::app);

		if (UsersFile.is_open())
		{
			UsersFile << stDataLine << endl;

			UsersFile.close();
		}
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertUserObjectToLine(*this));
	}

	string _PrepareLoginRecord(string Sprating = "#//#")
	{
		string stUserRecord = "";

		stUserRecord += clsDate::GetSystemDateTimeString() + Sprating;
		stUserRecord += UserName + Sprating;
		stUserRecord += clsUtil::Encryption(PassWord) + Sprating;
		stUserRecord += to_string(Permission);

		return stUserRecord;
	}

public:

	enum enPermission { eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
		pUpdateClient = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64, pLoginRegister = 128
	};

	struct stLoginRegisterRecord
	{
		string DateAndTime;
		string UserName;
		string PassWord;
		short Permission;
	};

	clsUser(enMode Mode, string FirstName, string LastName, string Email,
		string Phone, string UserName, string PassWord, int Permission)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;

		_UserName = UserName;
		_PassWord = PassWord;
		_Permission = Permission;
	}

	bool IsEmpty()
	{
		return (_Mode == EmptyMode);
	}

	bool MarkedForDelete()
	{
		return _MarkedForDelete;
	}

	void SetUserName(string UserName)
	{
		_UserName = UserName;
	}

	string GetUserName()
	{
		return _UserName;
	}

	__declspec(property(get = GetUserName, put = SetUserName)) string UserName;

	void SetPassWord(string PassWord)
	{
		_PassWord = PassWord;
	}

	string GetPassWord()
	{
		return _PassWord;
	}

	__declspec(property(get = GetPassWord, put = SetPassWord)) string PassWord;

	void SetPermission(short Permission)
	{
		_Permission = Permission;
	}

	short GetPermission()
	{
		return _Permission;
	}

	__declspec(property(get = GetPermission, put = SetPermission)) short Permission;

	void SetDateAndTime(string DateAndTime)
	{
		_DateAndTime = DateAndTime;
	}

	string GetDateAndTime()
	{
		return _DateAndTime;
	}

	__declspec(property(get = GetDateAndTime, put = SetDateAndTime)) string DateAndTime;

	static clsUser Find(string UserName)
	{
		fstream UsersFile;

		UsersFile.open("Users.text", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";

			while (getline(UsersFile, Line))
			{
				clsUser Users = _ConvertLineToUsertObject(Line);

				if (Users.UserName == UserName)
				{
					UsersFile.close();
					return Users;
				}
			}

			UsersFile.close();
		}

		return _GetEmptyUserObject();
	}

	static clsUser Find(string UserName, string PassWord)
	{
		fstream UsersFile;

		UsersFile.open("Users.text", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";

			while (getline(UsersFile, Line))
			{
				clsUser Users = _ConvertLineToUsertObject(Line);

				if (Users.UserName == UserName && Users.PassWord == PassWord)
				{
					UsersFile.close();
					return Users;
				}
			}

			UsersFile.close();
		}

		return _GetEmptyUserObject();
	}

	static bool IsUserExist(string UserName)
	{
		clsUser User = Find(UserName);

		return !User.IsEmpty();
	}

	enum enSaveResult { svFaildEmptyObject = 1, svFaildUserNameExist = 2, svSacceced = 3 };

	enSaveResult Save()
	{
		switch (_Mode)
		{
		case EmptyMode:

			if (IsEmpty())
			{
				return enSaveResult::svFaildEmptyObject;
			}

		case UpdateMode:

			_Update();

			return enSaveResult::svSacceced;

		case AddNewMode:

			if (clsUser::IsUserExist(UserName))
			{
				return enSaveResult::svFaildUserNameExist;
			}

			_AddNew();

			_Mode = enMode::UpdateMode;

			return enSaveResult::svSacceced;
		}
	}

	bool Delete()
	{
		vector <clsUser> _vClient;
		_vClient = _LoadUsersDataFromFile();

		for (clsUser& C : _vClient)
		{
			if (C.UserName == UserName)
			{
				C._MarkedForDelete = true;

				_SaveUsersDataInFileAndDelete(_vClient);

				*this = _GetEmptyUserObject();

				return true;
			}
		}

		return false;
	}

	static clsUser GetAddNewUserObject(string UserNmae)
	{
		return clsUser(AddNewMode, "", "", "", "", UserNmae, "", 0);
	}

	static vector <clsUser> GetUsersList()
	{
		return _LoadUsersDataFromFile();
	}

	static void PrintUser(clsUser User)
	{
		cout << "\nClient Card :";
		cout << "\n___________________";
		cout << "\nFirstName   : " << User.FirstName;
		cout << "\nLastName    : " << User.LastName;
		cout << "\nFull Name   : " << User.FullName();
		cout << "\nEmail       : " << User.Email;
		cout << "\nPhone       : " << User.Phone;
		cout << "\nAcc Number  : " << User.UserName;
		cout << "\nPassword    : " << User.PassWord;
		cout << "\nBalance     : " << User.Permission;
		cout << "\n___________________\n";
	}

	bool CkeckAccessPermission(enPermission Permission)
	{
		if (this->Permission == enPermission::eAll)
			return true;
		
		if ((Permission & this->Permission) == Permission)
			return true;
		else
			return false;
	}

	void RegisterLogin()
	{
		fstream LoginRegister;

		LoginRegister.open("LoginRegister.text", ios::app);

		if (LoginRegister.is_open())
		{
			LoginRegister << _PrepareLoginRecord() << endl;

			LoginRegister.close();
		}
	}

	static vector <stLoginRegisterRecord> GetLoginRegistersList()
	{
		vector <stLoginRegisterRecord> vUser;

		fstream UsersFile;

		UsersFile.open("LoginRegister.text", ios::in);

		if (UsersFile.is_open())
		{
			string Line = "";

			while (getline(UsersFile, Line))
			{
				vUser.push_back(_ConvertLineRegisterToRecord(Line));
			}

			UsersFile.close();
		}

		return vUser;
	}
};

