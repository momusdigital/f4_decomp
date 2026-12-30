#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTEventSink.h"
#include "BSHandleRefObject.h"
#include "BSTSingletonImplicit.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BSAnimationGraphEvent.h"
#include "BSExtraData.h"
#include "types/BGSPreviewTransform.h"
#include "types/BGSSoundTagComponent.h"

class Actor;
class NiAVObject;
class TESObjectCELL;
class TESLeveledList;
struct INSTANCE_FILTER;
struct LOADED_REF_DATA;
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

void* AllocateDefaultAlignedBytes(size_t auiSize);

// The memory context the thread allocates for (thread-local).  src: PC_PDB_2019 (enum key)
enum MEM_CONTEXT { MEM_CONTEXT_FORM_ACTIVATE = 0x5f };

extern __declspec(thread) MEM_CONTEXT etMemContextS;

// A dynamic array: the allocator's block, then the element count.  src: RTTI (class key)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t auiReserve) { InitialReserve(auiReserve); }
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    // The item at a byte offset into the buffer.
    T& QItemAt(uint64_t auiOffset) { return *reinterpret_cast<T*>(static_cast<char*>(Allocator::QBuffer()) + auiOffset); }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* items = static_cast<T*>(Allocator::QBuffer()) + auiStart;
        for (uint32_t index = 0; index < auiCount; ++index)
            items[index].~T();
    }
    bool InitialReserve(uint32_t auiReserve)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
};

// A BSTArray on the thread's scrap heap.  src: PC_PDB_2019 (class key)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// Reference counting of the pointee itself.  src: PC_PDB_2019 (class key)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (class key and operator=)
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pObject(aRhs.pObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef() == 0) {
            pObject->~T();
            T::operator delete(pObject);
        }
    }
    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* oldObject = pObject;
        if (apRhs != oldObject) {
            if (apRhs)
                apRhs->IncRef();
            pObject = apRhs;
            if (oldObject && oldObject->DecRef() == 0)
                delete oldObject;
        }
        return *this;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019
class BSIntrusiveRefCounted {
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

// The extra data of a reference or an inventory entry.  src: PC_PDB_2019 (members), size 0x28
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    ExtraDataList();
    ~ExtraDataList();
    static void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void SetOwnership(TESForm* apOwner, bool abNoCrime);
    TBO_InstanceData* GetInstanceData() const;
    bool GetOwnedNoCrime() const;

    BSExtraData* pBaseExtraList;
    void* pPresenceBitfield;
    uint64_t uiLock;
    uint64_t uiFlags;
};

// The instance data of an object form, reference counted.  src: PC_PDB_2019 (class key)
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

// A form with its instance data.  src: PC_PDB_2019 (class key and constructor)
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (TBO_InstanceData* instanceData = pInstanceData) {
            if (_InterlockedDecrement(&instanceData->uiRefCount) == 0)
                delete instanceData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class ContainerItemExtra {
public:
    ContainerItemExtra();
    ~ContainerItemExtra();

    TESForm* pOwner;
    void* pConditions;
    float fHealthMult;
    uint32_t uiCount;
    void* pInstanceData;
};

// One object a leveled list rolled.  src: PC_PDB_2019 (struct key), 0x58 bytes
struct CALCED_OBJECT {
    TESForm* pForm;
    void* pList;
    int32_t iCount;
    ContainerItemExtra itemExtra;
    BSScrapArray<void*> filterKeywordA;
};


template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);

    BSTArray<BSTEventSink<T>*> eventSinks;
    BSTArray<BSTEventSink<T>*> pendingRegisters;
    BSTArray<BSTEventSink<T>*> pendingUnregisters;
    uint64_t lock;
    bool bNotifying;
};


class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};



// Where a reference stands.  src: PC_PDB_2019 (layout), 0x30 bytes
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (layout); virtual functions up to Get3D(), named from the class's vtable
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    virtual void Predestroy();   // slot 74
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void Update3DPosition(bool abWarp);   // slot 80
    virtual void UpdateSoundCallBack(bool abEndSound);   // slot 81
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void StopCurrentDialogue(bool abForce);   // slot 97
    virtual void FadeCurrentDialogue();   // slot 98
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual float GetActorHeightOrRefBound() const;   // slot 104
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void UpdateRefLight(float afDelta);   // slot 108
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void RemoveAllObjectsWorn();   // slot 117
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual bool DetachHavok(NiAVObject* apObj3D);   // slot 132
    virtual void InitHavok();   // slot 133
    virtual NiAVObject* Load3D(bool abBackgroundLoading);   // slot 134
    virtual void Release3DRelatedData();   // slot 135
    virtual void Set3D(NiAVObject* apObj3D, bool abQueue3DTasks);   // slot 136
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D() const;   // slot 140 (the overload below takes slot 139)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139

    bool IsAnOwner(const Actor* apActor, bool abCheckFaction, bool abCheckGuild) const;
    TESForm* GetOwner() const;
    void AddCalcedObjectsToInventory(const BSScrapArray<CALCED_OBJECT>& arCalcedObjects, bool abSilent, TESForm* apOwner);
    void AddBoundObjectItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra,
                            int aiCount, TESObjectREFR* apOldContainer);
    Actor* AsActor();
    bool IsHarvested() const { return (iFormFlags >> 13) & 1; }

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class Actor : public TESObjectREFR {
public:
    unsigned short GetLevel() const;
    void StealAlarm(TESObjectREFR* apStolenRef, BGSObjectInstance* apStolenObject, int aiCount, int aiValue, TESForm* apOwner,
                    bool abAllowWarning);
};

// The reference as an actor, or null.
inline Actor* TESObjectREFR::AsActor() { return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr; }

class PlayerCharacter : public Actor {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool abDisableMessages, bool abBatchMessages);
        ~ScopedInventoryChangeMessageContext();

        bool bPrevDisabled;
        bool bPrevBatched;
    };

    Actor* GetActorDoingPlayerCommand();
    static PlayerCharacter* GetSingleton();
};

class TESObject : public TESForm {};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent {
public:
    void* pTemplates;
    uint32_t uiCount;
};
}}



class TESBoundObject : public TESObject {
public:
    NiPoint3 boundMin;
    NiPoint3 boundMax;
    BGSMod::Template::Items templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};

enum LeveledListAllBelowForce { LLABF_NONE };

class TESLeveledList : public BaseFormComponent {
public:
    void CalculateCurrentFormList(unsigned short ausLevel, unsigned short ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedObjects,
                                  LeveledListAllBelowForce aeAllBelowForce, bool abResetPrevious, INSTANCE_FILTER* apFilter,
                                  const char* apFromWhere);
};

class TESLevItem : public TESBoundObject, public TESLeveledList {};

class BGSPickupPutdownSounds {
public:
    static BGSSoundDescriptorForm* GetPickupSound(TESForm* apForm, bool abPutdown);
};

namespace UIUtils {
void PlayMenuSound(const BGSSoundDescriptorForm* apSound, bool abCheckSuppression);
}

struct BGSEntryPoint {
    enum ENTRY_POINT { MOD_HARVEST_COUNT = 0x57 };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// The game's default objects, by index.  src: PC_PDB_2019 (class key)
class BGSDefaultObjectManager {
public:
    TESForm* pDefaultObjectA[1061];
};


// Whether the player's pick reference changed.  src: PC_PDB_2019 (struct key)
struct PickRefStateChangedEvent {
    bool bRefreshPickRef;
    bool bRefreshActivate;
};

namespace TESHarvestEvent {
struct ItemHarvested {
    TESBoundObject* pProduceItem;
    TESObjectREFR* pHarvested;
    Actor* pHarvester;
};
}

struct KillSDMEvent;

class BSTGlobalEvent {
public:
    template <class T>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        EventSource(void* apKillSDMSource);

        bool bInitialized;
        BSTEventSource<T> source;
    };
};

class TESProduceForm : public BaseFormComponent {
public:
    bool HandleActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef) const;
    static void UpdateProduce3D(TESObjectREFR& arRef, NiAVObject* apObj3D, bool abForce);

    BGSSoundDescriptorForm* pHarvestSound;
    TESBoundObject* pProduceItem;
    unsigned char iProduceChance[4];
};

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_2;
extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

BSTEventSource<TESHarvestEvent::ItemHarvested>* TESHarvestEvent_QEventSource();

inline PlayerCharacter* PlayerCharacter::GetSingleton() { return pPlayer_2; }
void TESForm_SetEmpty(TESForm* apForm, bool abReset);

// Sets the thread's memory context for the scope and restores the previous one on exit.  src: PC_PDB_2019 (members)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abSkip, const char* apFile, int aiLine) : ePreviousContext(etMemContextS)
    {
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = ePreviousContext; }

    MEM_CONTEXT ePreviousContext;
};

// src: PC_PDB_2019 0x1401620f0
bool TESProduceForm::HandleActivate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef) const
{
    AutoMemContext memContext(MEM_CONTEXT_FORM_ACTIVATE, false, nullptr, 0);
    bool result = false;
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(false, true);
    Actor* actor = apActionRef ? apActionRef->AsActor() : nullptr;
    if (apItemActivated && actor) {
        if (!apItemActivated->IsHarvested() && pProduceItem) {
            result = true;
            bool isPlayer = actor == TESObjectREFR_pPlayerRefr;
            bool isCommanded = PlayerCharacter::GetSingleton()->GetActorDoingPlayerCommand() == actor;
            BGSSoundDescriptorForm* harvestSound = nullptr;
            if (isPlayer || isCommanded) {
                if (pHarvestSound) {
                    harvestSound = pHarvestSound;
                } else if (BGSPickupPutdownSounds::GetPickupSound(pProduceItem, false)) {
                    harvestSound = BGSPickupPutdownSounds::GetPickupSound(pProduceItem, false);
                } else {
                    TESForm* defaultSound = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultObjectA[173];
                    if (defaultSound)
                        harvestSound = reinterpret_cast<BGSSoundDescriptorForm*>(defaultSound);
                }
                if (isPlayer) {
                    PickRefStateChangedEvent pickEvent = { true, true };
                    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
                        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent) BSTGlobalEvent::EventSource<PickRefStateChangedEvent>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
                    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->source.Notify(pickEvent);
                }
                TESHarvestEvent::ItemHarvested harvestEvent = { pProduceItem, apItemActivated, actor };
                TESHarvestEvent_QEventSource()->Notify(harvestEvent);
            }
            {
                TESBoundObject* produceItem = pProduceItem;
                float fharvestCount = 1.0f;
                BGSObjectInstance objInstance(produceItem, nullptr);
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_HARVEST_COUNT, actor, &objInstance, &fharvestCount);
                int wholeCount = static_cast<int>(fharvestCount);
                unsigned short harvestCount = static_cast<unsigned short>(wholeCount + (fharvestCount - static_cast<float>(wholeCount) >= 0.5f));
                if (produceItem->cFormType == 0x38) {
                    BSScrapArray<CALCED_OBJECT> calcobjA(16);
                    static_cast<TESLevItem*>(produceItem)->CalculateCurrentFormList(PlayerCharacter::GetSingleton()->GetLevel(), harvestCount, calcobjA, LLABF_NONE,
                                                                                     true, nullptr, nullptr);
                    actor->AddCalcedObjectsToInventory(calcobjA, true, nullptr);
                    if (isPlayer) {
                        for (uint32_t index = 0; index < calcobjA.size; ++index) {
                            UIUtils::PlayMenuSound(harvestSound, true);
                            // Q14: the entry's byte offset is kept in its own variable (both reads index the buffer by it).
                            uint64_t offset = index * sizeof(CALCED_OBJECT);
                            BGSObjectInstance itemInstance(calcobjA.QItemAt(offset).pForm, nullptr);
                            if (!apItemActivated->IsAnOwner(PlayerCharacter::GetSingleton(), true, false) && !apItemActivated->spExtraList->GetOwnedNoCrime())
                                PlayerCharacter::GetSingleton()->StealAlarm(apItemActivated, &itemInstance, calcobjA.QItemAt(offset).iCount, 0, apItemActivated->GetOwner(), false);
                        }
                    }
                } else {
                    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewExtra;
                    if ((isPlayer || isCommanded) && !apItemActivated->IsAnOwner(PlayerCharacter::GetSingleton(), true, false) &&
                        !apItemActivated->spExtraList->GetOwnedNoCrime()) {
                        spnewExtra = new ExtraDataList;
                        spnewExtra->SetOwnership(apItemActivated->GetOwner(), false);
                        actor->AddBoundObjectItem(produceItem, spnewExtra, harvestCount, nullptr);
                        BGSObjectInstance stolenInstance(produceItem, spnewExtra->GetInstanceData());
                        PlayerCharacter::GetSingleton()->StealAlarm(apItemActivated, &stolenInstance, harvestCount, 0, apItemActivated->GetOwner(), true);
                    } else {
                        actor->AddBoundObjectItem(produceItem, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>(), harvestCount, nullptr);
                    }
                    if (isPlayer)
                        UIUtils::PlayMenuSound(harvestSound, true);
                }
                apItemActivated->AddChange(0x200000);
                TESForm_SetEmpty(apItemActivated, true);
            }
            UpdateProduce3D(*apItemActivated, apItemActivated->Get3D(), true);
        } else {
            result = false;
        }
    }
    return result;
}
