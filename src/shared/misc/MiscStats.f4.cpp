// Functions of shared/misc/MiscStats in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"

// @f4 0x1401e1130  shared/misc/MiscStats.cpp:70
namespace ns_MiscStatManager_KillSDM {
// src: PC_PDB_2019 0x1401e1130

// The memory context of the current thread; scopes set it while they run.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for the lifetime of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};


namespace MiscStatManager {
    // One tracked statistic: two interned strings followed by its value data.
    struct MiscStat {
        BSFixedString kName;
        BSFixedString kCategory;
        uint64_t uiUnknown10;
        uint64_t uiUnknown18;
    };

    void KillSDM();
}

extern bool bMiscStatsInitialized;  // bMiscStatsInitialized
extern BSTArray<MiscStatManager::MiscStat, BSTArrayHeapAllocator> MiscStatsA;  // MiscStatsA

// Destroys every statistic and frees the array (in memory context 0x57), then marks the stats uninitialized.
void MiscStatManager::KillSDM() {
    {
        ScopedMemoryContext kContext(0x57);
        if (MiscStatsA.data) {
            const uint32_t uiCount = MiscStatsA.size;
            if (uiCount) {
                MiscStat* pStat = static_cast<MiscStat*>(MiscStatsA.data);
                for (uint64_t i = uiCount; i != 0; --i) {
                    pStat->~MiscStat();
                    ++pStat;
                }
            }
            MiscStatsA.Deallocate();
            MiscStatsA.size = 0;
        }
    }
    bMiscStatsInitialized = false;
}
}   // namespace ns_MiscStatManager_KillSDM

// @f4 0x1401e1660  shared/misc/MiscStats.cpp:34
namespace ns_AddStatPriv {
// The allocation context of this thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's allocation context for its scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A pooled string.  src: PC_PDB_2019 BSFixedString
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& other);

    bool operator==(const BSFixedString& other) const { return pData == other.pData; }

    const char* pData;
};

// One statistic.  src: PC_PDB_2019 `anonymous-namespace'::MiscStat
struct MiscStat {
    BSFixedString strID;
    BSFixedString strDisplayName;
    int iValue;
    uint32_t eType;
    bool bShowIfZero;
};

// A BSTArray of statistics on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MiscStat& operator[](uint32_t index) { return static_cast<MiscStat*>(data)[index]; }

    void Add(const MiscStat& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(MiscStat));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (static_cast<MiscStat*>(data) + index) MiscStat(item);
        }
    }
};

// The statistics.  src: PC_PDB_2019 (MiscStats.cpp)
extern Unknown_Array MiscStatsA;

static const uint32_t kUnknown_StatContext = 0x57;

// Adds a statistic unless one with the same ID exists, whose value is then set when asked.  True when it existed.
// src: PC_PDB_2019 0x1401e1660
bool AddStatPriv(uint32_t aeType, const BSFixedString& astrID, const char* apDisplayName, int aiValue, bool abShowIfZero, bool abSetIfPresent)
{
    bool notFound = true;
    for (uint32_t i = 0; i < MiscStatsA.size && notFound; ++i) {
        if (MiscStatsA[i].strID == astrID) {
            notFound = false;
            if (abSetIfPresent) {
                MiscStatsA[i].iValue = aiValue;
            }
        }
    }
    if (notFound) {
        Unknown_ContextScope scope(kUnknown_StatContext);
        MiscStat tobeAdded;
        tobeAdded.eType = aeType;
        tobeAdded.iValue = aiValue;
        tobeAdded.strDisplayName = apDisplayName;
        tobeAdded.strID = astrID;
        tobeAdded.bShowIfZero = abShowIfZero;
        MiscStatsA.Add(tobeAdded);
    }
    return !notFound;
}
}   // namespace ns_AddStatPriv
