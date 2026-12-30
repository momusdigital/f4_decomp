// Functions of Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/HkReferencedObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14174c640  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:115
namespace ns_hkRootLevelContainer_staticClass {
extern unsigned char hkRootLevelContainerClass[];

void* hkRootLevelContainer_staticClass()
{
    return hkRootLevelContainerClass;
}
}   // namespace ns_hkRootLevelContainer_staticClass

// @f4 0x14174c650  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:63
extern unsigned char hkRootLevelContainerNamedVariantClass[];

void* hkRootLevelContainer_NamedVariant_staticClass()
{
    return hkRootLevelContainerNamedVariantClass;
}

// @f4 0x14174c660  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:70
namespace ns_finishLoadedObjecthkRootLevelContainerNamedVariant {
void hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag(void* param);

void finishLoadedObjecthkRootLevelContainerNamedVariant(void* p)
{
    if (p != nullptr)
    {
        hkRootLevelContainer_NamedVariant_ctor_hkFinishLoadedObjectFlag(p);
    }
}
}   // namespace ns_finishLoadedObjecthkRootLevelContainerNamedVariant

// @f4 0x14174c680  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:76
namespace ns_cleanupLoadedObjecthkRootLevelContainerNamedVariant {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    void* m10; // +0x10
};

void hkStringPtr_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void cleanupLoadedObjecthkRootLevelContainerNamedVariant(Object* p)
{
    if (p->m10 != 0)
    {
        HkRemoveReference(p->m10);
    }
    p->m10 = 0;
    hkStringPtr_dtor(&p->m8);
    hkStringPtr_dtor(p);
}
}   // namespace ns_cleanupLoadedObjecthkRootLevelContainerNamedVariant

// @f4 0x14174c6f0  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:122
void hkRootLevelContainer_ctor(void* param);

void finishLoadedObjecthkRootLevelContainer(void* param)
{
    if (param != nullptr)
    {
        hkRootLevelContainer_ctor(param);
    }
}

// @f4 0x14174c710  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:128
namespace ns_cleanupLoadedObjecthkRootLevelContainer {
// src: PC_PDB_2019 0x14174c710
// The reflection cleanup invokes the object's scalar deleting destructor with
// the "keep allocation" flag cleared.
extern "C" void hkRootLevelContainer_scalar_deleting_dtor(void* p, int flags);

void cleanupLoadedObjecthkRootLevelContainer(void* p)
{
    hkRootLevelContainer_scalar_deleting_dtor(p, 0);
}
}   // namespace ns_cleanupLoadedObjecthkRootLevelContainer

// @f4 0x14174c820  Havok/common/serialize/util/hkRootLevelContainer.h:21
namespace ns_hkRootLevelContainer_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkRootLevelContainer_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkRootLevelContainer_operator_delete

// @f4 0x142ae18f0  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:112
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkRootLevelContainerClass_Members[];
extern unsigned char hkRootLevelContainerClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkRootLevelContainerClass()
{
    hkClass_ctor(hkRootLevelContainerClass, "hkRootLevelContainer", 0, 16,
                  0, 0, 0, 0, hkRootLevelContainerClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142ae1950  Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection.cpp:60
namespace ns_init_hkRootLevelContainerNamedVariantClass {
extern unsigned char hkRootLevelContainer_NamedVariant_Members[];
extern unsigned char hkRootLevelContainerNamedVariantClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkRootLevelContainerNamedVariantClass()
{
    hkClass_ctor(hkRootLevelContainerNamedVariantClass, "hkRootLevelContainerNamedVariant", 0, 24, 0, 0, 0, 0, hkRootLevelContainer_NamedVariant_Members, 3, 0, 0, 0, 1);
}
}   // namespace ns_init_hkRootLevelContainerNamedVariantClass
