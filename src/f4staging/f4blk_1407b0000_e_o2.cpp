// src/f4staging/f4blk_1407b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>

// @f4 0x1407be0a0
namespace f4m_1407be0a0 {
struct TempBuffer {
    uint8_t data[0x10];
};

void* FUN_141b6f0e0(TempBuffer* buffer);
void FUN_1407bdf90(void* target, void* a, void* b, void* c, bool flag, void* extra);

void FUN_1407be0a0(void* target, void* arg2, void* arg3, bool arg4, void* arg5)
{
    TempBuffer buffer;
    FUN_1407bdf90(target, arg2, FUN_141b6f0e0(&buffer), arg3, arg4, arg5);
}
}   // namespace f4m_1407be0a0

// @f4 0x1407be100
namespace f4m_1407be100 {
// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int FUN_141b6da10(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int FUN_1407bcdb0(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_1407b89e0(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_1407be100(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_1407bcdb0(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_1407b89e0(&found, name, extra, &second->field_20);
        FUN_141b6dca0(second);
        FUN_141b41e60(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace f4m_1407be100

// @f4 0x1407be220
namespace f4m_1407be220 {
extern "C" void FUN_1407bedd0(char*, int, unsigned char);
void FUN_1407be220(char* self, int a) { FUN_1407bedd0(self + 0x100, a, 1); }
}   // namespace f4m_1407be220

// @f4 0x1407be230
namespace f4m_1407be230 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1407c01d0(void*);

void FUN_1407be230(Object* apArg1)
{
    FUN_1407c01d0(&apArg1->m200);
}
}   // namespace f4m_1407be230

// @f4 0x1407be350
namespace f4m_1407be350 {
struct WorkQueueOwner;
struct WorkItem;

struct WorkQueue
{
    long lockWord;
    WorkItem* head;
    WorkItem** tailLink;
};

struct WorkQueues
{
    WorkQueue queues[128];
    long nextQueue;
};

struct QueueWorkVisitor
{
    WorkQueueOwner* owner;
};

extern void FUN_1407bb9d0(WorkQueues* queues, QueueWorkVisitor& visitor);

struct WorkQueueOwner
{
    unsigned char stateBeforeQueues[0x13600];
    WorkQueues workQueues;

    void FUN_1407be350();
};

void WorkQueueOwner::FUN_1407be350()
{
    QueueWorkVisitor visitor = { this };
    FUN_1407bb9d0(&workQueues, visitor);
}
}   // namespace f4m_1407be350

// @f4 0x1407be370
namespace f4m_1407be370 {
extern "C" void FUN_1407bb9d0(void* target, void** pptr);

struct _1407be370_Inner {
    uint8_t arr[0x13600];
    uint64_t target;
};

struct _1407be370_Obj {
    uint8_t pad00[0x100];
    _1407be370_Inner inner;
};

// Flushes either all staged chunks or a single chunk from the inner buffer to the target sink.
// src: reasoned name
void FlushRange_1407be370(_1407be370_Obj* self, bool all) {
    if (all) {
        _1407be370_Inner* p = &self->inner;
        void* ptr = p->arr;
        for (int i = 0; i < 0x80; ++i) {
            FUN_1407bb9d0(&p->target, &ptr);
        }
    } else {
        _1407be370_Inner* p = &self->inner;
        void* ptr = p->arr;
        FUN_1407bb9d0(&p->target, &ptr);
    }
}
}   // namespace f4m_1407be370

// @f4 0x1407be3f0
namespace f4m_1407be3f0 {
// A visitor that carries one pointer.
struct Visitor {
    char* target;
};

void FUN_1407bb9d0(char* container, Visitor* visitor);

// FUN_1407be3f0: visits the container at offset 0x13700 with a visitor pointing at offset 0x100.  src: reasoned name (placeholder kept)
void FUN_1407be3f0(char* self)
{
    Visitor visitor;
    visitor.target = self + 0x100;
    FUN_1407bb9d0(visitor.target + 0x13600, &visitor);
}
}   // namespace f4m_1407be3f0

// @f4 0x1407be500
namespace f4m_1407be500 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1407ba780(char* table, void* key, void (*callback)());
extern void FUN_1407beb20();
extern void* FUN_1407bd560(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1407bab10(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1407be500(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1407ba780(&owner->table, key, FUN_1407beb20);
    } else {
        entry = FUN_1407bd560(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1407bab10(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1407be500

// @f4 0x1407be5f0
namespace f4m_1407be5f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a40070;
extern SingletonSource DAT_145a40080;
Singleton* FUN_1407bc200(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407be5f0()
{
    if (!DAT_145a40070)
        DAT_145a40070 = FUN_1407bc200(&DAT_145a40080);
}
}   // namespace f4m_1407be5f0

// @f4 0x1407be620
namespace f4m_1407be620 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a40070;
extern SingletonSource DAT_145a40080;
Singleton* FUN_1407bc200(SingletonSource* source);

// Creates the global object on first use.
void FUN_1407be620()
{
    if (!DAT_145a40070)
        DAT_145a40070 = FUN_1407bc200(&DAT_145a40080);
}
}   // namespace f4m_1407be620

// @f4 0x1407be650
namespace f4m_1407be650 {
class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            BGSTerrainChunk*,
            BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BGSBtrDB::DBTraits> >,
    512> Traits_1407be650;

extern "C" const Traits_1407be650::StreamRequest DAT_1436d4f00;

template <>
inline Traits_1407be650::StreamRequestKey Traits_1407be650::RBTNodeAccess::GetKey(const Traits_1407be650::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436d4f00);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x1407be650
template <>
void BSTIntrusiveRBTree<
    Traits_1407be650::StreamRequest,
    Traits_1407be650::StreamRequestKey,
    Traits_1407be650::RBTNodeAccess>::Insert(
    Traits_1407be650::StreamRequest*& arpTreeRoot,
    Traits_1407be650::StreamRequest* apInsertNode,
    Traits_1407be650::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1407be650::StreamRequest* pparent;
    Traits_1407be650::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1407be650::StreamRequestKey& insertKey = Traits_1407be650::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1407be650::StreamRequestKey& curKey = Traits_1407be650::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits_1407be650::StreamRequest* cur = apInsertNode;
        Traits_1407be650::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1407be650::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1407be650::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1407be650::StreamRequest* grandParent = Traits_1407be650::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace f4m_1407be650

// @f4 0x1407be860
namespace f4m_1407be860 {
// BSResource::EntryDB<BGSBtrDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtrDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtrDB_DBTraits();
};

extern BSResource_EntryDBBGSBtrDB_DBTraits* g_145a40070;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBGSBtrDB_DBTraitsSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtrDB_DBTraitsSingleton::KillSDM()
{
    if (g_145a40070) {
        g_145a40070->~BSResource_EntryDBBGSBtrDB_DBTraits();
        g_145a40070 = nullptr;
    }
}
}   // namespace f4m_1407be860

// @f4 0x1407be890
namespace f4m_1407be890 {
// BSResource::EntryDB<BGSBtrDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBGSBtrDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBGSBtrDB_DBTraits();
};

extern BSResource_EntryDBBGSBtrDB_DBTraits* g_145a40070;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BGSBtrDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BGSBtrDB::DBTraits>>>>
struct BSResource_EntryDBBGSBtrDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBGSBtrDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145a40070) {
        g_145a40070->~BSResource_EntryDBBGSBtrDB_DBTraits();
        g_145a40070 = nullptr;
    }
}
}   // namespace f4m_1407be890

// @f4 0x1407bea60
namespace f4m_1407bea60 {
struct LockFreeQueue_1407bea60 {
    void* items[0x400];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* FUN_1407bea60();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue_1407bea60::FUN_1407bea60() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0x3ff];
            items[head & 0x3ff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0x3ff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0x3ff]);
            }
            return item;
        }
    }
}
}   // namespace f4m_1407bea60

// @f4 0x1407beb20
namespace f4m_1407beb20 {
// Empty stub: performs no work and returns to the caller.
void __stdcall FUN_1407beb20() {}
}   // namespace f4m_1407beb20

// @f4 0x1407beb30
namespace f4m_1407beb30 {
extern "C" bool FUN_141b6e600(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void FUN_1407be420(void* self, void* arg2, void* arg3);

extern "C" void FUN_1407beb30(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!FUN_141b6e600(arg2, arg3, arg4, arg5)) {
        FUN_1407be420(self, arg2, arg5);
    }
}
}   // namespace f4m_1407beb30

// @f4 0x1407beba0
namespace f4m_1407beba0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t pad[0x18];
    QueueNode* next;
};

struct LockedQueue {
    long lock;
    uint32_t pad_04;
    QueueNode* head;
    QueueNode** tail;
};

// Pops the head of a lock-protected queue into *out; returns whether one was taken.
bool FUN_1407beba0(LockedQueue* queue, QueueNode** out)
{
    unsigned int spins = 0;
    while (_InterlockedCompareExchange(&queue->lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool popped;
    QueueNode* node = queue->head;
    if (node) {
        *out = node;
        queue->head = node->next;
        node->next = 0;
        popped = true;
        if (queue->head == 0)
            queue->tail = &queue->head;
    } else {
        popped = false;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0);
    return popped;
}
}   // namespace f4m_1407beba0

// @f4 0x1407bedd0
namespace f4m_1407bedd0 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString* string) throw();
void FUN_141b41e60(BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString() throw() { FUN_141b41ca0(this); }
    ~BSFixedString() throw() { FUN_141b41e60(this); }

    void* data;
};

struct SearchCursor;
void FUN_1407bcc70(SearchCursor* cursor) throw();

// The position part of a search, released by FUN_1407bcc70.
struct SearchCursor {
    SearchCursor() throw() : unk00(0), unk08(0), unk10(0), unk18(0) {}
    ~SearchCursor() throw() { FUN_1407bcc70(this); }

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Where a search through the entries has got to.
struct SearchState {
    SearchCursor cursor;
    BSFixedString name;
};

struct Entry;

struct EntryMap {
    Entry* FUN_1407beff0(uint32_t id, SearchState* state) throw();
};

struct Owner {
    bool FUN_1407bedd0(uint32_t id, bool flag);
    bool FUN_1407be8c0(Entry* entry, SearchState* state, bool flag) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    EntryMap entries;
};

// Goes through the entries with the given id until one of them is accepted. Returns whether there was any entry
// with that id.
bool Owner::FUN_1407bedd0(uint32_t id, bool flag)
{
    SearchState state;
    Entry* entry = entries.FUN_1407beff0(id, &state);
    bool found = entry != 0;
    if (found && !FUN_1407be8c0(entry, &state, flag)) {
        for (entry = entries.FUN_1407beff0(id, &state); entry; entry = entries.FUN_1407beff0(id, &state)) {
            if (FUN_1407be8c0(entry, &state, flag)) {
                break;
            }
        }
    }
    return found;
}
}   // namespace f4m_1407bedd0

// @f4 0x1407beed0
namespace f4m_1407beed0 {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry_1407beed0 {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest_1407beed0 {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest_1407beed0* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest_1407beed0** ppSlot;
    Entry_1407beed0* pEntry;
};

struct LightLock_1407beed0 {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock_1407beed0 {
    LightLock_1407beed0* pLock;
    explicit AutoLightLock_1407beed0(LightLock_1407beed0& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock_1407beed0() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs_1407beed0 {
    uint64_t data[2];
};

} // namespace BSResource

extern "C" {
void __fastcall FUN_1407bdd20(void* streamer, BSResource::StreamRequest_1407beed0** appDeadHead);
BSResource::StreamRequest_1407beed0* __fastcall FUN_1407c0ae0(void* streamer, const BSResource::Entry_1407beed0* entry);
BSResource::Entry_1407beed0* __fastcall FUN_1407bd4c0(void* streamer, BSResource::StreamRequest_1407beed0* req, BSResource::CArgs_1407beed0* dst);
BSResource::StreamRequest_1407beed0* __fastcall FUN_1407bb960(BSResource::StreamRequest_1407beed0* node);
void __fastcall FUN_1407bf920(BSResource::StreamRequest_1407beed0* node);
void __fastcall FUN_1407bf810(void* streamer, BSResource::StreamRequest_1407beed0*& arpDeadHead);
}



namespace BSResource {

struct Streamer_1407beed0 {
    uint8_t pad00[0x13400];
    LightLock_1407beed0 kLock;
    uint8_t padLock[0x8c];
    StreamRequest_1407beed0* pBestNode;
    StreamRequest_1407beed0* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry_1407beed0* PopMatchingEntry(const Entry_1407beed0* apEntry, CArgs_1407beed0& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x1407beed0
Entry_1407beed0* Streamer_1407beed0::PopMatchingEntry(const Entry_1407beed0* apEntry, CArgs_1407beed0& arArgs) {
    Entry_1407beed0* pResult = 0;
    StreamRequest_1407beed0* pDeadHead = 0;
    FUN_1407bdd20(this, &pDeadHead);
    {
        AutoLightLock_1407beed0 guard(kLock);
        StreamRequest_1407beed0* pReq = FUN_1407c0ae0(this, apEntry);
        if (pReq) {
            pResult = FUN_1407bd4c0(this, pReq, &arArgs);
            if (pReq == pBestNode) {
                pBestNode = FUN_1407bb960(pReq);
            }
            FUN_1407bf920(pReq);
            StreamRequest_1407beed0** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest_1407beed0* pOld = pDeadHead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pDeadHead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    FUN_1407bf810(this, pDeadHead);
    return pResult;
}

} // namespace BSResource
}   // namespace f4m_1407beed0
