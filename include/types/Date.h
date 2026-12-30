// Date: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct FullDate;

struct FullDateYear;
class Date
{
public:
    unsigned short GetYear() const;
    unsigned short GetDay() const;
    int GetMonth() const;
    int IsHoliday() const;
    static FullDate GetHolidayDate(int);
    static FullDate CalculateFullDate(unsigned short);

    unsigned short sDate;   // 0x0
    unsigned short sYear;   // 0x2

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned short GetDate() const;
    FullDate GetFullDate() const;
    FullDateYear GetFullDateYear() const;
    unsigned short GetDayOfTheWeek() const;
    static unsigned short GetDaysInMonth(int);
    static unsigned short GetDaysBeforeMonth(int);
    static unsigned short GetDaysInYear();
    static unsigned short CalculateDate(FullDate);
    static unsigned short CalculateDate(unsigned short, unsigned short);
};   // 0x4
