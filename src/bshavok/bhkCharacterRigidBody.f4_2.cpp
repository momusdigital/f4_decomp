// Functions of bshavok/bhkCharacterRigidBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <type_traits>
#include "BSTArray.h"
#include <new>

// @f4 0x141e1e9b0  bshavok/bhkCharacterRigidBody.cpp:268
class hknpBSWorld;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern "C" void hknpBSWorld_markForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForWrite(hknpBSWorld* world);
extern "C" void hknpBSWorld_unmarkForRead(hknpBSWorld* world);

class bhkWorldLock
{
public:
    explicit bhkWorldLock(hknpBSWorld* world) : m_world(world), m_mode(kWrite)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (m_world) {
                hknpBSWorld_markForWrite(m_world);
            }
        } else {
            m_world = nullptr;
            m_mode = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (m_world) {
            if (m_mode == kRead) {
                hknpBSWorld_unmarkForRead(m_world);
            } else {
                hknpBSWorld_unmarkForWrite(m_world);
            }
        }
    }

private:
    enum Mode { kRead, kWrite, kNone };
    hknpBSWorld* m_world;
    Mode m_mode;
};

template <unsigned Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    typedef BSTArrayHeapAllocator Storage;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        explicit AllocatorFunctor(Storage* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount,
                        uint32_t itemSize);
        void Deallocate();

    private:
        Storage* allocator;
    };
};

template <class T, class Heap>
class BSTArray : public Heap, public BSTArrayBase
{
public:
    uint32_t Add(const T& value)
    {
        BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            T* element = static_cast<T*>(this->data) + index;
            if (element) {
                ::new (element) T(value);
            }
        }
        return index;
    }
};

class hknpCharacterRigidBody;
class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody* body;
        hkVector4f velocity;
        float deltaTime;
    };

    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Storage> setLinearVelocity;
    };
};

class hknpCharacterRigidBody : public hkReferencedObject
{
public:
    void setLinearVelocity(const hkVector4f& velocity, const hkSimdFloat32& deltaTime, hkBool useAcceleration);

protected:
    hkUint8 m_bodyState[0x20 - sizeof(hkReferencedObject)];
    hknpBSWorld* m_world;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
public:
    hknpBSWorld* getWorld() const { return m_world; }
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* GetDeferredCommands() const { return m_deferredCommands; }

private:
    hkUint8 m_characterState[0xb0 - sizeof(hknpCharacterRigidBody)];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* m_deferredCommands;
};

class bhkCharacterRigidBody
{
public:
    void SetLinearVelocity(const hkVector4f& velocity, float deltaTime);

private:
    hkUint8 objectState[0x10];
    hkRefPtr<hknpBSCharacterRigidBody> spCharacter;
};

// src: PC_PDB_2019 0x141e1e9b0
void bhkCharacterRigidBody::SetLinearVelocity(const hkVector4f& arVel, float afTimeStep)
{
    hknpBSCharacterRigidBody* character = spCharacter;
    if (character) {
        const bhkWorldLock lock(character->getWorld());
        bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* deferred = character->GetDeferredCommands();
        if (deferred) {
            const bhkCharRigidBodyManager::SetCharRBLinVelCmd command = { character, arVel, afTimeStep };
            deferred->setLinearVelocity.Add(command);
        } else {
            character->setLinearVelocity(arVel, hkSimdFloat32(afTimeStep), false);
        }
    }
}
