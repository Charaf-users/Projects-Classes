#pragma warning (disable :4996)
#pragma once

#include<iostream>
#include"ClsDate.h"
using namespace std;

class ClsPeriod

{
public:

    ClsDate StartDate;
    ClsDate EndDate;

    ClsPeriod(ClsDate StartDate, ClsDate DateTo)
    {
        this->StartDate = StartDate;
        this->EndDate = EndDate;

    }

    static bool IsOverlapPeriods(ClsPeriod Period1, ClsPeriod Period2)
    {

        if (
            ClsDate::CompareDates(Period2.EndDate, Period1.StartDate) == ClsDate::enDateCompare::Before
            ||
            ClsDate::CompareDates(Period2.StartDate, Period1.EndDate) == ClsDate::enDateCompare::After
            )
            return false;
        else
            return true;

    }


    bool IsOverLapWith(ClsPeriod Period2)
    {
        return IsOverlapPeriods(*this, Period2);
    }

    void Print()
    {
        cout << "Period Start: ";
        StartDate.Print();


        cout << "Period End: ";
        EndDate.Print();


    }


};

