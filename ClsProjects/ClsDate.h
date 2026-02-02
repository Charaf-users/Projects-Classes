#pragma warning (disable :4996)
#pragma once

#include<iostream>
#include<string>
#include"ClsString.h"

using namespace std;

class ClsDate
{

private:
	short _Day = 1;
	short _Month = 1;
	short _Year = 1900;
public:

	ClsDate() {
		time_t t = time(0);
		tm *now=localtime( &t);
		_Day = now->tm_mday;
		_Month = now->tm_mon + 1;
		_Year = now->tm_year + 1900;
	}
	ClsDate(short Day, short Month, short Year) {

		_Day = Day;
		_Month = Month;
		_Year = Year;
	}

	ClsDate(short DayOrderInweek, short Year) {

		ClsDate Date = GetDateFromDayOrderInYear(DayOrderInweek, Year);
		_Day = Date.Day;
		_Month = Date.Month;
		_Year = Date.Year;
	}

	ClsDate(string sDate) {

		vector<string>vDate;
		vDate = ClsString::Split(sDate, "/");
		_Day = stoi(vDate[0]);
		_Month = stoi(vDate[1]);
		_Year = stoi(vDate[2]);
	}


	void setDay(short Day)
	{
		_Day = Day;
	}
	short getDay() {
		return _Day;
	}
	__declspec(property(get = getDay, put = setDay)) short Day;

	void setMonth(short Month) {
		_Month = Month;
	}
	short getMonth() {
		return _Month;
	}
	__declspec(property(get = getMonth, put = setMonth)) short Month;

	void setYear(short Year) {
		_Year = Year;
	}
	short getYear() {
		return _Year;
	}
	__declspec(property(get = getYear, put = setYear)) short Year;


	void Print() {
		cout << DateTostring() << endl;
	}


	static string DateTostring(ClsDate Date) {

		return to_string(Date.Day) + "/" + to_string(Date.Month) + "/" + to_string(Date.Year);
	}
	string DateTostring() {
		return DateTostring(*this);
	}

	// Problem 2 & 3
	static bool isLeapYear(short Year) {
		return (Year % 4 == 0 && Year % 100 != 0) || (Year % 400 == 0);
	}
	bool isLeapYear() {
		return isLeapYear(_Year);
	}

	// Problem 4
	static short NumberOfDaysInYear(short Year) {
		return isLeapYear(Year) ? 366 : 365;
	}
	short NumberOfDaysInYear() {

		return  NumberOfDaysInYear(_Year);
	}
	static short NumberOfHoursInYear(short Year) {

		return NumberOfDaysInYear(Year) * 24;
	}
	short NumberOfHoursInYear() {

		return NumberOfHoursInYear(_Year);
	}
	static int NumberOfMinutesInYear(short Year) {

		return NumberOfHoursInYear(Year) * 60;

	}
	int NumberOfMinutesInYear() {

		return   NumberOfMinutesInYear(_Year);

	}
	static int NumberOfSecondsInYear(short Year) {

		return   NumberOfMinutesInYear(Year) * 60;

	}
	int  NumberOfSecondsInYear() {

		return  NumberOfSecondsInYear(_Year);

	}

	// Problem 5 & 6:
	static short NumberOfDaysInMonth(short Month, short Year) {

		if (Month < 1 || Month>12)
			return 0;

		int NumberOfDays[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };

		return (Month == 2) ? (isLeapYear(Year) ? 29 : 28) : NumberOfDays[Month - 1];
	}
	short NumberOfDaysInMonth() {

		return   NumberOfDaysInMonth(_Month, _Year);
	}
	static short NumberOfHoursInMonth(short Month, short Year) {

		return NumberOfDaysInMonth(Month, Year) * 24;
	}
	short NumberOfHoursInMonth() {

		return NumberOfHoursInMonth(_Month, _Year);
	}
	static int NumberOfMinutesInMonth(short Month, short Year) {

		return NumberOfHoursInMonth(Month, Year) * 60;
	}
	int NumberOfMinutesInMonth() {

		return NumberOfMinutesInMonth(_Month, _Year);
	}
	static int NumberOfSecondsInMonth(short Month, short Year) {

		return NumberOfMinutesInMonth(Month, Year) * 60;
	}
	int NumberOfSecondsInMonth() {

		return NumberOfSecondsInMonth(_Month, _Year);
	}

	// Problem 7: 
	static  short DayOfWeekOrder(short Day, short Month, short Year) {

		short a, y, m;
		a = (14 - Month) / 12;
		y = Year - a;
		m = Month + (12 * a) - 2;

		return (Day + y + (y / 4) - (y / 100) + (y / 400) + ((31 * m) / 12)) % 7;
	}
	short DayOfWeekOrder() {

		return DayOfWeekOrder(_Day, _Month, _Year);
	}
	static string DayShortName(short DayOfweekOrder) {

		string arrDayNames[7] = { "Sun","Mon","Tue","Wed","Thu","Fri","Sat" };

		return arrDayNames[DayOfweekOrder];
	}
	string DayShortName() {
		return DayShortName(DayOfWeekOrder(_Day, _Month, _Year));
	}

	// Problem 8:
	static string MonthShortName(short MonthNumber) {
		string Months[12] = {

			"Jan","Feb","Mar",
			"Apr","May","Jun",
			"Jul","Aug","Sep",
			"Oct","Nov","Dec"
		};
		return Months[MonthNumber - 1];
	}
	string MonthShortName() {
		return MonthShortName(_Month);
	}


	static void PrintMonthCalendar(short Month, short Year)
	{
		int NumberOfDays;
		int current = DayOfWeekOrder(1, Month, Year);
		NumberOfDays = NumberOfDaysInMonth(Month, Year);

		printf("\n _______________%s__________________\n\n", MonthShortName(Month).c_str());
		printf("  Sun  Mon  Tue  Wed  Thu  Fri  Sat\n");

		int i;
		for (i = 0; i < current; i++) printf("     ");

		for (int j = 1; j <= NumberOfDays; j++)
		{
			printf("%5d", j);
			if (++i == 7) { i = 0; printf("\n"); }
		}
		printf("\n ____________________________________\n");
	}
	void PrintMonthCalendar() {
		PrintMonthCalendar(_Month, _Year);
	}

	static void PrintYearCalender(short Year) {
		printf("\n______________________________________________\n\n");
		printf("                   Calendar - %d\n ", Year);
		printf("\n______________________________________________\n\n");
		for (short i = 1; i <= 12; i++) {
			PrintMonthCalendar(i, Year);
		}
	}
	void PrintYearCalender() {

		PrintYearCalender(_Year);
	}

	// Problem 10: 
	static short NumberOfDaysFromTheBeginingOfTheYear(short Day, short Month, short Year)
	{
		short TotalDays = 0;
		for (int i = 1; i <= Month - 1; i++) {

			TotalDays += NumberOfDaysInMonth(i, Year);
		}

		TotalDays += Day;
		return TotalDays;
	}
	short NumberOfDaysFromTheBeginingOfTheYear() {

		return NumberOfDaysFromTheBeginingOfTheYear(_Day, _Month, _Year);
	}

	// Problem 11: 
	static ClsDate  GetDateFromDayOrderInYear(short DateOrderInYear, short Year) {

		ClsDate Date;
		short RemainingDays = DateOrderInYear;
		short MonthDays = 0;
		Date._Year = Year;
		Date._Month = 1;

		while (true) {

			MonthDays = NumberOfDaysInMonth(Date._Month, Year);

			if (RemainingDays > MonthDays) {

				RemainingDays -= MonthDays;
				Date._Month++;
			}
			else {

				Date._Day = RemainingDays;
				break;
			}
		}
		return Date;
	}
	ClsDate  GetDateFromDayOrderInYear(short DateOrderInYear) {
		return  GetDateFromDayOrderInYear(DateOrderInYear, _Year);
	}

	// Problem 12: 
	static  ClsDate DateAddDays(short Days, ClsDate Date) {

		short RemainingDays = Days + NumberOfDaysFromTheBeginingOfTheYear(Date.Day,
			Date.Month, Date.Year);
		short MonthDays = 0;

		Date.Month = 1;

		while (true) {

			MonthDays = NumberOfDaysInMonth(Date.Month, Date.Year);

			if (RemainingDays > MonthDays) {

				RemainingDays -= MonthDays;
				Date.Month++;

				if (Date.Month > 12) {

					Date.Month = 1;
					Date.Year++;

				}
			}
			else {

				Date.Day = RemainingDays;
				break;
			}
		}
		return Date;
	}
	ClsDate DateAddDays(short Days) {
		return DateAddDays(Days, *this);
	}

	// Problem 13: 
	static bool IsDate1BeforeDate2(ClsDate Date1, ClsDate Date2) {

		return (Date1.Year < Date2.Year) ? true :
			((Date1.Year == Date2.Year) ? (Date1.Month < Date2.Month ? true :
				(Date1.Month == Date2.Month ? Date1.Day < Date2.Day : false)) : false);
	}
	bool IsDateBeforeDate2(ClsDate Date2) {
		return IsDate1BeforeDate2(*this, Date2);
	}

	// Problem 14:
	static bool IsDate1EqualDate2(ClsDate Date1, ClsDate Date2) {

		return (Date1.Year == Date2.Year) ? ((Date1.Month == Date2.Month) ?
			((Date1.Day == Date2.Day) ? true : false) : false) : false;
	}
	bool IsDateEqualDate2(ClsDate Date2) {

		return IsDate1EqualDate2(*this, Date2);
	}

	// Problem 15: 
	static bool IsLastDayInMonth(ClsDate Date) {
		return (Date.Day == NumberOfDaysInMonth(Date.Month, Date.Year));
	}
	bool isLastDayInMonth() {
		return  IsLastDayInMonth(*this);
	}

	static  bool IsLastMonthInYear(short Month) {

		return (Month == 12);
	}
	bool isLastMonthInYear() {

		return IsLastMonthInYear(_Month);
	}

	// Problem 16: 
	static ClsDate IncreaseDateByOneDay(ClsDate Date)
	{
		if (IsLastDayInMonth(Date))
		{
			if (IsLastMonthInYear(Date.Month))
			{
				Date.Month = 1;
				Date.Day = 1;
				Date.Year++;
			}
			else
			{
				Date.Day = 1;
				Date.Month++;
			}
		}
		else
		{
			Date.Day++;
		}
		return Date;
	}
	ClsDate IncreaseDateByOneDay() {

		return IncreaseDateByOneDay(*this);
	}

	// Problem 17:
	static int getDiffrenceInDays(ClsDate Date1, ClsDate Date2, bool includeENdDay = false) {

		int Days = 0;

		while (IsDate1BeforeDate2(Date1, Date2)) {

			Days++;
			Date1 = IncreaseDateByOneDay(Date1);

		}
		return includeENdDay ? ++Days : Days;
	}
	int getDiffrenceInDays(ClsDate Date2, bool includeENdDay = false) {

		return getDiffrenceInDays(*this, Date2, includeENdDay);
	}

	// Problem 18: 
	static ClsDate GetSystemDate() {

		ClsDate Date;

		time_t t = time(0);
		tm* now=localtime(&t);

		Date.Day = now->tm_mday;
		Date.Month = now->tm_mon + 1;
		Date.Year = now->tm_year + 1900;

		return Date;
	}

	// Problem 19: 
	static void SwapDates(ClsDate& Date1, ClsDate& Date2) {
		ClsDate TempDate;

		TempDate.Year = Date1.Year;
		TempDate.Month = Date1.Month;
		TempDate.Day = Date1.Day;

		Date1.Year = Date2.Year;
		Date1.Month = Date2.Month;
		Date1.Day = Date2.Day;

		Date2.Year = TempDate.Year;
		Date2.Month = TempDate.Month;
		Date2.Day = TempDate.Day;
	}

	// Problem 19:
	static  int getDiffrenceInDaysNegative(ClsDate Date1, ClsDate Date2, bool IncludeEndDay = false) {


		int Days = 0;
		short SwapFalgeValue = 1;

		if (!IsDate1BeforeDate2(Date1, Date2)) {
			SwapDates(Date1, Date2);
			SwapFalgeValue = -1;

		}
		while (IsDate1BeforeDate2(Date1, Date2)) {

			Days++;
			Date1 = IncreaseDateByOneDay(Date1);
		}
		return IncludeEndDay ? ++Days * SwapFalgeValue : Days * SwapFalgeValue;
	}
	int  getDiffrenceInDaysNegative(ClsDate Date2, bool IncludeEndDay = false) {

		return  getDiffrenceInDaysNegative(*this, Date2, IncludeEndDay);
	}

	// Problem 20..32:
	static ClsDate IncreaseDateByXDays(short Days, ClsDate Date)
	{
		for (short i = 1; i <= Days; i++) {
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}

	ClsDate IncreaseDateByXDays(short Days) {

		return  IncreaseDateByXDays(Days, *this);
	}

	static  ClsDate IncreaseDateByOneWeek(ClsDate & Date)
	{
		for (int i = 1; i <= 7; i++) {
			Date = IncreaseDateByOneDay(Date);
		}
		return Date;
	}
	void increaseDateByOneWeek() {

		IncreaseDateByOneWeek(*this);
	}

	static  ClsDate IncreaseDateByXWeeks(short Weeks, ClsDate & Date)
	{
		for (short i = 1; i <= Weeks; i++) {
			Date = IncreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void  IncreaseDateByXWeeks(short Weeks) {
        IncreaseDateByXWeeks(Weeks, *this);
	}

	static  ClsDate IncreaseDateByOneMonth(ClsDate & Date)
	{
		if (Date.Month == 12) {
			Date.Month = 1;
			Date.Year++;
		}
		else {

			Date.Month++;
		}
		short NumberOfDaysInCurrentMonth = NumberOfDaysInMonth(Date.Month, Date.Year);

		if (Date.Day > NumberOfDaysInCurrentMonth) {

			Date.Day = NumberOfDaysInCurrentMonth;

		}
		return Date;
	}
	void IncreaseDateByOneMonth() {

		IncreaseDateByOneMonth(*this);
	}

	static  ClsDate IncreaseDateByXMonths(short Months, ClsDate & Date)
	{
		for (short i = 1; i <= Months; i++) {
			Date = IncreaseDateByOneMonth(Date);
		}
		return Date;
	}
	void IncreaseDateByXMonths(short Months) {
	 IncreaseDateByXMonths(Months, *this);
	}


	static  ClsDate IncreaseDateByOneYear(ClsDate & Date)
	{
		Date.Year++;
		return Date;
	}
	 void increaseDateByOneYear() {

		 IncreaseDateByOneYear(*this);
	}

	static  ClsDate IncreaseDateByXYears(short Years, ClsDate & Date)
	{
		for (short i = 1; i <= Years; i++) {
			Date = IncreaseDateByOneYear(Date);
		}
		return Date;
	}
	void IncreaseDateByXYears(short Years) {

	  IncreaseDateByXYears(Years, *this);
	}

	static ClsDate IncreaseDateByXYearsFaster(short Years, ClsDate & Date)
	{
		Date.Year += Years;
		return Date;
	}
	void IncreaseDateByXYearsFaster(short Years) {

		IncreaseDateByXYearsFaster(Years, *this);
	}


	static ClsDate IncreaseDateByOneDecade(ClsDate& Date)
	{
		Date.Year += 10;
		return Date;
	}
	void IncreaseDateByOneDecade() {

		 IncreaseDateByOneDecade(*this);
	}

	static ClsDate IncreaseDateByXDecades(short Decade, ClsDate& Date)
	{
		for (short i = 1; i <= Decade * 10; i++) {
			Date = IncreaseDateByOneYear(Date);
		}
		return Date;
	}
	void IncreaseDateByXDecades(short Decade) {

		 IncreaseDateByXDecades(Decade, *this);
	}

	static ClsDate IncreaseDateByXDecadesFaster(short Decade, ClsDate& Date)
	{
		Date.Year += Decade * 10;
		return Date;
	}
	void IncreaseDateByXDecadesFaster(short Decade) {
		 IncreaseDateByXDecadesFaster(Decade, *this);
	}


	static  ClsDate IncreaseDateByOneCentury(ClsDate& Date)
	{
		Date.Year += 100;
		return Date;
	}
	void  IncreaseDateByOneCentury() {
		 IncreaseDateByOneCentury(*this);
	}

	static ClsDate IncreaseDateByOneMillennium(ClsDate& Date)
	{
		Date.Year += 1000;
		return Date;
	}
	void IncreaseDateByOneMillennium() {
		 IncreaseDateByOneMillennium(*this);
	}
	//Problem 33to46

	static ClsDate DecreaseDateByOneDay(ClsDate Date)
	{

		if (Date.Day == 1)
		{
			if (Date.Month == 1)
			{
				Date.Month = 12;
				Date.Day = 31;
				Date.Year--;
			}
			else
			{
				Date.Month--;
				Date.Day = NumberOfDaysInMonth(Date.Month, Date.Year);
			}
		}
		else
		{
			Date.Day--;
		}
		return Date;
	}
	void DecreaseDateByOneDay() {
		DecreaseDateByOneDay(*this);
	}

	static ClsDate DecreaseDateByXDays(short Days, ClsDate &Date)
	{
		for (short i = 1; i <= Days; i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}

	void DecreaseDateByXDays(short Days) {
		DecreaseDateByXDays(Days, *this);
	}


	static ClsDate DecreaseDateByOneWeek(ClsDate &Date)
	{
		for (int i = 1; i <= 7; i++)
		{
			Date = DecreaseDateByOneDay(Date);
		}
		return Date;
	}
	void DecreaseDateByOneWeek() {

		  DecreaseDateByOneWeek(*this);
	}


	static ClsDate DecreaseDateByXWeeks(short Weeks, ClsDate &Date)
	{
		for (short i = 1; i <= Weeks; i++)
		{
			Date = DecreaseDateByOneWeek(Date);
		}
		return Date;
	}
	void DecreaseDateByXWeeks(short Weeks) {
		 DecreaseDateByXWeeks(Weeks, *this);
	}

	static ClsDate DecreaseDateByOneMonth(ClsDate &Date)
	{
		if (Date.Month == 1)
		{
			Date.Month = 12;
			Date.Year--;
		}
		else
		{
			Date.Month--;
		}
		short NumberOfDaysInCurrentMonth =
			NumberOfDaysInMonth(Date.Month, Date.Year);
		if (Date.Day > NumberOfDaysInCurrentMonth)
		{
			Date.Day = NumberOfDaysInCurrentMonth;
		}
		return Date;
	}
	void DecreaseDateByOneMonth() {
		 DecreaseDateByOneMonth(*this);
	}

	static ClsDate DecreaseDateByXMonths(short Months, ClsDate &Date)
	{
		for (short i = 1; i <= Months; i++)
		{
			Date = DecreaseDateByOneMonth(Date);
		}
		return Date;
	}
	void DecreaseDateByXMonths(short Months){
		 DecreaseDateByXMonths(Months, *this);
}



	 static ClsDate DecreaseDateByOneYear(ClsDate &Date)
	{
		Date.Year--;
		return Date;
	}
	 void DecreaseDateByOneYear() {
		  DecreaseDateByOneYear(*this);
	 }

	 static ClsDate DecreaseDateByXYears(short Years, ClsDate &Date)
	{
		for (short i = 1; i <= Years; i++)
		{
			Date = DecreaseDateByOneYear(Date);
		}
		return Date;
	}

	 void DecreaseDateByXYears(short Years) {
		  DecreaseDateByXYears(Years, *this);
	 }



	 static ClsDate DecreaseDateByXYearsFaster(short Years, ClsDate &Date)
	{
		Date.Year -= Years;
		return Date;
	}
	 void DecreaseDateByXYearsFaster(short Years) {
		  DecreaseDateByXYearsFaster(Years, *this);
	 }

	 static ClsDate DecreaseDateByOneDecade(ClsDate &Date)
	{
		
		Date.Year -= 10;
		return Date;
	}
	 void DecreaseDateByOneDecade() {
		  DecreaseDateByOneDecade(*this);
	 }

	 static ClsDate DecreaseDateByXDecades(short Decade, ClsDate &Date)
	{
		for (short i = 1; i <= Decade * 10; i++)
		{
			Date = DecreaseDateByOneYear(Date);
		}
		return Date;
	}
	 void DecreaseDateByXDecades(short Decade) {

	
		 DecreaseDateByXDecades(Decade, *this);

	 }

	 static ClsDate DecreaseDateByXDecadesFaster(short Decade, ClsDate &Date)
	{
		Date.Year -= Decade * 10;
		return Date;
	}
	 void DecreaseDateByXDecadesFaster(short Decade) {
		  DecreaseDateByXDecadesFaster(Decade, *this);
	 }

	 static ClsDate DecreaseDateByOneCentury(ClsDate &Date)
	{
		
		Date.Year -= 100;
		return Date;
	}
	 void DecreaseDateByOneCentury() {
		 DecreaseDateByOneCentury(*this);
	 }

	static ClsDate DecreaseDateByOneMillennium(ClsDate &Date)
	{
		
		Date.Year -= 1000;
		return Date;
	}
	void DecreaseDateByOneMillennium() {
		 DecreaseDateByOneMillennium(*this);
	}

	//Problem 47 to 53
	 static bool IsEndOfWeek(ClsDate Date)
	{
		return DayOfWeekOrder(Date.Day,Date.Month,Date.Year) == 6;
	}

	 bool IsEndOfWeek() {
		 return IsEndOfWeek(*this);
	 }

	 static bool IsWeekend(ClsDate Date)
	{
		
		short DayIndex = DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
		return (DayIndex == 6 || DayIndex == 5);
	}

	 bool IsWeekend() {
		 return IsWeekend(*this);
	 }

	 static bool IsBusinessDay(ClsDate Date)

	{
	
		return !IsWeekend(Date);
	}

	 bool IsBusinessDay() {
		 return  IsBusinessDay(*this);
	 }

	 static short DaysUntilTheEndOfWeek(ClsDate Date)
	{
		return 6 - DayOfWeekOrder(Date.Day, Date.Month, Date.Year);
	}
	 short DaysUntilTheEndOfWeek() {
		 return  DaysUntilTheEndOfWeek(*this);
	 }

	 static short DaysUntilTheEndOfMonth(ClsDate Date)
	{
		ClsDate EndOfMonthDate;

		EndOfMonthDate.Day = NumberOfDaysInMonth(Date.Month, Date.Year);;
		EndOfMonthDate.Month = Date.Month;
		EndOfMonthDate.Year = Date.Year;

		return getDiffrenceInDays(Date, EndOfMonthDate, true);
	}
	 short DaysUntilTheEndOfMonth() {
		 return DaysUntilTheEndOfMonth(*this);
	 }


	 static short DaysUntilTheEndOfYear(ClsDate Date)
	{
		ClsDate EndOfMonthDate;

		EndOfMonthDate.Day = 31;
		EndOfMonthDate.Month = 12;
		EndOfMonthDate.Year = Date.Year;

		return getDiffrenceInDays(Date, EndOfMonthDate, true);
	}
	 short DaysUntilTheEndOfYear() {
		 return  DaysUntilTheEndOfYear(*this);
	 }
	 //Problem 54
	 static short CalculateBuisnessDays(ClsDate DateFrom, ClsDate DateTo) {

		 short DaysCount = 0;
		 while (IsDate1BeforeDate2(DateFrom, DateTo)) {
			 if (IsBusinessDay(DateFrom)) {
				 DaysCount++;
				 DateFrom = IncreaseDateByOneDay(DateFrom);
			 }
		 }
		 return DaysCount;
	 }

	 static short CalculateVacationDays(ClsDate DateFrom, ClsDate DateTo) {
		 short DaysCount = 0;
		 while (IsDate1BeforeDate2(DateFrom, DateTo)) {
			 if (IsBusinessDay(DateFrom)) {
				 DaysCount++;
				 DateFrom = IncreaseDateByOneDay(DateFrom);
			 }
		 }
		 return DaysCount;
	 }
	
	  //Problem 55
	 static   ClsDate CalculateVacationreturnDate(ClsDate DateFrom, short VacationDays) {
		  short WeekEndCounter = 0;
		  while (IsWeekend(DateFrom)) {
			  DateFrom = IncreaseDateByOneDay(DateFrom);

		  }
		  for (short i = 1; i <= VacationDays + WeekEndCounter; i++) {
			  if (IsWeekend(DateFrom))
				  WeekEndCounter++;
			  DateFrom = IncreaseDateByOneDay(DateFrom);
		  }
		  while (IsWeekend(DateFrom)) {
			  DateFrom = IncreaseDateByOneDay(DateFrom);
		  }
	  }
	 ClsDate CalculateVacationreturnDate(short VacationDays) {
		 return CalculateVacationreturnDate(*this, VacationDays);
	 }
	 //Problem 56
	 static  bool IsDate1AfterDate2(ClsDate Date1, ClsDate Date2) {
		 return (!IsDate1BeforeDate2(Date1, Date2) && !IsDate1EqualDate2(Date1, Date2));
	 }
	 bool IsDateAfterDate2( ClsDate Date2) {
		 return IsDate1AfterDate2(*this, Date2);

	 }
	 // Problem 57
	 enum enDateCompare{Before=-1,Equal=0,After=1};

	  static enDateCompare CompareDates(ClsDate Date1, ClsDate Date2) {
		 if (IsDate1BeforeDate2(Date1, Date2))
			 return enDateCompare::Before;
		 if (IsDate1EqualDate2(Date1, Date2))
			 return enDateCompare::Equal;
		 return enDateCompare::After;
	 }

	  enDateCompare CompareDates( ClsDate Date2) {
		  return CompareDates(*this, Date2);
	  }

	  //Problem 62
	  static bool IsValidateDate(ClsDate Date) {

		  if (Date.Day < 1 || Date.Day>31)
			  return false;

		  if (Date.Month < 1 || Date.Month>12)
			  return false;

		  if (Date.Month == 2) {

			  if (isLeapYear(Date.Year)) {

				  if (Date.Day > 29)
					  return false;
			  }

			  else 
			  {
				  if (Date.Day > 28)
					  return false;
			  }
		  }

		  short DaysInMonth = NumberOfDaysInMonth(Date.Month, Date.Year);

		  if (Date.Day > DaysInMonth)

			  return false;

		  return true;
	  }

	  bool IsValid() {
		  return IsValidateDate(*this);
	  }
	  //Problem 65
	  static string ReplaceWordInstring(string S1, string StringToReplace, string sReplaceTo) {
		  short pos = S1.find(StringToReplace);
		  while (pos != std::string::npos) {
			  S1 = S1.replace(pos, StringToReplace.length(), sReplaceTo);
			  pos = S1.find(StringToReplace);
		  }
		  return S1;
	  }


	  static string FormatDate(ClsDate Date, string DateFormat = "dd/mm/yyyy") {
		  string FormatteDateString = "";
		  FormatteDateString = ReplaceWordInstring(DateFormat, "dd", to_string(Date.Day));
		  FormatteDateString = ReplaceWordInstring(FormatteDateString, "mm", to_string(Date.Month));
		  FormatteDateString = ReplaceWordInstring(FormatteDateString, "yyyy", to_string(Date.Year));

		  return FormatteDateString;

	  }

	  string FormatDate(string DateFormat = "dd/mm/yyyy") {
		  return FormatDate(*this, DateFormat);
	  }

}; 
