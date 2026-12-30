// Functions of Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a894c0  Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection.cpp:70
namespace ns_finishLoadedObjecthkxAttributeHolder {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxAttributeHolder_vftable;

void finishLoadedObjecthkxAttributeHolder(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAttributeHolder_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAttributeHolder

// @f4 0x141a894e0  Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection.cpp:76
namespace ns_cleanupLoadedObjecthkxAttributeHolder {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxAttributeHolder;

struct hkxAttributeHolder
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAttributeHolder(hkxAttributeHolder* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAttributeHolder

// @f4 0x141a894f0  Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection.cpp:80
extern unsigned char hkxAttributeHolder_vftable[];

void* getVtablehkxAttributeHolder()
{
    return hkxAttributeHolder_vftable;
}

// @f4 0x141a89500  Havok/common/scenedata/attributes/hkxAttributeHolder.h:22
// src: PC_PDB_2019 0x141a89500  static void* hkxAttributeHolder::operator new(unsigned __int64, void* p)
void* hkxAttributeHolder_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x142ae9060  Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection.cpp:60
extern unsigned char hkxAttributeHolderClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAttributeHolderClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAttributeHolderClass()
{
    hkClass_ctor(hkxAttributeHolderClass, "hkxAttributeHolder", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkxAttributeHolderClass_Members, 1, 0, 0, 0, 2);
}

// @f4 0x142ae90d0  Havok/common/scenedata/classes/reflections/hkxAttributeHolderReflection.cpp:102
namespace ns_init_hkxAttributeHolderTypeInfo {
// Reflection type info record of the Havok attribute holder class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hkxAttributeHolderTypeInfo;
extern const char str_hkxAttributeHolder[];  // "hkxAttributeHolder"
extern const char str_hkxAttributeHolder_2[];  // "!hkxAttributeHolder"

void** getVtablehkxAttributeHolder();          // getVtablehkxAttributeHolder
void finishLoadedObjecthkxAttributeHolder(void*, int);  // finishLoadedObjecthkxAttributeHolder
void cleanupLoadedObjecthkxAttributeHolder(void*);       // cleanupLoadedObjecthkxAttributeHolder

// dynamic initializer for 'hkxAttributeHolderTypeInfo'  // src: PDB 1.10.155
void init_hkxAttributeHolderTypeInfo()
{
    void** vtable = getVtablehkxAttributeHolder();
    hkxAttributeHolderTypeInfo.m_typeName = str_hkxAttributeHolder;
    hkxAttributeHolderTypeInfo.m_size = 32;  // sizeof(hkxAttributeHolder)
    hkxAttributeHolderTypeInfo.m_scopedName = str_hkxAttributeHolder_2;
    hkxAttributeHolderTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkxAttributeHolder;
    hkxAttributeHolderTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAttributeHolder;
    hkxAttributeHolderTypeInfo.m_vtable = vtable;
}
}   // namespace ns_init_hkxAttributeHolderTypeInfo
