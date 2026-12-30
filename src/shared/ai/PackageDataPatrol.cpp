// Functions of shared/ai/PackageDataPatrol in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "shared/Member8_Object.h"
#include "shared/PolymorphicObject.h"
#include "shared/TESPackageData.h"
#include "types/PackageEventAction.h"

// @f4 0x1407238d0  shared/ai/PackageDataPatrol.cpp:35
namespace ns_TESPatrolPackageData_ctor_PackageDataPatrol {
// src: RTTI
struct TESPatrolPackageData { virtual ~TESPatrolPackageData(); unsigned char m8; unsigned char m9; TESPatrolPackageData(); };
// src: RTTI
TESPatrolPackageData::TESPatrolPackageData() : m8(1), m9(0) {}
}   // namespace ns_TESPatrolPackageData_ctor_PackageDataPatrol

// @f4 0x1407238f0  shared/ai/PackageDataPatrol.cpp:43
extern unsigned char TESPatrolPackageData_vftable[];

uint64_t TESPatrolPackageData_ctor_PACK_PATROL_DATA(uint64_t self, uint64_t aPatrolData)
{
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(aPatrolData);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESPatrolPackageData_vftable);
    *reinterpret_cast<uint8_t*>(self + 0x9) = static_cast<uint8_t>((static_cast<uint16_t>(aPatrolData) >> 8));
    return self;
}

// @f4 0x140723910  shared/ai/PackageDataPatrol.cpp:51
namespace ns_TESPatrolPackageData_dtor {
// src: RTTI
class TESPackageData
{
public:
    TESPackageData() {}
    virtual ~TESPackageData();

    void TESPatrolPackageData_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void TESPackageData::TESPatrolPackageData_dtor()
{
    this->TESPackageData::TESPackageData();
}
}   // namespace ns_TESPatrolPackageData_dtor

// @f4 0x140723930  shared/ai/PackageDataPatrol.cpp:56
namespace ns_TESPatrolPackageData_Copy {
// Copies the patrol data's two flags from another package data, when that is patrol data too.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

class TESForm;

// src: RTTI (TESPatrolPackageData); its two flags are named by their offset
class TESPatrolPackageData : public TESPackageData
{
public:
    void Copy(TESPackageData* source, TESForm* owner);

    bool bRepeatable;   // 008
    bool bStartAtNearestPoint;   // 009
};

void TESPatrolPackageData::Copy(TESPackageData* apCopy, TESForm* owner)
{
    TESPatrolPackageData* patrol = dynamic_cast<TESPatrolPackageData*>(apCopy);
    if (patrol)
    {
        bRepeatable = patrol->bRepeatable;
        bStartAtNearestPoint = patrol->bStartAtNearestPoint;
    }
}
}   // namespace ns_TESPatrolPackageData_Copy

// @f4 0x140723980  shared/ai/PackageDataPatrol.cpp:67
namespace ns_TESPatrolPackageData_Compare {
// src: PC_PDB_2019 0x140723980


class TESPatrolPackageData : public TESPackageData {
public:
    bool bRepeatable;
    bool bStartAtNearestPoint;

    virtual bool Compare(TESPackageData* apCompare);
};

bool TESPatrolPackageData::Compare(TESPackageData* apCompare) {
    TESPatrolPackageData* pOther = dynamic_cast<TESPatrolPackageData*>(apCompare);
    if (!pOther)
        return true;
    if (bRepeatable != pOther->bRepeatable)
        return true;
    return bool(bStartAtNearestPoint != pOther->bStartAtNearestPoint);
}
}   // namespace ns_TESPatrolPackageData_Compare

// @f4 0x1407239e0  shared/ai/PackageDataPatrol.cpp:83
// src: RTTI .?AVTESPatrolPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESPatrolPackageData {
public:
    virtual void InitItem();  // vtable slot 3
};

// Does nothing in this class.
void TESPatrolPackageData::InitItem()
{
}

// @f4 0x1407239f0  shared/ai/PackageDataPatrol.cpp:128
// A growable byte buffer.
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t capacity);

inline void WriteByte(ByteBuffer* buffer, uint8_t value) {
    uint32_t newSize = buffer->size + 1;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    buffer->data[buffer->size] = value;
    buffer->size = newSize;
}

struct BytePair {
    uint64_t unk00;
    uint8_t first;
    uint8_t second;
};

// Appends both bytes to the buffer.
void TESPatrolPackageData_SaveGame(const BytePair* pair, ByteBuffer* buffer) {
    WriteByte(buffer, pair->first);
    WriteByte(buffer, pair->second);
}

// @f4 0x140723a70  shared/ai/PackageDataPatrol.cpp:136
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* ptr, uint32_t size, uint32_t count);

extern "C" void TESPatrolPackageData_LoadGame(void* self, void* arg)
{
    BGSLoadGameBuffer_LoadDataEndian(arg, reinterpret_cast<uint8_t*>(self) + 8, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(arg, reinterpret_cast<uint8_t*>(self) + 9, 1, 1);
}

// @f4 0x140723ac0  shared/ai/PackageDataPatrol.cpp:146
namespace ns_PatrolRefData_ctor_PackageDataPatrol {
// src: reasoned name
struct PackageEventAction {
    char unknown000[1];
};

// A count, then a member at +0x8.  src: reasoned name
struct PatrolRefData {
    uint32_t fTimeAtRef;
    char unknown004[0x4];
    PackageEventAction OnPatrol;

    PatrolRefData* PatrolRefData_ctor_PackageDataPatrol();
};

void PackageEventAction_ctor(PackageEventAction* member);

// Starts the count at 0 and constructs the member.
PatrolRefData* PatrolRefData::PatrolRefData_ctor_PackageDataPatrol()
{
    fTimeAtRef = 0;
    PackageEventAction_ctor(&OnPatrol);
    return this;
}
}   // namespace ns_PatrolRefData_ctor_PackageDataPatrol

// @f4 0x140723af0  shared/ai/PackageDataPatrol.cpp:151
namespace ns_PatrolRefData_dtor {
struct PatrolRefData;

struct PatrolRefData
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void PackageEventAction_dtor(void*);

void PatrolRefData_dtor(PatrolRefData* apArg1)
{
    PackageEventAction_dtor(&apArg1->m8);
}
}   // namespace ns_PatrolRefData_dtor

// @f4 0x140723b00  shared/ai/PackageDataPatrol.cpp:157
struct Inner
{
    void PackageEventAction_ctor() throw();
    char data[8];
};

struct Pair
{
    uint32_t value;                 // 0x00
    char pad04[4];
    Inner inner;          // 0x08
};

Pair* PatrolRefData_ctor_REF_PATROL_DATA(Pair* self, const uint32_t* source) throw()
{
    self->value = *source;
    self->inner.PackageEventAction_ctor();
    return self;
}

// @f4 0x140723b30  shared/ai/PackageDataPatrol.cpp:169
namespace ns_PatrolRefData_Copy {
struct Arg1;
struct PatrolRefData;


struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	PackageEventAction k8;
};

struct PatrolRefData
{
	unsigned int fTimeAtRef;
	char pad04[0x4];
	Member8_Object k8;
    void Copy(Arg1* apArg1);
};

void PackageEventAction_Copy(void*, void*);

void PatrolRefData::Copy(Arg1* apCopy)
{
	fTimeAtRef = apCopy->u0;
	PackageEventAction_Copy(&k8, &apCopy->k8);
}
}   // namespace ns_PatrolRefData_Copy

// @f4 0x140723ba0  shared/ai/PackageDataPatrol.cpp:162
namespace ns_PatrolRefData_InitItem {
struct PatrolRefData;

struct PatrolRefData
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned int OnPatrol_eType;
    void InitItem();
};

void PackageEventAction_InitItem(void*);

void PatrolRefData::InitItem()
{
	OnPatrol_eType = 3;
	PackageEventAction_InitItem(&k8);
}
}   // namespace ns_PatrolRefData_InitItem

// @f4 0x140723bc0  shared/ai/PackageDataPatrol.cpp:189
struct PatrolRefData;

struct PatrolRefData
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void GetOnPatrolTopicInfo();
};

void PackageEventAction_GetTopicInfo(void*);

void PatrolRefData::GetOnPatrolTopicInfo()
{
    PackageEventAction_GetTopicInfo(&m8);
}

// @f4 0x140723bd0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESPackageData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESPatrolPackageData_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESPackageData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
