#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "shared/BGSEquipIndex.h"
#include "ActorState.h"

class Actor;
class AIProcess;
class BGSEquipSlot;
class ExtraDataList;
class HandleManager;
class NiAVObject;
class TESAmmo;
class TESBoundObject;
class TESObjectCELL;
class TESObjectWEAP;
class BGSLocation;
class BGSInventoryList;
struct LOADED_REF_DATA;

// src: PC_PDB_2019 0x140dc0ea0
namespace InventoryInterface {
class Handle {
public:
    unsigned int uiID;
};
}


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class ExtraDataList {
public:
    void GetUniqueID(unsigned short& uniqueID, unsigned int& baseID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
};

// src: RTTI and the reference count mask used when releasing a handle.
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        const unsigned int refs = _InterlockedDecrement(
            reinterpret_cast<long*>(&m_uiRefCount));
        if ((refs & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}
    void Release()
    {
        if (pointer)
            pointer->DecRefCount();
    }
    T* operator->() const { return pointer; }
    operator bool() const { return pointer != 0; }

private:
    T* pointer;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

namespace TESObjectREFR_Events {
void SendEquip(const NiPointer<TESObjectREFR>& reference, unsigned int formID,
               unsigned short uniqueID, unsigned int originalFormID, bool equipped);
}

// src: RTTI and the instance data release on destruction.
class TBO_InstanceData {
public:
    // src: RTTI and the instance data scalar deleting destructor slot.
    virtual void DeleteThis(unsigned int deleteFlags);
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

private:
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData);
    void ReleaseInstanceData()
    {
        if (instanceData)
            instanceData->DecRefCount();
    }

private:
    TESForm* form;
    TBO_InstanceData* instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* form, TBO_InstanceData* data)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(form), data) {}
};

template <class T, class Manager>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T>& handle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(handle, *this);
    }
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        unsigned int refCount;
        Stack* nextStack;
        ExtraDataList* extraData;
        unsigned int count;
        unsigned char flags;

        unsigned char GetEquipState() const
        {
            const unsigned int equipStateShift = 3;
            return static_cast<unsigned char>(flags >> equipStateShift);
        }

    };

    TBO_InstanceData* GetInstanceData(unsigned int stackID) const;
    const ExtraDataList* GetExtraDataAt(unsigned int stackID) const;
    const Stack* GetStackAt(unsigned int stackID) const;

    TESBoundObject* object;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& itemID) const;
    void EquipItem(const unsigned int& itemID, unsigned int count, const ExtraDataList* extraData,
                   bool equip, const BGSEquipSlot* slot, bool force);
};

class BGSInventoryList {
public:
    void SetCachedWeightDirty();
};

struct UnloadEnchantmentFunctor {};

class TESEnchantableForm {
public:
    template <class Functor>
    static void ForEachEnchantingOnForm(TESForm* form, const ExtraDataList* extraData,
                                        const TBO_InstanceData* instanceData, const Functor& functor);
};

// src: RTTI names and the event source sizes in Actor's layout.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class EventSinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {};

template <class Event>
class BSTEventSource {
    EventSinkArray<BSTEventSink<Event>*> sinks;
    EventSinkArray<BSTEventSink<Event>*> pendingRegistrations;
    EventSinkArray<BSTEventSink<Event>*> pendingUnregistrations;
    unsigned int notifyingThread;
    unsigned int lockCount;
    bool notifying;
};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
struct BSReferenceEvent;

// src: RTTI bases and the reference fields used by inventory and 3D updates.
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
    const BGSEquipSlot* GetEquipSlot(BGSEquipIndex equipIndex) const;
    void RemoveAmmo(BGSEquipIndex equipIndex);
    bool GetEditorDead() const;

    virtual void UnresolvedVirtual74();
    virtual void UnresolvedVirtual75();
    virtual void UnresolvedVirtual76();
    virtual void UnresolvedVirtual77();
    virtual void UnresolvedVirtual78();
    virtual void UnresolvedVirtual79();
    virtual void UnresolvedVirtual80();
    virtual void UnresolvedVirtual81();
    virtual void UnresolvedVirtual82();
    virtual void UnresolvedVirtual83();
    virtual void UnresolvedVirtual84();
    virtual void UnresolvedVirtual85();
    virtual void UnresolvedVirtual86();
    virtual void UnresolvedVirtual87();
    virtual void UnresolvedVirtual88();
    virtual void UnresolvedVirtual89();
    virtual void UnresolvedVirtual90();
    virtual void UnresolvedVirtual91();
    virtual void UnresolvedVirtual92();
    virtual void UnresolvedVirtual93();
    virtual void UnresolvedVirtual94();
    virtual void UnresolvedVirtual95();
    virtual void UnresolvedVirtual96();
    virtual void UnresolvedVirtual97();
    virtual void UnresolvedVirtual98();
    virtual void UnresolvedVirtual99();
    virtual void UnresolvedVirtual100();
    virtual void UnresolvedVirtual101();
    virtual void UnresolvedVirtual102();
    virtual void UnresolvedVirtual103();
    virtual void UnresolvedVirtual104();
    virtual void UnresolvedVirtual105();
    virtual void UnresolvedVirtual106();
    virtual void UnresolvedVirtual107();
    virtual void UnresolvedVirtual108();
    virtual void UnresolvedVirtual109();
    virtual void UnresolvedVirtual110();
    virtual void UnresolvedVirtual111();
    virtual void UnresolvedVirtual112();
    virtual void UnresolvedVirtual113();
    virtual void UnresolvedVirtual114();
    virtual void UnresolvedVirtual115();
    virtual void UnresolvedVirtual116();
    virtual void UnresolvedVirtual117();
    virtual void UnresolvedVirtual118();
    virtual void UnresolvedVirtual119();
    virtual NiAVObject* Get3D() const;
    virtual void UnresolvedVirtual121();
    virtual void UnresolvedVirtual122();
    virtual void UnresolvedVirtual123();
    virtual void UnresolvedVirtual124();
    virtual void UnresolvedVirtual125();
    virtual void UnresolvedVirtual126();
    virtual void UnresolvedVirtual127();
    virtual void UnresolvedVirtual128();
    virtual void UnresolvedVirtual129();
    virtual void UnresolvedVirtual130();
    virtual void UnresolvedVirtual131();
    virtual void UnresolvedVirtual132();
    virtual void UnresolvedVirtual133();
    virtual void UnresolvedVirtual134();
    virtual void UnresolvedVirtual135();
    virtual void UnresolvedVirtual136();
    virtual void UnresolvedVirtual137();
    virtual void UnresolvedVirtual138();
    virtual void UnresolvedVirtual139();
    virtual void UnresolvedVirtual140();
    virtual void UnresolvedVirtual141();
    virtual void UnresolvedVirtual142();
    virtual void UnresolvedVirtual143();
    virtual void UnresolvedVirtual144();
    virtual void UnresolvedVirtual145();
    virtual void UnresolvedVirtual146();
    virtual void UnresolvedVirtual147();
    virtual void UnresolvedVirtual148();
    virtual void UnresolvedVirtual149();
    virtual void UnresolvedVirtual150();
    virtual void UnresolvedVirtual151();
    virtual void UnresolvedVirtual152();
    virtual void UnresolvedVirtual153();
    virtual void UnresolvedVirtual154();
    virtual void UnresolvedVirtual155();
    virtual void UnresolvedVirtual156();
    virtual void UnresolvedVirtual157();
    virtual void UnresolvedVirtual158();
    virtual void UnresolvedVirtual159();
    virtual void UnresolvedVirtual160();
    virtual void UnresolvedVirtual161();
    virtual void UnresolvedVirtual162();
    virtual void UnresolvedVirtual163();
    virtual void UnresolvedVirtual164();
    virtual void UnresolvedVirtual165();
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex, bool update3D);
    virtual void UnresolvedVirtual167();
    virtual void UnresolvedVirtual168();
    virtual void UnresolvedVirtual169();
    virtual void UnresolvedVirtual170();
    virtual void UnresolvedVirtual171();
    virtual void UnresolvedVirtual172();
    virtual void UnresolvedVirtual173();
    virtual void UnresolvedVirtual174();
    virtual void UnresolvedVirtual175();
    virtual void UnresolvedVirtual176();
    virtual void UnresolvedVirtual177();
    virtual void UnresolvedVirtual178();
    virtual void UnresolvedVirtual179();
    virtual void UnresolvedVirtual180();
    virtual void UnresolvedVirtual181();
    virtual void UnresolvedVirtual182();
    virtual void UnresolvedVirtual183();
    virtual void UnresolvedVirtual184();
    virtual void UnresolvedVirtual185();
    virtual void UnresolvedVirtual186();
    virtual void UnresolvedVirtual187();
    virtual void UnresolvedVirtual188();
    virtual void UnresolvedVirtual189();
    virtual void UnresolvedVirtual190();
    virtual void UnresolvedVirtual191();
    virtual bool IsDead(bool checkEssential) const;

    void* animationGraphManager;
    BSTEventSource<BSReferenceEvent> referenceEvents;
    TESObjectCELL* parentCell;
    TESBoundObject* baseObject;
    NiPoint3 angle;
    NiPoint3 location;
    BGSLocation* currentLocation;
    LOADED_REF_DATA* loadedData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    unsigned short referenceScale;
    unsigned char referenceFlags;
};

// src: PC_PDB_2019 0x140dc0ea0
class MagicTarget {
public:
    virtual ~MagicTarget();
    void* activeEffects;
    void* postUpdateActions;
};


class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
struct PerkValueChangedEvent;
struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;
class TESRace;

// src: PC_PDB_2019 0x140dc0ea0
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent> {
public:
    void InitLightingPropertyPtr(NiAVObject* object);

protected:
    void RemoveActorWornItem(const InventoryInterface::Handle& arhItem, int auiNumber,
                             unsigned int auiStackID, BGSEquipIndex aEquipIndex, bool abForceEquip);
    void RemoveTorch(BGSEquipIndex equipIndex);

    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// src: reasoned name from the model update calls.
enum RESET_3D_FLAGS {
    kResetModel = 0x01,
    kResetEquipment = 0x10,
    kResetDismemberment = 0x800
};

class AIProcess {
public:
    void Set3DUpdateFlag(RESET_3D_FLAGS flags);
    void SetCurrentAmmo(BGSEquipIndex equipIndex, TESAmmo* ammo);

    // The preceding process state has not been mapped here.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char : 8;
    unsigned char processLevel;
};

class BSExtraData {
public:
    virtual ~BSExtraData();

protected:
    BSExtraData* next;
};

class ExtraDismemberedLimbs : public BSExtraData {
public:
    // src: reasoned layout from the limb count read and the engine array layout.
    void* dismembermentRoot;
    void* explodedTorso;
    BSTArrayHeapAllocator limbStorage;
    BSTArrayBase limbs;
};

class TaskQueueInterface {
public:
    void QueueRemoveWeapon(Actor* actor, TESObjectWEAP* weapon, BGSEquipIndex equipIndex);
};

void AIProcess_SetUpdateEditorDeadActorModel(AIProcess* process, bool active);
BSExtraData* GetDismemberedLimbsExtraData(const ExtraDataList* list);

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern __declspec(thread) Actor* TESObjectREFR_pBackgroundLoadingRef;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern Actor* TESObjectREFR_pPlayerRefr;
extern float InventoryUserUIUtils_ItemChangeComparator_fLeftHandDamage;
extern float InventoryUserUIUtils_ItemChangeComparator_fRightHandDamage;
extern unsigned int InventoryUserUIUtils_ItemChangeComparator_iLeftHandValue;
extern unsigned int InventoryUserUIUtils_ItemChangeComparator_iRightHandValue;

// src: PC_PDB_2019 0x140dc0ea0
void Actor::RemoveActorWornItem(const InventoryInterface::Handle& arhItem, int auiNumber,
                                unsigned int auiStackID, BGSEquipIndex aEquipIndex, bool abForceEquip)
{
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arhItem.uiID);
    if (!item || !item->object)
        return;

    const ExtraDataList* extraData = item->GetExtraDataAt(auiStackID);
    const unsigned int formType = reinterpret_cast<TESForm*>(item->object)->cFormType;
    enum {
        kArmor = 0x1d,
        kLight = 0x22,
        kWeapon = 0x2b,
        kAmmo = 0x2c
    };
    if (formType == kArmor || formType == kWeapon) {
        TBO_InstanceData* instanceData = item->GetInstanceData(auiStackID);
        const BGSInventoryItem::Stack* stack = item->GetStackAt(auiStackID);
        UnloadEnchantmentFunctor unload;
        TESEnchantableForm::ForEachEnchantingOnForm(
            reinterpret_cast<TESForm*>(item->object), stack->extraData, instanceData, unload);
    }

    BGSInventoryList* inventory = inventoryList;
    AIProcess* process = pCurrentProcess;
    if (inventory) {
        unsigned short usuniqueID = 0;
        unsigned int originalFormID = 0;
        if (extraData) {
            unsigned int uitemp = 0;
            extraData->GetUniqueID(usuniqueID, uitemp);
            BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> poriginalRefr(
                extraData->GetOriginalReferenceHandle());
            if (poriginalRefr) {
                originalFormID = poriginalRefr->iFormID;
                poriginalRefr->DecRefCount();
            }
        }
        {
            unsigned int formID = reinterpret_cast<TESForm*>(item->object)->iFormID;
            BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> reference(GetHandle());
            TESObjectREFR_Events::SendEquip(reference, formID, usuniqueID, originalFormID, false);
            reference.Release();
        }

        const BGSInventoryItem::Stack* stack = item->GetStackAt(auiStackID);
        if (stack) {
            const unsigned char equipState = abForceEquip ? 0 : stack->GetEquipState();
            if (!abForceEquip && (equipState & 1) && !IsDead(false))
                goto updateInventoryWeight;

            if (process) {
                TESForm* form = reinterpret_cast<TESForm*>(item->object);
                switch (form->cFormType) {
                case kArmor:
                    if (GetEditorDead() && process->processLevel == 3)
                        AIProcess_SetUpdateEditorDeadActorModel(process, true);
                    {
                        const ExtraDismemberedLimbs* dismemberment =
                            static_cast<const ExtraDismemberedLimbs*>(GetDismemberedLimbsExtraData(extraList));
                        if (dismemberment && dismemberment->limbs.size > 0)
                            process->Set3DUpdateFlag(kResetDismemberment);
                    }
                    process->Set3DUpdateFlag(kResetModel);
                    process->Set3DUpdateFlag(kResetEquipment);
                    break;
                case kLight:
                    RemoveTorch(aEquipIndex);
                    break;
                case kWeapon:
                    if (this != TESObjectREFR_pBackgroundLoadingRef && loadedData)
                        TaskQueueInterface_pInstance->QueueRemoveWeapon(this, reinterpret_cast<TESObjectWEAP*>(form), aEquipIndex);
                    else {
                        BGSObjectInstanceT<TESObjectWEAP> weapon(reinterpret_cast<TESObjectWEAP*>(form), 0);
                        RemoveWeapon(weapon, aEquipIndex, false);
                        weapon.ReleaseInstanceData();
                    }
                    break;
                case kAmmo:
                    RemoveAmmo(aEquipIndex);
                    process->SetCurrentAmmo(aEquipIndex, 0);
                    break;
                }
            }

            if (this == TESObjectREFR_pPlayerRefr) {
                if (aEquipIndex.uiIndex != 0) {
                    InventoryUserUIUtils_ItemChangeComparator_fLeftHandDamage = 0.0f;
                    InventoryUserUIUtils_ItemChangeComparator_iLeftHandValue = 0;
                } else {
                    InventoryUserUIUtils_ItemChangeComparator_fRightHandDamage = 0.0f;
                    InventoryUserUIUtils_ItemChangeComparator_iRightHandValue = 0;
                }
            }

            BGSInventoryInterface* inventoryInterface = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
            const BGSEquipSlot* equipSlot = GetEquipSlot(aEquipIndex);
            inventoryInterface->EquipItem(arhItem.uiID, static_cast<unsigned int>(auiNumber), extraData,
                                          false, equipSlot, abForceEquip);
        }
    updateInventoryWeight:
        inventoryList->SetCachedWeightDirty();
    }

    AddChange(0x20);
    InitLightingPropertyPtr(TESObjectREFR::Get3D());
}
