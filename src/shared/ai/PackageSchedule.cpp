// Functions of shared/ai/PackageSchedule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140728e90  shared/ai/PackageSchedule.cpp:94
namespace ns_PackageSchedule_ctor {
struct PackageSchedule
{
	unsigned int u0;
	unsigned char PSData_cMin;
	char pad05[0x3];
	unsigned int PSData_iDuration;
};


PackageSchedule* PackageSchedule_ctor(PackageSchedule* apThis)
{
	apThis->u0 = 0xff00ff00;
	apThis->PSData_cMin = 0xff;
	apThis->PSData_iDuration = 0;
	return apThis;
}
}   // namespace ns_PackageSchedule_ctor

// @f4 0x140728eb0  shared/ai/PackageSchedule.cpp:107
namespace ns_PackageSchedule_ctor_PACK_SCHED_DATA {
struct PACK_SCHED_DATA;
struct PackageSchedule;

struct PACK_SCHED_DATA
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

struct PackageSchedule
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
	unsigned char u4;
	char pad05[0x3];
	unsigned int u8;
};

PackageSchedule* PackageSchedule_ctor_PACK_SCHED_DATA(PackageSchedule* apThis, PACK_SCHED_DATA* apPSData)
{
	apThis->u0 = (unsigned char)apPSData->u0;
	apThis->u1 = (unsigned char)apPSData->u1;
	apThis->u2 = (unsigned char)apPSData->u2;
	apThis->u3 = (unsigned char)apPSData->u3;
	apThis->u4 = (unsigned char)apPSData->u4;
	apThis->u8 = apPSData->u8;
	return apThis;
}
}   // namespace ns_PackageSchedule_ctor_PACK_SCHED_DATA

// @f4 0x140728ef0  shared/ai/PackageSchedule.cpp:119
// Does nothing (an empty override or callback).
void PackageSchedule_dtor()
{
}

// @f4 0x140728f00  shared/ai/PackageSchedule.cpp:201
extern "C" float real_3c888889;

struct PackageSchedule_GetPackageStartTime_Struct {
    uint8_t unk00[0x03];
    int8_t unk03;
    int8_t unk04;
};

float PackageSchedule_GetPackageStartTime(PackageSchedule_GetPackageStartTime_Struct* self)
{
    float a = (float)self->unk04 * real_3c888889;
    float b = (float)self->unk03;
    return a + b;
}

// @f4 0x140728f30  shared/ai/PackageSchedule.cpp:126
void PackageSchedule_Copy(uint64_t self, uint64_t apCopy)
{
    if (!(apCopy == 0)) {
        const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apCopy + 0x1);
        *reinterpret_cast<uint8_t*>(self + 0x1) = static_cast<uint8_t>(static_cast<uint32_t>(value1));
        const uint8_t value3 = *reinterpret_cast<const uint8_t*>(apCopy);
        *reinterpret_cast<uint8_t*>(self) = static_cast<uint8_t>(static_cast<uint32_t>(value3));
        const uint8_t value5 = *reinterpret_cast<const uint8_t*>(apCopy + 0x2);
        *reinterpret_cast<uint8_t*>(self + 0x2) = static_cast<uint8_t>(static_cast<uint32_t>(value5));
        const uint8_t value7 = *reinterpret_cast<const uint8_t*>(apCopy + 0x3);
        *reinterpret_cast<uint8_t*>(self + 0x3) = static_cast<uint8_t>(static_cast<uint32_t>(value7));
        const uint8_t value9 = *reinterpret_cast<const uint8_t*>(apCopy + 0x4);
        *reinterpret_cast<uint8_t*>(self + 0x4) = static_cast<uint8_t>(static_cast<uint32_t>(value9));
        const uint32_t value11 = *reinterpret_cast<const uint32_t*>(apCopy + 0x8);
        *reinterpret_cast<uint32_t*>(self + 0x8) = value11;
    }
}

// @f4 0x140728f70  shared/ai/PackageSchedule.cpp:143
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
    uint8_t unknown003;
    uint8_t unknown004;
    uint8_t unknown005[3];
    uint32_t unknown008;
};

uint8_t PackageSchedule_Compare(Entry* first, Entry* second)
{
    if (second == nullptr)
        return 1;
    if (first->unknown001 != second->unknown001)
        return 1;
    if (first->unknown000 != second->unknown000)
        return 1;
    if (first->unknown002 != second->unknown002)
        return 1;
    if (first->unknown003 != second->unknown003)
        return 1;
    if (first->unknown004 != second->unknown004)
        return 1;
    return first->unknown008 != second->unknown008;
}

// @f4 0x140728fc0  shared/ai/PackageSchedule.cpp:181
extern unsigned char str_Any[];
extern unsigned char DayOfWeekNames[];

uint64_t PackageSchedule_GetDayOfWeekName(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self + 0x1);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(value1)) > 10)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(DayOfWeekNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>(str_Any);
}

// @f4 0x140728ff0  shared/ai/PackageSchedule.cpp:192
extern unsigned char str_Any[];
extern unsigned char MonthNames[];

uint64_t PackageSchedule_GetMonthName(uint64_t self)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(self);
    if (!(static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint64_t>(static_cast<uint32_t>(value1)) - 0x1)) > 15)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(MonthNames) + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int8_t>(static_cast<uint8_t>(static_cast<uint32_t>(value1))))) * 8));
        return value2;
    }
    return reinterpret_cast<uintptr_t>(str_Any);
}

// @f4 0x140729020  shared/ai/PackageSchedule.h:134
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

unsigned int PackageSchedule_QStartMins(UnkObject* self) {
    return self->unk04;
}

// @f4 0x140729030  shared/ai/PackageSchedule.h:146
// Stores a 32-bit value at offset 8 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetDuration(int* object, int value)
{
    object[2] = value;
}

// @f4 0x140729040  shared/ai/PackageSchedule.h:123
// Stores a byte at offset 2 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartDate(unsigned char* object, unsigned char value)
{
    object[2] = value;
}

// @f4 0x140729050  shared/ai/PackageSchedule.h:116
// Stores a byte at offset 1 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartDayOfWeek(unsigned char* object, unsigned char value)
{
    object[1] = value;
}

// @f4 0x140729060  shared/ai/PackageSchedule.h:130
// Stores a byte at offset 3 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartHour(unsigned char* object, unsigned char value)
{
    object[3] = value;
}

// @f4 0x140729070  shared/ai/PackageSchedule.h:137
// Stores a byte at offset 4 of the object.
// src: reasoned name from the stored field offset
void PackageSchedule_SetStartMins(unsigned char* object, unsigned char value)
{
    object[4] = value;
}

// @f4 0x140729080  shared/ai/PackageSchedule.h:109
// Stand-in for the owner class until include/ defines it.
struct Owner {
    bool flag;
};

// Stores the incoming flag into the object's leading byte.
void PackageSchedule_SetStartMonth(Owner* self, bool value)
{
    self->flag = value;
}
