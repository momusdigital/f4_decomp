// src/f4staging/f4blk_1401c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x1401ce0a0
namespace f4m_1401ce0a0 {
struct DispatchView1401ce0a0 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView1401ce0a0* view, uint32_t index, uint32_t width);

void FUN_1401ce0a0(void* self, uint32_t index)
{
    DispatchView1401ce0a0 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_1401ce0a0

// @f4 0x1401ce150
namespace f4m_1401ce150 {
// Reference-counted base object; slot 1 of its vtable is the self-delete entry.
struct UnkRefObject {
    virtual void Unk00();
    virtual void DeleteThis();
    long refCount;      // 0x08

    bool DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        return count == 0;
    }
};

// Pointer array with a 16-bit element count.
struct UnkPointerArray {
    uint64_t unk00;         // 0x00
    UnkRefObject** data;    // 0x08
    uint16_t capacity;      // 0x10
    uint16_t size;          // 0x12
    uint16_t growBy;        // 0x14
};

// FUN_1401ce150: releases every element, then marks the array empty.
void FUN_1401ce150(UnkPointerArray* self) {
    for (uint16_t i = 0; i < self->size; ++i) {
        UnkRefObject* item = self->data[i];
        if (item) {
            self->data[i] = 0;
            if (item->DecRefCount())
                item->DeleteThis();
        }
    }
    self->size = 0;
    self->growBy = 0;
}
}   // namespace f4m_1401ce150

// @f4 0x1401ce1b0
namespace f4m_1401ce1b0 {
// src: PDB 1.10.155 (NiPSysMeshEmitter::RemoveAllGeometryEmitters)

// An object of the engine's reference-counted hierarchy: vtable at +0, count at +8.
class GeometryEmitter {
public:
    virtual ~GeometryEmitter();
    virtual void DeleteThis();
    void DecRefCount();
    long m_uiRefCount;
};

inline void GeometryEmitter::DecRefCount()
{
    long lOldCount = _InterlockedDecrement(&m_uiRefCount);
    if (lOldCount == 0)
        DeleteThis();
}

// The engine's fixed-size pointer array: block at +0, then 16-bit capacity, size and grow-by.
struct GeometryEmitterArray {
    GeometryEmitter** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usGrowBy;

    uint16_t GetSize() const { return m_usSize; }
    GeometryEmitter* GetAt(uint16_t usIndex) const { return m_pBase[usIndex]; }
    void SetAt(uint16_t usIndex, GeometryEmitter* pkValue) { m_pBase[usIndex] = pkValue; }
    void SetSize(uint16_t usSize) { m_usSize = usSize; }
    void SetGrowBy(uint16_t usGrowBy) { m_usGrowBy = usGrowBy; }
};

class NiPSysMeshEmitter {
public:
    void RemoveAllGeometryEmitters();

private:
    uint8_t m_unk000[0xa0];
    bool m_bDirty;                              // +0xa0
    uint8_t m_unk0a1[0xb8 - 0xa1];
    GeometryEmitterArray m_kGeometryEmitters;   // +0xb8
};

void NiPSysMeshEmitter::RemoveAllGeometryEmitters()
{
    for (uint16_t i = 0; i < m_kGeometryEmitters.GetSize(); i++)
    {
        GeometryEmitter* pkEmitter = m_kGeometryEmitters.GetAt(i);
        if (pkEmitter)
        {
            m_kGeometryEmitters.SetAt(i, 0);
            pkEmitter->DecRefCount();
        }
    }

    m_kGeometryEmitters.SetSize(0);
    m_kGeometryEmitters.SetGrowBy(0);
    m_bDirty = true;
}
}   // namespace f4m_1401ce1b0

// @f4 0x1401ce2e0
namespace f4m_1401ce2e0 {
// Value-initializes a two-halfword struct and returns this.
// src: reasoned
struct CompactPairHeader {
    uint16_t first;
    uint16_t second;
    CompactPairHeader();
};

CompactPairHeader::CompactPairHeader() : first(0), second(0) {}
}   // namespace f4m_1401ce2e0

// @f4 0x1401ce2f0
namespace f4m_1401ce2f0 {
// src: reasoned (a pair of 16-bit values)
struct WordPair_1401ce2f0
{
    WordPair_1401ce2f0(uint16_t a, uint16_t b);

    uint16_t first;  // 0x00
    uint16_t second; // 0x02
};

// Constructor.
WordPair_1401ce2f0::WordPair_1401ce2f0(uint16_t a, uint16_t b) : first(a), second(b)
{
}
}   // namespace f4m_1401ce2f0

// @f4 0x1401ce310
namespace f4m_1401ce310 {
extern const uint16_t DAT_1436d9a00[];
extern const uint16_t DAT_1436d9a20[];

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
    int iLast = DAT_1436d9a00[asMonth] - 1;
    usDayOfYear = (uint16_t)((iDay < iLast ? iDay : iLast) + DAT_1436d9a20[asMonth]);
    usYear = asYear;
}
}   // namespace f4m_1401ce310

// @f4 0x1401ce380
namespace f4m_1401ce380 {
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



Object* FUN_1401ce380(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned short)apArg1->u0;
	apThis->u2 = (unsigned short)apArg1->u2;
	return apThis;
}
}   // namespace f4m_1401ce380

// @f4 0x1401ce3a0
namespace f4m_1401ce3a0 {
// Does nothing (an empty override or callback).
void FUN_1401ce3a0()
{
}
}   // namespace f4m_1401ce3a0

// @f4 0x1401ce3b0
namespace f4m_1401ce3b0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1401ce3b0 {
    uint16_t value;
};

// Reads the value through argument 1.
uint16_t FUN_1401ce3b0(Owner_1401ce3b0* p) { return p->value; }
}   // namespace f4m_1401ce3b0

// @f4 0x1401ce3c0
namespace f4m_1401ce3c0 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int FUN_1401ce3c0(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_1401ce3c0

// @f4 0x1401ce3d0
namespace f4m_1401ce3d0 {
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

unsigned __int64 FUN_1401ce920(unsigned int);

Arg1* FUN_1401ce3d0(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 r0 = FUN_1401ce920(apThis->u0);
	apArg1->u0 = r0;
	return apArg1;
}
}   // namespace f4m_1401ce3d0

// @f4 0x1401ce400
namespace f4m_1401ce400 {
extern "C" uint64_t FUN_1401ce920(uint16_t value);

struct Out_1401ce400 {
    uint32_t unk00;
    uint16_t unk04;
    uint16_t unk06;
};

extern "C" Out_1401ce400* FUN_1401ce400(uint16_t* self, Out_1401ce400* out)
{
    uint64_t result = FUN_1401ce920(*self);
    out->unk00 = static_cast<uint32_t>(result);
    out->unk04 = static_cast<uint16_t>(result >> 32);
    out->unk06 = self[1];
    return out;
}
}   // namespace f4m_1401ce400

// @f4 0x1401ce440
namespace f4m_1401ce440 {
struct Object;

struct Object
{
	unsigned short u0;
};

unsigned __int64 FUN_1401ce920(unsigned int);

unsigned __int64 FUN_1401ce440(Object* apThis)
{
	unsigned __int64 r0 = FUN_1401ce920(apThis->u0);
	return r0 >> 0x20;
}
}   // namespace f4m_1401ce440

// @f4 0x1401ce460
namespace f4m_1401ce460 {
struct IndexLocation_1401ce460
{
    unsigned int index;
    unsigned short offset;
};

extern IndexLocation_1401ce460 FUN_1401ce920(unsigned short value);

IndexLocation_1401ce460 FUN_1401ce460(const unsigned short* value)
{
    return FUN_1401ce920(*value);
}
}   // namespace f4m_1401ce460

// @f4 0x1401ce470
namespace f4m_1401ce470 {
// Reasoned: the day of the week of the stored day count.
struct FUN_1401ce470_Date
{
    uint16_t FUN_1401ce470() const;
    uint16_t days;
};

uint16_t FUN_1401ce470_Date::FUN_1401ce470() const
{
    return (uint16_t)(days % 7);
}
}   // namespace f4m_1401ce470

// @f4 0x1401ce4a0
namespace f4m_1401ce4a0 {
enum CALENDAR_MONTH { MONTH_FIRST=0 };
enum HOLIDAY { HOLIDAY_NONE=-1,HOLIDAY_FIRST=0,HOLIDAY_COUNT=15 };
struct FullDate { CALENDAR_MONTH month;unsigned short sDay; };
extern FullDate DAT_1436d9a40[15];
class Date {
public:
 unsigned short sDate,sYear;
 static FullDate CalculateFullDate(unsigned short);
 static FullDate GetHolidayDate(HOLIDAY holiday) {
  FullDate date;
  date.month=MONTH_FIRST;date.sDay=0;
  if(holiday<HOLIDAY_COUNT) { date.month=DAT_1436d9a40[holiday].month;date.sDay=DAT_1436d9a40[holiday].sDay; }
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
}   // namespace f4m_1401ce4a0

// @f4 0x1401ce610
namespace f4m_1401ce610 {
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



Object* FUN_1401ce610(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned short)apArg1->u0;
	apThis->u2 = (unsigned short)apArg1->u2;
	return apThis;
}
}   // namespace f4m_1401ce610

// @f4 0x1401ce630
namespace f4m_1401ce630 {
extern uint16_t DAT_1436d9ab8;

struct TimeValue_1401ce630
{
    uint16_t fraction;   
    uint16_t whole;      
};

TimeValue_1401ce630* FUN_1401ce630(TimeValue_1401ce630* time, uint16_t delta)
{
    time->fraction = (uint16_t)(time->fraction + delta);
    uint16_t limit = DAT_1436d9ab8;
    while (time->fraction > limit)
    {
        time->fraction = (uint16_t)(time->fraction - limit);
        time->whole = (uint16_t)(time->whole + 1);
        limit = DAT_1436d9ab8;
    }
    return time;
}
}   // namespace f4m_1401ce630

// @f4 0x1401ce680
namespace f4m_1401ce680 {
extern "C" uint16_t DAT_1436d9ab8;

struct FUN_1401ce680_Struct {
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" FUN_1401ce680_Struct* FUN_1401ce680(FUN_1401ce680_Struct* self, uint16_t amount)
{
    uint16_t value = self->unk00;
    uint16_t diff = static_cast<uint16_t>(value - amount);
    if (static_cast<int16_t>(diff) < 0) {
        do {
            uint16_t count = self->unk02;
            if (count == 0) {
                break;
            }
            diff = static_cast<uint16_t>(diff + DAT_1436d9ab8);
            --count;
            self->unk02 = count;
        } while (static_cast<int16_t>(diff) < 0);
    }
    self->unk00 = static_cast<uint16_t>(value - diff);
    return self;
}
}   // namespace f4m_1401ce680

// @f4 0x1401ce6c0
namespace f4m_1401ce6c0 {
struct TargetStruct
{
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" bool FUN_1401ce6c0(TargetStruct* self, TargetStruct* val)
{
    if (self->unk00 == val->unk00)
    {
        if (self->unk02 == val->unk02)
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_1401ce6c0

// @f4 0x1401ce6e0
namespace f4m_1401ce6e0 {
extern "C" bool FUN_1401ce6e0(uint16_t* self, uint16_t* other)
{
    if (self[0] == other[0] && self[1] == other[1])
    {
        return false;
    }

    return true;
}
}   // namespace f4m_1401ce6e0

// @f4 0x1401ce700
namespace f4m_1401ce700 {
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct FUN_1401ce700_Version
{
    bool FUN_1401ce700(const FUN_1401ce700_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool FUN_1401ce700_Version::FUN_1401ce700(const FUN_1401ce700_Version& other) const
{
    if (major < other.major)
        return true;
    if (major > other.major)
        return false;
    return minor < other.minor ? true : false;
}
}   // namespace f4m_1401ce700

// @f4 0x1401ce730
namespace f4m_1401ce730 {
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct FUN_1401ce730_Version
{
    bool FUN_1401ce730(const FUN_1401ce730_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool FUN_1401ce730_Version::FUN_1401ce730(const FUN_1401ce730_Version& other) const
{
    if (major < other.major)
        return true;
    if (major > other.major)
        return false;
    return minor <= other.minor ? true : false;
}
}   // namespace f4m_1401ce730

// @f4 0x1401ce760
namespace f4m_1401ce760 {
// Reasoned: a (minor, major) 16-bit version; compares by major (0x02) then minor (0x00).
struct FUN_1401ce760_Version
{
    bool FUN_1401ce760(const FUN_1401ce760_Version& other) const;

    uint16_t minor; // 0x00
    uint16_t major; // 0x02
};

bool FUN_1401ce760_Version::FUN_1401ce760(const FUN_1401ce760_Version& other) const
{
    if (major < other.major)
        return false;
    if (major > other.major)
        return true;
    return minor > other.minor ? true : false;
}
}   // namespace f4m_1401ce760

// @f4 0x1401ce790
namespace f4m_1401ce790 {
struct TargetStruct
{
    uint16_t unk00;
    uint16_t unk02;
};

extern "C" bool FUN_1401ce790(TargetStruct* self, TargetStruct* val)
{
    if (self->unk02 < val->unk02)
    {
        return false;
    }

    if (self->unk02 > val->unk02)
    {
        return true;
    }

    if (self->unk00 >= val->unk00)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_1401ce790

// @f4 0x1401ce7c0
namespace f4m_1401ce7c0 {
extern const uint16_t DAT_1436d9a00[13];

// The table value for 1..12; any other index gets entry 0.
uint16_t FUN_1401ce7c0(int index)
{
    if (index < 1 || index > 12)
        return DAT_1436d9a00[0];
    return DAT_1436d9a00[index];
}
}   // namespace f4m_1401ce7c0

// @f4 0x1401ce7f0
namespace f4m_1401ce7f0 {
extern uint16_t DAT_1436d9a20[13];

// Reasoned: the value for 1..12, else the default (entry 0).
uint16_t FUN_1401ce7f0(int32_t index)
{
    if ((uint32_t)(index - 1) <= 11)
        return DAT_1436d9a20[index];
    return DAT_1436d9a20[0];
}
}   // namespace f4m_1401ce7f0

// @f4 0x1401ce820
namespace f4m_1401ce820 {
struct SmallStatePacket {
  uint32_t value;
  uint16_t flags;
};
extern const SmallStatePacket DAT_1436d9a40[];

// src: reasoned lookup of the compact state for one of fifteen indexed types.
SmallStatePacket GetIndexedSmallState(int32_t index) {
  SmallStatePacket state;
  state.value = 0;
  state.flags = 0;
  if (index < 15) {
    state.value = DAT_1436d9a40[index].value;
    state.flags = DAT_1436d9a40[index].flags;
  }
  return state;
}
}   // namespace f4m_1401ce820

// @f4 0x1401ce860
namespace f4m_1401ce860 {
extern uint16_t DAT_1436d9ab8;

uint32_t FUN_1401ce860()
{
    return DAT_1436d9ab8;
}
}   // namespace f4m_1401ce860

// @f4 0x1401ce870
namespace f4m_1401ce870 {
extern const uint16_t DAT_1436d9a00[];
extern const uint16_t DAT_1436d9a20[];

// Day of the year (0-based) for a day and month, clamping both.
uint32_t FUN_1401ce870(uint16_t day, uint16_t month) {
    int32_t dayIndex = day - 1;
    uint16_t clamped = month;
    if (clamped > 12) {
        clamped = 12;
    } else if (clamped < 1) {
        clamped = 1;
    }
    int32_t lastDay = DAT_1436d9a00[clamped] - 1;
    return (dayIndex < lastDay ? dayIndex : lastDay) + DAT_1436d9a20[clamped];
}
}   // namespace f4m_1401ce870

// @f4 0x1401ce8c0
namespace f4m_1401ce8c0 {
struct CategoryTables
{
    uint8_t unknown000[0x36d9a00];
    uint16_t maxCounts[16];
    uint16_t startIndices[16];
};

extern CategoryTables DAT_140000000;

int FUN_1401ce8c0(uint64_t packedValue)
{
    int position = (int)(uint16_t)(packedValue >> 32) - 1;
    uint16_t category = (uint16_t)packedValue;
    if (category > 12)
        category = 12;
    else if (category < 1)
        category = 1;
    int count = DAT_140000000.maxCounts[category];
    int start = DAT_140000000.startIndices[category];
    --count;
    return ((position < count) ? position : count) + start;
}
}   // namespace f4m_1401ce8c0

// @f4 0x1401ce920
namespace f4m_1401ce920 {
// Field names: src: reasoned name
struct FullDate
{
    uint32_t month;
    uint16_t day;
};

extern uint16_t DAT_1436d9a20[];
extern uint16_t DAT_1436d9ab8;

class Date
{
public:
    static FullDate CalculateFullDate(uint16_t dayOfYear);
};

// src: PC_PDB_2019 0x1401ce920
FullDate Date::CalculateFullDate(uint16_t dayOfYear)
{
    uint32_t month = 1;
    uint16_t day = DAT_1436d9ab8 - 1;
    if (dayOfYear < day)
        day = dayOfYear;

    for (; month < 13; ++month) {
        if (day < DAT_1436d9a20[month + 1])
            break;
    }

    FullDate result;
    result.month = month;
    result.day = day - DAT_1436d9a20[month];
    return result;
}
}   // namespace f4m_1401ce920

// @f4 0x1401ce9d0
namespace f4m_1401ce9d0 {
// src: reasoned — clamps a stored unsigned word to an inclusive interval.
void ClampStoredWord(uint16_t *value, uint16_t minimum, uint16_t maximum) {
  if (*value > maximum) {
    *value = maximum;
  } else if (*value < minimum) {
    *value = minimum;
  }
}
}   // namespace f4m_1401ce9d0

// @f4 0x1401ce9f0
namespace f4m_1401ce9f0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401ce9f0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401ce9f0

// @f4 0x1401cea10
namespace f4m_1401cea10 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401cea10(void **item);
};

bool HolderStub::FUN_1401cea10(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401cea10

// @f4 0x1401cea50
namespace f4m_1401cea50 {
extern "C" __declspec(dllimport) int GetUserNameA(char* name, unsigned long* length);
extern "C" __declspec(dllimport) int sprintf(char* buffer, const char* format, ...);

extern char DAT_1458d4c40[512];

struct UserIdentityCache
{
    void FUN_1401cea50();
};

void UserIdentityCache::FUN_1401cea50()
{
    unsigned long nameCapacity = sizeof(DAT_1458d4c40);
    if (GetUserNameA(DAT_1458d4c40, &nameCapacity))
    {
        char diagnostic[272];
        sprintf(diagnostic, "User Name: %s", DAT_1458d4c40);
    }
}
}   // namespace f4m_1401cea50

// @f4 0x1401ceaa0
namespace f4m_1401ceaa0 {
extern uint16_t DAT_142e1cc04;
extern uint8_t DAT_145c0a860;

struct NiTimeController;

extern "C" NiTimeController* FUN_141b97e00(void* obj, const void* type);

struct NiAVObject
{
	uint8_t pad00[0x120];
};

struct PriorityEntry
{
	uint8_t pad00[0x1C];
	int8_t priority;
	uint8_t pad1D[0x2B];
};

struct PriorityController
{
	uint8_t pad00[0x48];
	PriorityEntry* entries;
	void** items;
	uint16_t count;
};

// src: PC_PDB_2019 0x1401ceaa0
int GetHighestPriority(NiAVObject* apRoot, NiAVObject* apObj)
{
	if (!apRoot || !apObj)
		return 0;

	PriorityController* controller = (PriorityController*)FUN_141b97e00(apRoot, &DAT_145c0a860);
	if (!controller)
		return 0;

	int count = (uint16_t)controller->count;
	uint16_t index = 0;
	if (count <= 0)
		return 0;

	void** items = controller->items;
	do
	{
		if (items[index] == apObj)
		{
			if (index == DAT_142e1cc04)
				return 0;
			return controller->entries[index].priority;
		}
		++index;
	} while ((uint16_t)index < count);

	return 0;
}
}   // namespace f4m_1401ceaa0

// @f4 0x1401ceb20
namespace f4m_1401ceb20 {
// RemoveScabbard  // src: PDB 1.10.155

struct NiObject {
    void** vtable;
    unsigned int m_uiRefCount;
    char pad0[4];
    BSFixedString m_kName;  // 0x10
};

struct NiNode;

struct NiObjectVTable {
    char pad0[0x20];
    NiNode* (*IsNode_2)(NiObject* self);  // 0x20
};

struct NiChildArray {
    void* vftable;
    NiObject** m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

struct NiNode {
    void** vtable;
    char pad0[0x118];
    NiChildArray m_kChildren;  // 0x120
};

struct NiNodeVTable {
    char pad0[0x1f8];
    void (*DetachChildAt_2)(NiNode* self, unsigned int index);  // 0x1f8
};

extern "C" const char* FUN_141b41fe0(BSFixedString* self);  // BSFixedString::QString  src: PDB 1.10.155

extern "C" const char DAT_142c5e258[];  // "Scb"
extern "C" const char DAT_142c5e260[];  // "FadeNode "

extern "C" char FUN_1401ceb20(NiNode* apNode)
{
    NiNode* node = apNode;
    if (node != nullptr)
    {
    restart:
        for (unsigned int i = 0; i < node->m_kChildren.m_usSize; ++i)
        {
            NiObject* child = node->m_kChildren.m_pBase[i];
            if (child == nullptr)
                continue;

            const char* name = FUN_141b41fe0(&child->m_kName);
            if (name == nullptr)
                continue;

            if (_stricmp(name, DAT_142c5e258) == 0)
            {
                ((NiNodeVTable*)node->vtable)->DetachChildAt_2(node, i);
                return true;
            }
            if (_strnicmp(name, DAT_142c5e260, 9) == 0)
            {
                node = ((NiObjectVTable*)child->vtable)->IsNode_2(child);
                if (node != nullptr)
                    goto restart;
                break;
            }
        }
    }
    return false;
}
}   // namespace f4m_1401ceb20

// @f4 0x1401cebf0
namespace f4m_1401cebf0 {
struct NiRTTI;
struct NiNode;
struct NiSwitchNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;
struct NiUpdateData;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual NiAVObject* IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsBhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();

    uint32_t referenceCount;
};

struct NiTimeController : NiObject
{
    virtual void Start(float time);
    virtual void Stop();
    virtual void Update(NiUpdateData& updateData);
    virtual void SetTarget(NiAVObject* target);
    virtual bool IsTransformController() const;
    virtual bool IsVertexController() const;
    virtual float ComputeScaledTime(float time);
    virtual void OnPreDisplay();

    uint16_t flags;
    float frequency;
    float phase;
    float lowKeyTime;
    float highKeyTime;
    float startTime;
    float lastTime;
    float weightedLastTime;
    float scaledTime;
    NiAVObject* target;
    NiTimeController* next;
};

struct NiTransform
{
    float rotation[3][4];
    float translation[3];
    float scale;
};

struct NiBound
{
    float center[3];
    float radius;
};

struct NiAVObject : NiObject
{
    const void* name;
    NiTimeController* controllers;
    NiExtraDataContainer* extraData;
    NiNode* parent;
    NiTransform local;
    NiTransform world;
    NiBound worldBound;
    NiTransform previousWorld;
    NiCollisionObject* collisionObject;
    uint64_t flags;
    uintptr_t userData;
    float fadeAmount;
    int8_t multType;
    int8_t meshLodFadeLevel;
    int8_t currentMeshLod;
    int8_t previousMeshLod;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};

void FUN_1401cebf0(NiAVObject* object)
{
    if (!object)
    {
        return;
    }
    for (NiTimeController* controller = object->controllers; controller; controller = controller->next)
    {
        controller->OnPreDisplay();
    }
    if (NiNode* node = object->IsNode())
    {
        for (uint32_t index = 0; index < node->children.length; ++index)
        {
            FUN_1401cebf0(node->children.entries[index]);
        }
    }
}
}   // namespace f4m_1401cebf0

// @f4 0x1401ced80
namespace f4m_1401ced80 {
struct Object;
struct Arg;

// Captures by reference.  src: reasoned name
struct Pack {
    void** result;
    Arg* arg;
};

void FUN_1401d0ca0(Object* object, Pack* pack);

// Runs the worker with a cleared result slot.
void FUN_1401ced80(Object* object, Arg* arg)
{
    void* result = 0;
    Pack pack = { &result, arg };
    FUN_1401d0ca0(object, &pack);
}
}   // namespace f4m_1401ced80

// @f4 0x1401cedc0
namespace f4m_1401cedc0 {
// FUN_1401cedc0: starts a recursive walk of a scene object's tree (FUN_1401d0d60) with a fresh visitor, and returns
// the walk's answer. The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int FUN_1401d0d60(void* object, const WalkVisitor& visitor);   // the recursive walk

int FUN_1401cedc0(void* object)
{
    return FUN_1401d0d60(object, WalkVisitor());
}
}   // namespace f4m_1401cedc0

// @f4 0x1401cede0
namespace f4m_1401cede0 {
uint64_t FUN_1401d0e20(uint64_t, uint64_t);

bool FUN_1401cede0(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    outputValue1 = arg2;
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg2 + 0x8) = static_cast<uint64_t>(0);
    const uint64_t callResult1 = FUN_1401d0e20(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return static_cast<uint32_t>(callResult1) == 1;
}
}   // namespace f4m_1401cede0

// @f4 0x1401cee10
namespace f4m_1401cee10 {
// Runs a type-11 search through FUN_141d71b90 with FUN_1401cfe70 as the per-hit callback and returns the index it
// finds, or -1. The three flags become bits 0-2 of the query. Real name unknown.

struct SearchQuery
{
    void* unk00;            // 00
    uint32_t type;          // 08
    uint32_t unk0c;         // 0c
    uint32_t unk10;         // 10
    uint32_t unk14;         // 14
    void* target;           // 18
    uint32_t result;        // 20
    uint32_t unk24;         // 24
    uint32_t flags;         // 28
    uint32_t unk2c;         // 2c
    void* unk30;            // 30
    bool active;            // 38
};

void FUN_1401cfe70();
void FUN_141d71b90(void* world, SearchQuery* query, void (*callback)());

int32_t FUN_1401cee10(void* world, void* target, bool flag0, bool flag1, bool flag2)
{
    SearchQuery query;
    query.target = target;
    query.unk10 = 0;
    query.type = 0xb;
    query.active = true;
    query.result = 0xffffffff;
    uint32_t flags = 0;
    if (flag0)
        flags = 1;
    query.flags = flags;
    if (flag1)
        query.flags |= 2;
    if (flag2)
        query.flags |= 4;
    FUN_141d71b90(world, &query, FUN_1401cfe70);
    return query.result != 0xffffffff ? (int32_t)query.result : -1;
}
}   // namespace f4m_1401cee10

// @f4 0x1401cee90
namespace f4m_1401cee90 {
// A task handed to the dispatcher.
struct Task
{
    void* object;             // 0x00
    uint32_t op;              // 0x08
    uint32_t pad0c;
    uint32_t value;           // 0x10
    void* result;             // 0x18
    uint32_t index;           // 0x20
    uint32_t pad24;
    uint32_t flags;           // 0x28
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint8_t one;              // 0x38
};

extern "C" void FUN_141d71b90(void* ctx, Task* task, void (*callback)());
extern "C" void FUN_1401cff00();

// Builds the task and runs it.
extern "C" void* FUN_1401cee90(void* ctx, int32_t index, bool first, bool second, bool third)
{
    Task task;
    task.value = 0;
    task.result = 0;
    task.index = index;
    task.op = 0xb;
    task.one = 1;
    int32_t flags = 0;
    if (first)
        flags = 1;
    task.flags = flags;
    if (second)
        task.flags |= 2;
    if (third)
        task.flags |= 4;
    FUN_141d71b90(ctx, &task, &FUN_1401cff00);
    return task.result;
}
}   // namespace f4m_1401cee90

// @f4 0x1401cef00
namespace f4m_1401cef00 {
class NiNode;
class NiRTTI;
class NiTimeController;
class NiCollisionObject;
class NiExtraDataContainer;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
};

template <class T> class NiPointer {
public:
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

struct NiTransform { float m_rotation[3][4]; NiPoint3 m_translation; float m_scale; };
struct NiBound { NiPoint3 m_center; float m_radius; };

class NiAVObject : public NiObjectNET {
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T> class NiTNewInterface;
template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

// src: PC_PDB_2019 0x1401cef00
int GetObjectCountInSceneGraph(NiAVObject* object, bool skipDecals, bool skipSkinnedDecals)
{
    int count = 0;
    if (object) {
        if ((!skipDecals || (object->GetName().QString() && strncmp(object->GetName().QString(), "Decal", 5))) &&
            (!skipSkinnedDecals || (object->GetName().QString() && strncmp(object->GetName().QString(), "Skinned Decal", 5)))) {
            count = 1;
        }
        NiNode* node = object->AsNode();
        if (node) {
            for (unsigned int index = 0; index < node->GetArrayCount(); ++index)
                count += GetObjectCountInSceneGraph(node->GetAt(index), skipDecals, skipSkinnedDecals);
        }
    }
    return count;
}
}   // namespace f4m_1401cef00
