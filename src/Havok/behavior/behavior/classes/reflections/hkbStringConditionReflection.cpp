// Functions of Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "hkPlanarPrelude.h"
#include "shared/AllocatorVtable.h"

// @f4 0x141de76b0  Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection.cpp:70
extern unsigned char hkbStringConditionClass[];

void* hkbStringCondition_staticClass()
{
    return hkbStringConditionClass;
}

// @f4 0x141de76c0  Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection.cpp:77
namespace ns_finishLoadedObjecthkbStringCondition {
// src: PC_PDB_2019 0x141de76c0
class hkFinishLoadedObjectFlag { public: int unk00; };

struct hkStringPtr {
    hkStringPtr(hkFinishLoadedObjectFlag finishing) {
        uint64_t a = 1, b = 2, c = 3, d = 4;
        a = a + finishing.unk00; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        a = a + d; b = b * a; c = c + b; d = d * c;
        data = a + b + c + d;
    }
    uint64_t data;
};

extern char hkbStringCondition_vftable;

struct hkbStringCondition {
    void* vftable;
    uint64_t unk08;
    hkStringPtr m_string;
};

void finishLoadedObjecthkbStringCondition(hkbStringCondition* p, hkFinishLoadedObjectFlag finishing) {
    if (!p) return;
    p->vftable = &hkbStringCondition_vftable;
    p->m_string.hkStringPtr::hkStringPtr(finishing);
}
}   // namespace ns_finishLoadedObjecthkbStringCondition

// @f4 0x141de76f0  Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection.cpp:83
namespace ns_cleanupLoadedObjecthkbStringCondition {
struct hkbStringCondition;

struct hkbStringCondition
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbStringCondition(hkbStringCondition* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbStringCondition

// @f4 0x141de7700  Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection.cpp:87
namespace ns_getVtablehkbStringCondition {
extern "C" uint8_t hkbStringCondition_vftable;

struct Sub {
    uint64_t unk00;
};

struct Object {
    void* vtbl;
    uint64_t unk08;
    Sub subObject;
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object, int arg);

void* getVtablehkbStringCondition()
{
    Object u;
    u.vtbl = &hkbStringCondition_vftable;
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&u.subObject, 0);
    return u.vtbl;
}
}   // namespace ns_getVtablehkbStringCondition

// @f4 0x141de7730  Havok/behavior/behavior/condition/string/hkbStringCondition.h:52
// src: PC_PDB_2019 0x141de7730



class hkbCondition
{
public:
    virtual void clone() const;
};

class hkbStringCondition : public hkbCondition
{
public:
    hkbStringCondition(hkFinishLoadedObjectFlag flag);

private:
    __int64 m_unknown08;   // 0x08
    hkStringPtr m_string;  // 0x10
};

hkbStringCondition::hkbStringCondition(hkFinishLoadedObjectFlag flag)
    : m_string(flag)
{
}

// @f4 0x141de7760
namespace ns_hkbStringCondition_dtor {
struct hkbStringCondition;

struct hkbStringCondition
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
void hkStringPtr_dtor(void*);

void* hkbStringCondition_dtor(hkbStringCondition* apArg1)
{
    hkStringPtr_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbStringCondition_dtor

// @f4 0x141de77a0  Havok/behavior/behavior/condition/string/hkbStringCondition.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbStringCondition_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de77f0
namespace ns_hkbStringCondition_scalar_deleting_dtor {
extern "C" {
void hkStringPtr_dtor(void* string);
extern const unsigned char hkBaseObject_vftable[1];
extern unsigned hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// Memory allocator reached through the thread-local block table.
struct AllocatorBlock;


struct AllocatorBlock {
    AllocatorVtable* vtable;
};

// hkbStringCondition layout from the PDB.
struct hkbStringCondition {
    void* vftable;
    unsigned int memSizeAndRefCount;
    unsigned int pad;
    void* conditionString;
};

void* hkbStringCondition_scalar_deleting_dtor(hkbStringCondition* object, unsigned int flags)
{
    hkStringPtr_dtor(&object->conditionString);
    object->vftable = (void*)hkBaseObject_vftable;
    if ((flags & 1) != 0) {
        unsigned short memSize = (unsigned short)(object->memSizeAndRefCount >> 16);
        unsigned int size = 24;
        if (memSize != 0xFFFF)
            size = memSize;
        void** blocks = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        AllocatorBlock* block = (AllocatorBlock*)blocks[11];
        block->vtable->deallocate(block, object, size);
    }
    return object;
}
}   // namespace ns_hkbStringCondition_scalar_deleting_dtor

// @f4 0x142affce0  Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection.cpp:67
// The static class-info object this initialiser fills in.  src: reasoned name
extern "C" uint8_t hkbStringConditionClass[];

// The class's single member descriptor ("conditionString").  src: reasoned name
extern "C" uint8_t hkbStringConditionClass_Members[];

// The parent class info.  src: reasoned name
extern "C" uint8_t hkbConditionClass[];

// Fills in a behaviour-graph class description: name, parent and size, then the
// optional default, member and interface tables with their counts.
// src: reasoned name
extern "C" void hkClass_ctor(void* info, const char* name, void* parent, uint32_t size,
                              void* reserved, uint32_t parentId, void* defaults, uint32_t flags,
                              void* members, uint32_t memberCount, void* interfaces,
                              void* attributes, uint32_t interfaceCount, uint32_t version);

// Initialises the class description of hkbStringCondition, which has one
// member, "conditionString".  src: STRING "hkbStringCondition"
void RegisterStringCondition()
{
    hkClass_ctor(hkbStringConditionClass, "hkbStringCondition", hkbConditionClass, 0x18,
                  NULL, 0, NULL, 0, hkbStringConditionClass_Members, 1, NULL, NULL, 0, 0);
}

// @f4 0x142affd50  Havok/behavior/behavior/classes/reflections/hkbStringConditionReflection.cpp:109
extern const char* hkbStringConditionTypeInfo;
extern const char* hkbStringConditionTypeInfo_m_scopedName;
extern void* hkbStringConditionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbStringConditionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbStringConditionTypeInfo_m_vtable;
extern unsigned __int64 hkbStringConditionTypeInfo_m_size;
void* getVtablehkbStringCondition();
void finishLoadedObjecthkbStringCondition(void* apObject);
void cleanupLoadedObjecthkbStringCondition(void* apObject);

void init_hkbStringConditionTypeInfo()
{
	void* pType = getVtablehkbStringCondition();
	hkbStringConditionTypeInfo = "hkbStringCondition";
	hkbStringConditionTypeInfo_m_scopedName = "!hkbStringCondition";
	hkbStringConditionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStringCondition;
	hkbStringConditionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStringCondition;
	hkbStringConditionTypeInfo_m_vtable = pType;
	hkbStringConditionTypeInfo_m_size = 0x18;
}
