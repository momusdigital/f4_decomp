// src/f4staging/f4blk_140040000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <memory>
#include "BSExtraData.h"

// @f4 0x140044040
namespace f4m_140044040 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
size_t __fastcall FUN_140043110(void* self, size_t minCap, char** outPtr);
void __fastcall FUN_141b0f450(void* mgr, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);
}

struct BSString_140044040 {
    char* data;
    uint16_t len;
    uint16_t cap;

    bool Set(const char* src, size_t maxLen);
};

// Copies up to maxLen characters into a dynamically resized BSStringT buffer.
// src: PC_PDB_2019 0x140044040
bool BSString_140044040::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    char* oldData = data;
    if (maxLen > cap) {
        size_t newCap = FUN_140043110(this, maxLen, &data);
        size_t clamped = static_cast<uint16_t>(newCap <= 0xffff ? newCap : 0xffff);
        cap = static_cast<uint16_t>(clamped);
        if (clamped < maxLen) {
            maxLen = clamped;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap * sizeof(char), src, slen * sizeof(char));
                } else {
                    memcpy_s(data, copyCap * sizeof(char), src, slen * sizeof(char));
                }
                data[slen] = 0;
                len = static_cast<uint16_t>(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = 0;
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
        if (oldData != data && oldData) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, oldData, false);
        }
    }
    return slen != 0;
}
}   // namespace f4m_140044040

// @f4 0x1400441d0
namespace f4m_1400441d0 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BGSMod_Attachment_ModPtrArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, sizeof(BGSMod_Attachment_Mod*));
}
}   // namespace f4m_1400441d0

// @f4 0x140044220
namespace f4m_140044220 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140043780(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140044220(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140043780(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140044220

// @f4 0x140044370
namespace f4m_140044370 {
struct HashMap_140044370
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140041ac0(HashMap_140044370* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140043dc0(HashMap_140044370* map);

void FUN_140044370(HashMap_140044370* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140041ac0(map, map->entries, keyHash, key, value, &result))
        FUN_140043dc0(map);
}
}   // namespace f4m_140044370

// @f4 0x140044460
namespace f4m_140044460 {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSMod_Attachment_ModPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, sizeof(BGSMod_Attachment_Mod*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(BGSMod_Attachment_Mod*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140044460

// @f4 0x140044570
namespace f4m_140044570 {
class BSDataBufferHeapAllocator;

template <unsigned int BlockCount, class Allocator>
class BSTDataBuffer {
    struct Block {
        unsigned int size : 24;
        unsigned int id : 8;
    };

    enum { unused = 0xff };

    char* pBuffer;
    unsigned int uiSize;

    Block* Blocks() const
    {
        return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0;
    }

    Block* FindBlock(unsigned char id, unsigned int& offset) const
    {
        Block* block = Blocks();
        if (block) {
            unsigned int size = 0;
            for (unsigned int i = 0; i < BlockCount; ++i, ++block) {
                if (block->id == id) {
                    offset = size;
                    return block;
                }
                if (block->id == unused)
                    break;
                size += block->size;
            }
        }
        offset = 0;
        return 0;
    }

    char* _AllocateBlock(unsigned char aucID, unsigned int auiSize);
};

// src: PC_PDB_2019 0x140044570
template <>
char* BSTDataBuffer<1, BSDataBufferHeapAllocator>::_AllocateBlock(unsigned char aucID, unsigned int auiSize)
{
    unsigned int offset;
    // The existing-ID lookup does not prevent allocation in the release build.
    FindBlock(aucID, offset);
    Block* block = FindBlock(unused, offset);
    // Q14: Keep the prospective address as the result until the capacity check.
    char* result = 0;
    if (block) {
        result = pBuffer + offset;
        if (result + auiSize <= reinterpret_cast<char*>(Blocks())) {
            block->size = auiSize;
            block->id = aucID;
        } else {
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_140044570

// @f4 0x140044640
namespace f4m_140044640 {
// Source: disassembly of 0x140044640 + PC_PDB_2019 layouts of BSTDataBuffer<1,BSDataBufferHeapAllocator>, its Block and
// BSDataBufferHeapAllocator, PC_PDB_2019 parameter name auiSize; MemoryManager from the shared MemoryManager.h.

// src: PC_PDB_2019 BSDataBufferHeapAllocator (1 byte, 2 methods)
class BSDataBufferHeapAllocator {
public:
    // src: reasoned (heap allocation seen in disasm 0x140044640)
    static void* Allocate(unsigned int auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
};

// src: PC_PDB_2019 BSTDataBuffer<1,BSDataBufferHeapAllocator> (16 bytes)
template <unsigned int N, class Allocator>
class BSTDataBuffer {
public:
    // src: PC_PDB_2019 BSTDataBuffer<1,BSDataBufferHeapAllocator>::Block (4 bytes)
    class Block {
    public:
        // src: reasoned (end marker written by _AllocateBuffer, disasm 0x140044640)
        Block(unsigned char aucID, unsigned int auiSize) : uiSize(auiSize), ucID(aucID) {}

        unsigned int uiSize : 24;
        unsigned int ucID : 8;
    };

    // src: PC_PDB_2019 BSTDataBuffer::QEnd (body read from the disasm of the <2> copy)
    Block* QEnd() const { return pBuffer ? reinterpret_cast<Block*>(pBuffer + uiSize) : 0; }

private:
    void _AllocateBuffer(unsigned int auiSize);

    char* pBuffer;
    unsigned int uiSize;
};

template <unsigned int N, class Allocator>
void BSTDataBuffer<N, Allocator>::_AllocateBuffer(unsigned int auiSize)
{
    if (auiSize) {
        unsigned int uiAllocSize = auiSize + N * sizeof(Block);  // Q14: total size taken first (instruction order)
        uiSize = auiSize;
        pBuffer = static_cast<char*>(Allocator::Allocate(uiAllocSize));
        Block* pEnd = QEnd();
        Block kEnd(0xFF, 0);  // Q14: end marker built once and copied (one dword store)
        for (unsigned int i = 0; i < N; ++i)
            new (&pEnd[i]) Block(kEnd);
    }
}

// src: PC_PDB_2019 0x140044640
template void BSTDataBuffer<1, BSDataBufferHeapAllocator>::_AllocateBuffer(unsigned int);
}   // namespace f4m_140044640

// @f4 0x140044900
namespace f4m_140044900 {
// addr: 0x140044900
// src: reasoned name, PC_PDB_2019 0x140044900, init action save writer

struct SaveBufferLayout_140044900
{
    void* pVTable;           // +0x00
    char* pBuffer;           // +0x08
    uint32_t uiCapacity;     // +0x10
    uint32_t uiPosition;     // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout_140044900
{
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);

protected:
    void ExpandBuffer(uint32_t auiSize);
};

class InitActionI_140044900 {
public:
    virtual ~InitActionI_140044900();
    virtual void v1() = 0;
    virtual void v2() = 0;
    virtual void FUN_140044900(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void v4();
    virtual void v5();
    virtual uint32_t GetType() const;
};

// Writes the action type so it can be rebuilt on load.
void InitActionI_140044900::FUN_140044900(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    uint32_t type = GetType();
    apSaveGameBuffer->SaveData(&type, sizeof(type), 1, 0);
}
}   // namespace f4m_140044900

// @f4 0x140044960
namespace f4m_140044960 {
// Does nothing (an empty override or callback).
void FUN_140044960()
{
}
}   // namespace f4m_140044960

// @f4 0x140044a40
namespace f4m_140044a40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0(int);
};

void FUN_140044970(Object2*, void*, void*);

void FUN_140044a40(Object2* apArg1, Object* apArg2)
{
    void* value = apArg1->m0;
    apArg1->m0 = apArg2->m0;
    apArg2->m0 = 0;
    {
        void* tmp;
        tmp = value;
        FUN_140044970(apArg1, &tmp, value);
    }
    if (apArg2->m0 != 0)
    {
        apArg2->m0->vf0(1);
        return;
    }
}
}   // namespace f4m_140044a40

// @f4 0x140044a90
namespace f4m_140044a90 {
struct Node_140044a90 {
    char pad[8];
    char payload[8];
};

struct List_140044a90 {
    Node_140044a90* head;
};

List_140044a90* FUN_140045b90(List_140044a90* list, void* payload);
List_140044a90* FUN_140045630(Node_140044a90* head, Node_140044a90*** where);

void FUN_140044a90(List_140044a90* self, Node_140044a90* node)
{
    Node_140044a90* head = self->head;
    if (head && node) {
        if (node == head) {
            FUN_140045b90(self, node->payload);
        } else {
            Node_140044a90** p = &node;
            FUN_140045630(head, &p);
        }
    }
}
}   // namespace f4m_140044a90

// @f4 0x140044ae0
namespace f4m_140044ae0 {
extern "C" char DAT_142c4be60[];
extern "C" char DAT_142c4bdf0[];
struct S { void* vtbl; char pad[0x10]; void* f18; };
void FUN_140044ae0(S* self) {
    self->vtbl = DAT_142c4be60;
    void* p = self->f18;
    if (p) {
        void** vt = *(void***)p;
        ((void(*)(void*, int))vt[0])(p, 1);
        self->f18 = nullptr;
    }
    void* q = self->f18;
    if (q) {
        void** vt = *(void***)q;
        ((void(*)(void*, int))vt[0])(q, 1);
    }
    self->vtbl = DAT_142c4bdf0;
}
}   // namespace f4m_140044ae0

// @f4 0x140044b40
namespace f4m_140044b40 {
class Node_140044b40;
struct NodePtr_140044b40
{
    Node_140044b40* p;
    operator Node_140044b40*() const { return p; }
};

class Node_140044b40
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual uint32_t V6();

    NodePtr_140044b40 next;             // 0x08
};

class List_140044b40
{
public:
    Node_140044b40* FUN_140044b40(uint32_t id);

    char pad00[0x18];
    NodePtr_140044b40 head;             // 0x18
};

Node_140044b40* List_140044b40::FUN_140044b40(uint32_t id)
{
    Node_140044b40* result = 0;
    for (Node_140044b40* node = head; node; node = node->next)
    {
        if (node->V6() == id)
        {
            result = node;
            break;
        }
    }
    return result;
}
}   // namespace f4m_140044b40

// @f4 0x140044b90
namespace f4m_140044b90 {
// src: RTTI (InitActionI, the base of BGSConveyorBelt::ConveyorBelt and the other queued init actions)
class InitActionI
{
public:
    virtual ~InitActionI();

    std::unique_ptr<InitActionI> next;  // 08 the following action in the queue
};

// Appends an action (and anything chained behind it) at the tail of a queue.
void FUN_140044970(std::unique_ptr<InitActionI>* queue, std::unique_ptr<InitActionI> action) throw();

// The object that keeps the pending init actions (one is found per form by the caller).
class InitActionQueue
{
public:
    void AddAction(std::unique_ptr<InitActionI> action) throw();

    char header[0x18];                     // 00 not used here
    std::unique_ptr<InitActionI> actions;  // 18
};

// src: reasoned name (takes ownership of the action and appends it to the queue at +0x18; callers pass newly built
// BGSConveyorBelt::ConveyorBelt init actions)
void InitActionQueue::AddAction(std::unique_ptr<InitActionI> action)
{
    FUN_140044970(&actions, std::move(action));
}
}   // namespace f4m_140044b90

// @f4 0x140044be0
namespace f4m_140044be0 {
// The pointer assignment helper.  src: traced callee
extern "C" void FUN_140044970(void* a, void* b);

// The object's virtual table; slot 0 releases it.  src: reasoned name
struct VTable {
    void (*m_pMethod0)(void* self, int a2);   // +0x00
};

// The object.  src: reasoned name
struct Obj {
    VTable* m_pVTable;   // +0x00
};

// The owner.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x18];
    Obj* m_pField18;   // +0x18
};

// Moves the pointer in and releases the replaced one.  src: reasoned name
void FUN_140044be0(Self* self, Obj** a2)
{
    Obj* v = *a2;
    *a2 = 0;

    {
        Obj* old = self->m_pField18;
        self->m_pField18 = v;
        FUN_140044970(&self->m_pField18, &old);
    }

    if (*a2)
    {
        (*a2)->m_pVTable->m_pMethod0(*a2, 1);
    }
}
}   // namespace f4m_140044be0

// @f4 0x140044c40
namespace f4m_140044c40 {
struct InitActionI;
void FUN_140045630(InitActionI*, void*);
void FUN_140045b90(void*, void*);
struct UniquePtr {
    InitActionI* p;
    UniquePtr& operator=(UniquePtr&& o) { FUN_140045b90(this, &o); return *this; }
};
struct InitActionI { uint64_t pad; UniquePtr upNext; void ForEach(void* fn) { FUN_140045630(this, fn); } };
struct ExtraInitActions { uint8_t pad[0x18]; UniquePtr upHead; bool Remove(InitActionI*); };
struct Closure { InitActionI** pp; };
bool ExtraInitActions::Remove(InitActionI* action) {
    InitActionI* spill = action;
    InitActionI* cur = upHead.p;
    if (cur && spill) {
        if (spill == cur) upHead = static_cast<UniquePtr&&>(spill->upNext);
        else {
            Closure c; c.pp = &spill;
            cur->ForEach(&c);
        }
    }
    return upHead.p == nullptr;
}
}   // namespace f4m_140044c40

// @f4 0x140044cb0
namespace f4m_140044cb0 {
// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;            // 00
    volatile uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kInitActions = 0x16
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aeType) const;
    void RemoveExtra(BSExtraData* apExtra, bool abDelete);

    BSExtraData* pHead;     // 00
    BSExtraData** ppTail;   // 08
    unsigned char* pFlags;  // 10
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void* __vftable;                // 00
    BaseExtraList kExtraData;       // 08
    BSReadWriteLock kExtraRWLock;   // 20
};

// src: PC_PDB_2019 (TESObjectREFR, reduced to the extra list)
class TESObjectREFR
{
public:
    char unk00[0x100];
    ExtraDataList* spExtraList;     // 100 (BSTSmartPointer<ExtraDataList>)
};

// src: PC_PDB_2019 (InitActionI)
class InitActionI
{
public:
    virtual ~InitActionI();

    template <class T>
    void ForEach(const T& arFunctor);

    std::unique_ptr<InitActionI> upNext;    // 08
};

// src: PC_PDB_2019 (UnlinkInitActionFunc)
struct UnlinkInitActionFunc
{
    InitActionI*& rpAction;
};

// src: PC_PDB_2019 (ExtraInitActions)
class ExtraInitActions : public BSExtraData
{
public:
    static void RemoveAction(TESObjectREFR& arReference, InitActionI* apAction) throw();

    std::unique_ptr<InitActionI> upHead;    // 18
};

// src: PC_PDB_2019 0x140044cb0
// Unlinks the action from the reference's init action chain; drops the extra data once the chain is empty.
void ExtraInitActions::RemoveAction(TESObjectREFR& arReference, InitActionI* apAction) throw()
{
    ExtraInitActions* pExtra;
    {
        ExtraDataList* pList = arReference.spExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        pExtra = static_cast<ExtraInitActions*>(pList->kExtraData.GetExtraData(kInitActions));
    }
    if (pExtra)
    {
        InitActionI* pAction = apAction;
        if (pExtra->upHead && pAction)
        {
            if (pAction == pExtra->upHead.get())
            {
                pExtra->upHead = std::move(pAction->upNext);
            }
            else
            {
                UnlinkInitActionFunc kFunc = { pAction };
                pExtra->upHead->ForEach(kFunc);
            }
        }
        if (!pExtra->upHead)
        {
            ExtraDataList* pList = arReference.spExtraList;
            BSAutoWriteLock kLock(&pList->kExtraRWLock);
            pList->kExtraData.RemoveExtra(pExtra, true);
        }
    }
}
}   // namespace f4m_140044cb0

// @f4 0x140044eb0
namespace f4m_140044eb0 {
class TESObjectREFR;
class BGSLoadFormBuffer;
class ExtraInitActions;

void FUN_140d0a110(void* apThis, unsigned int auiMinSize);

// src: PDB 1.10.155
struct BGSSaveLoadBuffer
{
    char* pBuffer;   // 00
};

// src: PDB 1.10.155
struct BGSSaveGameBuffer
{
    void** __vftable;              // 00
    BGSSaveLoadBuffer Buffer;      // 08
    unsigned int iBufferSize;      // 10
    unsigned int iBufferPosition;  // 14

    template <class T>
    void SaveSimpleData(T aData, unsigned int& rPosition)
    {
        rPosition = iBufferPosition + sizeof(T);
        if (rPosition > iBufferSize)
            FUN_140d0a110(this, rPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = rPosition;
    }

    void SaveData(const int* apData, unsigned int auiSize, unsigned int aUnusedMetaData, unsigned int& rPosition)
    {
        if (auiSize == sizeof(int))
            SaveSimpleData(*apData, rPosition);
        else
            SaveDataEndian(apData, auiSize, sizeof(int), aUnusedMetaData);
    }

    void SaveDataEndian(const void*, unsigned int, unsigned int, unsigned int);
};

// src: PDB 1.10.155
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 - the table order of InitActionI_vtbl
class InitActionI
{
public:
    virtual ~InitActionI();                                                             // slot 0
    virtual unsigned int OnInit(TESObjectREFR* apRef);                                   // slot 1
    virtual unsigned int OnDetach(TESObjectREFR* apRef);                                 // slot 2
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);                          // slot 3
    virtual void LoadGame(BGSLoadFormBuffer* apLoadBuffer, ExtraInitActions* apParent);   // slot 4

    std::unique_ptr<InitActionI> upNext;   // 08
};

// src: PDB 1.10.155
class ExtraInitActions : public BSExtraData
{
public:
    std::unique_ptr<InitActionI> upHead;   // 18

    // src: PC_PDB_2019 0x140044eb0
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the action count, then asks every action to save itself.
void ExtraInitActions::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    int count;
    InitActionI* pAction = upHead.get();
    {
        int numActions = 0;
        for (; pAction != nullptr; pAction = pAction->upNext.get())
            ++numActions;
        count = numActions;
    }

    unsigned int uiPosition;
    apSaveGameBuffer->SaveData(&count, sizeof(count), 0, uiPosition);

    if (count != 0)
    {
        auto saveGame = [&apSaveGameBuffer](InitActionI* apAction) { apAction->SaveGame(apSaveGameBuffer); };
        for (pAction = upHead.get(); pAction != nullptr; pAction = pAction->upNext.get())
            saveGame(pAction);
    }
}
}   // namespace f4m_140044eb0

// @f4 0x140044f50
namespace f4m_140044f50 {
class TESObjectREFR;
class BGSSaveFormBuffer;
class ExtraInitActions;

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiKey, unsigned int auiStart);
}

class InitActionI
{
public:
    virtual ~InitActionI();
    virtual unsigned int OnInit(TESObjectREFR& arRef) = 0;
    virtual unsigned int OnDetach(TESObjectREFR& arRef) = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, ExtraInitActions& arExtra);

protected:
    static void Append(std::unique_ptr<InitActionI>& arupHead, std::unique_ptr<InitActionI> aupAction);
    friend class ExtraInitActions;
};

template<class T> struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

template<class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Fixed-capacity hash map of creators keyed by type id.
template<class K, class V, unsigned int N>
class BSTStaticHashMapBase
{
public:
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    const Entry* Find(const K& akKey) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, akKey, 0);
        const Entry* found = 0;
        if (pTable) {
            const Entry* entry = &pTable[(uiSize - 1) & crc];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == akKey) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

    bool GetAt(const K& akKey, V& arValue) const
    {
        const Entry* entry = Find(akKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    uint32_t uiUnknown00;   // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    Entry entries[N];       // fixed-capacity table storage
    Entry* pTable;
};

template<class K, class C, int N, template<class> class S>
class BSTFactoryManager : public S<BSTFactoryManager<K, C, N, S> >
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    BSTStaticHashMapBase<K, const C*, N> creators;
};

class ExtraInitActions : public BSExtraData
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    std::unique_ptr<InitActionI> upHead;
};

// src: PC_PDB_2019 0x140044f50
void ExtraInitActions::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    typedef IBSTCreator<InitActionI> Creator;
    typedef BSTFactoryManager<unsigned int, Creator, 16, BSTSingletonImplicit> Factory;

    unsigned int count = 0;
    apLoadGameBuffer->LoadDataEndian(&count, 4, 4);
    for (unsigned int i = 0; i < count; ++i) {
        unsigned int type = 0;
        apLoadGameBuffer->LoadDataEndian(&type, 4, 4);
        InitActionI* action = 0;
        const Creator* creator;
        if (Factory::QInstance().creators.GetAt(type, creator) && creator)
            action = creator->Create();
        action->LoadGame(apLoadGameBuffer, *this);
        InitActionI::Append(upHead, std::unique_ptr<InitActionI>(action));
    }
}
}   // namespace f4m_140044f50
