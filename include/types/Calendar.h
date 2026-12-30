// Calendar: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTSingletonSDM.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"

class BSFixedString;
class Date;
class TESGlobal;

class Calendar : public BSTSingletonSDM<Calendar,BSTSingletonSDMOpStaticBuffer>
{
public:
    void Update(float);
    unsigned int GetYear() const;
    int GetMonth() const;
    char GetDay() const;
    float GetHour() const;
    unsigned int GetDaysPassed() const;
    float GetDaysPassedExact() const;
    unsigned int GetHoursPassed() const;
    float GetHoursPassedExact() const;
    unsigned int GetMidnightsPassed() const;
    int GetDayOfTheWeek() const;
    float GetTimeScale() const;
    void GetTimeDateString(char *, unsigned int, bool) const;
    unsigned int GetPackedDate() const;
    static void GetDateFromDaysPassed(Date &, float);
    static float GetHourFromDaysPassed(float);
    static float GetMinutesFromDaysPassed(float);
    static void GetTimeDateStringForValue(const BSFixedString &, float, BSStringT<char,-1,DynamicMemoryManagementPol> &);
    int ComputeDaysbetween(int, int, int) const;
    void SetRawDaysPassed();

    TESGlobal *pGameYear;   // 0x8
    TESGlobal *pGameMonth;   // 0x10
    TESGlobal *pGameDay;   // 0x18
    TESGlobal *pGameHour;   // 0x20
    TESGlobal *pGameDaysPassed;   // 0x28
    TESGlobal *pTimeScale;   // 0x30
    unsigned int iMidnightsPassed;   // 0x38
    float fRawDaysPassed;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int GetSeason() const;
    const char *GetDayOfWeekString() const;
    static unsigned int UnpackDay(unsigned int);
    static bool CheckTimeSpan(int, float);
    const char *GetOrdinalSuffix(char) const;
};   // 0x40
