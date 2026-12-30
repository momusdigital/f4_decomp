// Functions of shared/pathfinding/pathing/PathingLockData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include <new>
#include "NiRefObject.h"
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/ActorLockData.h"

// @f4 0x140779f40  shared/pathfinding/pathing/PathingLockData.cpp:102
namespace ns_PathingLockData_CanTraverse_bool {
class TESActorBase;
class Actor;
class PlayerCharacter;


template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


class TESForm
{
public:
    virtual ~TESForm();
    bool IsInitiallyDisabled() const { return (uiFormFlags >> 11) & 1; }

    char pad08[0x8];
    uint32_t uiFormFlags;
    char pad14[0xc];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetInaccessible() const;
    bool GetHasOwner() const;
    bool IsAnOwner(const Actor* apActor, bool abCheckFaction, bool abCheckCrime) const;
    bool GetMinUseDoor() const;
};

class Actor : public TESObjectREFR
{
public:
    TESActorBase* GetActorBase() const;
};

class PlayerCharacter
{
public:
    Actor* GetActorDoingPlayerCommand();
};

extern PlayerCharacter* pPlayer_2;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& ahHandle, NiPointer<TESObjectREFR>& aspObject);

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};


inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& ahHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, spResult);
    return spResult;
}

class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    long uiRefCount;
};

class PathingDoor : public BSPathingDoor
{
public:
    BSPointerHandle<TESObjectREFR> QDoor() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class ActorLockData
{
public:
    ActorLockData(Actor* apActor);
    ~ActorLockData();
    ActorLockData& operator=(const ActorLockData& arRhs);

    TESActorBase* pActorBase;
    char pad08[0x20];
};

class DoorLock
{
public:
    DoorLock();
    void SetFromDoorRef(TESObjectREFR* apDoor);
    bool CanActorUnlockDoorLock(const ActorLockData& aLockData, TESObjectREFR* apDoor, bool& arCrime) const;

    char pad00[0x40];
};

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& aspDoor, float& arRetCost, bool& arRetCommandMode) const = 0;

    char pad08[0x8];
};

class PathingLockData : public BSPathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor>& aspDoor, float& arRetCost, bool& arRetCommandMode) const;

    BSPointerHandle<Actor> hActor;
    mutable ActorLockData LockData;
    bool bRespectMinUse;
};

extern SettingT<INISettingCollection> fMinimalUsePathingCostSC;

class PathingDoorPointer
{
public:
    PathingDoorPointer(PathingDoor* apDoor) : pPtr(apDoor) { if (apDoor) _InterlockedIncrement(&apDoor->uiRefCount); }
    ~PathingDoorPointer()
    {
        if (_InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }
    PathingDoor* operator->() const { return pPtr; }

    PathingDoor* pPtr;
};

// src: PC_PDB_2019 0x140779f40
bool PathingLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor>& aspDoor, float& arRetCost, bool& arRetCommandMode) const
{
    bool bresult = false;
    if (aspDoor.pPtr)
    {
        PathingDoorPointer sppathingDoor(static_cast<PathingDoor*>(aspDoor.pPtr));
        NiPointer<TESObjectREFR> spdoor = GetRefSmartPointer(sppathingDoor->QDoor());
        NiPointer<Actor> spactor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
        if (spactor && spdoor && !spdoor->GetInaccessible() && !spdoor->IsInitiallyDisabled())
        {
            arRetCommandMode = pPlayer_2->GetActorDoingPlayerCommand() == spactor;
            bool bdummy = false;
            DoorLock tempDoorLock;
            tempDoorLock.SetFromDoorRef(spdoor);
            if (!LockData.pActorBase)
                LockData = ActorLockData(spactor);
            else
                LockData.pActorBase = spactor->GetActorBase();
            if (!(spdoor->GetHasOwner() && spdoor->IsAnOwner(spactor, true, false)) && !tempDoorLock.CanActorUnlockDoorLock(LockData, spdoor, bdummy))
            {
                bresult = false;
            }
            else
            {
                bresult = true;
                arRetCost = 1.0f;
                if (spdoor->GetMinUseDoor() && bRespectMinUse)
                    arRetCost = fMinimalUsePathingCostSC.uValue.f;
            }
        }
    }
    return bresult;
}
}   // namespace ns_PathingLockData_CanTraverse_bool

// @f4 0x14077a150  shared/pathfinding/pathing/PathingLockData.cpp:155
namespace ns_PathingLockData_Write {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();                  // 00
    // src: reasoned name (virtual slot 1: the 32-bit id that identifies the actor in a saved pathing stream)
    virtual uint32_t DoGetFormID() const;   // 01

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: RTTI (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);   // src: PC_PDB_2019 0x140023870
};

// src: reasoned name (looks an actor up by handle; a pointer that is not null carries one added reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSPathingStreamWrite; 8 bytes, a virtual table only)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();        // 00
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    // src: reasoned name (virtual slot 0a: writes one bool)
    virtual bool WriteBool(bool abValue);               // 0a
    // src: reasoned name (virtual slot 0b: writes one 32-bit value)
    virtual bool WriteUInt32(uint32_t auiValue);        // 0b
};

// src: PC_PDB_2019 (BSPathingLockData, the base of PathingLockData at 0)
// src: RTTI (Write is virtual slot 5)
class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();           // 00
    virtual void GetType(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Write(BSPathingStreamWrite& arStream) const = 0;   // 05

    uint64_t unk08;             // 08
};


// src: PC_PDB_2019 (PathingLockData; 0x48 bytes)
class PathingLockData : public BSPathingLockData
{
public:
    virtual void Write(BSPathingStreamWrite& arStream) const;

    BSPointerHandle<Actor> hActor;      // 10
    ActorLockData LockData;             // 18
    bool bRespectMinUse;                // 40
};

// src: PC_PDB_2019 0x14077a150
void PathingLockData::Write(BSPathingStreamWrite& arStream) const
{
    // Q14: the looked-up pointer is copied into a holder that owns the release; a holder with a destructor
    // handed straight to the lookup compiles to different code (the pointer is read from the stack again).
    BSScopedHandleRef<Actor> spactor(LookupActorByHandle(hActor));

    // Whether an actor follows, then the actor's id and whether the minimum use is respected.
    bool bHasActor = spactor != 0;
    arStream.WriteBool(bHasActor);
    if (bHasActor) {
        // Q14: the id is kept in a local; passing the call straight as the argument loads the stream's virtual
        // table before the id is fetched.
        uint32_t uiFormID = spactor->DoGetFormID();
        arStream.WriteUInt32(uiFormID);
        arStream.WriteBool(bRespectMinUse);
    }
}
}   // namespace ns_PathingLockData_Write
