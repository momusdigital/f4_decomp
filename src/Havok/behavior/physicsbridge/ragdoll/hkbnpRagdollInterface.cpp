// Functions of Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkRefObj.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hkbnpRefCountedId.h"
#include "types/hkbnpPhysicsInterface.h"
#include "types/hknpRagdoll.h"
#include "types/hkbPhysicsInterface.h"
#include "types/hkbRagdollInterface.h"
#include "types/hknpAction.h"
#include "types/hknpPhysicsSystem.h"
#include "types/hknpActivationMode.h"

// @f4 0x1417360a0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:54
namespace ns_hkbnpRagdollInterface_ctor_hknpRagdoll {
// src: PC_PDB_2019 0x1417360a0
class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void getClassType(); virtual void deleteThisInternal();
    long m_refDword;
    hkReferencedObject() : m_refDword(0xffff0001) {}
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
class hkbRagdollInterface : public hkReferencedObject {};
template<class T> struct hkRefPtr_t {
    T* m_pntr;
    hkRefPtr_t() : m_pntr(0) {}
    hkRefPtr_t(T* p) { if (p) p->addReference(); m_pntr = p; }
    __forceinline void set(T* p) { if (p) p->addReference(); T* o = m_pntr; if (o) o->removeReference(); m_pntr = p; }
};
struct hkArr { void* data; int size; int capAndFlags; hkArr() : data(0), size(0), capAndFlags(0x80000000) {} };
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll);
    virtual void vs0();
protected:
    void cacheRigidBodyHandles();
public:
    hkRefPtr_t<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr_t<hknpRagdoll> m_ragdoll;
    hkArr m_scaledObjects;
    hkArr m_rigidBodyHandles;
    hkArr m_bits;
    int m_numBits;
    int padBits;
    char m_addedToWorld;
};
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll)
    : m_physicsInterface(physicsInterface), m_numBits(0), m_addedToWorld(0)
{
    m_ragdoll.set(ragdoll);
    cacheRigidBodyHandles();
}
}   // namespace ns_hkbnpRagdollInterface_ctor_hknpRagdoll

// @f4 0x1417363f0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:76
namespace ns_hkbnpRagdollInterface_isInWorld {
struct hkbnpRagdollInterface;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};


bool hkbnpRagdollInterface_isInWorld(const hkbnpRagdollInterface* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace ns_hkbnpRagdollInterface_isInWorld

// @f4 0x141736a20  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:453
struct TableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** table;
};

void* hkbnpRagdollInterface_getRigidBodyOfBone(TableHolder* holder, int index)
{
    return holder->table[index];
}

// @f4 0x141736a40  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:459
namespace ns_hkbnpRagdollInterface_getConstraintOfBone {
typedef hkHandle<hkUint32, 0x7fffffffu, hknpConstraintIdDiscriminant> ConstraintHandle;


struct hkbnpPhysicsInterface {
    hkbnpRefCountedId<ConstraintHandle>* createHandle(ConstraintHandle handle) const;
};

struct hknpRagdoll {
    char pad0[0x30];
    uint32_t* m_constraintIds_m_data;
    char pad38[0x10];
    uint32_t* m_boneToBodyMap_m_data;
};

struct hkbnpRagdollInterface {
    char pad0[0x10];
    hkbnpPhysicsInterface* m10;
    hknpRagdoll* m_ragdoll;
};

hkbnpRefCountedId<ConstraintHandle>* hkbnpRagdollInterface_getConstraintOfBone(hkbnpRagdollInterface* self, int index)
{
    hknpRagdoll* data = self->m_ragdoll;
    int slot = (int)data->m_boneToBodyMap_m_data[index] - 1;
    ConstraintHandle handle = (slot < 0) ? ConstraintHandle::invalid() : ConstraintHandle((int)data->m_constraintIds_m_data[slot]);
    return self->m10->createHandle(handle);
}
}   // namespace ns_hkbnpRagdollInterface_getConstraintOfBone

// @f4 0x141736cc0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:497
namespace ns_hkbnpRagdollInterface_getSkeleton {
struct hkbnpRagdollInterface;
struct hknpRagdoll;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x18];
    hknpRagdoll* m_ragdoll; // +0x18
};

class hkaSkeleton;
struct hknpRagdoll
{
    uint8_t pad0[0x40];
    hkaSkeleton* m_skeleton; // +0x40
};


const hkaSkeleton* hkbnpRagdollInterface_getSkeleton(const hkbnpRagdollInterface* apArg1)
{
    return apArg1->m_ragdoll->m_skeleton;
}
}   // namespace ns_hkbnpRagdollInterface_getSkeleton

// @f4 0x141736cd0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:502
namespace ns_hkbnpRagdollInterface_setSkeleton {
struct hkbnpRagdollInterface;
struct hknpRagdoll;
struct Object3;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x18];
    hknpRagdoll* m_ragdoll; // +0x18
};

class hkaSkeleton;
struct hknpRagdoll
{
    uint8_t pad0[0x10];
    Object3* m_data; // +0x10
    uint8_t pad18[0x28];
    void* m_skeleton; // +0x40
};

struct Object3
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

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

void hkbnpRagdollInterface_setSkeleton(hkbnpRagdollInterface* apArg1, hkaSkeleton* skeleton)
{
    Object3* value3 = apArg1->m_ragdoll->m_data;
    if (skeleton != 0)
    {
        void* value2 = apArg1->m_ragdoll->m_data;
        HkAddReference(skeleton);
        value3 = (Object3*)value2;
    }
    if (value3->m78 != 0)
    {
        HkRemoveReference(value3->m78);
    }
    value3->m78 = skeleton;
    hknpRagdoll* value5 = apArg1->m_ragdoll;
    if (skeleton != 0)
    {
        void* value4 = apArg1->m_ragdoll;
        HkAddReference(skeleton);
        value5 = (hknpRagdoll*)value4;
    }
    if (value5->m_skeleton != 0)
    {
        HkRemoveReference(value5->m_skeleton);
    }
    value5->m_skeleton = skeleton;
}
}   // namespace ns_hkbnpRagdollInterface_setSkeleton

// @f4 0x141736de0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:509
namespace ns_hkbnpRagdollInterface_getPoseWorldSpace {
struct hkbnpRagdollInterface;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x18];
    void* m_ragdoll; // +0x18
};

void hknpRagdoll_getPoseWorldSpace(void*);

void hkbnpRagdollInterface_getPoseWorldSpace(hkbnpRagdollInterface* apArg1)
{
    hknpRagdoll_getPoseWorldSpace(apArg1->m_ragdoll);
}
}   // namespace ns_hkbnpRagdollInterface_getPoseWorldSpace

// @f4 0x141736df0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:514
namespace ns_hkbnpRagdollInterface_setPoseWorldSpace {
struct hkbnpRagdollInterface;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hknpRagdoll_setPoseWorldSpace(void*);

void hkbnpRagdollInterface_setPoseWorldSpace(hkbnpRagdollInterface* apArg1)
{
    hknpRagdoll_setPoseWorldSpace(apArg1->m18);
}
}   // namespace ns_hkbnpRagdollInterface_setPoseWorldSpace

// @f4 0x141736e00  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:519
namespace ns_hkbnpRagdollInterface_addToWorld {


class hkbnpRagdollInterface {
public:
    virtual void addToWorld(hkbPhysicsInterface* physicsInterface) const;

private:
    void* unk08;
    hkbnpPhysicsInterface* m_physicsInterface_m_pntr;
    hknpPhysicsSystem* m_ragdoll;
    void* m_scaledObjects_m_data;
    void* unk28;
    void* m_rigidBodyHandles_m_data;
    void* unk38;
    void* m_disabledRigidBodies_m_storage_m_words_m_data;
    void* unk48;
    void* unk50;
    mutable bool m_addedToWorld;
};

extern "C" void hknpPhysicsSystem_addToWorld(hknpPhysicsSystem* ragdoll, int count, bool flag, int level);

// src: PC_PDB_2019 0x141736e00
void hkbnpRagdollInterface::addToWorld(hkbPhysicsInterface* physicsInterface) const
{
    hknpPhysicsSystem_addToWorld(m_ragdoll, 1, false, hknpActivationMode::ACTIVATE);
    m_addedToWorld = true;
}
}   // namespace ns_hkbnpRagdollInterface_addToWorld

// @f4 0x141736e30  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:531
namespace ns_hkbnpRagdollInterface_removeFromWorld {
struct hkbnpRagdollInterface;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x18];
    void* m_ragdoll; // +0x18
    uint8_t pad20[0x38];
    unsigned char m58; // +0x58
};

void hknpPhysicsSystem_removeFromWorld(void*);

void hkbnpRagdollInterface_removeFromWorld(hkbnpRagdollInterface* apArg1)
{
    hknpPhysicsSystem_removeFromWorld(apArg1->m_ragdoll);
    apArg1->m58 = 0;
}
}   // namespace ns_hkbnpRagdollInterface_removeFromWorld

// @f4 0x141736e60  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:109
uint64_t hkbnpRagdollInterface_getPhysicsInterface(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x141736e70  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:114
namespace ns_hkbnpRagdollInterface_getRagdollData {
class hknpRagdollData;
struct hkbnpRagdollInterface;
struct hknpRagdoll;

struct hkbnpRagdollInterface
{
    uint8_t pad0[0x18];
    hknpRagdoll* m18; // +0x18
    void* getRagdollData();
};

class hknpPhysicsSystemData;
struct hknpRagdoll
{
    uint8_t pad0[0x10];
    hknpPhysicsSystemData* m_data; // +0x10
};


void* hkbnpRagdollInterface::getRagdollData()
{
    return m18->m_data;
}
}   // namespace ns_hkbnpRagdollInterface_getRagdollData

// @f4 0x141736e80  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:624
namespace ns_hkbnpRagdollInterface_setRigidBodyDisabled_hkReferencedObject {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void hkbnpRagdollInterface_setRigidBodyDisabled_hknpBodyId(void*, int);

void hkbnpRagdollInterface_setRigidBodyDisabled_hkReferencedObject(void* apArg1, Object* rb)
{
    hkbnpRagdollInterface_setRigidBodyDisabled_hknpBodyId(apArg1, rb->m10);
}
}   // namespace ns_hkbnpRagdollInterface_setRigidBodyDisabled_hkReferencedObject

// @f4 0x141736e90  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:558
namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hkReferencedObject {
class hkbnpRagdollInterface;
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId(void*, int);

void hkbnpRagdollInterface_isRigidBodyDisabled_hkReferencedObject(void* apArg1, Object* rb)
{
    hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId(apArg1, rb->m10);
}
}   // namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hkReferencedObject

// @f4 0x141736ea0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:631
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkbnpRagdollInterface_setRigidBodyDisabled_hknpBodyId {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBodyIdBaseDiscriminant;


class hknpRagdoll
{
public:
    __forceinline int getBoneIndexOfBody(hknpBodyId bodyId) const
    {
        const int bodyIndex = m_bodyIds.indexOf(bodyId);
        return (bodyIndex != -1) ? m_boneToBodyMap.indexOf(bodyIndex) : -1;
    }

    char m_pad0[0x20];
    hkArray<hknpBodyId> m_bodyIds;          // +0x20
    char m_pad30[0x48 - 0x30];
    hkArray<int> m_boneToBodyMap;           // +0x48
};

class hkBitField
{
public:
    __forceinline void set(int index) { m_words[index >> 5] |= (1 << (index & 0x1f)); }
    __forceinline void clear(int index) { m_words[index >> 5] &= ~(1 << (index & 0x1f)); }
    __forceinline void assign(int index, int value)
    {
        if (value)
            set(index);
        else
            clear(index);
    }

    hkUint32* m_words;                      // +0x00
    int m_numWords;                         // +0x08
    int m_capacityAndFlags;                 // +0x0c
    int m_numBits;                          // +0x10
};

class hkbnpRagdollInterface
{
public:
    void setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled);

    char m_pad0[0x18];
    hknpRagdoll* m_ragdoll;                 // +0x18
    char m_pad20[0x40 - 0x20];
    hkBitField m_disabledRigidBodies;       // +0x40
};

// src: PC_PDB_2019 0x141736ea0
void hkbnpRagdollInterface::setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled)
{
    if (m_ragdoll)
    {
        const int boneIndex = m_ragdoll->getBoneIndexOfBody(bodyId);
        if (boneIndex != -1)
            m_disabledRigidBodies.assign(boneIndex, abDisabled);
    }
}
}   // namespace ns_hkbnpRagdollInterface_setRigidBodyDisabled_hknpBodyId
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141736fa0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:565
namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId {
struct hknpBodyIdBaseDiscriminant;


class hknpPhysicsSystemData;
class hknpWorld;
class hkaSkeleton;
class hkbnpPhysicsInterface;

class hknpRagdoll : public hkReferencedObject
{
public:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hknpWorld* m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<hkUint32, hkContainerHeapAllocator> m_constraintIds;
    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int, hkContainerHeapAllocator> m_boneToBody;

    __forceinline int getBoneIndexOfBody(hknpBodyId bodyId) const
    {
        int bodyIdx = m_bodyIds.indexOf(bodyId);
        return (bodyIdx != -1) ? m_boneToBody.indexOf(bodyIdx) : -1;
    }
};

class hkBitField
{
public:
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;

    __forceinline hkUint32 get(int index) const
    {
        return (m_words.begin()[index >> 5] >> (index & 0x1f)) & 1;
    }
};

class hkbnpRagdollInterface : public hkReferencedObject
{
public:
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;

private:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141736fa0
bool hkbnpRagdollInterface::isRigidBodyDisabled(hknpBodyId bodyId) const
{
    int boneIdx = m_ragdoll ? m_ragdoll->getBoneIndexOfBody(bodyId) : -1;
    return (boneIdx != -1) ? (m_disabledRigidBodies.get(boneIdx) != 0) : false;
}
}   // namespace ns_hkbnpRagdollInterface_isRigidBodyDisabled_hknpBodyId

// @f4 0x141737040  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:579
struct BitField {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t* bits;
};

bool hkbnpRagdollInterface_isBoneDisabled(BitField* field, int index)
{
    return (field->bits[index >> 5] >> (index & 0x1f)) & 1;
}

// @f4 0x141737070  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:572
namespace ns_hkbnpRagdollInterface_isAnyRigidBodyDisabled {
struct hkBitField
{
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};


class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject(); virtual void isInWorld(); virtual void clone();
    virtual void scaleBy(); virtual void getRigidBodyOfBone(); virtual void getConstraintOfBone(); virtual void updateConstraints(); virtual void getSkeleton();
    virtual void setSkeleton(); virtual void getPoseWorldSpace(); virtual void setPoseWorldSpace(); virtual void addToWorld(); virtual void removeFromWorld();
    virtual void setRigidBodyDisabled(); virtual void isRigidBodyDisabled();
    virtual bool isAnyRigidBodyDisabled() const;

    hkbnpPhysicsInterface* m_physicsInterface;
    hknpRagdoll* m_ragdoll;
    char m_scaled[16];
    char m_handles[16];
    hkBitField m_disabledRigidBodies;
};

// src: PC_PDB_2019 0x141737070
bool hkbnpRagdollInterface::isAnyRigidBodyDisabled() const
{
    int numWords = m_disabledRigidBodies.m_size;
    unsigned int mask = (~(~0u << ((m_disabledRigidBodies.m_numBits - 1) & 31)) << 1) | 1;
    int i = numWords - 1;
    while (i >= 0)
    {
        if (m_disabledRigidBodies.m_data[i] & mask)
            return true;
        --i;
        mask = ~0u;
    }
    return false;
}
}   // namespace ns_hkbnpRagdollInterface_isAnyRigidBodyDisabled

// @f4 0x1417370c0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:593
namespace ns_hkbnpRagdollInterface_addRagdollToWorld {

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hkpConstraintAtom;
class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;                 // +0x04
    hkRefPtr<hkReferencedObject> m_data;  // +0x08
    hknpConstraintId m_id;                // +0x10
    hkUint16 m_immediateId;               // +0x14
    hkUint8 m_flags;                      // +0x16
    hkUint8 m_type;                       // +0x17
    const hkpConstraintAtom* m_atoms;                  // +0x18
    hkUint16 m_sizeOfAtoms;               // +0x20
    hkUint16 m_sizeOfSchemas;             // +0x22
    hkUint8 m_numSolverResults;           // +0x24
    hkUint8 m_numSolverElemTemps;         // +0x25
    hkUint16 m_runtimeSize;               // +0x26
    void* m_runtime;                      // +0x28
    hkUint64 m_userData;                  // +0x30
};

class hknpWorld;

class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;   // +0x08
    hkUint32 m_capacity;                  // +0x10
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED = 0, ACTIVATE = 1 };
};


class hknpWorld
{
public:
    enum AdditionMode { ADD_BODIES_NOW = 0, ADD_BODIES_LATER = 1 };
    enum AdditionFlagsEnum { NO_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
    void enableConstraint(hknpConstraintId id, hknpActivationMode::Enum activation);

    // Only the members this function reads; their offsets come from the game (the rest of the class is not declared).
    __forceinline const hknpConstraintManager& constraintManager() const
    {
        return *reinterpret_cast<const hknpConstraintManager*>(reinterpret_cast<const char*>(this) + 0x120);
    }

    __forceinline hknpThreadSafetyCheck& threadSafetyCheck() const
    {
        return *reinterpret_cast<hknpThreadSafetyCheck*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x690);
    }
};

struct hkArrayBodyIds
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                 // +0x10
    hkArray<hkInt16> m_parentIndices;   // +0x18
    hkArray<hkaBone*> m_bones;          // +0x28
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hknpWorld::AdditionFlags flags, hknpActivationMode::Enum activation);

    hkReferencedObject* m_data;               // +0x10
    hknpWorld* m_world;                       // +0x18
    hkArrayBodyIds m_bodyIds;                 // +0x20
    hkArray<hknpConstraintId> m_constraintIds; // +0x30
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hkaSkeleton* m_skeleton;                  // +0x40
};

struct hkBitFieldStorage
{
    unsigned int* m_data;   // +0
    int m_size;             // +8
    int m_capacity;         // +0xc
    int m_numBits;          // +0x10
};

struct hkbPhysicsInterface;

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbnpPhysicsInterface;
class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    hkbnpPhysicsInterface* m_physicsInterface;                 // +0x10
    hknpRagdoll* m_ragdoll;                   // +0x18
    hkArray<hkReferencedObject*> m_scaledObjects;                     // +0x20
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;        // +0x30
    hkBitFieldStorage m_disabledRigidBodies;  // +0x40
    unsigned char m_addedToWorld;             // +0x58

    virtual hkResult addRagdollToWorld(hkbPhysicsInterface* physicsInterface); // src: PC_PDB_2019 0x1417370c0
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;
};

struct hkLocalArrayBodyId
{
    hknpBodyId* m_data;          // +0
    int m_size;                  // +8
    int m_capacityAndFlags;      // +0xc
    hknpBodyId* m_localMemory;   // +0x10
    int m_initialCapacity;       // +0x18
};

// hkbnpRagdollInterface::addRagdollToWorld  // src: PC_PDB_2019 0x1417370c0
hkResult hkbnpRagdollInterface::addRagdollToWorld(hkbPhysicsInterface* physicsInterface)
{
    hkResult result(HK_FAILURE);
    hknpRagdoll* ragdoll = m_ragdoll;
    if (ragdoll == nullptr || ragdoll->m_world == nullptr)
        return result;

    unsigned int mask = (2 * ~(0xffffffffu << ((m_disabledRigidBodies.m_numBits - 1) & 0x1F))) | 1;
    bool anySet = false;
    int k = m_disabledRigidBodies.m_size - 1;
    while (k >= 0)
    {
        if (m_disabledRigidBodies.m_data[k] & mask) { anySet = true; break; }
        k--;
        mask = 0xffffffffu;
    }
    if (!anySet)
    {
        ragdoll->addToWorld(hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0), hknpActivationMode::ACTIVATE);
    }
    else
    {
        int bonesSize = ragdoll->m_skeleton->m_bones.getSize();
        hkLocalArrayBodyId addBodyA;
        addBodyA.m_data = nullptr;
        int count = 0;
        addBodyA.m_size = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
        addBodyA.m_initialCapacity = bonesSize;
        hknpBodyId* localMemory;
        if (bonesSize != 0)
        {
            hkLifoAllocator* allocator = &hkMemoryRouter::getInstance().stack();
            localMemory = (hknpBodyId*)allocator->fastBlockAlloc((4 * bonesSize + 127) & ~127);
            count = addBodyA.m_size;
            addBodyA.m_data = localMemory;
        }
        else
        {
            localMemory = nullptr;
            addBodyA.m_data = nullptr;
        }
        hknpRagdoll* bodyOwner = m_ragdoll;
        addBodyA.m_localMemory = localMemory;
        addBodyA.m_capacityAndFlags = bonesSize | 0x80000000;
        for (int i = 0; i < bodyOwner->m_bodyIds.m_size; ++i)
        {
            hknpBodyId bodyId = bodyOwner->m_bodyIds.m_data[i];
            if (!isRigidBodyDisabled(bodyId))
            {
                if (count == (addBodyA.m_capacityAndFlags & 0x3FFFFFFF))
                {
                    hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, &addBodyA, 4);
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                hknpBodyId* slot = &localMemory[count];
                if (slot != nullptr)
                {
                    slot->m_value = bodyId.m_value;
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                addBodyA.m_size = ++count;
            }
        }
        m_ragdoll->m_world->addBodies(localMemory, count, hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0));
        const hkArray<hknpConstraintId>& constraintIds = m_ragdoll->m_constraintIds;
        for (int j = 0; j < constraintIds.getSize(); ++j)
        {
            hkUint32 id = constraintIds[j].value();
            hknpWorld* world = m_ragdoll->m_world;
            if (id != hknpConstraintId::InvalidValue && id < world->constraintManager().m_capacity &&
                world->constraintManager().m_constraintBuffer[id].m_bodyIdA.isValid())
            {
                // Same steps as hknpWorld::getConstraint (read access held while the entry is looked up).
                hkUint32 constraintIndex = constraintIds[j].value();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().releaseReadAccess();
                const hknpConstraint* constraint = &world->constraintManager().m_constraintBuffer[constraintIndex];
                world->threadSafetyCheck().releaseReadAccess();
                if (constraint != nullptr &&
                    !isRigidBodyDisabled(constraint->m_bodyIdA) &&
                    !isRigidBodyDisabled(constraint->m_bodyIdB))
                {
                    m_ragdoll->m_world->enableConstraint(constraintIds[j], hknpActivationMode::ACTIVATE);
                }
            }
        }
        hknpBodyId* localMemoryToFree = addBodyA.m_localMemory;
        if (localMemoryToFree == addBodyA.m_data)
        {
            addBodyA.m_size = 0;
        }
        hkDeallocateStack<hknpBodyId>(localMemoryToFree, addBodyA.m_initialCapacity);
        addBodyA.m_size = 0;
        if ((addBodyA.m_capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator.bufFree(addBodyA.m_data, (addBodyA.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        addBodyA.m_data = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
    }
    m_addedToWorld = 1;
    result.m_enum = HK_SUCCESS;
    return result;
}
}   // namespace ns_hkbnpRagdollInterface_addRagdollToWorld

// @f4 0x141737430  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:643
void hkBitFieldBase_setSizeAndFill(void* obj, int a, int b, int c);

void hkbnpRagdollInterface_setDisabledRigidBodiesSize(void* obj, int16_t value)
{
	hkBitFieldBase_setSizeAndFill((char*)obj + 0x40, 0, (int)value, 0);
}

// @f4 0x141737450  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:585
namespace ns_hkbnpRagdollInterface_getDisabledRigidBodySize {
// src: PC_PDB_2019 0x141737450  virtual int hkbnpRagdollInterface::getDisabledRigidBodySize() const
struct hkbnpRagdollInterface_getDisabledRigidBodySize
{
    uint8_t pad0[0x50];   // 0x00
    int value;                // 0x50
    int get() const;
};

int hkbnpRagdollInterface_getDisabledRigidBodySize::get() const
{
    return value;
}
}   // namespace ns_hkbnpRagdollInterface_getDisabledRigidBodySize

// @f4 0x141737460  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:650
// src: reasoned 0x141737460
struct Body96_x { char pad[0xc]; int motionId; char pad2[0x60 - 0x10]; };
struct Motion112_x { float pad0; float invMass; char pad2[0x70 - 8]; };
struct World_x {
    char pad[0x30];
    Motion112_x* motions;
    char pad1[0x40 - 0x38];
    Body96_x* bodies;
    int numBodies;
};
struct Ids_x {
    char pad[0x10];
    World_x* world;
    char pad1[0x20 - 0x18];
    int* ids;
    int numIds;
};
struct Ragdoll_x { char pad[0x18]; Ids_x* ids; };
float hkbnpRagdollInterface_getOriginalMassOfBody(Ragdoll_x* self, int bodyId)
{
    float result = 0.0f;
    Ids_x* d = self->ids;
    if (d) {
        int idx = 0;
        long long n = d->numIds;
        long long j = 0;
        bool hit = false;
        if (n > 0) {
            int* p = d->ids;
            for (; j < n; ++j, ++idx, ++p) {
                if (*p == bodyId) {
                    hit = true;
                    break;
                }
            }
        }
        if (!hit)
            idx = -1;
        World_x* w = d->world;
        if (w && idx < w->numBodies) {
            float m = w->motions[w->bodies[idx].motionId].invMass;
            if (m > 0.0f)
                result = 1.0f / m;
        }
    }
    return result;
}

// @f4 0x1417374e0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:665
// src: PC_PDB_2019 0x1417374e0  hkbnpRagdollInterface::setAddedToWorld
struct hkbnpRagdollInterface
{
    uint8_t pad0[0x58];       // 0x00
    bool addedToWorld;        // 0x58
    void setAddedToWorld(bool addedToWorld);
};

void hkbnpRagdollInterface::setAddedToWorld(bool addedToWorld)
{
    this->addedToWorld = addedToWorld;
}

// @f4 0x141738080  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:538
namespace ns_hkbnpRagdollInterface_cacheRigidBodyHandles {
// src: PC_PDB_2019 0x141738080

class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};




template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline int getSize() const { return m_size; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i)
        {
            data[i].~T();
        }
        m_size = 0;
    }

    __forceinline void reserve(int numElements)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < numElements)
        {
            int newCap = 2 * cap;
            int numToReserve = (numElements < newCap) ? newCap : numElements;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, numToReserve, sizeof(T));
        }
    }

    __forceinline T& expandOne()
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new ((m_data + m_size)) T();
        return m_data[m_size++];
    }
};


class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    void* m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpWorld;

class hknpPhysicsSystemData;
class hknpPhysicsSystem
{
public:
    virtual ~hknpPhysicsSystem();
    void* m_data1;
    hknpPhysicsSystemData* m_data2;
    const hknpWorld* m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<int> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    const hkaSkeleton* m_skeleton;
    hkArray<int> m_boneToBodyMap;

    inline hknpBodyId getBodyOfBone(int boneIdx) const
    {
        int bodyIdx = m_boneToBodyMap.m_data[boneIdx];
        if (bodyIdx != -1)
        {
            return m_bodyIds.m_data[bodyIdx];
        }
        return hknpBodyId(0x7fffffff);
    }
};




class hkbnpRagdollInterface : public hkbRagdollInterface
{
protected:
    void cacheRigidBodyHandles();

public:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    char m_disabledRigidBodies[24];
    bool m_addedToWorld;
};

void hkbnpRagdollInterface::cacheRigidBodyHandles()
{
    m_rigidBodyHandles.clear();

    m_rigidBodyHandles.reserve(m_ragdoll->m_skeleton->m_bones.m_size);

    for (int i = 0; i < m_ragdoll->m_skeleton->m_bones.m_size; ++i)
    {
        int bodyIdx = m_ragdoll->m_boneToBodyMap.m_data[i];
        hknpBodyId arg = (bodyIdx != -1) ? m_ragdoll->m_bodyIds.m_data[bodyIdx] : hknpBodyId(0x7fffffff);
        m_rigidBodyHandles.expandOne() = m_physicsInterface->createHandle(arg);
    }
}
}   // namespace ns_hkbnpRagdollInterface_cacheRigidBodyHandles

// @f4 0x141738290  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:48
namespace ns_hkbnpRagdollInterface_ctor {
struct hkbnpRagdollInterface;

class hkbnpPhysicsInterface;
class hknpRagdoll;
struct hkbnpRagdollInterface
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    hkbnpPhysicsInterface* m_physicsInterface; // +0x10
    hknpRagdoll* m_ragdoll; // +0x18
    void* m_scaledObjects_m_data; // +0x20
    int m_scaledObjects_m_size; // +0x28
    unsigned int m_scaledObjects_m_capacityAndFlags; // +0x2c
    void* m_rigidBodyHandles_m_data; // +0x30
    int m_rigidBodyHandles_m_size; // +0x38
    unsigned int m_rigidBodyHandles_m_capacityAndFlags; // +0x3c
    void* m_disabledRigidBodies_m_storage_m_words_m_data; // +0x40
    int m_disabledRigidBodies_m_storage_m_words_m_size; // +0x48
    unsigned int m_disabledRigidBodies_m_storage_m_words_m_capacityAndFlags; // +0x4c
    int m_disabledRigidBodies_m_storage_m_numBits; // +0x50
    uint8_t pad54[0x4];
    unsigned char m_addedToWorld; // +0x58
};

extern unsigned char hkbnpRagdollInterface_vftable[];

hkbnpRagdollInterface* hkbnpRagdollInterface_ctor(hkbnpRagdollInterface* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkbnpRagdollInterface_vftable;
    apArg1->m_physicsInterface = 0;
    apArg1->m_ragdoll = 0;
    apArg1->m_scaledObjects_m_data = 0;
    apArg1->m_scaledObjects_m_size = 0;
    (&apArg1->m_scaledObjects_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_rigidBodyHandles_m_data = 0;
    apArg1->m_rigidBodyHandles_m_size = 0;
    (&apArg1->m_rigidBodyHandles_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_disabledRigidBodies_m_storage_m_words_m_data = 0;
    apArg1->m_disabledRigidBodies_m_storage_m_words_m_size = 0;
    (&apArg1->m_disabledRigidBodies_m_storage_m_words_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_disabledRigidBodies_m_storage_m_numBits = 0;
    apArg1->m_addedToWorld = 0;
    return apArg1;
}
}   // namespace ns_hkbnpRagdollInterface_ctor

// @f4 0x1417382f0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.cpp:64
namespace ns_hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag {
struct hkbnpRagdollInterface;

class hkbnpPhysicsInterface;
class hknpRagdoll;
struct hkbnpRagdollInterface
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    hkbnpPhysicsInterface* m_physicsInterface; // +0x10
    hknpRagdoll* m_ragdoll; // +0x18
    void* m_scaledObjects_m_data; // +0x20
    int m_scaledObjects_m_size; // +0x28
    unsigned int m_scaledObjects_m_capacityAndFlags; // +0x2c
    void* m_rigidBodyHandles_m_data; // +0x30
    int m_rigidBodyHandles_m_size; // +0x38
    unsigned int m_rigidBodyHandles_m_capacityAndFlags; // +0x3c
    void* m_disabledRigidBodies_m_storage_m_words_m_data; // +0x40
    int m_disabledRigidBodies_m_storage_m_words_m_size; // +0x48
    unsigned int m_disabledRigidBodies_m_storage_m_words_m_capacityAndFlags; // +0x4c
    int m_disabledRigidBodies_m_storage_m_numBits; // +0x50
};

extern unsigned char hkbnpRagdollInterface_vftable[];

hkbnpRagdollInterface* hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag(hkbnpRagdollInterface* apArg1)
{
    apArg1->m0 = hkbnpRagdollInterface_vftable;
    apArg1->m_physicsInterface = 0;
    apArg1->m_ragdoll = 0;
    apArg1->m_scaledObjects_m_data = 0;
    apArg1->m_scaledObjects_m_size = 0;
    (&apArg1->m_scaledObjects_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_rigidBodyHandles_m_data = 0;
    apArg1->m_rigidBodyHandles_m_size = 0;
    (&apArg1->m_rigidBodyHandles_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m_disabledRigidBodies_m_storage_m_words_m_data = 0;
    apArg1->m_disabledRigidBodies_m_storage_m_words_m_size = 0;
    apArg1->m_disabledRigidBodies_m_storage_m_words_m_capacityAndFlags = 0x80000000;
    (&apArg1->m_disabledRigidBodies_m_storage_m_numBits)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkbnpRagdollInterface_ctor_hkFinishLoadedObjectFlag

// @f4 0x141738340  Havok/common/base/container/pointermap/hkpointermap.h:97
// src: PC_PDB_2019 0x141738340  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_LoadCast_hknpShape
{
    hkPointerMap_LoadCast_hknpShape();
};

hkPointerMap_LoadCast_hknpShape::hkPointerMap_LoadCast_hknpShape()
{
}

// @f4 0x141738350  Havok/common/base/container/pointermap/hkpointermap.h:91
// src: PC_PDB_2019 0x141738350  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape*>(hknpShape* t)
struct hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface
{
    hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface();
};

hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface::hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface()
{
}

// @f4 0x141738360  Havok/common/base/container/pointermap/hkpointermap.h:91
// src: PC_PDB_2019 0x141738360  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface_2
{
    hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface_2();
};

hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface_2::hkPointerMap_StoreCast_hknpShape_hkbnpRagdollInterface_2()
{
}

// @f4 0x141738370  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkReferencedObject {
struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkReferencedObject(hkMemoryAllocator* allocator, uint32_t* reqNumInOut)
{
    uint32_t bytes = *reqNumInOut << 3;
    void* result = allocator->allocate(&bytes);
    *reqNumInOut = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkReferencedObject

// @f4 0x141738470  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface {
// hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkReferencedObject_hkbnpRagdollInterface

// @f4 0x1417386a0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_dtor {
// The heap every array's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkLocalFrame_hkContainerHeapAllocator_dtor(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_dtor

// @f4 0x141738700  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141738700)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_dtor

// @f4 0x141738760  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_hkbnpRagdollInterface {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};




namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141738760
template <>
hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_dtor_hkbnpRagdollInterface

// @f4 0x141738860  Havok/common/base/container/pointermap/hkpointermap.h:123
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}

// @f4 0x141738890  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbnpPhysicsInterface_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbnpPhysicsInterface_dtor

// @f4 0x1417388f0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpRagdollData_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hknpRagdollData_dtor

// @f4 0x141738950  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.h:30
namespace ns_hkbnpRagdollInterface_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbnpRagdollInterface_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbnpRagdollInterface_operator_new

// @f4 0x141738980  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.h:80
namespace ns_hknpRagdoll_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hknpRagdoll_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hknpRagdoll_operator_new

// @f4 0x1417389c0  Havok/behavior/physicsbridge/ragdoll/hkbnpRagdollInterface.h:30
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbnpRagdollInterface_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141738a10  Havok/common/base/container/array/hkarray.inl:583
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_operator_assign {

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141738a10
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_operator_assign

// @f4 0x141738ac0  Havok/common/base/types/hkrefptr.inl:73
namespace ns_hkRefPtr_hkbnpPhysicsInterface_operator_assign {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141738ac0)

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr {
    const hkRefObj* m_pntr;

    void hkRefPtr_hkbnpPhysicsInterface_operator_assign(const hkRefPtr& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call(hkRefPtr* a, const hkRefPtr& b) {
    a->hkRefPtr_hkbnpPhysicsInterface_operator_assign(b);
}
}   // namespace ns_hkRefPtr_hkbnpPhysicsInterface_operator_assign

// @f4 0x141738bc0
namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_hkbnpRagdollInterface {
// src: PC_PDB_2019 0x141738bc0

struct hkRefPtr {
    hkRefObj* m_pntr;
};

hkRefPtr* target(hkRefPtr* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_scalar_deleting_dtor_hkbnpRagdollInterface

// @f4 0x141738c30
namespace ns_hkbnpRagdollInterface_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollInterface_dtor(void* self);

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
    hkbnpRagdollInterface_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbnpRagdollInterface_scalar_deleting_dtor

// @f4 0x141738cc0  Havok/common/base/container/array/hkarray.inl:169
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void hkArrayBase_hkLocalFrame_clearAndDeallocate(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::hkArrayBase_hkLocalFrame_clearAndDeallocate(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}

// @f4 0x141738d20  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkReferencedObject_clearAndDeallocate {
typedef void* Element;
struct hkMemoryAllocator {
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkReferencedObject_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkReferencedObject_clearAndDeallocate(hkMemoryAllocator& alloc) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkReferencedObject_clearAndDeallocate

// @f4 0x141738d80  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_hkbnpRagdollInterface {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator&) (0x1414d6920); the declarations below are named after that copy's types.






// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}



// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hknpAction>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clearAndDeallocate_hkbnpRagdollInterface

// @f4 0x141738e50  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_expandOne {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_hkRefPtr_hkReferencedObject_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_expandOne

// @f4 0x141738eb0  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkLocalFrame_pushBack_hkbnpRagdollInterface {
// Havok hkArray storage: element pointer, element count, and capacity with its flags.
// src: reasoned name (Havok hkArray layout; capacityAndFlags & 0x3FFFFFFF is the capacity)
struct hkArrayStorage {
    uint64_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IArrayAllocator;

void hkArrayUtil_reserveMore(IArrayAllocator* allocator, hkArrayStorage* array, uint32_t itemSize);

static void CopyItem(void* destination, const void* source, int size)
{
    memcpy(destination, source, size);
}

// Appends one element, growing the storage when it is full.
// src: reasoned name (Havok hkArray push-back idiom)
void hkArrayPushBack(hkArrayStorage* array, IArrayAllocator* alloc, const uint64_t* t)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, 8);
    CopyItem(&array->data[array->size], t, 8);
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkLocalFrame_pushBack_hkbnpRagdollInterface

// @f4 0x141738f00  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkReferencedObject_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkReferencedObject_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkReferencedObject_pushBack(Allocator& alloc, const Element& t) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(alloc,this,sizeof(Element));
 ConstructWithCopy(data+count,1,t);
 ++count;
}
}   // namespace ns_hkArrayBase_hkReferencedObject_pushBack

// @f4 0x141738f50  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hkbnpRagdollInterface {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hkbnpRagdollInterface(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_reserve_hkbnpRagdollInterface

// @f4 0x141738fa0  Havok/common/base/container/array/hkarray.inl:65
namespace ns_hkArrayBase_hkReferencedObject_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkReferencedObject_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        hkArrayUtil_reserve(res, alloc, self, n, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkReferencedObject_reserveExactly

// @f4 0x141739030  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_hkbnpRagdollInterface {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::clear(void) (0x1414d6ba0); the declarations below are named after that copy's types.






// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::clear()
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefPtr_hkReferencedObject_clear_hkbnpRagdollInterface

// @f4 0x1417390e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141739140  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate {
struct hkMemoryAllocator
{
    virtual void v0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate();
};

void BufferStub::hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        hkMemoryAllocator *allocator = (hkMemoryAllocator *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417391a0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollInterface {
// An object whose reference count lives in the low half of the word at +8.
struct hkReferencedObject {
    virtual void Unk00();
    virtual void Unk08();
    virtual void getClassType();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct hkMemoryAllocator {
    virtual void Unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Deallocate(void* block, uint32_t size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray {
    hkReferencedObject** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_clearAndDeallocate_hkReferencedObject(PointerArray* array)
{
    hkReferencedObject** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        hkReferencedObject*& slot = items[i];
        hkReferencedObject* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbnpRagdollInterface

// @f4 0x1417392a0  Havok/common/base/container/array/hkarray.inl:119
namespace ns_hkArrayBase_hkReferencedObject_copyFromArray {
// Reviewed against this target independently: all instructions and virtual slots agree with local matched task-0837. Distinct address-specific target symbol retained.
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& hkArrayBase_hkReferencedObject_copyFromArray(hkMemoryAllocator&,const Array&);};
Array& Array::hkArrayBase_hkReferencedObject_copyFromArray(hkMemoryAllocator& alloc,const Array& a){if((capacity&0x3fffffff)<a.count){if(capacity>=0)alloc.Free(data,(capacity&0x3fffffff)*8);int bytes=a.count*8;data=(unsigned __int64*)alloc.AllocBytes(&bytes);capacity=bytes/8;}int n=a.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=a.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArrayBase_hkReferencedObject_copyFromArray

// @f4 0x141739360  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_expandOne {
extern "C" void hkArrayUtil_reserveMore(void* table, void* self, uint32_t stride);
extern "C" char hkContainerHeapAllocator_s_alloc[];

// One stored entry.
// src: reasoned name
struct Element {
    void* value;  // +0x00
};

// A counted array of entries.
// src: reasoned name
struct ElementArray {
    Element* data;    // +0x00
    int32_t count;    // +0x08
    int32_t capacity; // +0x0c
};

// Appends a cleared element and returns it.
// src: reasoned name
Element* AddElement(ElementArray* self)
{
    if (self->count == (self->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 8);
    Element* element = &self->data[self->count];
    if (element != NULL)
        element->value = 0;
    Element* result = &self->data[self->count];
    self->count = self->count + 1;
    return result;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_expandOne

// @f4 0x1417393c0  Havok/common/base/container/pointermap/hkpointermap.h:191
namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;







template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417393c0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};


typedef const hknpShape* ConstShapePtr;
typedef hknpShape* ShapePtr;

template hkResult hkPointerMap<ConstShapePtr, ShapePtr, hkContainerHeapAllocator>::get(ConstShapePtr key, ShapePtr* out) const;
}   // namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_get

// @f4 0x141739420  Havok/animation/physicsbridge/ragdoll/hknpRagdoll.inl:34
namespace ns_hknpRagdoll_getBoneIndexOfBody {

template <class T> struct hkArray {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int indexOf(const T& t) const {
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == t) return i;
		}
		return -1;
	}
};

class hknpRagdoll {
public:
	int getBoneIndexOfBody(hknpBodyId bodyId) const;
	uint64_t unk00[4];
	hkArray<hknpBodyId> m_bodyIds;
	uint64_t unk30[3];
	hkArray<int> m_boneToBodyMap;
};

// src: PC_PDB_2019 0x141739420
int hknpRagdoll::getBoneIndexOfBody(hknpBodyId bodyId) const
{
	const int bodyIndex = m_bodyIds.indexOf(bodyId);
	if (bodyIndex != -1) {
		for (int i = 0; i < m_boneToBodyMap.m_size; ++i) {
			if (m_boneToBodyMap.m_data[i] == bodyIndex) return i;
		}
	}
	return -1;
}
}   // namespace ns_hknpRagdoll_getBoneIndexOfBody

// @f4 0x141739570  Havok/common/base/container/pointermap/hkpointermap.h:179
namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_hasKey {
int hkMapBase_findKey_uint64(void* object, long long key);

struct Object {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey_uint64's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_hasKey(Object* object, bool* result, long long key)
{
    *result = hkMapBase_findKey_uint64(object, key) <= object->limit;
    return result;
}
}   // namespace ns_hkPointerMap_hknpShape_hknpShape_hkContainerHeapAllocator_hasKey

// @f4 0x141739640  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkLocalFrame_hkContainerHeapAllocator_pushBack

// @f4 0x1417396a0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_pushBack

// @f4 0x141739700  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (size < cap2) ? cap2 : size, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_reserve

// @f4 0x141739760  Havok/common/base/container/array/hkarray.h:347
namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_reserveExactly {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_hkReferencedObject_hkContainerHeapAllocator_reserveExactly(hkArray64* self, int32_t* res, int size) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, size, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_hkReferencedObject_hkContainerHeapAllocator_reserveExactly

// @f4 0x1417397b0  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hknpRagdoll_setAndDontIncrementRefCount(PackedRefObject* newObject);
};

// Points at newObject, first dropping one reference on the old object (deleting it on the last).
void PackedRefPointer::hkRefPtr_hknpRagdoll_setAndDontIncrementRefCount(PackedRefObject* newObject)
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject != newObject && oldObject->ownerCount)
    {
        long* word = reinterpret_cast<long*>(&oldObject->refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            oldObject->DeleteThis();
    }
    object = newObject;
}

// @f4 0x141739820  Havok/common/base/container/array/hkarray.inl:590
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_hkReferencedObject_hkContainerHeapAllocator_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}

// @f4 0x141739850  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hkLocalFrame_val {
struct Object
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkRefPtr_hkLocalFrame_val(const Object* object)
{
    return object->value;
}
}   // namespace ns_hkRefPtr_hkLocalFrame_val

// @f4 0x141739860  Havok/common/base/types/hkrefptr.inl:127
__int64 hkRefPtr_hknpRagdollData_val(const __int64* value)
{
    return *value;
}
