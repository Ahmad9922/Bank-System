#pragma once
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include "clsString.h"
#include "clsPerson.h"

using namespace std;

class clsBankClient : public clsPerson
{
private:

	enum enMode { EmptyMode = 1, UpdateMode = 2, AddNew = 3};
	enMode _Mode;

	string _AccountNumber;
	string _PINCode;
	float  _AccountBalance;
	bool _MarkedForDelete = false;

	static clsBankClient _ConvertLineToClientObject(string strLine, string Sprating = "#//#")
	{
		vector <string> vClientData = clsString::Split(strLine, Sprating);

		return clsBankClient(UpdateMode, vClientData[0], vClientData[1], vClientData[2], vClientData[3],
			vClientData[4], vClientData[5], stof(vClientData[6]));
	}

	struct stTransferLogRecord;
	static stTransferLogRecord _ConvertLineToTransferLog(string strLine, string Sprating = "#//#")
	{
		stTransferLogRecord TransferLog;

		vector <string> vTransferData = clsString::Split(strLine, Sprating);

		TransferLog.DateAndTime = vTransferData[0];
		TransferLog.SourceAcc = vTransferData[1];
		TransferLog.DestinationAcc = vTransferData[2];
		TransferLog.Amount = stod(vTransferData[3]);
		TransferLog.SourceBalance = stod(vTransferData[4]);
		TransferLog.DestinationBalance = stod(vTransferData[5]);
		TransferLog.UserName = vTransferData[6];

		return TransferLog;
	}

	string _ConvertClientObjectToLine(clsBankClient Clients, string Sprating = "#//#")
	{
		string stClientRecord = "";

		stClientRecord += Clients.FirstName + Sprating;
		stClientRecord += Clients.LastName + Sprating;
		stClientRecord += Clients.Email + Sprating;
		stClientRecord += Clients.Phone + Sprating;
		stClientRecord += Clients.AccountNumber + Sprating;
		stClientRecord += Clients.PINCode + Sprating;
		stClientRecord += to_string(Clients.AccountBalance);

		return stClientRecord;
	}

	static clsBankClient _GetEmptyClientObject()
	{
		return clsBankClient(EmptyMode, "", "", "", "", "", "", 0);
	}

	static vector <clsBankClient> _LoadClientDataFromFile()
	{
		vector <clsBankClient> vClient;

		fstream ClientsFile;

		ClientsFile.open("ClientsFile.text", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";

			while (getline(ClientsFile, Line))
			{
				vClient.push_back(_ConvertLineToClientObject(Line));
			}

			ClientsFile.close();
		}

		return vClient;
	}

	void _SaveClientsDataInFile(vector <clsBankClient> vClientData)
	{
		fstream ClientsFile;

		ClientsFile.open("ClientsFile.text", ios::out);

		if (ClientsFile.is_open())
		{
			for (clsBankClient& C : vClientData)
			{
				ClientsFile << _ConvertClientObjectToLine(C) << endl;
			}

			ClientsFile.close();
		}
	}

	void _SaveClientsDataInFileAndDelete(vector <clsBankClient> vClientData)
	{
		fstream ClientsFile;

		ClientsFile.open("ClientsFile.text", ios::out);

		if (ClientsFile.is_open())
		{
			for (clsBankClient& C : vClientData)
			{
				if (C.MarkedForDelete() == false)
				{
					ClientsFile << _ConvertClientObjectToLine(C) << endl;
				}
			}

			ClientsFile.close();
		}
	}

	void _Update()
	{
		vector <clsBankClient> _vClient;
		_vClient = _LoadClientDataFromFile();

		for (clsBankClient &C : _vClient)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C = *this;
				break;
			}
		}
		
		_SaveClientsDataInFile(_vClient);
	}

	void _AddDataLineToFile(string stDataLine)
	{
		fstream ClientsFile;

		ClientsFile.open("ClientsFile.text", ios::app);

		if (ClientsFile.is_open())
		{
			ClientsFile << stDataLine << endl;

			ClientsFile.close();
		}
	}

	void _AddNew()
	{
		_AddDataLineToFile(_ConvertClientObjectToLine(*this));
	}

	string _PrepareTransferRecord(clsBankClient DestinationClient, double Amount, string UserName, string Sprating = "#//#")
	{
		string stTransferRecord = "";

		stTransferRecord += clsDate::GetSystemDateTimeString() + Sprating;
		stTransferRecord += AccountNumber + Sprating;
		stTransferRecord += DestinationClient.AccountNumber + Sprating;
		stTransferRecord += to_string(Amount) + Sprating;
		stTransferRecord += to_string(AccountBalance) + Sprating;
		stTransferRecord += to_string(DestinationClient.AccountBalance) + Sprating;
		stTransferRecord += UserName;

		return stTransferRecord;
	}

	void _RegisterTarnsferLog(clsBankClient DestinationClient, double Amount, string UserName)
	{
		fstream TransferLog;

		TransferLog.open("TransferLog.text", ios::app);

		if (TransferLog.is_open())
		{
			TransferLog << _PrepareTransferRecord(DestinationClient, Amount, UserName) << endl;

			TransferLog.close();
		}
	}

public:

	clsBankClient(enMode Mode, string FirstName, string LastName, string Email,
		string Phone, string AccountNumber, string PINCode, float AccountBalance)
		: clsPerson(FirstName, LastName, Email, Phone)
	{
		_Mode = Mode;

		_AccountNumber = AccountNumber;
		_PINCode = PINCode;
		_AccountBalance = AccountBalance;
	}

	struct stTransferLogRecord
	{
		string DateAndTime;
		string SourceAcc;
		string DestinationAcc;
		double Amount;
		double SourceBalance;
		double DestinationBalance;
		string UserName;
	};

	bool IsEmpty()
	{
		return (_Mode == EmptyMode);
	}

	bool MarkedForDelete()
	{
		return _MarkedForDelete;
	}

	void SetAccountNumber(string AccountNumber)
	{
		_AccountNumber = AccountNumber;
	}

	string GetAccountNumber()
	{
		return _AccountNumber;
	}

	__declspec(property(get = GetAccountNumber, put = SetAccountNumber)) string AccountNumber;

	void SetPINCode(string PINCode)
	{
		_PINCode = PINCode;
	}

	string GetPINCode()
	{
		return _PINCode;
	}

	__declspec(property(get = GetPINCode, put = SetPINCode)) string PINCode;

	void SetAccountBalance(float AccountBalance)
	{
		_AccountBalance = AccountBalance;
	}

	float GetAccountBalance()
	{
		return _AccountBalance;
	}
	
	__declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

	static clsBankClient Find(string AccountNumber)
	{
		fstream ClientsFile;

		ClientsFile.open("ClientsFile.text", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";

			while (getline(ClientsFile, Line))
			{
				clsBankClient Clients = _ConvertLineToClientObject(Line);

				if (Clients.AccountNumber == AccountNumber)
				{
					ClientsFile.close();
					return Clients;
				}
			}

			ClientsFile.close();
		}

		return _GetEmptyClientObject();
	}

	static clsBankClient Find(string AccountNumber, string PINCode)
	{
		fstream ClientsFile;

		ClientsFile.open("ClientsFile.text", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";

			while (getline(ClientsFile, Line))
			{
				clsBankClient Clients = _ConvertLineToClientObject(Line);

				if (Clients.AccountNumber == AccountNumber && Clients._PINCode == PINCode)
				{
					ClientsFile.close();
					return Clients;
				}
			}

			ClientsFile.close();
		}

		return _GetEmptyClientObject();
	}

	static bool IsClientExist(string AccountNumber)
	{
		clsBankClient Client = Find(AccountNumber);

		return !Client.IsEmpty();
	}

	enum enSaveResult {svFaildEmptyObject = 1 , svFaildAccountNumberExist = 2, svSacceced = 3};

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

		case AddNew:

			if (clsBankClient::IsClientExist(AccountNumber))
			{
				return enSaveResult::svFaildAccountNumberExist;
			}

			_AddNew();

			_Mode = enMode::UpdateMode;

			return enSaveResult::svSacceced;
		}
	}

	static clsBankClient GetAddNewClientObject(string AccountNumber)
	{
		return clsBankClient(AddNew, "", "", "", "", AccountNumber, "", 0);
	}

	bool Delete()
	{
		vector <clsBankClient> _vClient;
		_vClient = _LoadClientDataFromFile();

		for (clsBankClient& C : _vClient)
		{
			if (C.AccountNumber == AccountNumber)
			{
				C._MarkedForDelete = true;
				
				_SaveClientsDataInFileAndDelete(_vClient);

				*this = _GetEmptyClientObject();

				return true;
			}
		}

		return false;
	}

	static vector <clsBankClient> GetClientsList()
	{
		return _LoadClientDataFromFile();
	}

	static double GetTotalBalance()
	{
		vector <clsBankClient> vClients = GetClientsList();

		double TotalBalane = 0;

		for (clsBankClient &Client : vClients)
		{
			TotalBalane += Client.AccountBalance;
		}

		return TotalBalane;
	}

	void Deposit(double Amount)
	{
		AccountBalance += Amount;
		Save();
	}

	bool Withdraw(double Amount)
	{
		if (Amount > AccountBalance)
		{
			return false;
		}
		else
		{
			AccountBalance -= Amount;
			Save();
		}
	}

	bool Transfer(clsBankClient &DestinationClient, double Amount, string UserName)
	{
		if (Withdraw(Amount))
		{
			DestinationClient.Deposit(Amount);
			_RegisterTarnsferLog(DestinationClient, Amount, UserName);
			return true;
		}
		else
		{
			return false;
		}
	}

	static vector <stTransferLogRecord> GetTransferLogList()
	{
		vector <stTransferLogRecord> vTransferLog;

		fstream ClientsFile;

		ClientsFile.open("TransferLog.text", ios::in);

		if (ClientsFile.is_open())
		{
			string Line = "";

			while (getline(ClientsFile, Line))
			{
				vTransferLog.push_back(_ConvertLineToTransferLog(Line));
			}

			ClientsFile.close();
		}

		return vTransferLog;
	}
};

