// Functions of Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de8a60  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:136
namespace ns_hkbAiControlControlDataBlendable_staticClass {
extern unsigned char hkbAiControlControlDataBlendableClass[];

void* hkbAiControlControlDataBlendable_staticClass()
{
    return hkbAiControlControlDataBlendableClass;
}
}   // namespace ns_hkbAiControlControlDataBlendable_staticClass

// @f4 0x141de8a70  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:209
extern unsigned char hkbAiControlControlDataNonBlendableClass[];

void* hkbAiControlControlDataNonBlendable_staticClass()
{
    return hkbAiControlControlDataNonBlendableClass;
}

// @f4 0x141de8a80  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:62
namespace ns_hkbAiControlControlData_staticClass {
extern unsigned char hkbAiControlControlDataClass[];

void* hkbAiControlControlData_staticClass()
{
    return hkbAiControlControlDataClass;
}
}   // namespace ns_hkbAiControlControlData_staticClass

// @f4 0x141de8a90  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbAiControlControlData() {
}

// @f4 0x141de8aa0  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:75
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAiControlControlData() {
}

// @f4 0x141de8ab0  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:143
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbAiControlControlDataBlendable() {
}

// @f4 0x141de8ac0  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:149
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAiControlControlDataBlendable() {
}

// @f4 0x141de8ad0  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:216
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbAiControlControlDataNonBlendable() {
}

// @f4 0x141de8ae0  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:222
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAiControlControlDataNonBlendable() {
}

// @f4 0x141de8af0  Havok/behavior/behavior/modifier/aicontrol/hkbAiControlControlData.h:71
namespace ns_hkbAiControlControlData_ctor {
class hkbAiControlControlDataNonBlendable {
public:
    hkbAiControlControlDataNonBlendable(class hkFinishLoadedObjectFlag);
};

hkbAiControlControlDataNonBlendable::hkbAiControlControlDataNonBlendable(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkbAiControlControlData_ctor

// @f4 0x141de8b00  Havok/behavior/behavior/modifier/aicontrol/hkbAiControlControlData.h:23
class hkbAiControlControlDataBlendable {
public:
    hkbAiControlControlDataBlendable(class hkFinishLoadedObjectFlag);
};

hkbAiControlControlDataBlendable::hkbAiControlControlDataBlendable(class hkFinishLoadedObjectFlag)
{
}

// @f4 0x141de8b10  Havok/behavior/behavior/modifier/aicontrol/hkbAiControlControlData.h:45
struct Obj
{
    void* hkbAiControlControlDataNonBlendable_ctor();
};

void* Obj::hkbAiControlControlDataNonBlendable_ctor()
{
    return this;
}

// @f4 0x141de8b20  Havok/behavior/behavior/modifier/aicontrol/hkbAiControlControlData.h:63
namespace ns_hkbAiControlControlData_operator_new {
class hkbAiControlControlData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbAiControlControlData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbAiControlControlData_operator_new

// @f4 0x141de8b30  Havok/behavior/behavior/modifier/aicontrol/hkbAiControlControlData.h:15
namespace ns_hkbAiControlControlDataBlendable_operator_new {
// src: PC_PDB_2019 0x141de8b30
class hkbAiControlControlDataNonBlendable {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbAiControlControlDataNonBlendable::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbAiControlControlDataBlendable_operator_new

// @f4 0x141de8b40  Havok/behavior/behavior/modifier/aicontrol/hkbAiControlControlData.h:38
void* hkbAiControlControlDataNonBlendable_operator_new(__int64, void* p)
{
    return p;
}

// @f4 0x142b00770  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:133
namespace ns_init_hkbAiControlControlDataBlendableClass {
extern unsigned char hkbAiControlControlDataBlendable_Default[];
extern unsigned char hkbAiControlControlDataBlendableClass_Members[];
extern unsigned char hkbAiControlControlDataBlendableClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbAiControlControlDataBlendableClass()
{
    hkClass_ctor(hkbAiControlControlDataBlendableClass, "hkbAiControlControlDataBlendable", 0, 8, 0, 0, 0, 0, hkbAiControlControlDataBlendableClass_Members, 2, hkbAiControlControlDataBlendable_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlControlDataBlendableClass

// @f4 0x142b007e0  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:59
extern "C" char hkbAiControlControlDataClass_Members[];
extern "C" char hkbAiControlControlDataClass[];

extern "C" void* hkClass_ctor(void* dest, const char* name, void* ptr, int flags,
                               int64_t a5, int a6, int64_t a7, int a8, void* a9,
                               int a10, int64_t a11, int64_t a12, int a13, int a14);

// src: STRING "hkbAiControlControlData" -- registers the AI control behavior data type.
void registerHkbAiControlControlData() {
    hkClass_ctor(hkbAiControlControlDataClass, "hkbAiControlControlData", nullptr, 12,
                  0, 0, 0, 0, hkbAiControlControlDataClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b00840  Havok/behavior/behavior/classes/reflections/hkbAiControlControlDataReflection.cpp:206
namespace ns_init_hkbAiControlControlDataNonBlendableClass {
extern const char hkbAiControlControlDataNonBlendableClass_Members[];
extern unsigned char hkbAiControlControlDataNonBlendable_Default[];
extern unsigned char hkbAiControlControlDataNonBlendableClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, void*, int64_t, int, int);

void init_hkbAiControlControlDataNonBlendableClass()
{
    hkClass_ctor(hkbAiControlControlDataNonBlendableClass, "hkbAiControlControlDataNonBlendable", 0, 4, 0, 0, 0, 0, hkbAiControlControlDataNonBlendableClass_Members, 2, hkbAiControlControlDataNonBlendable_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbAiControlControlDataNonBlendableClass
