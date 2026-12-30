// Functions of Havok/behavior/behavior/classes/reflections/hkbCharacterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/hkTypeInfo.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141de0970  Havok/behavior/behavior/classes/reflections/hkbCharacterReflection.cpp:130
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacter_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCharacter(void* apThis)
{
	if (apThis)
		hkbCharacter_ctor_hkFinishLoadedObjectFlag(apThis);
}

// @f4 0x141de0990  Havok/behavior/behavior/classes/reflections/hkbCharacterReflection.cpp:136
namespace ns_cleanupLoadedObjecthkbCharacter {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbCharacter;

struct hkbCharacter
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacter(hkbCharacter* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCharacter

// @f4 0x141de09a0  Havok/behavior/behavior/classes/reflections/hkbCharacterReflection.cpp:140
namespace ns_getVtablehkbCharacter {
// src: PC_PDB_2019 0x141de09a0


class hkbCharacter
{
public:
    hkbCharacter(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xE0];
};

void* getVtablehkbCharacter()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCharacter u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbCharacter

// @f4 0x142afa120  Havok/behavior/behavior/classes/reflections/hkbCharacterReflection.cpp:120
extern unsigned char hkbCharacter_Members[];
extern unsigned char hkbCharacterEnums[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbCharacterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbCharacterClass()
{
    hkClass_ctor(hkbCharacterClass, "hkbCharacter", hkReferencedObjectClass_2, 216, 0, 0, hkbCharacterEnums, 1, hkbCharacter_Members, 25, 0, 0, 0, 4);
}

// @f4 0x142afa1a0  Havok/behavior/behavior/classes/reflections/hkbCharacterReflection.cpp:162

extern hkTypeInfo hkbCharacterTypeInfo; // hkbCharacterTypeInfo

void        finishLoadedObjecthkbCharacter(void* object, int32_t finishing);
void        cleanupLoadedObjecthkbCharacter(void* object);
const void* getVtablehkbCharacter(); // returns the hkbCharacter vtable

// Start-up initialiser of the type registration record for hkbCharacter.
void init_hkbCharacterTypeInfo()
{
    const void* vtable = getVtablehkbCharacter();
    hkbCharacterTypeInfo.typeName = "hkbCharacter";
    hkbCharacterTypeInfo.scopedName = "!hkbCharacter";
    hkbCharacterTypeInfo.finishLoadedObject = finishLoadedObjecthkbCharacter;
    hkbCharacterTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbCharacter;
    hkbCharacterTypeInfo.vtable = vtable;
    hkbCharacterTypeInfo.size = 0xD8;
}
