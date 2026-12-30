// src/f4staging/f4blk_140cc0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <cmath>
#include <math.h>
#include "NiPoint3.h"
#include "BSPointerHandle.h"

// @f4 0x140cc79a0
namespace f4m_140cc79a0 {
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

float FUN_14082fa70();
RangeInfo* FUN_140cc3b60(ReceiverData* receiver, TransmitterHandle* transRef, RADIO_DATA* radioData, TransmitterHandle* sourceRef, void* unused);
void FUN_140cc38c0(ReceiverData* receiver, float freq);

extern const float DAT_142c48d68;       // FLT_MAX in the low dword
extern const unsigned char DAT_142c48f30;  // 0x7fffffff sign mask

// src: PDB 1.10.155  <lambda_5df70e840502a2f2058f94d7a9b24da0>::operator()
// Tests one receiver against a newly registered transmitter: retunes the
// receiver when the new frequency is closer than the tuned one, then keeps
// the scatter-table walk going.
int FUN_140cc79a0(RadioRegisterContext* context, ReceiverData* unused, ReceiverData* receiver)
{
    if (receiver->bEnabled)
    {
        float freqDist = fabsf(receiver->fCurrFreq - *context->fnewTransFreq);
        float fuzzyRange = FUN_14082fa70();
        if (freqDist <= fuzzyRange)
        {
            float tunedFreq = receiver->fTunedFreq;
            float tunedDist;
            if (tunedFreq == 0.0f)
                tunedDist = DAT_142c48d68;
            else
                tunedDist = fabsf(receiver->fCurrFreq - tunedFreq);

            if (freqDist < tunedDist)
            {
                TransmitterHandle sourceRef;
                sourceRef = *context->hsourceTransRef;

                TransmitterHandle transRef;
                transRef = *context->hnewTransRef;

                if (FUN_140cc3b60(receiver, &transRef, context->radioData, &sourceRef, nullptr)->BestInOuterRadius)
                    FUN_140cc38c0(receiver, *context->fnewTransFreq);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140cc79a0

// @f4 0x140cc7b70
namespace f4m_140cc7b70 {
extern "C" void FUN_140cc3a00(void* other);

// src: reasoned name
struct Other
{
    uint8_t m_auGap00[0x48];
    float   m_fField48;  // 0x48
    uint8_t m_auGap4c[0x10];
    uint8_t m_byte5c;    // 0x5c
};

// src: reasoned name
int FUN_140cc7b70(void** a, uint32_t b, Other* other)
{
    if (other->m_byte5c && other->m_fField48 == *(float*)*a)
        FUN_140cc3a00(other);

    return 1;
}
}   // namespace f4m_140cc7b70

// @f4 0x140cc7e40
namespace f4m_140cc7e40 {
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

extern ReceiverData* DAT_145a6be30;   // pPipboyReceiver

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

BSContainer::ForEachResult FUN_140cc7e40(const FrequencyCaptures* self, const ObjectRefHandle& ahTransRef, TransmitterData* apTransData)
{
    if (fabsf(apTransData->fFrequency - *self->pfFrequency) <= 0.01f) {
        TransmitterInfo* pInfo;
        if (DAT_145a6be30->Transmitters.GetAt(ahTransRef, pInfo))
            *self->pbInRange = pInfo->bInRange;
    }
    return *self->pbInRange ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140cc7e40

// @f4 0x140cc7f30
namespace f4m_140cc7f30 {
class TESObjectREFR;
class BGSSoundOutput;
class BSActorPathingMessageQueue;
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

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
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
extern const TransmitterTable DAT_1437895d8;
extern void FUN_140ccab50(const TransmitterTable* table, const lambda_b575ef25277f41d5d3191f2b66e7ca30& filter);

namespace
{
    // src: PC_PDB_2019 0x140ccb130
    template <class TFunctor>
    BSContainer::ForEachResult ForEachTransmitterOnFreq(float afFreq, const TFunctor& arFunctor)
    {
        BSContainer::ForEachResult eres = BSContainer::Continue;
        FUN_140ccab50(&DAT_1437895d8, lambda_b575ef25277f41d5d3191f2b66e7ca30(afFreq, eres, arFunctor));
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
}   // namespace f4m_140cc7f30
