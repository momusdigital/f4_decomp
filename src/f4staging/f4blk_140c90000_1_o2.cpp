// src/f4staging/f4blk_140c90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140c91140
namespace f4m_140c91140 {
extern "C" void FUN_14000ab60(void* self, void** out);
extern "C" void FUN_140412cb0(void* self, uint8_t a, uint32_t b);

struct Cls_140c91140 {
    uint8_t* unk00;
};

struct RefCounted_140c91140 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140c91140(Cls_140c91140* self, void* a)
{
    void* result = nullptr;
    FUN_14000ab60(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        uint8_t* rax = self->unk00;
        FUN_140412cb0(ptr, *rax, 0);
        RefCounted_140c91140* rc = reinterpret_cast<RefCounted_140c91140*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140c91140

// @f4 0x140c911c0
namespace f4m_140c911c0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

struct Member10_140c911c0
{
    uint64_t unk00;
};
void FUN_140c2c9e0(Member10_140c911c0* a_member);

// Operation applied to each item of the member's walk.
struct Operation_140c911c0
{
    bool unk00;
};

// Visitor handed to the member's walk; it refers to the operation to apply.
struct Visitor_140c911c0
{
    Visitor_140c911c0(const Operation_140c911c0& a_operation) : operation(&a_operation) {}

    const Operation_140c911c0* operation;
};
void FUN_140c94430(Member10_140c911c0* a_member, const Visitor_140c911c0& a_visitor);

struct RefCountedData_140c911c0
{
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
    Member10_140c911c0 unk10;
};

// Reference-counted pointer to the stored data.
struct DataPtr_140c911c0
{
    RefCountedData_140c911c0* ptr;

    ~DataPtr_140c911c0()
    {
        RefCountedData_140c911c0* data = ptr;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            FUN_140c2c9e0(&data->unk10);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(data, false);
        }
    }
};

// One slot of the hash table: key, value and the chain link (null when the slot is empty).
struct Entry_140c911c0
{
    uint64_t key;
    DataPtr_140c911c0 value;
    Entry_140c911c0* next;
};

struct Table_140c911c0
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry_140c911c0* sentinel;
    uint64_t unk20;
    Entry_140c911c0* entries;
};

extern BSSpinLock DAT_145a6b3b8;
extern Table_140c911c0 DAT_143787fb0;

// Empties the table under its lock, releasing every stored value.
void FUN_140c911c0()
{
    DAT_145a6b3b8.Lock();
    Entry_140c911c0* entry = DAT_143787fb0.entries;
    if (entry) {
        uint32_t i = DAT_143787fb0.capacity;
        while (i) {
            --i;
            if (entry->next) {
                FUN_140c94430(&entry->value.ptr->unk10, Visitor_140c911c0(Operation_140c911c0()));
                DataPtr_140c911c0 value;
                value.ptr = entry->value.ptr;
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        DAT_143787fb0.capacity = 0;
    }
    DAT_143787fb0.freeCount = DAT_143787fb0.capacity;
    DAT_143787fb0.lastFree = DAT_143787fb0.capacity;
    DAT_145a6b3b8.Unlock();
}
}   // namespace f4m_140c911c0

// @f4 0x140c912f0
namespace f4m_140c912f0 {
struct Target
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Flag
{
    uint8_t unknown000;
};

void FUN_140c94430(void* object, Flag** flagPtr);

uint32_t FUN_140c912f0(void* context, void* source, Target* const& target)
{
    Flag flag = {};
    Flag* flagPtr = &flag;
    FUN_140c94430(&target->unknown010, &flagPtr);
    return 1;
}
}   // namespace f4m_140c912f0

// @f4 0x140c91330
namespace f4m_140c91330 {
struct Argument
{
    uint8_t unknown000;
    uint8_t unknown001[7];
};

struct Target
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

struct Holder
{
    Target* value;
};

void FUN_140c94430(void* object, Argument** context);

int FUN_140c91330(Argument argument, Holder* holder)
{
    Argument* context;
    memset(&argument.unknown000, 0, 1);
    context = &argument;
    FUN_140c94430(&holder->value->unknown010, &context);
    return 1;
}
}   // namespace f4m_140c91330

// @f4 0x140c91380
namespace f4m_140c91380 {
void* FUN_14000ab60(void* handle, void** out);
void FUN_140412cb0(void* ref, int edx, bool flag);

// Refcounted game object: the count lives 8 bytes past a sub-object whose first word is a vtable.
struct MarkerObject {
    char pad[0x20];
    void** vtbl;
    long refs;
};

// src: PC_PDB_2019 0x140c91380
int FUN_140c91380(void* self, void* aMarkerRef) {
    void* out = 0;
    FUN_14000ab60(aMarkerRef, &out);
    MarkerObject* m = (MarkerObject*)out;
    if (m) {
        FUN_140412cb0(m, 0, true);
        void** sub = (void**)&m->vtbl;
        if (((_InterlockedExchangeAdd((long*)(sub + 1), -1) - 1) & 0x3ff) == 0) {
            typedef void (*VFn)(void*);
            ((VFn*)(*sub))[1](sub);
        }
    }
    return 1;
}
}   // namespace f4m_140c91380

// @f4 0x140c913e0
namespace f4m_140c913e0 {
extern "C" void FUN_14000ab60(void* a, void* b);
extern "C" void FUN_140412cb0(void* self, int a, bool b);

struct Cls_140c913e0 {
    uint32_t unk00;
};

struct RefCounted_140c913e0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int FUN_140c913e0(Cls_140c913e0* self)
{
    uint32_t val = self->unk00;
    void* result = nullptr;
    FUN_14000ab60(&val, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        FUN_140412cb0(ptr, 0, true);
        RefCounted_140c913e0* rc = reinterpret_cast<RefCounted_140c913e0*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long v = old - 1;
        if ((v & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace f4m_140c913e0

// @f4 0x140c91460
namespace f4m_140c91460 {
// TESAudio TransitionActiveSnapshot (0x140c91460): starts a timed transition to a new sound category snapshot
// (or to the default one): clears the instanced ducking INIs and applies the snapshot to each sound category.
class TESForm;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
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

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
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
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


class Setting;
namespace TESAudio
{
    namespace DuckingMgmt
    {
        class InstancedIni;
    }
}

class BGSSoundCategorySnapshot;

namespace BGSAudio
{
    BGSSoundCategorySnapshot* QDefaultCategorySnapshot();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

// src: PC_PDB_2019 (TESDataHandler, reduced: the sound category form array)
class TESDataHandler
{
public:
    char cPad000[0xcf8];
    BSTArray<TESForm*> SoundCategoryA;   // cf8
};

extern TESDataHandler* DAT_1458cf080;   // TESDataHandler::pinstanceS

// The instanced ducking INIs, per setting.
extern BSTHashMap<const Setting*, TESAudio::DuckingMgmt::InstancedIni*, BSTDefaultScatterTable> DAT_143788010;

// The active snapshot transition.
extern const BGSSoundCategorySnapshot* DAT_145a6b080;   // the new snapshot
extern unsigned __int64 DAT_145a6b088;                  // the start time
extern unsigned __int64 DAT_145a6b090;                  // the end time

// The lambda of TransitionActiveSnapshot: applies the snapshot to one sound category.
class lambda_b8533e123c19b201f44378bca55b9501
{
public:
    lambda_b8533e123c19b201f44378bca55b9501(const BGSSoundCategorySnapshot*& arpSnap, float& arfMSecs) : rpsnapForCalcs(arpSnap), rftransitionMSecs(arfMSecs) {}
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    const BGSSoundCategorySnapshot*& rpsnapForCalcs;
    float& rftransitionMSecs;
};

namespace TESAudio
{
namespace
{

void TransitionActiveSnapshot(const BGSSoundCategorySnapshot* apNewSnap, float afTransitionSecs);

}
}

void* FUN_140c91460_ref = (void*)&TESAudio::TransitionActiveSnapshot;

namespace TESAudio
{
namespace
{

// src: PC_PDB_2019 0x140c91460
void TransitionActiveSnapshot(const BGSSoundCategorySnapshot* apNewSnap, float afTransitionSecs)
{
    const unsigned __int64 uiStart = GetTickCount64();
    float ftransitionMSecs = afTransitionSecs * 1000.0f;
    const unsigned __int64 uiDuration = (unsigned __int64)ftransitionMSecs;
    const BGSSoundCategorySnapshot* psnapForCalcs = apNewSnap ? apNewSnap : BGSAudio::QDefaultCategorySnapshot();
    DAT_143788010.Clear();
    lambda_b8533e123c19b201f44378bca55b9501 kFunc(psnapForCalcs, ftransitionMSecs);
    DAT_1458cf080->SoundCategoryA.ForEach(kFunc);
    DAT_145a6b088 = uiStart;
    DAT_145a6b080 = apNewSnap;
    DAT_145a6b090 = uiStart + uiDuration;
}

}
}
}   // namespace f4m_140c91460

// @f4 0x140c91730
namespace f4m_140c91730 {
struct ByteBuffer {
    char pad0[8];
    char* data;
    unsigned int capacity;
    unsigned int used;
};
struct Writer { ByteBuffer* buf; };
struct WriterRef { Writer* w; };
struct FloatField {
    void* key;
    float value;
};

void FUN_140d09aa0(ByteBuffer* a, void* b, int c);
void FUN_140d0a110(ByteBuffer* b, unsigned int n);

int FUN_140c91730(WriterRef* ctx, FloatField* src)
{
    WriterRef* c = ctx;
    FloatField* f = src;
    FUN_140d09aa0(c->w->buf, f->key, 0);
    ByteBuffer* buf = c->w->buf;
    float value = f->value;
    unsigned int newUsed = buf->used + 4;
    if (newUsed > buf->capacity)
        FUN_140d0a110(buf, newUsed);
    *(float*)(buf->data + buf->used) = value;
    buf->used = newUsed;
    return 1;
}
}   // namespace f4m_140c91730

// @f4 0x140c91830
namespace f4m_140c91830 {
// src: RTTI
struct Other;

struct Thing
{
    char unknown00[0xB0];
    Other* m_pOther;
    unsigned int m_flags;
};

bool FUN_1402c21f0(Other* other);

// Flag 5 of the partner object, or of our own flags when there is no partner.
static bool HasFlag5(Thing* self, Other* other)
{
    if (other)
        return FUN_1402c21f0(other);
    return (self->m_flags >> 5) & 1;
}

bool FUN_140c91830(Thing* self)
{
    if (!self)
        goto fail;

    {
        Other* other = self->m_pOther;
        if (HasFlag5(self, other))
            goto pass;

        // Bit 11 of our flags, inverted when flag 5 is set.
        unsigned int bit = HasFlag5(self, other) ? ((unsigned char)(~(unsigned char)(self->m_flags >> 11)) & 1) : ((unsigned char)(self->m_flags >> 11) & 1);
        if ((unsigned char)bit == 0)
            goto fail;
    }

pass:
    return true;

fail:
    return false;
}
}   // namespace f4m_140c91830

// @f4 0x140c91920
namespace f4m_140c91920 {
// The tested object: a flags byte and a form-type word.
// src: reasoned name
struct TypedObject {
    uint8_t pad00[0x30];
    uint8_t flags30;  // 0x30
    uint8_t pad31;    // 0x31
    uint16_t type32;  // 0x32
};

// Tells whether the object is usable: it has no flags, no type word and one of
// the accepted form types.
// src: reasoned name
bool TypedObject_IsUsable(TypedObject* self)
{
    bool excluded;
    if (self == NULL) {
        excluded = false;
    } else if ((self->flags30 & 6) == 2) {
        excluded = false;
    } else {
        int32_t type = self->type32;
        if ((uint32_t)(type - 0x19) <= 0x14) {
            excluded = false;
        } else {
            excluded = true;
            if (type >= 0x69 && (type <= 0x6b || (uint32_t)(type - 0x6e) <= 2))
                excluded = false;
        }
    }
    return !excluded;
}
}   // namespace f4m_140c91920

// @f4 0x140c91960
namespace f4m_140c91960 {
struct ValueHolder
{
    uint8_t unknown000[8];
    float value;
};

uint16_t FUN_141aedee0(float value);

extern uint16_t DAT_145a6b064;

void FUN_140c91960(ValueHolder* object)
{
    DAT_145a6b064 = FUN_141aedee0(object->value);
}
}   // namespace f4m_140c91960

// @f4 0x140c91980
namespace f4m_140c91980 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern unsigned int DAT_1437880d8;
extern unsigned int DAT_143788120;
unsigned short FUN_141aedee0(float);

void FUN_140c91980(Object* apThis)
{
	unsigned short r0 = FUN_141aedee0(apThis->f8);
	DAT_1437880d8 = (unsigned short)r0;
	unsigned int v0 = (unsigned short)r0;
	float v1 = apThis->f8;
	unsigned short r1 = FUN_141aedee0(v1);
	unsigned int v2 = (unsigned short)r1;
	DAT_143788120 = v2;
}
}   // namespace f4m_140c91980

// @f4 0x140c919c0
namespace f4m_140c919c0 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern unsigned int DAT_1437880f0;
unsigned short FUN_141aedee0(float);

void FUN_140c919c0(Object* apThis)
{
	float v0 = apThis->f8;
	unsigned short r0 = FUN_141aedee0(v0);
	unsigned int v1 = (unsigned short)r0;
	DAT_1437880f0 = v1;
}
}   // namespace f4m_140c919c0

// @f4 0x140c919f0
namespace f4m_140c919f0 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern unsigned int DAT_143788108;
unsigned short FUN_141aedee0(float);

void FUN_140c919f0(Object* apThis)
{
	float v0 = apThis->f8;
	unsigned short r0 = FUN_141aedee0(v0);
	unsigned int v1 = (unsigned short)r0;
	DAT_143788108 = v1;
}
}   // namespace f4m_140c919f0

// @f4 0x140c91a20
namespace f4m_140c91a20 {
extern unsigned char DAT_145a6b060;
extern unsigned char DAT_145a6b408[];
void FUN_140c92080(int, unsigned char);
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

void FUN_140c91a20()
{
    FUN_141b109b0(DAT_145a6b408);
    if (DAT_145a6b060 != 0)
    {
        DAT_145a6b060 = 0;
        FUN_140c92080(2, 1);
    }
    FUN_141b10c00(DAT_145a6b408);
}
}   // namespace f4m_140c91a20

// @f4 0x140c91a80
namespace f4m_140c91a80 {
// FUN_140c91a80: the closest-actor distance of a scene, through a per-scene cache.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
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

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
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
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class BGSScene
{
public:
    float CalcClosestActorDistSq() const;
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};

// Caches each scene's closest-actor distance for one pass.
class SceneDistanceCache
{
public:
    float FUN_140c91a80(const BGSScene* apScene);

    BSTScrapHashMap<const BGSScene*, float>* pDistances;
};

float SceneDistanceCache::FUN_140c91a80(const BGSScene* apScene)
{
    float fDistSq;
    if (pDistances->GetValue(apScene, fDistSq))
        return fDistSq;
    fDistSq = apScene->CalcClosestActorDistSq();
    pDistances->SetAt(apScene, fDistSq);
    return fDistSq;
}
}   // namespace f4m_140c91a80

// @f4 0x140c91cd0
namespace f4m_140c91cd0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

class BSISoundCategory {};
class BGSSoundCategory {
public:
  char formHeader[0x30];
  BSISoundCategory category;
};
class Foo;
class Bar;

struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  volatile long refs;
  void Release() {
    if (!(_InterlockedDecrement(&refs) & 1023))
      DeleteThis();
  }
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR();
  virtual void vfunc01();
  virtual void vfunc02();
  virtual void vfunc03();
  virtual void vfunc04();
  virtual void vfunc05();
  virtual void vfunc06();
  virtual void vfunc07();
  virtual void vfunc08();
  virtual void vfunc09();
  virtual void vfunc10();
  virtual void vfunc11();
  virtual void vfunc12();
  virtual void vfunc13();
  virtual void vfunc14();
  virtual void vfunc15();
  virtual void vfunc16();
  virtual void vfunc17();
  virtual void vfunc18();
  virtual void vfunc19();
  virtual void vfunc20();
  virtual void vfunc21();
  virtual void vfunc22();
  virtual void vfunc23();
  virtual void vfunc24();
  virtual void vfunc25();
  virtual void vfunc26();
  virtual void vfunc27();
  virtual void vfunc28();
  virtual void vfunc29();
  virtual void vfunc30();
  virtual void vfunc31();
  virtual void vfunc32();
  virtual void vfunc33();
  virtual void vfunc34();
  virtual void vfunc35();
  virtual void vfunc36();
  virtual void vfunc37();
  virtual void vfunc38();
  virtual void vfunc39();
  virtual void vfunc40();
  virtual void vfunc41();
  virtual void vfunc42();
  virtual void vfunc43();
  virtual void vfunc44();
  virtual void vfunc45();
  virtual void vfunc46();
  virtual void vfunc47();
  virtual void vfunc48();
  virtual void vfunc49();
  virtual void vfunc50();
  virtual void vfunc51();
  virtual void vfunc52();
  virtual void vfunc53();
  virtual void vfunc54();
  virtual void vfunc55();
  virtual void vfunc56();
  virtual void vfunc57();
  virtual void vfunc58();
  virtual void vfunc59();
  virtual void vfunc60();
  virtual void vfunc61();
  virtual void vfunc62();
  virtual void vfunc63();
  virtual void vfunc64();
  virtual void vfunc65();
  virtual void vfunc66();
  virtual void vfunc67();
  virtual void vfunc68();
  virtual void vfunc69();
  virtual void vfunc70();
  virtual void vfunc71();
  virtual void vfunc72();
  virtual void vfunc73();
  virtual void vfunc74();
  virtual void vfunc75();
  virtual void vfunc76();
  virtual void vfunc77();
  virtual void vfunc78();
  virtual void vfunc79();
  virtual void vfunc80();
  virtual void vfunc81();
  virtual void vfunc82();
  virtual void vfunc83();
  virtual void vfunc84();
  virtual void vfunc85();
  virtual void vfunc86();
  virtual void vfunc87();
  virtual void vfunc88();
  virtual void vfunc89();
  virtual void vfunc90();
  virtual void vfunc91();
  virtual void *vfunc92();
  char pad1[0x1a - 8];
  unsigned char formType;
  char pad2[0x20 - 0x1b];
  HandleBase handle;
  char pad3[0xd0 - 0x30];
  float x, y, z;
};

class Actor : public TESObjectREFR {
public:
  char pad4[0x440 - 0xdc - 4];
  unsigned flags;
  bool IsFlagged() const { return (flags >> 3) & 1; }
};

struct SpeechEntry {
  unsigned refCount;
  unsigned hSpeaker;
  BSSoundHandle sound;
  unsigned __int64 tick;
  bool b18, b19, b1a, b1b, b1c;
};
struct SpeechPtr {
  SpeechEntry *ptr;
  SpeechEntry *operator->() const { return ptr; }
};

extern bool FUN_14000ab60(unsigned &, TESObjectREFR *&);
extern bool FUN_141ac81f0(BSSoundHandle const *self);
extern bool FUN_141ac81a0(BSSoundHandle const *self);
extern BGSSoundCategory *FUN_14082fb90();
extern bool FUN_140ca5320(TESObjectREFR const &arActor);
extern void FUN_141ac8310(BSSoundHandle *self, BSISoundCategory const *apCategory, unsigned short ausTransitionOver);
extern void FUN_141ac8810(BSSoundHandle *self, bool abFollowsListener);
extern bool FUN_140c91bd0(Foo *, TESObjectREFR *);
extern float FUN_140c91a80(Bar *, void *);

extern TESObjectREFR *DAT_1459d6fd0;
extern Actor *DAT_145aa4388;
extern BSISoundCategory DAT_143787e60, DAT_143787e80;
extern unsigned short DAT_145a6b064;

struct __declspec(align(16)) PackedPoint {
  float x, y, z, w;
  PackedPoint() {}
  __m128 packed() const { return _mm_load_ps(&x); }
};

static __forceinline float SqrDistance(PackedPoint &d, const NiPoint3 &a, const TESObjectREFR *b) {
  d.x = a.x - b->x;
  d.y = a.y - b->y;
  d.z = a.z - b->z;
  __m128 squares = _mm_mul_ps(d.packed(), d.packed());
  __m128 yz = _mm_shuffle_ps(squares, squares, 0x99);
  squares = _mm_add_ss(squares, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  squares = _mm_add_ss(squares, yz);
  return _mm_cvtss_f32(_mm_shuffle_ps(squares, squares, 0));
}

struct SpeakerPtr {
  TESObjectREFR *ptr;
  SpeakerPtr(TESObjectREFR *p) : ptr(p) {}
  TESObjectREFR *operator->() const { return ptr; }
  operator TESObjectREFR *() const { return ptr; }
};

static __forceinline bool IsFlaggedActor(TESObjectREFR *ref) {
  Actor *actor = ref->formType == 0x41 ? static_cast<Actor *>(ref) : 0;
  return actor && actor->IsFlagged();
}

class lambda_26f296d4447897fe0edbd042418c4ea5 {
public:
  int &nPlayer;
  int &nB;
  NiPoint3 &listenerPos;
  float &sqrRange;
  int &nC;
  Foo &foo;
  int &nE;
  Bar &bar;
  bool &followsListener;
  int operator()(SpeechPtr &arEntry, bool *arbShouldRemove) const;
};

// src: PC_PDB_2019 0x140c91cd0
int lambda_26f296d4447897fe0edbd042418c4ea5::operator()(SpeechPtr &arEntry, bool *arbShouldRemove) const {
  TESObjectREFR *resolved = 0;
  FUN_14000ab60(arEntry.ptr->hSpeaker, resolved);
  SpeakerPtr spspeaker = resolved;
  PackedPoint delta1, delta2;
  if (spspeaker) {
    SpeechEntry *entry = arEntry.ptr;
    __int64 elapsed = GetTickCount64() - entry->tick;
    if (!FUN_141ac81f0(&entry->sound) && elapsed >= 0) {
      goto remove;
    } else if (!FUN_141ac81a0(&arEntry->sound)) {
      bool voice = false;
      BSISoundCategory *category = 0;
      bool setCategory = false;
      if (spspeaker == DAT_1459d6fd0) {
        nPlayer += !arEntry->b1a;
        voice = true;
      } else {
        if (arEntry->b18 || IsFlaggedActor(spspeaker)) {
          voice = true;
          if (arEntry->b18) {
            ++nB;
          } else if (!(SqrDistance(delta2, listenerPos, spspeaker) > sqrRange)) {
            ++nC;
          }
          BGSSoundCategory *c = FUN_14082fb90();
          if (c) {
            category = &c->category;
            setCategory = true;
          }
        } else if (arEntry->b19 && FUN_140c91bd0(&foo, spspeaker)) {
          ++nE;
          voice = true;
          if (DAT_145aa4388->IsFlagged()) {
            category = &DAT_143787e60;
            setCategory = true;
          } else {
            BGSSoundCategory *c = FUN_14082fb90();
            if (c) {
              category = &c->category;
              setCategory = true;
            }
          }
        } else if (arEntry->b1b) {
          BGSSoundCategory *c = FUN_14082fb90();
          if (c) {
            category = &c->category;
            setCategory = true;
          }
        } else {
          void *p = spspeaker->vfunc92();
          float d2 = p ? FUN_140c91a80(&bar, p) : SqrDistance(delta1, listenerPos, spspeaker);
          if (d2 > sqrRange || arEntry->b1a || FUN_140ca5320(*spspeaker)) {
            category = &DAT_143787e80;
          } else {
            ++nC;
            category = &DAT_143787e60;
          }
          setCategory = true;
        }
        if (setCategory && category)
          FUN_141ac8310(&arEntry->sound, category, DAT_145a6b064);
      }
      if (voice && followsListener != arEntry->b1c) {
        FUN_141ac8810(&arEntry->sound, followsListener);
        arEntry->b1c = followsListener;
      }
    }
  } else {
  remove:
    *arbShouldRemove = true;
  }
  if (spspeaker)
    spspeaker->handle.Release();
  return 1;
}
}   // namespace f4m_140c91cd0

// @f4 0x140c91fe0
namespace f4m_140c91fe0 {
// Caches a saturating float-to-word conversion in a process-wide slot.

int FUN_141aedee0(float input);
extern uint16_t DAT_145a6b0e0;

// Object carrying the scale factor used by the conversion.
struct ScaleSource {
    uint64_t header;    // fields preceding the scale
    float scale;        // location of the scale factor
};

void FUN_140c91fe0(ScaleSource* self) {
    DAT_145a6b0e0 = FUN_141aedee0(self->scale);
}
}   // namespace f4m_140c91fe0
