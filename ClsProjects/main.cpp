#include<iostream>
#include<string>
#include"ClsString.h"
#include"ClsDate.h"


using namespace std;


int main() {

	ClsDate Date1(10,9, 2022);
	ClsDate Date2("10/9/2022");
	ClsDate Date3;
	ClsDate Date4(377,2022);
	Date1.Print();
	Date2.Print();
	Date3.Print();
	Date4.Print();

	Date1.IncreaseDateByOneMonth();
	cout<<Date2.FormatDate("mm/dd/yyyy");



	 system("pause>0");
	return 0;


}