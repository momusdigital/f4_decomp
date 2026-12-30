// Functions of shared/tesforms/world/TESWorldSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <math.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "types/TESObjectCELL.h"
#include "Actor.h"

// @f4 0x140494440  shared/tesforms/world/TESWorldSpace.cpp:3149
namespace ns_TESWorldSpace_AddMultiBoundRef {
extern __declspec(thread) unsigned int etMemContextS;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~AutoMemContext() { etMemContextS = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140499e50
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESBoundObject;
class TESObjectCELL;

template <unsigned int T_BITS, unsigned int T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}

    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : kHandle(other.kHandle) {}

    Handle kHandle;
};

struct OBJ_REFR {
    NiPoint3 Angle;
    float fAnglePad;
    NiPoint3 Location;
    float fLocationPad;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    const NiPoint3& GetMultiBoundHalfExtent();
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    const NiPoint3& GetLocation() const { return data.Location; }

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    OBJ_REFR data;
};

class MultiBoundMarkerData {
public:
    static bool MultiBoundIntersectsCell(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, int aiX, int aiY);
};

extern TESBoundObject* pBoundMarker;
extern TESBoundObject* pRoomMarker;

class RefList : public BSSimpleList<TESObjectREFR*> {
public:
    RefList()
    {
        m_item = 0;
        m_pkNext = 0;
    }
    explicit RefList(TESObjectREFR* const& item)
    {
        m_item = item;
        m_pkNext = 0;
    }

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    __forceinline void AddHead(TESObjectREFR* item)
    {
        if (m_item) {
            RefList* node = new RefList(m_item);
            node->m_pkNext = m_pkNext;
            m_pkNext = node;
            m_item = item;
        } else {
            m_item = item;
        }
    }
};

inline int Floor(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (value - whole >= 0.0f)
        return static_cast<int>(whole);
    whole -= 1.0f;
    return static_cast<int>(whole);
}

class TESWorldSpace : public TESForm {
public:
    void AddMultiBoundRef(TESObjectREFR* apRef);

    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t TextureName_pData;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t CellMap_pTerminator;
    uint64_t unk060;
    uint64_t CellMap_pTable;
    uint64_t pPersistentCell;
    uint64_t pTerrainManager;
    uint64_t pClimate;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t FixedPersistentRefMap_pTerminator;
    uint64_t unk0B8;
    uint64_t FixedPersistentRefMap_pTable;
    uint64_t MobilePersistentRefs_pBuffer;
    uint64_t unk0D0;
    uint64_t unk0D8;
    BSTHashMap<unsigned int, BSSimpleList<TESObjectREFR*>*, BSTDefaultScatterTable> OverlappedMultiboundMap;
};

// src: PC_PDB_2019 0x140494440
void TESWorldSpace::AddMultiBoundRef(TESObjectREFR* apRef)
{
    AutoMemContext context(0x68);

    if (apRef && (apRef->GetObjectReference() == pBoundMarker || apRef->GetObjectReference() == pRoomMarker)) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef = apRef->GetHandle();
        const NiPoint3& halfextent = apRef->GetMultiBoundHalfExtent();
        float fradius = sqrtf(halfextent.x * halfextent.x + halfextent.y * halfextent.y + halfextent.z * halfextent.z);
        const NiPoint3& location = apRef->GetLocation();

        short sminx = static_cast<short>(Floor(location.x - fradius) >> 12);
        short sminy = static_cast<short>(Floor(location.y - fradius) >> 12);
        short smaxx = static_cast<short>(Floor(location.x + fradius) >> 12);
        short smaxy = static_cast<short>(Floor(location.y + fradius) >> 12);
        short scellx = static_cast<short>(Floor(location.x) >> 12);
        short scelly = static_cast<short>(Floor(location.y) >> 12);

        for (short sx = sminx; sx <= smaxx; ++sx) {
            for (short sy = sminy; sy <= smaxy; ++sy) {
                if ((sx != scellx || sy != scelly) && MultiBoundMarkerData::MultiBoundIntersectsCell(ahRef, sx, sy)) {
                    unsigned int ikey = (sx << 16) | static_cast<unsigned short>(sy);
                    BSSimpleList<TESObjectREFR*>* preflist = 0;
                    if (!OverlappedMultiboundMap.GetAt(ikey, preflist) || !preflist) {
                        preflist = new RefList;
                        OverlappedMultiboundMap.SetAt(ikey, preflist);
                    }
                    static_cast<RefList*>(preflist)->AddHead(apRef);
                }
            }
        }
    }
}
}   // namespace ns_TESWorldSpace_AddMultiBoundRef

// @f4 0x14049d4a0  shared/tesforms/world/TESWorldSpace.cpp:3415
namespace ns_FindClosestLandingZoneFunctor_IsLandingAreaClear {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (OBJ_REFR: the angle at 00, the location at 10)
class OBJ_REFR
{
public:
    NiPoint3 angle;             // 00
    uint32_t uiAnglePad;        // 0c
    NiPoint3 location;          // 10
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: modding-community layout (BSTEventSource<ActorValueEvents::ActorValueChangedEvent>; 0x58 bytes: three
// sink arrays, a lock and a busy flag)
class ActorValueChangedEventSource
{
public:
    BSTArray<void*> eventSinks;         // 00
    BSTArray<void*> pendingRegisters;   // 18
    BSTArray<void*> pendingUnregisters; // 30
    BSSpinLock lock;                    // 48
    bool notifying;                     // 50
};

// src: PC_PDB_2019 (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; only the members used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;       // src: PC_PDB_2019 0x14040f5b0

    void* pEventSinkActiveGraph;        // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* pEventSinkAnimationGraph;     // 38  BSTEventSink<BSAnimationGraphEvent>
    void* pEventSinkInventoryList;      // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* pAnimationGraphManagerHolder; // 48  IAnimationGraphManagerHolder
    void* pKeywordFormBase;             // 50  IKeywordFormBase
    void* pActorValueOwner;             // 58  ActorValueOwner
    ActorValueChangedEventSource actorValueEventSource; // 60  BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
    TESObjectCELL* pParentCell;         // b8
    OBJ_REFR data;                      // c0
};


// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    void* pEventSinkVtbl;                                           // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                        // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                         // 10
    float fCrimeUpdateTimer;                                        // 18
    float fRemoveExcessDeadTimer;                                   // 1c
    int iNumberHighActors;                                          // 20
    int iNumberFullyEnabledHighActors;                              // 24
    int iCrimeNumber;                                               // 28
    BSPointerHandle<Actor> hStatdetect;                             // 2c
    bool bRunDetection;                                             // 30
    bool bShowDetectionStats;                                       // 31
    bool bProcessHigh;                                              // 32
    bool bProcessLow;                                               // 33
    bool bProcessMHigh;                                             // 34
    bool bProcessMLow;                                              // 35
    bool bProcessSche;                                              // 36
    bool bShowSubtitle;                                             // 37
    bool bUpdatingLowList;                                          // 38
    float fSecondsPassedNoProcess;                                  // 3c
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // 40
};

// src: PC_PDB_2019 (ProcessLists::pinstanceS, the process lists singleton)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

// src: RTTI (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffer);     // src: PC_PDB_2019 0x1400f73a0
};

// The game's TES singleton.
extern TES* tes_2;     // src: reasoned name (the TES singleton)

// The clearance added to each actor's radius around a landing marker.
extern float fDragonLandingZoneClearRadius_uValue_str;    // src: reasoned name (landing clearance padding)

// src: PC_PDB_2019 (FindClosestLandingZoneFunctor; 0x28 bytes)
class FindClosestLandingZoneFunctor
{
public:
    bool IsLandingAreaClear(TESObjectREFR* apLandingMarker);

    NiPoint3 StartLocation;                         // 00
    float fClosestLandMarkerDistanceSquared;        // 0c
    TESObjectREFR* pClosestLandMarker;              // 10
    float fClosestCrashMarkerDistanceSquared;       // 18
    TESObjectREFR* pClosestCrashMarker;             // 20
};

// src: PC_PDB_2019 0x14049d4a0
// A landing marker is clear when no high-process actor stands within its radius plus a clearance of it.
bool FindClosestLandingZoneFunctor::IsLandingAreaClear(TESObjectREFR* apLandingMarker)
{
    // Q14: one result with a break out of the loop; returning false and true directly from the loop and the
    // cell test lays out the exits and the saved registers differently.
    bool bClear = true;
    // Only a marker in a loaded cell can have actors around it.
    if (tes_2->IsCellLoaded(apLandingMarker->pParentCell, true)) {
        ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
        for (uint32_t i = 0; i < pLists->HighActorHandleArray.size; ++i) {
            // Look each actor up; the holder drops the reference at the end of the pass.
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(pLists->HighActorHandleArray[i]));
            if (spactor) {
                // Q14: the clearance is read into a local before the radius call; adding the global straight to
                // the call's result reads it after the call and keeps the sum in a different register.
                float fPadding = fDragonLandingZoneClearRadius_uValue_str;
                float fRadius = spactor->GetRadius() + fPadding;
                // An actor closer than its radius plus the clearance blocks the landing.
                if (spactor->GetDistanceSqFromPoint(apLandingMarker->data.location) < fRadius * fRadius) {
                    bClear = false;
                    break;
                }
            }
        }
    }
    return bClear;
}
}   // namespace ns_FindClosestLandingZoneFunctor_IsLandingAreaClear
