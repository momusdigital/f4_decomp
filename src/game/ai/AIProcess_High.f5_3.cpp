// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiPointer.h"

// @f4 0x140e5b050  game/ai/AIProcess_High.cpp:13572
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class BSPathingAvoidNodeArray;
class TESObjectCELL;
class TESWorldSpace;


// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject = 0) : pObject(apObject) { RefManager<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) { RefManager<T>::Acquire(pObject); }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pObject(arOther.get()) { RefManager<T>::Acquire(pObject); }
    ~BSTSmartPointer() { RefManager<T>::Release(pObject); }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew != pOld) {
            RefManager<T>::Acquire(pNew);
            pObject = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pObject; }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: RTTI (IMovementParameters: vftable, then the reference count at 08; as in the verified 0x1411daf60)
class IMovementParameters
{
public:
    IMovementParameters() : uiRefCount(0) {}
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    virtual ~IMovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual float GetAngleAcceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3& arMult) const;
    virtual unsigned int GetType() const;

    long uiRefCount;                                // 08
};

// src: RTTI (MovementParameters; 0x30 bytes, member names reasoned as in the verified 0x1411daf60)
class MovementParameters : public IMovementParameters
{
public:
    // src: reasoned (the game stores one value into all three rotation multipliers, then the four speeds in member order)
    MovementParameters(float afMaxRotationSpeedMult, float afMaxSpeed, float afAcceleration, float afDeceleration,
        float afAngleAcceleration)
        : MaxRotationSpeedMult(afMaxRotationSpeedMult, afMaxRotationSpeedMult, afMaxRotationSpeedMult), fMaxSpeed(afMaxSpeed),
          fAcceleration(afAcceleration), fDeceleration(afDeceleration), fAngleAcceleration(afAngleAcceleration) {}
    virtual ~MovementParameters();
    virtual float GetMaxSpeed() const;
    virtual float GetAcceleration() const;
    virtual float GetDeceleration() const;
    virtual float GetAngleAcceleration() const;
    virtual void GetRotationSpeedMult(NiPoint3& arMult) const;
    virtual unsigned int GetType() const;

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    NiPoint3 MaxRotationSpeedMult;                  // 10
    float fMaxSpeed;                                // 1c
    float fAcceleration;                            // 20
    float fDeceleration;                            // 24
    float fAngleAcceleration;                       // 28
};

// src: PC_PDB_2019 (BSPathingRequest: vftable, the reference count at 08, the default movement parameters at 100)
class BSPathingRequest
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    virtual ~BSPathingRequest();

    long uiRefCount;                                            // 08
    unsigned char pad010[0x100 - 0x10];
    BSTSmartPointer<IMovementParameters> spDefaultParameters;   // 100
};

// src: PC_PDB_2019 (PathingRequest : BSPathingRequest, 0x140 bytes)
class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();   // 0x14077b570

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned char pad108[0x140 - 0x108];
};

// src: PC_PDB_2019 (Pathing: the pathing singleton)
class Pathing
{
public:
    bool FindPointOnNavMesh(TESWorldSpace* apWorldSpace, TESObjectCELL* apCell, const NiPoint3& arPoint, float afRadius,
        NiPoint3* apResult);

    static Pathing* QInstance();   // src: reasoned name (the BSTSingletonSDM instance)
};

// The function-local static pinstanceS of BSTSingletonSDMBase<BSTSDMTraits<Pathing, ...> >::QInstancePtr() (src: data
// name), read through its placeholder because the checker binds only placeholders.
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
inline Pathing* Pathing::QInstance() { return BSTSingletonSDMBase_pinstanceS_Pathing; }

namespace BSRandom
{
    float Float0To1();   // 0x141b12ec0
}

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; parent cell at b8, OBJ_REFR at c0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;   // 0x14040f290
    // src: reasoned name. Q14: read through an inline accessor, the cell is loaded before the GetWorldSpace call that
    // follows it in the argument list, as in the game (a direct member read loads it after the call)
    TESObjectCELL* GetParentCell() const { return pParentCell; }

    unsigned char pad030[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // b8
    OBJ_REFR data;                // c0
    unsigned char pad0f0[0x110 - 0xf0];
};

// src: PC_PDB_2019 (Actor: uiFlags at 43c)
class Actor : public TESObjectREFR
{
public:
    void StopMoving(float afDelay);
    bool GetRider(NiPointer<Actor>& arspRider) const;
    bool IsPathingComplete() const;   // src: PC_PDB_2019 Actor::IsPathingComplete (no shared-map name)
    bool DidPathingFail() const;   // src: PC_PDB_2019 Actor::DidPathingFail (no shared-map name)
    float GetNormalizedSpeedFromMoveMode(bool abRunning, bool abSprinting) const;
    float GetNormalizedAcceleration() const;  // src: PC_PDB_2019 Actor::GetNormalizedAcceleration (no shared-map name)
    float GetNormalizedDeceleration() const;  // src: PC_PDB_2019 Actor::GetNormalizedDeceleration (no shared-map name)
    float GetNormalizedAngleAcceleration() const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& arspRequest, const NiPoint3& arGoal, TESObjectCELL* apCell,
        TESWorldSpace* apWorldSpace, float afGoalRadius, BSPathingAvoidNodeArray* apAvoidNodes, bool abFlag);
    bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest>& arspRequest);

    unsigned char pad110[0x43c - 0x110];
    unsigned int uiFlags;         // 43c
};

// src: PC_PDB_2019 (AIProcess, 0xe8 bytes: a private copy of the flag-only AIProcess.h, which declares no member functions)
class AIProcess
{
public:
    void ProcessClearMountPosition_High(Actor* apActor);
    void GetActorMountEntryPosition();   // src: PC_PDB_2019 AIProcess::GetActorMountEntryPosition (no shared-map name)
    void SetHorseMountEntryPosition(const NiPoint3& arPosition);
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);

    unsigned char pad[0xe8];
};

// src: PC_PDB_2019 0x140e5b050
void AIProcess::ProcessClearMountPosition_High(Actor* apActor)
{
    if (apActor->IsPathingComplete())
    {
        if (static_cast<bool>((apActor->uiFlags >> 2) & 1))
        {
            apActor->StopMoving(1.0f);
            NiPointer<Actor> sprider;
            if (apActor->GetRider(sprider))
                sprider->StopMoving(1.0f);
            AddToProcedureIndexRunning(apActor, 1);
        }
        else
        {
            NiPoint3 pointB;
            if (apActor->DidPathingFail())
            {
                // The call takes only this and its result is not used: the game then scales pointB as it stands.
                GetActorMountEntryPosition();
                // Q14: the position goes through a NiPoint3 copy (the game loads all three components before the adds)
                pointB = pointB * 1000.0f + NiPoint3(apActor->data.Location);
            }
            else
            {
                float fX = BSRandom::Float0To1();
                float fY = BSRandom::Float0To1();
                NiPoint3 direction(fX, fY, 0.0f);
                // Q14: normalised with the reciprocal on the left (the game multiplies 1/length by each component; the kit's
                // Unitize, x *= fRecip, gives the other operand order and registers)
                float fLength = direction.Length();
                if (fLength > 1e-06f)
                    direction = (1.0f / fLength) * direction;
                else
                    direction = NiPoint3(0.0f, 0.0f, 0.0f);
                float fDistance = BSRandom::Float0To1() * 2000.0f;
                if (fDistance < 1000.0f)
                    fDistance = 1000.0f;
                pointB = direction * fDistance + apActor->data.Location;
                Pathing::QInstance()->FindPointOnNavMesh(apActor->GetWorldSpace(), apActor->GetParentCell(), pointB, 500.0f, &pointB);
            }
            SetHorseMountEntryPosition(pointB);

            BSTSmartPointer<PathingRequest> sprequest(new PathingRequest());
            apActor->BuildRequest(sprequest, pointB, apActor->GetParentCell(), apActor->GetWorldSpace(), -1.0f, 0, false);
            float fSpeed = apActor->GetNormalizedSpeedFromMoveMode(false, false);
            BSTSmartPointer<MovementParameters> spparams(new MovementParameters(fSpeed,
                apActor->GetNormalizedSpeedFromMoveMode(false, false), apActor->GetNormalizedAcceleration(), apActor->GetNormalizedDeceleration(),
                apActor->GetNormalizedAngleAcceleration()));
            sprequest->spDefaultParameters = spparams;
            apActor->SetPathfindingGoal(sprequest);
        }
    }
    else if (static_cast<bool>((apActor->uiFlags >> 2) & 1))
    {
        apActor->StopMoving(1.0f);
        NiPointer<Actor> sprider;
        if (apActor->GetRider(sprider))
            sprider->StopMoving(1.0f);
        AddToProcedureIndexRunning(apActor, 1);
    }
}
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
