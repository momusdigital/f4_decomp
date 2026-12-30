// Functions of shared/misc/Date in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "enums/CALENDAR_MONTH.h"
#include "enums/HOLIDAY.h"

// @f4 0x1401ce2e0  shared/misc/Date.cpp:47
namespace ns_Date_ctor {
// Value-initializes a two-halfword struct and returns this.
// src: reasoned
struct CompactPairHeader {
    uint16_t first;
    uint16_t second;
    CompactPairHeader();
};

CompactPairHeader::CompactPairHeader() : first(0), second(0) {}
}   // namespace ns_Date_ctor

// @f4 0x1401ce2f0  shared/misc/Date.cpp:57
// src: reasoned (a pair of 16-bit values)
struct WordPair
{
    WordPair(uint16_t a, uint16_t b);

    uint16_t first;  // 0x00
    uint16_t second; // 0x02
};

// Constructor.
WordPair::WordPair(uint16_t a, uint16_t b) : first(a), second(b)
{
}

// @f4 0x1401ce310  shared/misc/Date.cpp:68
namespace ns_Date_ctor_ushort_2 {
extern const uint16_t Date_DaysInMonth[];
extern const uint16_t Date_DaysBeforeMonth[];

class Date
{
public:
    Date(uint16_t asDay, uint16_t asMonth, uint16_t asYear);

    uint16_t usDayOfYear;
    uint16_t usYear;
};

// src: PC_PDB_2019 0x1401ce310
Date::Date(uint16_t asDay, uint16_t asMonth, uint16_t asYear)
{
    int iDay = asDay - 1;
    if (asMonth > 12)
        asMonth = 12;
    else if (asMonth < 1)
        asMonth = 1;
    int iLast = Date_DaysInMonth[asMonth] - 1;
    usDayOfYear = (uint16_t)((iDay < iLast ? iDay : iLast) + Date_DaysBeforeMonth[asMonth]);
    usYear = asYear;
}
}   // namespace ns_Date_ctor_ushort_2

// @f4 0x1401ce380  shared/misc/Date.cpp:77
namespace ns_Date_ctor_2 {
struct Arg1;
struct Date;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
};

struct Date
{
	unsigned short sDate;
	unsigned short sYear;
};

Date* Date_ctor_2(Date* apThis, Arg1* aDate)
{
	apThis->sDate = (unsigned short)aDate->u0;
	apThis->sYear = (unsigned short)aDate->u2;
	return apThis;
}
}   // namespace ns_Date_ctor_2

// @f4 0x1401ce3a0  shared/misc/Date.cpp:85
// Does nothing (an empty override or callback).
void Date_dtor()
{
}

// @f4 0x1401ce3b0  shared/misc/Date.cpp:93
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint16_t value;
};

// Reads the value through argument 1.
uint16_t Date_GetDate(Owner* p) { return p->value; }

// @f4 0x1401ce3c0  shared/misc/Date.cpp:101
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int Date_GetYear(UnkObject* self) {
    return self->unk02;
}

// @f4 0x1401ce3d0  shared/misc/Date.cpp:111
namespace ns_Date_GetFullDate {
struct Object;
struct Arg1;

struct Object
{
	unsigned short u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 Date_CalculateFullDate(unsigned int);

Arg1* Date_GetFullDate(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = Date_CalculateFullDate(apThis->u0);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace ns_Date_GetFullDate

// @f4 0x1401ce400  shared/misc/Date.cpp:119
namespace ns_Date_GetFullDateYear {
extern "C" uint64_t Date_CalculateFullDate(uint16_t value);

struct Out {
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
};

extern "C" Out* Date_GetFullDateYear(uint16_t* self, Out* out)
{
    uint64_t result = Date_CalculateFullDate(*self);
    out->unk00 = static_cast<uint32_t>(result);
    out->unk04 = static_cast<uint16_t>(result >> 32);
    out->unk06 = self[1];
    return out;
}
}   // namespace ns_Date_GetFullDateYear

// @f4 0x1401ce440  shared/misc/Date.cpp:134
struct Date;

struct Date
{
	unsigned short sDate;
    unsigned __int64 GetDay();
};

unsigned __int64 Date_CalculateFullDate(unsigned int);

unsigned __int64 Date::GetDay()
{
	unsigned __int64 r0 = Date_CalculateFullDate(sDate);
	return r0 >> 0x20;
}

// @f4 0x1401ce460  shared/misc/Date.cpp:142
namespace ns_Date_GetMonth {
struct IndexLocation
{
    unsigned int index;
    unsigned short offset;
};

extern IndexLocation Date_CalculateFullDate(unsigned short value);

IndexLocation Date_GetMonth(const unsigned short* value)
{
    return Date_CalculateFullDate(*value);
}
}   // namespace ns_Date_GetMonth

// @f4 0x1401ce470  shared/misc/Date.cpp:151
// Reasoned: the day of the week of the stored day count.
struct Date_GetDayOfTheWeek_Date
{
    uint16_t Date_GetDayOfTheWeek() const;
    uint16_t days;
};

uint16_t Date_GetDayOfTheWeek_Date::Date_GetDayOfTheWeek() const
{
    return (uint16_t)(days % 7);
}

// @f4 0x1401ce4a0  shared/misc/Date.cpp:159
namespace ns_Date_IsHoliday {
enum CALENDAR_MONTH { MONTH_FIRST=0 };
enum HOLIDAY { HOLIDAY_NONE=-1,HOLIDAY_FIRST=0,HOLIDAY_COUNT=15 };
struct FullDate { CALENDAR_MONTH month;unsigned short sDay; };
extern FullDate Date_Holidays[15];
class Date {
public:
 unsigned short sDate,sYear;
 static FullDate CalculateFullDate(unsigned short);
 static FullDate GetHolidayDate(HOLIDAY holiday) {
  FullDate date;
  date.month=MONTH_FIRST;date.sDay=0;
  if(holiday<HOLIDAY_COUNT) { date.month=Date_Holidays[holiday].month;date.sDay=Date_Holidays[holiday].sDay; }
  return date;
 }
 HOLIDAY IsHoliday() const;
};
// src: PC_PDB_2019 0x1401ce4a0
HOLIDAY Date::IsHoliday() const
{
 FullDate fulldateTemp=CalculateFullDate(sDate);
 for(unsigned short holiday=0;holiday<HOLIDAY_COUNT;++holiday) {
  FullDate holidayDate=GetHolidayDate(static_cast<HOLIDAY>(holiday));
  if(fulldateTemp.month==holidayDate.month && fulldateTemp.sDay==holidayDate.sDay) return static_cast<HOLIDAY>(holiday);
 }
 return HOLIDAY_NONE;
}
}   // namespace ns_Date_IsHoliday

// @f4 0x1401ce610  shared/misc/Date.cpp:222
namespace ns_Date_operator_assign {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned short u0;
	unsigned short u2;
};

struct Object
{
	unsigned short u0;
	unsigned short u2;
};

Object* Date_operator_assign(Object* apThis, Arg1* aDate)
{
	apThis->u0 = (unsigned short)aDate->u0;
	apThis->u2 = (unsigned short)aDate->u2;
	return apThis;
}
}   // namespace ns_Date_operator_assign

// @f4 0x1401ce630  shared/misc/Date.cpp:234
namespace ns_Date_operator_add_assign {
extern uint16_t Date_sDaysInYear;

struct TimeValue
{
    uint16_t fraction;
    uint16_t whole;
};

TimeValue* Date_operator_add_assign(TimeValue* time, uint16_t asDays)
{
    time->fraction = (uint16_t)(time->fraction + asDays);
    uint16_t limit = Date_sDaysInYear;
    while (time->fraction > limit)
    {
        time->fraction = (uint16_t)(time->fraction - limit);
        time->whole = (uint16_t)(time->whole + 1);
        limit = Date_sDaysInYear;
    }
    return time;
}
}   // namespace ns_Date_operator_add_assign

// @f4 0x1401ce680  shared/misc/Date.cpp:251
namespace ns_Date_operator_sub_assign {
extern "C" uint16_t Date_sDaysInYear;

struct Date_operator_sub_assign_Struct {
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" Date_operator_sub_assign_Struct* Date_operator_sub_assign(Date_operator_sub_assign_Struct* self, uint16_t asDays)
{
    uint16_t value = self->unk00;
    uint16_t diff = static_cast<uint16_t>(value - asDays);
    if (static_cast<int16_t>(diff) < 0) {
        do {
            uint16_t count = self->unk02;
            if (count == 0) {
                break;
            }
            diff = static_cast<uint16_t>(diff + Date_sDaysInYear);
            --count;
            self->unk02 = count;
        } while (static_cast<int16_t>(diff) < 0);
    }
    self->unk00 = static_cast<uint16_t>(value - diff);
    return self;
}
}   // namespace ns_Date_operator_sub_assign

// @f4 0x1401ce6c0  shared/misc/Date.cpp:269
namespace ns_Date_operator_eq {
struct TargetStruct
{
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" bool Date_operator_eq(TargetStruct* self, TargetStruct* aDate)
{
    if (self->unk00 == aDate->unk00)
    {
        if (self->unk02 == aDate->unk02)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_Date_operator_eq

// @f4 0x1401ce6e0  shared/misc/Date.cpp:281
extern "C" bool Date_operator_ne(uint16_t* self, uint16_t* other)
{
    if (self[0] == other[0] && self[1] == other[1])
    {
        return false;
    }

    return true;
}

// @f4 0x1401ce700  shared/misc/Date.cpp:293
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct Date_operator_lt_Version
{
    bool Date_operator_lt(const Date_operator_lt_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool Date_operator_lt_Version::Date_operator_lt(const Date_operator_lt_Version& other) const
{
    if (major < other.major)
        return true;
    if (major > other.major)
        return false;
    return minor < other.minor ? true : false;
}

// @f4 0x1401ce730  shared/misc/Date.cpp:309
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct Date_operator_le_Version
{
    bool Date_operator_le(const Date_operator_le_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool Date_operator_le_Version::Date_operator_le(const Date_operator_le_Version& other) const
{
    if (major < other.major)
        return true;
    if (major > other.major)
        return false;
    return minor <= other.minor ? true : false;
}

// @f4 0x1401ce760  shared/misc/Date.cpp:325
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct Date_operator_gt_Version
{
    bool Date_operator_gt(const Date_operator_gt_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool Date_operator_gt_Version::Date_operator_gt(const Date_operator_gt_Version& other) const
{
    if (major < other.major)
        return false;
    if (major > other.major)
        return true;
    return minor > other.minor ? true : false;
}

// @f4 0x1401ce790  shared/misc/Date.cpp:341
namespace ns_Date_operator_ge {
struct TargetStruct
{
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" bool Date_operator_ge(TargetStruct* self, TargetStruct* aDate)
{
    if (self->unk02 < aDate->unk02)
    {
        return false;
    }

    if (self->unk02 > aDate->unk02)
    {
        return true;
    }

    if (self->unk00 >= aDate->unk00)
    {
        return true;
    }

    return false;
}
}   // namespace ns_Date_operator_ge

// @f4 0x1401ce7c0  shared/misc/Date.cpp:358
namespace ns_Date_GetDaysInMonth {
extern const uint16_t Date_DaysInMonth[13];

// The table value for 1..12; any other index gets entry 0.
uint16_t Date_GetDaysInMonth(int aIndex)
{
    if (aIndex < MONTH_JANUARY || aIndex > MONTH_DECEMBER)
        return Date_DaysInMonth[0];
    return Date_DaysInMonth[aIndex];
}
}   // namespace ns_Date_GetDaysInMonth

// @f4 0x1401ce7f0  shared/misc/Date.cpp:373
extern uint16_t Date_DaysBeforeMonth[13];

// Reasoned: the value for 1..12, else the default (entry 0).
uint16_t Date_GetDaysBeforeMonth(int32_t index)
{
    if ((uint32_t)(index - 1) <= 11)
        return Date_DaysBeforeMonth[index];
    return Date_DaysBeforeMonth[0];
}

// @f4 0x1401ce820  shared/misc/Date.cpp:388
namespace ns_Date_GetHolidayDate {
struct SmallStatePacket {
  uint32_t value;
  uint16_t flags;
};
extern const SmallStatePacket Date_Holidays[];

// src: reasoned lookup of the compact state for one of fifteen indexed types.
SmallStatePacket GetIndexedSmallState(int32_t aIndex) {
  SmallStatePacket retVal;
  retVal.value = 0;
  retVal.flags = 0;
  if (aIndex < HOLIDAY_COUNT) {
    retVal.value = Date_Holidays[aIndex].value;
    retVal.flags = Date_Holidays[aIndex].flags;
  }
  return retVal;
}
}   // namespace ns_Date_GetHolidayDate

// @f4 0x1401ce860  shared/misc/Date.cpp:407
namespace ns_Date_GetDaysInYear {
extern uint16_t Date_sDaysInYear;

uint32_t Date_GetDaysInYear()
{
    return Date_sDaysInYear;
}
}   // namespace ns_Date_GetDaysInYear

// @f4 0x1401ce870  shared/misc/Date.cpp:418
namespace ns_Date_CalculateDate_ushort {
extern const uint16_t Date_DaysInMonth[];
extern const uint16_t Date_DaysBeforeMonth[];

// Day of the year (0-based) for a day and month, clamping both.
uint32_t Date_CalculateDate_ushort(uint16_t aDay, uint16_t aMonth) {
    int32_t dayIndex = aDay - 1;
    uint16_t clamped = aMonth;
    if (clamped > 12) {
        clamped = 12;
    } else if (clamped < 1) {
        clamped = 1;
    }
    int32_t lastDay = Date_DaysInMonth[clamped] - 1;
    return (dayIndex < lastDay ? dayIndex : lastDay) + Date_DaysBeforeMonth[clamped];
}
}   // namespace ns_Date_CalculateDate_ushort

// @f4 0x1401ce8c0  shared/misc/Date.cpp:434
namespace ns_Date_CalculateDate_FullDate {
struct CategoryTables
{
    uint8_t unknown000[0x36d9a00];
    uint16_t maxCounts[16];
    uint16_t startIndices[16];
};

extern CategoryTables lambda_1472f570_operator_call_helper;

int Date_CalculateDate_FullDate(uint64_t aFullDate)
{
    int position = (int)(uint16_t)(aFullDate >> 32) - 1;
    uint16_t category = (uint16_t)aFullDate;
    if (category > 12)
        category = 12;
    else if (category < 1)
        category = 1;
    int count = lambda_1472f570_operator_call_helper.maxCounts[category];
    int start = lambda_1472f570_operator_call_helper.startIndices[category];
    --count;
    return ((position < count) ? position : count) + start;
}
}   // namespace ns_Date_CalculateDate_FullDate

// @f4 0x1401ce920  shared/misc/Date.cpp:443
namespace ns_Date_CalculateFullDate {
// Field names: src: reasoned name
struct FullDate
{
    uint32_t month;
    uint16_t day;
};

extern uint16_t Date_DaysBeforeMonth[];
extern uint16_t Date_sDaysInYear;

class Date
{
public:
    static FullDate CalculateFullDate(uint16_t dayOfYear);
};

// src: PC_PDB_2019 0x1401ce920
FullDate Date::CalculateFullDate(uint16_t aDate)
{
    uint32_t month = 1;
    uint16_t day = Date_sDaysInYear - 1;
    if (aDate < day)
        day = aDate;

    for (; month < 13; ++month) {
        if (day < Date_DaysBeforeMonth[month + 1])
            break;
    }

    FullDate fulldateReturn;
    fulldateReturn.month = month;
    fulldateReturn.day = day - Date_DaysBeforeMonth[month];
    return fulldateReturn;
}
}   // namespace ns_Date_CalculateFullDate

// @f4 0x1401ce9d0  bscore/bscoremath.inl:47
// src: reasoned — clamps a stored unsigned word to an inclusive interval.
void ClampStoredWord(uint16_t *value, uint16_t minimum, uint16_t maximum) {
  if (*value > maximum) {
    *value = maximum;
  } else if (*value < minimum) {
    *value = minimum;
  }
}
