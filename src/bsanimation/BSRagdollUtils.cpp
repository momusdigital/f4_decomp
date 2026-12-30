// Functions of bsanimation/BSRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/BSTScatterTableEntry.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkQsTransformf.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hknpRagdollData.h"
#include "types/hkbnpSerializedRagdollInterface.h"
#include "enums/BSContainer.h"

// @f4 0x141734a60  bsanimation/BSRagdollUtils.cpp:26
namespace ns_hkbnpSerializedRagdollInterfaceClass_ctor {
class hkbnpSerializedRagdollInterfaceClass;
void hkClass_ctor(void*, const char*, int, int, __int64, int, __int64, int, __int64, int, __int64, __int64, int, int);

void* hkbnpSerializedRagdollInterfaceClass_ctor(hkbnpSerializedRagdollInterfaceClass* apArg1)
{
    hkClass_ctor(apArg1, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return apArg1;
}
}   // namespace ns_hkbnpSerializedRagdollInterfaceClass_ctor

// @f4 0x141734ac0  bsanimation/BSRagdollUtils.cpp:30
extern unsigned char hkbnpSerializedRagdollInterfaceClass_sInstance[];

void* hkbnpSerializedRagdollInterface_getClassType()
{
    return hkbnpSerializedRagdollInterfaceClass_sInstance;
}

// @f4 0x141734ad0  bsanimation/BSRagdollUtils.cpp:33
namespace ns_hkbnpSerializedRagdollInterface_ctor {
struct hkbnpSerializedRagdollInterface;

struct hkbnpSerializedRagdollInterface
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    void* pRagdollData; // +0x10
};

extern unsigned char hkbnpSerializedRagdollInterface_vftable[];

hkbnpSerializedRagdollInterface* hkbnpSerializedRagdollInterface_ctor(hkbnpSerializedRagdollInterface* apArg1, hknpRagdollData* apRagdollData)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->pRagdollData = apRagdollData;
    apArg1->m0 = hkbnpSerializedRagdollInterface_vftable;
    return apArg1;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_ctor

// @f4 0x141734af0  bsanimation/BSRagdollUtils.cpp:36
// A predicate with no reason to refuse.
// src: PC_PDB_2019 0x141734af0
extern "C" bool hkbnpSerializedRagdollInterface_isInWorld()
{
    return false;
}

// @f4 0x141734b00  bsanimation/BSRagdollUtils.cpp:37
namespace ns_hkbnpSerializedRagdollInterface_clone {

// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual hkbRagdollInterface* clone() const;
};

// A serialized interface has no live ragdoll to copy.
// src: PC_PDB_2019 0x141734b00
hkbRagdollInterface* hkbnpSerializedRagdollInterface::clone() const
{
    return NULL;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_clone

// @f4 0x141734b10  bsanimation/BSRagdollUtils.cpp:38
// src: PC_PDB_2019 0x141734b10
extern "C" void hkbnpSerializedRagdollInterface_scaleBy()
{
}

// @f4 0x141734b20  bsanimation/BSRagdollUtils.cpp:39
int hkbnpSerializedRagdollInterface_getRigidBodyOfBone()
{
    return 0;
}

// @f4 0x141734b30  bsanimation/BSRagdollUtils.cpp:40
// Returns a null result for this interface slot.
int hkbnpSerializedRagdollInterface_getConstraintOfBone()
{
    return 0;
}

// @f4 0x141734b40  bsanimation/BSRagdollUtils.cpp:41
// src: PC_PDB_2019 0x141734b40
class hkbBaseObject {
public:
    virtual void hkbnpSerializedRagdollInterface_updateConstraints();
};

void hkbBaseObject::hkbnpSerializedRagdollInterface_updateConstraints() {}

// @f4 0x141734c70  bsanimation/BSRagdollUtils.cpp:43
namespace ns_hkbnpSerializedRagdollInterface_setSkeleton {

class hkbnpSerializedRagdollInterface
{
public:
    virtual void setPoseWorldSpace(hkQsTransformf const* pose);
};

// src: PC_PDB_2019 0x141734c70
void hkbnpSerializedRagdollInterface::setPoseWorldSpace(hkQsTransformf const* pose)
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_setSkeleton

// @f4 0x141734c80  bsanimation/BSRagdollUtils.cpp:44
namespace ns_hkbnpSerializedRagdollInterface_getPoseWorldSpace {

class hkbnpSerializedRagdollInterface
{
public:
    virtual void getPoseWorldSpace(hkQsTransformf* pose) const;
};

// src: PC_PDB_2019 0x141734c80
void hkbnpSerializedRagdollInterface::getPoseWorldSpace(hkQsTransformf* pose) const
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getPoseWorldSpace

// @f4 0x141734c90  bsanimation/BSRagdollUtils.cpp:45
namespace ns_hkbnpSerializedRagdollInterface_setPoseWorldSpace {
class hkbnpSerializedRagdollInterface
{
public:
    virtual void removeFromWorld() const;
};

// src: PC_PDB_2019 0x141734c90
void hkbnpSerializedRagdollInterface::removeFromWorld() const
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_setPoseWorldSpace

// @f4 0x141734ca0  bsanimation/BSRagdollUtils.cpp:46
namespace ns_hkbnpSerializedRagdollInterface_addToWorld {

class hkbnpSerializedRagdollInterface
{
public:
    virtual void addToWorld(hkbPhysicsInterface* physics) const;
};

// src: PC_PDB_2019 0x141734ca0
void hkbnpSerializedRagdollInterface::addToWorld(hkbPhysicsInterface* physics) const
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_addToWorld

// @f4 0x141734cb0  bsanimation/BSRagdollUtils.cpp:47
namespace ns_hkbnpSerializedRagdollInterface_removeFromWorld {
class hkBaseObject
{
public:
    virtual void __vtable_slot_15__();
};

// src: PC_PDB_2019 0x141734cb0
void hkBaseObject::__vtable_slot_15__()
{
}
}   // namespace ns_hkbnpSerializedRagdollInterface_removeFromWorld

// @f4 0x141734cc0  bsanimation/BSRagdollUtils.cpp:48



void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject*, bool)
{
}

// @f4 0x141734cd0  bsanimation/BSRagdollUtils.cpp:49
// src: PC_PDB_2019 0x141734cd0
extern "C" bool hkbnpSerializedRagdollInterface_isRigidBodyDisabled()
{
    return false;
}

// @f4 0x141734ce0  bsanimation/BSRagdollUtils.cpp:50
namespace ns_hkbnpSerializedRagdollInterface_addRagdollToWorld {
struct hkbPhysicsInterface;

struct hkbPhysicsInterface
{
    int m0; // +0x0
};


hkbPhysicsInterface* hkbnpSerializedRagdollInterface_addRagdollToWorld(void* apArg1, hkbPhysicsInterface* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_addRagdollToWorld

// @f4 0x141734cf0  bsanimation/BSRagdollUtils.cpp:51
// src: PC_PDB_2019 0x141734cf0
extern "C" void hkbnpSerializedRagdollInterface_setDisabledRigidBodiesSize()
{
}

// @f4 0x141734d00  bsanimation/BSRagdollUtils.cpp:52
namespace ns_hkbnpSerializedRagdollInterface_isAnyRigidBodyDisabled {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual bool isAnyRigidBodyDisabled() const;
};

// A serialized interface has no live rigid bodies.
// src: PC_PDB_2019 0x141734d00
bool hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled() const
{
    return false;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_isAnyRigidBodyDisabled

// @f4 0x141734d10  bsanimation/BSRagdollUtils.cpp:53
// A predicate that has no reason to answer true.
// src: PC_PDB_2019 0x141734d10
extern "C" bool hkbnpSerializedRagdollInterface_isBoneDisabled()
{
    return false;
}

// @f4 0x141734d20  bsanimation/BSRagdollUtils.cpp:54
namespace ns_hkbnpSerializedRagdollInterface_getDisabledRigidBodySize {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual int getDisabledRigidBodySize() const;
};

// A serialized interface has no live rigid bodies, so none are disabled.
// src: PC_PDB_2019 0x141734d20
int hkbnpSerializedRagdollInterface::getDisabledRigidBodySize() const
{
    return 0;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_getDisabledRigidBodySize

// @f4 0x141734d30  bsanimation/BSRagdollUtils.cpp:57
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* hkClass_ctor(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734d30
// src: STRING hkbnpRagdollSkeletonRemapDataClass (class reflection constructor)
void* hkbnpRagdollSkeletonRemapDataClass_ctor(void* self)
{
    hkClass_ctor(self, "hkbnpRagdollSkeletonRemapDataClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}

// @f4 0x141734ee0  bsanimation/BSRagdollUtils.cpp:61
namespace ns_hkbnpRagdollSkeletonRemapData_getClassType {
extern unsigned char hkbnpRagdollSkeletonRemapDataClass_sInstance[];

void* hkbnpRagdollSkeletonRemapData_getClassType()
{
    return hkbnpRagdollSkeletonRemapDataClass_sInstance;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_getClassType

// @f4 0x141734ef0  bsanimation/BSRagdollUtils.cpp:74
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* hkClass_ctor(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734ef0
// src: STRING hkbnpRagdollScaledSkeletonClass (class reflection constructor)
void* hkbnpRagdollScaledSkeletonClass_ctor(void* self)
{
    hkClass_ctor(self, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}

// @f4 0x141734f50  bsanimation/BSRagdollUtils.cpp:81
namespace ns_hkbnpRagdollScaledSkeleton_ctor {
// src: PC_PDB_2019 0x141734f50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


class hkbnpRagdollScaledSkeleton : public hkReferencedObject
{
public:
    hkbnpRagdollScaledSkeleton(float);

    float fScale;   // 10
};

hkbnpRagdollScaledSkeleton::hkbnpRagdollScaledSkeleton(float afScale)
    : fScale(afScale)
{
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_ctor

// @f4 0x141734f70  bsanimation/BSRagdollUtils.cpp:78
namespace ns_hkbnpRagdollScaledSkeleton_getClassType {
extern unsigned char hkbnpRagdollScaledSkeletonClass_sInstance[];

void* hkbnpRagdollScaledSkeleton_getClassType()
{
    return hkbnpRagdollScaledSkeletonClass_sInstance;
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_getClassType

// @f4 0x141734f80  bsanimation/BSRagdollUtils.cpp:86
namespace ns_BSRagdollUtils_GetNPRagdollInterface {
extern uint8_t hkbnpSerializedRagdollInterfaceClass_sInstance;

struct hkbRagdollInterface
{
    virtual void unk00();
    virtual void unk08();
    virtual void* getClassType();
};

hkbRagdollInterface* BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface* apRagdollInterface)
{
    if (apRagdollInterface != 0)
    {
        if (apRagdollInterface->getClassType() == &hkbnpSerializedRagdollInterfaceClass_sInstance)
            return 0;
    }
    return apRagdollInterface;
}
}   // namespace ns_BSRagdollUtils_GetNPRagdollInterface

// @f4 0x141734fd0  bsanimation/BSRagdollUtils.cpp:66
namespace ns_BSRagdollUtils_lambda_8ecb477d_operator_call {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aResult, unsigned int aData, unsigned int aSeed);

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
extern "C" char BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(void* aTable, void* aEntries, unsigned int aHash,
                              const short* aOldBone, const short* aNewBone,
                              const void* aFunctor);

// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(void* aTable);

struct ScatterTable  // src: PDB 1.10.155
{
    char reserved[0x20];
    void* pEntries;
};

struct RagdollSkeletonRemapData  // src: PDB 1.10.155
{
    char reserved[0x18];
    ScatterTable table;
};


// <lambda_8ecb477d8725a578874f83be5429c01e>::operator()  // src: PC_PDB_2019 0x141734fd0
int BSRagdollUtils_lambda_8ecb477d_operator_call(RagdollSkeletonRemapData** aOwner, unsigned short aOldBoneIdx, short aNewBoneIdx)
{
    ScatterTable* table = (ScatterTable*)((char*)*aOwner + 0x18);
    unsigned int crc;
    BSCRC32_GenerateCRC_2(&crc, aOldBoneIdx, 0);
    unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(table, table->pEntries, hash,
                          (const short*)&aOldBoneIdx, (const short*)&aNewBoneIdx, &functor))
        BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(table);
    return BSContainer::Continue;
}
}   // namespace ns_BSRagdollUtils_lambda_8ecb477d_operator_call

// @f4 0x141735080  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_short {
extern "C" uint32_t BSRagdollUtils_lambda_8ecb477d_operator_call(void* visitor, uint16_t k0, uint16_t k1);
struct Entry {
    uint16_t k0;
    uint16_t k1;
    uint32_t pad04;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141735080
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = BSRagdollUtils_lambda_8ecb477d_operator_call(aFunctor, it.cur->k0, it.cur->k1);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_short

// @f4 0x141735120  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_short_BSTScatterTableHeapAllocator {
// src: PC_PDB_2019 0x141735120
// BSTScatterTableBase<...>::KillTable<void __cdecl(short const&, short const&)>

extern "C" {
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

typedef struct
{
    short key;             // +0
    short value;           // +2
    unsigned char pad[4];  // +4 .. +7
    void* next;            // +8
} Entry;

typedef struct
{
    unsigned char pad0[4];    // +0
    unsigned int count;       // +4
    unsigned int field8;      // +8
    unsigned int fieldC;      // +c
    unsigned char pad1[0x10]; // +0x10 .. +0x1f
    Entry* pTable;            // +0x20
    unsigned char pad2[8];    // +0x28 .. +0x2f
} Table;

typedef void (__cdecl *Functor)(short const&, short const&);

void BSTScatterTableBase_KillTable_short_BSTScatterTableHeapAllocator(Table* self, Functor aFunctor, bool abFreeMemory)
{
    Entry* entries = self->pTable;
    unsigned int z = 0;
    Functor f = aFunctor;
    Table* s = self;
    if (entries)
    {
        unsigned int remaining = s->count;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entries->next != (void*)z)
                {
                    f(entries->key, entries->value);
                    entries->next = (void*)z;
                }
                ++entries;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            Entry* tbl = s->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, tbl, false);
            s->count = z;
            s->pTable = (Entry*)z;
        }
    }
    else
    {
        s->count = z;
    }
    unsigned int c = s->count;
    s->field8 = c;
    s->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_short_BSTScatterTableHeapAllocator

// @f4 0x141735370  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_short_BSTScatterTableKernel {
struct Object
{
    uint8_t unk00[0x20];
    void* unk20;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint16_t key, int flags);
bool BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(Object* object, void* field, uint32_t value, uint16_t* key, void* third, void* fourth);
void BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(Object* object);

void BSTScatterTableBase_SetAtImpl_short_BSTScatterTableKernel(Object* object, uint16_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t computed;
    BSCRC32_GenerateCRC_2(&computed, *aKey, 0);
    uint32_t value = computed;
    while (!BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(object, object->unk20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_short_BSTScatterTableKernel

// @f4 0x141735400  bscore/BSTScatterTable.h:1679
void BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(void*);

void* BSTDefaultScatterTable_short_short_ctor(void* apArg1)
{
    BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(apArg1);
    return apArg1;
}

// @f4 0x141735420  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_short_short_BSTDefaultScatterTable_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(void*);

void* BSTHashMap_short_short_BSTDefaultScatterTable_ctor(Object* apArg1)
{
    BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_BSTHashMap_short_short_BSTDefaultScatterTable_ctor

// @f4 0x141735440  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_short_BSTDefaultScatterTable {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(void*);

void* BSTHashMapBase_ctor_short_BSTDefaultScatterTable(Object* apArg1)
{
    BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_short_BSTDefaultScatterTable

// @f4 0x141735460  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_short {
void BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(void*);

void* BSTScatterTable_ctor_short(void* apArg1)
{
    BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(apArg1);
    return apArg1;
}
}   // namespace ns_BSTScatterTable_ctor_short

// @f4 0x141735480  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_short_BSTScatterTableHeapAllocator;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator(HashTable* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_short_BSTScatterTableHeapAllocator);
    HashEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}

}   // namespace ns_BSTScatterTableBase_ctor_short_BSTScatterTableHeapAllocator

// @f4 0x141735630  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_short_BSTScatterTableHeapAllocator(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
}

struct Object
{
    uint8_t pad0[0x4];
    uint32_t m4;
    uint8_t pad8[0x4];
    uint32_t mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        uint32_t count = apArg1->m4;
        Object2* cur = (Object2*)value;

        while (count--)
        {
            if (cur->m8 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor_short_BSTScatterTableHeapAllocator(cur, (uint8_t*)cur + 2);
                cur->m8 = 0;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        }

        void* value6 = apArg1->m20;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value5 = apArg1->m20;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value6 = value5;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value6, 0);

        *(void**)((uint8_t*)apArg1 + 4) = 0;
        apArg1->m20 = 0;
        apArg1->mc = 0;
        return;
    }

    *(void**)((uint8_t*)apArg1 + 4) = 0;
    apArg1->mc = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator

// @f4 0x141735740
namespace ns_hkbnpRagdollSkeletonRemapData_dtor {
struct hkbnpRagdollSkeletonRemapData;

struct hkbnpRagdollSkeletonRemapData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(void*);

void* hkbnpRagdollSkeletonRemapData_dtor(hkbnpRagdollSkeletonRemapData* apArg1)
{
    BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_dtor

// @f4 0x141735780  Havok/behavior/utilities/physics/interface/hkbRagdollInterface.h:27
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbRagdollInterface_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141735810
namespace ns_hkbRagdollInterface_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141735810
// Deleting destructor of a Havok referenced object: the destructor only walks the base
// classes (writing the base-most vtable), and the delete flag returns the block to the
// heap allocator of the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index




// The size the object was allocated with rides in the header word right under the
// reference count; 0xFFFF means "not recorded".
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_pad08;      // +0x08
    unsigned short m_memSize;    // +0x0a
};

class hkbRagdollInterface : public hkReferencedObject
{
};

void* hkbRagdollInterface_scalar_deleting_dtor(hkbRagdollInterface* self, unsigned int flags)
{
    self->hkReferencedObject::~hkReferencedObject();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkbRagdollInterface);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace ns_hkbRagdollInterface_scalar_deleting_dtor

// @f4 0x141735870
namespace ns_hkbnpRagdollScaledSkeleton_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollScaledSkeleton_scalar_deleting_dtor

// @f4 0x1417358d0
namespace ns_hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor {
struct hkbnpRagdollSkeletonRemapData;
struct Object2;
struct hkMemoryAllocator;

struct hkbnpRagdollSkeletonRemapData
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void unk0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void* BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(void*, int);

void* hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor(hkbnpRagdollSkeletonRemapData* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_short_BSTScatterTableHeapAllocator(&apArg1->m18, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2* result2 = (Object2*)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->blockFree(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace ns_hkbnpRagdollSkeletonRemapData_scalar_deleting_dtor

// @f4 0x141735940
namespace ns_hkbnpSerializedRagdollInterface_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpSerializedRagdollInterface_scalar_deleting_dtor

// @f4 0x1417359a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_short {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_short(uint64_t self,uint32_t auiCount)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)auiCount << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_short

// @f4 0x141735a50  bscore/BSTScatterTable.h:1666
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_short(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}

// @f4 0x141735ad0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_short_BSTScatterTableHeapAllocator {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_short_BSTScatterTableHeapAllocator(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_short_BSTScatterTableHeapAllocator(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_short_BSTScatterTableHeapAllocator

// @f4 0x141735b20  bscore/BSTScatterTable.h:171
// addr: 0x141735b20
// src: reasoned first-occupied-slot scan over a slot range

struct Slot
{
    const void* pKey;
    const void* pValue;
};

struct SlotIter
{
    const Slot* p;
    const Slot* e;
};

const Slot* BSTScatterTableKernel_GetOccupied_short(const Slot* a, const Slot* e)
{
    SlotIter i = { a, e };
    while (true) { bool c = i.p < i.e && i.p->pValue == 0; if (!c) break; i.p++; }
    return i.p;
}

// @f4 0x141735b40  bscore/BSTScatterTable.h:217
int64_t BSTScatterTableKernel_HashToEntry_short(int64_t self,int64_t apTable,uint32_t auiHashValue)
{
  return (uint64_t)(*(int *)(self + 4) - 1U & auiHashValue) * 0x10 + apTable;
}

// @f4 0x141735b60  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_short {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


void BSTScatterTableKernel_InitializeTable_short(Object* apArg1, Object2* apTable)
{
    if (apTable != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3* cur2 = (Object3*)&apTable->m8;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3*)((uint8_t*)cur2 + 0x10);
        } while ((cur) != 0);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_short

// @f4 0x141735b80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_short_BSTScatterTableHeapAllocator {
// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<T>)
template <class T>
struct BSTScatterTableDefaultHashPolicy {
};


// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,Storage,HashPolicy,Allocator,MaxLoad>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MaxLoad>
struct BSTScatterTableTraits {
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel {
    // src: PC_PDB_2019 0x141735b80
    static void NoOpFunctor(const short&, const short&) {}
};

// The scatter table the functor belongs to.  src: PC_PDB_2019
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<short>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> >,
                              8> ScatterTraits;

typedef BSTScatterTableKernel<ScatterTraits> ScatterKernel;

// Taking the address emits the functor out of line.
void (*g_pfnNoOpFunctor)(const short&, const short&) = &ScatterKernel::NoOpFunctor;
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_short_BSTScatterTableHeapAllocator

// @f4 0x141735b90  bscore/BSTScatterTable.h:163
extern unsigned char BSTScatterTableKernel_deadbeef_short_BSTScatterTableHeapAllocator[];

void* BSTScatterTableKernel_QTerminatorAddr_short()
{
    return BSTScatterTableKernel_deadbeef_short_BSTScatterTableHeapAllocator;
}

// @f4 0x141735ba0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, static_cast<uint16_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141735ba0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator

// @f4 0x141735cf0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_short_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint16_t key;
    uint8_t val[6];
    ScatterEntry* next;
};

struct ScatterTable;

extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    __forceinline ScatterEntry* GetNewEntry(ScatterEntry* entries) {
        ScatterEntry* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x141735cf0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, (uint16_t)entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_short_BSTScatterTableHeapAllocator

// @f4 0x141735e90  bscore/BSTScatterTable.h:1077
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x20];
    void* entries;

    // src: PC_PDB_2019 0x141735e90
    bool SetAtImpl(const uint16_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint16_t* key, const void* val) {
    uint8_t functor;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash_short_BSTScatterTableHeapAllocator(this);
        ok = BSTScatterTableKernel_SetAt_short_NoOpPreviousValueFunctor(this, entries, h, key, val, &functor);
    }
    return ok;
}

// @f4 0x142ae13d0  bsanimation/BSRagdollUtils.cpp:21
namespace ns_init_hkbnpRagdollScaledSkeletonClass_sInstance {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpRagdollScaledSkeletonClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpRagdollScaledSkeletonClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpRagdollScaledSkeletonClass()
{
    hkClass_ctor(&hkbnpRagdollScaledSkeletonClass_sInstance, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpRagdollScaledSkeletonClass_sInstance

// @f4 0x142ae1430  bsanimation/BSRagdollUtils.cpp:22
struct HKClass;
struct HKClassEnum;
struct HKClassMember;

// Fills in a class description in place.
// src: reasoned name (twin of 0x142b01ea0 RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane)
extern void hkClass_ctor(HKClass* self, const char* name, const HKClass* parent, int objectSize,
                          const HKClass** interfaces, int numInterfaces,
                          const HKClassEnum* enums, int numEnums,
                          const HKClassMember* members, int numMembers,
                          const void* defaults, const HKClass* attributes,
                          int flags, int version);

// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
extern HKClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

// Registers the ragdoll skeleton remap class description with the class registry.
// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
void RegisterHkClass_hkbnpRagdollSkeletonRemapDataClass()
{
    hkClass_ctor(&hkbnpRagdollSkeletonRemapDataClass_sInstance, "hkbnpRagdollSkeletonRemapDataClass", 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

// @f4 0x142ae1490  bsanimation/BSRagdollUtils.cpp:23
namespace ns_init_hkbnpSerializedRagdollInterfaceClass_sInstance {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpSerializedRagdollInterfaceClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpSerializedRagdollInterfaceClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpSerializedRagdollInterfaceClass()
{
    hkClass_ctor(&hkbnpSerializedRagdollInterfaceClass_sInstance, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpSerializedRagdollInterfaceClass_sInstance
