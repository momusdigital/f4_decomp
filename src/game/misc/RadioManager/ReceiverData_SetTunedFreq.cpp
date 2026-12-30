#include "f4_common.h"
#include "BSPointerHandle.h"
#include <math.h>
#include "TESObjectREFR.h"


// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

namespace
{
    struct RangeInfo;
    struct TransmitterData;
    struct ReceiverData;
}

// A radio transmitter's reference, as the scatter tables key it
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RadioHandle;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key and Value)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: storage base and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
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
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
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

// src: PDB 1.10.155 (class template BSTScatterTableKernel: uiSize, uiFree, uiLastFree, pTerminator)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType Entry;

protected:
    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0c
    Entry* pTerminator;       // 10
    void* unk18;              // 18
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: pTable, ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : public BSTScatterTableKernel<TTraits>
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename BSTScatterTableKernel<TTraits>::Entry Entry;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const;

protected:
    Entry* pTable;  // 20
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int Count>
class BSTScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, Count> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable
    : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                             BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the table as a base, ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, public TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ForEach(const TFunctor& aFunctor) const
    {
        this->ForEachImpl(aFunctor);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

namespace BGSAudio
{
    // src: PC_PDB_2019 0x14082fa70
    float QDefaultSpeedOfSound();
}

namespace
{
    // src: PDB 1.10.155 (class BSSoundHandle: members)
    class BSSoundHandle
    {
    public:
        unsigned int iSoundID;  // 00
        bool bAssumeSuccess;    // 04
        unsigned char eState;   // 05
    };

    class BGSSoundOutput;

    // src: PDB 1.10.155 (struct ReceiverData: members and SetTunedFreq)
    struct ReceiverData
    {
        void SetTunedFreq(float afFreq);

        BSTHashMap<RadioHandle, RangeInfo*, BSTDefaultScatterTable> RangeMap;  // 00
        BSSoundHandle hStatic;                                                  // 30
        RadioHandle hRcvrRef;                                                   // 38
        const BGSSoundOutput* pOutputModel;                                     // 40
        float fTunedFreq;                                                       // 48
        float fCurrFreq;                                                        // 4c
        float fVolume;                                                          // 50
        float fLastTotalStatic;                                                 // 54
        float fFreqStatic;                                                      // 58
        bool bEnabled;                                                          // 5c
        bool NoStatic;                                                          // 5d
    };

    // src: PC_PDB_2019 0x140cc4b40
    void StopHandlesForReceiver(ReceiverData& arRcvrData, bool abStaticToo);

    // src: PC_PDB_2019 0x140cc4f00
    bool SyncToTransmitter(ReceiverData& arRcvrData, TransmitterData& arTransData);

    typedef BSTScatterTableTraits<RadioHandle, TransmitterData*, BSTScatterTableDefaultKVStorage,
                                  BSTScatterTableDefaultHashPolicy<RadioHandle>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<RadioHandle, TransmitterData*,
                                                                                 BSTScatterTableDefaultKVStorage> >, 8>
        TransmitterTableTraits;
    typedef BSTHashMap<RadioHandle, TransmitterData*, BSTDefaultScatterTable> TransmitterMap;

    // src: PC_PDB_2019 0x140cca530
    // BSTScatterTableBase<TransmitterTableTraits>::ForEachImpl(const TFunctor&) const, the body of ForEach: the
    // functor's call operator cannot be named here, so the call goes to its address.
    extern "C" void BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(const BSTScatterTableBase<TransmitterTableTraits>& aTable, const void* aFunctor);

    // TransmitterMap: every radio transmitter, keyed by its reference's handle
    extern TransmitterMap TransmitterMap_2;

    // src: PDB 1.10.155
    inline float CalcFreqStaticPct(float afFreqDist, float afMaxFreqDist)
    {
        static const float kMinFreqDist = 0.0f;

        float fPct = 1.0f;
        if (afFreqDist < afMaxFreqDist && afMaxFreqDist > kMinFreqDist)
            fPct = afFreqDist / afMaxFreqDist;
        return fPct;
    }

    // src: PC_PDB_2019 0x140cc5540
    inline bool TrySyncPlayback(ReceiverData& arNewRcvr)
    {
        bool bsynced = false;
        auto fnSync = [&](RadioHandle aTransmitter, TransmitterData* apTransData) -> BSContainer::ForEachResult
        {
            if (SyncToTransmitter(arNewRcvr, *apTransData))
            {
                bsynced = true;
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        };
        BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(TransmitterMap_2, &fnSync);
        return bsynced;
    }

    // src: PC_PDB_2019 0x140cc38c0
    void ReceiverData::SetTunedFreq(float afFreq)
    {
        if (afFreq == fTunedFreq)
            return;
        StopHandlesForReceiver(*this, false);
        fTunedFreq = afFreq;
        if (afFreq == 0.0f)
        {
            fFreqStatic = 1.0f;
            return;
        }
        fFreqStatic = CalcFreqStaticPct(fabsf(fCurrFreq - afFreq), BGSAudio::QDefaultSpeedOfSound());
        TrySyncPlayback(*this);
    }
}
