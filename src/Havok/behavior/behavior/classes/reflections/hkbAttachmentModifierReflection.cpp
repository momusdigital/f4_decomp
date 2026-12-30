// Functions of Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "types/hkFinishLoadedObjectFlag.h"

// @f4 0x141ddfb20  Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection.cpp:195
extern unsigned char hkbAttachmentModifierClass[];

void* hkbAttachmentModifier_staticClass()
{
    return hkbAttachmentModifierClass;
}

// @f4 0x141ddfb30  Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection.cpp:202
void hkbAttachmentModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbAttachmentModifier(void* object)
{
    if (object != 0)
        hkbAttachmentModifier_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141ddfb50  Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection.cpp:208
namespace ns_cleanupLoadedObjecthkbAttachmentModifier {
struct hkbAttachmentModifier;

struct hkbAttachmentModifier
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAttachmentModifier(hkbAttachmentModifier* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAttachmentModifier

// @f4 0x141ddfb60  Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection.cpp:212
namespace ns_getVtablehkbAttachmentModifier {
// src: PC_PDB_2019 0x141ddfb60


class hkbAttachmentModifier
{
public:
    hkbAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehkbAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAttachmentModifier u(flag);
    return *(void**)&u;
}
}   // namespace ns_getVtablehkbAttachmentModifier

// @f4 0x142af98f0  Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection.cpp:192
// dynamic initializer for 'hkbAttachmentModifierClass'  // src: PDB 1.10.155

extern const char str_hkbAttachmentModifier[];        // "hkbAttachmentModifier"
extern const unsigned char hkbAttachmentModifier_Members[];
extern const unsigned char hkbAttachmentModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbAttachmentModifierClass[];

// hkClass constructor, 14-argument form.
extern void* hkClass_ctor(void* object, const char* className,
                           const void* parentClass, int objectSize,
                           const void* implementedInterfaces,
                           int numImplementedInterfaces, const void* declaredEnums,
                           int numDeclaredEnums, const void* members,
                           int numMembers, const void* defaults,
                           const void* attributes, unsigned int flags,
                           unsigned int version);

void* init_hkbAttachmentModifierClass()
{
    return hkClass_ctor(
        hkbAttachmentModifierClass,   // object being constructed
        str_hkbAttachmentModifier,   // class name
        hkbModifierClass,   // parent class (hkbModifierClass)
        208,             // object size in bytes
        nullptr,         // implemented interfaces
        0,               // number of implemented interfaces
        nullptr,         // declared enums
        0,               // number of declared enums
        hkbAttachmentModifier_Members,   // member descriptors
        12,              // member count
        hkbAttachmentModifier_Default,   // default object data
        nullptr,         // custom attributes
        0,               // flags
        1);              // version
}

// @f4 0x142af9960  Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection.cpp:234
extern const char* hkbAttachmentModifierTypeInfo;
extern const char* hkbAttachmentModifierTypeInfo_m_scopedName;
extern void* hkbAttachmentModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAttachmentModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAttachmentModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbAttachmentModifierTypeInfo_m_size;
void* getVtablehkbAttachmentModifier();
void finishLoadedObjecthkbAttachmentModifier(void* apObject);
void cleanupLoadedObjecthkbAttachmentModifier(void* apObject);

void init_hkbAttachmentModifierTypeInfo()
{
	void* pType = getVtablehkbAttachmentModifier();
	hkbAttachmentModifierTypeInfo = "hkbAttachmentModifier";
	hkbAttachmentModifierTypeInfo_m_scopedName = "!hkbAttachmentModifier";
	hkbAttachmentModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAttachmentModifier;
	hkbAttachmentModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAttachmentModifier;
	hkbAttachmentModifierTypeInfo_m_vtable = pType;
	hkbAttachmentModifierTypeInfo_m_size = 0xd0;
}
