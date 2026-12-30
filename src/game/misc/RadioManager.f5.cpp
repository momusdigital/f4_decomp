// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include <math.h>
#include <string.h>
#include <new>
#include "shared/BSTSetKeyValuePolicy.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"

// @f4 0x140cc4510  game/misc/RadioManager.cpp:1022
namespace ns_AddDetectedTransmitter {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const char* GetDisplayFullName();
};


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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
struct BSTScatterTableDefaultHashPolicy;

template <>
struct BSTScatterTableDefaultHashPolicy<float> {
    static bool Equal(const float& left, const float& right) { return left == right; }
    static unsigned int Hash(const float& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned int*>(&key), 0);
        return hash;
    }
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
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

// @f4-second-body 0x140ccc2d0
template <class Traits>
template <class F>
inline bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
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

    bool Insert(const typename Kernel::Key& key) { return SetAtIfNotPresentImpl(key, key); }

protected:
    bool SetAtIfNotPresentImpl(const typename Kernel::Key& key, const typename Kernel::Value& value);

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K>
class BSTSet {
public:
    bool Insert(const K& key) { return table.Insert(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, K, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, K, BSTSetKeyValuePolicy> >, 8> > table;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

int BSsprintf(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace SendHUDMessage {
void ShowRadioMessage(const char* apMessage);
}

namespace RadioManager {
struct PipboyFrequencyDetectionEvent {
    float fFrequency;
    bool bDetected;
};

struct PipboyTransmitterDetectionEvent {
    TESObjectREFR* pTransmitter;
    bool bDetected;
};

void EnablePlayerRadio(bool abEnable, bool abAuto);
}

namespace A0xa30a2e76 {
struct TransmitterData {
    uint8_t unk00[0x28];
    float fMinRange;
    float fMaxRange;
    ObjectRefHandle hTransRef;
    ObjectRefHandle hSourceRef;
    float fFrequency;
    uint8_t unk3c[2];
    bool bDetected;
};

struct ReceiverData {
    uint8_t unk00[0x4c];
    float fFrequency;
    uint8_t unk50[0x0c];
    bool bUnk5c;
};
}

extern SettingT<GameSettingCollection> sRadioStationDiscovered;
extern SettingT<GameSettingCollection> sRadioStationDefaultName;

extern BSTHashMap<float, int, BSTDefaultScatterTable> PlayerFreqsMap; // detected frequency counts
extern BSTSet<float> DiscoveredFreqs; // detected frequencies
extern bool bFirstUpdate; // bFirstUpdate
extern A0xa30a2e76::ReceiverData* pPipboyReceiver; // pPipboyReceiver
extern bool LastDeactivateWasAuto; // LastDeactivateWasAuto
extern BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent> PipboyFrequencyDetectionEventSource; // PipboyFrequencyDetectionEventSource
extern BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent> PipboyTransmitterDetectionEventSource; // PipboyTransmitterDetectionEventSource

namespace {

bool IsAnyOtherDetected(ObjectRefHandle aQueryRepeater, ObjectRefHandle aRepeaterSource); // IsAnyOtherDetected

// src: PC_PDB_2019 0x140cc4510
void AddDetectedTransmitter(const A0xa30a2e76::TransmitterData& arTransData)
{
    NiPointer<TESObjectREFR> sptransRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arTransData.hTransRef, sptransRef);
    NiPointer<TESObjectREFR> spsourceRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arTransData.hSourceRef, spsourceRef);

    int itransCount = 0;
    if (!PlayerFreqsMap.GetAt(arTransData.fFrequency, itransCount) || !itransCount) {
        TESObjectREFR* pref = arTransData.hSourceRef.handle ? spsourceRef : sptransRef;
        if (!bFirstUpdate) {
            const char* pname = 0;
            if (pref)
                pname = pref->GetDisplayFullName();
            if (!pname || !*pname)
                pname = sRadioStationDefaultName.uValue.str;
            char buffer[1024];
            BSsprintf(buffer, 1024, sRadioStationDiscovered.uValue.str, pname);
            SendHUDMessage::ShowRadioMessage(buffer);
        }
        DiscoveredFreqs.Insert(arTransData.fFrequency);
        RadioManager::PipboyFrequencyDetectionEvent frequencyEvent = { arTransData.fFrequency, true };
        PipboyFrequencyDetectionEventSource.Notify(frequencyEvent);
        if (LastDeactivateWasAuto && pPipboyReceiver && !pPipboyReceiver->bUnk5c && pPipboyReceiver->fFrequency == arTransData.fFrequency)
            RadioManager::EnablePlayerRadio(true, true);
    }
    ++itransCount;
    PlayerFreqsMap.SetAt(arTransData.fFrequency, itransCount);

    if (sptransRef) {
        RadioManager::PipboyTransmitterDetectionEvent transEvent = { sptransRef, true };
        PipboyTransmitterDetectionEventSource.Notify(transEvent);
    }
    if (spsourceRef) {
        if (!IsAnyOtherDetected(arTransData.hTransRef, arTransData.hSourceRef)) {
            RadioManager::PipboyTransmitterDetectionEvent sourceEvent = { spsourceRef, false };
            PipboyTransmitterDetectionEventSource.Notify(sourceEvent);
        }
    }
}

}
}   // namespace ns_AddDetectedTransmitter

// @f4 0x140cc60a0  game/misc/RadioManager.cpp:1059
namespace ns_RemoveDetectedTransmitter {
// src: PC_PDB_2019 0x140cc60a0

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) {}

    unsigned int iBits;   // 0x0
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;


struct FloatIntEntry {
    float key;
    int value;
    FloatIntEntry* pNext;
};


struct FloatIntMap;
bool BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor(FloatIntMap* apThis, FloatIntEntry* apEntries, unsigned int auiCRC, const float& arKey, const int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
bool BSTScatterTableKernel_ConditionalRemoveAt_float_int(FloatIntMap* apThis, FloatIntEntry* apEntries, unsigned int auiCRC, const float& arKey,
                   AlwaysMatchFunctor& arFunctor);
void BSTScatterTableBase_Rehash_float_int(FloatIntMap* apThis);
void BSCRC32_GenerateCRC_2(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);

struct FloatIntMap {
    __forceinline static unsigned int Hash(const float& arKey)
    {
        unsigned int uiCRC;
        BSCRC32_GenerateCRC_2(uiCRC, *reinterpret_cast<const unsigned int*>(&arKey), 0);
        return uiCRC;
    }
    __forceinline bool GetAtHashed(unsigned int uiCRC, const float& arKey, int& arValue)
    {
        FloatIntEntry* pResult = 0;
        if (pEntries) {
            FloatIntEntry* pEntry = &pEntries[uiCRC & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (arKey == pEntry->key) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bResult = pResult != 0;
        if (bResult)
            arValue = pResult->value;
        return bResult;
    }
    __forceinline bool GetAt(const float& arKey, int& arValue)
    {
        unsigned int uiCRC = Hash(arKey);
        return GetAtHashed(uiCRC, arKey, arValue);
    }
    __forceinline void SetAt(const float& arKey, const int& arValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiCRC = Hash(arKey);
        while (!BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor(this, pEntries, uiCRC, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_float_int(this);
    }
    __forceinline bool RemoveAt(const float& arKey)
    {
        AlwaysMatchFunctor kFunctor;
        unsigned int uiCRC = Hash(arKey);
        return BSTScatterTableKernel_ConditionalRemoveAt_float_int(this, pEntries, uiCRC, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiSize;          // 0x04
    unsigned int uiFree;          // 0x08
    unsigned int uiLastFree;      // 0x0c
    FloatIntEntry* pSentinel;     // 0x10
    void* pAllocPad;              // 0x18
    FloatIntEntry* pEntries;      // 0x20
};

struct PipboyFrequencyDetectionEvent {
    float fFrequency;
    bool bDetected;
};

struct PipboyTransmitterDetectionEvent {
    TESObjectREFR* pRef;
    bool bDetected;
};

struct RadioState {
    char pad00[0x4c];
    float fFrequency;    // 0x4c
    char pad50[0xc];
    bool bEnabled;       // 0x5c
};

struct TransmitterData {
    char pad00[0x30];
    ObjectRefHandle hTransmitter;   // 0x30
    ObjectRefHandle hSource;        // 0x34
    float fFrequency;               // 0x38
};

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
const char* TESObjectREFR_GetDisplayFullName(TESObjectREFR* apRef);
void SendHUDMessage_ShowRadioMessage(const char* apText);
void RadioManager_EnablePlayerRadio(bool abFirst, bool abSecond);
bool IsAnyOtherDetected(ObjectRefHandle aTransmitter, ObjectRefHandle aSource);
void BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify(void* apSource, const PipboyFrequencyDetectionEvent& arEvent);
void BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(void* apSource, const PipboyTransmitterDetectionEvent& arEvent);
int BSsprintf_char_uint64(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern FloatIntMap PlayerFreqsMap_at_8;
extern bool bFirstUpdate;
extern RadioState* pPipboyReceiver;
extern bool LastDeactivateWasAuto;
extern char PipboyFrequencyDetectionEventSource;
extern char PipboyTransmitterDetectionEventSource;
extern SettingT<GameSettingCollection> sRadioSignalLost;
extern SettingT<GameSettingCollection> sRadioStationDefaultName;

// src: PC_PDB_2019 0x140cc60a0
void RemoveDetectedTransmitter(const TransmitterData& arTransData)
{
    NiPointer<TESObjectREFR> sptransRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arTransData.hTransmitter, sptransRef);
    NiPointer<TESObjectREFR> spsourceRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arTransData.hSource, spsourceRef);

    int itransCount;
    if (PlayerFreqsMap_at_8.GetAt(arTransData.fFrequency, itransCount)) {
        --itransCount;
        if (itransCount > 0) {
            PlayerFreqsMap_at_8.SetAt(arTransData.fFrequency, itransCount);
        } else {
            PlayerFreqsMap_at_8.RemoveAt(arTransData.fFrequency);
            TESObjectREFR* spRef = arTransData.hSource.iBits ? spsourceRef : sptransRef;
            if (!bFirstUpdate) {
                const char* pName = 0;
                if (spRef)
                    pName = TESObjectREFR_GetDisplayFullName(spRef);
                if (!pName || !*pName)
                    pName = sRadioStationDefaultName.uValue.str;
                char acBuffer[0x400];
                BSsprintf_char_uint64(acBuffer, 0x400, sRadioSignalLost.uValue.str, pName);
                SendHUDMessage_ShowRadioMessage(acBuffer);
            }
            PipboyFrequencyDetectionEvent kFreqEvent;
            kFreqEvent.fFrequency = arTransData.fFrequency;
            kFreqEvent.bDetected = false;
            BSTEventSource_RadioManager_PipboyFrequencyDetectionEvent_Notify(&PipboyFrequencyDetectionEventSource, kFreqEvent);
            RadioState* pRadio = pPipboyReceiver;
            if (pRadio && pRadio->bEnabled && pRadio->fFrequency == arTransData.fFrequency) {
                RadioManager_EnablePlayerRadio(false, true);
                LastDeactivateWasAuto = true;
            }
        }
        if (sptransRef) {
            PipboyTransmitterDetectionEvent kEvent;
            kEvent.pRef = sptransRef;
            kEvent.bDetected = false;
            BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(&PipboyTransmitterDetectionEventSource, kEvent);
        }
        if (spsourceRef) {
            bool bOther = IsAnyOtherDetected(arTransData.hTransmitter, arTransData.hSource);
            if (!bOther) {
                PipboyTransmitterDetectionEvent kEvent;
                kEvent.pRef = spsourceRef;
                kEvent.bDetected = bOther;
                BSTEventSource_RadioManager_PipboyTransmitterDetectionEvent_Notify(&PipboyTransmitterDetectionEventSource, kEvent);
            }
        }
    }
}
}   // namespace ns_RemoveDetectedTransmitter

// @f4 0x140cc6e50  game/misc/RadioManager.cpp:1580
namespace ns_RadioManager_lambda_a8e809a9_operator_call {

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (RADIO_DATA)
// src: reasoned name (the members: the frequency first, the rest cleared on construction)
struct RADIO_DATA
{
    RADIO_DATA() : fFrequency(0.0f), fRange(0.0f), uiFlags(0), bValid(false) {}

    float fFrequency;           // 00
    float fRange;               // 04
    uint32_t uiFlags;           // 08
    bool bValid;                // 0c
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047d030
    bool GetTransmitterData(RADIO_DATA& arData) const;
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
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (the range answer of the receiver; only the in-range flag at 3c is used here)
struct RangeInfo
{
    uint32_t LastTransLoc_x;             // 00
    uint32_t LastTransLoc_y;             // 04
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t spPathMessageQueue_pPtr;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint32_t BestSignalLevel;             // 38
    bool bInRange;              // 3c
};

// src: PC_PDB_2019 (`anonymous namespace'::TransmitterData)
// src: reasoned name (the members used here)
struct TransmitterData
{
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t SceneMap_pTerminator;                         // 18
    uint64_t unk20;                         // 20
    uint64_t SceneMap_pTable;                         // 28
    uint32_t hRef_iBits;                         // 30
    BSPointerHandle<TESObjectREFR> hOwner;  // 34
    float fFrequency;                       // 38
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData)
struct ReceiverData
{
    // src: PC_PDB_2019 0x140cc3b60 (`anonymous namespace'::ReceiverData::UpdateRangeInfo)
    RangeInfo* UpdateRangeInfo(BSPointerHandle<TESObjectREFR> ahTransRef, const RADIO_DATA& arData,
        BSPointerHandle<TESObjectREFR> ahOwner, void* apUnused);

    uint64_t unk00;             // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t RangeMap_pTerminator;             // 18
    uint64_t unk20;             // 20
    uint64_t RangeMap_pTable;             // 28
    uint64_t unk30;             // 30
    uint64_t unk38;             // 38
    uint64_t pOutputModel;             // 40
    uint32_t fTunedFreq;             // 48
    float fFrequency;           // 4c
};

namespace BGSAudio
{
    // src: PC_PDB_2019 0x14082fa70
    float QDefaultSpeedOfSound();
}

// src: PC_PDB_2019 (the closure of a lambda in Game/Misc/RadioManager.cpp)
// src: reasoned name (the captures: the receiver, the closest frequency gap so far and the frequency it belongs to)
struct lambda_a8e809a9ecab1717c29c694da8329b76
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahTransRef,
        TransmitterData* apTransData) const;

    ReceiverData* pReceiver;    // 00
    float& fBestDelta;          // 08
    float& fBestFrequency;      // 10
};

// src: PC_PDB_2019 0x140cc6e50
// Finds the transmitter whose frequency lies closest to the one the receiver is tuned to and that the receiver
// is in range of.
BSContainer::ForEachResult lambda_a8e809a9ecab1717c29c694da8329b76::operator()(
    const BSPointerHandle<TESObjectREFR>& ahTransRef, TransmitterData* apTransData) const
{
    // How far the transmitter's frequency lies from the receiver's.
    float fDelta = fabsf(pReceiver->fFrequency - apTransData->fFrequency);
    // Only a gap within the limit that beats the closest one so far is considered.
    if (fDelta <= BGSAudio::QDefaultSpeedOfSound() && fDelta < fBestDelta) {
        RADIO_DATA radioData;
        bool bHasData = false;
        // Read the transmitter's radio data from its reference.
        // Q14: the lookup goes through an inline helper, and the owning holder is made inside the branch where the
        // reference was found; one pointer handed straight to the lookup and released by hand reorders the
        // stores before the lookup and the registers after it.
        NiPointer<TESObjectREFR> spfound(LookupRefByHandle(ahTransRef));
        if (spfound) {
            BSScopedHandleRef<TESObjectREFR> spref(spfound);
            bHasData = spref->GetTransmitterData(radioData);
        }
        // The receiver must be in range of the transmitter; then it becomes the closest one.
        if (bHasData) {
            RangeInfo* pInfo = pReceiver->UpdateRangeInfo(ahTransRef, radioData, apTransData->hOwner, 0);
            if (pInfo->bInRange) {
                fBestDelta = fDelta;
                fBestFrequency = apTransData->fFrequency;
            }
        }
    }
    // Go on with the next transmitter.
    return BSContainer::kContinue;
}
}   // namespace ns_RadioManager_lambda_a8e809a9_operator_call

// @f4 0x140cc8090  game/misc/RadioManager.cpp:2299
namespace ns_RadioManager_lambda_298336ac_operator_call {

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
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : m_handle(arOther.m_handle) {}

    Handle m_handle;
};


// src: PC_PDB_2019 (RADIO_DATA)
// src: reasoned name (the members: the frequency first, the rest cleared on construction)
struct RADIO_DATA
{
    RADIO_DATA() : fFrequency(0.0f), fRange(0.0f), uiFlags(0), bValid(false) {}

    float fFrequency;           // 00
    float fRange;               // 04
    uint32_t uiFlags;           // 08
    bool bValid;                // 0c
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14047d030
    bool GetTransmitterData(RADIO_DATA& arData) const;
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
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 0x14082fa90 (BGSAudio::QPipboyRadioMinFrequency)
float BGSAudio_QPipboyRadioMinFrequency();
// src: PC_PDB_2019 0x14082faa0 (BGSAudio::QPipboyRadioMaxFrequency)
float BGSAudio_QPipboyRadioMaxFrequency();

// src: reasoned name (the closure of the channel purge: the transmitter's handle, captured by reference)
struct OuterCtx
{
    const BSPointerHandle<TESObjectREFR>* pTransRef;
};

// src: reasoned name (the transmitter's table of scene channels)
class IterScatterTable
{
public:
    // src: PC_PDB_2019 0x140cc9420
    void PurgeEmptyChannels(OuterCtx* apCtx);

    uint64_t unk00;             // 00  the first word of the table; the rest is not used here
};

// src: reasoned name (the range answer of the receiver; only the in-range flag at 3c is used here)
struct RangeInfo
{
    uint32_t LastTransLoc_x;             // 00
    uint32_t LastTransLoc_y;             // 04
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t spPathMessageQueue_pPtr;             // 18
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t unk30;             // 30
    uint32_t BestSignalLevel;             // 38
    bool bInRange;              // 3c
};

// src: PC_PDB_2019 (`anonymous namespace'::TransmitterData)
// src: reasoned name (the members used here)
struct TransmitterData
{
    uint64_t unk00;                         // 00
    IterScatterTable channels;    // 08
    uint64_t unk10;                         // 10
    uint64_t SceneMap_pTerminator;                         // 18
    uint64_t unk20;                         // 20
    uint64_t SceneMap_pTable;                         // 28
    uint32_t hRef_iBits;                         // 30
    BSPointerHandle<TESObjectREFR> hOwner;  // 34
    uint32_t fFreq;                         // 38
    uint16_t usRegCount;                         // 3c
    bool bDetected;                         // 3e
};

// src: PC_PDB_2019 (`anonymous namespace'::ReceiverData)
struct ReceiverData
{
    // src: PC_PDB_2019 0x140cc3b60 (`anonymous namespace'::ReceiverData::UpdateRangeInfo)
    RangeInfo* UpdateRangeInfo(BSPointerHandle<TESObjectREFR> ahTransRef, const RADIO_DATA& arData,
        BSPointerHandle<TESObjectREFR> ahOwner, void* apUnused);
};

// src: PC_PDB_2019 0x145a6be30 (`anonymous namespace'::pPipboyReceiver)
extern ReceiverData* pPipboyReceiver;

// src: PC_PDB_2019 0x140cc4510 (`anonymous namespace'::AddDetectedTransmitter)
void AddDetectedTransmitter(TransmitterData* apTransData);
// src: PC_PDB_2019 0x140cc60a0 (`anonymous namespace'::RemoveDetectedTransmitter)
void RemoveDetectedTransmitter(TransmitterData* apTransData);

// src: PC_PDB_2019 (the closure of a lambda in Game/Misc/RadioManager.cpp; it captures nothing)
struct lambda_298336ac02bbcee4c6be3e113868cced
{
    BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahTransRef,
        TransmitterData* apTransData) const;
};

// src: PC_PDB_2019 0x140cc8090
// Updates whether the Pipboy receiver picks up one transmitter, then drops the transmitter's empty channels.
BSContainer::ForEachResult lambda_298336ac02bbcee4c6be3e113868cced::operator()(
    const BSPointerHandle<TESObjectREFR>& ahTransRef, TransmitterData* apTransData) const
{
    if (pPipboyReceiver) {
        RADIO_DATA radioData;
        bool bHasData = false;
        // Read the transmitter's radio data from its reference.
        NiPointer<TESObjectREFR> spfound(LookupRefByHandle(ahTransRef));
        if (spfound) {
            BSScopedHandleRef<TESObjectREFR> spref(spfound);
            bHasData = spref->GetTransmitterData(radioData);
        }
        if (bHasData) {
            float fFrequency = radioData.fFrequency;
            // Only frequencies the Pipboy can tune to are detected.
            if (fFrequency >= BGSAudio_QPipboyRadioMinFrequency() && fFrequency <= BGSAudio_QPipboyRadioMaxFrequency()) {
                bool bWasDetected = apTransData->bDetected;
                RangeInfo* pInfo =
                    pPipboyReceiver->UpdateRangeInfo(ahTransRef, radioData, apTransData->hOwner, 0);
                if (bWasDetected != pInfo->bInRange) {
                    apTransData->bDetected = pInfo->bInRange;
                    if (bWasDetected)
                        RemoveDetectedTransmitter(apTransData);
                    else
                        AddDetectedTransmitter(apTransData);
                }
            }
        }
    }
    // Drop the channels that no longer play anything.
    OuterCtx ctx;
    ctx.pTransRef = &ahTransRef;
    apTransData->channels.PurgeEmptyChannels(&ctx);
    return BSContainer::kContinue;
}
}   // namespace ns_RadioManager_lambda_298336ac_operator_call

// @f4 0x140cc87b0  game/misc/RadioManager.cpp:2558
namespace ns_RadioManager_lambda_a6ab018d_operator_call {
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

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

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
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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

class TESBoundObject;


namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A radio transmitter's data; its frequency (offset 0x38) is not in the shared headers yet.
struct TransmitterData
{
    float QFrequency() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x38); }
};

// A lambda in RadioManager.cpp, walking the transmitters: it captures by reference the frequency looked for, a found
// flag and the name of the transmitter on that frequency, and stops at the first match.
struct FindTransmitterNameLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahTransRef, const TransmitterData* apTransData) const;

    float& rfFrequency;
    bool& rbFound;
    const char*& rpName;
};

// src: PC_PDB_2019 0x140cc87b0
BSContainer::ForEachResult FindTransmitterNameLambda::operator()(BSPointerHandle<TESObjectREFR>& ahTransRef,
                                                                 const TransmitterData* apTransData) const
{
    if (apTransData->QFrequency() == rfFrequency)
    {
        rbFound = true;
        NiPointer<TESObjectREFR> sptransRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahTransRef, sptransRef);
        rpName = sptransRef ? sptransRef->GetDisplayFullName() : 0;
    }
    return rbFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_RadioManager_lambda_a6ab018d_operator_call

// @f4 0x140cc8c50  game/misc/RadioManager.cpp:451
namespace ns_RadioManager_lambda_b575ef25_operator_call {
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

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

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
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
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

class TESBoundObject;

// A transmitter's radio data, filled by TESObjectREFR::GetTransmitterData (three values and a flag; their meaning is not
// known yet).
struct RADIO_DATA
{
    RADIO_DATA() : fValue0(0.0f), fValue1(0.0f), fValue2(0.0f), bFlag(false) {}

    float fValue0;
    float fValue1;
    float fValue2;
    bool bFlag;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetTransmitterData(RADIO_DATA& arData) const;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// A radio transmitter's data; its frequency (offset 0x38) is not in the shared headers yet.
struct TransmitterData
{
    float QFrequency() const { return *reinterpret_cast<const float*>(reinterpret_cast<const char*>(this) + 0x38); }
};

// The radio data of the reference a handle names.
inline bool GetTransmitterData(BSPointerHandle<TESObjectREFR> ahRef, RADIO_DATA& arData)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spRef);
    if (spRef)
        return spRef->GetTransmitterData(arData);
    return false;
}

// The inner lambda this one hands each transmitter on the frequency to (its call operator is RadioManager_lambda_0eebc84f_operator_call).
struct TransmitterVisitorLambda
{
    BSContainer::ForEachResult RadioManager_lambda_0eebc84f_operator_call(BSPointerHandle<TESObjectREFR> ahTransRef, const TransmitterData* apTransData,
                                             RADIO_DATA& arRadioData);
};

// A lambda in RadioManager.cpp walking the transmitters: those on the captured frequency that have radio data are
// handed to the captured visitor, whose answer becomes the walk's result.
struct VisitTransmittersOnFrequencyLambda
{
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahTransRef, const TransmitterData* apTransData) const;

    float& rfFrequency;
    BSContainer::ForEachResult& reResult;
    TransmitterVisitorLambda& rkVisitor;
};

// src: PC_PDB_2019 0x140cc8c50
BSContainer::ForEachResult VisitTransmittersOnFrequencyLambda::operator()(BSPointerHandle<TESObjectREFR>& ahTransRef,
                                                                          const TransmitterData* apTransData) const
{
    if (apTransData->QFrequency() == rfFrequency)
    {
        RADIO_DATA radioData;
        if (GetTransmitterData(ahTransRef, radioData))
            reResult = rkVisitor.RadioManager_lambda_0eebc84f_operator_call(ahTransRef, apTransData, radioData);
    }
    return reResult;
}
}   // namespace ns_RadioManager_lambda_b575ef25_operator_call

// @f4 0x140ccc2d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor {
struct ScatterEntry {
    float key;
    uint32_t val;
    ScatterEntry* next;
    __forceinline ScatterEntry(float k, const uint32_t& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
    ScatterEntry* BSTScatterTableKernel_GetNewEntry_float_int(void* table, ScatterEntry* entries);
    void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t keyBits, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts or updates a float-keyed entry in the scatter table, resolving bucket collisions.
    // src: PC_PDB_2019 0x140ccc2d0
    bool SetAt(ScatterEntry* entries, uint32_t hash, const float& key, const uint32_t& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const float& aKey, const uint32_t& aValue, void* arPreviousValueHandler) {
    (void)arPreviousValueHandler;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            float k = aKey;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = aValue;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_float_int(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_2(&homeHash, *reinterpret_cast<const uint32_t*>(&slot->key), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(aKey, aValue, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(aKey, aValue, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_int_NoOpPreviousValueFunctor
