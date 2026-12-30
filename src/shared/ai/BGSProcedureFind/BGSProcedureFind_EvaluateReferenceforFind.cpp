#include "f4_common.h"
#include "TESForm.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "ActorValueOwner.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "types/BGSKeyword.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESContainer.h"
#include "types/TBO_InstanceData.h"

class Actor;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
class BGSInventoryItem;
class BGSInventoryList;
class BGSPackageDataObjectList;
class ExtraDataList;
class IAIWorldLocation;
class ObjectListItem;
class PackageTarget;
class TESActorBase;
class TESBoundObject;
class TESObjectCELL;
class TESPackage;
struct BSActiveGraphIfInactiveEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
template<class SmartObject, template<class> class SmartPolicy> class BSTSmartPointer;
template<class SmartObject> struct BSTSmartPointerIntrusiveRefCount;

enum PACK_TARG_TYPE {};
enum PACKAGE_OBJECT_TYPE {};

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* pRef); // TESObjectREFR::HasContainer
void TESContainer_ForEachContainerObject_lambda_c4051fff(TESContainer* pContainer, const void* pLambda); // TESContainer::ForEachContainerObject

class TESBoundObject : public TESForm
{
public:
    uint8_t GetRefDistanceSqFrom[0x134];
    unsigned int unknown154; // 0x154
    uint8_t unknown158[0x18];
    unsigned char unknown170; // 0x170
    uint8_t unknown171[0xEF];
};

class TESActorBase : public TESBoundObject
{
};

class TESFaction : public TESBoundObject
{
};

class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;
    short GetCount() const;
};

template<> class BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    ExtraDataList* operator->() const { return pPtr; }
    ExtraDataList* pPtr; // 0x0
};

template<int Bits0, int Bits1> class BSUntypedPointerHandle;
template<> class BSUntypedPointerHandle<21,5>
{
public:
    bool operator==(const BSUntypedPointerHandle<21,5>& kRhs) const { return iBits == kRhs.iBits; }
    static const BSUntypedPointerHandle<21,5> hNull;
    unsigned int iBits; // 0x0
};

template<class RefClass, class HandleClass> class BSPointerHandle : public HandleClass
{
public:
};

template<class RefClass, class ManagerClass> class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<RefClass, BSUntypedPointerHandle<21,5> > CreateHandle(RefClass* pRef);
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase(); // slot 0 (+0x0)
    virtual bool HasKeyword(const BGSKeyword* pKeyword, const TBO_InstanceData* pInstanceData) const; // slot 1 (+0x8)
    virtual void CollectAllKeywords(); // slot 2 (+0x10)
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool IsAnOwner(const Actor* pActor, bool bArg1, bool bArg2) const;
    unsigned int GetFirstFreeMarkerIndex(const Actor* pActor, bool bIgnoreReservations);
    float GetDistanceFromReference(const TESObjectREFR* pRef, bool bArg1, bool bArg2) const;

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
    virtual bool IsChild() const; // slot 126 (+0x3f0)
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
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    TESObjectCELL* pParentCell; // 0xb8
    OBJ_REFR data; // 0xc0
    LOADED_REF_DATA* pLoadedData; // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale; // 0x108
    unsigned char eModelState; // 0x10a
    bool bPredestroyed; // 0x10b
    uint8_t unknown10c[0x4];
};

class Actor : public TESObjectREFR
{
public:
    bool CanChildUseObject(TESObjectREFR* pRef) const;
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
    virtual void unknown7f0();
    virtual void unknown7f8();
    virtual void unknown800();
    virtual void unknown808();
    virtual void unknown810();
    virtual void unknown818();
    virtual void unknown820();
    virtual void unknown828();
    virtual void unknown830();
    virtual void unknown838();
    virtual void unknown840();
    virtual void unknown848();
    virtual bool IsInFaction(const TESFaction* pFaction) const; // slot 266 (+0x850)
};


class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation(); // slot 0 (+0x0)
    virtual void Clone(); // slot 1 (+0x8)
    virtual void RecycleChildren(); // slot 2 (+0x10)
    virtual void IsInSameSpaceAs(); // slot 3 (+0x18)
    virtual void GetRefDistanceSqFrom(); // slot 4 (+0x20)
    virtual bool IsRefAt(TESObjectREFR* pRef) const; // slot 5 (+0x28)
    virtual void GetOrientation(); // slot 6 (+0x30)
    virtual void GetLocationCoord(); // slot 7 (+0x38)
    virtual void GetParentCell(); // slot 8 (+0x40)
    virtual void GetWorldSpace(); // slot 9 (+0x48)
    virtual void GetOuterBoundRadius(); // slot 10 (+0x50)
    virtual void GetRadius(); // slot 11 (+0x58)
    virtual void IsMobile(); // slot 12 (+0x60)
    virtual void GetPathingShouldOrientAtEnd(); // slot 13 (+0x68)
    virtual void GetPreferSoftPathing(); // slot 14 (+0x70)
    virtual void GetPathingOrientAtEndTolerance(); // slot 15 (+0x78)
    virtual void GetWorldLocation(); // slot 16 (+0x80)
    virtual bool IsSpherical() const; // slot 17 (+0x88)
};

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    TESForm* GetTargObject() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    BGSKeyword* GetTargKeyword() const;
};

TESForm* PackageTarget_GetTargObject(PackageTarget* pTarget); // PackageTarget::GetTargObject
BGSKeyword* PackageTarget_GetTargKeyword(PackageTarget* pTarget); // PackageTarget::GetTargKeyword

class TESPackage
{
public:
    static bool FormMatchesPackageObjectType(TESForm* pForm, PACKAGE_OBJECT_TYPE eType);
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& rRef1, TESObjectREFR& rRef2);
};

class ObjectListItem
{
public:
    ObjectListItem();
    virtual ~ObjectListItem();
    uint8_t Clone[0x8];
    BSUntypedPointerHandle<21,5> hHandle; // 0x10
    TESBoundObject* pObject; // 0x18
    int iCount; // 0x20
    int iStatus; // 0x24
    float fDistance; // 0x28
    uint8_t unknown02c[0x4];
};

class BGSPackageDataObjectList
{
public:
    void SortedInsert(ObjectListItem& rItem);
};

class BGSInventoryItem
{
public:
    bool IsEquipped(unsigned int uiCount) const;
    static BGSInventoryItem& GetScratchItem();
    TESBoundObject* pObject; // 0x0
    uint8_t Clone[0x8];
};

class BGSInventoryList
{
public:
    uint8_t unknown000[0x58];
    BGSInventoryItem* pItems; // 0x58
    uint8_t IsMobile[0x8];
    unsigned int uiCount; // 0x68
    uint8_t unknown06c[0xc];
    BSReadWriteLock iLock; // 0x78
};

class ValidateAndAddToObjectListFunctor
{
public:
    ValidateAndAddToObjectListFunctor(const Actor& rActor, TESObjectREFR* pCandidateRef, PackageTarget& rPackTarget, BGSPackageDataObjectList& rObjectList)
        : rActor(rActor), pCandidateRef(pCandidateRef), rPackTarget(rPackTarget), rObjectList(rObjectList), bStopAfterFirstFind(false)
    {
    }
    bool ValidateAndAddToObjectList(TESBoundObject* pObject, bool bEquipped);
    const Actor& rActor; // 0x0
    TESObjectREFR* pCandidateRef; // 0x8
    PackageTarget& rPackTarget; // 0x10
    BGSPackageDataObjectList& rObjectList; // 0x18
    bool bStopAfterFirstFind; // 0x20
};

namespace
{
    struct FindEvalContext
    {
        Actor* pActor; // 0x0
        PackageTarget* pPackTarget; // 0x8
        BGSPackageDataObjectList* pObjectList; // 0x10
        bool bValidateInventory; // 0x18
        bool bCheckOwner; // 0x19
        uint8_t unknown01a[0x6];
        IAIWorldLocation* pLocation; // 0x20
    };

    struct ContainerLambda
    {
        ContainerLambda(BGSInventoryItem* pScratchItem_, ValidateAndAddToObjectListFunctor* pFunctor_)
            : pScratchItem(pScratchItem_), pFunctor(pFunctor_) {}
        BGSInventoryItem* pScratchItem;
        ValidateAndAddToObjectListFunctor* pFunctor;
    };
}

static __forceinline BSUntypedPointerHandle<21,5> GetRefHandle(TESObjectREFR* pRef)
{
    if ((pRef->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle<21,5>::hNull;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > h = BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(pRef);
    return h;
}
struct AutoReadLock {
    BSReadWriteLock* pLock;
    AutoReadLock(BSReadWriteLock& r) : pLock(&r) { r.LockForRead(); }
    ~AutoReadLock() { if (pLock) pLock->UnlockRead(); }
};
struct InvIter {
    BGSInventoryItem* p;
    InvIter(BGSInventoryItem* ptr = 0) : p(ptr) {}
    bool operator!=(const InvIter& rhs) const { return p != rhs.p; }
    InvIter& operator++() { ++p; return *this; }
    BGSInventoryItem& operator*() const { return *p; }
};
static __forceinline InvIter InvBegin(const BGSInventoryList* list) {
    unsigned int size = list->uiCount;
    return InvIter(size == 0 ? 0 : list->pItems);
}
static __forceinline InvIter InvEnd(const BGSInventoryList* list) {
    unsigned int size = list->uiCount;
    return InvIter(size == 0 ? 0 : list->pItems + size);
}

class BGSProcedureFind
{
public:
    static bool EvaluateReferenceforFind(TESObjectREFR* apCandidateRef, __int64 aiFilterData);
};

// src: PC_PDB_2019 0x1406d2390
bool BGSProcedureFind::EvaluateReferenceforFind(TESObjectREFR* apCandidateRef, __int64 aiFilterData)
{
    const FindEvalContext* pContext = reinterpret_cast<const FindEvalContext*>(aiFilterData);
    BGSPackageDataObjectList* pObjectList = pContext->pObjectList; // Q14: the object list from the filter record, kept for the bytes (the PDB lists no such local)
    PackageTarget* pPackTarget = pContext->pPackTarget; // Q14: the package target from the filter record, kept for the bytes (the PDB lists no such local)
    Actor* pActor = pContext->pActor; // Q14: the actor from the filter record, kept for the bytes (the PDB lists no such local)
    bool bValidateInventory = pContext->bValidateInventory; // Q14: whether to validate inventory, kept for the bytes (the PDB lists no such local)
    IAIWorldLocation* pLocation = pContext->pLocation; // Q14: the location from the filter record, kept for the bytes (the PDB lists no such local); declared with the other fields above (measured: fewer differing instructions than declared at its first use)
    if (!apCandidateRef || apCandidateRef == pActor) return false;
    if (((uint8_t)(apCandidateRef->iFormFlags >> 5) & 1) != 0) return false;
    if (((uint8_t)(apCandidateRef->iFormFlags >> 14) & 1) != 0) return false;
    if (((uint8_t)(apCandidateRef->iFormFlags >> 11) & 1) != 0) return false;
    if (pContext->bCheckOwner && !apCandidateRef->IsAnOwner(pActor, true, true)) return false;
    if (pActor->IsChild() && !pActor->CanChildUseObject(apCandidateRef)) return false;

    bool bMatched = false;
    TESObjectREFR* pCandidateActor = (apCandidateRef->cFormType == 0x41) ? apCandidateRef : 0;
    TESBoundObject* pBaseObject = apCandidateRef->data.pObjectReference;
    unsigned int uiBaseType = pBaseObject->cFormType; // Q14: the base form type, kept for the bytes (the PDB lists no such local)
    switch (pPackTarget->GetTargType())
    {
    case 0:
    case 3:
    case 4:
    case 8:
        bMatched = true;
        break;
    case 1:
        {
            TESForm* pTargObject = PackageTarget_GetTargObject(pPackTarget);
            if (pTargObject->cFormType == 0xe)
            {
                if (pCandidateActor && static_cast<Actor*>(pCandidateActor)->IsInFaction(static_cast<TESFaction*>(pTargObject)))
                    bMatched = true;
            }
            else if (pBaseObject == pTargObject || (pCandidateActor && apCandidateRef->spExtraList->GetLevCreaOriginalBase() == pTargObject))
                bMatched = true;
        }
        break;
    case 2:
        {
            PACKAGE_OBJECT_TYPE eObjectType = pPackTarget->GetTargObjectType();
            if (eObjectType == 0)
                bMatched = true;
            else if (TESPackage::FormMatchesPackageObjectType(pBaseObject, eObjectType))
                bMatched = true;
        }
        break;
    case 7:
        {
            BGSKeyword* pKeyword = PackageTarget_GetTargKeyword(pPackTarget);
            if (pKeyword && apCandidateRef->HasKeyword(pKeyword, 0))
                bMatched = true;
            else
                bMatched = false;
        }
        break;
    default:
        break;
    }

    switch (uiBaseType)
    {
    case 0x1e:
        if ((pBaseObject->unknown170 & 2) != 0) bMatched = false;
        break;
    case 0x22:
        if (((uint8_t)(pBaseObject->unknown154 >> 1) & 1) == 0) bMatched = false;
        break;
    case 0x2a:
    case 0x37:
        if (!TESObjectACTI::GetCanInteract(*pContext->pActor, *apCandidateRef))
            bMatched = false;
        else if (apCandidateRef->GetFirstFreeMarkerIndex(pActor, true) == 0xffffffffu)
            bMatched = false;
        break;
    default:
        break;
    }

    if (bMatched)
    {
        if (!pLocation->IsSpherical() && !pLocation->IsRefAt(apCandidateRef)) goto done;
        bool bNotOwner = !apCandidateRef->IsAnOwner(pActor, true, false);
        {
            ObjectListItem tempItem;
            tempItem.hHandle = GetRefHandle(apCandidateRef);
            tempItem.pObject = 0;
            tempItem.iCount = apCandidateRef->spExtraList->GetCount();
            tempItem.iStatus = bNotOwner ? 3 : 1;
            tempItem.fDistance = pActor->GetDistanceFromReference(apCandidateRef, false, false);
            pObjectList->SortedInsert(tempItem);
        }
    }

    if (bValidateInventory)
    {
        if (pCandidateActor == 0 || pCandidateActor == TESObjectREFR_pPlayerRefr)
        {
            if (uiBaseType != 0x1f) goto done;
        }
        BGSInventoryList* pInventoryList = apCandidateRef->pInventoryList;
        ValidateAndAddToObjectListFunctor validateAndAddObjectToList(*pActor, apCandidateRef, *pPackTarget, *pObjectList);
        if (pInventoryList)
        {
            AutoReadLock lock(pInventoryList->iLock);
            InvIter pItem = InvBegin(pInventoryList);
            InvIter pEnd = InvEnd(pInventoryList);
            for (; pItem != pEnd; ++pItem)
            {
                TESBoundObject* pObject = pItem.p->pObject;
                bool bEquipped = pItem.p->IsEquipped(0);
                if (validateAndAddObjectToList.ValidateAndAddToObjectList(pObject, bEquipped) && validateAndAddObjectToList.bStopAfterFirstFind) break;
            }
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(apCandidateRef);
            if (pContainer)
            {
                TESContainer_ForEachContainerObject_lambda_c4051fff(pContainer, &ContainerLambda(&BGSInventoryItem::GetScratchItem(), &validateAndAddObjectToList));
            }
        }
    }
done:
    return false;
}
