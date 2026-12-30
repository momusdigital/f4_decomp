#include "f4_common.h"

#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include <new>
#include <type_traits>

// src: PC_PDB_2019 GetControllingActor signature and reference-counted cleanup
template<class T>
class NiPointer
{
public:
    NiPointer() : pObject(nullptr) {}
    void Release()
    {
        if (pObject)
            pObject->DecRefCount();
    }

    T& operator*() const { return *pObject; }
    T* get() const { return pObject; }

private:
    T* pObject;
};

// src: MovementParameters vtable and the reference count used by its smart pointer
class IMovementParameters
{
public:
    IMovementParameters() : refCount(0) {}
    virtual ~IMovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual float GetAngleAcceleration() const;
    virtual void GetRotationSpeedMultiplier(NiPoint3&) const;
    virtual unsigned int GetType() const;

    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

// src: PC_PDB_2019 data symbol DefaultRotationSpeedMultS
extern NiPoint3 DefaultRotationSpeedMultS_AIProcess_High;

void* AllocateDefaultAlignedBytes(size_t size); // src: PC_PDB_2019

// src: reasoned acceleration values derived together from the controlling actor
struct MovementAcceleration
{
    explicit MovementAcceleration(const Actor* actor);

    float angular;
    float deceleration;
    float acceleration;
};

// src: MovementParameters vtable, class type symbol, and constructor stores
class MovementParameters : public IMovementParameters
{
public:
    MovementParameters(float speed, const MovementAcceleration& limits)
        : rotationSpeedMultiplier(DefaultRotationSpeedMultS_AIProcess_High),
          maxSpeed(speed),
          linearAcceleration(limits.acceleration),
          linearDeceleration(limits.deceleration),
          angularAcceleration(limits.angular)
    {}

    static unsigned int GetClassType();

    NiPoint3 rotationSpeedMultiplier;
    float maxSpeed;
    float linearAcceleration;
    float linearDeceleration;
    float angularAcceleration;
};

// src: BSTSmartPointerIntrusiveRefCount type in PC_PDB_2019 symbols
template<class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* object) { object->IncRef(); }
    static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};

// src: PC_PDB_2019 BSTSmartPointer layout and inferred intrusive ownership
template<class T, template<class> class RefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    explicit BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            RefCount<T>::Acquire(object);
    }

    template<class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& other) : pPtr(other.get())
    {
        if (pPtr)
            RefCount<T>::Acquire(pPtr);
    }

    void Release()
    {
        T* object = pPtr;
        if (object)
            RefCount<T>::Release(object);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (other.pPtr != previous)
        {
            if (other.pPtr)
                RefCount<T>::Acquire(other.pPtr);
            pPtr = other.pPtr;
            if (previous)
                RefCount<T>::Release(previous);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

private:
    T* pPtr;
};

// src: BSPathingRequest destructor symbol and observed movement parameter field
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void IncRef() { _InterlockedIncrement(&refCount); }
    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
    std::aligned_storage<0xf4, 1>::type pathingData;

public:
    BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> defaultParameters;
};

// src: PDB 1.10.155 bStop, with the preceding process data opaque
struct HighProcessData
{
    std::aligned_storage<0x579, 1>::type processData;
    bool bStop;
};

// src: PC_PDB_2019 Actor base subobjects through ActorState
struct ActorStateAccess
{
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState movementState;
};

inline ActorState& GetMovementState(Actor& actor)
{
    return reinterpret_cast<ActorStateAccess&>(actor).movementState;
}

// src: PC_PDB_2019 callee names
ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* process); // GetActorPackageThatIsRunning
bool Actor_GetControllingActor_NiPointer(Actor* actor, NiPointer<Actor>& controllingActor); // GetControllingActor
unsigned short ActorState_GetMoveModeForMaxSpeed(ActorState& state, unsigned char speed); // GetMoveModeForMaxSpeed
unsigned short ActorState_DoGetMoveMode(const ActorState& state); // DoGetMoveMode
bool ActorState_DoSetMoveMode(ActorState& state, unsigned short mode); // DoSetMoveMode
void Actor_GetCurrentPathingRequest(Actor* actor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& request);
float Actor_GetNormalizedSpeedFromMoveMode(const Actor* actor, bool, bool); // GetNormalizedSpeedFromMoveMode
float Actor_GetNormalizedAngleAcceleration(const Actor* actor); // GetNormalizedAngleAcceleration
// src: reasoned from the movement parameter fields these values initialize
float Actor_GetNormalizedDeceleration(const Actor* actor); // GetNormalizedDeceleration
float Actor_GetNormalizedAcceleration(const Actor* actor); // GetNormalizedAcceleration

inline MovementAcceleration::MovementAcceleration(const Actor* actor)
    : angular(Actor_GetNormalizedAngleAcceleration(actor)),
      deceleration(Actor_GetNormalizedDeceleration(actor)),
      acceleration(Actor_GetNormalizedAcceleration(actor))
{}

// src: reasoned movement mode and package flags
enum
{
    DefaultMoveMode = 0x40,
    PreservedMoveModes = 0xc00,
    PackageAlwaysRunBit = 13
};

// src: reasoned single-bit query on the actor package flag word
template<unsigned int Bit>
bool TestPackageFlag(unsigned int flags)
{
    return ((flags >> Bit) & 1u) != 0;
}

// src: PC_PDB_2019 0x140e3bc40
void AIProcess::SetActorsAnimation(Actor* apActor, int emovemode, bool abCheckAlwaysRun)
{
    if (!pHigh || pHigh->bStop)
        return;

    ActorPackage* package = AIProcess_GetActorPackageThatIsRunning(this);
    NiPointer<Actor> spactor;
    Actor_GetControllingActor_NiPointer(apActor, spactor);

    if (emovemode == -1)
        emovemode = DefaultMoveMode;

    if (abCheckAlwaysRun && package && TestPackageFlag<PackageAlwaysRunBit>(package->iModifiedPackageFlag))
        emovemode = ActorState_GetMoveModeForMaxSpeed(GetMovementState(*spactor), package->ucPreferredSpeed);

    unsigned short oldMoveMode = ActorState_DoGetMoveMode(GetMovementState(*spactor));
    ActorState_DoSetMoveMode(GetMovementState(*spactor),
                  static_cast<unsigned short>(emovemode | (oldMoveMode & PreservedMoveModes)));

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sppathRequest;
    Actor_GetCurrentPathingRequest(spactor.get(), sppathRequest);

    if (sppathRequest.get())
    {
        float speed = Actor_GetNormalizedSpeedFromMoveMode(spactor.get(), false, false);
        BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> parameters = sppathRequest->defaultParameters;
        if (parameters.get() && parameters->GetType() == MovementParameters::GetClassType())
        {
            auto* movement = static_cast<MovementParameters*>(parameters.get());
            Actor* controllingActor = spactor.get();
            float angleAcceleration = Actor_GetNormalizedAngleAcceleration(controllingActor);
            float deceleration = Actor_GetNormalizedDeceleration(controllingActor);
            float acceleration = Actor_GetNormalizedAcceleration(controllingActor);

            movement->maxSpeed = speed;
            movement->linearDeceleration = deceleration;
            movement->linearAcceleration = acceleration;
            movement->rotationSpeedMultiplier = DefaultRotationSpeedMultS_AIProcess_High;
            movement->angularAcceleration = angleAcceleration;
        }
        else
        {
            BSTSmartPointer<MovementParameters, BSTSmartPointerIntrusiveRefCount> movement(
                new MovementParameters(speed, MovementAcceleration(spactor.get())));
            BSTSmartPointer<IMovementParameters, BSTSmartPointerIntrusiveRefCount> replacementParameters(movement);
            sppathRequest->defaultParameters = replacementParameters;
            replacementParameters.Release();
            movement.Release();
        }
        parameters.Release();
    }

    sppathRequest.Release();
    spactor.Release();
}
