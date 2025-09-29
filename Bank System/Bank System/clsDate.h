#pragma once
#include <iostream>
#include <vector>
#include <string>

#pragma warning(disable : 4996)

using namespace std;

class clsDate
{
private:

	short _Day;
	short _Month;
	short _Year;

	static string ReplaceWord(string str, string ChoiceOne, string ChoiceTow)
	{
		short Pos = 0;

		while ((Pos = str.find(ChoiceOne)) != str.npos)
		{
			str.replace(Pos, ChoiceOne.length(), ChoiceTow);
		}

		return str;
	}

	static vector <string> Split(string str, string Delim = " ")
	{
		vector <string> VstrWord;
		string Word;
		short pos = 0;

		while ((pos = str.find(Delim)) != std::string::npos)
		{
			Word = str.substr(0, pos);

			if (Word != "")
			{
				VstrWord.push_back(Word);
			}

			str.erase(0, pos + Delim.length());
		}

		if (str != "")
		{
			VstrWord.push_back(str);
		}

		return VstrWord;
	}

public:

	clsDate()
	{
		*this = GetSystemDate();
	}

	clsDate(string Date)
	{
		*this = StringToDate(Date);
	}

	clsDate(short Day, short Month, short Year)
	{
		_Day = Day;
		_Month = Month;
		_Year = Year;
	}

	clsDate(short TotalDays, short Year)
	{
		*this = ConvertTotalDaysToDate(Year, TotalDays);
	}

	void SetDay(short Day)
	{
		_Day = Day;
	}
	short GetDay()
	{
		return _Day;
	}

	__declspec(property(get = GetDay, put = SetDay)) short Day;

	void SetMonth(short Month)
	{
		_Month = Month;
	}
	short GetMonth()
	{
		return _Month;
	}

	__declspec(property(get = GetMonth, put = SetMonth)) short Month;

	void SetYear(short Year)
	{
		_Year = Year;
	}
	short GetYear()
	{
		return _Year;
	}

	__declspec(property(get = GetYear, put = SetYear)) short Year;

	void Print()
	{
		cout << DateToString() << endl;
	}


	static bool IsLeapYear(short Year)
	{
		return (Year % 400 == 0 || (Year % 4 == 0 && Year % 100 != 0));
	}
	bool IsLeapYear()
	{
		return IsLeapYear(_Year);
	}


	static clsDate GetSystemDate()
	{
		clsDate Date(0, 0, 0);

		time_t t = time(0);

		tm* Now = localtime(&t);

		Date._Day = Now->tm_mday;
		Date._Month = Now->tm_mon + 1;
		Date._Year = Now->tm_year + 1900;

		return Date;
	}

	static string GetSystemDateTimeString()
	{
		time_t t = time(0);

		tm* Now = localtime(&t);

		return to_string(Now->tm_mday) + "/" + to_string(Now->tm_mon + 1) + "/" + to_string(Now->tm_year + 1900) + " - " +
			to_string(Now->tm_hour) + ":" + to_string(Now->tm_min) + ":" + to_string(Now->tm_sec);
	}


	static short NumberOfDaysInYear(short Year)
	{
		return (IsLeapYear(Year) ? 366 : 365);
	}
	short NumberOfDaysInYear()
	{
		return NumberOfDaysInYear(_Year);
	}


	static short NumberOfDaysInMonth(short Year, short Month)
	{
		if (Month < 1 || Month > 12)
			return 0;

		short NumberOfDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return Month == 2 ? IsLeapYear(Year) ? 29 : 28 : NumberOfDays[Month - 1];
	}
	short NumberOfDaysInMonth()
	{
		return NumberOfDaysInMonth(_Year, _Month);
	}


	static clsDate ConvertTotalDaysToDate(short Year, short TotalDays)
	{
		clsDate Date;
		short CounterOfMonth = 0, DayOfMonth;

		Date._Year = Year;
		Date._Month = 1;

		for (Date._Month = 1; true; Date._Month++)
		{
			DayOfMonth = NumberOfDaysInMonth(Year, Date._Month);

			if (TotalDays > DayOfMonth)
				TotalDays -= DayOfMonth;
			else
			{
				Date._Day = TotalDays;
				break;
			}
		}

		return Date;
	}
	void ConvertTotalDaysToDate(short TotalDays)
	{
		*this = ConvertTotalDaysToDate(_Year, TotalDays);
	}


	static clsDate StringToDate(string StrDate)
	{
		vector <string> vDate = Split(StrDate, "/");

		clsDate Date;

		Date._Day = stoi(vDate[0]);
		Date._Month = stoi(vDate[1]);
		Date._Year = stoi(vDate[2]);

		return Date;
	}
	void StringToDate_Local(string StrDate)
	{
		*this = StringToDate(StrDate);
	}


	static string DateToString(clsDate Date)
	{
		return to_string(Date._Day) + "/" + to_string(Date._Month) + "/" + to_string(Date._Year);
	}
	string DateToString()
	{
		return DateToString(*this);
	}


	static short NumbersOfDaysFromTheBeginninOfTheYear(clsDate Date)
	{
		short CounterOfMonth = 0;

		for (short i = 1; i <= Date._Month - 1; i++)
		{
			CounterOfMonth += NumberOfDaysInMonth(Date._Year, i);
		}

		return CounterOfMonth += Date._Day;
	}
	short NumbersOfDaysFromTheBeginninOfTheYear()
	{
		return NumbersOfDaysFromTheBeginninOfTheYear(*this);
	}


	static clsDate AddDaysToDate(clsDate Date, short TotalDays)
	{
		short DayOfMonth = 0;

		TotalDays += NumbersOfDaysFromTheBeginninOfTheYear(Date);

		Date._Month = 1;

		while (true)
		{
			DayOfMonth = NumberOfDaysInMonth(Date._Year, Date._Month);

			if (TotalDays > DayOfMonth)
			{
				Date._Month++;
				TotalDays -= DayOfMonth;

				if (Date._Month == 13)
				{
					Date._Month = 1;
					Date._Year++;
				}
			}
			else
			{
				Date._Day = TotalDays;
				break;
			}
		}

		return Date;
	}
	void AddDaysToDate(short TotalDays)
	{
		*this = AddDaysToDate(*this, TotalDays);
	}


	static bool IsLastDayInMonth(clsDate Date)
	{
		return Date._Day == NumberOfDaysInMonth(Date._Year, Date._Month);
	}
	bool IsLastDayInMonth()
	{
		return IsLastDayInMonth(*this);
	}


	static bool IsLastMonthInYear(short Month)
	{
		return Month == 12;
	}
	bool IsLastMonthInYear()
	{
		return IsLastMonthInYear(_Month);
	}


	static short DayOfWeekOrder(short Year, short Month, short Day)
	{
		short a, y, m;
		a = (14 - Month) / 12;
		y = Year - a;
		m = Month + (12 * a) - 2;

		short d = 0;

		return d = (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}

	static short DayOfWeekOrder(clsDate Date)
	{
		return DayOfWeekOrder(Date._Year, Date._Month, Date._Day);
	}
	short DayOfWeekOrder()
	{
		return DayOfWeekOrder(*this);
	}


	static string GetNameDayOfTheWeek(short DayOrder)
	{
		string DayOfTheWeek[] = { "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat" };

		return DayOfTheWeek[DayOrder];
	}

	static bool IsWeekEnd(clsDate Date)
	{
		short DayOrder = DayOfWeekOrder(Date);

		return DayOrder == 5 || DayOrder == 6;
	}
	bool IsWeekEnd()
	{
		return IsWeekEnd(*this);
	}


	static bool IsBusinessDay(clsDate Date)
	{
		return !IsWeekEnd(Date);
	}
	bool IsBusinessDay()
	{
		return IsBusinessDay(*this);
	}


	static short ActucalVacationDays(clsDate Date1, clsDate Date2)
	{
		short VacationDays = 0;
		while (IsDate1BeforeDate2(Date1, Date2))
		{
			if (IsBusinessDay(Date1))
				VacationDays++;

			Date1 = IncreaseDateByOneday(Date1);
		}

		return VacationDays;
	}
	short ActucalVacationDays(clsDate Date2)
	{
		return ActucalVacationDays(*this, Date2);
	}


	static clsDate ReturnVacationEndDate(clsDate StartDate, short VacationDays)
	{
		while (IsWeekEnd(StartDate))
		{
			StartDate = IncreaseDateByOneday(StartDate);
		}

		for (short VacationCount = 1; VacationCount <= VacationDays; VacationCount++)
		{
			if (IsWeekEnd(StartDate))
				VacationDays++;

			StartDate = IncreaseDateByOneday(StartDate);
		}

		while (IsWeekEnd(StartDate))
		{
			StartDate = IncreaseDateByOneday(StartDate);
		}

		return StartDate;
	}
	void ReturnVacationEndDate(short VacationDays)
	{
		*this = ReturnVacationEndDate(*this, VacationDays);
	}


	static bool IsDate1EqualsDate2(clsDate Date1, clsDate Date2)
	{
		return (Date1._Year == Date2._Year) ? (Date1._Month == Date2._Month ? Date1._Day == Date2._Day : false) : false;
	}
	bool IsDate1EqualsDate2(clsDate Date2)
	{
		return IsDate1EqualsDate2(*this, Date2);
	}


	static bool IsDate1BeforeDate2(clsDate Date1, clsDate Date2)
	{
		return  (Date1.Year < Date2.Year) ? true : ((Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month ? true : 
			(Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
	}
	bool IsDate1BeforeDate2(clsDate Date2)
	{
		return IsDate1BeforeDate2(*this, Date2);
	}


	static bool IsDate1AfterDate2(clsDate Date1, clsDate Date2)
	{
		return !IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualsDate2(Date1, Date2);
	}
	bool IsDate1AfterDate2(clsDate Date2)
	{
		return IsDate1AfterDate2(*this, Date2);
	}


	enum enDateCompare { Before = -1, Equal = 0, After = 1 };

	static enDateCompare CompareDate(clsDate Date1, clsDate Date2)
	{
		if (IsDate1BeforeDate2(Date1, Date2))
			return enDateCompare::Before;

		if (IsDate1AfterDate2(Date1, Date2))
			return enDateCompare::After;

		return enDateCompare::Equal;
	}
	enDateCompare CompareDate(clsDate Date2)
	{
		return CompareDate(*this, Date2);
	}



	static int CalculateDiffInDays(clsDate Date1, clsDate Date2, bool IncludingEndDay = false)
	{
		int CounterDays = 0;

		while (IsDate1BeforeDate2(Date1, Date2))
		{
			Date1 = IncreaseDateByOneday(Date1);
			CounterDays++;
		}

		return IncludingEndDay ? ++CounterDays : CounterDays;
	}
	int CalculateDiffInDays(clsDate Date2, bool IncludingEndDay = false)
	{
		return CalculateDiffInDays(*this, Date2);
	}


	static clsDate IncreaseDateByOneday(clsDate& Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date._Month))
			{
				Date._Day = 1;
				Date._Month = 1;
				Date._Year++;
			}
			else
			{
				Date._Day = 1;
				Date._Month++;
			}
		}
		else
			Date._Day++;

		return Date;
	}
	void IncreaseDateByOneday()
	{
		*this = IncreaseDateByOneday(*this);
	}


	static clsDate IncreaseDateByXDays(clsDate& Date, short DaysNumber)
	{
		for (short i = 0; i < DaysNumber; i++)
		{
			Date = IncreaseDateByOneday(Date);
		}

		return Date;
	}
	void IncreaseDateByXDays(short DaysNumber)
	{
		*this = IncreaseDateByXDays(*this, DaysNumber);
	}


	static clsDate IncreaseDateByOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
		{
			Date = IncreaseDateByOneday(Date);
		}

		return Date;
	}
	void IncreaseDateByOneWeek()
	{
		*this = IncreaseDateByOneWeek(*this);
	}


	static clsDate IncreaseDateByXWeeks(clsDate& Date, short WeeksNumber)
	{
		for (short i = 0; i < WeeksNumber; i++)
		{
			Date = IncreaseDateByOneWeek(Date);
		}

		return Date;
	}
	void IncreaseDateByXWeeks(short WeeksNumber)
	{
		*this = IncreaseDateByXWeeks(*this, WeeksNumber);
	}


	static clsDate IncreaseDateByOneMonth(clsDate& Date)
	{
		if (Date._Month == 12)
		{
			Date._Month = 1;
			Date._Year++;
		}
		else
		{
			Date._Month++;
		}

		short NumberOfDays = NumberOfDaysInMonth(Date._Year, Date._Month);

		if (Date._Day > NumberOfDays)
		{
			Date._Day = NumberOfDays;
		}

		return Date;
	}
	void IncreaseDateByOneMonth()
	{
		*this = IncreaseDateByOneMonth(*this);
	}


	static clsDate IncreaseDateByXMonths(clsDate& Date, short MonthsNumber)
	{
		for (short i = 0; i < MonthsNumber; i++)
		{
			Date = IncreaseDateByOneMonth(Date);
		}

		return Date;
	}
	void IncreaseDateByXMonths(short MonthsNumber)
	{
		*this = IncreaseDateByXMonths(*this, MonthsNumber);
	}


	static clsDate IncreaseDateByOneYear(clsDate& Date)
	{
		if (Date._Month == 2)
		{
			if (IsLastDayInMonth(Date))
			{
				Date._Year++;
				Date._Day = NumberOfDaysInMonth(Date._Year, Date._Month);

			}
		}
		else
		{
			Date._Year++;
		}

		return Date;
	}
	void IncreaseDateByOneYear()
	{
		*this = IncreaseDateByOneYear(*this);
	}


	static clsDate IncreaseDateByXYears(clsDate& Date, short YearsNumber)
	{
		for (short i = 0; i < YearsNumber; i++)
		{
			Date = IncreaseDateByOneYear(Date);
		}

		return Date;
	}
	void IncreaseDateByXYears(short YearsNumber)
	{
		*this = IncreaseDateByXYears(*this, YearsNumber);
	}


	static clsDate IncreaseDateByXYearsFaster(clsDate& Date, short YearsNumber)
	{
		Date._Year += YearsNumber;
		return Date;
	}
	void IncreaseDateByXYearsFaster(short YearsNumber)
	{
		*this = IncreaseDateByXYearsFaster(*this, YearsNumber);
	}


	static clsDate IncreaseDateByOneDecade(clsDate& Date)
	{
		Date._Year += 10;
		return Date;
	}
	void IncreaseDateByOneDecade()
	{
		*this = IncreaseDateByOneDecade(*this);
	}


	static clsDate IncreaseDateByXDecades(clsDate& Date, short DecadeNumber)
	{
		for (short i = 0; i < DecadeNumber; i++)
		{
			Date = IncreaseDateByOneDecade(Date);
		}

		return Date;
	}
	void IncreaseDateByXDecades(short DecadeNumber)
	{
		*this = IncreaseDateByXDecades(*this, DecadeNumber);
	}


	static clsDate IncreaseDateByXDecadesFaster(clsDate& Date, short DecadeNumber)
	{
		Date._Year += DecadeNumber * 10;
		return Date;
	}
	void IncreaseDateByXDecadesFaster(short DecadeNumber)
	{
		*this = IncreaseDateByXDecadesFaster(*this, DecadeNumber);
	}


	static clsDate IncreaseDateByOneCentury(clsDate& Date)
	{
		Date._Year += 100;
		return Date;
	}
	void IncreaseDateByOneCentury()
	{
		*this = IncreaseDateByOneCentury(*this);
	}


	static clsDate IncreaseDateByOneMillennium(clsDate& Date)
	{
		Date._Year += 1000;
		return Date;
	}
	void IncreaseDateByOneMillennium()
	{
		*this = IncreaseDateByOneMillennium(*this);
	}


	static clsDate DecreaseDateByOneday(clsDate& Date)
	{
		if (Date._Day == 1)
		{
			if (Date._Month == 1)
			{
				Date._Day = 31;
				Date._Month = 12;
				Date._Year--;
			}
			else
			{
				Date._Day = NumberOfDaysInMonth(Date._Year, Date._Month);
				Date._Month--;
			}
		}
		else
			Date._Day--;

		return Date;
	}
	void DecreaseDateByOneday()
	{
		*this = DecreaseDateByOneday(*this);
	}


	static clsDate DecreaseDateByXDays(clsDate& Date, short DaysNumber)
	{
		for (short i = 0; i < DaysNumber; i++)
		{
			Date = DecreaseDateByOneday(Date);
		}

		return Date;
	}
	void DecreaseDateByXDays(short DaysNumber)
	{
		*this = DecreaseDateByXDays(*this, DaysNumber);
	}


	static clsDate DecreaseDateByOneWeek(clsDate& Date)
	{
		for (short i = 0; i < 7; i++)
		{
			Date = DecreaseDateByOneday(Date);
		}

		return Date;
	}
	void DecreaseDateByOneWeek()
	{
		*this = DecreaseDateByOneWeek(*this);
	}


	static clsDate DecreaseDateByXWeeks(clsDate& Date, short WeeksNumber)
	{
		for (short i = 0; i < WeeksNumber; i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}

		return Date;
	}
	void DecreaseDateByXWeeks(short WeeksNumber)
	{
		*this = DecreaseDateByXWeeks(*this, WeeksNumber);
	}


	static clsDate DecreaseDateByOneMonth(clsDate& Date)
	{
		if (Date._Month == 1)
		{
			Date._Month = 12;
			Date._Year--;
		}
		else
		{
			Date._Month--;
		}

		short NumberOfDays = NumberOfDaysInMonth(Date._Year, Date._Month);

		if (Date._Day > NumberOfDays)
		{
			Date._Day = NumberOfDays;
		}

		return Date;
	}
	void DecreaseDateByOneMonth()
	{
		*this = DecreaseDateByOneMonth(*this);
	}


	static clsDate DecreaseDateByXMonths(clsDate& Date, short MonthsNumber)
	{
		for (short i = 0; i < MonthsNumber; i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}

		return Date;
	}
	void DecreaseDateByXMonths(short MonthsNumber)
	{
		*this = DecreaseDateByXMonths(*this, MonthsNumber);
	}


	static clsDate DecreaseDateByOneYear(clsDate& Date)
	{
		if (Date._Month == 2)
		{
			if (IsLastDayInMonth(Date))
			{
				Date._Year--;
				Date._Day = NumberOfDaysInMonth(Date._Year, Date._Month);
			}
		}
		else
		{
			Date._Year--;
		}

		return Date;
	}
	void DecreaseDateByOneYear()
	{
		*this = DecreaseDateByOneYear(*this);
	}


	static clsDate DecreaseDateByXYears(clsDate& Date, short YearsNumber)
	{
		for (short i = 0; i < YearsNumber; i++)
		{
			Date = DecreaseDateByOneYear(Date);
		}

		return Date;
	}
	void DecreaseDateByXYears(short YearsNumber)
	{
		*this = DecreaseDateByXYears(*this, YearsNumber);
	}


	static clsDate DecreaseDateByXYearsFaster(clsDate& Date, short YearsNumber)
	{
		if (Date._Month == 2)
		{
			if (IsLastDayInMonth(Date))
			{
				Date._Year -= YearsNumber;
				Date._Day = NumberOfDaysInMonth(Date._Year, Date._Month);
			}
		}
		else
		{
			Date._Year -= YearsNumber;
		}

		return Date;
	}
	void DecreaseDateByXYearsFaster(short YearsNumber)
	{
		*this = DecreaseDateByXYearsFaster(*this, YearsNumber);
	}


	static clsDate DecreaseDateByOneDecade(clsDate& Date)
	{
		Date._Year -= 10;
		return Date;
	}
	void DecreaseDateByOneDecade()
	{
		*this = DecreaseDateByOneDecade(*this);
	}


	static clsDate DecreaseDateByXDecades(clsDate& Date, short DecadeNumber)
	{
		for (short i = 0; i < DecadeNumber; i++)
		{
			Date = DecreaseDateByOneDecade(Date);
		}

		return Date;
	}
	void DecreaseDateByXDecades(short DecadeNumber)
	{
		*this = DecreaseDateByXDecades(*this, DecadeNumber);
	}


	static clsDate DecreaseDateByXDecadesFaster(clsDate& Date, short DecadeNumber)
	{
		Date._Year -= DecadeNumber * 10;
		return Date;
	}
	void DecreaseDateByXDecadesFaster(short DecadeNumber)
	{
		*this = DecreaseDateByXDecadesFaster(*this, DecadeNumber);
	}


	static clsDate DecreaseDateByOneCentury(clsDate& Date)
	{
		Date._Year -= 100;
		return Date;
	}
	void DecreaseDateByOneCentury()
	{
		*this = DecreaseDateByOneCentury(*this);
	}


	static clsDate DecreaseDateByOneMillennium(clsDate& Date)
	{
		Date._Year -= 1000;
		return Date;
	}
	void DecreaseDateByOneMillennium()
	{
		*this = DecreaseDateByOneMillennium(*this);
	}


	static string FormatDate(clsDate& Date, string FormatDate = "dd/mm/yyyy")
	{
		string FormatDateString = "";

		FormatDateString = ReplaceWord(FormatDate, "dd", to_string(Date._Day));
		FormatDateString = ReplaceWord(FormatDateString, "mm", to_string(Date._Month));
		FormatDateString = ReplaceWord(FormatDateString, "yyyy", to_string(Date._Year));

		return FormatDateString;
	}
	string FormatDate(string Format = "dd/mm/yyyy")
	{
		return FormatDate(*this, Format);
	}


	static string GetMonthName(short Month)
	{
		string MonthNames[] = { "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec" };

		return MonthNames[Month - 1];
	}
	string GetMonthName()
	{
		return GetMonthName(_Month);
	}


	static void PrintMonthCalendar(short Year, short Month)
	{
		short DayOrder = DayOfWeekOrder(Year, Month, 1);

		short DayOfWeek = NumberOfDaysInMonth(Year, Month);

		printf("\n_______________%s_______________\n\n", GetMonthName(Month).c_str());
		printf("Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		short i = 0;
		for (i = 0; i < DayOrder; i++)
			printf("     ");


		for (short j = 1; j <= DayOfWeek; j++)
		{
			printf("%3d  ", j);

			if (++i == 7)
			{
				cout << endl;
				i = 0;
			}
		}

		cout << "\n_________________________________" << endl;
	}
	void PrintMonthCalendar()
	{
		PrintMonthCalendar(_Year, _Month);
	}


	static void PrintYearCalendar(short Year)
	{
		cout << "\n_________________________________" << endl << endl;
		cout << "\tCalendar - " << Year << endl;
		cout << "_________________________________" << endl;

		for (short Month = 1; Month <= 12; Month++)
		{
			PrintMonthCalendar(Year, Month);
		}
	}
	void PrintYearCalendar()
	{
		PrintYearCalendar(_Year);
	}


	static bool IsValiDate(clsDate Date)
	{
		return (Date._Year >= 0) && (Date._Month >= 1 && Date._Month <= 12) && (Date._Day >= 1 && Date._Day <= NumberOfDaysInMonth(Date._Year, Date._Month));
	}
	bool IsValiDate()
	{
		return IsValiDate(*this);
	}

	static int CalculateMyAgeInDays(clsDate Date1)
	{
		clsDate Date2 = GetSystemDate();

		return CalculateDiffInDays(Date1, Date2);
	}


	static short NumberOfHoursInYear(short Year)
	{
		return NumberOfDaysInYear(Year) * 24;
	}
	short NumberOfHoursInYear()
	{
		return NumberOfHoursInYear(_Year);
	}


	static int NumberOfMinutesInYear(short Year)
	{
		return NumberOfHoursInYear(Year) * 60;
	}
	int NumberOfMinutesInYear()
	{
		return NumberOfMinutesInYear(_Year);
	}


	static int NumberOfSecondsInYear(short Year)
	{
		return NumberOfMinutesInYear(Year) * 60;
	}
	int NumberOfSecondsInYear()
	{
		return NumberOfSecondsInYear(_Year);
	}


	static short NumberOfHoursInMonth(short Year, short Month)
	{
		return NumberOfDaysInMonth(Year, Month) * 24;
	}
	short NumberOfHoursInMonth()
	{
		return NumberOfHoursInMonth(_Year, _Month);
	}


	static int NumberOfMinutesInMonth(short Year, short Month)
	{
		return NumberOfHoursInMonth(Year, Month) * 60;
	}
	int NumberOfMinutesInMonth()
	{
		return NumberOfMinutesInMonth(_Year, _Month);
	}


	static int NumberOfSecondsInMonth(short Year, short Month)
	{
		return NumberOfMinutesInMonth(Year, Month) * 60;
	}
	int NumberOfSecondsInMonth()
	{
		return NumberOfSecondsInMonth(_Year, _Month);
	}
};

