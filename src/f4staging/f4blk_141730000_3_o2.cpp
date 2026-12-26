// src/f4staging/f4blk_141730000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x141733750
namespace f4m_141733750 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void FUN_14189a230(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* FUN_141733750(void* p, uint32_t flags) {
    FUN_14189a230(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace f4m_141733750

// @f4 0x1417337a0
namespace f4m_1417337a0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSaveDataRestoreFunctor@?A0x0be10260@@; in an anonymous namespace in the original)
class SaveDataRestoreFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~SaveDataRestoreFunctor() {}
};

// src: RTTI (slot 0 of SaveDataRestoreFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SaveDataRestoreFunctor* object, unsigned int flags)
{
    object->SaveDataRestoreFunctor::~SaveDataRestoreFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1417337a0

// @f4 0x1417337f0
namespace f4m_1417337f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1417337f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1417337f0

// @f4 0x141733900
namespace f4m_141733900 {
extern void FUN_1417311e0(uint64_t, uint64_t);
extern uint64_t FUN_141734020(void);

int FUN_141733900(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = FUN_141734020();
  if (value1 != 0) {
    FUN_1417311e0((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733900

// @f4 0x141733a30
namespace f4m_141733a30 {
extern void FUN_141731530(uint64_t, uint64_t);
extern uint64_t FUN_1417342f0(void);

int FUN_141733a30(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = FUN_1417342f0();
  if (value1 != 0) {
    FUN_141731530((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733a30

// @f4 0x141733a70
namespace f4m_141733a70 {
extern void FUN_141731610(uint64_t, uint64_t);
extern uint64_t FUN_141734380(void);

int FUN_141733a70(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = FUN_141734380();
  if (value1 != 0) {
    FUN_141731610((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733a70

// @f4 0x141733b00
namespace f4m_141733b00 {
extern void FUN_141731a30(uint64_t, uint64_t);
extern uint64_t FUN_1417344a0(void);

int FUN_141733b00(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = FUN_1417344a0();
  if (value1 != 0) {
    FUN_141731a30((uint64_t)(value1), (uint64_t)(argument2));
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace f4m_141733b00

// @f4 0x141733b40
namespace f4m_141733b40 {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const BSFixedString& other);
};

namespace BShkbUtils {
struct SavedIntervalTransitionInfo {
    BSFixedString ToStateName;
    BSFixedString EventName;
    bool bWildcardTransition;
    bool bInsideInitiateInterval;
    bool bInsideTriggerInterval;
};
}  // namespace BShkbUtils

struct BSTObjectArena {
    char pad0[0x38];
    unsigned int Size;
};

extern "C" void* FUN_141734530(BSTObjectArena* arena);

extern "C" unsigned int FUN_141733b40(BSTObjectArena* arena,
                                      const BShkbUtils::SavedIntervalTransitionInfo& arElem) {
    BShkbUtils::SavedIntervalTransitionInfo* slot =
        (BShkbUtils::SavedIntervalTransitionInfo*)FUN_141734530(arena);
    if (slot) {
        slot->ToStateName.BSFixedString::BSFixedString(arElem.ToStateName);
        slot->EventName.BSFixedString::BSFixedString(arElem.EventName);
        slot->bWildcardTransition = arElem.bWildcardTransition;
        slot->bInsideInitiateInterval = arElem.bInsideInitiateInterval;
        slot->bInsideTriggerInterval = arElem.bInsideTriggerInterval;
    }
    return arena->Size - 1;
}
}   // namespace f4m_141733b40

// @f4 0x141733bb0
namespace f4m_141733bb0 {
struct QueryResult_141733bb0
{
    QueryResult_141733bb0() {}
    uint8_t flag;
};

struct Manager_141733bb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual QueryResult_141733bb0 unk20(void* arg2, void* arg3);
};

extern Manager_141733bb0* DAT_145b06900;

QueryResult_141733bb0 FUN_141733bb0(void* arg2, void* arg3)
{
    QueryResult_141733bb0 result;
    Manager_141733bb0* manager = DAT_145b06900;
    if (manager != 0 && manager->unk20(arg2, arg3).flag == 0)
        result.flag = 0;
    else
        result.flag = 1;
    return result;
}
}   // namespace f4m_141733bb0

// @f4 0x141733c10
namespace f4m_141733c10 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void FUN_141730ef0(Object3*, void*, int, void*, void*);
void FUN_141b10830(void*, void*, int);

void FUN_141733c10(Object2* apArg1, Object* apArg2, void* apArg3)
{
    int tmp;
    Object3* sub = (Object3*)&apArg1->m8;
    FUN_141b10830(&tmp, apArg2->m0, 0);
    FUN_141730ef0(sub, sub->m20, tmp, apArg2, apArg3);
}
}   // namespace f4m_141733c10

// @f4 0x141733c70
namespace f4m_141733c70 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_141733c70(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_141733c70

// @f4 0x141733d20
namespace f4m_141733d20 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_141733d20(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141733d20

// @f4 0x141733dc0
namespace f4m_141733dc0 {
extern void FUN_141730ef0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141b10830(uint64_t, uint64_t, uint64_t);

void FUN_141733dc0(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  FUN_141b10830((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  FUN_141730ef0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141733dc0

// @f4 0x141733f00
namespace f4m_141733f00 {
// src: PC_PDB_2019 0x141733f00

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* FUN_141733f00(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace f4m_141733f00

// @f4 0x141733f90
namespace f4m_141733f90 {
namespace BShkbUtils {
struct ClipGeneratorSaveData
{
    char data[0x10];
};
}

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

class BSTObjectArenaScrapAlloc
{
public:
    void* pHeap;
    void* Allocate(unsigned int aSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141733f90
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace f4m_141733f90
