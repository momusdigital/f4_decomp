// Functions of Havok/behavior/behavior/classes/reflections/hkbDefaultMessageLogReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8c50  Havok/behavior/behavior/classes/reflections/hkbDefaultMessageLogReflection.cpp:53
namespace ns_hkbDefaultMessageLog_staticClass {
extern unsigned char hkbDefaultMessageLogClass[];

void* hkbDefaultMessageLog_staticClass()
{
    return hkbDefaultMessageLogClass;
}
}   // namespace ns_hkbDefaultMessageLog_staticClass

// @f4 0x141de8c60  Havok/behavior/behavior/classes/reflections/hkbDefaultMessageLogReflection.cpp:60
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbDefaultMessageLog() {
}

// @f4 0x141de8c70  Havok/behavior/behavior/classes/reflections/hkbDefaultMessageLogReflection.cpp:66
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbDefaultMessageLog() {
}

// @f4 0x141de8c80  Havok/behavior/behavior/utils/hkbDefaultMessageLog.h:50
struct Obj
{
    void* hkbDefaultMessageLog_ctor();
};

void* Obj::hkbDefaultMessageLog_ctor()
{
    return this;
}

// @f4 0x141de8c90  Havok/behavior/behavior/utils/hkbDefaultMessageLog.h:23
// src: PC_PDB_2019 0x141de8c90
class hkbDefaultMessageLog {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDefaultMessageLog::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x142b00aa0  Havok/behavior/behavior/classes/reflections/hkbDefaultMessageLogReflection.cpp:50
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const char str_hkbDefaultMessageLog[]; // "hkbDefaultMessageLog"
extern hkClass hkbDefaultMessageLogClass;

void hkClass_ctor(
    hkClass* thisPtr,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    uint32_t flags,
    uint32_t version);

// Dynamic initializer for hkbDefaultMessageLogClass // src: PDB 1.10.155
void init_hkbDefaultMessageLogClass(void)
{
    hkClass_ctor(
        &hkbDefaultMessageLogClass,
        str_hkbDefaultMessageLog,
        nullptr,
        1,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        0,
        nullptr,
        nullptr,
        0,
        0);
}
