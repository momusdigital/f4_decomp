// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "ActorState.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include "AITimeStamp.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"

// @f4 0x140e986d0  game/ai/PlayerCharacter.cpp:1094
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_dtor {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts, virtual slots)

class TESQuest;
class BGSLocation;
class TESObjectCELL;
class TESWorldSpace;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct PositionPlayerEvent;
struct PickRefUpdateEvent;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; struct PerkValueChangedEvent; }
class MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
class TESFaction;
class TESClass;
class AlchemyItem;
class Crime;
class BGSTextureSet;
class TESRace;
class EffectSetting;
class ItemChange;
class ActorValueInfo;
class BGSScene;
class TESObjectWEAP;
class CombatGroup;
class DialoguePackage;
class BGSNote;
class BSPathingSolution;
class Projectile;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class TESQuestStageItem;
class BGSInstancedQuestObjective;
class EquippedItem;
class ParentSpaceNode;
class TeleportLink;
class QuestTarget;
class hknpBSMouseSpringAction { public: void removeReference(); };
class BipedAnim;
class NiTexture;
class HandleManager;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor, the destructor and Clear with
// its parameter); a private stand-in until include/ has the array template itself
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

template <>
class BSTArray<EquippedItem, BSTArrayHeapAllocator> : protected BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
};

template <>
class BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> : protected BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }
    void Clear(bool abFreeMemory);
};

// src: PDB 1.10.155 (the allocator core's members, QBuffer and Deallocate); a private stand-in until include/ has it
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (refcount member, IncRef and DecRef and the inline operator delete of the game's allocation)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedExchangeAdd(reinterpret_cast<long*>(&uiRefCount), -1) - 1; }
    void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }

    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

private:
    T* pPtr;
};

class BipedAnim : public BSIntrusiveRefCounted
{
public:
    ~BipedAnim();
};

// src: PDB 1.10.155 (the virtual destructor and DeleteThis in slot 1, the reference count at +8, DecRefCount)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int DecRefCount()
    {
        unsigned int uiCount = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if (!uiCount)
            DeleteThis();
        return uiCount;
    }

protected:
    unsigned int m_uiRefCount;

public:
    unsigned char unknown00C[0x4];
};



// src: PDB 1.10.155 (the virtual destructor; the other slots by their offset)
class NiAVObject : public NiRefObject
{
public:
    virtual ~NiAVObject();
    virtual void GetRTTI();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028Virtual();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild();
    virtual void InsertChildAt();
    virtual void unknown1E0();
    virtual void unknown1E8(NiAVObject* object);

    uint8_t unknown010Bytes[0x18];
    NiAVObject* m_pkParent;
    uint8_t unknown030Bytes[0x38];
};

class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
};

class NiLight : public NiAVObject
{
public:
    virtual ~NiLight();
};

class BSLight : public NiAVObject
{
public:
    virtual ~BSLight();
};

class ImageSpaceModifierInstanceDOF : public NiRefObject
{
};

// src: PDB 1.10.155 (the pointer member, the destructor and the assignment from a raw pointer)
template <class TupleFirst, class TupleSecond>
struct BSTTuple
{
    TupleFirst first;
    TupleSecond second;
};

// src: PDB 1.10.155 (the item and next members, the destructor); the clearing loop and the inline operator delete
// are the game's allocation form; a private stand-in until include/ has it with its members
template <class T>
class BSSimpleList
{
public:
    ~BSSimpleList();

    __forceinline void Clear() // the game inlines this clearing into the destructor
    {
        while (m_pkNext)
        {
            BSSimpleList* pNext = m_pkNext->m_pkNext;
            m_pkNext->m_pkNext = nullptr;
            delete m_pkNext;
            m_pkNext = pNext;
        }
        m_item = T();
    }

    void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// src: PDB 1.10.155 (the lock, the sink arrays and the notifying byte at their offsets, UnregisterSink and Notify);
// the destructor is declared only, as the game's copy is kept out of line; a private stand-in until include/ has it
template <class T>
class BSTEventSource
{
public:
    ~BSTEventSource();
    void UnregisterSink(BSTEventSink<T>* sink);
    void Notify(const T& event);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    uint8_t unknown051[0x7];
};

template <class T>
class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();

    uint8_t unknown008[0x10];
};

struct CrimeGoldStruct { uint8_t unknown000[0x10]; };
struct StolenItemValueStruct { uint8_t unknown000[0x8]; };
struct FriendshipFactionsStruct { uint8_t unknown000[0x8]; };
struct SayOnceTimeStampStruct { uint32_t unknown000; uint32_t unknown004; };

template <class EntryMapKey, class EntryMapValue, class EntryMapStorage>
struct BSTScatterTableEntry
{
    EntryMapKey key;
    EntryMapValue value;
    uint64_t hash;
};

struct BSTScatterTableDefaultKVStorage;
template <class HashMapKey> struct BSTScatterTableDefaultHashPolicy;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class MapKey, class MapValue, class MapStorage, class MapHashPolicy, class MapAllocator, unsigned int TableSize>
struct BSTScatterTableTraits
{
    typedef MapKey KeyType;
    typedef MapValue ValueType;
    typedef BSTScatterTableEntry<MapKey, MapValue, MapStorage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::KeyType& key, const typename Traits::ValueType& value);

    unsigned int unknown000;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    uint8_t GetRTTI[0x10];
    typename Traits::EntryType* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct(const TESFaction* const& key, const CrimeGoldStruct& value); // BSTScatterTableKernel<BSTScatterTableTraits<TESFaction const *, CrimeGoldStruct, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFaction const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const *, CrimeGoldStruct, BSTScatterTableDefaultKVStorage> >, 8> >::NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct(const TESFaction* const& key, const StolenItemValueStruct& value); // BSTScatterTableKernel<BSTScatterTableTraits<TESFaction const *, StolenItemValueStruct, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFaction const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const *, StolenItemValueStruct, BSTScatterTableDefaultKVStorage> >, 8> >::NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct(const TESFaction* const& key, const FriendshipFactionsStruct& value); // BSTScatterTableKernel<BSTScatterTableTraits<TESFaction const *, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TESFaction const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFaction const *, FriendshipFactionsStruct, BSTScatterTableDefaultKVStorage> >, 8> >::NoOpFunctor
void BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct(const unsigned int& key, const SayOnceTimeStampStruct& value); // BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, SayOnceTimeStampStruct, BSTScatterTableDefaultKVStorage> >, 8> >::NoOpFunctor

inline void NoOpScatterDestroy(const TESFaction* const& key, const CrimeGoldStruct& value) { BSTScatterTableKernel_NoOpFunctor_CrimeGoldStruct(key, value); }
inline void NoOpScatterDestroy(const TESFaction* const& key, const StolenItemValueStruct& value) { BSTScatterTableKernel_NoOpFunctor_StolenItemValueStruct(key, value); }
inline void NoOpScatterDestroy(const TESFaction* const& key, const FriendshipFactionsStruct& value) { BSTScatterTableKernel_NoOpFunctor_FriendshipFactionsStruct(key, value); }
inline void NoOpScatterDestroy(const unsigned int& key, const SayOnceTimeStampStruct& value) { BSTScatterTableKernel_NoOpFunctor_SayOnceTimeStampStruct(key, value); }

template <class Traits, class MapKey, class MapValue>
inline void DestroyScatterValue(const MapKey& key, MapValue& value)
{
    NoOpScatterDestroy(key, value);
}

template <class Traits, class MapKey, class T>
inline void DestroyScatterValue(const MapKey& key, T*& value)
{
    delete value;
}

// src: PDB 1.10.155 (the kernel's size, free count and table pointer at their offsets, the protected destructor);
// Clearing empties the occupied entries and restores the free count to the size, as the game's copy does
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
protected:
    ~BSTScatterTableBase();

public:
    __forceinline void Clear()
    {
        if (this->pTable)
        {
            unsigned int count = this->uiSize;
            typename Traits::EntryType* entry = this->pTable;
            while (count--)
            {
                if (entry->hash)
                {
                    DestroyScatterValue<Traits>(entry->key, entry->value);
                    entry->hash = 0;
                }
                ++entry;
            }
        }
        else
            this->uiSize = 0;
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }
};

template <class T>
class BSTHashMapBase
{
public:
    uint64_t unknown000;
};

template <class MapKey, class MapValue>
struct BSTDefaultScatterTable;

template <class MapKey, class MapValue, template <class, class> class MapTable>
class BSTHashMap : public BSTHashMapBase<BSTScatterTableTraits<MapKey, MapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapKey>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapKey, MapValue, BSTScatterTableDefaultKVStorage> >, 8> >,
    public BSTScatterTableBase<BSTScatterTableTraits<MapKey, MapValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MapKey>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<MapKey, MapValue, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

class QuestTargetArray : public BSTArray<QuestTarget, BSTArrayHeapAllocator>
{
public:
    void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }
};

// src: PDB 1.10.155 (the handle members and Release); IsValid and Stop are bound through their placeholders below
class BSSoundHandle
{
public:
    bool Release(bool abAllowRelease);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
    uint8_t unknown006[0x2];
};

bool BSSoundHandle_IsValid(BSSoundHandle* handle); // BSSoundHandle::IsValid
bool BSSoundHandle_Stop(BSSoundHandle* handle); // BSSoundHandle::Stop
void TESObjectREFR_Events_UnregisterForHit(BSTEventSink<TESHitEvent>* sink); // TESObjectREFR_Events::UnregisterForHit
void NiFree(void* ptr);

struct CustomMarkerUpdate
{
    struct Event { Event() {} };
};

BSTEventSource<CustomMarkerUpdate::Event>& CustomMarkerUpdate_QEventSource(); // CustomMarkerUpdate::`anonymous namespace'::QEventSource

extern BSSoundHandle BSSoundHandle_NullHandle;
extern int BSUntypedPointerHandle_21_5_hNull;
extern void* pLastActivatedRef;
extern void* TESObjectREFR_pPlayerRefr;

// src: PDB 1.10.155 (the two arrays and the start and end points, Clear and the destructor)
class TeleportPath
{
public:
    ~TeleportPath();
    void Clear();
    void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }

    BSTArray<ParentSpaceNode, BSTArrayHeapAllocator> Spaces;
    BSTArray<TeleportLink, BSTArrayHeapAllocator> Doors;
    NiPoint3 Start;
    NiPoint3 End;
    bool bWorldMapOnly;
    uint8_t unknown049[0x7];
};

class ViewCaster
{
public:
    ~ViewCaster();
};

extern ViewCaster* BSTSingletonSDMBase_pinstanceS_ViewCaster;

class PlayerCamera
{
public:
    virtual ~PlayerCamera();
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class UIManager
{
public:
    uint8_t unknown000[0x18];
    BSTEventSource<MenuOpenCloseEvent> unknown018;
    BSTEventSource<MenuModeChangeEvent> unknown070;
};

extern UIManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

class BSInputEnableManager
{
public:
    void UnregisterForUserEventEnabled(BSTEventSink<UserEventEnabledEvent>* sink);
    void UnregisterForOtherEventEnabled(BSTEventSink<OtherEventEnabledEvent>* sink);
};

extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

template <class T, class Manager>
struct BSPointerHandleManagerInterface
{
    static void Destroy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle);
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle);
};

class BSTextureDB
{
public:
    struct DBTraits { uint8_t unknown000[0x8]; };
};

namespace BSResource
{
    struct EntryBase { uint8_t unknown000[0x8]; };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* entry);
    };

    template <class DBTraits, class DB> struct EntryDBTraits { struct CArgs { uint8_t unknown000[0x8]; }; };
    template <class DBTraits> class EntryDB;
    template <class T, class EntryArgs> class Entry : public EntryBase { public: T value; EntryArgs args; };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* entry);
        BSTArray<E*, BSTArrayHeapAllocator> entries;
    };

    template <class DBTraits>
    class EntryDB
    {
    public:
        struct QueueRing
        {
            EntryQueue<Entry<NiPointer<NiTexture>, typename EntryDBTraits<DBTraits, EntryDB<DBTraits> >::CArgs> > aQueues[64];
            unsigned int uiCurrentQueue;
            void Push(Entry<NiPointer<NiTexture>, typename EntryDBTraits<DBTraits, EntryDB<DBTraits> >::CArgs>* apEntry, bool abDelay)
            {
                unsigned int uiIndex = uiCurrentQueue;
                if (abDelay)
                    uiIndex += 63;
                aQueues[uiIndex & 63].Push(apEntry);
            }
        };
        uint8_t unknown000[0x22700];
        QueueRing ReleaseQueues;
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
extern TextureEntry* hPipBoyLightGoboTexture;
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

class IOTask
{
public:
    virtual ~IOTask();
    uint8_t unknown008[0x28];
    long iRefCount;
};

class RefCountedEntryPtr
{
public:
    RefCountedEntryPtr& operator=(IOTask* ptr)
    {
        if (m_ptr != ptr)
        {
            IOTask* oldPtr = m_ptr;
            if (ptr)
                _InterlockedIncrement(&ptr->iRefCount);
            m_ptr = ptr;
            if (oldPtr && _InterlockedDecrement(&oldPtr->iRefCount) == 0)
                delete oldPtr;
        }
        return *this;
    }

private:
    IOTask* m_ptr;
};

extern RefCountedEntryPtr PerkUtilities_spGrenadeTrajectoryPreload;

class BGSCharacterTint
{
public:
    class Entry;

    class Entries
    {
    public:
        ~Entries() { Clear(); }
        void Clear();
        void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }

        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
    };
};

struct PlayerCoverData { uint8_t unknown000[0x2C]; };

struct SubgraphHandle { uint32_t unknown000; uint32_t unknown004; };

struct PLAYER_TARGET_LOC { uint8_t unknown000[0x60]; };

struct XPChangeData { uint8_t unknown000[0x10]; };

template <class T>
struct BSTOptional
{
    ~BSTOptional()
    {
        if (GetRTTI)
        {
            value.~T();
            GetRTTI = false;
        }
    }

    T value;
    bool GetRTTI;
    uint8_t unknown011[0x3];
};

class EquippedItem
{
public:
    ~EquippedItem();
    uint8_t unknown000[0x8];
};

class BGSInstancedQuestObjective
{
public:
    uint8_t unknown000[0x8];
};

class QuestTarget
{
public:
    uint8_t unknown000[0x8];
};


// IMovementInterface::~IMovementInterface (0x1424ef0d0, COMDAT-folded base destructor).
struct IMovementInterface_dtor_
{
    virtual ~IMovementInterface_dtor_();
};

class IMovementPlayerControlsFilter : public IMovementInterface_dtor_
{
};

// src: PDB 1.10.155 (the bases in declaration order, GetHandle and its return type)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual ~TESObjectREFR();
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint8_t IsBhkRigidBody[0x58];
};

class AIProcess
{
public:
    ~AIProcess();
    void operator delete(void* ptr) { MemoryManager::Instance().Deallocate(ptr, false); }

    uint8_t unknown000[0xE8];
};

// src: PDB 1.10.155 (the bases, the current process at +0x300 and DestroyActorMover)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    virtual ~Actor();

protected:
    virtual void DestroyActorMover();

public:
    uint8_t unknown2D0[0x30];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x188];
};

template <class MapKey, class MapValue>
class NiTMapItem
{
};

template <class T>
class DFALL
{
};

template <class Items, class MapKey, class MapValue>
class NiTMapBase
{
public:
    virtual ~NiTMapBase()
    {
        RemoveAll();
        NiFree(GetRTTI);
    }
    void RemoveAll();

    uint8_t unknown008[0x8];
    void* GetRTTI;
    uint8_t unknown018[0x8];
};

template <class MapKey, class MapValue>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<MapKey, MapValue> >, MapKey, MapValue>
{
public:
    ~NiTMap() { this->RemoveAll(); }
};

class PlayerAutoAimActorEvent;
class PlayerCommandTypeEvent;

enum PLAYER_ACTION { };
enum DEFAULT_OBJECT { };
enum DialogueQueuedControlsSwitch { };

// src: PDB 1.10.155 (the bases and every member at its offset, the destructor, DestroyMouseSprings, Set3D,
// StopIronSightsImageSpace, ClearMapMarkerArray and RemovePlayerMapMarker)
class PlayerCharacter : public Actor, public BSTEventSource<BGSActorCellEvent>, public BSTEventSource<BGSActorDeathEvent>, public BSTEventSource<PositionPlayerEvent>, public BSTEventSource<PickRefUpdateEvent>, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent>, public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public IMovementPlayerControlsFilter
{
public:
    struct PlayerActionObject { uint8_t unknown000[0xC]; };
    enum GrabbingType { };

    virtual ~PlayerCharacter();
    void DestroyMouseSprings();
    virtual void Set3D(NiAVObject* object, bool flag);
    void StopIronSightsImageSpace();
    void ClearMapMarkerArray();
    void RemovePlayerMapMarker();

    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;
    BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable> StolenItemValueMap;
    PlayerCoverData CoverData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCommandWaitMarker;
    BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable> FactionOwnerFriendsMap;
    uint8_t unknown6F8[0x8];
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> CurrentMapMarkers;
    BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator> VelocityArray;
    BSTArray<BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> RunesCast;
    BSTArray<TESImageSpaceModifier*, BSTArrayHeapAllocator> pAnimationImageSpaceModifierA;
    BSTArray<ImageSpaceModifierInstanceForm*, BSTArrayHeapAllocator> pAnimationImageSpaceInstanceA;
    BSTArray<BSTTuple<NiPointer<NiLight>, bool>, BSTArrayHeapAllocator> PlayerLights;
    BSSimpleList<TESQuestStageItem*> listQuestLog;
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
    BSTHashMap<TESQuest*, QuestTargetArray*, BSTDefaultScatterTable> QuestTargets;
    BSTHashMap<unsigned int, SayOnceTimeStampStruct, BSTDefaultScatterTable> CurrentSayOnceInfosMap;
    BSTHashMap<unsigned int, SayOnceTimeStampStruct, BSTDefaultScatterTable> CurrentSpeechRepeatMap;
    BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > DroppedRefList;
    NiTMap<unsigned int, unsigned char> RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    BSTSmallArray<SubgraphHandle, 2> PipboyAnimSubGraph;
    PLAYER_TARGET_LOC kQueuedTargetLoc;
    PLAYER_TARGET_LOC QueuedFlightLoc;
    uint8_t unknown9A8[0x8];
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    BSTArray<unsigned int, BSTArrayHeapAllocator> RumorTopicInfoList;
    unsigned int TestChallangeInfoID;
    uint32_t unknown9F4;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int iNumberofStealWarnings;
    float fStealWarningTimer;
    int iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    AITimeStamp WarnToLeaveTimeStamp;
    AITimeStamp UsingTeleportDoorTimeStamp;
    NiPointer<ImageSpaceModifierInstanceDOF> spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    unsigned int iJailSentence;
    uint32_t unknownA34;
    NiPointer<NiAVObject> spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int iVampireFeedDetection;
    unsigned int uiMapMarkerIterator;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hForceActivateRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLoopingActivateRef;
    unsigned int uiDialogueCameraLastSceneID;
    PlayerActionObject PlayerActionObjectsA[15];
    PLAYER_ACTION eMostRecentAction;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorDoingPlayerCommand;
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    unsigned int uiSecondsToSleepPerUpdate;
    unsigned int uiSleepSeconds;
    BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> sp1stPersonBipedAnim;
    NiPointer<NiNode> sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int ihourstosleep;
    int iAmountStolenSold;
    unsigned int uiValueStolen;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastRiddenMount;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned int uiSkillTrainingsThisLevel;
    uint32_t unknownBD4;
    TESClass* pDefaultClass;
    unsigned int pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    unsigned __int64 iLastPlayingTimeUpdate;
    unsigned __int64 iTotalPlayingTime;
    unsigned int iCharacterSeed;
    uint32_t unknownC1C;
    TESForm* pLastKnownGoodLocation;
    NiPointer<BSLight> sp1stPersonLight;
    NiPointer<BSLight> sp3rdPersonLight;
    NiPointer<BSLight> spPipboyLight;
    NiPointer<NiLight> spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHomingTarget;
    float fHomingTargetTimer;
    NiPointer<NiAVObject> spTargeted3D;
    CombatGroup* pCombatGroup;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> ActorsToDisplayOnTheHUDArray;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;
    unsigned int iTeammateCount;
    float fCombatTimer;
    float fYieldTimer;
    float fChaseTimer;
    float fDrawSheatheSafetyTimer;
    unsigned int uiActiveCombatantCount;
    BGSLocation* pCurrentLocation;
    AITimeStamp fCachedVelocityTimeStamp;
    float fTelekinesisDistance;
    float fCommandTimer;
    float fDialogueCameraChangeRate;
    float fFireWeaponEventTimer;
    DEFAULT_OBJECT aeAnimationObjectAction;
    GrabbingType eGrabType;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAssumedIdentity;
    char cMurder;
    unsigned char _PerkCount;
    unsigned char byCharGenFlag;
    uint8_t unknownCF3[0x5];
    Crime* pResistArrestCrime;
    BGSCharacterTint::Entries* pTintingData;
    BGSTextureSet* pComplexion;
    TESRace* pCharGenRace;
    EffectSetting* pCurrentAlchemyEffect;
    ItemChange* pCurrentTemperingInventoryItem;
    TESObjectREFR* pCommandTarget;
    TESObjectREFR* pWalkThroughDoor;
    int eCurrentCommand;
    int ePlayerDialogueInput;
    const ActorValueInfo* pStimpakTarget;
    float fVATSCriticalCharge;
    unsigned int uiVATSCriticalCount;
    unsigned int uiMaxVATSCriticalCount;
    float fTimeBlendingOutFirstPersonOffset;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hLastMagnetismActor;
    NiPoint3 MagnetismActorPos;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorkstationBeingLeft;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActorLeavingWorkstation;
    BGSScene* pAllowDialogueCameraScene;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHelloActor;
    TESObjectREFR* pWeaponAmmoRef;
    int EquippingAmmoCount;
    float fDialogueCameraResumeTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;
    TeleportPath* pLastUsedPowerArmorMarkerPath;
    TESObjectWEAP* pLastUsedThrownWeapon;
    BSSoundHandle hPowerArmorInteriorSoundHandle;
    BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, float>, BSTArrayHeapAllocator> LockedTerminalsA;
    BSTArray<BSTTuple<int, int>, BSTArrayHeapAllocator> BoneMapping1stTo3rdA;
    BSTOptional<XPChangeData> SyncedXPChange;
    DialogueQueuedControlsSwitch eQueuedSwitch;
    unsigned int CharGenHUDMode;
    uint8_t unknownDFC[0x7];
    uint8_t unknownE03[0xD];
};

// src: PC_PDB_2019 0x140e986d0
PlayerCharacter::~PlayerCharacter()
{
    pLastActivatedRef = nullptr;
    TESObjectREFR_Events_UnregisterForHit(static_cast<BSTEventSink<TESHitEvent>*>(this));
    TESObjectREFR_pPlayerRefr = nullptr;

    delete pCurrentProcess;
    pCurrentProcess = nullptr;

    if (spAutoAimDebugSphere)
    {
        spAutoAimDebugSphere->m_pkParent->unknown1E8(spAutoAimDebugSphere);
        spAutoAimDebugSphere = nullptr;
    }

    DestroyMouseSprings();
    Actor::DestroyActorMover();

    listQuestLog.Clear();
    QuestTargets.Clear();
    listObjectives.Clear(true);
    PlayerLights.Clear(true);

    PlayerCharacter::Set3D(nullptr, true);

    if (BSSoundHandle_IsValid(&MagicFailureSound))
    {
        BSSoundHandle_Stop(&MagicFailureSound);
        MagicFailureSound.Release(true);
        MagicFailureSound = BSSoundHandle_NullHandle;
    }

    DroppedRefList.Clear();

    StopIronSightsImageSpace();
    ClearMapMarkerArray();
    RemovePlayerMapMarker();

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& rPA = hLastUsedPowerArmor;
    rPA.iBits = BSUntypedPointerHandle_21_5_hNull;
    pLastUsedPowerArmorMarkerPath->Clear();
    CustomMarkerUpdate_QEventSource().Notify(CustomMarkerUpdate::Event());

    delete pPlayerMarkerPath;
    pPlayerMarkerPath = nullptr;
    delete pLastUsedPowerArmorMarkerPath;
    pLastUsedPowerArmorMarkerPath = nullptr;

    if (BSTSingletonSDMBase_pinstanceS_ViewCaster)
    {
        BSTSingletonSDMBase_pinstanceS_ViewCaster->~ViewCaster();
        BSTSingletonSDMBase_pinstanceS_ViewCaster = nullptr;
    }
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera)
    {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->~PlayerCamera();
        BSTSingletonSDMBase_pinstanceS_PlayerCamera = nullptr;
    }
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unknown018.UnregisterSink(static_cast<BSTEventSink<MenuOpenCloseEvent>*>(this));
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unknown070.UnregisterSink(static_cast<BSTEventSink<MenuModeChangeEvent>*>(this));
    }
    if (BSTSingletonSDMBase_pinstanceS_BSInputEnableManager)
    {
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UnregisterForUserEventEnabled(static_cast<BSTEventSink<UserEventEnabledEvent>*>(this));
        BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UnregisterForOtherEventEnabled(static_cast<BSTEventSink<OtherEventEnabledEvent>*>(this));
    }
    static_cast<BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>&>(*this).UnregisterSink(static_cast<BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>*>(this));

    CrimeGoldMap.Clear();
    StolenItemValueMap.Clear();
    FactionOwnerFriendsMap.Clear();
    CurrentSayOnceInfosMap.Clear();
    CurrentSpeechRepeatMap.Clear();

    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(hCommandWaitMarker);

    if (pWeaponAmmoRef)
    {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(pWeaponAmmoRef->GetHandle());
        pWeaponAmmoRef = nullptr;
    }

    if (TextureEntry* entry = hPipBoyLightGoboTexture)
    {
        BSResource::EntryDB<BSTextureDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        hPipBoyLightGoboTexture = nullptr;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry))
            db->ReleaseQueues.Push(entry, true);
    }

    delete pTintingData;

    hPowerArmorInteriorSoundHandle.Release(true);

    PerkUtilities_spGrenadeTrajectoryPreload = nullptr;
}
}   // namespace ns_PlayerCharacter_dtor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
