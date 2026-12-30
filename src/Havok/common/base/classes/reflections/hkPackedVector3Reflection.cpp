// Functions of Havok/common/base/classes/reflections/hkPackedVector3Reflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8b50  Havok/common/base/classes/reflections/hkPackedVector3Reflection.cpp:58
extern unsigned char hkPackedVector3Class[];

void* hkPackedVector3_staticClass()
{
    return hkPackedVector3Class;
}

// @f4 0x141de8b60  Havok/common/base/classes/reflections/hkPackedVector3Reflection.cpp:106
extern unsigned char hkPackedVector8_3Class[];

void* hkPackedVector8_3_staticClass()
{
    return hkPackedVector8_3Class;
}

// @f4 0x141de8b70  Havok/common/base/classes/reflections/hkPackedVector3Reflection.cpp:65
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkPackedVector3() {
}

// @f4 0x141de8b80  Havok/common/base/classes/reflections/hkPackedVector3Reflection.cpp:113
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkPackedVector8_3() {
}

// @f4 0x142b008b0  Havok/common/base/classes/reflections/hkPackedVector3Reflection.cpp:55
extern unsigned char hkPackedVector3Class_Members[];
extern unsigned char hkPackedVector3Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkPackedVector3Class()
{
    hkClass_ctor(hkPackedVector3Class, "hkPackedVector3", 0, 8, 0, 0, 0, 0, hkPackedVector3Class_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142b00910  Havok/common/base/classes/reflections/hkPackedVector3Reflection.cpp:103
// Type descriptions filled in by the registration helper below.
extern uint8_t hkPackedVector8_3Class[];
extern uint8_t hkPackedVector8_3Class_Members[];

void hkClass_ctor(void* dst, const char* name, void* p2, uint32_t size,
                   uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                   const void* info, uint32_t flags, uint64_t a11, uint64_t a12,
                   uint32_t a13, uint32_t a14);

// src: "hkPackedVector8_3" string in the executable
void RegisterHavokPackedVector8_3()
{
    hkClass_ctor(&hkPackedVector8_3Class, "hkPackedVector8_3", 0, 4,
                  0, 0, 0, 0, &hkPackedVector8_3Class_Members, 1, 0, 0, 0, 0);
}
