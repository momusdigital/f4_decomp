// Functions of Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1419b3890  Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection.cpp:72
namespace ns_finishLoadedObjecthkaBoneAttachment {
extern uint8_t hkaBoneAttachment_vftable;

struct BoneAttachment
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t value);

void finishLoadedObjecthkaBoneAttachment(BoneAttachment* p, int finishing)
{
    if (p == 0)
        return;
    void** vtableSlot = &p->vtable;
    BoneAttachment* self = p;
    *vtableSlot = &hkaBoneAttachment_vftable;
    uint32_t arg = finishing;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag((char*)self + 0x10, arg);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&self->unk68, arg);
}
}   // namespace ns_finishLoadedObjecthkaBoneAttachment

// @f4 0x1419b38e0  Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection.cpp:78
namespace ns_cleanupLoadedObjecthkaBoneAttachment {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkaBoneAttachment;

struct hkaBoneAttachment
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaBoneAttachment(hkaBoneAttachment* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaBoneAttachment

// @f4 0x1419b38f0  Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection.cpp:82
namespace ns_getVtablehkaBoneAttachment {
// addr: 0x1419b38f0
// src: reasoned from hkaBoneAttachment load constructor

extern "C" const void* const hkaBoneAttachment_vftable[];
extern void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, uint32_t flags);

struct LocalHkaBoneAttachment
{
    void* vtable;
    char pad0[0x08];
    char s1[8];
    char pad1[0x50];
    char s2[8];
    char pad2[0x10];
};

void* getVtablehkaBoneAttachment()
{
    LocalHkaBoneAttachment u;
    u.vtable = (void*)hkaBoneAttachment_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.s1, 0);
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.s2, 0);
    return u.vtable;
}
}   // namespace ns_getVtablehkaBoneAttachment

// @f4 0x142ae49e0  Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection.cpp:62
extern unsigned char hkaBoneAttachmentClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkaBoneAttachmentClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaBoneAttachmentClass()
{
    hkClass_ctor(hkaBoneAttachmentClass, "hkaBoneAttachment", hkReferencedObjectClass_2, 128, 0, 0, 0, 0, hkaBoneAttachmentClass_Members, 5, 0, 0, 0, 2);
}

// @f4 0x142ae4a50  Havok/animation/animation/classes/reflections/hkaBoneAttachmentReflection.cpp:104
namespace ns_init_hkaBoneAttachmentTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkaBoneAttachmentTypeInfo;
void finishLoadedObjecthkaBoneAttachment(void* object, int finishing);
void cleanupLoadedObjecthkaBoneAttachment(void* object);
const void* getVtablehkaBoneAttachment();

void init_hkaBoneAttachmentTypeInfo()
{
    const void* vtable = getVtablehkaBoneAttachment();
    hkaBoneAttachmentTypeInfo.name = "hkaBoneAttachment";
    hkaBoneAttachmentTypeInfo.scopedName = "!hkaBoneAttachment";
    hkaBoneAttachmentTypeInfo.finish = finishLoadedObjecthkaBoneAttachment;
    hkaBoneAttachmentTypeInfo.cleanup = cleanupLoadedObjecthkaBoneAttachment;
    hkaBoneAttachmentTypeInfo.vtable = vtable;
    hkaBoneAttachmentTypeInfo.objectSize = 0x80;
}
}   // namespace ns_init_hkaBoneAttachmentTypeInfo
