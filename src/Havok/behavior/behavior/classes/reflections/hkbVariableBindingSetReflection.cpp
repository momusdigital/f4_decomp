// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141a95d40  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:125
namespace ns_finishLoadedObjecthkbVariableBindingSetBinding {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbVariableBindingSetBinding(void* p)
{
    if (p != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(p);
}
}   // namespace ns_finishLoadedObjecthkbVariableBindingSetBinding

// @f4 0x141a95d60  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:131
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbVariableBindingSetBinding(void)
{
    hkStringPtr_dtor();
    return;
}

// @f4 0x141a95d70  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:203
namespace ns_finishLoadedObjecthkbVariableBindingSet {
extern uint8_t hkbVariableBindingSet_vftable;

void finishLoadedObjecthkbVariableBindingSet(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbVariableBindingSet_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbVariableBindingSet

// @f4 0x141a95d90  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:209
namespace ns_cleanupLoadedObjecthkbVariableBindingSet {
struct hkbVariableBindingSet;

struct hkbVariableBindingSet
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbVariableBindingSet(hkbVariableBindingSet* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbVariableBindingSet

// @f4 0x141a95da0  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:213
extern unsigned char hkbVariableBindingSet_vftable[];

void* getVtablehkbVariableBindingSet()
{
    return hkbVariableBindingSet_vftable;
}

// @f4 0x141a95db0  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141a95db0  hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>::hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>()
struct hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag
{
    hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag();
};

hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag::hkArray_hkbVariableBindingSet_Binding_hkContainerHeapAllocator_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141a95dc0  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141a95dc0  hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase<hkbVariableBindingSet::Binding>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag
{
    hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag();
};

hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag::hkArrayBase_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag()
{
}

// @f4 0x141a95dd0  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141a95dd0  hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>::hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>()
struct hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor
{
    hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor();
};

hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor::hkEnum_hkbVariableBindingSet_Binding_BindingType_signed_char_ctor()
{
}

// @f4 0x141a95de0  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141a95de0  hkEnum<hkClassMember::Type,unsigned char>::hkEnum<hkClassMember::Type,unsigned char>()
struct hkEnum_hkClassMember_Type_unsigned_char_ctor_hkbVariableBindingSetReflection
{
    hkEnum_hkClassMember_Type_unsigned_char_ctor_hkbVariableBindingSetReflection();
};

hkEnum_hkClassMember_Type_unsigned_char_ctor_hkbVariableBindingSetReflection::hkEnum_hkClassMember_Type_unsigned_char_ctor_hkbVariableBindingSetReflection()
{
}

// @f4 0x141a95df0  Havok/common/base/types/hkBaseTypes.h:792
// src: PC_PDB_2019 0x141a95df0
struct hkFlags_ctor
{
    hkFlags_ctor();
};

hkFlags_ctor::hkFlags_ctor()
{
}

// @f4 0x141a95e00  Havok/behavior/behavior/variables/hkbVariableBindingSet.h:138
namespace ns_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkbVariableBindingSet_Binding_ctor_hkFinishLoadedObjectFlag

// @f4 0x142ae9370  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:75
extern uint64_t hkbVariableBindingSetBindingBindingTypeEnum;
extern uint64_t hkbVariableBindingSet_Binding_Members_7_m_enum;

void init_hkbVariableBindingSet_Binding_Members()
{
    hkbVariableBindingSet_Binding_Members_7_m_enum = hkbVariableBindingSetBindingBindingTypeEnum;
}

// @f4 0x142ae9380  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:115
namespace ns_init_hkbVariableBindingSetBindingClass {
extern unsigned char hkbVariableBindingSetBindingEnums[];
extern unsigned char hkbVariableBindingSetBinding_Default[];
extern unsigned char hkbVariableBindingSet_Binding_Members[];
extern unsigned char hkbVariableBindingSetBindingClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbVariableBindingSetBindingClass()
{
    hkClass_ctor(hkbVariableBindingSetBindingClass, "hkbVariableBindingSetBinding", 0, 40, 0, 0, hkbVariableBindingSetBindingEnums, 2, hkbVariableBindingSet_Binding_Members, 11, hkbVariableBindingSetBinding_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbVariableBindingSetBindingClass

// @f4 0x142ae9400  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:193
extern unsigned char hkbVariableBindingSet_Default[];
extern unsigned char hkbVariableBindingSet_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbVariableBindingSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbVariableBindingSetClass()
{
    hkClass_ctor(hkbVariableBindingSetClass, "hkbVariableBindingSet", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbVariableBindingSet_Members, 4, hkbVariableBindingSet_Default, 0, 0, 2);
}

// @f4 0x142ae9470  Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection.cpp:235
namespace ns_init_hkbVariableBindingSetTypeInfo {
extern uint64_t hkbVariableBindingSetTypeInfo_m_size;
extern const char* hkbVariableBindingSetTypeInfo;
extern void* hkbVariableBindingSetTypeInfo_m_vtable;
extern const char* hkbVariableBindingSetTypeInfo_m_scopedName;
extern void (*hkbVariableBindingSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbVariableBindingSetTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbVariableBindingSet();
void finishLoadedObjecthkbVariableBindingSet();
void cleanupLoadedObjecthkbVariableBindingSet();

// Fills a global class descriptor record.
void init_hkbVariableBindingSetTypeInfo()
{
    void* parent = getVtablehkbVariableBindingSet();
    hkbVariableBindingSetTypeInfo_m_size = 0x28;
    hkbVariableBindingSetTypeInfo = "hkbVariableBindingSet";
    hkbVariableBindingSetTypeInfo_m_scopedName = "!hkbVariableBindingSet";
    hkbVariableBindingSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbVariableBindingSet;
    hkbVariableBindingSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbVariableBindingSet;
    hkbVariableBindingSetTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbVariableBindingSetTypeInfo
