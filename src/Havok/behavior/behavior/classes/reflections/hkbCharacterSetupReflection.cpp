// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0be0  Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection.cpp:84
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterSetup_ctor(void* apThis);

void finishLoadedObjecthkbCharacterSetup(void* apThis)
{
	if (apThis)
		hkbCharacterSetup_ctor(apThis);
}

// @f4 0x141de0c00  Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection.cpp:90
namespace ns_cleanupLoadedObjecthkbCharacterSetup {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbCharacterSetup;

struct hkbCharacterSetup
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterSetup(hkbCharacterSetup* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacterSetup

// @f4 0x141de0c10  Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection.cpp:94
namespace ns_getVtablehkbCharacterSetup {
void hkbCharacterSetup_ctor(void* thisPtr, int flags);  // hkbCharacterSetup::hkbCharacterSetup

void* getVtablehkbCharacterSetup()  // src: PC_PDB_2019 0x141de0c10
{
    struct hkbCharacterSetupStorage
    {
        void* vtablePtr;
        char reserved[0x60];
    };

    hkbCharacterSetupStorage u;
    hkbCharacterSetup_ctor(&u, 0);
    return u.vtablePtr;
}
}   // namespace ns_getVtablehkbCharacterSetup

// @f4 0x142afa440  Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection.cpp:74
extern unsigned char hkbCharacterSetup_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterSetupClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterSetupClass()
{
    hkClass_ctor(hkbCharacterSetupClass, "hkbCharacterSetup", hkReferencedObjectClass_2, 104, 0, 0, 0, 0, hkbCharacterSetup_Members, 10, 0, 0, 0, 2);
}

// @f4 0x142afa4b0  Havok/behavior/behavior/classes/reflections/hkbCharacterSetupReflection.cpp:116
namespace ns_init_hkbCharacterSetupTypeInfo {
extern const void* hkbCharacterSetupTypeInfo;
extern const void* hkbCharacterSetupTypeInfo_m_scopedName;
extern void (*hkbCharacterSetupTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCharacterSetupTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCharacterSetupTypeInfo_m_vtable;
extern unsigned __int64 hkbCharacterSetupTypeInfo_m_size;
extern char str_hkbCharacterSetup[];
extern char str_hkbCharacterSetup_2[];
void* getVtablehkbCharacterSetup();
void finishLoadedObjecthkbCharacterSetup();
void cleanupLoadedObjecthkbCharacterSetup();

void init_hkbCharacterSetupTypeInfo()
{
	void* pResult = getVtablehkbCharacterSetup();
	hkbCharacterSetupTypeInfo = str_hkbCharacterSetup;
	hkbCharacterSetupTypeInfo_m_scopedName = str_hkbCharacterSetup_2;
	hkbCharacterSetupTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCharacterSetup;
	hkbCharacterSetupTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCharacterSetup;
	hkbCharacterSetupTypeInfo_m_vtable = pResult;
	hkbCharacterSetupTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_hkbCharacterSetupTypeInfo
