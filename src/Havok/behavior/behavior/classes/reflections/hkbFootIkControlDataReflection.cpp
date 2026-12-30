// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de8d80  Havok/behavior/behavior/classes/reflections/hkbFootIkControlDataReflection.cpp:85
extern unsigned char hkbFootIkControlDataClass[];

void* hkbFootIkControlData_staticClass()
{
    return hkbFootIkControlDataClass;
}

// @f4 0x141de8d90  Havok/behavior/behavior/classes/reflections/hkbFootIkControlDataReflection.cpp:92
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkControlData() {
}

// @f4 0x141de8da0  Havok/behavior/behavior/classes/reflections/hkbFootIkControlDataReflection.cpp:98
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkControlData() {
}

// @f4 0x141de8db0  Havok/behavior/behavior/modifier/footik/hkbFootIkControlData.h:54
struct Obj
{
    void* hkbFootIkControlData_ctor();
};

void* Obj::hkbFootIkControlData_ctor()
{
    return this;
}

// @f4 0x141de8dc0  Havok/behavior/behavior/modifier/footik/hkbFootIkGains.h:118
class hkbFootIkGains {
public:
    hkbFootIkGains(class hkFinishLoadedObjectFlag);
};

hkbFootIkGains::hkbFootIkGains(class hkFinishLoadedObjectFlag)
{
}

// @f4 0x141de8dd0  Havok/behavior/behavior/modifier/footik/hkbFootIkControlData.h:24
// src: PC_PDB_2019 0x141de8dd0
class hkbFootIkControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbFootIkControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b00d10  Havok/behavior/behavior/classes/reflections/hkbFootIkControlDataReflection.cpp:82
extern unsigned char hkbFootIkControlData_Members[];
extern unsigned char hkbFootIkControlDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkControlDataClass()
{
    hkClass_ctor(hkbFootIkControlDataClass, "hkbFootIkControlData", 0, 80, 0, 0, 0, 0, hkbFootIkControlData_Members, 2, 0, 0, 0, 1);
}
