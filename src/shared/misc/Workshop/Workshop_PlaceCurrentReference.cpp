#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "Workshop_ContextData.h"
#include "Workshop_ExtraData.h"
#include "Workshop_PlacementItemData.h"
#include "Workshop_WorkshopMenuNode.h"
#include <intrin.h>
#include "Actor.h"
#include "shared/BGSNavmeshableObject.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"

class ActorValueInfo;
class BGSLocation;
class BGSSoundDescriptorForm;
class DynamicNavmesh;
class NavMeshObstacleManager;
class TESBoundObject;
class TESObjectCELL;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    explicit NiPointer(T &arObject) : m_pObject(&arObject) { arObject.IncRefCount(); }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object) {
        if (m_pObject != object) {
            T *pold = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

#include "ActorValue.h"
#include "NiTransform.h"

class BGSConstructibleObject {
  public:
    unsigned char pad_0000[0x50];
    void *pRequiredItems;
};

class NavMesh {
  public:
    virtual ~NavMesh();
    unsigned char pad_0008[0x28];
    volatile long uiRefCount;
};
template <class T, template <class> class RefManager> class BSTSmartPointer {
  public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T *object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    T *pPtr;
};
typedef BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> NavMeshPtr;

namespace BSNavmeshMath {
struct OrientedBoundingBox {
    NiTransform Transform;
    NiPoint3 Min;
    NiPoint3 Max;
};
}

// The two bound queries return points by value through virtual slots 147 and 148.
// TESObjectREFR inherits the first 74 slots.
class RefrBounds : public TESObjectREFR {
  public:
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;
};
struct BoundObjectMethods {
    void *beforeName[58];
    const char *(*GetName)(TESBoundObject *);
};

class BSExtraData;
class BaseExtraList {
  public:
    BSExtraData* pHead;
    void *pTail;
    void *pFlags;
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern BSExtraData *BaseExtraList_GetExtraData(BaseExtraList const *self, unsigned char acType);
class BSAutoReadLock {
  public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock *pLock;
};
class ExtraDataList {
  public:
    __forceinline BSExtraData *GetByType(unsigned char aType) {
        BSAutoReadLock lock(ExtraRWLock);
        return BaseExtraList_GetExtraData(&ExtraData, aType);
    }
    void *pRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T, class V> struct BSTTuple {
    T first;
    V second;
};
typedef BSTTuple<TESBoundObject *, unsigned int> UsedItem;
// The same scrap array passes to both recipe calls. The loop visits object and count pairs.
class UsedItemArray : public BSTArray<UsedItem, BSScrapArrayAllocator> {
  public:
    struct IteratorBase {
        ~IteratorBase() {}
    };
    struct Iterator : IteratorBase {
        Iterator(UsedItem *apItem) : pItem(apItem) {}
        UsedItem &operator*() const { return *pItem; }
        bool operator!=(const Iterator &arOther) const { return pItem != arOther.pItem; }
        void operator++() { ++pItem; }
        UsedItem *pItem;
    };
    ~UsedItemArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    Iterator begin() { return !size ? 0 : static_cast<UsedItem *>(data); }
    Iterator end() { return !size ? 0 : static_cast<UsedItem *>(data) + size; }
};

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern ObjectRefHandle Workshop_hPlacementItem;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hLastPlacedSplineMarker;
extern ObjectRefHandle Workshop_hCurrentPowerConnection;
extern ObjectRefHandle Workshop_hFirstPowerConnection;
extern ObjectRefHandle Workshop_hCurrentSettledRef;
extern ObjectRefHandle Workshop_hSharedWorkshopContainer;
extern unsigned int Workshop_CurrentPowerConnectionType;
extern unsigned int Workshop_LastPlacedSplineConnectionType;
extern unsigned int Workshop_FirstPowerConnectionType;
extern unsigned short Workshop_uiCurrentRow;
extern bool Workshop_ExternalPlacementStatus;
extern bool Workshop_MultiSelect;
extern bool Workshop_PerformBedChecksG;
extern bool Workshop_CurrentPlacementItemData_ForwardCast;
extern bool Workshop_CurrentPlacementItemData_StacksWhenSnapped;
extern bool Workshop_bEditMode;
extern bool Workshop_bInfiniteItems_uValue_str;
extern bool Workshop_bWorkshopShowItemsUsedMessage_uValue_str;
extern const char *Workshop_sWorkshopItemsUsed_uValue_str;
extern BGSKeyword *Workshop_WorkshopItemKeyword_pForm;
extern BGSSoundDescriptorForm *PowerUtils_PowerLineCableStartSound_pForm;
extern BGSSoundDescriptorForm *PowerUtils_PowerLineCableStopSound_pForm;
extern BGSSoundDescriptorForm *Workshop_WorkshopItemPlaceFailSound_pForm;
extern DynamicNavmesh *BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager;
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

extern bool TESObjectREFR_IsSpline(TESObjectREFR const *self);
extern void VatsEffectControl_Disable(bool abClearTargets);
extern void Workshop_HighlightPowerConnections(TESObjectCELL *apCell);
extern void SoundUtils_PlaySound(BGSSoundDescriptorForm const *apSoundForm, NiPoint3 const &arLocation);
extern bool Workshop_IsPowered(TESObjectREFR &arRefr);
extern void PowerUtils_EnableSparks(bool abEnable, const Workshop::ContextData &arContext);
extern bool Workshop_IsSplineValid(TESObjectREFR const *apRefr);
extern bool Workshop_IsLocationValid(TESObjectREFR const *apRefr);
extern bool Workshop_ExtraData_UseDeletedItem(Workshop::ExtraData *self, TESObjectREFR const &arRefr);
extern Workshop::WorkshopMenuNode *Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int &auiColumn);
extern bool PlayerCharacter_IsGodMode();
extern bool Workshop_FreeBuild();
extern bool BGSConstructibleObject_RefHasRequiredItems(BGSConstructibleObject const *self, TESObjectREFR &arRef, UsedItemArray *apOutItemA,
                          bool aRepairing);
extern void Workshop_StartBuildTimer(TESObjectREFR &arBuiltItem);
extern void Workshop_Budget_AddObject(TESObjectREFR &arObject);
extern void RewardWorkshopExperience(BGSConstructibleObject &arObject);
// The recipe supplies its required items as an opaque array pointer.
extern void nsWorkbenchUtils_GiveSpareChangeToPlayer(void *apRequiredItems, UsedItemArray &aUseItems,
                          TESObjectREFR &arRefToReceiveComponents, bool aRepairing);
extern int BSsprintf_char_uint64(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);
extern void SendHUDMessage_ShowHUDMessage(char const *apcMessageA, char const *apcSoundA, bool abThrottle, bool abWarning);
extern void Workshop_RemoveItemFromWorkshopContainers(TESBoundObject *apObj, unsigned int auiCount);
extern void Workshop_RefillSharedWorkshopContainer();
extern bool Workshop_IsWorkshopItem(TESObjectREFR const &arRefr);
extern void TESObjectREFR_SetLinkedRef(TESObjectREFR *self, TESObjectREFR *apRef, BGSKeyword *apKeyword);
extern BGSLocationRefType *TESObjectREFR_GetBaseLocationRefType(TESObjectREFR const *self);
extern BGSLocation *TESObjectREFR_GetCurrentLocation(TESObjectREFR const *self);
extern void BGSLocation_AddNewSpecialRef(BGSLocation *self, TESObjectREFR *apRef, BGSLocationRefType *apLRT);
extern bool SplineUtils_UpdateSpline(const Workshop::ContextData *apContext, TESObjectREFR &arSpline,
                          TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1,
                          unsigned int aLinkType1);
extern void SplineUtils_ConnectSpline(TESObjectREFR &arEndpoint0, unsigned int aLinkType0, TESObjectREFR &arEndpoint1,
                          unsigned int aLinkType1, TESObjectREFR &arSpline);
extern void Workshop_MakeReferenceStatic(TESObjectREFR &arRef);
extern void Workshop_SetFurnitureUsed(TESObjectREFR &arFurniture, bool aUsed);
extern void Workshop_CheckStackItem(TESObjectREFR &arChild, ObjectRefHandle &arParent, bool aIgnoreSnapPoints);
extern void Workshop_CheckSnappedPowerConnections(const Workshop::ContextData &arContext, TESObjectREFR &arItem,
                          const Workshop::PlacementItemData &arItemData);
extern BGSNavmeshableObject *BGSNavmeshableObject_GetAsNavmeshableObject(TESBoundObject *apBoundObject);
extern void BGSNavmeshableObject_GetEmbeddedNavmesh(BGSNavmeshableObject const *self, NavMeshPtr &arspOutNavmesh);
extern void TESObjectREFR_GetTransform(TESObjectREFR const *self, NiTransform &arOutTransform);
extern unsigned char Workshop_GetNavmeshLayer(TESObjectREFR *const apRef);
extern void DynamicNavmesh_AddNavmeshForObject(DynamicNavmesh *self, TESObjectREFR const *const apRef, NavMeshPtr &arspNavmesh,
                          const BSNavmeshMath::OrientedBoundingBox &arBounds, unsigned char aLayer);
extern void Workshop_CommitMovingStackedItems(const Workshop::ContextData &arContext, TESObjectREFR &arWorkshop);
extern void Workshop_ExtraData_AddItem(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void Workshop_ExtraData_AddConnection(Workshop::ExtraData *self, TESObjectREFR &arRefr0, TESObjectREFR &arRefr1,
                          TESObjectREFR *apConnectionRefr);
extern void PowerUtils_UpdateMovingWirelessItem(TESObjectREFR &arItem, Workshop::ExtraData &arExtra);
extern void TerminalUtils_EstablishTerminalLinks(TESObjectREFR &arReference);
extern bool PowerUtils_ItemRadiatesPower(TESObjectREFR const &arRefr);
extern bool PowerUtils_ItemGeneratesPower(TESObjectREFR const &arRefr);
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern PowerUtils::PowerGrid *Workshop_ExtraData_GetPowerGrid(Workshop::ExtraData *self, TESObjectREFR &arRefr);
extern void Workshop_CalculatePowerRating(TESObjectREFR const &arWorkshop);
extern void Workshop_RecalculateResources(TESObjectREFR &arWorkshop);
extern void NavMeshObstacleManager_AddObstacleForReference(NavMeshObstacleManager *self, TESObjectREFR *apRef);
extern void Workshop_PlacementItemData_Clear(Workshop::PlacementItemData *self);

namespace Workshop {
struct ItemPlacedEvent {
    ItemPlacedEvent(TESObjectREFR &arWorkshop, TESObjectREFR &arItem) : spWorkshop(arWorkshop), spItem(arItem) {}
    NiPointer<TESObjectREFR> spWorkshop;
    NiPointer<TESObjectREFR> spItem;
};
}
extern BSTEventSource<Workshop::ItemPlacedEvent> &Workshop_QSource_Workshop_ItemPlacedEvent();
extern void BSTEventSource_Workshop_ItemPlacedEvent_Notify(BSTEventSource<Workshop::ItemPlacedEvent> *self,
                          const Workshop::ItemPlacedEvent &arEvent);

static __forceinline void LinkToWorkshop(TESObjectREFR *apRef, TESObjectREFR *apWorkshop) {
    TESObjectREFR_SetLinkedRef(apRef, apWorkshop, Workshop_WorkshopItemKeyword_pForm);
    BGSLocationRefType *pLRT = TESObjectREFR_GetBaseLocationRefType(apRef);
    if (pLRT)
        BGSLocation_AddNewSpecialRef(TESObjectREFR_GetCurrentLocation(apWorkshop), apRef, pLRT);
}

static __forceinline void SetWireConnection(ObjectRefHandle ahRef, unsigned int auiLinkType) {
    Workshop_LastPlacedSplineConnectionType = auiLinkType;
    Workshop_hLastPlacedSplineMarker = ahRef;
    Workshop_FirstPowerConnectionType = auiLinkType;
    Workshop_hFirstPowerConnection = ahRef;
}

namespace Workshop {
// src: PC_PDB_2019 0x14020cda0
bool PlaceCurrentReference(const ContextData &arContext) {
    bool bplaced = false;
    NiPointer<TESObjectREFR> spcurrentItem;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hPlacementItem, spcurrentItem);
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
    if (spcurrentItem && spworkshop) {
        const bool bisSpline = TESObjectREFR_IsSpline(spcurrentItem);
        if (bisSpline && Workshop_hLastPlacedSplineMarker == BSUntypedPointerHandle_21_5_hNull) {
            NiPointer<TESObjectREFR> spforegroundConnection;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentPowerConnection, spforegroundConnection);
            if (spforegroundConnection) {
                SetWireConnection(Workshop_hCurrentPowerConnection, Workshop_CurrentPowerConnectionType);
                VatsEffectControl_Disable(true);
                Workshop_HighlightPowerConnections(spcurrentItem->pParentCell);
                SoundUtils_PlaySound(PowerUtils_PowerLineCableStartSound_pForm,
                              *&spforegroundConnection->data.Location);
                if (Workshop_IsPowered(*spforegroundConnection))
                    PowerUtils_EnableSparks(true, arContext);
                bplaced = true;
            }
        } else {
            NiPointer<TESObjectREFR> spwireConnectStart;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hFirstPowerConnection, spwireConnectStart);
            NiPointer<TESObjectREFR> spwireConnectEnd;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentPowerConnection, spwireConnectEnd);
            bool bvalid;
            if (bisSpline)
                bvalid = Workshop_IsSplineValid(spcurrentItem);
            else
                bvalid = Workshop_ExternalPlacementStatus == true && Workshop_IsLocationValid(spcurrentItem);
            Workshop::ExtraData *pextra =
                static_cast<Workshop::ExtraData *>(spworkshop->spExtraList.pPtr->GetByType(0xbf));
            const bool busedDeleted =
                (!bisSpline && bvalid && pextra) ? Workshop_ExtraData_UseDeletedItem(pextra, *spcurrentItem) : false;
            ObjectRefHandle hShared = Workshop_hSharedWorkshopContainer;
            NiPointer<TESObjectREFR> spworkshopsharedcont;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(hShared, spworkshopsharedcont);
            UsedItemArray useditemsA;
            unsigned int uicolumn = 0;
            Workshop::WorkshopMenuNode *pnode = bisSpline ? 0 : Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uicolumn);
            BGSConstructibleObject *precipe = (pnode && !Workshop_bEditMode) ? pnode->pRecipe : 0;
            // Evaluate the build checks even when placing a spline.
            const bool bfree = (PlayerCharacter_IsGodMode() || Workshop_FreeBuild()) | bisSpline;
            if (bvalid && (busedDeleted || Workshop_bEditMode || bfree ||
                           (spworkshopsharedcont && precipe &&
                            BGSConstructibleObject_RefHasRequiredItems(precipe, *spworkshopsharedcont, &useditemsA, false)))) {
                bplaced = true;
                Workshop_StartBuildTimer(*spcurrentItem);
                if (!Workshop_bEditMode)
                    Workshop_Budget_AddObject(*spcurrentItem);
                Workshop_PerformBedChecksG = !bisSpline;
                if (!Workshop_bEditMode && !Workshop_bInfiniteItems_uValue_str && !busedDeleted && !bfree && precipe) {
                    RewardWorkshopExperience(*precipe);
                    nsWorkbenchUtils_GiveSpareChangeToPlayer(precipe->pRequiredItems, useditemsA, *spworkshop, false);
                    for (const auto &item : useditemsA) {
                        const char *pcmessage;
                        if (Workshop_bWorkshopShowItemsUsedMessage_uValue_str && (pcmessage = Workshop_sWorkshopItemsUsed_uValue_str) != 0 && *pcmessage) {
                            char acBuffer[0x104];
                            BSsprintf_char_uint64(
                                acBuffer, sizeof(acBuffer), "%s %s %u", pcmessage,
                                (*reinterpret_cast<BoundObjectMethods **>(item.first))->GetName(item.first),
                                item.second);
                            SendHUDMessage_ShowHUDMessage(acBuffer, 0, true, true);
                        }
                        Workshop_RemoveItemFromWorkshopContainers(item.first, item.second);
                    }
                    Workshop_RefillSharedWorkshopContainer();
                }
                if (!Workshop_IsWorkshopItem(*spcurrentItem))
                    LinkToWorkshop(spcurrentItem, spworkshop);
                if (spwireConnectEnd && !Workshop_IsWorkshopItem(*spwireConnectEnd) && spwireConnectEnd != spworkshop)
                    LinkToWorkshop(spwireConnectEnd, spworkshop);
                if (spwireConnectStart && !Workshop_IsWorkshopItem(*spwireConnectStart) && spwireConnectStart != spworkshop)
                    LinkToWorkshop(spwireConnectStart, spworkshop);
                if (bisSpline) {
                    PowerUtils_EnableSparks(false, arContext);
                    SplineUtils_UpdateSpline(&arContext, *spcurrentItem, *spwireConnectStart, Workshop_FirstPowerConnectionType,
                                  *spwireConnectEnd, Workshop_CurrentPowerConnectionType);
                    SoundUtils_PlaySound(PowerUtils_PowerLineCableStopSound_pForm,
                                  *&spwireConnectEnd->data.Location);
                    SplineUtils_ConnectSpline(*spwireConnectEnd, Workshop_CurrentPowerConnectionType, *spwireConnectStart, Workshop_FirstPowerConnectionType,
                                  *spcurrentItem);
                    SetWireConnection(BSUntypedPointerHandle_21_5_hNull, 0);
                }
                Workshop_MakeReferenceStatic(*spcurrentItem);
                Workshop_SetFurnitureUsed(*spcurrentItem, false);
                if (!Workshop_bEditMode)
                    Workshop_CheckStackItem(*spcurrentItem, Workshop_hCurrentSettledRef, Workshop_CurrentPlacementItemData_ForwardCast || Workshop_CurrentPlacementItemData_StacksWhenSnapped);
                Workshop_CheckSnappedPowerConnections(arContext, *spcurrentItem, Workshop_CurrentPlacementItemData);
                Actor *pactor =
                    spcurrentItem->cFormType == 0x41 ? reinterpret_cast<Actor *>(spcurrentItem.m_pObject) : 0;
                if (!pactor) {
                    NavMeshPtr spnewNavmesh;
                    TESBoundObject *pbase = spcurrentItem->data.pObjectReference;
                    BGSNavmeshableObject *pnavmeshable = pbase ? BGSNavmeshableObject_GetAsNavmeshableObject(pbase) : 0;
                    if (pnavmeshable)
                        BGSNavmeshableObject_GetEmbeddedNavmesh(pnavmeshable, spnewNavmesh);
                    NiTransform parentXF;
                    parentXF.m_fScale = 1.0f;
                    TESObjectREFR_GetTransform(spcurrentItem, parentXF);
                    BSNavmeshMath::OrientedBoundingBox obb;
                    for (unsigned row = 0; row < 3; ++row) {
                        const NiPoint4::NiPoint4Struct &src = parentXF.m_Rotate.m_pEntry[row].v;
                        NiPoint4::NiPoint4Struct &dest = obb.Transform.m_Rotate.m_pEntry[row].v;
                        dest.x = src.x;
                        dest.y = src.y;
                        dest.z = src.z;
                        dest.w = src.w;
                    }
                    obb.Transform.m_Translate.x = parentXF.m_Translate.x;
                    obb.Transform.m_Translate.y = parentXF.m_Translate.y;
                    obb.Transform.m_Translate.z = parentXF.m_Translate.z;
                    obb.Transform.m_fScale = parentXF.m_fScale;
                    obb.Min = static_cast<RefrBounds *>(spcurrentItem.m_pObject)->GetBoundMin();
                    obb.Max = static_cast<RefrBounds *>(spcurrentItem.m_pObject)->GetBoundMax();
                    DynamicNavmesh *pdynamicNavmesh = BSTSingletonSDMBase_pinstanceS_DynamicNavmesh;
                    DynamicNavmesh_AddNavmeshForObject(pdynamicNavmesh, spcurrentItem, spnewNavmesh, obb,
                                  Workshop_GetNavmeshLayer(spcurrentItem));
                }
                Workshop_CommitMovingStackedItems(arContext, *spworkshop);
                Workshop_MultiSelect = false;
                bool bconnected = false;
                if (pextra) {
                    Workshop_ExtraData_AddItem(pextra, *spcurrentItem);
                    if (bisSpline && spwireConnectStart && spwireConnectEnd) {
                        Workshop_ExtraData_AddConnection(pextra, *spwireConnectEnd, *spwireConnectStart, spcurrentItem);
                        PowerUtils_UpdateMovingWirelessItem(*spwireConnectStart, *pextra);
                        PowerUtils_UpdateMovingWirelessItem(*spwireConnectEnd, *pextra);
                        bconnected = true;
                    }
                    TerminalUtils_EstablishTerminalLinks(*spcurrentItem);
                }
                if (bconnected || PowerUtils_ItemRadiatesPower(*spcurrentItem) || PowerUtils_ItemGeneratesPower(*spcurrentItem)) {
                    Workshop_CalculatePowerRating(*spworkshop);
                    Workshop_RecalculateResources(*spworkshop);
                } else {
                    ActorValueInfo *ppowerRequired = BSTSingletonImplicit_ActorValue_QInstance().pPOWER_REQUIRED;
                    if (spcurrentItem->GetBaseActorValue(*ppowerRequired) > 0.0f &&
                        !Workshop_ExtraData_GetPowerGrid(pextra, *spcurrentItem))
                        pextra->OffGridItems = true;
                }
                if (spcurrentItem->GetObstacle())
                    NavMeshObstacleManager_AddObstacleForReference(BSTSingletonSDMBase_pinstanceS_NavMeshObstacleManager, spcurrentItem);
                {
                    Workshop::ItemPlacedEvent event(*spworkshop, *spcurrentItem);
                    BSTEventSource_Workshop_ItemPlacedEvent_Notify(&Workshop_QSource_Workshop_ItemPlacedEvent(), event);
                }
                Workshop_PlacementItemData_Clear(&Workshop_CurrentPlacementItemData);
                Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
            } else {
                bplaced = false;
            }
        }
        if (!bplaced)
            SoundUtils_PlaySound(Workshop_WorkshopItemPlaceFailSound_pForm, arContext.LookPos);
    }
    return bplaced;
}
}
