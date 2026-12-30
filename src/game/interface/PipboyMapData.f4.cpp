// Functions of game/interface/PipboyMapData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "ActorValueOwner.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <windows.h>
#include <math.h>
#include <float.h>
#include <xmmintrin.h>
#include <smmintrin.h>
#include "MemoryManager.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <Windows.h>
#include "NiRefObject.h"
#include <new>
#include <functional>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/PipboyValue.h"
#include "ActorValue.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIterator.h"
#include "NiPointer.h"
#include "Actor.h"
#include "types/BGSActorCellEvent.h"
#include "types/PipboyThrottleManager.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/MapMarkerData.h"
#include "AIProcess.h"
#include "types/BGSQuestObjective.h"
#include "types/BSBinarySerializer.h"
#include "enums/QUEST_OBJECTIVE_STATE.h"

// @f4 0x140c23490  game/interface/PipboyMapData.cpp:125
namespace ns_PipboyMapData_ctor {
void BSTArrayHeapAllocator_ctor(void* apAllocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(void* apBase);        // BSTArrayBase::BSTArrayBase

extern const uint32_t BSTScatterTableKernel_deadbeef_MapMarkerData;   // BSTScatterTable sentinel (MapMarkerData const* -> PipboyObject*)
extern const uint32_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR;   // BSTScatterTable sentinel (uint32 -> ObjectRefHandle)
extern const uint32_t BSTScatterTableKernel_deadbeef_BSPointerHandle_PipboyObject;   // BSTScatterTable sentinel (ObjectRefHandle -> PipboyObject*)

struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }



// BSTHashMap<K, V> scatter table; S is the instantiation's empty-chain sentinel.
template <const uint32_t* S>
class BSTHashMap {
public:
    BSTHashMap() : uiCapacity(0), uiFree(0), uiFreeIndex(0), pSentinel(S), pEntries(0) {}
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;         // 0c
    uint32_t uiFree;             // 10
    uint32_t uiFreeIndex;        // 14
    const uint32_t* pSentinel;   // 18
    uint64_t unk20;
    void* pEntries;              // 28
};

struct PipboyArray {
    PipboyArray() {
        BSTArrayHeapAllocator_ctor(&Allocator);
        BSTArrayBase_ctor(&Base);
    }
    BSTArrayHeapAllocator Allocator;   // 00
    BSTArrayBase Base;                 // 10
    uint32_t pad14;
};

class PipboyObject : public PipboyValue {
};

class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyThrottleManager& arThrottleManager, PipboyValue& arRootValue);
    virtual ~PipboyDataGroup();
    uint64_t unk08;
    uint64_t pSinksA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t PipboyDataMutex_CriticalSection_DebugInfo;
    uint64_t unk68;
    uint64_t PipboyDataMutex_CriticalSection_OwningThread;
    uint64_t PipboyDataMutex_CriticalSection_LockSemaphore;
    uint64_t PipboyDataMutex_CriticalSection_SpinCount;
    uint64_t rThrottleManager;
    uint64_t rRootValue;
};

class PipboyMapData : public PipboyDataGroup,
    public BSTEventSink<TravelMarkerStateChange::Event>,
    public BSTEventSink<PlayerUpdateEvent>,
    public BSTEventSink<BGSActorCellEvent>,
    public BSTEventSink<TESQuestEvent::Event>,
    public BSTEventSink<PlayerCharacterQuestEvent::Event>,
    public BSTEventSink<CustomMarkerUpdate::Event>,
    public BSTEventSink<LocationMarkerArrayUpdate::Event>,
    public BSTEventSink<LocalMapCameraUpdate::Event>,
    public BSTEventSink<TESLocationClearedEvent>,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent> {
public:
    PipboyMapData(PipboyThrottleManager& arThrottleManager, PipboyObject& arMapObject);

    PipboyObject& rMapObject;                                // e8
    BSTHashMap<&BSTScatterTableKernel_deadbeef_MapMarkerData> TravelLocationsMarkers;       // f0
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR> TravelLocationRefrHandles;    // 120
    PipboyArray DoorMarkers;                                 // 150
    PipboyArray DoorRefrHandles;                             // 168
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSPointerHandle_PipboyObject> LocalQuestMarkers;            // 180
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSPointerHandle_PipboyObject> WorldQuestMarkers;            // 1b0
    NiPoint3 PlayerLastLocalPosition;                        // 1e0
    NiPoint3 PlayerLastWorldPosition;                        // 1ec
    PipboyObject* pLocalPlayerMarker;                        // 1f8
    PipboyObject* pWorldPlayerMarker;                        // 200
    PipboyObject* pLocalCustomMarker;                        // 208
    PipboyObject* pWorldCustomMarker;                        // 210
    PipboyObject* pLocalPowerArmorMarker;                    // 218
    PipboyObject* pWorldPowerArmorMarker;                    // 220
    PipboyObject* pWorldMapExtents;                          // 228
    PipboyObject* pLocalMapExtents;                          // 230
};

// src: PC_PDB_2019 0x140c23490
PipboyMapData::PipboyMapData(PipboyThrottleManager& arThrottleManager, PipboyObject& arMapObject)
    : PipboyDataGroup(arThrottleManager, arMapObject),
      rMapObject(arMapObject),
      pLocalPlayerMarker(0),
      pWorldPlayerMarker(0),
      pLocalCustomMarker(0),
      pWorldCustomMarker(0),
      pLocalPowerArmorMarker(0),
      pWorldPowerArmorMarker(0) {
}
}   // namespace ns_PipboyMapData_ctor

// @f4 0x140c24390  game/interface/PipboyMapData.cpp:877
namespace ns_PipboyMapData_ProcessEvent_TravelMarkerStateChange {
// src: PC_PDB_2019 0x140c24390
// Game/Interface/PipboyMapData.cpp

// Updates the map marker of a reference whose travel marker state changed, under the map's lock: the marker's
// "can travel to", "visible" and type values, then its position.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class MapMarkerData;
class PipboyObject;
class BGSLocation;
class TESObjectCELL;
class PipboyPrimitiveValueCommon;
struct PlayerUpdateEvent;
struct BGSActorCellEvent;
struct TESLocationClearedEvent;
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace TESQuestEvent
{
    struct Event;
}
namespace PlayerCharacterQuestEvent
{
    struct Event;
}
namespace CustomMarkerUpdate
{
    struct Event;
}
namespace LocationMarkerArrayUpdate
{
    struct Event;
}
namespace LocalMapCameraUpdate
{
    struct Event;
}

// What an event sink answers the event source with
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0   // src: reasoned (the answer this handler gives)
};

// A reference handle.  The engine's handle copies itself, so one returned by value travels through a hidden pointer.
// src: PC_PDB_2019 class layouts (the form of the kit's BSPointerHandle.h)
template <int V0, int V1> class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther)
    {
        iBits = arOther.iBits;
        return *this;
    }

    unsigned int iBits;   // 0x0
};


// A reference.  src: PC_PDB_2019 class layouts (TESForm 0x20, the reference counter at 0x20, data at 0xc0, size 0x110)
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Predestroy();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual BGSLocation* GetEditorLocation();   // slot 76 (+0x260)

    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* pSinksA_pBuffer;
    void* unk070;
    void* unk078;
    void* pPendingRegistersA_pBuffer;
    void* unk088;
    void* unk090;
    void* pPendingUnregistersA_pBuffer;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;   // 0xB8
    OBJ_REFR data;   // 0xC0
    LOADED_REF_DATA* pLoadedData;   // 0xF0
    BGSInventoryList* pInventoryList;   // 0xF8
    ExtraDataList* spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10A
    bool bPredestroyed;   // 0x10B
};

template <class T> class NiPointer;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias keeps the caller's smart pointer out of memory between its uses, as the game's code has it
    static bool __declspec(noalias) GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

// A smart pointer to a reference
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) : m_pObject(0)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);

    T* m_pObject;   // 0x00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

namespace TravelMarkerStateChange
{
    // A travel marker's state changed: its reference and data, and the marker selected on the map
    struct Event
    {
        const RefrHandle hMarkerRef;   // 0x00
        MapMarkerData const* pData;   // 0x08
        const unsigned int SelectedMarkerIndex;   // 0x10
        const bool Discovered;   // 0x14
    };
}

// A marker on the map
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MARKER_SCOPE_LOCAL,
        MARKER_SCOPE_WORLD
    };
};

// The kind of a map marker
enum MARKER_TYPE
{
    MARKER_TYPE_None = 0
};

// The data behind a map marker
class MapMarkerData
{
public:
    bool GetTravelLoc() const;
    bool GetVisible() const;
    bool GetHidden() const;
    MARKER_TYPE GetMarkerType() const;
};

// One primitive value of a pipboy object.  src: PC_PDB_2019 (slots)
template <class T>
class PipboyPrimitiveValue
{
public:
    virtual ~PipboyPrimitiveValue();
    virtual void unresolved_vfunc_1();   // 0x08
    virtual void unresolved_vfunc_2();   // 0x10
    virtual void unresolved_vfunc_3();   // 0x18
    virtual void unresolved_vfunc_4();   // 0x20
    virtual void ValueChanged();         // 0x28

    void* unk08;
    void* unk10;
    T value;   // 0x18
};

// An object shown by the pipboy; its values are looked up by name
class PipboyObject
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName);
    template <class T>
    const T* GetMember(const BSFixedString& arName) const;
};

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
    const entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        const entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
            rValue = pEntry->kValue;
        return pEntry != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// The table a hash map keeps by default
template <class Key, class Value>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                  8> Traits;
};

// The table object sits at +8, after the two empty bases
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableBase<typename Table<Key, Value>::Traits>
{
};

// A four-lane vector, as the physics library's.  src: PC_PDB_2019 (one 16-byte register, aligned)
struct __declspec(align(16)) hkVector4f
{
    hkVector4f() {}
    void setSub(const hkVector4f& arA, const hkVector4f& arB);
    float length3() const;

    __m128 m_quad;
};

extern const __m128 DirectX_g_XMInfinity;   // infinity in every lane

void hkVector4f::setSub(const hkVector4f& arA, const hkVector4f& arB)
{
    m_quad = _mm_sub_ps(arA.m_quad, arB.m_quad);
}

float LengthOf(const __m128& v)
{
    __m128 sq = _mm_mul_ps(v, v);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    sq = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    sq = _mm_and_ps(sq, _mm_cmpneq_ps(sq, DirectX_g_XMInfinity));
    return _mm_cvtss_f32(sq);
}

// The map's sink for travel marker events; its event handler is the map's ProcessEvent
class TravelMarkerEventSink : public BSTEventSink<TravelMarkerStateChange::Event>
{
public:
    virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event& evt,
                                              BSTEventSource<TravelMarkerStateChange::Event>* apSource);
};

// The map's sink for actor value events
class ActorValueEventSink : public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
};

// Stores a flag in its pipboy value when it changed
void SetPipboyValue(PipboyPrimitiveValue<bool>& arValue, bool abValue)
{
    if (arValue.value != abValue)
    {
        arValue.value = abValue;
        arValue.ValueChanged();
    }
}

// Stores the marker type in its pipboy value when it changed
void SetPipboyValue(PipboyPrimitiveValue<unsigned int>& arValue, unsigned int auiValue)
{
    if (arValue.value != auiValue)
    {
        arValue.value = auiValue;
        arValue.ValueChanged();
    }
}

// The data every pipboy screen shares.  src: PC_PDB_2019 (layout, size 0x98)
class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();

    void* unk008;
    void* pSinksA_pBuffer;
    void* unk018;
    void* unk020;
    void* pPendingRegistersA_pBuffer;
    void* unk030;
    void* unk038;
    void* pPendingUnregistersA_pBuffer;
    void* unk048;
    void* unk050;
    void* unk058;
    CRITICAL_SECTION lock;   // 0x60
    void* rThrottleManager;
    void* rRootValue;
};

template <class T>
struct CriticalSectionPolicy
{
    static void Lock(T& arSection) { EnterCriticalSection(&arSection); }
    static void Unlock(T& arSection) { LeaveCriticalSection(&arSection); }
};

// The function object of the first search through the marker's location.  It shares the marker's workshop flags,
// the keyword and the marker type with the search.
// src: reasoned (a stand-in for the lambda of BGSLocation::ForEachSpecialRef<<lambda_ab494eda68996b2ee6fa153a8de869ea>>)
struct WorkshopDataFunctor
{
    WorkshopDataFunctor(bool& arbmarkerToUpdateIsWorkshop, bool& arbexcluded, BGSKeyword*& arpraider,
                        PipboyPrimitiveValue<unsigned int>*& arpmarkerType, const TravelMarkerStateChange::Event& arevt)
        : pbmarkerToUpdateIsWorkshop(&arbmarkerToUpdateIsWorkshop), pbexcluded(&arbexcluded), praider(&arpraider),
          ppmarkerType(&arpmarkerType), pevt(&arevt)
    {
    }

    bool* pbmarkerToUpdateIsWorkshop;   // 0x00
    bool* pbexcluded;   // 0x08
    BGSKeyword** praider;   // 0x10
    PipboyPrimitiveValue<unsigned int>** ppmarkerType;   // 0x18
    const TravelMarkerStateChange::Event* pevt;   // 0x20
};

// The function object of the second search through a location: the keyword and the workshop flag it sets.
// src: reasoned (a stand-in for the lambda of BGSLocation::ForEachSpecialRef<<lambda_f6114e888cdff5f161397da877388832>>)
struct WorkshopKeywordFunctor
{
    WorkshopKeywordFunctor(BGSKeyword*& arpraider, bool& arbcurrentMarkerIsWorkshop)
        : praider(&arpraider), pbcurrentMarkerIsWorkshop(&arbcurrentMarkerIsWorkshop)
    {
    }

    BGSKeyword** praider;   // 0x00
    bool* pbcurrentMarkerIsWorkshop;   // 0x08
};

// Runs a function object over the special references of a location.
// src: PC_PDB_2019 (BGSLocation::ForEachSpecialRef<...>, PipboyMapData.cpp)
void BGSLocation_ForEachSpecialRef_lambda_ab494eda(BGSLocation* apLocation, const WorkshopDataFunctor& arFunctor);
void BGSLocation_ForEachSpecialRef_lambda_f6114e88(BGSLocation* apLocation, const WorkshopKeywordFunctor& arFunctor);

// The pipboy map.  src: PC_PDB_2019 (layout, size 568)
class PipboyMapData : public PipboyDataGroup,
                      public TravelMarkerEventSink,
                      public BSTEventSink<PlayerUpdateEvent>,
                      public BSTEventSink<BGSActorCellEvent>,
                      public BSTEventSink<TESQuestEvent::Event>,
                      public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      public BSTEventSink<CustomMarkerUpdate::Event>,
                      public BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      public BSTEventSink<LocalMapCameraUpdate::Event>,
                      public BSTEventSink<TESLocationClearedEvent>,
                      public ActorValueEventSink
{
protected:
    virtual BSEventNotifyControl ProcessEvent(const TravelMarkerStateChange::Event& evt,
                                              BSTEventSource<TravelMarkerStateChange::Event>* apSource);

private:
    PipboyObject& rMapObject;   // 0xE8
    BSTHashMap<MapMarkerData const*, PipboyObject*, BSTDefaultScatterTable> TravelLocationsMarkers;   // 0xF0
    BSTHashMap<unsigned int, RefrHandle, BSTDefaultScatterTable> TravelLocationRefrHandles;   // 0x120
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> DoorMarkers;   // 0x150
    BSTArray<RefrHandle, BSTArrayHeapAllocator> DoorRefrHandles;   // 0x168
    BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable> LocalQuestMarkers;   // 0x180
    BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable> WorldQuestMarkers;   // 0x1B0
    NiPoint3 PlayerLastLocalPosition;   // 0x1E0
    NiPoint3 PlayerLastWorldPosition;   // 0x1EC
    PipboyObject* pLocalPlayerMarker;   // 0x1F8
    PipboyObject* pWorldPlayerMarker;   // 0x200
    PipboyObject* pLocalCustomMarker;   // 0x208
    PipboyObject* pWorldCustomMarker;   // 0x210
    PipboyObject* pLocalPowerArmorMarker;   // 0x218
    PipboyObject* pWorldPowerArmorMarker;   // 0x220
    PipboyObject* pWorldMapExtents;   // 0x228
    PipboyObject* pLocalMapExtents;   // 0x230

public:
    RefrHandle GetTravelLocationRefr(unsigned int auiTravelLocation) const;

private:
    static void UpdateMarkerPositionFromRef(PipboyObject& arMarker, RefrHandle ahRefr, MapMarker::MARKER_SCOPE aeScope,
                                            float afHeightReference);
};

// The screens of the pipboy; the map is one of them.  src: PC_PDB_2019 (layout)
class PipboyValue;
class _RTL_CRITICAL_SECTION_DEBUG;
class PipboyArray;
class PipboyDataManager
{
public:
    void* unk000;
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    PipboyValue* RootObject_pParentValue;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* RootObject_MemberMap_pTerminator;   // 0x038
    void* unk040;   // 0x040
    void* RootObject_MemberMap_pTable;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* RootObject_AddedMemberIds_pTerminator;   // 0x068
    void* unk070;   // 0x070
    void* RootObject_AddedMemberIds_pTable;   // 0x078
    void* RootObject_RemovedMemberIds_pBuffer;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0A0;   // 0x0A0
    void* unk0A8;   // 0x0A8
    void* StatsData_pSinksA_pBuffer;   // 0x0B0
    void* unk0B8;   // 0x0B8
    void* unk0C0;   // 0x0C0
    void* StatsData_pPendingRegistersA_pBuffer;   // 0x0C8
    void* unk0D0;   // 0x0D0
    void* unk0D8;   // 0x0D8
    void* StatsData_pPendingUnregistersA_pBuffer;   // 0x0E0
    void* unk0E8;   // 0x0E8
    void* unk0F0;   // 0x0F0
    void* unk0F8;   // 0x0F8
    _RTL_CRITICAL_SECTION_DEBUG* StatsData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x100
    void* unk108;   // 0x108
    void* StatsData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x110
    void* StatsData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x118
    void* StatsData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x120
    void* StatsData_rThrottleManager;   // 0x128
    void* StatsData_rRootValue;   // 0x130
    void* unk138;   // 0x138
    void* unk140;   // 0x140
    void* unk148;   // 0x148
    void* unk150;   // 0x150
    void* unk158;   // 0x158
    void* unk160;   // 0x160
    void* StatsData_rPlayerStatsObject;   // 0x168
    PipboyArray* StatsData_pActiveEffectsArray;   // 0x170
    void* unk178;   // 0x178
    void* unk180;   // 0x180
    void* unk188;   // 0x188
    void* StatsData_ActiveEffectsMap_pTerminator;   // 0x190
    void* unk198;   // 0x198
    void* StatsData_ActiveEffectsMap_pTable;   // 0x1A0
    void* unk1A8;   // 0x1A8
    void* unk1B0;   // 0x1B0
    void* unk1B8;   // 0x1B8
    void* StatsData_ActiveEffectEntriesMap_pTerminator;   // 0x1C0
    void* unk1C8;   // 0x1C8
    void* StatsData_ActiveEffectEntriesMap_pTable;   // 0x1D0
    void* unk1D8;   // 0x1D8
    void* unk1E0;   // 0x1E0
    void* SpecialData_pSinksA_pBuffer;   // 0x1E8
    void* unk1F0;   // 0x1F0
    void* unk1F8;   // 0x1F8
    void* SpecialData_pPendingRegistersA_pBuffer;   // 0x200
    void* unk208;   // 0x208
    void* unk210;   // 0x210
    void* SpecialData_pPendingUnregistersA_pBuffer;   // 0x218
    void* unk220;   // 0x220
    void* unk228;   // 0x228
    void* unk230;   // 0x230
    _RTL_CRITICAL_SECTION_DEBUG* SpecialData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x238
    void* unk240;   // 0x240
    void* SpecialData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x248
    void* SpecialData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x250
    void* SpecialData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x258
    void* SpecialData_rThrottleManager;   // 0x260
    void* SpecialData_rRootValue;   // 0x268
    void* unk270;   // 0x270
    void* SpecialData_rSpecialsArray;   // 0x278
    void* unk280;   // 0x280
    void* unk288;   // 0x288
    void* PerksData_pSinksA_pBuffer;   // 0x290
    void* unk298;   // 0x298
    void* unk2A0;   // 0x2A0
    void* PerksData_pPendingRegistersA_pBuffer;   // 0x2A8
    void* unk2B0;   // 0x2B0
    void* unk2B8;   // 0x2B8
    void* PerksData_pPendingUnregistersA_pBuffer;   // 0x2C0
    void* unk2C8;   // 0x2C8
    void* unk2D0;   // 0x2D0
    void* unk2D8;   // 0x2D8
    _RTL_CRITICAL_SECTION_DEBUG* PerksData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x2E0
    void* unk2E8;   // 0x2E8
    void* PerksData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x2F0
    void* PerksData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x2F8
    void* PerksData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x300
    void* PerksData_rThrottleManager;   // 0x308
    void* PerksData_rRootValue;   // 0x310
    void* unk318;   // 0x318
    void* PerksData_rPerkChains;   // 0x320
    void* PerksData_PerkChainRoots_pBuffer;   // 0x328
    void* unk330;   // 0x330
    void* unk338;   // 0x338
    void* PerksData_PerksArray_pBuffer;   // 0x340
    void* unk348;   // 0x348
    void* unk350;   // 0x350
    void* unk358;   // 0x358
    void* unk360;   // 0x360
    void* InventoryData_pSinksA_pBuffer;   // 0x368
    void* unk370;   // 0x370
    void* unk378;   // 0x378
    void* InventoryData_pPendingRegistersA_pBuffer;   // 0x380
    void* unk388;   // 0x388
    void* unk390;   // 0x390
    void* InventoryData_pPendingUnregistersA_pBuffer;   // 0x398
    void* unk3A0;   // 0x3A0
    void* unk3A8;   // 0x3A8
    void* unk3B0;   // 0x3B0
    _RTL_CRITICAL_SECTION_DEBUG* InventoryData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x3B8
    void* unk3C0;   // 0x3C0
    void* InventoryData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x3C8
    void* InventoryData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x3D0
    void* InventoryData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x3D8
    void* InventoryData_rThrottleManager;   // 0x3E0
    void* InventoryData_rRootValue;   // 0x3E8
    void* unk3F0;   // 0x3F0
    void* unk3F8;   // 0x3F8
    void* unk400;   // 0x400
    void* unk408;   // 0x408
    void* unk410;   // 0x410
    void* unk418;   // 0x418
    void* unk420;   // 0x420
    void* unk428;   // 0x428
    void* unk430;   // 0x430
    void* unk438;   // 0x438
    void* InventoryData_rInventoryObject;   // 0x440
    void* unk448;   // 0x448
    void* unk450;   // 0x450
    void* unk458;   // 0x458
    void* InventoryData_ItemEntries_pTerminator;   // 0x460
    void* unk468;   // 0x468
    void* InventoryData_ItemEntries_pTable;   // 0x470
    void* unk478;   // 0x478
    void* unk480;   // 0x480
    void* unk488;   // 0x488
    void* InventoryData_InvComponents_pTerminator;   // 0x490
    void* unk498;   // 0x498
    void* InventoryData_InvComponents_pTable;   // 0x4A0
    void* InventoryData_SortedItems_pBuffer;   // 0x4A8
    void* unk4B0;   // 0x4B0
    void* unk4B8;   // 0x4B8
    void* unk4C0;   // 0x4C0
    void* unk4C8;   // 0x4C8
    void* unk4D0;   // 0x4D0
    void* InventoryData_QueuedRepopulateCategories_pTerminator;   // 0x4D8
    void* unk4E0;   // 0x4E0
    void* InventoryData_QueuedRepopulateCategories_pTable;   // 0x4E8
    void* unk4F0;   // 0x4F0
    void* unk4F8;   // 0x4F8
    void* QuestData_pSinksA_pBuffer;   // 0x500
    void* unk508;   // 0x508
    void* unk510;   // 0x510
    void* QuestData_pPendingRegistersA_pBuffer;   // 0x518
    void* unk520;   // 0x520
    void* unk528;   // 0x528
    void* QuestData_pPendingUnregistersA_pBuffer;   // 0x530
    void* unk538;   // 0x538
    void* unk540;   // 0x540
    void* unk548;   // 0x548
    _RTL_CRITICAL_SECTION_DEBUG* QuestData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x550
    void* unk558;   // 0x558
    void* QuestData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x560
    void* QuestData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x568
    void* QuestData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x570
    void* QuestData_rThrottleManager;   // 0x578
    void* QuestData_rRootValue;   // 0x580
    void* unk588;   // 0x588
    void* unk590;   // 0x590
    void* unk598;   // 0x598
    void* QuestData_rQuestArray;   // 0x5A0
    void* unk5A8;   // 0x5A8
    void* unk5B0;   // 0x5B0
    void* unk5B8;   // 0x5B8
    void* QuestData_ObjectivesByQuest_pTerminator;   // 0x5C0
    void* unk5C8;   // 0x5C8
    void* QuestData_ObjectivesByQuest_pTable;   // 0x5D0
    void* unk5D8;   // 0x5D8
    void* unk5E0;   // 0x5E0
    void* WorkshopData_pSinksA_pBuffer;   // 0x5E8
    void* unk5F0;   // 0x5F0
    void* unk5F8;   // 0x5F8
    void* WorkshopData_pPendingRegistersA_pBuffer;   // 0x600
    void* unk608;   // 0x608
    void* unk610;   // 0x610
    void* WorkshopData_pPendingUnregistersA_pBuffer;   // 0x618
    void* unk620;   // 0x620
    void* unk628;   // 0x628
    void* unk630;   // 0x630
    _RTL_CRITICAL_SECTION_DEBUG* WorkshopData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x638
    void* unk640;   // 0x640
    void* WorkshopData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x648
    void* WorkshopData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x650
    void* WorkshopData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x658
    void* WorkshopData_rThrottleManager;   // 0x660
    void* WorkshopData_rRootValue;   // 0x668
    void* unk670;   // 0x670
    void* unk678;   // 0x678
    void* WorkshopData_rWorkshopArray;   // 0x680
    void* unk688;   // 0x688
    void* unk690;   // 0x690
    void* unk698;   // 0x698
    void* WorkshopData_WorkshopMap_pTerminator;   // 0x6A0
    void* unk6A8;   // 0x6A8
    void* WorkshopData_WorkshopMap_pTable;   // 0x6B0
    void* unk6B8;   // 0x6B8
    void* unk6C0;   // 0x6C0
    void* unk6C8;   // 0x6C8
    void* WorkshopData_RatingUpdateFunctions_pTerminator;   // 0x6D0
    void* unk6D8;   // 0x6D8
    void* WorkshopData_RatingUpdateFunctions_pTable;   // 0x6E0
    void* unk6E8;   // 0x6E8
    void* unk6F0;   // 0x6F0
    void* unk6F8;   // 0x6F8
    void* WorkshopData_GetValueFunctions_pTerminator;   // 0x700
    void* unk708;   // 0x708
    void* WorkshopData_GetValueFunctions_pTable;   // 0x710
    void* unk718;   // 0x718
    void* unk720;   // 0x720
    void* LogData_pSinksA_pBuffer;   // 0x728
    void* unk730;   // 0x730
    void* unk738;   // 0x738
    void* LogData_pPendingRegistersA_pBuffer;   // 0x740
    void* unk748;   // 0x748
    void* unk750;   // 0x750
    void* LogData_pPendingUnregistersA_pBuffer;   // 0x758
    void* unk760;   // 0x760
    void* unk768;   // 0x768
    void* unk770;   // 0x770
    _RTL_CRITICAL_SECTION_DEBUG* LogData_PipboyDataMutex_CriticalSection_DebugInfo;   // 0x778
    void* unk780;   // 0x780
    void* LogData_PipboyDataMutex_CriticalSection_OwningThread;   // 0x788
    void* LogData_PipboyDataMutex_CriticalSection_LockSemaphore;   // 0x790
    void* LogData_PipboyDataMutex_CriticalSection_SpinCount;   // 0x798
    void* LogData_rThrottleManager;   // 0x7A0
    void* LogData_rRootValue;   // 0x7A8
    void* unk7B0;   // 0x7B0
    void* LogData_rStatTypeArray;   // 0x7B8
    void* unk7C0;   // 0x7C0
    void* unk7C8;   // 0x7C8
    void* unk7D0;   // 0x7D0
    void* LogData_StatMap_pTerminator;   // 0x7D8
    void* unk7E0;   // 0x7E0
    void* LogData_StatMap_pTable;   // 0x7E8
    PipboyMapData unk7F0;   // 0x7F0
};

// The keyword form the searches compare with (the raider keyword)
extern BGSKeyword* MapMarkerRaider_DO_pForm;
// The pipboy data manager's single instance
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
// The names of the marker's pipboy values
extern const BSFixedString PipboyMapData_LocationDiscoveredFlagKeySC;
extern const BSFixedString PipboyMapData_MarkerVisibleKeySC;
extern const BSFixedString PipboyMapData_MarkerIconTypeKeySC;
// How far away two references can be to count as the same place
extern const float fPotentialVassalDistance_uValue_str;

BSEventNotifyControl PipboyMapData::ProcessEvent(const TravelMarkerStateChange::Event& evt,
                                                 BSTEventSource<TravelMarkerStateChange::Event>*)
{
    BSAutoLock<CRITICAL_SECTION, CriticalSectionPolicy> locker(lock);
    PipboyObject* pMarker = 0;
    TravelLocationsMarkers.GetValue(evt.pData, pMarker);
    if (pMarker)
    {
        PipboyPrimitiveValue<bool>* pTravel = pMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_LocationDiscoveredFlagKeySC);
        const bool bTravel = evt.pData->GetTravelLoc();
        SetPipboyValue(*pTravel, bTravel);

        NiPointer<TESObjectREFR> spmarkerRef(evt.hMarkerRef);
        PipboyPrimitiveValue<bool>* pVisible = pMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_MarkerVisibleKeySC);
        const bool bVisible = evt.pData->GetVisible() && !evt.pData->GetHidden()
                              && spmarkerRef.m_pObject && !(bool)((spmarkerRef.m_pObject->iFormFlags >> 11) & 1);
        SetPipboyValue(*pVisible, bVisible);

        PipboyPrimitiveValue<unsigned int>* pmarkerType = pMarker->GetMember<PipboyPrimitiveValue<unsigned int> >(PipboyMapData_MarkerIconTypeKeySC);
        if (BGSLocation* pLocation = spmarkerRef.m_pObject->GetEditorLocation())
        {
            bool bmarkerToUpdateIsWorkshop = false;
            bool bexcluded = false;
            BGSKeyword* raider = MapMarkerRaider_DO_pForm;
            const WorkshopDataFunctor addWorkshopDataFunc(bmarkerToUpdateIsWorkshop, bexcluded, raider, pmarkerType, evt);
            BGSLocation_ForEachSpecialRef_lambda_ab494eda(pLocation, addWorkshopDataFunc);
            if (pmarkerType->value != 0x42 && pmarkerType->value != 0x43 && !bexcluded)
            {
                bool checkCurrent = false;
                if (evt.SelectedMarkerIndex)
                {
                    bool bcurrentMarkerIsWorkshop = false;
                    NiPointer<TESObjectREFR> spcurrentSelectedMapMarker(BSTSingletonSDMBase_pinstanceS_PipboyDataManager->unk7F0.GetTravelLocationRefr(evt.SelectedMarkerIndex));
                    if (spcurrentSelectedMapMarker.m_pObject)
                    {
                        if (BGSLocation* pCurrentLocation = spcurrentSelectedMapMarker.m_pObject->GetEditorLocation())
                        {
                            const WorkshopKeywordFunctor findKeywordFunctor(raider, bcurrentMarkerIsWorkshop);
                            BGSLocation_ForEachSpecialRef_lambda_f6114e88(pCurrentLocation, findKeywordFunctor);
                        }
                        if (bcurrentMarkerIsWorkshop && bmarkerToUpdateIsWorkshop
                            && spmarkerRef.m_pObject != spcurrentSelectedMapMarker.m_pObject)
                        {
                            // Q14: the difference of the two positions is kept in an aligned local that the length reads by reference
                            __declspec(align(16)) __m128 kDiff;
                            _mm_store_ps((float*)&kDiff, _mm_sub_ps((const __m128&)spmarkerRef.m_pObject->data.Location,
                                                                  (const __m128&)spcurrentSelectedMapMarker.m_pObject->data.Location));
                            const float fDistance = LengthOf(kDiff);
                            if (!(fDistance >= fPotentialVassalDistance_uValue_str))
                            {
                                SetPipboyValue(*pmarkerType, 0x44);
                                checkCurrent = true;
                            }
                        }
                    }
                }
                if (!checkCurrent)
                {
                    const MARKER_TYPE eType = evt.pData->GetMarkerType();
                    SetPipboyValue(*pmarkerType, eType);
                }
            }
        }
        UpdateMarkerPositionFromRef(*pMarker, evt.hMarkerRef, MapMarker::MARKER_SCOPE_LOCAL, FLT_MAX);
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_PipboyMapData_ProcessEvent_TravelMarkerStateChange

// @f4 0x140c24cf0  game/interface/PipboyMapData.cpp:1157
namespace ns_PipboyMapData_AddTravelLocationFunctor_operator_call {
// Names and layouts: src: PDB 1.10.155 unless noted.

enum MEM_CONTEXT {};
enum MARKER_TYPE {};

namespace MapMarker
{
    enum MARKER_SCOPE
    {
        MS_WORLD = 0
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The thread's current memory context.
extern __declspec(thread) MEM_CONTEXT etMemContextS;

// Switches the thread's memory context for its scope.
struct AutoMemContext
{
    explicit AutoMemContext(MEM_CONTEXT aeContext) : iOldMemContext(etMemContextS) { etMemContextS = aeContext; }
    ~AutoMemContext() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias keeps the smart pointer it fills cached across the calls below, as in the game.
    __declspec(noalias) static bool GetSmartPointer(ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer);
};

class BSFixedStringCS : public BSFixedString
{
public:
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
};

class MapMarkerData
{
public:
    const char* GetLocationName() const;
    bool GetVisible() const;
    bool GetTravelLoc() const;
    bool GetHidden() const;
    MARKER_TYPE GetMarkerType() const;
};


// The keyword test the shared IKeywordFormBase does not name yet (slot 1).
struct IKeywordFormBase_vtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* apThis, const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

class BGSLocation : public TESForm
{
public:
    unsigned char pad20[0x18];          // TESFullName, BGSKeywordForm's component
    IKeywordFormBase keywords;          // 0x38
    unsigned char pad40[0xf4];
    bool bCleared;                      // 0x134
};

class BGSDefaultObjectManager
{
public:
    unsigned char pad00[0x20];
    TESForm* pObjectArray[256];         // 0x20
};


// The editor-location slot the shared TESObjectREFR does not name yet (slot 76).
struct TESObjectREFR_vtbl
{
    void* reserved[76];
    BGSLocation* (*GetEditorLocation)(TESObjectREFR* apThis);
};

class PipboyObject;
class PipboyMapData;

class PipboyValue
{
public:
    PipboyValue(PipboyValue* apParent);
    virtual ~PipboyValue();
    unsigned int GetId() const;

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiId;                  // 0x08
    PipboyValue* pParent;               // 0x10
};

template<class T> class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(const T& arValue, PipboyValue* apParent) : PipboyValue(apParent), value(arValue) {}
    virtual ~PipboyPrimitiveValue();

    T value;                            // 0x18
};

class PipboyObject : public PipboyValue
{
    friend class PipboyMapData;

public:
    template<class T> PipboyPrimitiveValue<T>& CreateMember(const BSFixedString& arName, const T& arValue);

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyArray : public PipboyValue
{
public:
    template<class T> T& CreateElement();
};
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// The scatter tables' default hash of a key.  // src: reasoned
inline unsigned int CalculateHash(const MapMarkerData* apKey)
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, (unsigned __int64)apKey, 0);
    return crc;
}

inline unsigned int CalculateHash(unsigned int auiKey)
{
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiKey, 0);
    return crc;
}


struct MarkerObjectEntry;
struct MarkerObjectTable;
// BSTScatterTableKernel<...MapMarkerData const*, PipboyObject*...>::SetAt<NoOpPreviousValueFunctor>
// Q14: noalias keeps the key and value it reads cached in registers, as in the game.
__declspec(noalias) bool BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(MarkerObjectTable* apTable, MarkerObjectEntry* apEntries, unsigned int auiHash, const MapMarkerData* const& arKey, PipboyObject* const& arValue, NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...MapMarkerData const*, PipboyObject*...>::Rehash
void BSTScatterTableBase_Rehash_MapMarkerData(MarkerObjectTable* apTable);

struct MarkerObjectTable
{
    void SetAt(const MapMarkerData* const& arKey, PipboyObject* const& arValue)
    {
        unsigned int hash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_MapMarkerData_PipboyObject_NoOpPreviousValueFunctor(this, pTable, hash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_MapMarkerData(this);
    }

    unsigned char pad00[0x20];
    MarkerObjectEntry* pTable;          // 0x20
};
struct MarkerObjectMap
{
    void* vtbl;
    MarkerObjectTable table;            // 0x08
};

struct MarkerHandleEntry;
struct MarkerHandleTable;
// BSTScatterTableKernel<...unsigned int, BSPointerHandle<TESObjectREFR>...>::SetAt<NoOpPreviousValueFunctor>
// Q14: noalias keeps the key it reads cached in registers, as in the game.
__declspec(noalias) bool BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection(MarkerHandleTable* apTable, MarkerHandleEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const ObjectRefHandle& arValue, NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...unsigned int, BSPointerHandle<TESObjectREFR>...>::Rehash
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(MarkerHandleTable* apTable);

struct MarkerHandleTable
{
    void SetAt(const unsigned int& arKey, const ObjectRefHandle& arValue)
    {
        unsigned int hash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection(this, pTable, hash, arKey, arValue, functor))
            BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(this);
    }

    unsigned char pad00[0x20];
    MarkerHandleEntry* pTable;          // 0x20
};
struct MarkerHandleMap
{
    void* vtbl;
    MarkerHandleTable table;            // 0x08
};

// TESObjectREFR::GetMapMarkerData
MapMarkerData* TESObjectREFR_GetMapMarkerData(TESObjectREFR* apRef);

// Captures of the lambda that adds a location's workshop data to its pipboy object.
struct AddWorkshopDataFunc
{
    PipboyObject* rlocationObj;
};

// BGSLocation::ForEachSpecialRef<<lambda_dce3c2e47ac3a8c08604a10971c43ac9> >
void BGSLocation_ForEachSpecialRef_lambda_dce3c2e4(BGSLocation* apLocation, AddWorkshopDataFunc& arFunc);

// PipboyMapData's keys.
extern const BSFixedString PipboyMapData_MarkerNameKeySC;   // MarkerNameKeySC
extern const BSFixedString PipboyMapData_MarkerIconTypeKeySC;   // MarkerIconTypeKeySC
extern const BSFixedString PipboyMapData_MarkerPositionXKeySC;   // MarkerPositionXKeySC
extern const BSFixedString PipboyMapData_MarkerPositionYKeySC;   // MarkerPositionYKeySC
extern const BSFixedString PipboyMapData_MarkerVisibleKeySC;   // MarkerVisibleKeySC
extern const BSFixedString PipboyMapData_LocationFormIdKeySC;   // LocationFormIdKeySC
extern const BSFixedString PipboyMapData_LocationMarkerFormIdKeySC;   // LocationMarkerFormIdKeySC
extern const BSFixedString PipboyMapData_LocationDiscoveredFlagKeySC;   // LocationDiscoveredFlagKeySC
extern const BSFixedString PipboyMapData_DungeonClearedStatusSC;   // DungeonClearedStatusSC

class PipboyMapData
{
public:
    class AddTravelLocationFunctor
    {
    public:
        BSContainer::ForEachResult operator()(ObjectRefHandle& arMarker) const;

        PipboyArray& rTravelMarkerArray;                    // 0x00
        MarkerObjectMap* pTravelLocationMap;                // 0x08
        MarkerHandleMap* pTravelLocationRefrHandles;        // 0x10
    };

};

// PipboyMapData::UpdateMarkerPositionFromRef: takes the handle by value, which the game passes as the address of a copy.
void PipboyMapData_UpdateMarkerPositionFromRef(PipboyObject& arObject, const ObjectRefHandle& ahRef, MapMarker::MARKER_SCOPE aeScope, float afMaxDistance);

// src: PC_PDB_2019 0x140c24cf0
BSContainer::ForEachResult PipboyMapData::AddTravelLocationFunctor::operator()(ObjectRefHandle& arMarker) const
{
    AutoMemContext memContext((MEM_CONTEXT)0x42);
    NiPointer<TESObjectREFR> spmarkerRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arMarker, spmarkerRef);
    TESObjectREFR* markerRef = spmarkerRef.m_pObject;
    if (markerRef)
    {
        MapMarkerData* pmarkerData = TESObjectREFR_GetMapMarkerData(markerRef);
        if (pmarkerData)
        {
            PipboyObject& rlocationObj = rTravelMarkerArray.CreateElement<PipboyObject>();
            // Q14: the map's value is a separate pointer copy, stored as soon as the object exists, as in the game.
            PipboyObject* plocationObj = &rlocationObj;
            rlocationObj.CreateMember<BSFixedStringCS>(PipboyMapData_MarkerNameKeySC, BSFixedStringCS(pmarkerData->GetLocationName()));
            unsigned int markerType = pmarkerData->GetMarkerType();
            rlocationObj.AddMember(PipboyMapData_MarkerIconTypeKeySC, new PipboyPrimitiveValue<unsigned int>(markerType, &rlocationObj));
            rlocationObj.AddMember(PipboyMapData_MarkerPositionXKeySC, new PipboyPrimitiveValue<float>(0.0f, &rlocationObj));
            rlocationObj.AddMember(PipboyMapData_MarkerPositionYKeySC, new PipboyPrimitiveValue<float>(0.0f, &rlocationObj));
            bool visible = pmarkerData->GetVisible() && !pmarkerData->GetHidden() && !((unsigned char)(markerRef->iFormFlags >> 11) & 1);
            rlocationObj.AddMember(PipboyMapData_MarkerVisibleKeySC, new PipboyPrimitiveValue<bool>(visible, &rlocationObj));
            bool discovered = pmarkerData->GetTravelLoc();
            rlocationObj.AddMember(PipboyMapData_LocationDiscoveredFlagKeySC, new PipboyPrimitiveValue<bool>(discovered, &rlocationObj));
            unsigned int markerFormID = markerRef->iFormID;
            rlocationObj.AddMember(PipboyMapData_LocationMarkerFormIdKeySC, new PipboyPrimitiveValue<unsigned int>(markerFormID, &rlocationObj));
            PipboyMapData_UpdateMarkerPositionFromRef(rlocationObj, ObjectRefHandle(arMarker), MapMarker::MS_WORLD, FLT_MAX);

            BGSLocation* location = (*reinterpret_cast<TESObjectREFR_vtbl**>(markerRef))->GetEditorLocation(markerRef);
            if (location)
            {
                unsigned int locationFormID = location->iFormID;
                rlocationObj.AddMember(PipboyMapData_LocationFormIdKeySC, new PipboyPrimitiveValue<unsigned int>(locationFormID, &rlocationObj));
                const BGSKeyword* clearableKeyword = reinterpret_cast<const BGSKeyword*>(BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[255]);
                if (clearableKeyword && (*reinterpret_cast<IKeywordFormBase_vtbl* const*>(&location->keywords))->HasKeyword(&location->keywords, clearableKeyword, nullptr))
                {
                    bool cleared = location->bCleared;
                    rlocationObj.CreateMember<bool>(PipboyMapData_DungeonClearedStatusSC, cleared);
                }
                AddWorkshopDataFunc addWorkshopDataFunc;
                addWorkshopDataFunc.rlocationObj = &rlocationObj;
                BGSLocation_ForEachSpecialRef_lambda_dce3c2e4(location, addWorkshopDataFunc);
            }

            pTravelLocationMap->table.SetAt(pmarkerData, plocationObj);
            pTravelLocationRefrHandles->table.SetAt(rlocationObj.GetId(), arMarker);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_PipboyMapData_AddTravelLocationFunctor_operator_call

// @f4 0x140c254c0  game/interface/PipboyMapData.cpp:1288
namespace ns_PipboyMapData_UpdateQuestTargetFunctor_operator_call {
// src: PC_PDB_2019 0x140c254c0

extern "C" __declspec(thread) int etMemContextS;  // the thread's memory context

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

struct MemoryContextScope {
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};

class TESQuestTarget {
public:
    struct REF_DATA;

    char pad00[0x20];
    REF_DATA** pTargets;        // 0x20 TargetA
    unsigned __int64 uiCapacity;
    unsigned int uiTargetCount;  // 0x30

    struct iterator {
        iterator(REF_DATA** apCurrent) : pCurrent(apCurrent) {}
        REF_DATA* operator*() const { return *pCurrent; }
        iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        REF_DATA** pCurrent;
    };

    iterator begin() const { return iterator(uiTargetCount == 0 ? 0 : pTargets); }
    iterator end() const { return iterator(uiTargetCount == 0 ? 0 : pTargets + uiTargetCount); }

    template <class F>
    BSContainer::ForEachResult ForEachTarget(const F& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            if (arFunctor.PipboyMapData_lambda_c0c602dd_operator_call(*it) != BSContainer::Continue) {
                return BSContainer::Stop;
            }
        }
        return BSContainer::Continue;
    }
};

class PipboyMapData {
public:
    class UpdateQuestTargetFunctor;
};

// the lambda in UpdateQuestTargetFunctor::operator(): updates the marker of one target reference
struct UpdateTargetRefFunctor {
    BSContainer::ForEachResult PipboyMapData_lambda_c0c602dd_operator_call(TESQuestTarget::REF_DATA* apRefData) const;

    PipboyMapData::UpdateQuestTargetFunctor* pThis;
};

class PipboyMapData::UpdateQuestTargetFunctor {
public:
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget);
};

BSContainer::ForEachResult PipboyMapData::UpdateQuestTargetFunctor::operator()(TESQuestTarget* apTarget)
{
    MemoryContextScope context(0x42);
    UpdateTargetRefFunctor Functor;
    Functor.pThis = this;
    apTarget->ForEachTarget(Functor);
    return BSContainer::Continue;
}
}   // namespace ns_PipboyMapData_UpdateQuestTargetFunctor_operator_call

// @f4 0x140c257e0  game/interface/PipboyMapData.cpp:356
namespace ns_PipboyMapData_UpdatePlayerMarkerPosition {
class TESWorldSpace;
class PipboyObject;
struct _RTL_CRITICAL_SECTION;

// src: Windows API (kernel32 imports)
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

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

// src: PC_PDB_2019 (NiPoint3)
class NiPoint3
{
public:
    // Q14: the assignment is written member by member; the implicit one copies the point through integer
    // registers and the code is 29 bytes shorter.
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (the position at d0)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace();

    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t unk60;             // 60
    uint64_t pSinksA_pBuffer;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t pPendingRegistersA_pBuffer;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t pPendingUnregistersA_pBuffer;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t pParentCell;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    NiPoint3 data_location;     // d0
};

// src: PC_PDB_2019 (TESWorldSpace)
// src: modding-community layout (the world flags at 88)
class TESWorldSpace : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404936d0
    void AdjustMapMarkerCoord(NiPoint3& arPoint, bool abReverse);

    uint64_t unk20;             // 20
    uint64_t strFullName_StringData_pData;             // 28
    uint64_t unk30;             // 30
    uint64_t TextureName_pData;             // 38
    uint64_t unk40;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t CellMap_pTerminator;             // 58
    uint64_t unk60;             // 60
    uint64_t CellMap_pTable;             // 68
    uint64_t pPersistentCell;             // 70
    uint64_t pTerrainManager;             // 78
    uint64_t pClimate;             // 80
    uint8_t cFlags;             // 88
};

// src: PC_PDB_2019 (MapMarker)
class MapMarker
{
public:
    // src: PC_PDB_2019 0x140af8bb0
    static bool GetPlayerMapPosition(NiPoint3& arPosition, TESWorldSpace* apWorld, NiAVObject* apObject);
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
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

// src: reasoned name (BSCriticalSection, the engine wrapper of a Windows critical section, 0x28 bytes)
// Lock and Unlock are what the lock guard calls.
class _RTL_CRITICAL_SECTION_DEBUG;
class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(this)); }

    _RTL_CRITICAL_SECTION_DEBUG* pDebugInfo;           // 00
    long lLockCount;            // 08
    long lRecursionCount;       // 0c
    void* hOwningThread;        // 10
    void* hLockSemaphore;       // 18
    uint64_t uiSpinCount;       // 20
};

// src: PC_PDB_2019 (PipboyDataGroup)
// src: reasoned name (the critical section that guards the group at 60)
class PipboyDataGroup
{
public:
    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t pSinksA_pBuffer;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t pPendingRegistersA_pBuffer;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t pPendingUnregistersA_pBuffer;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    BSCriticalSection DataLock; // 60
};

// src: PC_PDB_2019 (PipboyMapData, 0x238 bytes)
class PipboyMapData : public PipboyDataGroup
{
private:
    void UpdatePlayerMarkerPosition();

    // src: PC_PDB_2019 0x140c27740
    static void UpdateMarkerPosition(PipboyObject& arMarker, const NiPoint3& arPosition, float afScale);

public:

    uint64_t rThrottleManager;                     // 88
    uint64_t rRootValue;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t rMapObject;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t TravelLocationsMarkers_pTerminator;                    // 108
    uint64_t unk110;                    // 110
    uint64_t TravelLocationsMarkers_pTable;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t TravelLocationRefrHandles_pTerminator;                    // 138
    uint64_t unk140;                    // 140
    uint64_t TravelLocationRefrHandles_pTable;                    // 148
    uint64_t DoorMarkers_pBuffer;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t DoorRefrHandles_pBuffer;                    // 168
    uint64_t unk170;                    // 170
    uint64_t unk178;                    // 178
    uint64_t unk180;                    // 180
    uint64_t unk188;                    // 188
    uint64_t unk190;                    // 190
    uint64_t LocalQuestMarkers_pTerminator;                    // 198
    uint64_t unk1a0;                    // 1a0
    uint64_t LocalQuestMarkers_pTable;                    // 1a8
    uint64_t unk1b0;                    // 1b0
    uint64_t unk1b8;                    // 1b8
    uint64_t unk1c0;                    // 1c0
    uint64_t WorldQuestMarkers_pTerminator;                    // 1c8
    uint64_t unk1d0;                    // 1d0
    uint64_t WorldQuestMarkers_pTable;                    // 1d8
    NiPoint3 PlayerLastLocalPosition;   // 1e0
    NiPoint3 PlayerLastWorldPosition;   // 1ec
    PipboyObject* pLocalPlayerMarker;   // 1f8
    PipboyObject* pWorldPlayerMarker;   // 200
};

// src: reasoned name (the player's handle and the player)
extern BSPointerHandle<TESObjectREFR> hPlayer_2;
extern TESObjectREFR* pPlayer_2;
// src: reasoned name (the scale of the player markers)
extern float real_7f7fffff;

// src: PC_PDB_2019 0x140c257e0
// Moves the player's markers on the local and the world map of the Pip-Boy to where the player is now.
void PipboyMapData::UpdatePlayerMarkerPosition()
{
    // The player's position, moved onto the map of its worldspace.
    NiPoint3 localPosition;
    {
        BSPointerHandle<TESObjectREFR> hPlayer = hPlayer_2;
        // Q14: the lookup goes through an inline helper; a default-made owning holder handed straight to the
        // lookup zeroes the pointer before the handle copy and is 2 bytes longer.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(hPlayer));
        localPosition = spref->data_location;
        TESWorldSpace* pWorld = spref->GetWorldspace();
        if (pWorld && !(pWorld->cFlags & 0x40))
            pWorld->AdjustMapMarkerCoord(localPosition, false);
    }
    PlayerLastLocalPosition = localPosition;

    // The player's position on the world map.
    MapMarker::GetPlayerMapPosition(PlayerLastWorldPosition, pPlayer_2->GetWorldspace(), 0);

    // Move both markers while the map data is locked.
    BSAutoLock<BSCriticalSection> lock(DataLock);
    UpdateMarkerPosition(*pLocalPlayerMarker, PlayerLastLocalPosition, real_7f7fffff);
    UpdateMarkerPosition(*pWorldPlayerMarker, PlayerLastWorldPosition, real_7f7fffff);
}
}   // namespace ns_PipboyMapData_UpdatePlayerMarkerPosition

// @f4 0x140c25bb0  game/interface/PipboyMapData.cpp:424
namespace ns_PipboyMapData_PopulateTravelLocations {
// src: PC_PDB_2019 0x140c25bb0

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

class BSCriticalSection
{
public:
    void Lock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(cs)); }
    char cs[0x28];
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <unsigned int N, unsigned int M> class BSUntypedPointerHandle { public: unsigned int uiHandle; };
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class PipboyObject;
class PipboyArray : public PipboyValue
{
public:
    void Clear();
};


// identical-code-folded NoOpFunctor of the scatter-table kernel
void BSTScatterTableKernel_NoOpFunctor_MapMarkerData(const MapMarkerData* const& arKey, PipboyObject* const& arValue);

template <class K, class V>
struct MarkerEntry
{
    K key;
    V value;
    MarkerEntry* pNext;
};

struct TravelMarkerKernel
{
    typedef MarkerEntry<const MapMarkerData*, PipboyObject*> Entry;

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    BSTScatterTableKernel_NoOpFunctor_MapMarkerData(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        }
        else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;       // +0x08
    unsigned int uiLastFree;   // +0x0c
    Entry* pSentinel;          // +0x10
    void* pAllocPad;           // +0x18
    Entry* pEntries;           // +0x20
};

struct TravelMarkerMap
{
    __forceinline void Clear() { kKernel.Clear(); }
    void* pHashPad;              // +0x00
    TravelMarkerKernel kKernel;  // +0x08
};

struct RefrHandleMap
{
    char pad[0x30];
};

typedef BSPointerHandle<TESObjectREFR> RefrHandle;


struct HandleArray
{
    typedef BSTArrayIterator<RefrHandle> iterator;
    iterator begin() { return iterator(!uiSize ? 0 : pData); }
    iterator end() { return iterator(!uiSize ? 0 : pData + uiSize); }
    RefrHandle* pData;         // +0x00
    unsigned int uiCapacity;   // +0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // +0x10
};

struct PlayerData
{
    char pad0[0x738];
    HandleArray kTravelRefs;   // +0x738
};

extern "C" PlayerData* pPlayer_2;

class PipboyMapData
{
public:
    void PopulateTravelLocations(PipboyArray& arTravelLocationMarkers);

    struct AddTravelLocationFunctor
    {
        AddTravelLocationFunctor(PipboyArray& arArray, TravelMarkerMap& arMarkers, RefrHandleMap& arHandles)
            : rArray(arArray), rMarkers(arMarkers), rHandles(arHandles) {}
        BSContainer::ForEachResult operator()(RefrHandle& arHandle) const;
        PipboyArray& rArray;
        TravelMarkerMap& rMarkers;
        RefrHandleMap& rHandles;
    };

    char pad00[0x60];
    BSCriticalSection kLock;                   // +0x60
    char pad88[0xf0 - 0x88];
    TravelMarkerMap TravelLocationsMarkers;    // +0xf0
    RefrHandleMap TravelLocationRefrHandles;   // +0x120
};

void PipboyMapData::PopulateTravelLocations(PipboyArray& arTravelLocationMarkers)
{
    BSAutoLock<BSCriticalSection> kAutoLock(kLock);
    arTravelLocationMarkers.Clear();
    TravelLocationsMarkers.Clear();
    {
        AddTravelLocationFunctor visitor(arTravelLocationMarkers, TravelLocationsMarkers, TravelLocationRefrHandles);
        HandleArray& rRefs = pPlayer_2->kTravelRefs;
        for (HandleArray::iterator it = rRefs.begin(), itEnd = rRefs.end(); it != itEnd; ++it) {
            if (visitor(*it) != BSContainer::kContinue)
                break;
        }
    }
}
}   // namespace ns_PipboyMapData_PopulateTravelLocations

// @f4 0x140c25cf0  game/interface/PipboyMapData.cpp:443
namespace ns_PipboyMapData_PopulateDoors {
class ScrapHeap {
public:
    void Deallocate(void* storage);
};

class MemoryManager {
public:
    static MemoryManager& GetSingleton();
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BSTListScrapAllocator {
protected:
    static void Deallocate(void* storage) {
        if (storage)
            MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(storage);
    }
};

template <class T, class Allocator>
class BSTList : private Allocator {
    struct Node {
        Node* next;
        Node* previous;
        T value;
    };

public:
    class Iterator {
    public:
        explicit Iterator(Node* node) : node(node) {}
        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        void operator++() { node = node->next; }

    private:
        Node* node;
    };

    BSTList() : head(nullptr) {}
    ~BSTList() {
        Clear();
        Allocator::Deallocate(head);
    }
    void Clear();
    Iterator begin() const { return Iterator(head ? head->next : nullptr); }
    Iterator end() const { return Iterator(head); }

private:
    Node* head;
};

template <class T>
class BSScrapList : public BSTList<T, BSTListScrapAllocator> {};


template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

typedef BSScrapList<NiPointer<TESObjectREFR>> DoorList;

class TESObjectCELL {
public:
    void BuildLocalMapDoorList(DoorList& doors);
    bool IsAttached() const { return state == kAttached; }

private:
    enum { kAttached = 8 };
    char cellData[0x44];
    uint8_t state;
};

struct GridCell {
    TESObjectCELL* cell;
};

class GridCellArray {
public:
    GridCell* Get(unsigned int x, unsigned int y) const;
    unsigned int GetLength() const { return length; }

private:
    char gridData[0x10];
    unsigned int length;
};

class TES {
public:
    char worldData[0x18];
    GridCellArray* gridCells;
    char cellData[0x38];
    TESObjectCELL* interiorCell;
};

extern TES* tes_2;

class BSAutoCriticalSection {
public:
    explicit BSAutoCriticalSection(CRITICAL_SECTION* section) : section(section) {
        EnterCriticalSection(section);
    }
    ~BSAutoCriticalSection() {
        if (section)
            LeaveCriticalSection(section);
    }

private:
    CRITICAL_SECTION* section;
};

class PipboyArray {
public:
    void Clear();
};

template <class T>
class MapIndexArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    void Clear() {
        if (data)
            size = 0;
    }
};

class PipboyMapData {
    void PopulateDoors(PipboyArray& markers);
    void AddDoorMarker(BSPointerHandle<TESObjectREFR> door, PipboyArray& markers);

    char dataGroup[0x60];
    CRITICAL_SECTION lock;
    char markersState[0xc8];
    MapIndexArray<unsigned int> doorMarkerIDs;
    MapIndexArray<unsigned int> doorRefIDs;
};

// src: PC_PDB_2019 0x140c25cf0
void PipboyMapData::PopulateDoors(PipboyArray& arDoorMarkers) {
    {
        BSAutoCriticalSection guard(&lock);
        arDoorMarkers.Clear();
        doorMarkerIDs.Clear();
        doorRefIDs.Clear();
    }

    DoorList doorList;
    TES* world = tes_2;
    if (TESObjectCELL* interior = world->interiorCell) {
        interior->BuildLocalMapDoorList(doorList);
    } else if (GridCellArray* grid = world->gridCells) {
        for (unsigned int x = 0; x < grid->GetLength(); ++x) {
            for (unsigned int y = 0; y < grid->GetLength(); ++y) {
                TESObjectCELL* cell = grid->Get(x, y)->cell;
                if (cell && cell->IsAttached())
                    cell->BuildLocalMapDoorList(doorList);
            }
        }
    }

    for (DoorList::Iterator door = doorList.begin(); door != doorList.end(); ++door)
        AddDoorMarker((*door)->GetHandle(), arDoorMarkers);
}
}   // namespace ns_PipboyMapData_PopulateDoors

// @f4 0x140c25e90  game/interface/PipboyMapData.cpp:476
namespace ns_PipboyMapData_AddDoorMarker {
class BSFixedStringCS {
    BSStringPool::Entry *pData;

  public:
    BSFixedStringCS(const BSFixedStringCS &) throw();
    BSFixedStringCS &operator=(const BSFixedStringCS &) throw();
    ~BSFixedStringCS() throw();
};
class BGSLocalizedString : public BSFixedStringCS {
  public:
    bool QEmpty() const throw();
};
class DoorTeleportData {
  public:
    const BGSLocalizedString &GetTeleportCellMapName() const throw();
};
class ExtraDataList;
extern const BGSLocalizedString &ExtraDataList_GetTeleportName(const ExtraDataList *) throw();
class BSHandleRefObject : public NiRefObject {
  public:
    void release() {
        unsigned count = _InterlockedDecrement(&m_uiRefCount);
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    char referenceData[0xd0];
    ExtraDataList *extraList;
    DoorTeleportData *GetTeleport() const throw();
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
  public:
    unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
  public:
    BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
  public:
    T *pObject;
    explicit NiPointer(T *p) : pObject(p) {}
    ~NiPointer() {
        if (pObject)
            pObject->release();
    }
    T *operator->() const { return pObject; }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &, TESObjectREFR *&) throw();
inline TESObjectREFR *ResolveDoor(RefHandle &handle) {
    TESObjectREFR *ref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref);
    return ref;
}
class PipboyValue {
  public:
    PipboyValue(unsigned __int64 owner) throw();
    virtual ~PipboyValue();
    unsigned id;
    bool dirtyGame, dirtyCompanion;
    PipboyValue *parent;
};
template <class T> class PipboyPrimitiveValue : public PipboyValue {
  public:
    T value;
    PipboyPrimitiveValue(PipboyValue *owner, T initial)
        : PipboyValue(reinterpret_cast<size_t>(owner)), value(initial) {}
};
class PipboyObject : public PipboyValue {
    void AddMember(const BSFixedString &, PipboyValue *) throw();

  public:
    template <class T> void SetMember(const BSFixedString &key, const T &value) {
        typedef PipboyPrimitiveValue<T> Primitive;
        AddMember(key, new (MemoryManager::Instance().Allocate(sizeof(Primitive), 0, false))
                           Primitive(this, value));
    }
};
class PipboyArray {
  public:
    template <class T> T &CreateElement() throw();
};
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION *);
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION {
    _RTL_CRITICAL_SECTION_DEBUG* debugInfo;
    long lockCount, recursionCount;
    void *owningThread;
    void *lockSemaphore;
    size_t spinCount;
};
class MarkerLock {
    _RTL_CRITICAL_SECTION *lock;

  public:
    explicit MarkerLock(_RTL_CRITICAL_SECTION *section) : lock(section) { EnterCriticalSection(lock); }
    ~MarkerLock() {
        if (lock)
            LeaveCriticalSection(lock);
    }
};
template <class T> class MarkerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    unsigned appendSlot() {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        return AddUninitialized(allocator, capacity, sizeof(T));
    }
    T *slot(unsigned i) { return static_cast<T *>(data) + i; }
};
namespace MapMarker {
enum MARKER_SCOPE { World, Local };
}
extern BSFixedString PipboyMapData_MarkerNameKeySC, PipboyMapData_MarkerPositionXKeySC, PipboyMapData_MarkerPositionYKeySC, PipboyMapData_MarkerVisibleKeySC;
class PipboyMapData {
    char dataGroup[0x60];
    _RTL_CRITICAL_SECTION criticalSection;
    char eventsAndTravelMarkers[0xc8];
    MarkerArray<PipboyObject *> DoorMarkers;
    MarkerArray<RefHandle> DoorRefrHandles;
    static void UpdateMarkerPositionFromRef(PipboyObject &, RefHandle, MapMarker::MARKER_SCOPE,
                                            float) throw();
    void AddDoorMarker(RefHandle aDoor, PipboyArray &arDoorMarkers);
};

// src: PC_PDB_2019 0x140c25e90
void PipboyMapData::AddDoorMarker(RefHandle aDoor, PipboyArray &arDoorMarkers) {
    NiPointer<TESObjectREFR> spdoorRef(ResolveDoor(aDoor));
    DoorTeleportData *teleport = spdoorRef->GetTeleport();
    BGSLocalizedString doorName = ExtraDataList_GetTeleportName(spdoorRef->extraList);
    if (doorName.QEmpty())
        doorName = teleport->GetTeleportCellMapName();
    MarkerLock lock(&criticalSection);
    PipboyObject &marker = arDoorMarkers.CreateElement<PipboyObject>();
    marker.SetMember(PipboyMapData_MarkerNameKeySC, doorName);
    marker.SetMember(PipboyMapData_MarkerPositionXKeySC, 0.0f);
    marker.SetMember(PipboyMapData_MarkerPositionYKeySC, 0.0f);
    marker.SetMember(PipboyMapData_MarkerVisibleKeySC, false);
    UpdateMarkerPositionFromRef(marker, aDoor, MapMarker::Local, FLT_MAX);
    PipboyObject **slot = DoorMarkers.slot(DoorMarkers.appendSlot());
    if (slot)
        *slot = &marker;
    unsigned i = DoorRefrHandles.appendSlot();
    if (i != ~0u)
        new (DoorRefrHandles.slot(i)) RefHandle(aDoor);
}
}   // namespace ns_PipboyMapData_AddDoorMarker

// @f4 0x140c26440  game/interface/PipboyMapData.cpp:535
namespace ns_PipboyMapData_UpdateQuestMarkers {
// src: PC_PDB_2019 0x140c26440
// Game/Interface/PipboyMapData.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

class TESQuest;
class PipboyObject;
class QuestTargetArray;
class PipboyThrottleManager;
class PlayerCharacter;

// The reference handle of a placed object
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// The default (empty) handle
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;
// The player
extern PlayerCharacter* pPlayer_2;

inline bool operator==(const RefrHandle& a_lhs, const RefrHandle& a_rhs)
{
    return a_lhs.iBits == a_rhs.iBits;
}

// The hash of a key is the CRC of its raw value
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned int&)kKey, 0);
        return uiHash;
    }
};

// One slot of a scatter table: the key, the value and the next slot of its chain
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;

    // Q14: copies member by member, as a slot whose key has its own assignment does
    BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arRhs)
    {
        kKey = arRhs.kKey;
        kValue = arRhs.kValue;
        pNext = arRhs.pNext;
        return *this;
    }
};

template <class Key, class Storage>
struct BSTScatterTableEntry<Key, Key, Storage> : BSTSetKeyValuePolicy
{
    Key kKey;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// The chain end marker
extern const unsigned int BSTScatterTableKernel_deadbeef_5;

template <class Traits>
struct BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableBase() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((entry_type*)&BSTScatterTableKernel_deadbeef_5), pEntries(0) {}

    bool GetIsElement(const key_type& kKey) const
    {
        entry_type* pFound = 0;
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned int&)kKey, 0);
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound != 0;
    }

    // Advance apEntry while it is inside the buffer and its slot is empty; false once it cannot advance
    static bool SkipEmpty(entry_type*& apEntry, entry_type* apEnd)
    {
        if (apEntry < apEnd && !apEntry->pNext)
        {
            ++apEntry;
            return true;
        }
        return false;
    }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apEntry, entry_type* apEnd) : m_pEntry(apEntry), m_pEnd(apEnd) {}

        // Q14: member by member, which keeps the new position of a removed slot in registers
        const_iterator& operator=(const const_iterator& arRhs)
        {
            m_pEntry = arRhs.m_pEntry;
            m_pEnd = arRhs.m_pEnd;
            return *this;
        }

        const_iterator& operator++()
        {
            do
            {
                ++m_pEntry;
            } while (m_pEntry < m_pEnd && !m_pEntry->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arRhs) const { return m_pEntry != arRhs.m_pEntry; }

        void SkipFree()
        {
            while (SkipEmpty(m_pEntry, m_pEnd)) {}
        }

        entry_type* m_pEntry;
        entry_type* m_pEnd;
    };

    // The first occupied slot; past the buffer when every slot is empty
    const_iterator begin() const
    {
        entry_type* pEntry = 0;
        entry_type* pBufferEnd = 0;
        if (pEntries)
        {
            pBufferEnd = pEntries + uiCapacity;
            pEntry = pEntries;
            while (SkipEmpty(pEntry, pBufferEnd)) {}
        }
        return const_iterator(pEntry, pBufferEnd);
    }

    const_iterator end() const
    {
        entry_type* pBufferEnd = pEntries ? pEntries + uiCapacity : 0;
        return const_iterator(pBufferEnd, pBufferEnd);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;

protected:
    ~BSTScatterTableBase();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    // Removes the slot the iterator points to and returns the position that follows it
    typename BSTScatterTableBase<Traits>::const_iterator Erase(const typename BSTScatterTableBase<Traits>::const_iterator& arPos)
    {
        entry_type* pEntry = arPos.m_pEntry;
        if (pEntry)
        {
            entry_type* pNextEntry = pEntry->pNext;
            if (pNextEntry)
            {
                if (pNextEntry == pSentinel)
                {
                    // The entry ends its chain: the entry before it becomes the chain end
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, pEntry->kKey.iBits, 0);
                    entry_type* pPrev = &pEntries[uiHash & (uiCapacity - 1)];
                    if (pPrev != pEntry)
                    {
                        while (pPrev->pNext != pEntry)
                            pPrev = pPrev->pNext;
                        pPrev->pNext = pSentinel;
                    }
                    pNextEntry = pEntry;
                    ++pEntry;
                }
                else
                {
                    // The next entry takes this one's place
                    *pEntry = *pNextEntry;
                    if (pNextEntry < pEntry)
                        ++pEntry;
                }
                pNextEntry->pNext = 0;
                ++uiFree;
            }
            while (SkipEmpty(pEntry, arPos.m_pEnd)) {}
        }
        return typename BSTScatterTableBase<Traits>::const_iterator(pEntry, arPos.m_pEnd);
    }
};

struct BSTDefaultScatterTable;

// The table object sits at +8, after the two empty bases
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultKVStorage, public BSTScatterTableDefaultHashPolicy<Key>,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// A set of keys; the table object sits at +8, after the two empty bases
template <class Key, template <class> class HashPolicy = BSTScatterTableDefaultHashPolicy>
class BSTSet : public BSTScatterTableDefaultKVStorage, public HashPolicy<Key>,
               public BSTScatterTableKernel<BSTScatterTableTraits<Key, Key, BSTSetKeyValuePolicy, HashPolicy<Key>,
                                                                BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Key, BSTSetKeyValuePolicy> >,
                                                                8> >
{
};

// A quest objective; every objective knows the quest it belongs to
class BGSQuestObjective
{
public:
    template <class Functor>
    void VisitTargets(Functor& arFunctor);

    void* strDisplayText_StringData_pData;
    TESQuest* pOwningQuest;   // 0x8
};

// A marker on the map
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MARKER_SCOPE_LOCAL,
        MARKER_SCOPE_WORLD
    };
};

// A value shown by the Pipboy; every value has an id
class PipboyValue
{
public:
    unsigned int GetId() const;

    void* unk00;
    void* unk08;
    PipboyValue* pParentValue;
};

// An object shown by the Pipboy, with its own value
class PipboyObject : public PipboyValue
{
};

// The array of the markers of one kind
class PipboyArray : public PipboyValue
{
public:
    void RemoveElement(unsigned int auiIndex);

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;   // 0x18
};

// One objective instance that is running for the player
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* pObjective;   // 0x00
    unsigned int uiInstanceID;              // 0x08
    unsigned int eInstanceState;              // 0x0C
};

class TESFileArray;
class TESQuest
{
public:
    bool GetActive() const;

    void* unk00;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* strFullName_StringData_pData;
    void* InstanceDataA_pBuffer;
    void* unk40;
    void* unk48;
    unsigned int uiCurrentInstanceID;   // 0x50
};

class QuestTargetArray;

class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESForm;
class BGSLocation;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;
class TESQuestStageItem;
class PlayerCharacter
{
public:
    bool GetQuestTargetArray(TESQuest* const& arOwner, QuestTargetArray*& arTargets);

    void* unk000;
    TESFileArray* SourceFiles_pArray;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* pPendingUnregistersA_pBuffer;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    TESObjectCELL* pParentCell;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    TESBoundObject* data_pObjectReference;
    void* unk0E8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList_pPtr;
    void* unk108;
    void* unk110;
    void* pPostUpdateDispelList;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* pSinksA_pBuffer;
    void* unk180;
    void* unk188;
    void* pPendingRegistersA_pBuffer;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController_pPtr;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* unk368;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3A0;
    void* unk3A8;
    void* unk3B0;
    void* unk3B8;
    void* unk3C0;
    void* unk3C8;
    void* unk3D0;
    void* unk3D8;
    void* unk3E0;
    void* unk3E8;
    void* unk3F0;
    void* unk3F8;
    void* unk400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped_pPtr;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4A0;
    void* unk4A8;
    void* unk4B0;
    void* unk4B8;
    void* unk4C0;
    void* unk4C8;
    void* unk4D0;
    void* unk4D8;
    void* unk4E0;
    void* unk4E8;
    void* unk4F0;
    void* unk4F8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5A0;
    void* unk5A8;
    void* unk5B0;
    void* unk5B8;
    void* unk5C0;
    void* unk5C8;
    void* unk5D0;
    void* unk5D8;
    void* unk5E0;
    void* unk5E8;
    void* unk5F0;
    void* unk5F8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* CrimeGoldMap_pTerminator;
    void* unk658;
    void* CrimeGoldMap_pTable;
    void* unk668;
    void* unk670;
    void* unk678;
    void* StolenItemValueMap_pTerminator;
    void* unk688;
    void* StolenItemValueMap_pTable;
    void* unk698;
    void* unk6A0;
    void* unk6A8;
    void* unk6B0;
    void* unk6B8;
    void* unk6C0;
    void* unk6C8;
    void* unk6D0;
    void* unk6D8;
    void* FactionOwnerFriendsMap_pTerminator;
    void* unk6E8;
    void* FactionOwnerFriendsMap_pTable;
    void* unk6F8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* CurrentMapMarkers_pBuffer;
    void* unk740;
    void* unk748;
    void* VelocityArray_pBuffer;
    void* unk758;
    void* unk760;
    void* RunesCast_pBuffer;
    void* unk770;
    void* unk778;
    void* pAnimationImageSpaceModifierA_pBuffer;
    void* unk788;
    void* unk790;
    void* pAnimationImageSpaceInstanceA_pBuffer;
    void* unk7A0;
    void* unk7A8;
    void* PlayerLights_pBuffer;
    void* unk7B8;
    void* unk7C0;
    TESQuestStageItem* listQuestLog_m_item;
    void* listQuestLog_m_pkNext;
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> runningObjectives;   // 0x7d8
};

template <class T>
struct CriticalSectionPolicy
{
    static void Lock(T& arSection) { EnterCriticalSection(&arSection); }
    static void Unlock(T& arSection) { LeaveCriticalSection(&arSection); }
};

// A stored function object (0x20 bytes)
struct StdFunction
{
    void* pImpl;
    void* unk08;
    void* unk10;
    void* unk18;
};

class PipboyMapData
{
private:
    class UpdateQuestTargetFunctor
    {
    public:
        UpdateQuestTargetFunctor(BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap, PipboyArray& arQuestMarkers,
                                 const BGSInstancedQuestObjective& arObjective, BSTSet<RefrHandle>& arActiveMarkerHandles,
                                 MapMarker::MARKER_SCOPE aeScope, float afHeightReference, PipboyThrottleManager& arThrottleManager);
        ~UpdateQuestTargetFunctor();

        BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& rQuestMarkerMap;   // 0x00
        PipboyArray& rQuestMarkers;                                                      // 0x08
        BSTSet<RefrHandle>& rActiveMarkerHandles;                                        // 0x10
        const BGSInstancedQuestObjective& rObjective;                                    // 0x18
        MapMarker::MARKER_SCOPE eScope;                                                  // 0x20
        float fHeightReference;                                                          // 0x24
        PipboyThrottleManager& rThrottleManager;                                         // 0x28
        float pPendingRegistersA_iAllocSize;                                                                     // 0x30
        StdFunction unk38;                                                               // 0x38
        float unk58;                                                                     // 0x58
        StdFunction unk60;                                                               // 0x60
        float unk80;                                                                     // 0x80
        StdFunction unk88;                                                               // 0x88
        float unkA8;                                                                     // 0xA8
        StdFunction unkB0;                                                               // 0xB0
    };

    void UpdateQuestMarkers(PipboyArray& arQuestMarkers, BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
                            MapMarker::MARKER_SCOPE aeScope, float afHeightReference);

    void* unk00;
    void* unk08;
    void* pSinksA_pBuffer;
    void* unk18;
    void* unk20;
    void* pPendingRegistersA_pBuffer;
    void* unk30;
    void* unk38;
    void* pPendingUnregistersA_pBuffer;
    void* unk48;
    void* unk50;
    void* unk58;
    CRITICAL_SECTION lock;                          // 0x60
    PipboyThrottleManager* pThrottleManager;        // 0x88
};

void PipboyMapData::UpdateQuestMarkers(PipboyArray& arQuestMarkers, BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>& arQuestMarkerMap,
                                       MapMarker::MARKER_SCOPE aeScope, float afHeightReference)
{
    BSTSet<RefrHandle> activeMarkerHandles;
    PlayerCharacter* pPlayer = pPlayer_2;
    for (unsigned int i = 0; i < pPlayer->runningObjectives.size; ++i)
    {
        // Q14: the element is addressed through a pointer to the array's data
        const BGSInstancedQuestObjective* pObjectives = (const BGSInstancedQuestObjective*)pPlayer->runningObjectives.data;
        const BGSInstancedQuestObjective objective = pObjectives[i];
        TESQuest* pobjectiveOwner = objective.pObjective->pOwningQuest;
        if (pobjectiveOwner && pobjectiveOwner->GetActive() && objective.eInstanceState == QOS_DISPLAYED && objective.uiInstanceID == pobjectiveOwner->uiCurrentInstanceID)
        {
            QuestTargetArray* pactiveTargets = 0;
            // Q14: read through the player pointer again here
            pPlayer_2->GetQuestTargetArray(pobjectiveOwner, pactiveTargets);
            if (pactiveTargets)
            {
                BSAutoLock<CRITICAL_SECTION, CriticalSectionPolicy> locker(lock);
                UpdateQuestTargetFunctor ftor(arQuestMarkerMap, arQuestMarkers, objective, activeMarkerHandles, aeScope, afHeightReference, *pThrottleManager);
                objective.pObjective->VisitTargets(ftor);
            }
        }
    }

    BSAutoLock<CRITICAL_SECTION, CriticalSectionPolicy> locker(lock);
    for (BSTHashMap<RefrHandle, PipboyObject*, BSTDefaultScatterTable>::const_iterator it = arQuestMarkerMap.begin(); it != arQuestMarkerMap.end(); )
    {
        RefrHandle handle;
        handle.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        if (it.m_pEntry)
            handle = it.m_pEntry->kKey;
        if (activeMarkerHandles.GetIsElement(handle))
        {
            ++it;
        }
        else
        {
            PipboyObject* pObject = 0;
            if (it.m_pEntry)
                pObject = it.m_pEntry->kValue;
            bool found = false;
            unsigned int index = 0;
            for (; index < arQuestMarkers.Elements.size; ++index)
            {
                // Q14: the element is addressed through a pointer to the array's data
                PipboyValue** pElements = (PipboyValue**)arQuestMarkers.Elements.data;
                if (pElements[index]->GetId() == pObject->GetId())
                {
                    found = true;
                    break;
                }
            }
            if (!found)
                index = -1;
            arQuestMarkers.RemoveElement(index);
            it = arQuestMarkerMap.Erase(it);
        }
    }
}
}   // namespace ns_PipboyMapData_UpdateQuestMarkers

// @f4 0x140c26830  game/interface/PipboyMapData.cpp:608
namespace ns_PipboyMapData_UpdateQuestTargetMarker {
extern char MemoryManager_Instance_cbuffer;              // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence
extern const char str_empty[];      // ""

class MemoryManager
{
public:
    static MemoryManager& GetSingleton() throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
    }
    void Deallocate(void* apMemory, bool abAligned) throw();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apFence) throw();
};

template <class T, int N, class Pol>
class BSStringT
{
public:
    BSStringT() throw() : pString(0), sLength(0), sMaxLength(0) {}
    BSStringT(const BSStringT& arString) throw() : pString(0), sLength(0), sMaxLength(0) { Set(arString.c_str(), 0); }
    ~BSStringT() throw()
    {
        T* pText = pString;
        if (pText)
            MemoryManager::GetSingleton().Deallocate(pText, false);
    }

    bool Set(const T* apText, unsigned __int64 auiLength) throw();
    const T* c_str() const { return pString ? pString : str_empty; }

    T* pString;                 // 0x00
    unsigned short sLength;     // 0x08
    unsigned short sMaxLength;  // 0x0a
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : uiHandle(aRhs.uiHandle) {}
    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

enum QUEST_OBJECTIVE_STATE
{
};

class BGSInstancedQuestObjective
{
public:
    void GetDisplayText(BSString& arText) const throw();

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

namespace MapMarker
{
    enum MARKER_SCOPE
    {
    };
}

class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty();

    unsigned int uiID;          // 0x08
    PipboyValue* pParent;       // 0x10
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue& operator=(T aValue) throw();

    T Value;                    // 0x18
};

template <>
inline PipboyPrimitiveValue<bool>& PipboyPrimitiveValue<bool>::operator=(bool aValue) throw()
{
    if (Value != aValue)
    {
        Value = aValue;
        SetDirty();
    }
    return *this;
}

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    Entry* Find(const K& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey.pData, 0);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key.pData == aKey.pData)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetAt(const K& aKey, V& aValue) const
    {
        Entry* pFound = Find(aKey);
        if (pFound)
        {
            aValue = pFound->value;
            return true;
        }
        return false;
    }

    unsigned __int64 uiPad00;   // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiSize;        // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiLastFree;    // 0x14
    Entry* pSentinel;           // 0x18
    unsigned __int64 uiPad20;   // 0x20
    Entry* pEntries;            // 0x28
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& aName);

    BSTHashMap<BSFixedString, PipboyValue*> MemberMap;    // 0x18
};

template <>
inline PipboyPrimitiveValue<bool>* PipboyObject::GetMember<PipboyPrimitiveValue<bool> >(const BSFixedString& aName)
{
    PipboyValue* pValue = 0;
    MemberMap.GetAt(aName, pValue);
    return static_cast<PipboyPrimitiveValue<bool>*>(pValue);
}

extern BSFixedString PipboyMapData_QuestMarkerSharedFlagSC;     // "isShared" member key
extern BSFixedString PipboyMapData_MarkerNameKeySC;     // "text" member key

class PipboyMapData
{
    static void UpdateQuestTargetMarker(PipboyObject& arMarker, const BGSInstancedQuestObjective& arObjective, ObjectRefHandle aObjectRefr, bool abSharedMarker, MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
    static void UpdateMarkerPositionFromRef(PipboyObject& arMarker, ObjectRefHandle aObjectRefr, MapMarker::MARKER_SCOPE aeScope, float afHeightReference);
};

// src: PC_PDB_2019 0x140c26830
void PipboyMapData::UpdateQuestTargetMarker(PipboyObject& arMarker, const BGSInstancedQuestObjective& arObjective, ObjectRefHandle aObjectRefr, bool abSharedMarker, MapMarker::MARKER_SCOPE aeScope, float afHeightReference)
{
    *arMarker.GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_QuestMarkerSharedFlagSC) = abSharedMarker;
    if (!abSharedMarker)
    {
        BSString markerText;
        arObjective.GetDisplayText(markerText);
        *arMarker.GetMember<PipboyPrimitiveValue<BSString> >(PipboyMapData_MarkerNameKeySC) = markerText;
        UpdateMarkerPositionFromRef(arMarker, aObjectRefr, aeScope, afHeightReference);
    }
}
}   // namespace ns_PipboyMapData_UpdateQuestTargetMarker

// @f4 0x140c26e70  game/interface/PipboyMapData.cpp:661
namespace ns_PipboyMapData_UpdateCustomMarker {
// src: PC_PDB_2019 0x140c26e70 (function name and locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, virtual function and template argument names, the layouts
// of the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class HandleManager;
class TeleportPath;
class PipboyThrottleManager;
struct PipboyValueChangedEvent;
// src: PDB 1.10.155 (the event types the sinks name, with their nested Event types)
struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

namespace Json
{
    class Value;
}

// src: PDB 1.10.155 (operator== over two BSFixedString, its parameters), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The kit's BSUntypedPointerHandle_21_5.h and BSPointerHandle.h are flag-only under Q5 and declare no members, so private
// stand-ins carry the PDB's members this function needs; BSPointerHandle's copy constructor makes a handle argument or
// result travel through memory, as in the game.
// src: PDB 1.10.155 (class template BSUntypedPointerHandle: iBits, the default constructor, operator== and operator!=
// with another handle, their parameter names); the default constructor as the game's own copy has it
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& ahHandle) const { return iBits != ahHandle.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the base, the default constructor, the constructor from the untyped
// handle and the copy constructor, their parameter names)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const THandle& ahThat) : THandle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (class template BSPointerHandleManagerInterface,
// GetSmartPointer's parameter names)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base, the constructor from a handle and its parameter name)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// The kit's TESObjectREFR.h and Actor.h are flag-only under Q5 and include BSPointerHandle.h, so private layouts
// carry the PDB base sizes here.
// src: PDB 1.10.155 (classes TESObjectREFR, Actor and PlayerCharacter: bases and sizes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};


// src: PDB 1.10.155 (class PlayerCharacter: primary base, QPlayerMapMarker and QLastUsedPowerArmor (the handles by value),
// QPlayerMarkerPath and QLastUsedPowerArmorMarkerPath, hPlayerMapMarker at +0xbc4, pPlayerMarkerPath at +0xbc8,
// hLastUsedPowerArmor at +0xd90, pLastUsedPowerArmorMarkerPath at +0xd98; size 0xe10); the accessors as the game's own copies
// have them
class PlayerCharacter : public Actor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor() { return hLastUsedPowerArmor; }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QPlayerMapMarker() { return hPlayerMapMarker; }
    TeleportPath* QPlayerMarkerPath() { return pPlayerMarkerPath; }

    uint8_t unknown490[0x734];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPlayerMapMarker;  // bc4
    TeleportPath* pPlayerMarkerPath;                                                    // bc8
    uint8_t unknownBD0[0x4c0];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    TeleportPath* pLastUsedPowerArmorMarkerPath;                                          // d98
    uint8_t unknownDA0[0x70];
};

// src: PC_PDB_2019 0x140af8790 (GetTrackingRef); src: PDB 1.10.155 (class MapMarker, MARKER_SCOPE, GetTrackingRef's
// parameter names)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
        const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope,
        bool abValidatePath);
};

// src: PDB 1.10.155 (class BSCriticalSection: CriticalSection, Lock and Unlock)
class BSCriticalSection
{
public:
    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class PipboyValue: virtual slots 0..4 and members; size 0x18)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, virtual slot 5 OnValueChanged, Value and operator= with
// its parameter name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual void OnValueChanged();

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// src: PDB 1.10.155 (class PipboyObject: base, MemberMap, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
    uint8_t unknown048[0x50];
};

// src: PDB 1.10.155 (class PipboyDataGroup: base, virtual slots 0..3, PipboyDataMutex, members; size 0x98)
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent>
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool) = 0;
    virtual void DoClearData() = 0;
    virtual void DoClearSink() = 0;

    BSCriticalSection PipboyDataMutex;     // 60
    PipboyThrottleManager& rThrottleManager;  // 88
    PipboyValue& rRootValue;                  // 90
};

// src: PC_PDB_2019 0x140c26e70 (UpdateCustomMarker), 0x140c27380 (UpdatePowerArmorMarker), 0x140c27660 (UpdateMarkerPositionFromRef)
// src: PDB 1.10.155 (class PipboyMapData: bases and members, UpdateMarkerPositionFromRef's parameter names; size 0x238)
class PipboyMapData : public PipboyDataGroup,
                      private BSTEventSink<TravelMarkerStateChange::Event>,
                      private BSTEventSink<PlayerUpdateEvent>,
                      private BSTEventSink<BGSActorCellEvent>,
                      private BSTEventSink<TESQuestEvent::Event>,
                      private BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      private BSTEventSink<CustomMarkerUpdate::Event>,
                      private BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      private BSTEventSink<LocalMapCameraUpdate::Event>,
                      private BSTEventSink<TESLocationClearedEvent>,
                      private BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
private:
    void UpdateCustomMarker();
    void UpdatePowerArmorMarker();
    static void UpdateMarkerPositionFromRef(
        PipboyObject& rMarker,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr,
        MapMarker::MARKER_SCOPE aeScope,
        float afHeightReference);

public:
    uint8_t unknown0E8[0xf8];
    NiPoint3 PlayerLastLocalPosition;    // 1e0
    NiPoint3 PlayerLastWorldPosition;    // 1ec
    uint8_t unknown1F8[0x10];
    PipboyObject* pLocalCustomMarker;   // 208
    PipboyObject* pWorldCustomMarker;   // 210
    PipboyObject* pLocalPowerArmorMarker;  // 218
    PipboyObject* pWorldPowerArmorMarker;  // 220
    uint8_t unknown228[0x10];
};

// Globals with no shared-map names, read through their placeholders (src: PDB 1.10.155).
extern NiPointer<PlayerCharacter> pPlayer_2;                   // pPlayer
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;            // BSUntypedPointerHandle<21, 5>::hNull
extern const BSFixedString PipboyMapData_MarkerVisibleKeySC;                               // PipboyMapData::MarkerVisibleKeySC

void PipboyMapData::UpdateCustomMarker()
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > markerRefrHandle =
        pPlayer_2 ? pPlayer_2->QPlayerMapMarker() : BSUntypedPointerHandle_21_5_hNull;
    // The PDB lists spmarkerRefrHandle as a local whose smart-pointer lifetime spans the updates below.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spmarkerRefrHandle(markerRefrHandle);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > localMarker =
        (pPlayer_2->QPlayerMapMarker() == BSUntypedPointerHandle_21_5_hNull)
            ? BSUntypedPointerHandle_21_5_hNull
            : MapMarker::GetTrackingRef(
                  pPlayer_2->QPlayerMapMarker(),
                  pPlayer_2->QPlayerMarkerPath(),
                  MapMarker::MS_LOCAL,
                  false);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > worldMarker =
        (pPlayer_2->QPlayerMapMarker() == BSUntypedPointerHandle_21_5_hNull)
            ? BSUntypedPointerHandle_21_5_hNull
            : MapMarker::GetTrackingRef(
                  pPlayer_2->QPlayerMapMarker(),
                  pPlayer_2->QPlayerMarkerPath(),
                  MapMarker::MS_WORLD,
                  false);

    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        *pLocalCustomMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_MarkerVisibleKeySC) = (localMarker != BSUntypedPointerHandle_21_5_hNull);
        *pWorldCustomMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_MarkerVisibleKeySC) = (worldMarker != BSUntypedPointerHandle_21_5_hNull);

        if (localMarker != BSUntypedPointerHandle_21_5_hNull)
        {
            BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
            UpdateMarkerPositionFromRef(*pLocalCustomMarker, localMarker, MapMarker::MS_LOCAL, FLT_MAX);
        }

        if (worldMarker != BSUntypedPointerHandle_21_5_hNull)
        {
            BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
            UpdateMarkerPositionFromRef(*pWorldCustomMarker, worldMarker, MapMarker::MS_WORLD, FLT_MAX);
        }
    }
}
}   // namespace ns_PipboyMapData_UpdateCustomMarker

// @f4 0x140c27380  game/interface/PipboyMapData.cpp:706
namespace ns_PipboyMapData_UpdatePowerArmorMarker {
// src: PC_PDB_2019 0x140c27380 (function name and locals)
// src: PDB 1.10.155 (class, struct, enumeration, member, method, virtual function and template argument names, the layouts
// of the stand-in types and the names of the globals; untouched ranges are gaps named by their offset)

class HandleManager;
class TeleportPath;
class PipboyThrottleManager;
class BSBinarySerializer;
struct PipboyValueChangedEvent;
// src: PDB 1.10.155 (the event types the sinks name, with their nested Event types)
struct TravelMarkerStateChange { struct Event; };
struct PlayerUpdateEvent;
struct TESQuestEvent { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct CustomMarkerUpdate { struct Event; };
struct LocationMarkerArrayUpdate { struct Event; };
struct LocalMapCameraUpdate { struct Event; };
struct TESLocationClearedEvent;
namespace ActorValueEvents { struct ActorValueChangedEvent; }

namespace Json
{
    class Value;
}

// src: PDB 1.10.155 (operator== over two BSFixedString, its parameters), with the body of the game's own copy
inline bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs)
{
    return aLhs.pData == aRhs.pData;
}

// src: PDB 1.10.155 (class template NiPointer: member, constructors, destructor, conversion and operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The kit's BSUntypedPointerHandle_21_5.h and BSPointerHandle.h are flag-only under Q5 and declare no members, so private
// stand-ins carry the PDB's members this function needs; BSPointerHandle's copy constructor makes a handle argument or
// result travel through memory, as in the game.
// src: PDB 1.10.155 (class template BSUntypedPointerHandle: iBits, the default constructor, operator== and operator!=
// with another handle, their parameter names); the default constructor as the game's own copy has it
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}

    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& ahHandle) const { return iBits != ahHandle.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template BSPointerHandle: the base, the default constructor, the constructor from the untyped
// handle and the copy constructor, their parameter names)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const THandle& ahThat) : THandle(ahThat) {}
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

// src: PC_PDB_2019 0x14000ab60 (GetSmartPointer); src: PDB 1.10.155 (class template BSPointerHandleManagerInterface,
// GetSmartPointer's parameter names)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base, the constructor from a handle and its parameter name)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TInterface::ObjectType>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<typename TInterface::ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};

// The kit's TESObjectREFR.h and Actor.h are flag-only under Q5 and include BSPointerHandle.h, so private layouts
// carry the PDB base sizes here.
// src: PDB 1.10.155 (classes TESObjectREFR, Actor and PlayerCharacter: bases and sizes)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};


// src: PDB 1.10.155 (class PlayerCharacter: primary base, QLastUsedPowerArmor (the handle by value) and
// QLastUsedPowerArmorMarkerPath, hLastUsedPowerArmor at +0xd90, pLastUsedPowerArmorMarkerPath at +0xd98; size 0xe10); the
// accessors as the game's own copies have them
class PlayerCharacter : public Actor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QLastUsedPowerArmor() { return hLastUsedPowerArmor; }
    TeleportPath* QLastUsedPowerArmorMarkerPath() { return pLastUsedPowerArmorMarkerPath; }

    uint8_t unknown490[0x900];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLastUsedPowerArmor;  // d90
    TeleportPath* pLastUsedPowerArmorMarkerPath;                                          // d98
    uint8_t unknownDA0[0x70];
};

// src: PC_PDB_2019 0x140af8790 (GetTrackingRef); src: PDB 1.10.155 (class MapMarker, MARKER_SCOPE, GetTrackingRef's
// parameter names)
class MapMarker
{
public:
    enum MARKER_SCOPE
    {
        MS_WORLD = 0,
        MS_LOCAL = 1
    };

    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahTarget,
        const TeleportPath* apPathToRef,
        MARKER_SCOPE aeScope,
        bool abValidatePath);
};

// src: PDB 1.10.155 (class BSCriticalSection: CriticalSection, Lock and Unlock)
class BSCriticalSection
{
public:
    void Lock(const char* = 0) { EnterCriticalSection(&CriticalSection); }
    void Unlock() { LeaveCriticalSection(&CriticalSection); }

    _RTL_CRITICAL_SECTION CriticalSection;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = &apTable[aHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TResult>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, TResult& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable and GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const { return this->GetAt(pTable, this->Hash(aKey), aKey, aValue); }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases and GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class PipboyValue: virtual slots 0..4 and members; size 0x18)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE {};

    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const = 0;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, virtual slot 5 OnValueChanged, Value and operator= with
// its parameter name)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual void OnValueChanged();

    PipboyPrimitiveValue<T>& operator=(T aValue)
    {
        if (Value != aValue)
        {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// src: PDB 1.10.155 (class PipboyObject: base, MemberMap, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
    uint8_t unknown048[0x50];
};

// src: PDB 1.10.155 (class PipboyDataGroup: base, virtual slots 0..3, PipboyDataMutex, members; size 0x98)
class PipboyDataGroup : public BSTEventSource<PipboyValueChangedEvent>
{
public:
    virtual ~PipboyDataGroup();
    virtual void Populate(bool) = 0;
    virtual void DoClearData() = 0;
    virtual void DoClearSink() = 0;

    BSCriticalSection PipboyDataMutex;     // 60
    PipboyThrottleManager& rThrottleManager;  // 88
    PipboyValue& rRootValue;                  // 90
};

// src: PC_PDB_2019 0x140c27380 (UpdatePowerArmorMarker), 0x140c27660 (UpdateMarkerPositionFromRef)
// src: PDB 1.10.155 (class PipboyMapData: bases and members, UpdateMarkerPositionFromRef's parameter names; size 0x238)
class PipboyMapData : public PipboyDataGroup,
                      private BSTEventSink<TravelMarkerStateChange::Event>,
                      private BSTEventSink<PlayerUpdateEvent>,
                      private BSTEventSink<BGSActorCellEvent>,
                      private BSTEventSink<TESQuestEvent::Event>,
                      private BSTEventSink<PlayerCharacterQuestEvent::Event>,
                      private BSTEventSink<CustomMarkerUpdate::Event>,
                      private BSTEventSink<LocationMarkerArrayUpdate::Event>,
                      private BSTEventSink<LocalMapCameraUpdate::Event>,
                      private BSTEventSink<TESLocationClearedEvent>,
                      private BSTEventSink<ActorValueEvents::ActorValueChangedEvent>
{
private:
    void UpdatePowerArmorMarker();
    static void UpdateMarkerPositionFromRef(
        PipboyObject& rMarker,
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > aObjectRefr,
        MapMarker::MARKER_SCOPE aeScope,
        float afHeightReference);

public:
    uint8_t unknown0E8[0xf8];
    NiPoint3 PlayerLastLocalPosition;    // 1e0
    NiPoint3 PlayerLastWorldPosition;    // 1ec
    uint8_t unknown1F8[0x20];
    PipboyObject* pLocalPowerArmorMarker;  // 218
    PipboyObject* pWorldPowerArmorMarker;  // 220
    uint8_t unknown228[0x10];
};

// Globals with no shared-map names, read through their placeholders (src: PDB 1.10.155).
extern NiPointer<PlayerCharacter> pPlayer_2;                   // pPlayer
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;            // BSUntypedPointerHandle<21, 5>::hNull
extern const BSFixedString PipboyMapData_MarkerVisibleKeySC;                               // PipboyMapData::MarkerVisibleKeySC

void PipboyMapData::UpdatePowerArmorMarker()
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > markerRefrHandle =
        pPlayer_2 ? pPlayer_2->QLastUsedPowerArmor() : BSUntypedPointerHandle_21_5_hNull;
    // The PDB lists spmarkerRefrHandle as a local whose smart-pointer lifetime spans the updates below.
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spmarkerRefrHandle(markerRefrHandle);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > localMarker =
        (pPlayer_2->QLastUsedPowerArmor() == BSUntypedPointerHandle_21_5_hNull)
            ? BSUntypedPointerHandle_21_5_hNull
            : MapMarker::GetTrackingRef(
                  pPlayer_2->QLastUsedPowerArmor(),
                  pPlayer_2->QLastUsedPowerArmorMarkerPath(),
                  MapMarker::MS_LOCAL,
                  false);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > worldMarker =
        (pPlayer_2->QLastUsedPowerArmor() == BSUntypedPointerHandle_21_5_hNull)
            ? BSUntypedPointerHandle_21_5_hNull
            : MapMarker::GetTrackingRef(
                  pPlayer_2->QLastUsedPowerArmor(),
                  pPlayer_2->QLastUsedPowerArmorMarkerPath(),
                  MapMarker::MS_WORLD,
                  false);

    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        *pLocalPowerArmorMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_MarkerVisibleKeySC) = (localMarker != BSUntypedPointerHandle_21_5_hNull);
        *pWorldPowerArmorMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_MarkerVisibleKeySC) = (worldMarker != BSUntypedPointerHandle_21_5_hNull);
    }

    if (localMarker != BSUntypedPointerHandle_21_5_hNull)
    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        UpdateMarkerPositionFromRef(*pLocalPowerArmorMarker, localMarker, MapMarker::MS_LOCAL, PlayerLastLocalPosition.z);
    }

    if (worldMarker != BSUntypedPointerHandle_21_5_hNull)
    {
        BSAutoLock<BSCriticalSection> lock(PipboyDataMutex);
        UpdateMarkerPositionFromRef(*pWorldPowerArmorMarker, worldMarker, MapMarker::MS_WORLD, PlayerLastWorldPosition.z);
    }
}
}   // namespace ns_PipboyMapData_UpdatePowerArmorMarker

// @f4 0x140c278f0  game/interface/PipboyMapData.cpp:751
namespace ns_PipboyMapData_GetPositionFromRef {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};


template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = rEntry.pObject;
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(arspPointer.get()->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldspace();

    // data.location (offset 0xd0) is not in the shared headers yet.
    const NiPoint3& QLocation() const { return *reinterpret_cast<const NiPoint3*>(reinterpret_cast<const char*>(this) + 0xd0); }
};

class TESWorldSpace
{
public:
    void AdjustMapMarkerCoord(NiPoint3& arPosition, bool abReverse);

    // The worldspace flags (offset 0x88) are not in the shared headers yet.
    unsigned char QFlags() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x88); }
};

namespace MapMarker
{
    enum MARKER_SCOPE
    {
        MARKER_SCOPE_WORLD = 0
    };
}

class PipboyMapData
{
private:
    static NiPoint3 GetPositionFromRef(BSPointerHandle<TESObjectREFR> ahRef, MapMarker::MARKER_SCOPE aeScope);
};

// src: PC_PDB_2019 0x140c278f0
NiPoint3 PipboyMapData::GetPositionFromRef(BSPointerHandle<TESObjectREFR> aObjectRefr, MapMarker::MARKER_SCOPE aeScope)
{
    NiPointer<TESObjectREFR> spObjectRefr;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(aObjectRefr, spObjectRefr);
    NiPoint3 kPosition = spObjectRefr->QLocation();
    TESWorldSpace* pWorldSpace = spObjectRefr->GetWorldspace();
    if (pWorldSpace && (aeScope == MapMarker::MARKER_SCOPE_WORLD || !(pWorldSpace->QFlags() & 0x40)))
        pWorldSpace->AdjustMapMarkerCoord(kPosition, false);
    return kPosition;
}
}   // namespace ns_PipboyMapData_GetPositionFromRef

// @f4 0x140c28430  game/interface/PipboyMapData.cpp:1085
namespace ns_PipboyMapData_lambda_9253dbdd_operator_call {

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


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();         // 00

    TESFileArray* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (BGSLocation: TESForm at 0, then TESFullName and BGSKeywordForm)
// src: reasoned name (cleared: the byte at 134 that BGSLocation::SetLocationCleared sets)
class BGSLocation : public TESForm
{
public:
    // src: RTTI (TESFullName and BGSKeywordForm base sub-objects, 20 to 50)
    void* fullNameComponent;    // 20
    void* fullName;             // 28
    void* keywordFormBase;      // 30
    uint64_t unk38;             // 38
    uint64_t pKeywordsA;             // 40
    uint64_t unk48;             // 48
    uint64_t pParentLoc;             // 50
    uint64_t pUnreportedCrimeFaction;             // 58
    uint64_t pMusicType;             // 60
    uint64_t pZone;             // 68
    uint64_t unk70;             // 70
    uint64_t unk78;             // 78
    uint64_t SpecialRefsA_pBuffer;             // 80
    uint64_t unk88;             // 88
    uint64_t unk90;             // 90
    uint64_t UniqueNPCsA_pBuffer;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t pOverrideData;             // b0
    uint64_t NewUnloadedRefsA_pBuffer;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    uint64_t NewSpecialRefsA_pBuffer;             // d0
    uint64_t unkd8;             // d8
    uint64_t unke0;             // e0
    uint64_t spPromoteRefsTask_m_pObject;             // e8
    uint64_t PromotedRefsArray_pBuffer;             // f0
    uint64_t unkf8;             // f8
    uint64_t unk100;            // 100
    uint64_t unk108;            // 108
    uint64_t KeywordDataA_pBuffer;            // 110
    uint64_t unk118;            // 118
    uint64_t unk120;            // 120
    uint64_t unk128;            // 128
    uint32_t uiLastChecked;            // 130
    bool cleared;               // 134
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: modding-community layout (GetEditorLocation is slot 76, hexadecimal 4c, of the primary virtual table;
    // the slots before it, TESForm's and this class's own, are not used here and carry their number)
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b();
    virtual BGSLocation* GetEditorLocation() const;             // 4c  src: PC_PDB_2019 0x14040f080
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (owns the reference a handle lookup added and drops it when it goes out of scope)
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

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

// src: modding-community layout (BSTHashMap: a scatter table; the capacity at 0c, the sentinel that ends every
// chain at 18 and the entry block of its allocator at 28)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;                // 00
        Value value;            // 04
        Entry* pNext;           // 08
    };

    // src: reasoned name (the position of an entry; a null entry when the key is not in the map)
    struct const_iterator
    {
        explicit const_iterator(Entry* apEntry) : pEntry(apEntry) {}

        Entry* pEntry;
    };

    // src: reasoned name (the position past the last entry)
    const_iterator end() const { return const_iterator(0); }

    // src: reasoned name (finds the entry of a key: the key's CRC picks the slot where its chain starts)
    const_iterator find(const Key& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        if (pEntries == 0)
            return end();
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry == 0 || pEntry->pNext == 0)
            return end();
        do
        {
            if (pEntry->key == aKey)
                return const_iterator(pEntry);
            pEntry = pEntry->pNext;
        } while (pEntry != 0 && pEntry != pSentinel);
        return end();
    }

    uint64_t unk00;             // 00
    uint32_t unk08;             // 08
    uint32_t uiCapacity;        // 0c
    uint32_t uiFree;            // 10
    uint32_t uiLastFree;        // 14
    Entry* pSentinel;           // 18
    uint64_t unk20;             // 20
    Entry* pEntries;            // 28
};

// src: PC_PDB_2019 (PipboyValue)
// src: modding-community layout (the id at 08, the parent at 10)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame(); virtual void Serialize(); virtual void SerializeChanges(); virtual void GetType();
    // src: reasoned name (virtual slot 5: marks the value changed so the Pip-Boy is sent its new state)
    virtual void SetDirty();

    // src: PC_PDB_2019 0x140c47b10
    unsigned int GetId() const;

    uint32_t uiId;              // 08
    bool bDirty;                // 0c
    PipboyValue* pParent;       // 10
};

// src: PC_PDB_2019 (PipboyPrimitiveValue<bool>)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;                    // 18
};

// src: PC_PDB_2019 (PipboyObject)
class PipboyObject : public PipboyValue
{
public:
    // src: PC_PDB_2019 0x140c171e0
    template <class T>
    T* GetMember(const BSFixedString& arName);
};

// src: PC_PDB_2019 (PipboyMapData)
// src: reasoned name (the map from the id of a travel marker's Pip-Boy object to the handle of its map marker)
class PipboyMapData
{
public:
    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t pSinksA_pBuffer;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint64_t pPendingRegistersA_pBuffer;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t pPendingUnregistersA_pBuffer;             // 40
    uint64_t unk48;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t PipboyDataMutex_CriticalSection_DebugInfo;             // 60
    uint64_t unk68;             // 68
    uint64_t PipboyDataMutex_CriticalSection_OwningThread;             // 70
    uint64_t PipboyDataMutex_CriticalSection_LockSemaphore;             // 78
    uint64_t PipboyDataMutex_CriticalSection_SpinCount;             // 80
    uint64_t rThrottleManager;             // 88
    uint64_t rRootValue;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    uint64_t unka8;             // a8
    uint64_t unkb0;             // b0
    uint64_t unkb8;             // b8
    uint64_t unkc0;             // c0
    uint64_t unkc8;             // c8
    uint64_t unkd0;             // d0
    uint64_t unkd8;             // d8
    uint64_t unke0;             // e0
    uint64_t rMapObject;             // e8
    uint64_t unkf0;             // f0
    uint64_t unkf8;             // f8
    uint64_t unk100;            // 100
    uint64_t TravelLocationsMarkers_pTerminator;            // 108
    uint64_t unk110;            // 110
    uint64_t TravelLocationsMarkers_pTable;            // 118
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> > travelMarkerHandles;    // 120
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;
extern BSFixedString PipboyMapData_DungeonClearedStatusSC;

// src: PC_PDB_2019 (<lambda_9253dbdd273c40cc75df53d1acd9241a>, a lambda of Game/Interface/PipboyMapData.cpp)
// src: reasoned name (the closure: it captures the map data and, by reference, the location to show as cleared)
struct lambda_9253dbdd273c40cc75df53d1acd9241a
{
    PipboyMapData* pMapData;
    BGSLocation*& rpLocation;

    BSContainer::ForEachResult operator()(unsigned int, PipboyObject* apTravelLocationMarker) const;
};

// src: PC_PDB_2019 0x140c28430
// Brings the cleared flag of one travel marker on the Pip-Boy map up to date when its map marker belongs to the
// captured location.
BSContainer::ForEachResult lambda_9253dbdd273c40cc75df53d1acd9241a::operator()(unsigned int,
    PipboyObject* apTravelLocationMarker) const
{
    // The handle of the marker's map reference, or the null handle when the map does not know the marker.
    unsigned int uiId = apTravelLocationMarker->GetId();
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> >& rMap = pMapData->travelMarkerHandles;
    BSPointerHandle<TESObjectREFR> hMarker = BSUntypedPointerHandle_21_5_hNull;
    // Q14: the entry is taken out of the iterator at once; keeping the iterator and testing it.pEntry gives the
    // same search, but the compiler drops the second null test of the found entry and the code is 5 bytes shorter.
    BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR> >::Entry* pEntry = rMap.find(uiId).pEntry;
    if (pEntry != 0)
        hMarker = pEntry->value;

    // Look the map reference up by its handle.
    // Q14: the lookup fills a plain pointer, and the owning holder is made inside the branch where the reference
    // was found; one owning holder handed straight to the lookup reads the pointer back from the stack after the
    // calls and tests it again before the release (5 bytes longer).
    NiPointer<TESObjectREFR> spfound;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hMarker, spfound);
    if (spfound) {
        BSScopedHandleRef<TESObjectREFR> spmarkerRef(spfound);
        if (spmarkerRef->GetEditorLocation() == rpLocation) {
            // The marker belongs to the location: copy its cleared flag into the Pip-Boy value.
            bool bCleared = rpLocation->cleared;
            PipboyPrimitiveValue<bool>* pCleared =
                apTravelLocationMarker->GetMember<PipboyPrimitiveValue<bool> >(PipboyMapData_DungeonClearedStatusSC);
            if (pCleared->value != bCleared) {
                pCleared->value = bCleared;
                pCleared->SetDirty();
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_PipboyMapData_lambda_9253dbdd_operator_call

// @f4 0x140c29940  game/interface/PipboyObject.h:178
namespace ns_PipboyObject_CreateMember_float_PipboyThrottleManager {
extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct PipboyObject;
struct Object_PipboyPrimitiveThrottledValue_float_ctor{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;Object_PipboyPrimitiveThrottledValue_float_ctor(void*,float,PipboyObject*,void*);};
struct PipboyObject{void PipboyObject_AddMember(void*,Object_PipboyPrimitiveThrottledValue_float_ctor*);Object_PipboyPrimitiveThrottledValue_float_ctor* PipboyObject_CreateMember_float_PipboyThrottleManager(void*,const float&,void*,void*);};
Object_PipboyPrimitiveThrottledValue_float_ctor* PipboyObject::PipboyObject_CreateMember_float_PipboyThrottleManager(void* arName,const float& aValue,void* arThrottleManager,void* arThrottleSettings){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);void* memory=MemoryManager_Instance_cbuffer.Allocate(sizeof(Object_PipboyPrimitiveThrottledValue_float_ctor),0,false);Object_PipboyPrimitiveThrottledValue_float_ctor* object=memory?new(memory)Object_PipboyPrimitiveThrottledValue_float_ctor(arThrottleManager,aValue,this,arThrottleSettings):0;PipboyObject_AddMember(arName,object);return object;}
}   // namespace ns_PipboyObject_CreateMember_float_PipboyThrottleManager

// @f4 0x140c2bf30  bscore/BSTGlobalEvent.h:112
namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PlayerUpdateEvent;


struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerUpdateEvent>* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent = static_cast<BSTGlobalEvent::EventSource<PlayerUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerUpdateEvent_ctor

// @f4 0x140c2c2e0  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_ctor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern const char str_empty[];


template <class Char, int Capacity, class Policy>
class BSStringT
{
public:
    BSStringT(const BSStringT& other) : pString(nullptr), sLen(0), sMaxLen(0)
    {
        Set(other.pString ? other.pString : str_empty, 0);
    }

    ~BSStringT()
    {
        Char* text = pString;
        if (text) {
            MemoryManager::GetSingleton()->Deallocate(text, false);
            pString = nullptr;
        }
    }

    bool Set(const Char* text, size_t length);

private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

class PipboyValue
{
public:
    PipboyValue(unsigned __int64 parent);
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class ValueType>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(ValueType aValue, PipboyValue* apParent);
    virtual ~PipboyPrimitiveValue();

private:
    ValueType Value;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x140c2c2e0
template <>
PipboyPrimitiveValue<BSString>::PipboyPrimitiveValue(BSString aValue, PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), Value(aValue)
{}
}   // namespace ns_PipboyPrimitiveValue_BSStringT_char_1_DynamicMemoryManagementPol_ctor

// @f4 0x140c2c3e0  game/interface/pipboyprimitivethrottledvalue.h:44
template <class T>
class PipboyThrottleSettings;

template <>
class PipboyThrottleSettings<unsigned char> {
public:
    float DelayMs;
    std::function<bool __cdecl(unsigned char, unsigned char)> Predicate;

    // src: PC_PDB_2019 0x140c2c3e0
    PipboyThrottleSettings();
};

PipboyThrottleSettings<unsigned char>::PipboyThrottleSettings()
    : Predicate()
{
    DelayMs = -1.0f;
    Predicate = nullptr;
}

// @f4 0x140c2c480  game/interface/pipboyprimitivethrottledvalue.h:44
namespace ns_PipboyThrottleSettings_bool_ctor {
template <class T>
struct PipboyThrottleSettings {
    PipboyThrottleSettings();

    float updateInterval;
    std::function<bool(T, T)> shouldUpdate;
};

// src: PC_PDB_2019 0x140c2c480
template <>
PipboyThrottleSettings<bool>::PipboyThrottleSettings() {
    updateInterval = -1.0f;
    shouldUpdate = nullptr;
}
}   // namespace ns_PipboyThrottleSettings_bool_ctor
