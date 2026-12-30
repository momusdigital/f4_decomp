#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "BSReadWriteLock.h"

class AIProcess;
class Actor;
class ActorEquipManager;
class BGSEquipSlot;
class BGSInventoryInterface;
class BGSObjectInstance;
class ExtraDataList;
class HandleManager;
class NiAVObject;
class NiPoint3;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESObjectWEAP;
struct BGSInventoryItem;
struct RemoveItemData;

enum COMBAT_WEAPON_TYPE { COMBAT_WEAPON_TYPE_ANY = 7 };
enum WEAPON_TYPE { WEAPON_TYPE_NONE = -1 };
enum ENUM_FORM_ID { FORM_ARMO = 0x1d, FORM_WEAP = 0x2b, FORM_AMMO = 0x2c };

// A handle: 21 bits of entry index, then 5 bits of age.
template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    template <class U> BSPointerHandle(const BSPointerHandle<U, Handle>& aRhs) : Handle(aRhs) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

class BGSEquipIndex {
public:
    BGSEquipIndex() : uiIndex(0xffffffffu) {}
    bool IsValid() const { return uiIndex != 0xffffffffu; }
    unsigned int uiIndex;
};

// An object that handles can point at; the low 10 bits of its count are references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int QRefCount() const { return uiRefCount & 0x3ff; }
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int uiRefCount;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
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
    T* m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

template <class T> class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pObject = ptr;
        if (pObject && _InterlockedDecrement(&pObject->refCount) == 0)
            delete pObject;
    }
    T* ptr;
};

namespace InventoryInterface {
struct Handle {
    Handle(ObjectRefHandle aOwner, TESBoundObject* apObject);
    ~Handle();
    unsigned int id;
};
}

extern void AIProcess_RemoveQueuedItem(AIProcess* self, TESBoundObject* apObject, unsigned int auiStackIndex);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);
extern bool BGSInventoryItem_IsEquipped_uint(BGSInventoryItem const* self, unsigned int auiStackID);
extern int TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(void* self, BGSInventoryItem const& arEquippedItem);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);
extern unsigned int AIProcess_GetCurrentAmmoCount(AIProcess const* self, BGSEquipIndex aEquipIndex);
extern bool ActorEquipManager_UnequipObject(ActorEquipManager* self, Actor* apActor, BGSObjectInstance const& arObject, unsigned int auiNumber, BGSEquipSlot const* apSlot, unsigned int auiStackID, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, BGSEquipSlot const* apSlotBeingReplaced);
extern bool TESObjectCELL_CheckNeedLootBag();
extern TESObjectREFR* TESObjectCELL_GetLootBag(TESObjectCELL* self);
extern TESObjectREFR* TESObjectCELL_CreateLootBagAtRef(TESObjectCELL* self, TESObjectREFR* apRef);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern void TESObjectREFR_SetItemOwnership(TESObjectREFR* self, TESBoundObject* apObject, unsigned int auiStackID, TESForm* apOwner);
extern TESForm* TESObjectCELL_GetOwner(TESObjectCELL const* self);
extern ActorHandle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor* apPtr);
extern TBO_InstanceData const* BGSInventoryInterface_GetInstanceData(BGSInventoryInterface const* self, unsigned int const& arHandleID, unsigned int auiStackID);
extern int TESValueForm_GetFormValue(TESForm const* apForm, TBO_InstanceData const* apData);
extern unsigned int TESObjectREFR_GetInventoryObjectCount(TESObjectREFR const* self, TESBoundObject const* apObject);
extern void ExtraDataList_SetAmmoCount(ExtraDataList* self, unsigned int auiCount);
extern void AIProcess_SetCurrentAmmoCount(AIProcess* self, BGSEquipIndex aEquipIndex, unsigned int auiCount);
extern unsigned int TESObjectREFR_GetInventoryItemStack(TESObjectREFR const* self, BGSObjectInstance const& arObject);
extern bool ActorEquipManager_EquipObject(ActorEquipManager* self, Actor* apActor, BGSObjectInstance const& arObject, unsigned int auiStackID, unsigned int auiNumber, BGSEquipSlot const* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
extern void Actor_ResetArmorRating(Actor* self);
extern void ActorUtils_CalculateDamageTypeResistances(Actor& arActor);
extern void bhkNPCollisionObject_ResetSim(NiAVObject* apObject, bool);
extern ObjectRefHandle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apPtr);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern BGSEquipIndex BGSEquipIndex_INVALID;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESObjectREFR* pPlayer_2;
extern Actor* TESObjectREFR_pPlayerRefr;
extern SettingT<GameSettingCollection> fValueofItemForNoOwnership;

class TESForm {
public:
    virtual ~TESForm();
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    char pad08[0x1a - 0x08];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {};

class TESAmmo : public TESBoundObject {
public:
    char pad20[0x168 - 0x20];
    unsigned int uiHealth;
};

class TESObjectWEAP : public TESBoundObject {
public:
    char pad20[0x200 - 0x20];
    TESAmmo* pAmmo;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

class TESObjectWEAP_InstanceData : public TBO_InstanceData {
public:
    char pad10[0x68 - 0x10];
    TESAmmo* pAmmo;
    char pad70[0xb8 - 0x70];
    void* pAttackData;
};

class TESObjectARMO_InstanceData : public TBO_InstanceData {
public:
    char pad10[0x38 - 0x10];
    void* pArmorData;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(const BGSObjectInstance& arOther) : BGSObjectInstance(arOther.pObject, arOther.spInstanceData.ptr) {}
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apData) : BGSObjectInstance(apObject, apData) {}
};

inline TESAmmo* GetAmmo(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    if (arWeapon.spInstanceData.ptr)
        return static_cast<TESObjectWEAP_InstanceData*>(arWeapon.spInstanceData.ptr)->pAmmo;
    return static_cast<TESObjectWEAP*>(arWeapon.pObject)->pAmmo;
}


class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock* pLock;
};

struct BGSInventoryItem {
    TESBoundObject* pObject;
    void* pStackData;
};

template <class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    T* operator->() const { return pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    T* pItem;
};

class BGSInventoryList {
public:
    typedef BSTArrayIterator<BGSInventoryItem> Iterator;
    Iterator begin()
    {
        if (!itemsBase.size)
            return Iterator(0);
        return Iterator(static_cast<BGSInventoryItem*>(items.data));
    }
    Iterator end()
    {
        unsigned int uiSize = itemsBase.size;
        BGSInventoryItem* pLast = 0;
        if (uiSize)
            pLast = static_cast<BGSInventoryItem*>(items.data) + uiSize;
        return Iterator(pLast);
    }
    char pad00[0x58];
    BSTArrayHeapAllocator items;
    BSTArrayBase itemsBase;
    char pad6c[0x78 - 0x6c];
    BSReadWriteLock lock;
};

struct SmallAllocator16 {
    SmallAllocator16() { capacity = 0; local = 1; }
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heap;
        unsigned char buffer[16];
    };
    void* GetData() { return local ? buffer : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
    SmallUIntArray() { BSTArrayBase_ctor(this); }
    ~SmallUIntArray()
    {
        if (GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject* apObject, int aiCount, unsigned int aeReason, TESObjectREFR* apOtherContainer, const NiPoint3* apDropLoc, const NiPoint3* apRotate)
        : pObject(apObject), iCount(aiCount), eReason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(apDropLoc), pRotate(apRotate) {}
    SmallUIntArray stackData;
    TESBoundObject* pObject;
    int iCount;
    unsigned int eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
};

struct IsObjectStackEquippedFunctor {
    IsObjectStackEquippedFunctor(TESBoundObject* apObject) : uiStackID(0), bEquipped(false) { pObject = apObject; }
    int operator()(const BGSInventoryItem& arItem) { return TESObjectREFR_IsObjectStackEquippedFunctor_operator_call(this, arItem); }
    TESBoundObject* pObject;
    unsigned int uiStackID;
    bool bEquipped;
};

struct AmmoCountFunctor {
    const BGSObjectInstance* pObject;
    unsigned int* pInventoryCount;
    Actor* pActor;
};

struct ActorFlagFunctor {
    Actor* pActor;
    bool* pFlag;
};

extern void AIProcess_ForEachEquippedWeapon_lambda_765c7404(AIProcess* self, AmmoCountFunctor* arFunctor);
extern void BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(ActorFlagFunctor* self, void* apData);
extern void BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(ActorFlagFunctor* self, void* apData);

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void V001(); virtual void V002(); virtual void V003(); virtual void V004(); virtual void V005(); virtual void V006();
    virtual void V007(); virtual void V008(); virtual void V009(); virtual void V010(); virtual void V011(); virtual void V012();
    virtual void V013(); virtual void V014(); virtual void V015(); virtual void V016(); virtual void V017(); virtual void V018();
    virtual void V019(); virtual void V020(); virtual void V021(); virtual void V022(); virtual void V023(); virtual void V024();
    virtual void V025(); virtual void V026(); virtual void V027(); virtual void V028(); virtual void V029(); virtual void V030();
    virtual void V031(); virtual void V032(); virtual void V033(); virtual void V034(); virtual void V035(); virtual void V036();
    virtual void V037(); virtual void V038(); virtual void V039(); virtual void V040(); virtual void V041(); virtual void V042();
    virtual void V043(); virtual void V044(); virtual void V045(); virtual void V046(); virtual void V047(); virtual void V048();
    virtual void V049(); virtual void V050(); virtual void V051(); virtual void V052(); virtual void V053(); virtual void V054();
    virtual void V055(); virtual void V056(); virtual void V057(); virtual void V058(); virtual void V059(); virtual void V060();
    virtual void V061(); virtual void V062(); virtual void V063(); virtual void V064(); virtual void V065(); virtual void V066();
    virtual void V067(); virtual void V068(); virtual void V069(); virtual void V070(); virtual void V071(); virtual void V072();
    virtual void V073(); virtual void V074(); virtual void V075(); virtual void V076(); virtual void V077(); virtual void V078();
    virtual void V079(); virtual void V080(); virtual void V081(); virtual void V082(); virtual void V083(); virtual void V084();
    virtual void V085(); virtual void V086(); virtual void V087(); virtual void V088(); virtual void V089(); virtual void V090();
    virtual void V091(); virtual void V092(); virtual void V093(); virtual void V094(); virtual void V095(); virtual void V096();
    virtual void V097(); virtual void V098(); virtual void V099(); virtual void V100(); virtual void V101(); virtual void V102();
    virtual void V103(); virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107(); virtual void V108();
    virtual ObjectRefHandle RemoveItem(RemoveItemData& arData);
    virtual void V110(); virtual void V111(); virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119(); virtual void V120(); virtual void V121();
    virtual void V122(); virtual void V123(); virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131(); virtual void V132(); virtual void V133();
    virtual void V134(); virtual void V135(); virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual NiAVObject* Get3D();

    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE aeType, WEAPON_TYPE aeWeaponType, bool abUseCanNotWear, float* apfScore) const;

    template <class Functor> __forceinline void ForEachEquippedItem(Functor& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList) {
            BSAutoReadLock locker(&pList->lock);
            BGSInventoryList::Iterator iter = pList->begin();
            BGSInventoryList::Iterator last = pList->end();
            for (; iter != last; ++iter) {
                if (BGSInventoryItem_IsEquipped_uint(&*iter, 0)) {
                    if (arFunctor(*iter) != 1)
                        break;
                }
            }
        }
    }

    char pad30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char padc0[0xe0 - 0xc0];
    TESBoundObject* pObjectReference;
    char pade8[0xf8 - 0xe8];
    BGSInventoryList* pInventoryList;
    ExtraDataList* pExtraList;
};

inline ObjectRefHandle GetHandle(TESObjectREFR* apRef)
{
    if (apRef && !apRef->QRefCount())
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}

class Actor : public TESObjectREFR {
public:
    virtual void V141(); virtual void V142(); virtual void V143(); virtual void V144(); virtual void V145(); virtual void V146();
    virtual void V147(); virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151(); virtual void V152();
    virtual void V153(); virtual void V154(); virtual void V155(); virtual void V156(); virtual void V157(); virtual void V158();
    virtual void V159(); virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163(); virtual void V164();
    virtual void V165(); virtual void V166(); virtual void V167(); virtual void V168(); virtual void V169(); virtual void V170();
    virtual void V171(); virtual void V172(); virtual void V173(); virtual void V174(); virtual void V175(); virtual void V176();
    virtual void V177(); virtual void V178(); virtual void V179(); virtual void V180(); virtual void V181(); virtual void V182();
    virtual void V183(); virtual void V184(); virtual void V185(); virtual void V186(); virtual void V187(); virtual void V188();
    virtual void V189(); virtual void V190(); virtual void V191();
    virtual bool IsDead(bool abNotEssential);
    virtual void V193(); virtual void V194(); virtual void V195(); virtual void V196(); virtual void V197();
    virtual void OnItemDropped(TESBoundObject* apObject, int aiCount, void* apData);
    virtual void V199(); virtual void V200(); virtual void V201(); virtual void V202(); virtual void V203(); virtual void V204();
    virtual void V205(); virtual void V206(); virtual void V207(); virtual void V208(); virtual void V209(); virtual void V210();
    virtual void V211(); virtual void V212(); virtual void V213(); virtual void V214(); virtual void V215(); virtual void V216();
    virtual void V217(); virtual void V218(); virtual void V219(); virtual void V220(); virtual void V221(); virtual void V222();
    virtual void V223(); virtual void V224(); virtual void V225(); virtual void V226(); virtual void V227(); virtual void V228();
    virtual void V229(); virtual void V230(); virtual void V231(); virtual void V232(); virtual void V233(); virtual void V234();
    virtual void V235(); virtual void V236(); virtual void V237(); virtual void V238(); virtual void V239(); virtual void V240();
    virtual void V241(); virtual void V242(); virtual void V243(); virtual void V244(); virtual void V245(); virtual void V246();
    virtual void V247(); virtual void V248(); virtual void V249(); virtual void V250(); virtual void V251(); virtual void V252();
    virtual void V253();
    virtual bool IsInCombat();

    ObjectRefHandle DropObject(const BGSObjectInstance& arObject, SmallUIntArray*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate);
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;

    ActorHandle GetHandle()
    {
        if (!QRefCount())
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(this);
    }
    unsigned int GetCurrentAmmoCount(BGSEquipIndex aEquipIndex) const
    {
        return pCurrentProcess ? AIProcess_GetCurrentAmmoCount(pCurrentProcess, aEquipIndex) : 0;
    }
    void SetCurrentAmmoCount(BGSEquipIndex aEquipIndex, unsigned int auiCount)
    {
        if (pCurrentProcess)
            AIProcess_SetCurrentAmmoCount(pCurrentProcess, aEquipIndex, auiCount);
    }

    char pad108[0x300 - 0x108];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d8ee10
ObjectRefHandle Actor::DropObject(const BGSObjectInstance& arObject, SmallUIntArray*, int aiNumber, const NiPoint3* apPoint, const NiPoint3* apRotate)
{
    NiPointer<TESObjectREFR> spdroppedref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull), spdroppedref);
    AIProcess* pprocess = pCurrentProcess;
    TESBoundObject* pobject = static_cast<TESBoundObject*>(arObject.pObject);
    BGSEquipIndex equipIndex;
    unsigned int uiAmmoCount = 0;
    if (pprocess) {
        AIProcess_RemoveQueuedItem(pprocess, pobject, 0);
        IsObjectStackEquippedFunctor func(static_cast<TESBoundObject*>(arObject.pObject));
        ForEachEquippedItem(func);
        if (func.bEquipped) {
            equipIndex = arObject.pObject->cFormType == FORM_WEAP ? GetWeaponEquipIndex(arObject) : BGSEquipIndex_INVALID;
            uiAmmoCount = equipIndex.IsValid() ? GetCurrentAmmoCount(equipIndex) : 0;
            ActorEquipManager_UnequipObject(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, this, arObject, aiNumber, 0, 0xffffffffu, false, false, true, false, 0);
        }
    }
    TESObjectCELL* pcell = pParentCell;
    if (TESObjectCELL_CheckNeedLootBag() && pcell) {
        TESObjectREFR* plootBag = TESObjectCELL_GetLootBag(pcell);
        if (!plootBag)
            plootBag = TESObjectCELL_CreateLootBagAtRef(pcell, this);
        if (plootBag) {
            RemoveItemData data(static_cast<TESBoundObject*>(arObject.pObject), aiNumber, 4, plootBag, 0, 0);
            RemoveItem(data);
            return BSUntypedPointerHandle_21_5_hNull;
        }
    }
    if (IsDead(false)) {
        TESObjectREFR_SetItemOwnership(this, static_cast<TESBoundObject*>(arObject.pObject), 0, 0);
    } else {
        TESObjectCELL* pownerCell = pParentCell;
        if (pownerCell && TESObjectCELL_GetOwner(pownerCell)) {
            TESBoundObject* pobject = static_cast<TESBoundObject*>(arObject.pObject);
            InventoryInterface::Handle hitem(GetHandle(), pobject);
            const TBO_InstanceData* pinstanceData = BGSInventoryInterface_GetInstanceData(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem.id, 0);
            float fmaxValue = fValueofItemForNoOwnership.uValue.f;
            if (!(static_cast<float>(TESValueForm_GetFormValue(arObject.pObject, pinstanceData)) > fmaxValue))
                TESObjectREFR_SetItemOwnership(this, static_cast<TESBoundObject*>(arObject.pObject), 0, pPlayer_2->pObjectReference);
        }
    }
    RemoveItemData data(static_cast<TESBoundObject*>(arObject.pObject), aiNumber, 3, 0, apPoint, apRotate);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(RemoveItem(data), spdroppedref);
    if (pprocess && arObject.pObject->cFormType == FORM_AMMO && static_cast<TESAmmo*>(arObject.pObject)->uiHealth == 0) {
        unsigned int uiinventoryCount = TESObjectREFR_GetInventoryObjectCount(this, static_cast<TESBoundObject*>(arObject.pObject));
        AmmoCountFunctor ammoFunctor = { &arObject, &uiinventoryCount, this };
        AIProcess_ForEachEquippedWeapon_lambda_765c7404(pprocess, &ammoFunctor);
    }
    if (spdroppedref && this != TESObjectREFR_pPlayerRefr && equipIndex.IsValid()) {
        BGSObjectInstanceT<TESObjectWEAP> weapon(arObject);
        TESAmmo* pammo = GetAmmo(weapon);
        if (uiAmmoCount && (!pammo || pammo->uiHealth == 0)) {
            ExtraDataList_SetAmmoCount(spdroppedref->pExtraList, uiAmmoCount);
            SetCurrentAmmoCount(equipIndex, 0);
        }
    }
    if (this != TESObjectREFR_pPlayerRefr && !IsDead(false)) {
        TESBoundObject* pobject = static_cast<TESBoundObject*>(arObject.pObject);
        switch (pobject->GetFormType()) {
        case FORM_WEAP: {
            InventoryInterface::Handle hitem(GetHandle(), pobject);
            const TESObjectWEAP_InstanceData* pinstanceData = static_cast<const TESObjectWEAP_InstanceData*>(BGSInventoryInterface_GetInstanceData(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem.id, 0));
            bool bfound = false;
            if (pinstanceData) {
                ActorFlagFunctor functor = { this, &bfound };
                BGSTypedFormValuePair_ForEachPair_lambda_ca9b9bcf(&functor, pinstanceData->pAttackData);
            }
            if (!IsInCombat()) {
                BGSObjectInstanceT<TESObjectWEAP> bestWeapon = GetBestWeapon(COMBAT_WEAPON_TYPE_ANY, WEAPON_TYPE_NONE, false, 0);
                if (bestWeapon.pObject) {
                    ActorEquipManager* pequipManager = BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
                    ActorEquipManager_EquipObject(pequipManager, this, bestWeapon, TESObjectREFR_GetInventoryItemStack(this, bestWeapon), 1, 0, false, false, true, false, false);
                }
            }
            break;
        }
        case FORM_ARMO: {
            InventoryInterface::Handle hitem(GetHandle(), pobject);
            const TESObjectARMO_InstanceData* pinstanceData = static_cast<const TESObjectARMO_InstanceData*>(BGSInventoryInterface_GetInstanceData(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, hitem.id, 0));
            bool bfound = false;
            if (pinstanceData) {
                ActorFlagFunctor functor = { this, &bfound };
                BGSTypedFormValuePair_ForEachPair_lambda_f97533fe(&functor, pinstanceData->pArmorData);
            }
            Actor_ResetArmorRating(this);
            ActorUtils_CalculateDamageTypeResistances(*this);
            break;
        }
        }
    }
    if (spdroppedref) {
        bhkNPCollisionObject_ResetSim(spdroppedref->Get3D(), true);
        if (!IsDead(false))
            OnItemDropped(spdroppedref->pObjectReference, 0, 0);
    }
    return ::GetHandle(spdroppedref);
}
