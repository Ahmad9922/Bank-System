#pragma once
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class clsString
{
private:
	string _Value;

public:

	static enum enWhatToCount { SmallLetter = 1, CapitalLetter = 2, All = 3 };

	clsString()
	{
		_Value = "";
	}

	clsString(string Value)
	{
		_Value = Value;
	}

	void SetString(string Value)
	{
		_Value = Value;
	}

	string GetString()
	{
		return _Value;
	}

	__declspec(property(get = GetString, put = SetString)) string Value;

	static bool isVowel(char C)
	{
		C = tolower(C);

		return ((C == 'a') || (C == 'e') || (C == 'i') || (C == 'u') || (C == 'o'));
	}

	static char InvertLetter(char C)
	{
		return isupper(C) ? tolower(C) : toupper(C);
	}

	static short CountWords(string S1)
	{
		string delim = " ";// delimiter  
		short Counter = 0;
		short pos = 0;
		string sWord;

		// define a string variable  // use find() function to get the position of the  delimiters
		while ((pos = S1.find(delim)) != std::string::npos)
		{
			sWord = S1.substr(0, pos);
			// store the word 

			if (sWord != "")
			{
				Counter++;
			}

			//erase() until positon and move to next word.
			S1.erase(0, pos + delim.length());
		}

		if (S1 != "")
		{
			Counter++;
			// it counts the last word of the string.
		}

		return Counter;

	}

	short CountWords()
	{
		return CountWords(_Value);
	}

	static short CountLetter(string str, char C)
	{
		short Counter = 0;

		for (short i = 0; i < str.length(); i++)
		{
			if (str[i] == C)
				Counter++;
		}

		return Counter;
	}

	short CountLetter(char C)
	{
		return CountLetter(_Value, C);
	}

	static vector <string> Split(string str, string Delim)
	{
		vector <string> VstrWord;
		string Word;
		short pos = 0;

		while ((pos = str.find(Delim)) != std::string::npos)
		{
			Word = str.substr(0, pos);

			//if (Word != "")
			//{
				VstrWord.push_back(Word);
			//}

			str.erase(0, pos + Delim.length());
		}

		if (str != "")
		{
			VstrWord.push_back(str);
		}

		return VstrWord;
	}

	vector <string> Split(string Delim)
	{
		return Split(_Value, Delim);
	}

	static string ReplaceWord(string str, string ChoiceOne, string ChoiceTow)
	{
		short Pos = 0;

		while ((Pos = str.find(ChoiceOne)) != str.npos)
		{
			str.replace(Pos, ChoiceOne.length(), ChoiceTow);
		}

		return str;
	}

	void ReplaceWord(string ChoiceOne, string ChoiceTow)
	{
		_Value = ReplaceWord(_Value, ChoiceOne, ChoiceTow);
	}

	static string ReplaceWord(string str, string ChoiceOne, string ChoiceTow, bool MachCase)
	{
		vector <string> vstr = Split(str, " ");

		for (string& S : vstr)
		{
			if (MachCase)
			{
				if (S == ChoiceOne)
					S = ChoiceTow;
			}
			else
			{
				if (LowerAllString(S) == LowerAllString(ChoiceOne))
				{
					S = ChoiceTow;
				}
			}
		}

		return JoinString(vstr, " ");
	}

	void ReplaceWord(string ChoiceOne, string ChoiceTow, bool MachCase)
	{
		_Value = ReplaceWord(_Value, ChoiceOne, ChoiceTow, MachCase);
	}

	static string RemovePunctuation(string str)
	{
		string str2 = "";

		for (short i = 0; i < str.length(); i++)
		{
			if (!ispunct(str[i]))
			{
				str2 += str[i];
			}
		}

		return str2;
	}

	void RemovePunctuation()
	{
		_Value = RemovePunctuation(_Value);
	}

	static void PrintFirstLetterOfEachWord(string str)
	{
		cout << "\nFirst Letter of this String : " << endl;

		bool isFirstLetter = true;

		for (short i = 0; i < str.length(); i++)
		{
			if (str[i] != ' ' && isFirstLetter)
			{
				cout << str[i] << endl;
			}

			isFirstLetter = (str[i] == ' ' ? true : false);
		}
	}

	void PrintFirstLetterOfEachWord()
	{
		PrintFirstLetterOfEachWord(_Value);
	}

	static void PrintEachWordInString(string str)
	{
		cout << "\nYour String Words is : \n";

		string Delim = " ";

		string Word;
		short pos = 0;

		while ((pos = str.find(Delim)) != str.npos)
		{
			Word = str.substr(0, pos);

			if (Word != "")
			{
				cout << Word << endl;
			}

			str.erase(0, pos + Delim.length());
		}

		if (str != "")
		{
			cout << str << endl;
		}
	}

	void PrintEachWordInString()
	{
		PrintEachWordInString(_Value);
	}

	static void PrintVowels(string str)
	{
		clsString String;

		cout << "\nVowel in String is : ";

		for (short i = 0; i < str.length(); i++)
		{
			if (String.isVowel(str[i]))
				cout << str[i] << "   ";
		}

		cout << endl;
	}

	void PrintVowels()
	{
		PrintVowels(_Value);
	}

	static short CountVowel(string str)
	{
		clsString String;

		short Counter = 0;

		for (short i = 0; i < str.length(); i++)
		{
			if (String.isVowel(str[i]))
				Counter++;
		}

		return Counter;
	}

	short CountVowel()
	{
		return CountVowel(_Value);
	}

	static string TrimLeft(string str)
	{
		for (short i = 0; i < str.length(); i++)
		{
			if (str[i] != ' ')
				return (str.substr(i, str.length() - i));
		}
	}

	void TrimLeft()
	{
		_Value = TrimLeft(_Value);
	}

	static string TrimRight(string str)
	{
		for (short i = str.length() - 1; i >= 0; i--)
		{
			if (str[i] != ' ')
				return (str.substr(0, i + 1));
		}
	}

	void TrimRight()
	{
		_Value = TrimRight(_Value);
	}

	static string Trim(string str)
	{
		return TrimLeft(TrimRight(str));
	}

	void Trim()
	{
		_Value = Trim(_Value);
	}

	static string JoinString(vector <string> vString, string Delim)
	{
		string str = "";

		for (string& s : vString)
		{
			str += Trim(s) + Delim;
		}

		return str.substr(0, str.length() - Delim.length());
	}

	static string JoinString(string Arr[], short length, string Delim)
	{
		string str = "";

		for (short i = 0; i < length; i++)
		{
			str += Trim(Arr[i]) + Delim;
		}

		return str.substr(0, str.length() - Delim.length());
	}

	static string LowerAllString(string str)
	{
		for (short i = 0; i < str.length(); i++)
		{
			str[i] = tolower(str[i]);
		}

		return str;
	}

	void LowerAllString()
	{
		_Value = LowerAllString(_Value);
	}

	static string UpperAllString(string str)
	{
		for (short i = 0; i < str.length(); i++)
		{
			str[i] = toupper(str[i]);
		}

		return str;
	}

	void UpperAllString()
	{
		_Value = UpperAllString(_Value);
	}

	static string ReverseWord(string str)
	{
		vector <string> vstr;
		string RevStr = "";

		vstr = Split(str, " ");

		vector <string>::iterator iter = vstr.end();

		while (iter != vstr.begin())
		{
			iter--;
			RevStr += *iter + " ";

		}

		return RevStr.substr(0, str.length() - 1);
	}

	void ReverseWord()
	{
		_Value = ReverseWord(_Value);
	}

	static void UpperFirstLetterOfEachWord(string str)
	{
		cout << "\nFirst Letter of this String : " << endl;

		bool isFirstLetter = true;

		for (short i = 0; i < str.length(); i++)
		{
			if (str[i] != ' ' && isFirstLetter)
			{
				str[i] = toupper(str[i]);
			}

			isFirstLetter = (str[i] == ' ' ? true : false);
		}
	}

	void UpperFirstLetterOfEachWord()
	{
		UpperFirstLetterOfEachWord(_Value);
	}

	static void LowerFirstLetterOfEachWord(string str)
	{
		cout << "\nFirst Letter of this String : " << endl;

		bool isFirstLetter = true;

		for (short i = 0; i < str.length(); i++)
		{
			if (str[i] != ' ' && isFirstLetter)
			{
				str[i] = tolower(str[i]);
			}

			isFirstLetter = (str[i] == ' ' ? true : false);
		}
	}

	void LowerFirstLetterOfEachWord()
	{
		LowerFirstLetterOfEachWord(_Value);
	}

	static string InvertLetterOfString(string str)
	{
		clsString String;

		for (short i = 0; i < str.length(); i++)
		{
			str[i] = String.InvertLetter(str[i]);
		}

		return str;
	}

	void InvertLetterOfString()
	{
		_Value = InvertLetterOfString(_Value);
	}

	static short CountLetter(string str, enWhatToCount WhatToCount = enWhatToCount::All)
	{
		if (WhatToCount == enWhatToCount::All)
		{
			return str.length();
		}

		short Counter = 0;

		if (WhatToCount == enWhatToCount::CapitalLetter)
		{
			for (short i = 0; i < str.length(); i++)
			{
				if (isupper(str[i]))
					Counter++;
			}
		}
		else
		{
			for (short i = 0; i < str.length(); i++)
			{
				if (islower(str[i]))
					Counter++;
			}
		}

		return Counter;
	}

	short CountLetter(enWhatToCount WhatToCount = enWhatToCount::All)
	{
		return CountLetter(_Value, WhatToCount);
	}

	static short CountCapitalLetter(string str)
	{
		short CapLCount = 0;

		for (short i = 0; i < str.length(); i++)
		{
			if (isupper(str[i]))
				CapLCount++;
		}

		return CapLCount;
	}

	short CountCapitalLetter()
	{
		return CountCapitalLetter(_Value);
	}

	static short CountSmallLetter(string str)
	{
		short SmallLCount = 0;

		for (short i = 0; i < str.length(); i++)
		{
			if (islower(str[i]))
				SmallLCount++;
		}

		return SmallLCount;
	}

	short CountSmallLetter()
	{
		return CountSmallLetter(_Value);
	}

	static short SaerchLetter(string str, char C, bool MatchCase = true)
	{
		short Counter = 0;

		for (short i = 0; i < str.length(); i++)
		{
			if (MatchCase)
			{
				if (str[i] == C)
					Counter++;
			}
			else
			{
				if (tolower(str[i]) == tolower(C))
					Counter++;
			}
		}

		return Counter;
	}

	short SaerchLetter(char C, bool MatchCase = true)
	{
		return SaerchLetter(_Value, C, MatchCase);
	}
};