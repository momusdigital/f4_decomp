#include "f4_common.h"
#include <intrin.h>

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
class BSTAtomicValue
{
public:
    T CAS(T aNewValue, T aCompareValue)
    {
        return _InterlockedCompareExchange((long*)&Value, aNewValue, aCompareValue);
    }
    void AtomicSet(T aValue) { _InterlockedExchange((long*)&Value, aValue); }

    T Value;
};

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000)
        {
            ++uiCounter;
            ::Sleep(0);
        }
        else
        {
            ::Sleep(1);
        }
    }

    unsigned int uiCounter;
};

extern unsigned char BSResource_REntryCache_deadbeef_BSAnimationDBData[4];

namespace BGSCombinedCellGeometryDB
{
    struct DBTraits;
    struct Data;
}

namespace BSResource
{
    enum ResourceState
    {
        RS_NON_EXISTENT = 0,
        RS_SEARCHING = 0x10000000,
        RS_LOADING = 0x20000000,
        RS_AVAILABLE = 0x30000000,
        RS_RELEASING = 0x40000000,
        RS_FAILED = 0x50000000,
        RS_NOT_SEEN = 0x60000000,
        RS_DESTROYING = 0x70000000,
        RS_MASK = 0x70000000
    };

    enum EntryCacheTryReleaseResult
    {
        ECTRR_SUCCESS = 0,
        ECTRR_NO_LOCK = 1,
        ECTRR_NO_RELEASE = 2,
        ECTRR_NOT_FOUND = 3
    };

    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
        unsigned int CASCtrl(unsigned int auiNewValue, unsigned int auiCompareValue)
        {
            return Ctrl.CAS(auiNewValue, auiCompareValue);
        }
        const ID& QNameID() const { return NameID; }

        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
        uint8_t unknown010[0x8];
    };

    template <class T, class Args>
    class Entry : public EntryBase
    {
    public:
        const T& QData() const { return Data; }

        Entry* pNext;
        T Data;
        unsigned int UserFlags;
    };

    struct DAP;

    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class Args, class Policy, unsigned int Count>
    struct EntryCacheTraits;

    template <class Traits>
    class REntryCache;

    typedef Entry<BGSCombinedCellGeometryDB::Data*,
                  EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>
        CombinedCellDataEntry;

    typedef EntryCacheTraits<BGSCombinedCellGeometryDB::Data*,
                             EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits, EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs,
                             DAP, 64>
        CombinedCellDataCacheTraits;

    template <>
    class REntryCache<CombinedCellDataCacheTraits>
    {
    public:
        static const unsigned int WRITE_MARK = 0x80000000;

        template <class IsReleasable>
        EntryCacheTryReleaseResult TryRelease(CombinedCellDataEntry* apEntry, IsReleasable& arIsReleasable, bool abWaitLock);

    private:
        static CombinedCellDataEntry* QTombstone()
        {
            return reinterpret_cast<CombinedCellDataEntry*>(BSResource_REntryCache_deadbeef_BSAnimationDBData);
        }
        void ReleaseWriteCtrl()
        {
            _mm_mfence();
            Ctrl.AtomicSet(0);
        }

        BSTAtomicValue<volatile unsigned int> Ctrl;
        CombinedCellDataEntry** ppTable;
        unsigned int TableSize;
        unsigned int TombstoneCount;
        unsigned int Active;
        unsigned int MaxActive;
        unsigned int Misses;
        uint8_t unknown024[0x5C];
    };

    typedef REntryCache<CombinedCellDataCacheTraits> CombinedCellDataCache;

    typedef bool CombinedCellDataIsReleasable(const ID& arID, BGSCombinedCellGeometryDB::Data* arData);
}

namespace BSResource
{
    template <>
    EntryCacheTryReleaseResult CombinedCellDataCache::TryRelease<CombinedCellDataIsReleasable>(CombinedCellDataEntry* apEntry,
                                                                                CombinedCellDataIsReleasable& arIsReleasable,
                                                                                bool abWaitLock)
    {
        EntryCacheTryReleaseResult result = ECTRR_NO_LOCK;
        BSSafeSleep sleeper;
        bool retry = abWaitLock;
        do
        {
            if (Ctrl.CAS(WRITE_MARK, 0) == 0)
            {
                _mm_mfence();
                result = ECTRR_NO_RELEASE;
                if (arIsReleasable(apEntry->QNameID(), apEntry->QData()) && apEntry->CASCtrl(RS_DESTROYING, RS_RELEASING) == RS_RELEASING)
                {
                unsigned int count = TableSize;
                unsigned int mask = TableSize - 1;
                unsigned int index = apEntry->QNameID().uiFile & mask;
                result = ECTRR_NOT_FOUND;
                do
                {
                    CombinedCellDataEntry* pEntry = ppTable[index];
                    if (pEntry == apEntry)
                    {
                        ppTable[index] = QTombstone();
                        ++TombstoneCount;
                        --Active;
                        result = ECTRR_SUCCESS;
                        break;
                    }
                    if (!pEntry)
                        count = 1;
                    else
                        index = (index * 5 + 1) & mask;
                } while (--count != 0);
                }
                ReleaseWriteCtrl();
                retry = false;
            }
            else if (retry)
            {
                sleeper.Sleep();
            }
        } while (retry);
        return result;
    }
}
