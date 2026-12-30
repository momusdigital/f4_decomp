// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <math.h>
#include <xmmintrin.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "TESForm.h"
#include <cmath>
#include "NiPoint3.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <new>
#include "shared/BSISoundCategory.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BGSSoundCategory.h"
#include "types/BGSSoundOutput.h"
#include "types/BSActorPathingMessageQueue.h"
#include "enums/BSContainer.h"

// @f4 0x140cc0ed0  game/misc/RadioManager.cpp:1940
namespace ns_RadioManager_LoadGame {
// One slot of the float set: the key and the next slot of its chain (null while the slot is free).
struct FloatSetEntry {
    float key;
    uint32_t pad04;
    FloatSetEntry* next;

    void Set(float newKey, FloatSetEntry* newNext)
    {
        key = newKey;
        next = newNext;
    }
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t data, uint32_t seed);

// A scatter-table set of floats.
struct FloatSet {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    FloatSetEntry* sentinel;
    uint64_t unk18;
    FloatSetEntry* entries;

    void BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy();

    // CRC32 of a key's bits.
    static uint32_t Hash(const float& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, reinterpret_cast<const uint32_t&>(key), 0);
        return hash;
    }

    // Adds value unless it is already present, growing the table when it has no free slot.
    void Insert(const float& value)
    {
        size_t hash = Hash(value);
        for (;;) {
            FloatSetEntry* table = entries;
            if (table) {
                uint32_t mask = capacity - 1;
                FloatSetEntry* bucket = &table[mask & hash];
                if (!bucket->next) {
                    bucket->Set(value, sentinel);
                    --freeCount;
                    return;
                }
                FloatSetEntry* end = sentinel;
                FloatSetEntry* entry = bucket;
                do {
                    if (value == entry->key) {
                        return;
                    }
                    entry = entry->next;
                } while (entry != end);
                FloatSetEntry* freeEntry = 0;
                if (freeCount) {
                    do {
                        lastFree = (lastFree - 1) & mask;
                        FloatSetEntry* candidate = &table[lastFree];
                        if (!candidate->next) {
                            freeEntry = candidate;
                        }
                    } while (!freeEntry);
                    --freeCount;
                    FloatSetEntry* home = &table[Hash(bucket->key) & (capacity - 1)];
                    if (bucket == home) {
                        FloatSetEntry* next = bucket->next;
                        float key = value;
                        freeEntry->next = next;
                        freeEntry->key = key;
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(FloatSetEntry), bucket, sizeof(FloatSetEntry));
                        home->next = freeEntry;
                        bucket->Set(value, sentinel);
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_float_BSTSetKeyValuePolicy();
        }
    }
};

extern FloatSet DiscoveredFreqs_at_8;

struct LoadStream;

uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(LoadStream* stream);
void BGSLoadGameBuffer_LoadDataEndian(LoadStream* stream, void* buffer, uint32_t size, uint32_t count);

// Reads a count and that many floats from the stream into the global float set.
void RadioManager_LoadGame(LoadStream* apLoadGameBuffer)
{
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    for (uint32_t i = 0; i < count; ++i) {
        float ffreq;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &ffreq, 4, 4);
        DiscoveredFreqs_at_8.Insert(ffreq);
    }
}
}   // namespace ns_RadioManager_LoadGame

// @f4 0x140cc1b20  game/misc/RadioManager.cpp:2208
namespace ns_RadioManager_IsPlayerListening {
struct Tracker
{
    char pad00[0x48];
    float value;                // 0x48
    char pad4C[0x10];
    bool active;                // 0x5C
};

extern char RadioStateLock;      // lock
extern Tracker* pPipboyReceiver;

void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

// Under the lock: true when the active tracker holds a non-zero value within 0.01 of the given one.
bool RadioManager_IsPlayerListening(float afFreq)
{
    bool result = false;
    BSReadWriteLock_LockForRead(&RadioStateLock);
    Tracker* tracker = pPipboyReceiver;
    if (tracker && tracker->active && tracker->value != 0.0f)
        result = fabsf(tracker->value - afFreq) <= 0.01f;
    BSReadWriteLock_UnlockRead(&RadioStateLock);
    return result;
}
}   // namespace ns_RadioManager_IsPlayerListening

// @f4 0x140cc3980  game/misc/RadioManager.cpp:1201
namespace ns_ReceiverData_SetCurrFreq {
extern float real_3f800000;

struct ReceiverData
{
    uint8_t pad0[0x48];
    float prevFreq; // +0x48
    float currFreq; // +0x4c
    uint8_t pad50[0x8];
    float freqRatio; // +0x58
    void SetCurrFreq(float afFreq);
};

float BGSAudio_QRadioFuzzyRange();

void ReceiverData::SetCurrFreq(float afFreq)
{
    currFreq = afFreq;
    if (prevFreq == 0.0f)
    {
        freqRatio = real_3f800000;
        return;
    }
    float delta = fabsf(afFreq - prevFreq);
    float speed = BGSAudio_QRadioFuzzyRange();
    float ratio = real_3f800000;
    if (delta < speed)
    {
        float zero = _mm_cvtss_f32(_mm_setzero_ps());
        if (speed > zero)
            ratio = delta / speed;
    }
    freqRatio = ratio;
}
}   // namespace ns_ReceiverData_SetCurrFreq

// @f4 0x140cc3a70  game/misc/RadioManager.cpp:1567
namespace ns_ReceiverData_ActivelyReceives {
namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

namespace {

// src: PC_PDB_2019
struct TransmitterData {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint32_t transmitterHandle;
    uint32_t unknown34;
    float frequency;
    bool active;
};

// src: reasoned names for the receiver's transmitter lookup table.
struct TransmitterTable {
    struct Entry {
        uint32_t transmitterHandle;
        TransmitterData* transmitter;
        Entry* next;
    };

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint64_t unknown10;
    Entry* endOfChain;
    uint64_t unknown20;
    Entry* buckets;

    bool GetAt(const uint32_t& transmitterHandle, TransmitterData*& transmitter) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, transmitterHandle, 0);
        Entry* found = nullptr;
        if (buckets) {
            const size_t index = size_t(capacity - 1) & size_t(crc);
            Entry* entry = buckets + index;
            if (entry && entry->next) {
                do {
                    if (entry->transmitterHandle == transmitterHandle) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        const bool present = found != nullptr;
        if (present)
            transmitter = found->transmitter;
        return present;
    }
};

// src: PC_PDB_2019
struct ReceiverData {
    TransmitterTable transmitters;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    float frequency;
    uint32_t unknown4C;
    uint64_t unknown50;
    uint32_t unknown58;
    bool enabled;

    bool ActivelyReceives(TransmitterData& arTransData);
};

// src: PC_PDB_2019 0x140cc3a70
bool ReceiverData::ActivelyReceives(TransmitterData& arTransData)
{
    // Q14: The order of the equality operands affects instruction selection.
    if (enabled && frequency == arTransData.frequency) {
        TransmitterData* transmitter;
        if (transmitters.GetAt(arTransData.transmitterHandle, transmitter) && transmitter->active)
            return true;
    }
    return false;
}

}
}   // namespace ns_ReceiverData_ActivelyReceives

// @f4 0x140cc4250  game/misc/RadioManager.cpp:1526
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_ReceiverData_UpdateStaticHandle {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140cc4250 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

class TESObjectREFR;
class BGSSoundDescriptor;

// src: PDB 1.10.155 (class template BSPointerHandle: the handle base and the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : Handle(ahThat) {}
};

// src: PDB 1.10.155 (class BSISoundDescriptor: the descriptor interface and its nested resolution data)
class BSISoundDescriptor
{
public:
    struct ExtraResolutionData;

    virtual ~BSISoundDescriptor();
};

// src: PDB 1.10.155 (class BGSSoundDescriptorForm: the TESForm and descriptor bases, the member; the size, 0x30)
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor
{
public:
    BGSSoundDescriptor* pImpl;  // 28
};

// src: PDB 1.10.155 (class TESFullName: the form component base, the size, 0x10; the name string is one gap)
class TESFullName : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};



// src: PC_PDB_2019 0x141ac8360 (SetOutputModel), 0x141ac8310 (SetSoundCategory),
// 0x141ac8150 (IsPlaying), 0x141ac81a0 (IsPaused), 0x141ac8450 (SetVolume),
// 0x141ac89f0 (FadeInPlay), 0x141ac8a60 (FadeOutAndRelease); src: PDB 1.10.155 (members; IsValid under its placeholder)
class BSSoundHandle
{
public:
    // BSSoundHandle::IsValid (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsValid() const;

    bool IsPlaying() const;
    bool IsPaused() const;
    void SetSoundCategory(const BSISoundCategory*, unsigned short);
    void SetOutputModel(const BSISoundOutputModel*);
    bool SetVolume(float);
    bool FadeInPlay(unsigned short);
    bool FadeOutAndRelease(unsigned short);

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: its instance derives from HandleDetail::AsKeyStorage, which holds
// the key and the value with QKey and QValue; they are written in this struct)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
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

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(unsigned int&, unsigned int, unsigned int);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey.iBits, 0);
        return uiHash;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the two GetAt)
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
                    if (pEntry->QKey().iBits == aKey.iBits)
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

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table and GetAtImpl)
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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and GetAt)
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

// src: PC_PDB_2019 0x141aca5d0 (GetSoundHandle); src: PDB 1.10.155 (the size, 0x238; the members are one gap)
class BSAudioManager
{
public:
    // BSAudioManager::QInstance (src: PDB 1.10.155): the shared map has no name at this address.
    static BSAudioManager& QInstance();

    bool GetSoundHandle(BSSoundHandle&, const BSISoundDescriptor&, float, unsigned int, BSISoundDescriptor::ExtraResolutionData*);

    unsigned char unknown000[0x238];
};

namespace BGSAudio
{
    // BGSAudio::QRadioStaticSound (src: PDB 1.10.155): the shared map has no name at this address.
    const BGSSoundDescriptorForm* QRadioStaticSound();
    // BGSAudio::QPipboyRadioSoundCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* QPipboyRadioSoundCategory();
    // BGSAudio::QWorldRadioSoundCategory (src: PDB 1.10.155): the shared map has no name at this address.
    BGSSoundCategory* QWorldRadioSoundCategory();
    // src: PC_PDB_2019 0x14082fa80
    unsigned short QRadioStaticAttackTimeMS();
}

// src: PC_PDB_2019 0x140cc4880
// `anonymous namespace'::SetSoundPositionFromReceiver (src: PDB 1.10.155): the shared map's name carries the game's anonymous-namespace hash, which this file cannot spell, so the call goes by its placeholder.
void SetSoundPositionFromReceiver(BSSoundHandle&, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);

namespace
{
    struct RangeInfo;

    struct ReceiverData;

    // pPipboyReceiver (src: PDB 1.10.155), a global the shared map does not name
    extern ReceiverData* pPipboyReceiver;

    // src: PDB 1.10.155 (struct ReceiverData: the members; the size, 0x60)
    struct ReceiverData
    {
        void UpdateStaticHandle(float afStaticLevel);

        BSTHashMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;  // 30
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRcvrRef;  // 38
        const BGSSoundOutput* pOutputModel;  // 40
        float fTunedFreq;  // 48
        float fCurrFreq;  // 4C
        float fVolume;  // 50
        float fLastTotalStatic;  // 54
        float fFreqStatic;  // 58
        bool bEnabled;  // 5C
        bool NoStatic;  // 5D
    };
}

void ReceiverData::UpdateStaticHandle(float afStaticLevel)
{
    if (afStaticLevel > 0.0f)
    {
        if (!hStatic.IsValid())
        {
            const BGSSoundDescriptorForm* pDescriptor = BGSAudio::QRadioStaticSound();
            if (pDescriptor)
            {
                BGSSoundCategory* pCategory = this == pPipboyReceiver ? BGSAudio::QPipboyRadioSoundCategory() : BGSAudio::QWorldRadioSoundCategory();
                BSAudioManager::QInstance().GetSoundHandle(hStatic, (*pDescriptor), 0.0f, 0x10, 0);
                if (this != pPipboyReceiver)
                    SetSoundPositionFromReceiver(hStatic, hRcvrRef);
                hStatic.SetSoundCategory(pCategory ? pCategory : 0, 0);
                hStatic.SetOutputModel(pOutputModel ? pOutputModel : 0);
            }
        }

        if (hStatic.IsValid() && !hStatic.IsPlaying() && !hStatic.IsPaused())
        {
            fLastTotalStatic = afStaticLevel;
            hStatic.SetVolume(afStaticLevel);
            hStatic.FadeInPlay(BGSAudio::QRadioStaticAttackTimeMS());
        }
        else if (afStaticLevel != fLastTotalStatic)
        {
            fLastTotalStatic = afStaticLevel;
            hStatic.SetVolume(afStaticLevel);
        }
    }
    else if (hStatic.IsValid())
    {
        hStatic.FadeOutAndRelease(BGSAudio::QRadioStaticAttackTimeMS());
    }
}
}   // namespace ns_ReceiverData_UpdateStaticHandle
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140cc44d0  game/misc/RadioManager.cpp:769
float BGSAudio_QPipboyRadioMinFrequency(); // minimum
float BGSAudio_QPipboyRadioMaxFrequency(); // maximum

// True when the value lies within [minimum, maximum].
bool CanPipboyDetect(float value)
{
    return value >= BGSAudio_QPipboyRadioMinFrequency() && value <= BGSAudio_QPipboyRadioMaxFrequency();
}

// @f4 0x140cc5dd0  game/misc/RadioManager.cpp:755
extern float real_3f800000;
extern float fRadioMinSignalLevel_uValue_str;

float CalcSignalLevel(float x, float aInnerRad, float aOuterRad)
{
    float f;
    float result;
    float f2;
    f = (x - aOuterRad) / (aInnerRad - aOuterRad);
    if (!(f <= (float)0)) {
        result = real_3f800000;
        if (f < result) goto done;
        goto done2;
    }
    f = (float)0;
    done:
    result = f;
    done2:
    if (!(x > aOuterRad)) {
        f2 = fRadioMinSignalLevel_uValue_str;
        if (!(result >= f2)) {
            result = f2;
        }
    }
    return result;
}

// @f4 0x140cc79a0  game/misc/RadioManager.cpp:1731
namespace ns_RadioManager_lambda_5df70e84_operator_call {
// src: PDB 1.10.155  anonymous namespace ReceiverData (RadioManager.cpp)
struct ReceiverData
{
    unsigned char gap00[0x48];
    float fTunedFreq;          // 0x48
    float fCurrFreq;           // 0x4c
    unsigned char gap50[0x0c];
    bool bEnabled;             // 0x5c
};

// src: PDB 1.10.155  RangeInfo
struct RangeInfo
{
    unsigned char gap00[0x3c];
    bool BestInOuterRadius;    // 0x3c
};

struct RADIO_DATA;

// BSPointerHandle / BSUntypedPointerHandle<21,5> storage (one 32-bit bit field)
// src: PDB 1.10.155
struct TransmitterHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155  RegisterRadioTransmitterImpl::__l58 lambda captures
struct RadioRegisterContext
{
    const float* fnewTransFreq;
    TransmitterHandle* hnewTransRef;
    RADIO_DATA* radioData;
    TransmitterHandle* hsourceTransRef;
};

float BGSAudio_QRadioFuzzyRange();
RangeInfo* ReceiverData_UpdateRangeInfo(ReceiverData* receiver, TransmitterHandle* transRef, RADIO_DATA* radioData, TransmitterHandle* sourceRef, void* unused);
void ReceiverData_SetTunedFreq(ReceiverData* receiver, float freq);

extern const float real_7f7fffff;       // FLT_MAX in the low dword
extern const unsigned char xmm_7fffffff7fffffff7fffffff7fffffff;  // 0x7fffffff sign mask

// src: PDB 1.10.155  <lambda_5df70e840502a2f2058f94d7a9b24da0>::operator()
// Tests one receiver against a newly registered transmitter: retunes the
// receiver when the new frequency is closer than the tuned one, then keeps
// the scatter-table walk going.
int RadioManager_lambda_5df70e84_operator_call(RadioRegisterContext* context, ReceiverData* unused, ReceiverData* receiver)
{
    if (receiver->bEnabled)
    {
        float freqDist = fabsf(receiver->fCurrFreq - *context->fnewTransFreq);
        float fuzzyRange = BGSAudio_QRadioFuzzyRange();
        if (freqDist <= fuzzyRange)
        {
            float tunedFreq = receiver->fTunedFreq;
            float tunedDist;
            if (tunedFreq == 0.0f)
                tunedDist = real_7f7fffff;
            else
                tunedDist = fabsf(receiver->fCurrFreq - tunedFreq);

            if (freqDist < tunedDist)
            {
                TransmitterHandle sourceRef;
                sourceRef = *context->hsourceTransRef;

                TransmitterHandle transRef;
                transRef = *context->hnewTransRef;

                if (ReceiverData_UpdateRangeInfo(receiver, &transRef, context->radioData, &sourceRef, nullptr)->BestInOuterRadius)
                    ReceiverData_SetTunedFreq(receiver, *context->fnewTransFreq);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_5df70e84_operator_call

// @f4 0x140cc7b70  game/misc/RadioManager.cpp:1818
extern "C" void ReceiverData_RecalcTunedFreq(void* other);

// src: reasoned name
struct Other
{
    uint8_t m_auGap00[0x48];
    float   m_fField48;  // 0x48
    uint8_t m_auGap4c[0x10];
    uint8_t m_byte5c;    // 0x5c
};

// src: reasoned name
int RadioManager_lambda_57ffba7b_operator_call(void** a, uint32_t b, Other* other)
{
    if (other->m_byte5c && other->m_fField48 == *(float*)*a)
        ReceiverData_RecalcTunedFreq(other);

    return 1;
}

// @f4 0x140cc7e40  game/misc/RadioManager.cpp:2190
namespace ns_RadioManager_lambda_a8793249_operator_call {
// src: PC_PDB_2019 0x140cc7e40
// RadioManager.cpp lambda (ahTransRef, apTransData): for a transmitter on the receiver's frequency, copies whether the
// Pip-Boy receiver has it in range into the captured flag; stops the visit once that flag is set.

// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed);
}

// src: PC_PDB_2019 (ObjectRefHandle, reduced)
struct ObjectRefHandle
{
    unsigned int handle;
};

// src: PC_PDB_2019 (TransmitterData, reduced)
struct TransmitterData
{
    char unk00[0x38];
    float fFrequency;       // 38
};

// src: PC_PDB_2019 (ReceiverData::TransmitterInfo, reduced)
struct TransmitterInfo
{
    char unk00[0x3c];
    bool bInRange;          // 3c
};

// src: PC_PDB_2019 (BSTScatterTableEntry<ObjectRefHandle, TransmitterInfo*>)
struct TransmitterMapEntry
{
    ObjectRefHandle key;            // 00
    TransmitterInfo* value;         // 08
    TransmitterMapEntry* next;      // 10
};

// src: PC_PDB_2019 (BSTHashMap<ObjectRefHandle, TransmitterInfo*>, reduced)
struct TransmitterMap
{
    __forceinline bool GetAt(const ObjectRefHandle& key, TransmitterInfo*& aValue) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        TransmitterMapEntry* pResult = 0;
        if (entries) {
            TransmitterMapEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key.handle == key.handle) {
                        pResult = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool bFound = pResult != 0;
        if (bFound)
            aValue = pResult->value;
        return bFound;
    }

    char unk00[0xc];
    unsigned int capacity;              // 0c
    char unk10[0x8];
    TransmitterMapEntry* sentinel;      // 18
    char unk20[0x8];
    TransmitterMapEntry* entries;       // 28
};

// src: PC_PDB_2019 (`anonymous-namespace'::ReceiverData, reduced)
struct ReceiverData
{
    TransmitterMap Transmitters;
};

extern ReceiverData* pPipboyReceiver;   // pPipboyReceiver

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// The lambda's captures (both by reference).
struct FrequencyCaptures
{
    const float* pfFrequency;
    bool* pbInRange;
};

BSContainer::ForEachResult RadioManager_lambda_a8793249_operator_call(const FrequencyCaptures* self, const ObjectRefHandle& ahTransRef, TransmitterData* apTransData)
{
    if (fabsf(apTransData->fFrequency - *self->pfFrequency) <= 0.01f) {
        TransmitterInfo* pInfo;
        if (pPipboyReceiver->Transmitters.GetAt(ahTransRef, pInfo))
            *self->pbInRange = pInfo->bInRange;
    }
    return *self->pbInRange ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_RadioManager_lambda_a8793249_operator_call

// @f4 0x140cc7f30  game/misc/RadioManager.cpp:2238
namespace ns_RadioManager_lambda_d5b93287_operator_call {
class lambda_b575ef25277f41d5d3191f2b66e7ca30;

// src: PDB 1.10.155, radio data and receiver range map layouts
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    const TLookup& QKey() const { return Key; }
    const TStored& QValue() const { return Value; }

private:
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};


template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{

};

template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int Count>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType Entry;

    static bool IsEmpty(Entry* aCur, const Entry* aEnd)
    {
        return aCur < aEnd && aCur->pNext == 0;
    }

    static Entry* GetOccupied(Entry* aEntry, const Entry* aEnd)
    {
        while (IsEmpty(aEntry, aEnd))
            ++aEntry;
        return aEntry;
    }

protected:
    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0c
    Entry* pTerminator;       // 10
};

template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::Entry Entry;

    struct ConstIterator
    {
        ConstIterator(Entry* aCurr, const Entry* aEnd) : pCurr(aCurr), pEnd(aEnd) {}

    bool operator!=(const ConstIterator& aRhs) const { return pCurr != aRhs.pCurr; }
        void operator++()
        {
            do
                ++pCurr;
            while (pCurr < pEnd && !pCurr->pNext);
        }

        Entry* pCurr;
        const Entry* pEnd;
    };

    ConstIterator BeginImpl() const
    {
        Entry* aEntry = 0;
        Entry* aEnd = 0;
        if (pTable)
        {
            aEnd = pTable + this->uiSize;
            aEntry = BSTScatterTableKernel<TTraits>::GetOccupied(pTable, aEnd);
        }
        return ConstIterator(aEntry, aEnd);
    }

    ConstIterator EndImpl() const
    {
        Entry* aEnd = pTable ? pTable + this->uiSize : 0;
        return ConstIterator(aEnd, aEnd);
    }

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const
    {
        for (ConstIterator iter = BeginImpl(), iterEnd = EndImpl(); iter != iterEnd; ++iter)
            aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
    }


protected:
    Entry* pTable;  // 20
};

template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, Count> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;
    typedef typename TableType::ConstIterator ConstIterator;

    ConstIterator Begin() const { return this->BeginImpl(); }
    ConstIterator End() const { return this->EndImpl(); }

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace
{
    struct RangeInfo
    {
        NiPoint3 LastTransLoc;    // 00
        NiPoint3 LastRcvrLoc;     // 0c
        BSActorPathingMessageQueue* pPathMessageQueue;  // 18
        unsigned int LastTransParent;    // 20
        unsigned int LastRcvrParent;     // 24
        float LastRange;                 // 28
        float fSignalLevel;              // 2c
        float fNextCheckCountdown;       // 30
        float BestRange;                 // 34
        float BestSignalLevel;           // 38
        bool BestInOuterRadius;          // 3c
        bool IsSynced;                   // 3d
        bool bInOuterRadius;             // 3e
        bool CurrentInteriorCanReceive;  // 3f
    };

    struct TransmitterData;

    struct ReceiverData
    {
        float RecalcTunedFreq();
        void UpdateStaticHandle(float afStaticLevel);

        BSTHashMap<ObjectRefHandle, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                                     // 30
        ObjectRefHandle hRcvrRef;                                                   // 38
        const BGSSoundOutput* pOutputModel;                                                        // 40
        float fTunedFreq;                                                                          // 48
        float fCurrFreq;                                                                           // 4c
        float fVolume;                                                                             // 50
        float fLastTotalStatic;                                                                    // 54
        float fFreqStatic;                                                                         // 58
        bool bEnabled;                                                                             // 5c
        bool NoStatic;                                                                             // 5d
    };

}

// src: PDB 1.10.155, receiver update captures
class lambda_0eebc84f352b72872c79d82fd690bcef
{
public:
    lambda_0eebc84f352b72872c79d82fd690bcef(ReceiverData*& aRcvrData, float& aDistStatic)
        : apRcvrData(aRcvrData), fdistStatic(aDistStatic)
    {
    }

    ReceiverData*& apRcvrData;
    float& fdistStatic;
};

// src: PDB 1.10.155, transmitter iteration captures
class lambda_b575ef25277f41d5d3191f2b66e7ca30
{
public:
    lambda_b575ef25277f41d5d3191f2b66e7ca30(float& aFreq, BSContainer::ForEachResult& aResult,
                                            const lambda_0eebc84f352b72872c79d82fd690bcef& aFunctor)
        : afFreq(aFreq), eres(aResult), arFunctor(aFunctor)
    {
    }

    float& afFreq;
    BSContainer::ForEachResult& eres;
    const lambda_0eebc84f352b72872c79d82fd690bcef& arFunctor;
};

// src: PDB 1.10.155, scatter table within the transmitter map
struct TransmitterTable;
extern const TransmitterTable TransmitterMap_at_8;
extern void BSTScatterTableBase_ForEachImpl_lambda_b575ef25(const TransmitterTable* table, const lambda_b575ef25277f41d5d3191f2b66e7ca30& filter);

namespace
{
    // src: PC_PDB_2019 0x140ccb130
    template <class TFunctor>
    BSContainer::ForEachResult ForEachTransmitterOnFreq(float afFreq, const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        BSTScatterTableBase_ForEachImpl_lambda_b575ef25(&TransmitterMap_at_8, lambda_b575ef25277f41d5d3191f2b66e7ca30(afFreq, eres, arFunctor));
        return eres;
    }
}

// src: reasoned name for the range countdown update
struct CountdownFunctor
{
    CountdownFunctor(const float& aFdelta) : fdelta(aFdelta) {}
    const float& fdelta;
    void operator()(ObjectRefHandle, RangeInfo* apInfo) const
    {
        apInfo->fNextCheckCountdown -= fdelta;
    }
};

class lambda_d5b93287acb593bc9c952549ef45446f
{
public:
    BSContainer::ForEachResult operator()(ObjectRefHandle, ReceiverData* apRcvrData) const;

    const float& fdelta;
};

// src: PC_PDB_2019 0x140cc7f30
BSContainer::ForEachResult lambda_d5b93287acb593bc9c952549ef45446f::operator()(
    ObjectRefHandle, ReceiverData* apRcvrData) const
{
    apRcvrData->RangeMap.ForEach(CountdownFunctor(fdelta));
    if (!apRcvrData->bEnabled)
        return BSContainer::Continue;
    // Q14: the tuning test reads a named zero. Written as a literal, the compiler folds it together with the static
    // level's zero below and carries one register across the transmitter search instead of clearing it after the call.
    static const float kUntuned = 0.0f;
    float fdistStatic = 1.0f;

    if (apRcvrData->RecalcTunedFreq() != kUntuned)
        ForEachTransmitterOnFreq(apRcvrData->fTunedFreq, lambda_0eebc84f352b72872c79d82fd690bcef(apRcvrData, fdistStatic));
    float fLevel = 0.0f;
    // Q14: the static floor is the level's starting value; the cap and the floor are tested one after the other.
    if (!apRcvrData->NoStatic)
    {
        float fSum = fdistStatic + apRcvrData->fFreqStatic;
        if (fSum > 1.0f)
            fLevel = 1.0f;
        else if (fSum >= 0.0f)
            fLevel = fSum;
    }
    apRcvrData->UpdateStaticHandle(fLevel * apRcvrData->fVolume);
    return BSContainer::Continue;
}
}   // namespace ns_RadioManager_lambda_d5b93287_operator_call

// @f4 0x140cc90e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_float_int {
// src: PC_PDB_2019 0x140cc90e0

struct BSTScatterTableDefaultKVStorage {
    template <class K, class V>
    struct Storage {
        K key;
        V value;
    };
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};


template <class K, class V, class StoragePolicy>
struct BSTScatterTableEntry : public StoragePolicy::template Storage<K, V> {
    BSTScatterTableEntry* pNext;
};

template <class K, class V, class StoragePolicy, class HashPolicy, class Allocator, unsigned int T_SIZE>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, StoragePolicy> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor {
        bool operator()(const entry_type&) {
            return true;
        }
    };

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;

    template <class Functor>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor);
};

template <class Traits>
template <class Functor>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, Functor& arFunctor) {
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->key == arKey && arFunctor(*pEntry)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pTerminator) {
                        if (pPrev) {
                            pPrev->pNext = pTerminator;
                        }
                        pEntry->pNext = 0;
                    } else {
                        pEntry->pNext = 0;
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pTerminator);
        }
    }
    return bRemoved;
}

typedef BSTScatterTableTraits<
    float,
    int,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<float>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> >,
    8
> RadioTraits;

template bool BSTScatterTableKernel<RadioTraits>::ConditionalRemoveAt<
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor
>(
    BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>*,
    unsigned int,
    float const&,
    BSTScatterTableKernel<RadioTraits>::AlwaysMatchFunctor&
);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_float_int

// @f4 0x140cc9e10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_57ffba7b {
// RadioManager (RadioManager.cpp): re-tune every enabled receiver that is tuned to a frequency to the best
// transmitter left. Map, entry and iterator layouts follow the matched siblings submitted/0x140cc10d0 and
// lost/0x140cc4c30; the caller (0x140cc10d0) passes the receiver map's storage and a visitor holding the old
// frequency.
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class K, class T> struct RadioMap {
  struct Entry {
    K key;
    T value;
    Entry *next;
  };
  struct Iterator {
    Entry *pCurrent;
    Entry *pEnd;
    bool Ready() const { return pCurrent >= pEnd || pCurrent->next != 0; }
    void Skip() {
      while (!Ready())
        ++pCurrent;
    }
    Iterator() {}
    Iterator &operator++() {
      do
        ++pCurrent;
      while (pCurrent < pEnd && !pCurrent->next);
      return *this;
    }
    bool operator!=(const Iterator &arOther) const { return pCurrent != arOther.pCurrent; }
  };
  struct Storage {
    unsigned int uiPad, uiCapacity, uiFree, uiGood;
    Entry *pSentinel;
    void *pAllocator;
    Entry *pEntries;
    Iterator begin() const {
      Entry *pFirst = pEntries;
      Iterator it;
      it.pCurrent = 0;
      it.pEnd = 0;
      if (pFirst) {
        it.pCurrent = pFirst;
        it.pEnd = pFirst + uiCapacity;
        it.Skip();
      }
      return it;
    }
    Iterator end() const {
      Iterator it;
      if (pEntries) {
        it.pCurrent = pEntries + uiCapacity;
        it.pEnd = it.pCurrent;
      } else {
        it.pCurrent = 0;
        it.pEnd = 0;
      }
      return it;
    }
  };
  void *pPolicy;
  Storage storage;
};

struct TransmitterData;
struct ReceiverData {
  char unk00[0x48];
  float fTunedFreq;
  float fRequestedFreq;
  char unk50[0xc];
  bool bEnabled;
};
struct FrequencyVisitor {
  const float &frequency;
};
// The transmitter lambda's captures, in capture order.
struct BestTransmitterClosure {
  ReceiverData *preceiver;
  float &fbestDiff;
  float &fbestFreq;
};

typedef RadioMap<ObjectRefHandle, ReceiverData *> ReceiverMap;
typedef RadioMap<ObjectRefHandle, TransmitterData *> TransmitterMap;
extern TransmitterMap TransmitterMap_2;
// <lambda_a8e809a9ecab1717c29c694da8329b76>::operator()
extern BSContainer::ForEachResult RadioManager_lambda_a8e809a9_operator_call(const BestTransmitterClosure *self, const ObjectRefHandle &ahTransRef,
                                                TransmitterData *apTransData);
// `anonymous namespace'::ReceiverData::SetTunedFreq
extern void ReceiverData_SetTunedFreq(ReceiverData *self, float afFreq);

// The transmitter map's ForEach with the lambda above, inlined at its one call.
static inline void ForEachTransmitter(const BestTransmitterClosure &arClosure) {
  TransmitterMap::Iterator it = TransmitterMap_2.storage.begin();
  TransmitterMap::Iterator itEnd = TransmitterMap_2.storage.end();
  BSContainer::ForEachResult eresult = BSContainer::kContinue;
  for (; it != itEnd && eresult == BSContainer::kContinue; ++it) {
    ObjectRefHandle htransRef = it.pCurrent->key;
    eresult = RadioManager_lambda_a8e809a9_operator_call(&arClosure, htransRef, it.pCurrent->value);
  }
}

void BSTScatterTableBase_ForEachImpl_lambda_57ffba7b(const ReceiverMap::Storage *apReceivers, const FrequencyVisitor &aFunctor) {
  ReceiverMap::Iterator it = apReceivers->begin();
  ReceiverMap::Iterator itEnd = apReceivers->end();
  for (; it != itEnd; ++it) {
    ReceiverData *preceiver = it.pCurrent->value;
    if (preceiver->bEnabled && preceiver->fTunedFreq == aFunctor.frequency) {
      float fbestFreq = 0.0f;
      float fbestDiff = 3.402823466e+38f;
      BestTransmitterClosure closure = {preceiver, fbestDiff, fbestFreq};
      ForEachTransmitter(closure);
      ReceiverData_SetTunedFreq(preceiver, fbestFreq);
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_57ffba7b

// @f4 0x140ccc440  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct ScatterEntry {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry* next;

    ScatterEntry(const float& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccc440
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const float* aKey, const float* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->keyBits, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_float_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x140ccccf0  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_float {
struct ScatterEntry {
    union {
        float key;
        uint32_t keyBits;
    };
    uint32_t unk04;
    ScatterEntry* next;

    ScatterEntry(const float& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern "C" ScatterEntry* BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy(ScatterTable* table, ScatterEntry* entries);
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    int32_t SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const float* key, const float* unusedVal);
};

// src: PC_PDB_2019 0x140ccccf0
int32_t ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const float* aKey, const float* aValue) {
    int32_t result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_float_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->keyBits, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_float

// @f4 0x140cd1b30  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_float_int {
// src: PC_PDB_2019 0x140cd1b30

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned int aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    float key;                  // +0x00
    int value;                  // +0x04
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(float const& aKey, int& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, float const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(float const& aKey, int& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned int const&>(aKey), 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->value;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_float_int

// @f4 0x140cd2210  game/misc/RadioManager.cpp:311
namespace ns_ReceiverData_GetTunedFreqDist {
extern float real_7f7fffff;

struct ReceiverData
{
    uint8_t unknown000[0x48];
    float fTunedFreq;
    float fCurrFreq;
    float GetTunedFreqDist();
};

float ReceiverData::GetTunedFreqDist()
{
    float value = fTunedFreq;
    if (value == 0.0f)
        return real_7f7fffff;
    return fabsf(fCurrFreq - value);
}
}   // namespace ns_ReceiverData_GetTunedFreqDist

// @f4 0x140cd26d0  game/misc/RadioManager.cpp:262
namespace ns_RangeInfo_LocationChanged {
namespace {

class RangeInfo {
public:
    bool LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                         unsigned int auiTransParent, unsigned int auiRecParent) const;

    NiPoint3 m_kTransLoc;         // +0x00
    NiPoint3 m_kRecLoc;           // +0x0C
    unsigned char pad_18[0x8];    // +0x18
    unsigned int m_uiTransParent; // +0x20
    unsigned int m_uiRecParent;   // +0x24
};

// src: PC_PDB_2019 0x140cd26d0
bool RangeInfo::LocationChanged(const NiPoint3& arTransLoc, const NiPoint3& arRecLoc,
                                unsigned int auiTransParent, unsigned int auiRecParent) const
{
    if (auiTransParent != m_uiTransParent)
        return true;
    if (auiRecParent != m_uiRecParent)
        return true;
    if (arTransLoc.x != m_kTransLoc.x || arTransLoc.y != m_kTransLoc.y || arTransLoc.z != m_kTransLoc.z)
        return true;
    if (arRecLoc.x != m_kRecLoc.x || arRecLoc.y != m_kRecLoc.y || arRecLoc.z != m_kRecLoc.z)
        return true;
    return false;
}

}  // namespace
}   // namespace ns_RangeInfo_LocationChanged
