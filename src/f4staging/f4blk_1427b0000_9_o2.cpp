// src/f4staging/f4blk_1427b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x1427b90e0
namespace f4m_1427b90e0 {
struct MemoryManager;
struct Triple
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct RecordHeader
{
    std::aligned_storage<0x18, 8>::type state;
};

struct Entry;
struct EntryStorage
{
    void* storageOwner;
    Entry* entries;
    uint32_t count;
};

struct ExtendedRecord
{
    RecordHeader header;
    EntryStorage entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
RecordHeader* FUN_141b6cfb0(RecordHeader* header, const Triple& coordinates);

ExtendedRecord* FUN_1427b90e0(const void*, const Triple& coordinates)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    ExtendedRecord* record = static_cast<ExtendedRecord*>(
        FUN_141b0efd0(&DAT_1438cc980, sizeof(ExtendedRecord), 0, false));
    if (record)
    {
        FUN_141b6cfb0(&record->header, coordinates);
        record->entries.storageOwner = 0;
        record->entries.entries = 0;
        record->entries.count = 0;
        return record;
    }
    return 0;
}
}   // namespace f4m_1427b90e0

// @f4 0x1427b9160
namespace f4m_1427b9160 {
void FUN_1427b9190(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_1427b9160(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_1427b9190(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1427b9160

// @f4 0x1427b9190
namespace f4m_1427b9190 {
struct FUN_1427b9190_Owner
{
    char  pad00[0x80];
    void* table;
};

void* FUN_1427b6bc0(void* table, void* key, void* create);
void* FUN_1427b87e0(void* table, void* key);
void* FUN_1427b6f50(void* table, void* key, void* args);
void  FUN_1427b9b20();
void  FUN_141b71700(void** name);
bool  FUN_141b72000(void* name, void* key);
void  FUN_141b715e0(void* name);
void  FUN_1403d5f70(void** slot, void* value);
int   FUN_1427b92d0(FUN_1427b9190_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int FUN_1427b9190(FUN_1427b9190_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = FUN_1427b6bc0(&owner->table, key, (void*)&FUN_1427b9b20);
    }
    else
    {
        entry = FUN_1427b87e0(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        FUN_141b71700(&name);
        if (FUN_141b72000(name, key))
        {
            void* args = &name;
            entry = FUN_1427b6f50(&owner->table, key, &args);
        }
        FUN_141b715e0(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        FUN_1403d5f70(slot, 0);
    return FUN_1427b92d0(owner, context, entry, slot, extra, create);
}
}   // namespace f4m_1427b9190

// @f4 0x1427b92a0
namespace f4m_1427b92a0 {
void FUN_1427b9190(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void FUN_1427b92a0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	FUN_1427b9190(auiArg0, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace f4m_1427b92a0

// @f4 0x1427b92d0
namespace f4m_1427b92d0 {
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
int FUN_1403d5f70(void* owner, Context* second);
void FUN_141b41ca0(BSFixedString* text);
void FUN_141b41e60(BSFixedString* text);
const char* FUN_141b41fe0(BSFixedString* text);
void FUN_1427b6540(RefCountedObject** slot, const char* name, void* extra, void* target);
void FUN_141b6dca0(Context* object);

int FUN_1427b92d0(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = FUN_141b6da10(first, name, second, &found, &state, flag);
    FUN_1403d5f70(owner, second);
    if (state == 1) {
        BSFixedString text;
        FUN_141b41ca0(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = FUN_141b41fe0(&text);
            }
        }
        FUN_1427b6540(&found, name, extra, &second->field_20);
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
}   // namespace f4m_1427b92d0

// @f4 0x1427b93f0
namespace f4m_1427b93f0 {
void FUN_1427b9d00(void *adjusted, void *value, bool flag);

void FUN_1427b93f0(void *object, void *value) {
  FUN_1427b9d00(static_cast<char *>(object) + 0x100, value, true);
}
}   // namespace f4m_1427b93f0

// @f4 0x1427b9400
namespace f4m_1427b9400 {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void FUN_1427bacb0(void*);

void FUN_1427b9400(Object* apArg1)
{
    FUN_1427bacb0(&apArg1->m200);
}
}   // namespace f4m_1427b9400

// @f4 0x1427b9500
namespace f4m_1427b9500 {
void FUN_1427b7380(void* arg0, void* arg1);

void FUN_1427b9500(void* base)
{
    char* p = (char*)base + 0x100;
    void* local = p;
    FUN_1427b7380((char*)p + 0x2600, &local);
}
}   // namespace f4m_1427b9500

// @f4 0x1427b9540
namespace f4m_1427b9540 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1427b6bc0(char* table, void* key, void (*callback)());
extern void FUN_1427b9b20();
extern void* FUN_1427b87e0(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_1427b6f50(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_1427b9540(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1427b6bc0(&owner->table, key, FUN_1427b9b20);
    } else {
        entry = FUN_1427b87e0(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_1427b6f50(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_1427b9540

// @f4 0x1427b9600
namespace f4m_1427b9600 {
extern unsigned char DAT_14671ed80[];
extern void* DAT_145975e20;
void* FUN_1427b7bb0(void*);

void FUN_1427b9600()
{
    if (DAT_145975e20 == 0)
    {
        DAT_145975e20 = FUN_1427b7bb0(DAT_14671ed80);
    }
}
}   // namespace f4m_1427b9600

// @f4 0x1427b9630
namespace f4m_1427b9630 {
extern unsigned char DAT_14671ed80[];
extern void* DAT_145975e20;
void* FUN_1427b7bb0(void*);

void FUN_1427b9630()
{
    if (DAT_145975e20 == 0)
    {
        DAT_145975e20 = FUN_1427b7bb0(DAT_14671ed80);
    }
}
}   // namespace f4m_1427b9630

// @f4 0x1427b9660
namespace f4m_1427b9660 {
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class M> class BSTSmartPointer {};
namespace BSPrecomputedVisibility { class CellVisibilityData; namespace BSVisDB { struct DBTraits {}; } }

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
            BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>,
            BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >,
    64> Traits_1427b9660;

extern "C" const Traits_1427b9660::StreamRequest DAT_1436cb040;

template <>
inline Traits_1427b9660::StreamRequestKey Traits_1427b9660::RBTNodeAccess::GetKey(const Traits_1427b9660::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&DAT_1436cb040);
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

// src: PC_PDB_2019 0x1427b9660
template <>
void BSTIntrusiveRBTree<
    Traits_1427b9660::StreamRequest,
    Traits_1427b9660::StreamRequestKey,
    Traits_1427b9660::RBTNodeAccess>::Insert(
    Traits_1427b9660::StreamRequest*& arpTreeRoot,
    Traits_1427b9660::StreamRequest* apInsertNode,
    Traits_1427b9660::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits_1427b9660::StreamRequest* pparent;
    Traits_1427b9660::StreamRequest* pcurrent = arpTreeRoot;
    const Traits_1427b9660::StreamRequestKey& insertKey = Traits_1427b9660::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits_1427b9660::StreamRequestKey& curKey = Traits_1427b9660::RBTNodeAccess::GetKey(pcurrent);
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
        Traits_1427b9660::StreamRequest* cur = apInsertNode;
        Traits_1427b9660::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits_1427b9660::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits_1427b9660::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits_1427b9660::StreamRequest* grandParent = Traits_1427b9660::RBTNodeAccess::GetParent(par);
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
}   // namespace f4m_1427b9660

// @f4 0x1427b9870
namespace f4m_1427b9870 {
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
};

extern BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits* g_145975e20;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDM::KillSDM()
{
    if (g_145975e20) {
        g_145975e20->~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
        g_145975e20 = nullptr;
    }
}
}   // namespace f4m_1427b9870

// @f4 0x1427b98a0
namespace f4m_1427b98a0 {
// BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
};

extern BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits* g_145975e20;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits>>>>
struct BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraitsSDMBase::KillSDM()
{
    if (g_145975e20) {
        g_145975e20->~BSResource_EntryDBBSPrecomputedVisibility_BSVisDB_DBTraits();
        g_145975e20 = nullptr;
    }
}
}   // namespace f4m_1427b98a0

// @f4 0x1427b9a70
namespace f4m_1427b9a70 {
// Lock-free ring of 128 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing1427b9a70 {
    void* slots[128];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer_1427b9a70(LockFreePointerRing1427b9a70* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0x7f];
    ring->slots[reserved & 0x7f] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0x7f]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace f4m_1427b9a70

// @f4 0x1427b9b20
namespace f4m_1427b9b20 {
// Does nothing (an empty override or callback).
void FUN_1427b9b20()
{
}
}   // namespace f4m_1427b9b20

// @f4 0x1427b9b30
namespace f4m_1427b9b30 {
void* FUN_1427b9b30(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1427b9b30

// @f4 0x1427b9b40
namespace f4m_1427b9b40 {
void* FUN_1427b9b40(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_1427b9b40

// @f4 0x1427b9d00
namespace f4m_1427b9d00 {
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    const char* data;
};

namespace BSPrecomputedVisibility
{
    class CellVisibilityData;
    namespace BSVisDB { struct DBTraits {}; }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* ptr;
};

namespace BSResource
{

struct EntryBase
{
    char pad[0x40];
};

struct EntryDBBaseUtil
{
    char pad[0x80];
};

template <class DB>
class EntryDB;

template <class DB, class Database>
struct EntryDBTraits
{
    struct CArgs
    {
        CArgs() {}
        void* unknown;
        BSFixedString name;
    };
};

template <class T, class CArgs>
class Entry : public EntryBase
{
public:
    T data;
};

template <class E, class DB>
class RHandleType
{
public:
    typedef E EntryType;
    E* pEntry;
};

template <class Handle, int N>
class Streamer
{
public:
    typedef typename Handle::EntryType EntryType;
    EntryType* PopRequestIfSameOrBetter(unsigned int aPriority,
        EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
        EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> >::CArgs& cargs) throw();
    char pad[0x2600];
};

typedef EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits,
    EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > Traits_1427b9d00;

typedef Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,
    BSTSmartPointerIntrusiveRefCount>, Traits_1427b9d00::CArgs> VisEntry;

typedef RHandleType<VisEntry, EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> > VisHandle;

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil
{
protected:
    bool PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) throw();

private:
    bool LoadEntryFromQueue(VisEntry* entry, const Traits_1427b9d00::CArgs& cargs, bool abSkipIfBusy) throw();

public:
    char ECache[0x80];
    Streamer<VisHandle, 64> EStreamer;
};

// src: PC_PDB_2019 0x1427b9d00
template <>
bool EntryDBBase<Traits_1427b9d00>::PopIfSameOrBetter(unsigned int aPriority, bool abSkipIfBusy) throw()
{
    Traits_1427b9d00::CArgs cargs;
    VisEntry* entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
    bool result = entry != 0;
    if (result)
    {
        if (!LoadEntryFromQueue(entry, cargs, abSkipIfBusy))
        {
            entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
            while (entry != 0)
            {
                if (LoadEntryFromQueue(entry, cargs, abSkipIfBusy))
                    break;
                entry = EStreamer.PopRequestIfSameOrBetter(aPriority, cargs);
            }
        }
    }
    return result;
}

}
}   // namespace f4m_1427b9d00

// @f4 0x1427b9fc0
namespace f4m_1427b9fc0 {
struct TrackedTreeObj_1427b9fc0 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_1427b9fc0 {
    uint64_t fields0[2];
    TaggedRBNode_1427b9fc0* left;
    TaggedRBNode_1427b9fc0* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_1427b9fc0* obj;

    TaggedRBNode_1427b9fc0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_1427b9fc0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_1427b9fc0 {
    uint8_t headerData[0x2490];
    TaggedRBNode_1427b9fc0* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_1427ba510(TaggedRBNode_1427b9fc0* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_1427b9fc0* PruneExpiredTreeNodes_1427b9fc0(RBTreeOwner_1427b9fc0* owner, TaggedRBNode_1427b9fc0** freeList) {
    TaggedRBNode_1427b9fc0* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_1427b9fc0* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_1427b9fc0* child = cur;
        TaggedRBNode_1427b9fc0* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_1427b9fc0* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_1427ba510(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_1427b9fc0
