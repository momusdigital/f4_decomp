// Functions of Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141deea40  Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection.cpp:140
namespace ns_finishLoadedObjecthkbPinBonesGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbPinBonesGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbPinBonesGenerator(void* p)
{
	if (p)
		hkbPinBonesGenerator_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbPinBonesGenerator

// @f4 0x141deea60  Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection.cpp:146
namespace ns_cleanupLoadedObjecthkbPinBonesGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbPinBonesGenerator;

struct hkbPinBonesGenerator
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbPinBonesGenerator(hkbPinBonesGenerator* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPinBonesGenerator

// @f4 0x141deea70  Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection.cpp:150
namespace ns_getVtablehkbPinBonesGenerator {

class hkbPinBonesGenerator {
public:
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    hkbPinBonesGenerator(hkFinishLoadedObjectFlag flag) throw();
    char pad[0xB0];
};

// src: PC_PDB_2019 0x141deea70
const void* getVtablehkbPinBonesGenerator() {
    union {
        void* ptr;
        char buf[sizeof(hkbPinBonesGenerator)];
    } u;
    new (u.buf) hkbPinBonesGenerator(hkFinishLoadedObjectFlag());
    return u.ptr;
}
}   // namespace ns_getVtablehkbPinBonesGenerator

// @f4 0x142b04dd0  Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection.cpp:130
extern unsigned char hkbPinBonesGeneratorClass_Members[];
extern unsigned char hkbPinBonesGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbPinBonesGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbPinBonesGeneratorClass()
{
    hkClass_ctor(hkbPinBonesGeneratorClass, "hkbPinBonesGenerator", hkbGeneratorClass, 168, 0, 0, 0, 0, hkbPinBonesGeneratorClass_Members, 4, hkbPinBonesGenerator_Default, 0, 0, 0);
}

// @f4 0x142b04e40  Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection.cpp:172
namespace ns_init_hkbPinBonesGeneratorTypeInfo {
// dynamic initializer for 'hkbPinBonesGeneratorTypeInfo' // src: PDB 1.10.155

extern const char str_hkbPinBonesGenerator[];  // "hkbPinBonesGenerator"
extern const char str_hkbPinBonesGenerator_2[];  // "!hkbPinBonesGenerator"
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_scopedName;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_size;

extern unsigned __int64 __fastcall getVtablehkbPinBonesGenerator(void);  // getVtablehkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall finishLoadedObjecthkbPinBonesGenerator(void*, int);  // finishLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall cleanupLoadedObjecthkbPinBonesGenerator(void*);  // cleanupLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155

unsigned __int64 __fastcall init_hkbPinBonesGeneratorTypeInfo(void)
{
    unsigned __int64 vtable = getVtablehkbPinBonesGenerator();
    hkbPinBonesGeneratorTypeInfo_m_size = 0xa8;
    hkbPinBonesGeneratorTypeInfo = (unsigned __int64)str_hkbPinBonesGenerator;
    hkbPinBonesGeneratorTypeInfo_m_vtable = vtable;
    hkbPinBonesGeneratorTypeInfo_m_scopedName = (unsigned __int64)str_hkbPinBonesGenerator_2;
    hkbPinBonesGeneratorTypeInfo_m_finishLoadedObjectFunction = (unsigned __int64)&finishLoadedObjecthkbPinBonesGenerator;
    hkbPinBonesGeneratorTypeInfo_m_cleanupLoadedObjectFunction = (unsigned __int64)&cleanupLoadedObjecthkbPinBonesGenerator;
    return vtable;
}
}   // namespace ns_init_hkbPinBonesGeneratorTypeInfo
