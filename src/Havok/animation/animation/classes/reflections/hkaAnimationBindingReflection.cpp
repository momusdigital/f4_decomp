// Functions of Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1418b8c20  Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection.cpp:110
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkStringPtr_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkaAnimationBinding_vftable[];

void finishLoadedObjecthkaAnimationBinding(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkaAnimationBinding_vftable);
        hkStringPtr_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}

// @f4 0x1418b8c50  Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection.cpp:116
namespace ns_cleanupLoadedObjecthkaAnimationBinding {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaAnimationBinding;

struct hkaAnimationBinding
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaAnimationBinding(hkaAnimationBinding* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaAnimationBinding

// @f4 0x1418b8c60  Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection.cpp:120
namespace ns_getVtablehkaAnimationBinding {
// The vtable installed on an hkaAnimationBinding object. src: RTTI (??_7hkaAnimationBinding@@6B@)
extern void* hkaAnimationBinding_vftable;

// The reflection helper's wrapper: a vtable pointer, an unknown qword, then a string subobject at +0x10.
struct hkaAnimationBindingReflection
{
    void* m_vtable;  // 00
    void* m_unknown08;  // 08
    void* m_string;  // 10
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* m_unknown50;  // 50
    void* m_unknown58;  // 58
};

// The string constructor, taking the address of the subobject at +0x10.
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int);

// Fills in a local reflection wrapper with the class's vtable and returns its vtable slot.
// src: PC_PDB_2019 0x1418b8c60
void* getVtablehkaAnimationBinding()
{
    hkaAnimationBindingReflection u;
    u.m_vtable = &hkaAnimationBinding_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.m_string, 0);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkaAnimationBinding

// @f4 0x142ae2250  Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection.cpp:100
extern unsigned char hkaAnimationBindingEnums[];
extern unsigned char hkaAnimationBinding_Default[];
extern unsigned char hkaAnimationBindingClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaAnimationBindingClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkaAnimationBindingClass()
{
    hkClass_ctor(hkaAnimationBindingClass, "hkaAnimationBinding", hkReferencedObjectClass_2, 88, 0, 0, hkaAnimationBindingEnums, 1, hkaAnimationBindingClass_Members, 6, hkaAnimationBinding_Default, 0, 0, 3);
}

// @f4 0x142ae22d0  Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection.cpp:62
extern uint64_t hkaAnimationBindingBlendHintEnum;
extern uint64_t hkaAnimationBindingClass_Members_5_m_enum;

void init_hkaAnimationBindingClass_Members()
{
    hkaAnimationBindingClass_Members_5_m_enum = hkaAnimationBindingBlendHintEnum;
}

// @f4 0x142ae22e0  Havok/animation/animation/classes/reflections/hkaAnimationBindingReflection.cpp:142
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkaAnimationBinding();
void finishLoadedObjecthkaAnimationBinding();
void cleanupLoadedObjecthkaAnimationBinding();

extern const char* hkaAnimationBindingTypeInfo;
extern const char* hkaAnimationBindingTypeInfo_m_scopedName;
extern void (*hkaAnimationBindingTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkaAnimationBindingTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkaAnimationBindingTypeInfo_m_vtable;
extern uint64_t hkaAnimationBindingTypeInfo_m_size;

void init_hkaAnimationBindingTypeInfo()
{
    void* parent = getVtablehkaAnimationBinding();
    hkaAnimationBindingTypeInfo_m_size = 0x58;
    hkaAnimationBindingTypeInfo = "hkaAnimationBinding";
    hkaAnimationBindingTypeInfo_m_scopedName = "!hkaAnimationBinding";
    hkaAnimationBindingTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaAnimationBinding;
    hkaAnimationBindingTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaAnimationBinding;
    hkaAnimationBindingTypeInfo_m_vtable = parent;
}
