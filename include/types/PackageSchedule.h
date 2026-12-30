// PackageSchedule: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PACK_SCHED_DATA.h"

class PackageSchedule
{
public:
    float GetPackageStartTime();
    int GetDuration();
    void Copy(PackageSchedule *);

    PACK_SCHED_DATA PSData;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetStartMonth(int);
    int GetStartDayOfWeek();
    void SetStartDayOfWeek(int);
    char GetStartDate();
    void SetStartDate(char);
    char QStartHour();
    void SetStartHour(char);
    char QStartMins();
    void SetStartMins(char);
    void SetDuration(int);
    bool Compare(PackageSchedule *);
    const char *GetDayOfWeekName();
    const char *GetMonthName();
};   // 0xc
