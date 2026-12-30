#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSFixedString.h"
#include "types/BGSProcedureTravelExecState.h"
#include "types/TESPackage.h"
#include "enums/PACKAGE_PROCEDURE_TYPE.h"

// src: PC_PDB_2019 0x1406d46e0

class Actor;
class AIProcess;
class BGSProcessParams;
class BGSProcedureFleeExecState;
class BSPathingRequest;
class TESIdleForm;
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;

enum DEFAULT_OBJECT
{
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the conversion, the dereference, the assignment
// of a pointer and getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pReleased = m_pObject;
            if (apObject) apObject->IncRefCount();
            m_pObject = apObject;
            if (pReleased) pReleased->DecRefCount();
        }
        return *this;
    }

    T* getPtr() const { return m_pObject; }

protected:
    T* m_pObject;
};

// src: PDB 1.10.155 (class, base, the constants, the destructor, IncRefCount, DecRefCount and QHandleEntryIndex)
class BSHandleRefObject : public NiRefObject
{
public:
    enum Constants
    {
        REFCOUNT_BITS = 10,
        REFCOUNT_MASK = 0x3ff,
        VALIDITY_BIT = 1,
        HANDLE_INDEX_MASK = 0x1fffff
    };

    virtual ~BSHandleRefObject();

    void IncRefCount();
    void DecRefCount();
    unsigned int QHandleEntryIndex() const;
};

// src: PDB 1.10.155 (the handle reference count's increment; no shared-map copy)
inline void BSHandleRefObject::IncRefCount()
{
    _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
}

// src: PDB 1.10.155 (the decrement, which deletes the object when no reference is left; no shared-map copy)
inline void BSHandleRefObject::DecRefCount()
{
    if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & REFCOUNT_MASK) == 0) DeleteThis();
}

// src: PDB 1.10.155 (the handle entry index kept above the count and the validity bit; no shared-map copy)
inline unsigned int BSHandleRefObject::QHandleEntryIndex() const
{
    return m_uiRefCount >> (REFCOUNT_BITS + VALIDITY_BIT);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface;

// src: PDB 1.10.155 (class template, the constants, member, QAge, QIndex, IsBitwiseNull, operator== and the static hNull;
// the handle manager's interface reads the protected members, so the debug data's labels imply its friend line)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum HandleBitfieldConstants
    {
        H_ARRAY_BITS = IndexBits,
        H_AGE_BITS = AgeBits,
        H_AGE_OFFSET = IndexBits,
        H_ARRAY_MASK = (1 << IndexBits) - 1,
        H_AGE_MASK = ((1 << IndexBits) - 1) << IndexBits
    };

    static const BSUntypedPointerHandle<IndexBits, AgeBits> hNull;

    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }
    operator unsigned int() const { return iBits; }

protected:
    template <class T, class Manager>
    friend class BSPointerHandleManagerInterface;

    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return !iBits; }

    unsigned int iBits;
};

// BSUntypedPointerHandle<21,5>::hNull (src: PDB 1.10.155), the null handle: a static member the shared map does not
// name, so it is read through its address.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (class template, base, the copy constructor, the constructor from the base handle and the assignments)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() : Handle() {}
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
    BSPointerHandle(const Handle& ahThat) : Handle(ahThat) {}

    const BSPointerHandle& operator=(const Handle& ahThat)
    {
        this->iBits = static_cast<unsigned int>(ahThat);
        return *this;
    }
    const BSPointerHandle& operator=(const BSPointerHandle& ahThat)
    {
        this->iBits = static_cast<unsigned int>(ahThat);
        return *this;
    }
};

// src: PDB 1.10.155 (class template, the nested class Entry with its constants, members, IsValid with its parameter aiAge, QAge
// and IsInUse)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        enum EntryBitfieldConstants
        {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC = 0x200000,
            IN_USE_BIT = 0x4000000
        };

        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & Handle::H_AGE_MASK; }
        unsigned int IsInUse() const { return iHandleEntryBits & IN_USE_BIT; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PDB 1.10.155 (class, base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle manager's table of
// entries: a class template's static the shared map does not name, so it is read through its address.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 0x14000ac90 (GetSmartPointer, the parameters aHandle and spSmartPointerOut); src: PDB 1.10.155
// (class template, the typedefs ObjectType, H and EntryType)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T> H;
    typedef typename Manager::Entry EntryType;

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut);
    // src: PC_PDB_2019 0x1400229c0 (CreateHandle for Actor, its parameter apObject)
    static H CreateHandle(T* apPtr);
    // src: PC_PDB_2019 0x1400234e0 (GetHandle for Actor, inlined here; its kept copy tests the pointer and the reference
    // count and returns hNull or CreateHandle; body as in the verified claim of 0x140d79580)
    static H GetHandle(T* apObject)
    {
        if (apObject && !(static_cast<BSHandleRefObject*>(apObject)->m_uiRefCount & BSHandleRefObject::REFCOUNT_MASK))
            return BSUntypedPointerHandle_21_5_hNull;
        return CreateHandle(apObject);
    }
};

// src: PC_PDB_2019 0x14000ac90 (the TESObjectREFR instance)
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
{
    if (!aHandle.IsBitwiseNull())
    {
        const unsigned int uiIndex = aHandle.QIndex();
        const unsigned int uiAge = aHandle.QAge();

        EntryType& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];

        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());

        // the entry must still be in use, of the handle's age, and the object must still name this entry
        if (!rEntry.IsValid(uiAge) ||
            static_cast<BSHandleRefObject*>(spSmartPointerOut)->QHandleEntryIndex() != uiIndex)
        {
            spSmartPointerOut = 0;
        }
    }
    else
    {
        spSmartPointerOut = 0;
    }

    return spSmartPointerOut != 0;
}

// src: PDB 1.10.155 (class template, base, the typedefs ObjectType and H, the constructor from a handle)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }

    BSPointerHandleSmartPointer& operator=(ObjectType* apObject)
    {
        NiPointer<ObjectType>::operator=(apObject);
        return *this;
    }
};

class IMovementInterface
{
public:
    virtual ~IMovementInterface();
    virtual void QLastGoalReached();
    virtual void QLastPathInterrupted();
    virtual void QCurrentPathParameter();
    virtual void IsPathing();
    virtual void IsMoving();
    virtual void GetCurrentRequest();
    virtual void GetCurrentPath();
    virtual void GetCurrentGoalAndRadius();
    virtual void GetDistanceToCurrentGoal();
    virtual void HasCurrentGoalAngle();
    virtual void CalculateAnticipatedLocation();
    virtual void CalculateAnticipatedLocationAndDirection();
    virtual void CalculateMaximumSpeedToFollowPath();
    virtual void unknown070();
    virtual void unknown078();
    virtual void FindClosestPointOnPath();
    virtual void GetDistanceToParameter();
    virtual void GetDistanceToStoppingPoint(float* pfDistanceRemaining);   // slot 18 (+0x90)
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void unknown010();
    virtual IMovementInterface* GetInterface(const BSFixedString& kInterfaceName);   // slot 3 (+0x18)
};

template <> class BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    MovementControllerNPC* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    MovementControllerNPC* pPtr;
};

class BSPathingRequest : public NiRefObject
{
};

template <> class BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSPathingRequest* pRequest = pPtr;
        if (pRequest && _InterlockedDecrement(reinterpret_cast<long*>(&pRequest->m_uiRefCount)) == 0)
            delete pRequest;
    }
    bool operator==(const BSTSmartPointer& kOther) const { return pPtr == kOther.pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator!() const { return pPtr == 0; }

    BSPathingRequest* pPtr;
};

class TESObjectCELL
{
public:
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual bool IsDead(bool abDead) const;   // slot 192 (+0x600)
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    float GetDistanceSqFromReference(const TESObjectREFR* pOtherRef, bool abUsePathingLocation, bool abUse3D, bool abIgnoreWater) const;

    uint8_t GetCurrentRequest[0xb8 - 0x30];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    uint8_t unknown100[0x8];      // 0x100
    unsigned short usRefScale;    // 0x108
    unsigned char eModelState;    // 0x10a
    bool bPredestroyed;           // 0x10b
    uint8_t unknown10c[0x4];
};

class AIProcess
{
public:
    bool SetupSpecialIdle(Actor& arActor, DEFAULT_OBJECT eIdleObject, TESIdleForm* pIdleForm, bool abFurniture, TESObjectREFR* pFurnitureRef);
    float GetEssentialDownTimer() const;          // src: PC_PDB_2019 callee name AIProcess::SetEssentialDownTimer; read here as the timer (no shared-map name)
    void SetEssentialDownTimer(float afTimer);    // src: PC_PDB_2019 AIProcess::SetEssentialDownTimer (no shared-map name)
    TESPackage* GetPackageThatIsRunning() const;    // src: PC_PDB_2019 AIProcess::GetPackageThatIsRunning (no shared-map name)
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738();
    virtual void unknown740();
    virtual void unknown748();
    virtual void unknown750();
    virtual void unknown758();
    virtual void unknown760();
    virtual void unknown768();
    virtual void unknown770();
    virtual void unknown778();
    virtual void unknown780();
    virtual void unknown788();
    virtual void unknown790();
    virtual void unknown798();
    virtual void unknown7a0();
    virtual void unknown7a8();
    virtual void unknown7b0();
    virtual void unknown7b8();
    virtual void unknown7c0();
    virtual void unknown7c8();
    virtual void unknown7d0();
    virtual void unknown7d8();
    virtual void unknown7e0();
    virtual void unknown7e8();
    virtual bool IsInCombat() const;   // slot 254 (+0x7f0)
    bool IsOverEncumbered() const;
    bool GetCurrentPathingRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& rspRequest) const;   // src: PC_PDB_2019 Actor::GetCurrentPathingSolution (no shared-map name)
    bool IsPathValid() const;   // src: PC_PDB_2019 Actor::IsPathingComplete (no shared-map name)
    bool IsPathingComplete() const;   // src: PC_PDB_2019 Actor::IsPathingComplete (the other overload; no shared-map name)
    bool DidPathingFail() const;   // src: PC_PDB_2019 Actor::DidPathingFail (no shared-map name)
    void SetLookAtTarget(const NiPoint3& krTargetLocation, float fXAngle, float fYAngle, float fZAngle);
    bool CanMove() const;
    const BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    void EndInterruptPackage(bool abStopDialogue);

    uint8_t unknown110[0x300 - 0x110];
    AIProcess* pCurrentProcess;   // 0x300
    uint8_t unknown308[0x10];
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
};

class BGSProcessParams
{
public:
    Actor* pActor;   // 0x0
    uint8_t QLastGoalReached[0x20];
    float fSeconds;   // 0x28
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    Actor& QActor() const { return *rParams.pActor; }
    float QSeconds() const { return rParams.fSeconds; }
    void SetNodeSucceeded();
};

struct RemoveInvalidRefs
{
    RemoveInvalidRefs(const BGSProcedureFleeExecState* pState) : pFleeState(pState) {}

    const BGSProcedureFleeExecState* pFleeState;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Predicate> void ConditionalRemove(const Predicate& krPredicate, bool abRemoveAll);
};

typedef BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> BSPathingRequestSmartPointer;

class BGSProcedureFleeExecState
{
public:
    uint8_t unknown000[0x8];
    const IAIWorldLocation* pLocation;
    BGSProcedureTravelExecState* pTravelExecState;
    BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> spRequest;
    NiPoint3 pFleePoint;
    float fFleeDist;
    float fFleeDestinationRadius;
    float fAvoidNodeRadius;
    float fDialogueTimer;
    float fMaxDistRemaining;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> AvoidRefsA;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTeleportDoor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefFleeTo;
    bool bFleeSucceeded;
    bool bUseDynamicGoalLocation;
    bool bForgetDeadThreats;
    bool bQuiet;
    bool bFaceFleeTarget;

    void ProcessHigh(BGSProcessContext& arContext, bool abRideHorse);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefFleeTo() const { return hRefFleeTo; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QTeleportDoor() const { return hTeleportDoor; }

protected:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetClosestAvoidedRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > kAvoidRef);
    void BuildPath(BGSProcessContext& arContext, bool abRideHorse);
    bool FindTeleportDoor(Actor* pActor, TESObjectREFR* pFleeToRef);
};

extern float real_3f800000;
extern float real_00800000;
extern float fAIDistanceRadiusMinLocation_uValue_str;
extern float fFleeDistanceInterior_uValue_str;
extern float fFleeDistanceExterior_uValue_str;
extern float real_7f7fffff;
extern float real_41a00000;
extern float real_3e800000;
extern double real_3fd0000000000000;
extern TESObjectREFR* pPlayer_2;
extern BSFixedString IMovementQueryPathFollowing_TypeString;


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

// src: PC_PDB_2019 ?NiMax@@YAMMM@Z (Gamebryo NiMath inline; kept copy 0x140313290)
inline float NiMax(float fA, float fB)
{
    return fA > fB ? fA : fB;
}
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefSmartPointer;

void BGSProcedureFleeExecState::ProcessHigh(BGSProcessContext& arContext, bool abRideHorse)
{
    Actor& rActor = arContext.QActor();
    AIProcess* pProcess = rActor.pCurrentProcess;
    if (!pProcess)
        return;

    AvoidRefsA.ConditionalRemove(RemoveInvalidRefs(this), false);

    if (rActor.IsOverEncumbered())
    {
        bFleeSucceeded = false;
        return;
    }


    RefSmartPointer pavoidRef(GetClosestAvoidedRef(BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(&rActor)));
    RefSmartPointer spfleeToRef(QRefFleeTo());
    RefSmartPointer spteleportDoor(QTeleportDoor());

    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spactorCurrentRequest;
    rActor.GetCurrentPathingRequest(spactorCurrentRequest);

    bool bCurrentRequest = spRequest && (spRequest == spactorCurrentRequest);   // Q14: the test is made three times below, so it is kept in a local (a register local, so the PDB does not list it)
    bool bPathingComplete = bCurrentRequest && rActor.IsPathingComplete();   // Q14: kept in a local for the two tests below (a register local, so the PDB does not list it)

    TESPackage* pRunningPackage = pProcess->GetPackageThatIsRunning();
    bool bEssentialDown = pRunningPackage && (pRunningPackage->ePROCEDURE_TYPE == PACKAGE_PROCEDURE_CUSTOM_FLEE);

    if (bFaceFleeTarget)
    {
        TESObjectREFR* pLookAtRef = spfleeToRef ? spfleeToRef : (TESObjectREFR*)pavoidRef;
        if (pLookAtRef)
            rActor.SetLookAtTarget(pLookAtRef->data.Location, real_00800000, real_3f800000, real_3f800000);
    }

    if (spfleeToRef ? (bPathingComplete && !spteleportDoor) : (!pavoidRef || (bCurrentRequest && bPathingComplete)))
    {
        if (!bFleeSucceeded)
            pProcess->SetupSpecialIdle(rActor, static_cast<DEFAULT_OBJECT>(0x35), 0, true, 0);
        bFleeSucceeded = true;
        arContext.SetNodeSucceeded();
        if (bEssentialDown)
            rActor.EndInterruptPackage(false);
        return;
    }

    if (bEssentialDown && pavoidRef)
    {
        float fFleeDistValue = fFleeDist;
        float fDistanceSq = pavoidRef->GetDistanceSqFromReference(&rActor, false, false, true);
        if (fDistanceSq > fFleeDistValue * fFleeDistValue)
        {
            rActor.EndInterruptPackage(false);
            return;
        }
    }

    if (fDialogueTimer >= 0.0f)
        fDialogueTimer -= arContext.QSeconds();

    float fFleeDistance = fFleeDist;
    TESObjectCELL* pParentCell = rActor.pParentCell;
    bool bEssentialReset = false;   // Q14: set when the essential-down timer restarts, tested further down (a register local, so the PDB does not list it)
    if (fFleeDistance <= fAIDistanceRadiusMinLocation_uValue_str)
    {
        if (pParentCell && (pParentCell->unknown040 & 1) != 0)
            fFleeDistance = fFleeDistanceInterior_uValue_str;
        else
            fFleeDistance = fFleeDistanceExterior_uValue_str;
    }

    float fdistanceRemaining = 0.0f;
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& rspMovementController = rActor.QMovementControllerNPC();
    IMovementInterface* pMovementInterface = rspMovementController->GetInterface(IMovementQueryPathFollowing_TypeString);
    if (bCurrentRequest && pMovementInterface)
        pMovementInterface->GetDistanceToStoppingPoint(&fdistanceRemaining);

    fMaxDistRemaining = NiMax(fMaxDistRemaining, fdistanceRemaining);

    if (bCurrentRequest && rActor.DidPathingFail())
    {
        BuildPath(arContext, abRideHorse);
        return;
    }

    if (pParentCell)
    {
        float fAvoidDistanceSq = real_7f7fffff;
        if (pavoidRef && !(bForgetDeadThreats && pavoidRef->IsDead(false)) && ((uint8_t)(pavoidRef->iFormFlags >> 11) & 1) == 0)
            fAvoidDistanceSq = rActor.GetDistanceSqFromReference(pavoidRef, false, false, true);

        if (spfleeToRef)
        {
            Actor* pFleeRefActor = (spfleeToRef)->cFormType == 0x41 ? (Actor*)(TESObjectREFR*)spfleeToRef : 0;
            if ((bForgetDeadThreats && spfleeToRef->IsDead(false)) || ((uint8_t)(spfleeToRef->iFormFlags >> 11) & 1) != 0 || (pFleeRefActor && (pFleeRefActor->IsInCombat() || !pFleeRefActor->CanMove())))
                // Q14: the null handle is written through the inline GetHandle(T*) (as at the other three sites), whose by-value
                // return slot the game reads back after its CreateHandle(0) call
                hRefFleeTo = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(0);
        }

        if (!pavoidRef || (fAvoidDistanceSq < fFleeDistance * fFleeDistance && !spteleportDoor))
        {
            float fEssentialTimer = pProcess->GetEssentialDownTimer();
            if (fEssentialTimer <= 0.0f)
            {
                fEssentialTimer = real_41a00000;
                bEssentialReset = true;
            }
            else
                fEssentialTimer -= arContext.QSeconds();
            pProcess->SetEssentialDownTimer(fEssentialTimer);

            if (bUseDynamicGoalLocation)
            {
                RefSmartPointer spfleeDest(QRefFleeTo());
                if (spfleeDest == pPlayer_2)
                    hRefFleeTo = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(0);
                else if (!spfleeDest)
                {
                    if (bEssentialReset)
                        FindTeleportDoor(&rActor, pavoidRef);
                    else
                        hTeleportDoor = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(0);
                }
            }

            if (!bCurrentRequest || rActor.IsPathingComplete() || fdistanceRemaining < fMaxDistRemaining * real_3fd0000000000000)
                BuildPath(arContext, abRideHorse);
            bFleeSucceeded = false;
        }
    }

    if (rActor.IsPathingComplete() || (!spteleportDoor && rActor.IsPathValid() && fdistanceRemaining < fMaxDistRemaining * 0.25f))   // 0.25f: the value of the game constant real_3e800000
    {
        RefSmartPointer spfleeDest(QRefFleeTo());
        if (spteleportDoor)
            BuildPath(arContext, abRideHorse);
        else if (spfleeDest == pPlayer_2)
            hRefFleeTo = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(0);
        else if (!spfleeDest || spRequest || rActor.GetDistanceSqFromReference(spfleeDest, false, false, true) <= fFleeDestinationRadius * fFleeDestinationRadius)
        {
            pProcess->SetupSpecialIdle(rActor, static_cast<DEFAULT_OBJECT>(0x35), 0, true, 0);
            bFleeSucceeded = true;
        }
        else
            BuildPath(arContext, abRideHorse);
    }
}
