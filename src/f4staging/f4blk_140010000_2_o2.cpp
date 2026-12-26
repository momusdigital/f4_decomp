// src/f4staging/f4blk_140010000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>

// @f4 0x140012000
namespace f4m_140012000 {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int FUN_140012000(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 1) & 0x1);
}
}   // namespace f4m_140012000

// @f4 0x140012010
namespace f4m_140012010 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140012010(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140012010

// @f4 0x140012020
namespace f4m_140012020 {
extern "C" void* DAT_1436cb5d0[];

class TableAccess
{
public:
    void* FUN_140012020(uint32_t index);
};

void* TableAccess::FUN_140012020(uint32_t index)
{
    return DAT_1436cb5d0[(uint64_t)index * 3];
}
}   // namespace f4m_140012020

// @f4 0x140012040
namespace f4m_140012040 {
extern "C" void* DAT_1436cb5d8[];

class TableAccess
{
public:
    void* FUN_140012040(uint32_t index);
};

void* TableAccess::FUN_140012040(uint32_t index)
{
    return DAT_1436cb5d8[(uint64_t)index * 3];
}
}   // namespace f4m_140012040

// @f4 0x140012060
namespace f4m_140012060 {
struct VTable
{
    void* reserved;
    void (*call)(void* self, uint32_t index);
};

struct Entry
{
    VTable* vtable;
};

extern "C" Entry* DAT_1436cb5d8[];

class Dispatcher
{
public:
    void FUN_140012060(uint32_t index);
};

void Dispatcher::FUN_140012060(uint32_t index)
{
    Entry* e = DAT_1436cb5d8[(uint64_t)index * 3];
    e->vtable->call(e, index);
}
}   // namespace f4m_140012060

// @f4 0x140012080
namespace f4m_140012080 {
// src: PC_PDB_2019 0x140012080
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedure>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedure;

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436cb700;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436cb700), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

extern unsigned int DAT_1458cd1d4;
extern uint32_t DAT_1458cea08;
extern ProcedureFactory DAT_1458cd1e0;
void FUN_142b51a10();

template <>
ProcedureFactory& BSTSingletonImplicit<ProcedureFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458cd1d4;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458cd1d4, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458cd1d4;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458cea08 & 1))
    {
        DAT_1458cea08 |= 1;
        new (&DAT_1458cd1e0) ProcedureFactory;
        atexit(FUN_142b51a10);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458cd1d4 = 2;
    }
    return DAT_1458cd1e0;
}
}   // namespace f4m_140012080

// @f4 0x140012160
namespace f4m_140012160 {
extern "C" {
    extern int DAT_1458cd1c0;
    extern void* DAT_1458cd1b8;
    extern char DAT_142b519d0;
    extern char DAT_142c49cc8;
    void FUN_142936bcc(void*);
}

void* FUN_140012160()
{
    int g = DAT_1458cd1c0;
    if ((g & 1) == 0) {
        DAT_1458cd1c0 = g | 1;
        void* atexit_arg = &DAT_142b519d0;
        DAT_1458cd1b8 = &DAT_142c49cc8;
        FUN_142936bcc(atexit_arg);
    }
    return &DAT_1458cd1b8;
}
}   // namespace f4m_140012160

// @f4 0x1400121a0
namespace f4m_1400121a0 {
extern "C" {
    extern int DAT_1458cd1d0;
    extern void* DAT_1458cd1c8;
    extern char DAT_142b519e0;
    extern char DAT_142c49cf0;
    void FUN_142936bcc(void*);
}

void* FUN_1400121a0()
{
    int g = DAT_1458cd1d0;
    if ((g & 1) == 0) {
        DAT_1458cd1d0 = g | 1;
        void* atexit_arg = &DAT_142b519e0;
        DAT_1458cd1c8 = &DAT_142c49cf0;
        FUN_142936bcc(atexit_arg);
    }
    return &DAT_1458cd1c8;
}
}   // namespace f4m_1400121a0

// @f4 0x1400121e0
namespace f4m_1400121e0 {
extern "C" {
    extern int DAT_1458cd1b0;
    extern void* DAT_1458cd1a8;
    extern char DAT_142b519f0;
    extern char DAT_142c49c98;
    void FUN_142936bcc(void*);
}

void* FUN_1400121e0()
{
    int g = DAT_1458cd1b0;
    if ((g & 1) == 0) {
        DAT_1458cd1b0 = g | 1;
        void* atexit_arg = &DAT_142b519f0;
        DAT_1458cd1a8 = &DAT_142c49c98;
        FUN_142936bcc(atexit_arg);
    }
    return &DAT_1458cd1a8;
}
}   // namespace f4m_1400121e0

// @f4 0x1400122b0
namespace f4m_1400122b0 {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float DAT_145ac7a08;

float FUN_1400122b0()
{
    return DAT_145ac7a08;
}
}   // namespace f4m_1400122b0

// @f4 0x1400122d0
namespace f4m_1400122d0 {
class BSFixedString;
extern BSFixedString DAT_1458cd178;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes> {
public:
    virtual const BSFixedString& FUN_1400122d0() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::FUN_1400122d0() const
{
    return DAT_1458cd178;
}
}   // namespace f4m_1400122d0

// @f4 0x1400122e0
namespace f4m_1400122e0 {
struct StaticTypeIdentity;
extern const StaticTypeIdentity DAT_1458cd180;

class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual const void* FUN_1400122e0() const;
};

const void* BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::FUN_1400122e0() const
{
    return &DAT_1458cd180;
}
}   // namespace f4m_1400122e0

// @f4 0x1400122f0
namespace f4m_1400122f0 {
// Global object whose address this accessor hands out.
extern uint8_t DAT_145a02fb0[];

// Returns the address of the global object.
void* FUN_1400122f0()
{
    return DAT_145a02fb0;
}
}   // namespace f4m_1400122f0

// @f4 0x140012300
namespace f4m_140012300 {
// Global object whose address this accessor hands out.
extern uint8_t DAT_145a03020[];

// Returns the address of the global object.
void* FUN_140012300()
{
    return DAT_145a03020;
}
}   // namespace f4m_140012300

// @f4 0x140012310
namespace f4m_140012310 {
// Global object whose address this accessor hands out.
extern uint8_t DAT_1458cd178[];

// Returns the address of the global object.
void* FUN_140012310()
{
    return DAT_1458cd178;
}
}   // namespace f4m_140012310

// @f4 0x140012320
namespace f4m_140012320 {
// Global object whose address this accessor hands out.
extern uint8_t DAT_145a02fb8[];

// Returns the address of the global object.
void* FUN_140012320()
{
    return DAT_145a02fb8;
}
}   // namespace f4m_140012320

// @f4 0x140012330
namespace f4m_140012330 {
extern int DAT_1458cd190;
extern unsigned char DAT_1458cd188[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142b51a20();

void* FUN_140012330()
{
    if ((DAT_1458cd190 & 1) == 0)
    {
        DAT_1458cd190 = DAT_1458cd190 | 1;
        FUN_141b41d40(DAT_1458cd188, "Target");
        FUN_142936bcc(FUN_142b51a20);
    }
    return DAT_1458cd188;
}
}   // namespace f4m_140012330

// @f4 0x1400123d0
namespace f4m_1400123d0 {
class PinnedArrayAllocator;
void FUN_141b11360(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400123d0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400123d0()
{
    FUN_141b11360(allocator);
}
}   // namespace f4m_1400123d0

// @f4 0x1400123e0
namespace f4m_1400123e0 {
void FUN_140012820(uint64_t* next, uint64_t value, uint64_t* count);

bool FUN_1400123e0(uint64_t* object, uint64_t source, uint64_t count)
{
    FUN_140012820(object + 1, source, &count);
    return true;
}
}   // namespace f4m_1400123e0

// @f4 0x140012400
namespace f4m_140012400 {
// src: PC_PDB_2019 0x140012400

class IProcedure;

template <class T>
struct IBSTCreator
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class Entry>
    struct Allocator
    {
    };
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;

    bool SetAt(entry_type* apTable, unsigned int aHashValue, entry_type* apEntry);

    unsigned int m_uiUnk00;       // +0x0000
    unsigned int m_uiCapacity;    // +0x0004
    unsigned int m_uiUnk08;       // +0x0008
    unsigned int m_uiUnk0C;       // +0x000C
    entry_type* m_pSentinel;      // +0x0010
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::entry_type entry_type;

private:
    void Rehash();

public:
    entry_type m_pInlineTable[256];  // +0x0018
    entry_type* m_pTable;            // +0x1818
};

typedef BSTStaticHashMapBase<BSFixedString, const IBSTCreator<IProcedure>*, 256,
                             BSTScatterTableDefaultHashPolicy>
    ProcedureStorage;

typedef ProcedureStorage::Allocator<BSTScatterTableEntry<BSFixedString, const IBSTCreator<IProcedure>*,
                                                         BSTScatterTableDefaultKVStorage> >
    ProcedureAllocator;

typedef BSTScatterTableTraits<BSFixedString, const IBSTCreator<IProcedure>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, ProcedureAllocator, 256>
    ProcedureTraits;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldCapacity = m_uiCapacity;
    entry_type* pOldTable = m_pTable;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 256;
    entry_type* pNewTable = m_pInlineTable;
    m_uiCapacity = newCapacity;
    m_uiUnk08 = newCapacity;
    m_pTable = pNewTable;
    m_uiUnk0C = newCapacity;

    if (pNewTable != nullptr)
    {
        entry_type* pEntry = pNewTable;
        while (newCapacity--)
            (pEntry++)->next = nullptr;
    }

    if (pOldTable != nullptr && oldCapacity != 0)
    {
        do
        {
            --oldCapacity;
            if (pOldTable->next != nullptr)
            {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, (unsigned __int64)pOldTable->key.pData, 0);
                this->SetAt(m_pTable, hash, pOldTable);
            }
            ++pOldTable;
        } while (oldCapacity != 0);
    }
}

template void BSTScatterTableBase<ProcedureTraits>::Rehash();
}   // namespace f4m_140012400

// @f4 0x1400124f0
namespace f4m_1400124f0 {
extern "C" {
extern char FUN_1436cb704;
extern uint8_t FUN_1438cc980[];
extern uint32_t FUN_1438cce00;
bool __fastcall FUN_1401d6ad0(void* entry, void* data);
void __fastcall FUN_1401d6a50(void* data);
void __fastcall FUN_141b6d030(void* entry);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
void __fastcall FUN_140011ed0(void* queue, void* entry);
}

namespace BSResource {

struct VolInt_1400124f0 {
    volatile long v;
    explicit VolInt_1400124f0(long x) : v(x) {}
};

struct Entry_1400124f0 {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt_1400124f0 uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue_1400124f0 {
    uint8_t pad00[0x18];
};

struct EntryDBBase_1400124f0 {
    uint8_t pad00[0x80];
    VolInt_1400124f0 kLock;
    uint32_t pad84;
    Entry_1400124f0** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue_1400124f0 aQueues[0x2];

    void ReleaseEntry(Entry_1400124f0* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400124f0
void EntryDBBase_1400124f0::ReleaseEntry(Entry_1400124f0* apEntry, uint32_t auiSlot) {
    VolInt_1400124f0 desired((long)0x80000000);
    VolInt_1400124f0 expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (FUN_1401d6ad0(apEntry, apEntry->kData)) {
            VolInt_1400124f0 des2((long)0x70000000);
            VolInt_1400124f0 exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry_1400124f0** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry_1400124f0* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry_1400124f0*>(&FUN_1436cb704);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt_1400124f0 zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        FUN_1401d6a50(apEntry->kData);
        if (apEntry) {
            FUN_141b6d030(apEntry);
            if (FUN_1438cce00 != 2) {
                FUN_141b0f450(FUN_1438cc980, &FUN_1438cce00);
            }
            FUN_141b0f2e0(FUN_1438cc980, apEntry, false);
        }
    } else {
        FUN_140011ed0(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace f4m_1400124f0

// @f4 0x1400126a0
namespace f4m_1400126a0 {
// Does nothing (an empty override or callback).
void FUN_1400126a0()
{
}
}   // namespace f4m_1400126a0

// @f4 0x1400126b0
namespace f4m_1400126b0 {
// Does nothing (an empty override or callback).
void FUN_1400126b0()
{
}
}   // namespace f4m_1400126b0

// @f4 0x1400126c0
namespace f4m_1400126c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140012820(void*);

void FUN_1400126c0(Object* apArg1)
{
    FUN_140012820(&apArg1->m8);
}
}   // namespace f4m_1400126c0

// @f4 0x1400126d0
namespace f4m_1400126d0 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool FUN_1400126d0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* FUN_140011ca0(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1400126d0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140011ca0(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1400126d0

// @f4 0x140012820
namespace f4m_140012820 {
class Table_140012820
{
public:
    void FUN_140012820(void** const* key, void* value);
    bool FUN_140010200(void* buckets, uint32_t hash, void** const* key, void* value, bool* existed);
    void FUN_140012400();

    char pad00[0x1818];
    void* buckets;              // 0x1818
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);

void Table_140012820::FUN_140012820(void** const* key, void* value)
{
    bool existed;
    uint32_t hashValue;
    FUN_141b10830(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    while (!FUN_140010200(buckets, hash, key, value, &existed))
        FUN_140012400();
}
}   // namespace f4m_140012820

// @f4 0x140012920
namespace f4m_140012920 {
void FUN_140012920(void* procedure, bool enabled)
{
    char* record = static_cast<char*>(procedure);
    uint32_t& flags = *reinterpret_cast<uint32_t*>(record + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1u;
}
}   // namespace f4m_140012920

// @f4 0x140012930
namespace f4m_140012930 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_140012930(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_140012930

// @f4 0x140012940
namespace f4m_140012940 {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void FUN_140012940(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace f4m_140012940

// @f4 0x140012950
namespace f4m_140012950 {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void FUN_140012950(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace f4m_140012950

// @f4 0x140012960
namespace f4m_140012960 {
__m128 FUN_140012960(const __m128* left, const __m128* right)
{
    return _mm_sub_ps(*left, *right);
}
}   // namespace f4m_140012960

// @f4 0x140012980
namespace f4m_140012980 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_140012980(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140012980

// @f4 0x1400129a0
namespace f4m_1400129a0 {
extern "C" void FUN_141b45660();

struct Node
{
    void* first;
};

struct Holder
{
    Node* m_node;
    void** m_slot;

    bool FUN_1400129a0(Node* other);
};

bool Holder::FUN_1400129a0(Node* other)
{
    void* f = reinterpret_cast<void*>(FUN_141b45660);
    void* a = m_node->first == nullptr ? nullptr : f;
    void* b = other->first == nullptr ? nullptr : f;
    if (b == a)
        *m_slot = other;
    return *m_slot == nullptr;
}
}   // namespace f4m_1400129a0

// @f4 0x1400129e0
namespace f4m_1400129e0 {
// Four-byte value wrapper.
struct Value32 {
    uint32_t value;

    Value32& FUN_1400129e0(const Value32& other);
};

// Copies the value from another wrapper and returns this one.
Value32& Value32::FUN_1400129e0(const Value32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1400129e0

// @f4 0x1400129f0
namespace f4m_1400129f0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1400129f0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1400129f0

// @f4 0x140012a40
namespace f4m_140012a40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140012a40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140012a40

// @f4 0x140012a90
namespace f4m_140012a90 {
// FUN_140012a90: virtual function slot 17 of BGSProcedurePlayIdle; answers with a constant.

int FUN_140012a90()
{
    return 1;
}
}   // namespace f4m_140012a90

// @f4 0x140012aa0
namespace f4m_140012aa0 {
// Does nothing (an empty override or callback).
void FUN_140012aa0()
{
}
}   // namespace f4m_140012aa0

// @f4 0x140012ab0
namespace f4m_140012ab0 {
// Does nothing (an empty override or callback).
void FUN_140012ab0()
{
}
}   // namespace f4m_140012ab0

// @f4 0x140012ac0
namespace f4m_140012ac0 {
struct Entry {
    char pad[0x300];
    void* f300;
};

struct Out {
    char pad[0x10];
    uint32_t f10;
};

void* FUN_140411410(void*, void*);
uint32_t FUN_140db8920(Entry*);
void FUN_140012c70(void*, void*);

void FUN_140012ac0(void* a0, void** a1)
{
    void* p0 = a1[0];
    Out* o = (Out*)a1[1];
    Entry* e = *(Entry**)p0;
    char tmp[8];
    void* r = FUN_140411410(e, tmp);
    o->f10 = *(uint32_t*)r;
    if (e->f300 && FUN_140db8920(e) <= 1)
        FUN_140012c70(a0, a1);
}
}   // namespace f4m_140012ac0

// @f4 0x140012b40
namespace f4m_140012b40 {
class BGSProcedurePlayIdle; // src: RTTI
class IProcedure;           // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* FUN_141b41d40( BSFixedString* outStr, const char* text );
extern "C" void           FUN_141b41fc0( BSFixedString* dst, const BSFixedString* src );
extern "C" void           FUN_141b41e60( BSFixedString* str );
extern "C" void           FUN_141b10830( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           FUN_140010200(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void FUN_140012400( ProcedureFactoryTable* table );
extern "C" int  FUN_142936bcc( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    FUN_141b41fc0( this, FUN_141b41d40( &temp, text ) );
    FUN_141b41e60( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>     ProcedurePlayIdleCreator;

extern "C" ProcedureFactoryManager* FUN_140012080();

extern "C" BSFixedString DAT_1458cea60;
extern "C" uint64_t      DAT_1458cea70;
extern "C" uint32_t      DAT_1458cea78;
extern "C" void          DAT_142b51bb0();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedurePlayIdleFactory() // src: RTTI
{
    DAT_1458cea60.Assign( "PlayIdle" );

    if ( ( DAT_1458cea78 & 1 ) == 0 )
    {
        DAT_1458cea78 |= 1;
        void* self = new ( &DAT_1458cea70 )
            AutoRegisterFactory<ProcedurePlayIdleCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &FUN_140012080()->table;
        uint32_t               crc;
        FUN_141b10830( &crc, DAT_1458cea60.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !FUN_140010200( table, table->entries, hash, &DAT_1458cea60, &self, &existing ) )
        {
            FUN_140012400( table );
        }
        new ( &DAT_1458cea70 ) AutoRegisterCreator<BGSProcedurePlayIdle, ProcedureFactoryManager>();
        FUN_142936bcc( &DAT_142b51bb0 );
    }
}
}   // namespace f4m_140012b40
