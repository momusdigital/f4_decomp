// src/f4staging/f4blk_1409c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <intrin.h>

// @f4 0x1409ce4e0
namespace f4m_1409ce4e0 {
class Actor;
class TESAmmo;
class TESForm;
class TESBoundObject;
class TESObjectARMO;
class TBO_InstanceData;
class BGSEquipSlot;
class ActorValueInfo;
namespace BGSMod { namespace Attachment { class Mod; } }

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class BipedAnim {
public:
    ~BipedAnim();
    void FUN_1401be4f0(int aiIndex, bool abQueue);
    __forceinline void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};

class BGSInventoryList {
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apLHS, TESBoundObject* apRHS);
};

class BGSInventoryItem {
public:
    class Stack;
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
    };
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const Stack& arStack);
        unsigned int uiTargetIndex;
    };
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };
    class ModifyModDataFunctor : public StackDataWriteFunctor {
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod* apMod, unsigned char aucSlotIndex, bool abAttach, bool* apSuccess, bool abEquipLocked)
            : pMod(apMod), pFoundObject(0), pSuccess(apSuccess), ucSlotIndex(aucSlotIndex), bAttach(abAttach), bEquipLocked(abEquipLocked) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObject;
        bool* pSuccess;
        unsigned char ucSlotIndex;
        bool bAttach;
        bool bEquipLocked;
    };
};

class BGSBipedObjectForm {
public:
    virtual void BipedSlot000();
    virtual void BipedSlot001();
    virtual void BipedSlot002();
    virtual void BipedSlot003();
    virtual void BipedSlot004();
    virtual void BipedSlot005();
    virtual void BipedSlot006();
    virtual bool FillsBipedSlot(unsigned int auiSlot) const;
};

class TESBoundObject {
public:
    virtual void BoundSlot000();
    char pad08[0x1d8];
};

class TESObjectARMO : public TESBoundObject, public BGSBipedObjectForm {
public:
};

class ActorValueOwner {
public:
    virtual void OwnerSlot000();
    virtual void OwnerSlot001();
    virtual void OwnerSlot002();
    virtual void OwnerSlot003();
    virtual void OwnerSlot004();
    virtual void OwnerSlot005();
    virtual void OwnerSlot006();
    virtual void OwnerSlot007();
    virtual void OwnerSlot008();
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};

class TESObjectREFRBase {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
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
    virtual void Slot114(TESBoundObject* apObject, bool abValue);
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
    virtual bool Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;
    char pad08[0x50];
};

class TESObjectREFR : public TESObjectREFRBase, public ActorValueOwner {
public:
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
        BGSInventoryItem::StackDataWriteFunctor& arWriteFunc, bool (*apCompare)(TESBoundObject*, TESBoundObject*), bool abArg);
};

class Actor : public TESObjectREFR {
public:
};

class ActorValue {
public:
    char pad00[0x190];
    ActorValueInfo* pPowerArmorBattery;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
        const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot,
        unsigned int auiStackID, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

struct BatteryModFinder {
    TESAmmo** ppBatteryObj;
    BGSMod::Attachment::Mod** ppBatteryMod;
};

class TESDataHandler {
public:
    void FUN_1409da390(unsigned int aeType, BatteryModFinder& arFunctor);
};

extern TESDataHandler* DAT_1458cf080;
extern ActorEquipManager* DAT_1459d75c8;
extern Actor* DAT_1459d6fd0;
extern TESObjectREFRBase* DAT_145aa4388;

namespace PowerArmor {
TESAmmo* GetDefaultBatteryObject();
TESObjectARMO* GetPowerArmorArmorObject(Actor& arWearer, bool abArg);
void AddRemoveBatteryMod(Actor& arWearer, bool abAdd);
}

// src: PC_PDB_2019 0x1409ce4e0
void PowerArmor::AddRemoveBatteryMod(Actor& arWearer, bool abAdd)
{
    TESAmmo* pbatteryObj = GetDefaultBatteryObject();
    BGSMod::Attachment::Mod* pbatteryMod = 0;
    BatteryModFinder finder;
    finder.ppBatteryObj = &pbatteryObj;
    finder.ppBatteryMod = &pbatteryMod;
    DAT_1458cf080->FUN_1409da390(0x8f, finder);
    if (pbatteryMod) {
        TESObjectARMO* parmor = GetPowerArmorArmorObject(arWearer, false);
        if (!abAdd) {
            ActorValue& rvalues = BSTSingletonImplicit<ActorValue>::QInstance();
            arWearer.SetActorValue(*rvalues.pPowerArmorBattery, -1.0f);
        }
        if (parmor) {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(pbatteryMod, 0xff, abAdd, 0, false);
            arWearer.FindAndWriteStackDataForInventoryItem(parmor, compareFunc, recreateFunc, &BGSInventoryList::StandardObjectCompareCallbackFn, false);
            arWearer.Slot114(parmor, false);
            DAT_1459d75c8->UnequipObject(&arWearer, BGSObjectInstanceT<TESObjectARMO>(parmor, 0), 1, 0, 0xffffffff, false, false, false, false, 0);
            DAT_1459d75c8->EquipObject(&arWearer, BGSObjectInstanceT<TESObjectARMO>(parmor, 0), 0, 1, 0, false, false, false, false, false);
            arWearer.Slot114(parmor, true);
            const BSTSmartPointer<BipedAnim>* pref = &arWearer.GetCurrentBiped();
            BipedAnim* pbiped = pref->pObject;
            if (pref->pObject)
                _InterlockedIncrement(&pref->pObject->iRefCount);
            if (pbiped) {
                for (unsigned int i = 0; i < 0x2c; i++) {
                    if (parmor->FillsBipedSlot(i))
                        pbiped->FUN_1401be4f0(i, true);
                }
            }
            if (&arWearer == DAT_1459d6fd0) {
                pref = &arWearer.GetBiped(DAT_145aa4388->Slot142());
                if (pref->pObject != pbiped) {
                    BipedAnim* pold = pbiped;
                    pbiped = pref->pObject;
                    if (pbiped)
                        _InterlockedIncrement(&pbiped->iRefCount);
                    if (pold && _InterlockedDecrement(&pold->iRefCount) == 0)
                        delete pold;
                }
                if (pbiped) {
                    for (unsigned int j = 0; j < 0x2c; j++) {
                        if (parmor->FillsBipedSlot(j))
                            pbiped->FUN_1401be4f0(j, true);
                    }
                }
            }
            if (pbiped && _InterlockedDecrement(&pbiped->iRefCount) == 0)
                delete pbiped;
        }
    }
}
}   // namespace f4m_1409ce4e0

// @f4 0x1409ce860
namespace f4m_1409ce860 {
class TESForm {
public:
    virtual ~TESForm();

    char pad08[0x18];
};

class TESBoundObject : public TESForm {};

class TESRace : public TESForm {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern uint32_t DAT_1438cce04;

template <int INDEX_BITS, int AGE_SHIFT> class BSUntypedPointerHandle {};

template <class T, class T_Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle() : m_handle(DAT_1438cce04) {}

    uint32_t m_handle;
};

typedef BSPointerHandle<class TESObjectREFR> ObjectRefHandle;

class HandleManager;

template <class T, class T_Manager> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t threadID;
    volatile uint32_t lockValue;
};

class BSReadLockGuard {
public:
    BSReadLockGuard(BSReadWriteLock* lock) : m_lock(lock) { m_lock->LockForRead(); }
    ~BSReadLockGuard() {
        if (m_lock) {
            m_lock->UnlockRead();
        }
    }

    BSReadWriteLock* m_lock;
};

class ExtraAnimGraphPreload : public BSExtraData {
public:
    bool IsFinishedLoading();

    char pad18[0x13e];
    bool unk156;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t type) const;

    BSExtraData* head;
    BSExtraData** tail;
    void* presence;
};

class ExtraDataList {
public:
    bool GetPowerArmorHandle(ObjectRefHandle& handle) const;
    void SetPowerArmorState(char state);
    void SetPowerArmorCollisionGroup(uint32_t group);

    BSExtraData* GetByType(uint8_t type) {
        BSReadLockGuard guard(&m_lock);
        return m_extraData.GetExtraData(type);
    }

    uint32_t refCount;
    BaseExtraList m_extraData;
    BSReadWriteLock m_lock;
};

template <class T> class BSTSmartPointer {
public:
    T* operator->() const { return m_ptr; }

    T* m_ptr;
};

class TESObjectCELL : public TESForm {
public:
    TESForm* GetOwner() const;
    bool IsActorCellOwner(TESObjectREFR* actor);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    bool GetHasOwner() const;
    void SetOwner(TESForm* owner);
    ObjectRefHandle GetHandle();

    char pad30[0x88];
    TESObjectCELL* parentCell;
    char padC0[0x20];
    TESBoundObject* objectReference;
    char padE8[0x18];
    BSTSmartPointer<ExtraDataList> extraList;
};

enum PROCESS_TYPE {
    PROCESS_TYPE_NONE = -1
};

class Actor : public TESObjectREFR {
public:
    bool GetCanDoFavor(bool checkFollower) const;
};

class PlayerCharacter;
extern PlayerCharacter* DAT_145aa4388;

class PlayerCharacter : public Actor {
public:
    static PlayerCharacter* GetSingleton() { return DAT_145aa4388; }
    void DisablePowerArmorInteriorSounds();
    bool IsPipboyLightOn() const;
    void TogglePipboyLight();
    void SetLastUsedPowerArmor(const ObjectRefHandle& handle);
};

class PlayerCamera;
extern PlayerCamera* DAT_1458ceb28;

class PlayerCamera {
public:
    static PlayerCamera* GetSingleton() { return DAT_1458ceb28; }
    bool GetCameraTarget(NiPointer<Actor>& target) const;
    static uint32_t SetReferenceCollisionGroupToCamera(TESObjectREFR& ref);
    void StartFurnitureMode(const TESObjectREFR* furniture);
};

class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* DAT_1458d0888;

class BGSDynamicPersistenceManager {
public:
    static BGSDynamicPersistenceManager* GetSingleton() { return DAT_1458d0888; }
    bool DemoteReference(TESObjectREFR* ref, TESForm* form, bool force);
};

namespace PowerArmor {
void DoActorToFurnitureSwap(Actor& actor, TESObjectREFR& furniture, PROCESS_TYPE processType);
void SwitchFromPowerArmorActorLoaded(Actor& actor, PROCESS_TYPE processType);
TESRace* GetPowerArmorRace();
void SwitchFromPowerArmorFurnitureLoaded(Actor& actor, PROCESS_TYPE processType);
}

namespace ExitPowerArmor {
void NotifyOfExitPowerArmor();
}

namespace SendHUDMessage {
void SetPowerArmorMode(bool enabled);
}

void* ResolveExtraOrBaseReferenceData(const void* object);
PROCESS_TYPE FUN_140db8920(Actor& actor);
void FUN_1427b02f0(bool enabled);

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern Actor* DAT_1459d6fd0;

class ScopedThreadContext {
public:
    ScopedThreadContext(uint32_t context) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = m_saved; }

    uint32_t m_saved;
};

// src: PC_PDB_2019 0x1409ce860
void PowerArmor::SwitchFromPowerArmorFurnitureLoaded(Actor& actor, PROCESS_TYPE processType) {
    ObjectRefHandle furnitureHandle;
    if (actor.extraList->GetPowerArmorHandle(furnitureHandle)) {
        ScopedThreadContext context(0x65);
        PROCESS_TYPE type = processType;
        if (type == 4) {
            type = FUN_140db8920(actor);
        }
        NiPointer<TESObjectREFR> furniturePtr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(furnitureHandle, furniturePtr);
        TESObjectREFR* furniture = furniturePtr;
        if (furniture) {
            ExtraAnimGraphPreload* preload = static_cast<ExtraAnimGraphPreload*>(actor.extraList->GetByType(0xce));
            if (preload && !preload->IsFinishedLoading()) {
                actor.extraList->SetPowerArmorState(4);
            } else {
                if (preload) {
                    preload->unk156 = true;
                }
                DoActorToFurnitureSwap(actor, *furniture, type);
            }
            TESObjectCELL* cell = actor.parentCell;
            if (!furniture->GetHasOwner() && furniture->parentCell && cell->GetOwner()) {
                if (&actor == DAT_1459d6fd0 || !cell->IsActorCellOwner(&actor)) {
                    if (actor.GetCanDoFavor(true)) {
                        furniture->SetOwner(PlayerCharacter::GetSingleton()->objectReference);
                    } else {
                        furniture->SetOwner(static_cast<TESForm*>(ResolveExtraOrBaseReferenceData(&actor)));
                    }
                }
            }
            if (&actor == DAT_1459d6fd0) {
                NiPointer<Actor> cameraTarget;
                PlayerCamera::GetSingleton()->GetCameraTarget(cameraTarget);
                if (cameraTarget == &actor) {
                    actor.extraList->SetPowerArmorCollisionGroup(PlayerCamera::SetReferenceCollisionGroupToCamera(*furniture));
                    PlayerCamera::GetSingleton()->StartFurnitureMode(furniture);
                    ExitPowerArmor::NotifyOfExitPowerArmor();
                }
                SendHUDMessage::SetPowerArmorMode(false);
                FUN_1427b02f0(false);
                PlayerCharacter::GetSingleton()->DisablePowerArmorInteriorSounds();
                if (PlayerCharacter::GetSingleton()->IsPipboyLightOn()) {
                    PlayerCharacter::GetSingleton()->TogglePipboyLight();
                }
                PlayerCharacter::GetSingleton()->SetLastUsedPowerArmor(furniture->GetHandle());
            }
            if (type > 1) {
                SwitchFromPowerArmorActorLoaded(actor, static_cast<PROCESS_TYPE>(4));
            }
            BGSDynamicPersistenceManager::GetSingleton()->DemoteReference(furniture, GetPowerArmorRace(), false);
        }
    }
}
}   // namespace f4m_1409ce860
