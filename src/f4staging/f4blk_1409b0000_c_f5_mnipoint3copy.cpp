// src/f4staging/f4blk_1409b0000_c_f5_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1409bc0a0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_1409bc0a0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08 (name is a guess)
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};


class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{
public:
    // Slots 1 to 122 are not used here (placeholder names).
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual NiPoint3 GetLookingAtLocation() const;  // slot 123 (+0x3d8)
};

class Actor : public TESObjectREFR
{
public:
    bool IsPointInHeadingCone(const NiPoint3& arPoint, float afAngle) const;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy() : pPointer(0) {}
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};




class CombatState
{
public:
    bool GetTargetLastVisibleLocation(NiPoint3& arLocation) const;

    uint8_t uiUnknown00[0x26];        // not modelled
    bool bTargetVisible;              // +0x26 (name is a guess)
    uint8_t uiUnknown27[0x21];        // not modelled
    AITimeStamp TargetLastSeenTime;   // +0x48 (name is a guess)
};

template <class T>
class CombatFlagsT
{
public:
    // Tests one flag by its bit number (name is a guess).
    bool IsSet(int aiBit) const { return (((unsigned int)Flags >> aiBit) & 1) != 0; }
    void SetFlag(T aFlag) { Flags |= aFlag; }
    void ClearFlag(T aFlag) { Flags &= ~aFlag; }

    T Flags;  // +0x00
};

class CombatController;

// Layout and field names from the 2019 PC symbols.
class CombatAimController
{
public:
    enum PRIORITY : int {};

    virtual ~CombatAimController();

    uint64_t uiUnknown08;                     // CombatAimControllerBase, not modelled
    CombatController* pCombatController;      // +0x10
    NiPoint3 AimLocation;                     // +0x18
    BSPointerHandle<TESObjectREFR> hTarget;   // +0x24
    PRIORITY ePriority;                       // +0x28
    PRIORITY eCurrentPriority;                // +0x2C
    unsigned int uiOwnerID;                   // +0x30
    CombatFlagsT<int> Flags;                  // +0x34
};

class CombatController
{
public:
    uint8_t uiUnknown00[0x48];
    CombatState* pCombatState;                     // +0x48
    uint8_t uiUnknown50[0x18];
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    uint8_t uiUnknown70[0x48];
    CombatAimController* pCurrentAimController;    // +0xB8
    uint8_t uiUnknownC0[0xB8];
    NiPointer<Actor> spCachedAttacker;             // +0x178
    NiPointer<Actor> spCachedTarget;               // +0x180

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

extern float DAT_145ac7a08;            // current AI time
extern const NiPoint3 DAT_145c08da0;   // NiPoint3::ZERO
extern const float DAT_145a5d190;      // DEG_1 (one degree in radians)
extern SettingT<GameSettingCollection> fCombatViewDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatViewTargetLastSeenTimeLimit;
extern SettingT<GameSettingCollection> fCombatViewAngleThresholdMin;
extern SettingT<GameSettingCollection> fCombatViewAngleThresholdMax;

// True when a squared distance is within a range (src: reasoned; the game passes the range in before the
// distance call and squares it after, as an inline taking both values does).
inline bool IsWithinRange(float afDistanceSquared, float afRange) { return afDistanceSquared <= afRange * afRange; }

class CombatViewController
{
public:
    virtual ~CombatViewController();
    virtual void Update();

    uint64_t uiUnknown08;
    NiPoint3 ViewLocation;                 // +0x10 (name is a guess)
    CombatController* pCombatController;   // +0x20
    unsigned int uiUnknown28;
    CombatFlagsT<int> Flags;               // +0x2C
};

class CombatViewControllerStandard : public CombatViewController
{
public:
    virtual void Update();
};

// src: PC_PDB_2019 0x1409bc0a0
void CombatViewControllerStandard::Update()
{
    bool bHadLocation = Flags.IsSet(0);
    Flags.ClearFlag(1);
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
    if (pCombatController->pCombatState->bTargetVisible
        && IsWithinRange(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pPointer), fCombatViewDistanceThreshold.uValue.f))
    {
        ViewLocation = sptarget.pPointer->GetLookingAtLocation();
        Flags.SetFlag(1);
    }
    else
    {
        CombatAimController* pAimController = pCombatController->pCurrentAimController;
        if (pAimController)
        {
            bool bReady = !pAimController->Flags.IsSet(1);
            if (bReady && pAimController->Flags.IsSet(0) && !pAimController->Flags.IsSet(14) && !pAimController->Flags.IsSet(4))
            {
                ViewLocation = pAimController->AimLocation;
                Flags.SetFlag(1);
            }
        }
        else
        {
            NiPoint3 targetLocation = DAT_145c08da0;
            AITimeStamp lastSeenTime = pCombatController->pCombatState->TargetLastSeenTime;
            if (DAT_145ac7a08 - lastSeenTime.fTimeStamp < fCombatViewTargetLastSeenTimeLimit.uValue.f
                && pCombatController->pCombatState->GetTargetLastVisibleLocation(targetLocation)
                && !IsWithinRange(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, targetLocation), fCombatViewDistanceThreshold.uValue.f)
                && spattacker.pPointer->IsPointInHeadingCone(targetLocation, (bHadLocation ? fCombatViewAngleThresholdMax.uValue.f : fCombatViewAngleThresholdMin.uValue.f) * DAT_145a5d190))
            {
                ViewLocation = targetLocation;
                Flags.SetFlag(1);
            }
        }
    }
}
}   // namespace f4m_1409bc0a0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
