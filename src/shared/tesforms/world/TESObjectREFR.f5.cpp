// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include <float.h>
#include <math.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include <stdlib.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "BSExtraData.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/TESRace.h"
#include "types/BGSLocationRefType.h"
#include "types/REFR_LOCK.h"
#include "types/INSTANCE_FILTER.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BGSSaveLoadGame.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSMultiBoundRoom.h"
#include "types/BSPortal.h"
#include "types/BGSKeyword.h"
#include "types/BaseExtraList.h"
#include "types/NiCamera.h"
#include "types/TESObjectCELL.h"
#include "types/BSAudioManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/ShaderReferenceEffect.h"

// @f4 0x1403ed0f0  shared/tesforms/world/TESObjectREFR.cpp:1451
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace ns_TESObjectREFR_InitItemImpl {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

#define V1(n) virtual void vf##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)

class Actor;
class TESFile;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TESActorBase;
class BGSLocation;
class MapMarkerData;

void *AllocateDefaultAlignedBytes(size_t size);

static __forceinline bool IsValid(const NiPoint3 &arPoint) {
    return _finite(arPoint.x) && _finite(arPoint.y) && _finite(arPoint.z) && !_isnan(arPoint.x) && !_isnan(arPoint.y) &&
           !_isnan(arPoint.z);
}

template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class TESFileArray;
class TESForm {
public:
    V10(0) V10(1)
    V1(20) V1(21)
    virtual void InitItemImpl();
    V1(23) V1(24) V1(25) V1(26) V1(27) V1(28) V1(29)
    V10(3)
    virtual void SetDelete(bool abDelete);
    V1(41) V1(42) V1(43) V1(44) V1(45) V1(46) V1(47) V1(48) V1(49)
    V10(5) V10(6) V10(7)
    virtual bool GetIgnoresDestructible();
    V1(81) V1(82) V1(83) V1(84) V1(85) V1(86) V1(87) V1(88) V1(89)
    V10(9) V10(10) V10(11) V10(12) V10(13)
    V1(140) V1(141) V1(142) V1(143) V1(144)
    virtual TESRace *GetVisualsRace();
    V1(146) V1(147) V1(148) V1(149)
    V10(15) V10(16) V10(17) V10(18)
    virtual TESObjectCELL *GetSaveParentCell();
    V1(191) V1(192) V1(193) V1(194) V1(195) V1(196) V1(197) V1(198) V1(199)
    V10(20) V10(21) V10(22) V10(23) V10(24) V10(25)
    virtual void InitEditorLocation();
    virtual void SetLifeState(int aState);

    TESFile *GetFile(int aiIndex);
    void SetDisabled(bool abDisabled);
    void SetDestructible(bool abVal);
    static TESForm *GetFormByNumericID(unsigned aiSearchID);
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsFlag9() const { return (iFormFlags >> 9) & 1; }
    bool IsFlag23() const { return (iFormFlags >> 23) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    TESFileArray* pad08;
    unsigned iFormFlags;
    unsigned iFormID;
    char pad18[2];
    unsigned char cFormType;
    char pad1b[5];
};

extern bool TESFile_GetMaster(const TESFile *self);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern void Actor_CalculateMount(Actor *self);
extern void Actor_SetNotShowOnStealthMeter(Actor *self, bool abShow);
extern bool TESObjectREFR_GetEnableStateInverse(TESObjectREFR *self);

class TESFile {
public:
    unsigned char GetCompileIndex();
};

class TESObjectDOOR : public TESForm {
public:
    char pad20[0x110];
    unsigned char flags;
};

class TESFullName {
public:
    V1(0) V1(1) V1(2) V1(3) V1(4) V1(5) V1(6) V1(7)
    virtual char *GetFullName();
};

class BGSLocation : public TESForm, public TESFullName {
public:
    static unsigned GetPluginLocData(ObjectRefHandle ahRef);
    void AddSpecialRef(TESObjectREFR *apRef);
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    bool GetUsesLeveledTemplate(unsigned aCheckFlags) const;
    void CalcTemplateForRef(TESObjectREFR *apRef, bool abSkipInit);
    bool GetFlag6() const { return (actorBaseFlags >> 6) & 1; }
    unsigned actorBaseFlags;
};

class TESBoundAnimObject : public TESForm {
public:
    char pad20[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {
};

class TESNPC : public TESActorBase {
public:
    float GetHeight(const TESObjectREFR *apRef, TESRace *apOverrideRace);
};

class BGSDestructibleObjectForm {
public:
    static bool IsDestructible(TESForm *apForm);
};

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR *apRef);
    void RemoveOverlapDataForRef(unsigned auiRefID);
    void AddOverlapDataForRef(TESObjectREFR *apRef);
};

class TESWorldSpace : public TESForm {
public:
    void AddMultiBoundRef(TESObjectREFR *apRef);
    char pad20[0x238];
    BGSLargeRefData largeRefData;
};

class TESObjectCELL : public TESForm {
public:
    bool GetHasLockList() const;
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    char pad20[0x20];
    unsigned short cellFlags;
    char pad42[0x86];
    TESWorldSpace *pWorldSpace;
};

class MultiBoundMarkerData {
public:
    MultiBoundMarkerData();
    static void *operator new(size_t bytes) { return AllocateDefaultAlignedBytes(bytes); }
    NiPoint3 halfExtents;
};

class MapMarkerData {
public:
    void SetLocationName(char *apName);
    char pad00[0x10];
    unsigned char flags;
};


class ExtraDataList {
public:
    void InitItem(TESForm *apOwner);
    void SetMultiBoundData(MultiBoundMarkerData *apData);
};

struct BSActiveGraphIfInactiveEvent;
struct BGSInventoryListEvent;

struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESForm *pObjectReference;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    virtual void InitItemImpl();

    ObjectRefHandle GetSpawnContainer() const;
    ObjectRefHandle GetEnableStateParent() const;
    ObjectRefHandle GetHandle();
    void AddReferenceItem(TESObjectREFR *apObject, int aiNumber);
    void MarkAsPickedUp();
    MultiBoundMarkerData *GetMultiBoundData();
    float GetScale() const;
    void SetScale(float afNewscale);
    REFR_LOCK *GetLock() const;
    void RemoveLock();
    bool HasLeveledCreatureCalced() const;
    bool HasLocationRefType(BGSLocationRefType *apType) const;
    void UpdateEnableStateChildrenFlagsRecursive();
    MapMarkerData *GetMapMarkerData();
    BGSLocation *GetCurrentLocation() const;
    TESWorldSpace *GetWorldspace();
    void UpdateCachedAttractFormFlag();
    void InitScripts();

    TESObjectCELL *GetParentCell() { return pParentCell ? pParentCell : GetSaveParentCell(); }
    bool GetStartsDead() const;

    char pad60[0x58];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padF0[0x10];
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
};

class Actor : public TESObjectREFR {
public:
    bool HasEditorLocation();
    ActorHandle GetActorHandle();
    void CalculateGuard();
    TESNPC *GetNPC() const;
    TESActorBase *GetActorBase() const;
};

inline bool TESObjectREFR::GetStartsDead() const {
    const Actor *pActor = cFormType == 0x41 ? static_cast<const Actor *>(this) : 0;
    if (pActor && iFormID != 7)
        return IsFlag9();
    if (IsFlag23())
        return true;
    return false;
}

enum PROCESS_TYPE {};

class ProcessLists {
public:
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
};


class VATS {
public:
    void InitVATSActor(Actor *apActor);
};

namespace BGSMod {
namespace Template {
class Items {
public:
    static bool CreateInstanceDataForReference(TESObjectREFR *apRef, const INSTANCE_FILTER *apInstanceFilter, bool abUseDefault);
};
}
}

namespace GamePlayFormulas {
float GetActorRunSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking, bool abSprinting);
}

namespace Workshop {
void InitWorkshopItem(TESObjectREFR &arRefr);
}

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        T *pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleInterface;

static __forceinline NiPointer<TESObjectREFR> LookupRefr(const ObjectRefHandle &ahHandle) {
    NiPointer<TESObjectREFR> spRefr;
    RefrHandleInterface::GetSmartPointer(ahHandle, spRefr);
    return spRefr;
}

extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern NiPoint3 NiPoint3_ZERO;
extern TESForm *pBoundMarker;
extern TESForm *pRoomMarker;
extern TESForm *pMapMarker;
extern Actor *TESObjectREFR_pPlayerRefr;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern BGSSaveLoadGame *pSaveLoadGame;
extern Actor *pPlayer_2;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
extern float bhkCharacterController_fGravFrictionDampSpeed;
extern float DEG_360_TESObjectREFR;

// src: PC_PDB_2019 0x1403ed0f0
void TESObjectREFR::InitItemImpl() {
    if (IsInitialized())
        return;
    if (data.pObjectReference && data.pObjectReference->IsDeleted())
        SetDelete(true);
    if (!IsValid(data.Location))
        static_cast<NiPoint3 &>(data.Location) = NiPoint3_ZERO;
    if (!IsValid(data.Angle))
        static_cast<NiPoint3 &>(data.Angle) = NiPoint3_ZERO;
    spExtraList->InitItem(this);
    NiPointer<TESObjectREFR> spspawncontref = LookupRefr(GetSpawnContainer());
    if (spspawncontref) {
        spspawncontref->AddReferenceItem(this, 1);
        MarkAsPickedUp();
    }
    TESForm *pBase = data.pObjectReference;
    if (pBase == pBoundMarker || pBase == pRoomMarker) {
        float fScale = (float)usRefScale / 100.0f;
        if (pBase && pBase->cFormType == 0x2d)
            fScale *= static_cast<TESNPC *>(pBase)->GetHeight(this, GetVisualsRace());
        if (fScale != 1.0f) {
            MultiBoundMarkerData *pData = GetMultiBoundData();
            if (!pData) {
                pData = new MultiBoundMarkerData;
                spExtraList->SetMultiBoundData(pData);
            }
            pData->halfExtents = NiPoint3(pData->halfExtents) * GetScale();
            SetScale(1.0f);
        }
        TESObjectCELL *pCell = GetParentCell();
        if (pCell && !pCell->IsInterior()) {
            TESWorldSpace *pWorld = pCell->pWorldSpace;
            if (pWorld)
                pWorld->AddMultiBoundRef(this);
        }
    }
    TESForm *pDoor = data.pObjectReference;
    if (pDoor && pDoor->cFormType == 0x20 && (static_cast<TESObjectDOOR *>(pDoor)->flags & 2) && GetLock())
        RemoveLock();
    BGSMod::Template::Items::CreateInstanceDataForReference(this, 0, true);
    Actor *pActor = cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
    if (pActor) {
        if (!pActor->HasEditorLocation())
            pActor->InitEditorLocation();
        if (pActor != TESObjectREFR_pPlayerRefr && GetStartsDead()) {
            pActor->SetLifeState(2);
            ProcessLists *pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            pLists->RemoveReference(pActor->GetActorHandle(), static_cast<PROCESS_TYPE>(3));
        }
        pActor->CalculateGuard();
        Actor_CalculateMount(pActor);
        Actor_SetNotShowOnStealthMeter(pActor, pActor->GetNPC() && pActor->GetNPC()->GetFlag6());
        TESActorBase *pActorBase = pActor->GetActorBase();
        if (pActorBase->GetUsesLeveledTemplate(0xffffffff) && !HasLeveledCreatureCalced() &&
            !pSaveLoadGame->IsFormUnloaded(iFormID))
            pActorBase->CalcTemplateForRef(this, true);
        Actor *pPlayer = pPlayer_2;
        if (pActor == pPlayer) {
            float fSpeed = GamePlayFormulas::GetActorRunSpeed(pPlayer, 0.0f, false, false);
            if (fSpeed > 0.0f)
                bhkCharacterController_fGravFrictionDampSpeed = fSpeed;
        }
        BSTSingletonSDMBase_pinstanceS_VATS->InitVATSActor(pActor);
    }
    TESFile *pFile = GetFile(-1);
    if (pFile && !TESFile_GetMaster(pFile)) {
        unsigned uiFormID = iFormID;
        if ((unsigned char)(uiFormID >> 24) != pFile->GetCompileIndex() || HasLocationRefType(0)) {
            TESForm *pForm = TESForm::GetFormByNumericID(BGSLocation::GetPluginLocData(GetHandle()));
            BGSLocation *pLocation = pForm && pForm->cFormType == 0x6b ? static_cast<BGSLocation *>(pForm) : 0;
            if (pLocation)
                pLocation->AddSpecialRef(this);
        }
    }
    bool bWasClear = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
    BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    NiPointer<TESObjectREFR> spenableParent = LookupRefr(GetEnableStateParent());
    if (spenableParent) {
        bool bInverse = TESObjectREFR_GetEnableStateInverse(this);
        if (bInverse)
            SetDisabled(!spenableParent->IsDisabled());
        else
            SetDisabled(spenableParent->IsDisabled());
    }
    UpdateEnableStateChildrenFlagsRecursive();
    if (!bWasClear)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    if (!data.pObjectReference || !data.pObjectReference->GetIgnoresDestructible())
        SetDestructible(BGSDestructibleObjectForm::IsDestructible(data.pObjectReference));
    float fTwoPi = DEG_360_TESObjectREFR;
    float fAngle = fmodf(data.Angle.z, fTwoPi);
    if (fAngle < 0.0f)
        fAngle += fTwoPi;
    data.Angle.z = fAngle;
    TESForm_SetInitialized(this, true);
    if (data.pObjectReference == pMapMarker) {
        MapMarkerData *pMarker = GetMapMarkerData();
        if (pMarker && (pMarker->flags & 8)) {
            BGSLocation *pLocation = GetCurrentLocation();
            if (pLocation)
                pMarker->SetLocationName(pLocation->GetFullName());
        }
    }
    if (this == pPlayer_2)
        iFormFlags &= 0xffdfffff;
    if (BGSLargeRefData::IsLargeRef(this) && GetFile(-1) && !TESFile_GetMaster(GetFile(-1))) {
        TESWorldSpace *pWorld = GetWorldspace();
        if (pWorld) {
            pWorld->largeRefData.RemoveOverlapDataForRef(iFormID);
            pWorld->largeRefData.AddOverlapDataForRef(this);
        }
    }
    REFR_LOCK *pLock = GetLock();
    if (pLock) {
        TESObjectCELL *pCell = pParentCell;
        if (pCell && pCell->IsInterior() && pCell->GetHasLockList())
            pLock->SetLocked(true);
    }
    Workshop::InitWorkshopItem(*this);
    UpdateCachedAttractFormFlag();
    InitScripts();
}
}   // namespace ns_TESObjectREFR_InitItemImpl
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("V1")
#pragma pop_macro("V10")

// @f4 0x1403fd150  shared/tesforms/world/TESObjectREFR.cpp:17034
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESObjectREFR_InitLeveledItems {
// Resolves the leveled items of a reference's base object when the reference is first initialised: an actor's
// default and sleep outfits and its instance leveled lists, then every leveled entry of the base object's container
// that the inventory does not already hold, calculated at the reference's level and added as leveled items.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

extern bool gbInitializing;   // gbInitializing

enum LeveledListAllBelowForce
{
    LLABF_NONE = 0
};


// Q14: the engine's array template over an allocator (iteration and ForEach as inline members)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void DestructItems(uint32_t auiStartIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->QBuffer()) + auiStartIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void InitialReserve(uint32_t auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> pIter = begin(), pEnd = end(); pIter != pEnd; ++pIter)
        {
            eResult = arFunctor(*pIter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

class TESBoundObject;
class TESObjectREFR;

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();
    void AdjustHealthPercent(float afHealth);

    uint64_t pOwnerForm;
    uint64_t pUnion;
    float fHealthPerc;   // 10
    uint32_t unk14;
    uint64_t unk18;
};

struct ContainerObject
{
    int iCount;                     // 00
    TESBoundObject* pObj;           // 08
    ContainerItemExtra* pItemData;  // 10
};

class TESContainer : public BaseFormComponent
{
public:
    ContainerObject** pContainerObjectA;   // 08
    uint32_t uiNumContainerObjects;        // 10
};

BaseFormComponent* TESForm_GetFormComponent_2(const TESForm* apForm, uint32_t auiType);   // TESForm::GetFormComponent

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
};

struct LEVELED_OBJECT_EXTRA
{
    uint64_t unk00;
};

struct CALCED_OBJECT
{
    TESForm* pForm;                                  // 00
    uint32_t uiCount;                                // 08
    uint64_t unk10;                                  // 10
    ContainerItemExtra ItemExtra;                    // 18
    BSScrapArray<LEVELED_OBJECT_EXTRA> ExtraA;       // 38
};

class TESLeveledList : public BaseFormComponent
{
public:
    void CalculateCurrentFormList(unsigned short ausLevel, unsigned short ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedA, LeveledListAllBelowForce aeForce, bool abFirst, INSTANCE_FILTER* apFilter, const char* apName);
};

class TESLevItem : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    TESLeveledList LeveledList;   // 68
};

class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*> OutfitItems;   // 20
};

class TESActorBaseData : public BaseFormComponent
{
public:
    unsigned short GetLevel() const;
};

class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0;
    uint64_t unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    TESLevItem* pDeathItem;   // 1f8
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8;
    BGSOutfit* pDefOutfit;     // 2b0
    BGSOutfit* pSleepOutfit;   // 2b8
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint64_t unk08;
    BSTArray<TESLevItem*>* pLeveledListA;   // 10
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryList
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BGSInventoryItem> DataA;   // 58
    uint64_t unk70;
    BSReadWriteLock DataLock;           // 78
};

// Q14: the read lock held for a scope
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class lambda_f5aeb87ce47e6d80026f2fe45e791488
{
public:
    unsigned short& icalclevel;
    TESObjectREFR* pThis;

    void operator()(TESLevItem* apLevItem) const;
};

class lambda_6ec201c2adb406eeed91e54e5ad0562b
{
public:
    const lambda_f5aeb87ce47e6d80026f2fe45e791488& calclistandaddifneeded;
    TESObjectREFR* pThis;

    BSContainer::ForEachResult TESObjectREFR_lambda_6ec201c2_operator_call(TESLevItem* apLevItem) const;
    BSContainer::ForEachResult operator()(TESLevItem* apLevItem) const { return TESObjectREFR_lambda_6ec201c2_operator_call(apLevItem); }
};

class lambda_d0eca7524bd4f51b826874015cd14ae7;

class TESObjectREFR : public TESForm
{
public:
    class AddOutfitFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);

        TESObjectREFR* pRef;
        BGSOutfit* pOutfit;
        unsigned short usLevel;
    };

    class FindLeveledItemObjectFunctor
    {
    public:
        explicit FindLeveledItemObjectFunctor(uint32_t auiFormID) : uiFormID(auiFormID), pObject(0), pStack(0), uiStackIndex(0xffffffff), uiCount(0) {}

        uint32_t uiFormID;          // 00
        TESBoundObject* pObject;    // 08
        void* pStack;               // 10
        uint32_t uiStackIndex;      // 18
        uint32_t uiCount;           // 1c
    };

    void InitLeveledItems();
    // Q14: the actor's base NPC
    TESNPC* QBaseNPC() const { return reinterpret_cast<TESNPC*>(data.pObjectReference); }
    TESNPC* GetActorNPC()
    {
        TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
        return pActor ? QBaseNPC() : 0;
    }
    unsigned short GetCalcLevel(bool abAdjustLevel) const;
    void AddObjectsAsLeveledItem(const BSScrapArray<CALCED_OBJECT>& arCalcedA, int aiLevItemID, BGSOutfit* apOutfit);

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    class TESObjectCELL* pParentCell;    // b8
    OBJ_REFR data;                       // c0
    LOADED_REF_DATA* pLoadedData;                   // f0
    BGSInventoryList* pInventoryList;    // f8
    ExtraDataList* spExtraList;          // 100
};

class lambda_d0eca7524bd4f51b826874015cd14ae7
{
public:
    BGSInventoryItem& rScratch;
    TESObjectREFR::FindLeveledItemObjectFunctor& findIt;
};

template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindLeveledItemObjectFunctor>(TESObjectREFR::FindLeveledItemObjectFunctor& arFunctor) const;

void TESContainer_ForEachContainerObject_lambda_d0eca752(const TESContainer* apContainer, lambda_d0eca7524bd4f51b826874015cd14ae7& arFunctor);   // TESContainer::ForEachContainerObject

enum
{
    FORM_NPC = 0x2b,
    FORM_LVLI = 0x38,
    FORM_ACHR = 0x41
};

// src: PC_PDB_2019 0x1403fd150
void TESObjectREFR::InitLeveledItems()
{
    gbInitializing = true;
    TESNPC* pActorData = GetActorNPC();
    unsigned short usLevel;
    if (pActorData)
        usLevel = pActorData->GetLevel();
    else
        usLevel = GetCalcLevel(true);
    unsigned short icalclevel = usLevel;

    lambda_f5aeb87ce47e6d80026f2fe45e791488 calclistandaddifneeded = { icalclevel, this };
    TESNPC* pNPC = GetActorNPC();
    if (pNPC)
    {
        AddOutfitFunctor add = { this, pNPC->pDefOutfit, icalclevel };
        if (add.pOutfit)
            add.pOutfit->OutfitItems.ForEach(add);
        add.pOutfit = pNPC->pSleepOutfit;
        if (add.pOutfit)
            add.pOutfit->OutfitItems.ForEach(add);

        TBO_InstanceData* pInstanceData = spExtraList->GetInstanceData();
        if (pInstanceData && pInstanceData->pLeveledListA)
        {
            lambda_6ec201c2adb406eeed91e54e5ad0562b addlist = { calclistandaddifneeded, this };
            pInstanceData->pLeveledListA->ForEach(addlist);
        }
    }

    uint32_t uiCount = 0;
    TESContainer* pContainer = data.pObjectReference ? static_cast<TESContainer*>(TESForm_GetFormComponent_2(reinterpret_cast<TESForm*>(data.pObjectReference), 'TNCC')) : 0;
    ContainerObject** ppObjects;
    if (pContainer)
    {
        uiCount = pContainer->uiNumContainerObjects;
        ppObjects = pContainer->pContainerObjectA;
    }
    else
        ppObjects = 0;

    for (uint32_t i = 0; i < uiCount; ++i)
    {
        ContainerObject* pEntry = ppObjects[i];
        TESForm* pObj = reinterpret_cast<TESForm*>(pEntry->pObj);
        if (!pObj)
            continue;
        ENUM_FORM_ID eType = static_cast<ENUM_FORM_ID>(pObj->cFormType);
        switch (eType)
        {
        case FORM_NPC:
            calclistandaddifneeded(static_cast<TESNPC*>(pObj)->pDeathItem);
            break;
        case FORM_LVLI:
        {
            FindLeveledItemObjectFunctor findIt(pObj->GetFormID());
            BGSInventoryList* pInventory = pInventoryList;
            if (pInventory)
            {
                BSAutoReadLock locker(pInventory->DataLock);
                pInventory->DataA.ForEach(findIt);
            }
            else
            {
                TESContainer* pBaseContainer = data.pObjectReference ? static_cast<TESContainer*>(TESForm_GetFormComponent_2(reinterpret_cast<TESForm*>(data.pObjectReference), 'TNCC')) : 0;
                if (pBaseContainer)
                {
                    lambda_d0eca7524bd4f51b826874015cd14ae7 find = { BGSInventoryItem::GetScratchItem(), findIt };
                    TESContainer_ForEachContainerObject_lambda_d0eca752(pBaseContainer, find);
                }
            }
            if (!findIt.pObject)
            {
                BSScrapArray<CALCED_OBJECT> calcobjA(16);
                static_cast<TESLevItem*>(pObj)->LeveledList.CalculateCurrentFormList(icalclevel, (unsigned short)abs(pEntry->iCount), calcobjA, LLABF_NONE, true, 0, 0);
                if (pEntry->pItemData && pEntry->pItemData->fHealthPerc != 1.0f)
                {
                    for (uint32_t j = 0; j < calcobjA.size; ++j)
                        calcobjA[i].ItemExtra.AdjustHealthPercent(pEntry->pItemData->fHealthPerc);
                }
                AddObjectsAsLeveledItem(calcobjA, pObj->GetFormID(), 0);
            }
            break;
        }
        }
    }

    gbInitializing = false;
}
}   // namespace ns_TESObjectREFR_InitLeveledItems
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140405810  shared/tesforms/world/TESObjectREFR.cpp:8809
namespace ns_TESObjectREFR_Set3DSimple {
class TBO_InstanceData;
class TESEffectShader;
class TESBoundObject;
class TESObjectREFR;


// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};



// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    void SetRoom(BSMultiBoundRoom* apRoom);
    void SetPortal(BSPortal* apPortal);
    float GetCurrentCharge() const;

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};



// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void RecreateSubsegmentDamage(const TESObjectREFR& arRef, bool abForce) const;
};

// src: PC_PDB_2019 (MagicSystem::CastingType)
namespace MagicSystem
{
enum CastingType
{
    kConstantEffect = 0,
    kFireAndForget = 1,
    kConcentration = 2,
    kScroll = 3
};
}

// src: PC_PDB_2019 (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    char pad000[0x28];
    TESEffectShader* pEffectShader;
};

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    char pad000[0xb0];
    TESEffectShader* pEnchantEffect;
    char pad0b8[0x88];
    BGSReferenceEffect* pEnchantVisuals;
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void Unk270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void Unk290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual void GetSpellType();
    virtual void SetCastingType();
    virtual MagicSystem::CastingType GetCastingType() const;

    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (EnchantmentItem)
class EnchantmentItem : public MagicItem
{
};

class TESForm;

// src: PC_PDB_2019 (TESEnchantableForm)
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtraList);
};

// src: PC_PDB_2019 (ReferenceEffect)
class ReferenceEffect
{
public:
    template <class T, class E>
    static E* InstantiateTransientHitEffect(TESObjectREFR* apTarget, T* apEffect, float afDuration, TESObjectREFR* apAggressor, bool abFaceTarget,
                                            bool abAttachToCamera, NiAVObject* apAttachRoot, bool abInterfaceEffect);
};

// src: PC_PDB_2019 (TESForm)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk190();
    virtual void Unk198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk260();
    virtual void Unk268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk380();
    virtual void Unk388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual bool DetachHavok(NiAVObject* ap3D);
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// The handle object, event sinks and animation graph holder of a reference.
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad028[0x28];
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    float Angle[4];
    float Location[4];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectCELL;
class BGSInventoryList;
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase
{
public:
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    void Set3DVerySimple(NiAVObject* ap3D);

protected:
    void NotifyObstacleManagerOn3DChange(NiAVObject* ap3D);
    void UpdateDynamicNavmesh(bool abHas3D);

public:
    char pad058[0x60];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    char pad0e8[0x8];
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueHavokDetach(TESObjectREFR* apRef);
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
};

namespace PowerArmor
{
void HandleFurniture3DLoad(TESObjectREFR& arRef);
}

// PowerArmor::GetPipboyLightOverrideKeyword.
BGSKeyword* PowerArmor_GetFurnitureKeyword();

// The room and portal markers.
extern TESBoundObject* pRoomMarker;
extern TESBoundObject* pPortalMarker;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
// The length of the enchantment shader.
extern const float real_bf800000;
// The reference whose 3D is being set up on this thread, and that 3D.
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;

// src: PC_PDB_2019 0x140405810
void TESObjectREFR::Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks)
{
    NotifyObstacleManagerOn3DChange(ap3D);
    if (!ap3D)
    {
        if (data.pObjectReference == pRoomMarker)
            spExtraList->SetRoom(0);
        else if (data.pObjectReference == pPortalMarker)
            spExtraList->SetPortal(0);
    }

    NiAVObject* pOld3D = 0;
    if (this == TESObjectREFR_pBackgroundLoadingRef)
        pOld3D = TESObjectREFR_pBackgroundLoading3D;
    else if (pLoadedData)
        pOld3D = pLoadedData->m_spData3D;
    if (pOld3D && pOld3D != ap3D)
    {
        if (abQueue3DTasks)
            TaskQueueInterface_pInstance->QueueHavokDetach(this);
        else
            DetachHavok(0);
    }

    Set3DVerySimple(ap3D);
    UpdateDynamicNavmesh(ap3D != 0);

    if (abQueue3DTasks)
    {
        TaskQueueInterface_pInstance->QueueAttachEnchantmentVisuals(this);
    }
    else if (Get3D())
    {
        EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(reinterpret_cast<TESForm*>(data.pObjectReference), spExtraList);
        if (pEnchantment && (pEnchantment->GetCastingType() == MagicSystem::kConstantEffect || spExtraList->GetCurrentCharge() != 0.0f))
        {
            EffectSetting* pEffect = pEnchantment->GetAVEffect();
            if (pEffect)
            {
                TESEffectShader* pShader = pEffect->pEnchantVisuals ? pEffect->pEnchantVisuals->pEffectShader : pEffect->pEnchantEffect;
                if (pShader)
                    ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(this, pShader, real_bf800000, 0, false, false, 0, false);
            }
        }
    }

    if (spExtraList->HasType(0x35))
    {
        BGSObjectInstanceExtra* pInstance = reinterpret_cast<BGSObjectInstanceExtra*>(spExtraList->GetByType(0x35));
        if (pInstance)
            pInstance->RecreateSubsegmentDamage(*this, false);
    }

    if (ap3D && HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
        PowerArmor::HandleFurniture3DLoad(*this);
}
}   // namespace ns_TESObjectREFR_Set3DSimple

// @f4 0x1404064a0  shared/tesforms/world/TESObjectREFR.cpp:7352
namespace ns_TESObjectREFR_InitHavokForPrimitiveTrigger {
extern __declspec(thread) unsigned etMemContextS; // thread memory context

struct MemoryContextScope
{
    unsigned previous;
    MemoryContextScope(unsigned current) : previous(etMemContextS) { etMemContextS = current; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags
{
    TRIGGER_BODY_FLAG = 0x10
};

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hkUint32 m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkFlags<hknpBodyFlags, hkUint32> m_flags;
    hkReal m_collisionLookAheadDistance;
    const char* m_name;
    hkUlong m_userData;
    hkVector4f m_position;
    hkVector4f m_orientation;
    hkUlong m_spuFlags;
    hkReferencedObject* m_localFrame;
};

struct hknpMaterial
{
    hknpMaterial();
    void synchronizeFlags();

    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUFloat8 m_triggerManifoldTolerance;
    char materialState[0x3e];
};

class hknpMotionCinfo
{
  public:
    unsigned short m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
        m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity, m_angularVelocity;
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo*, int);
};
class EngineAllocated
{
  public:
    // The caller tests for null before invoking each constructor.
    static void* operator new(size_t n) throw() { return MemoryManager::Instance().Allocate(n, 0, false); }
};
class hknpPhysicsSystemData : public hkReferencedObject
{
  public:
    hknpPhysicsSystemData();

    hkArray<hknpMaterial> m_materials;
    hkArray<char> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<char> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
    const char* m_name;
};

class bhkPhysicsSystem : public EngineAllocated
{
  public:
    bhkPhysicsSystem(hknpPhysicsSystemData& data);
    char systemState[0x28];
};

struct bhkWorld;
struct NiAVObject;

class bhkNPCollisionObject : public EngineAllocated
{
  public:
    bhkNPCollisionObject(unsigned, bhkPhysicsSystem&);
    hknpBodyId GetBodyId() const;
    struct Methods
    {
        void* destroy;
        void (*DeleteThis)(bhkNPCollisionObject*);
        void* objectMethods[38];
        void (*SetSceneObject)(bhkNPCollisionObject*, NiAVObject*);
        void* bodyMethods[4];
        void (*CreateInstance)(bhkNPCollisionObject*, bhkWorld*);
        void (*SetWorld)(bhkNPCollisionObject*, bhkWorld*);
    }* methods;
    long refCount;
    NiAVObject* sceneObject;
    char collisionState[0x30 - 0x18];
};

struct hknpEventHandlerInput;
struct hknpEvent;
namespace ActiveTriggers
{
void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);
}
struct hknpEventSignal;
class hknpWorld
{
};
struct hknpBSWorld : hknpWorld
{
};
struct bhkWorld
{
    char state[0x60];
    hknpBSWorld* world;
};
class NiExtraData : public EngineAllocated
{
    char state[24];
};
struct BSXFlags : NiExtraData
{
    BSXFlags(int);
    unsigned flags;
    unsigned reserved;
};
class NiObjectNET
{
};
struct NiAVObject : NiObjectNET
{
    char transform[0x6c];
    float scale;
};
struct NiUpdateData
{
    float time;
    NiCamera* camera;
    unsigned flags, renderObjects, fadeNodeDepth;
    NiUpdateData() : time(0), camera(0), flags(0), renderObjects(0), fadeNodeDepth(0) {}
};

struct BGSPrimitive
{
    enum PrimitiveType
    {
        None,
        Box,
        Sphere
    };
    void* methods;
    PrimitiveType eType;
    NiPoint3 Radii;
};
struct CollisionData
{
    unsigned layer;
};
class hknpConvexShape : public hknpShape
{
  public:
    struct BuildConfig
    {
        char settings[56];
        BuildConfig();
    };
};

// The primary virtual table supplies Get3D at slot 140.
struct ReferenceMethods
{
    void* baseMethods[140];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
static inline ReferenceMethods* GetMethods(TESObjectREFR* ref)
{
    return *reinterpret_cast<ReferenceMethods**>(ref);
}
extern float fBS2HkScaleSC_TESObjectREFR; // World units to physics units.
extern hkVector4f g_vectorfConstants_2_m128_f32_0;

extern double real_3ff0000000000000;
extern BGSPrimitive* ExtraDataList_GetPrimitive(const ExtraDataList*);
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*);
extern void TESObjectREFR_SetScale(TESObjectREFR*, float);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern hknpConvexShape* hknpConvexShape_createFromHalfExtents(const hkVector4f&, float, const hknpConvexShape::BuildConfig&);
class hknpSphereShape : public hknpConvexShape
{
};
extern hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f&, float);
extern CollisionData* ExtraDataList_GetCollisionData(const ExtraDataList*);
extern bool NiObjectNET_AddExtraData(NiObjectNET*, NiExtraData*);
// Event type zero selects the contact signal.
extern hknpEventSignal& hknpWorld_getEventSignal_hknpBodyId(hknpWorld*, int, hknpBodyId);
typedef void (*ContactHandler)(const hknpEventHandlerInput&, const hknpEvent&);
// The signal passes the same two-argument callback to both subscription operations.
extern bool hkSignal2_hasSubscription(hknpEventSignal*, void*, ContactHandler);
// The subscription slot returned here is unused.
extern void* hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(hknpEventSignal*, ContactHandler, const char*);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld*);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld*);
struct WorldLock
{
    enum Mode
    {
        Read,
        Write,
        None
    };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            world = owner->world;
            if (world)
                hknpBSWorld_markForWrite(world);
        }
        else
        {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock()
    {
        if (world)
        {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// The shared class lacks this method. The first argument is the reference used for Get3D.
// src: PC_PDB_2019 0x1404064a0
void InitHavokForPrimitiveTrigger(TESObjectREFR* self)
{
    MemoryContextScope context(50);
    BGSPrimitive* primitive = ExtraDataList_GetPrimitive(self->spExtraList.pPtr);
    if (!self->pParentCell)
        return;
    bhkWorld* world = TESObjectCELL_GetbhkWorld(self->pParentCell);
    if (!world || !primitive)
        return;
    TESObjectREFR_SetScale(self, 1.0f);
    GetMethods(self)->Get3D(self)->scale = (float)fabs(real_3ff0000000000000);
    NiUpdateData UpdateData;
    NiAVObject_Update(GetMethods(self)->Get3D(self), UpdateData);
    hknpShape* shape = 0;
    bool box = false;
    {
        MemoryContextScope shapeContext(55);
        const NiPoint3& bounds = primitive->Radii;
        if (primitive->eType == BGSPrimitive::Box && bounds.x > 0.0f && bounds.y > 0.0f && bounds.z > 0.0f)
        {
            hkVector4f halfExt;
            const NiPoint3& radii = primitive->Radii;
            halfExt(0) = radii.x * fBS2HkScaleSC_TESObjectREFR;
            halfExt(1) = radii.y * fBS2HkScaleSC_TESObjectREFR;
            halfExt(2) = radii.z * fBS2HkScaleSC_TESObjectREFR;
            halfExt(3) = 0;
            shape = hknpConvexShape_createFromHalfExtents(halfExt, 0.01f, hknpConvexShape::BuildConfig());
            box = true;
        }
        else if (primitive->eType == BGSPrimitive::Sphere && bounds.x > 0.0f)
        {
            shape = hknpSphereShape_createSphereShape(g_vectorfConstants_2_m128_f32_0, primitive->Radii.x * fBS2HkScaleSC_TESObjectREFR);
        }
        if (!shape)
            shape = hknpSphereShape_createSphereShape(g_vectorfConstants_2_m128_f32_0, fBS2HkScaleSC_TESObjectREFR);
    }
    CollisionData* collision = ExtraDataList_GetCollisionData(self->spExtraList.pPtr);
    hknpPhysicsSystemData* systemData = new hknpPhysicsSystemData;
    hknpBodyCinfo& body = systemData->m_bodyCinfos.expandOne();
    body.m_collisionFilterInfo = (collision ? collision->layer : 22) | 0x50000;
    body.m_motionId = hknpMotionId::invalid();
    body.m_shape = shape;
    body.m_flags.orWith(TRIGGER_BODY_FLAG);
    body.m_materialId = hknpMaterialId(systemData->m_materials.getSize());
    hknpMaterial& material = systemData->m_materials.expandOne();
    material.m_triggerType = 1;
    if (!box || NiPoint3::ZERO.x != self->data.Angle.x || NiPoint3::ZERO.y != self->data.Angle.y ||
        NiPoint3::ZERO.z != self->data.Angle.z)
    {
        material.m_triggerType = 2;
        material.m_triggerManifoldTolerance = 0.1f;
    }
    material.synchronizeFlags();
    systemData->m_referencedObjects.pushBack(shape);
    shape->removeReference();
    bhkPhysicsSystem* system = new bhkPhysicsSystem(*systemData);
    systemData->removeReference();
    {
        MemoryContextScope flagContext(60);
        BSXFlags* flags = new BSXFlags(2);
        NiObjectNET_AddExtraData(GetMethods(self)->Get3D(self), flags);
    }
    MemoryContextScope objectContext(65);
    bhkNPCollisionObject* object = new bhkNPCollisionObject(0, *system);
    object->methods->SetSceneObject(object, GetMethods(self)->Get3D(self));
    object->methods->SetWorld(object, world);
    WorldLock lock(world);
    hknpBSWorld* physicsWorld = world->world;
    hknpEventSignal& event = hknpWorld_getEventSignal_hknpBodyId(physicsWorld, 0, object->GetBodyId());
    if (!hkSignal2_hasSubscription(&event, 0, ActiveTriggers::ContactEvent))
        hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(&event, ActiveTriggers::ContactEvent, "TrapListener");
}
}   // namespace ns_TESObjectREFR_InitHavokForPrimitiveTrigger

// @f4 0x140416dc0  shared/tesforms/world/TESObjectREFR.cpp:14823
namespace ns_TESObjectREFR_lambda_95acb38f_operator_call {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a rotation, a position and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// it is only made from a pointer that was found, so it drops the reference without a null test)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}


// src: PC_PDB_2019 0x141ac9a70 (BSAudioManager::QPlatformInstance)
BSAudioManager& BSAudioManager_QInstance();
// src: PC_PDB_2019 0x140416b50 (`anonymous namespace'::StartLoopingSoundOnRefr)
void StartLoopingSoundOnRefr(TESObjectREFR& arRef, uint16_t usFlags);
// src: PC_PDB_2019 0x140416d10 (`anonymous namespace'::StopLoopingSoundOnRefr)
void StopLoopingSoundOnRefr(TESObjectREFR& arRef, uint16_t usFlags);
extern const uint16_t uiDefaultReferenceSoundFadeTimeMS_uValue_str;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace RefrAudioUtils
{
    // src: PC_PDB_2019 (RefrAudioUtils::RefrLoopingSoundEntry)
    // src: reasoned name (the members: the distance at which the sound plays, and whether it is playing)
    class RefrLoopingSoundEntry
    {
    public:
        uint64_t unk00;             // 00
        uint64_t unk08;             // 08
        float fMaxDistanceSq;       // 10
        bool bPlaying;              // 14
    };
}

// src: PC_PDB_2019 (BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/World/TESObjectREFR.cpp; it captures nothing)
struct lambda_95acb38feef556d7018db3c4fdc1d21f
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
        const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const;
};

// src: PC_PDB_2019 0x140416dc0
// Starts or stops the looping sound of one reference by the listener's distance; a reference that is gone is
// marked for removal from the table.
BSContainer::ForEachResult lambda_95acb38feef556d7018db3c4fdc1d21f::operator()(BSPointerHandle<TESObjectREFR>& aRefHndl,
    const BSTSmartPointer<RefrAudioUtils::RefrLoopingSoundEntry>& arEntry, bool& arRemove) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where the
    // reference was found; one owning holder filled at the top tests the pointer again before the release and
    // moves the removal block.
    NiPointer<TESObjectREFR> spfound(LookupRefByHandle(aRefHndl));
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spref(spfound);
        // How far the listener is from the reference, squared.
        float fDistanceSq = BSAudioManager_QInstance().GetListenerDistanceSq(spref->location);
        if (arEntry->bPlaying && fDistanceSq > arEntry->fMaxDistanceSq) {
            // Out of range: stop the sound.
            StopLoopingSoundOnRefr(*spref, uiDefaultReferenceSoundFadeTimeMS_uValue_str);
            arEntry->bPlaying = false;
        } else if (!arEntry->bPlaying && fDistanceSq <= arEntry->fMaxDistanceSq) {
            // Back in range: start the sound again.
            StartLoopingSoundOnRefr(*spref, 0);
            arEntry->bPlaying = true;
        }
    } else {
        // The reference no longer exists: drop its entry.
        arRemove = true;
    }
    // Go on with the next entry.
    return BSContainer::kContinue;
}
}   // namespace ns_TESObjectREFR_lambda_95acb38f_operator_call

// @f4 0x14041a500  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_RefrAudioUtils {
namespace RefrAudioUtils {
struct RefrLoopingSoundEntry {
  long refCount;
  const BGSSoundDescriptorForm *pSound;
  float MaxDistSq;
  bool Active;
  static void operator delete(void *value) { MemoryManager::Instance().Deallocate(value, false); }
};
}
using RefrAudioUtils::RefrLoopingSoundEntry;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > SoundHandle;
struct Entry {
  SoundHandle key;
  RefrLoopingSoundEntry *value;
  Entry *next;
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(SoundHandle &, TESObjectREFR *&);
class BSAudio : public BSAudioManager {};
extern BSAudio &BSAudioManager_QInstance();
extern void StopLoopingSoundOnRefr(TESObjectREFR &, unsigned short);
extern void StartLoopingSoundOnRefr(TESObjectREFR &, unsigned short);
extern unsigned short uiDefaultReferenceSoundFadeTimeMS_uValue_str;
namespace BSCRC32 { void GenerateCRC(unsigned &, unsigned, unsigned); }
extern Entry &BSTScatterTableEntry_operator_assign_RefrAudioUtils(Entry *, const Entry &);

struct ReferenceOwner {
  TESObjectREFR *ptr;
  explicit ReferenceOwner(TESObjectREFR *ref) : ptr(ref) {}
  ~ReferenceOwner() { if (ptr) ptr->DecRefCount(); }
  TESObjectREFR *operator->() const { return ptr; }
  TESObjectREFR &operator*() const { return *ptr; }
  operator bool() const { return ptr != 0; }
};
class lambda_95acb38feef556d7018db3c4fdc1d21f {
public:
  __forceinline bool operator()(SoundHandle key, RefrLoopingSoundEntry *const &sound) const {
    TESObjectREFR *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(key, ref);
    ReferenceOwner object(ref);
    if (!object) return true;
    float distanceSq = BSAudioManager_QInstance().GetListenerDistanceSq(object->data.Location);
    if (sound->Active && distanceSq > sound->MaxDistSq) {
      StopLoopingSoundOnRefr(*object, uiDefaultReferenceSoundFadeTimeMS_uValue_str);
      sound->Active = false;
    } else if (!sound->Active && distanceSq <= sound->MaxDistSq) {
      StartLoopingSoundOnRefr(*object, 0);
      sound->Active = true;
    }
    return false;
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};

template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<RefrLoopingSoundEntry, BSTSmartPointerIntrusiveRefCount>
    EntryPtr;
typedef BSTScatterTableEntry<SoundHandle, EntryPtr,
                             BSTScatterTableDefaultKVStorage>
    TableEntry;
typedef BSTScatterTableTraits<SoundHandle, EntryPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<SoundHandle>,
                              BSTScatterTableHeapAllocator<TableEntry>, 8>
    TableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x14041a500
void BSTScatterTableBase<TableTraits>::ConditionalRemoveImpl(
    const lambda_95acb38feef556d7018db3c4fdc1d21f &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      Entry *next = curr->next;
      if (next) {
        Entry *removed;
        if (next == sentinel) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, curr->key.iBits, 0);
          Entry *chain = pTable + (hash & (capacity - 1));
          if (chain != curr) {
            while (chain->next != curr)
              chain = chain->next;
            chain->next = sentinel;
          }
          removed = curr;
          ++following;
        } else {
          BSTScatterTableEntry_operator_assign_RefrAudioUtils(curr, *next);
          removed = next;
          if (next < curr)
            ++following;
        }
        removed->next = 0;
        RefrLoopingSoundEntry *entry = removed->value;
        if (entry) {
          if (!_InterlockedDecrement(&entry->refCount)) {
            delete entry;
          }
        }
        ++freeCount;
      }
      following = Seek(following, limit);
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_RefrAudioUtils
