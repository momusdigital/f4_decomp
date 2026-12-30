// Functions of shared/distantterrain/BGSTerrainUpdateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <type_traits>
#include "shared/Member18_Object.h"
#include "shared/PolymorphicObject.h"
#include "shared/QueuedObject.h"
#include "fields/BGSQueuedTerrainDowngrade.h"
#include "fields/BGSTerrainNode.h"
#include "types/BGSDistantObjectBlock.h"
#include "types/BGSQueuedTerrainUpdate.h"
#include "types/BGSTerrainChunk.h"
#include "types/BGSTerrainManager.h"
#include "types/BGSTerrainNode.h"
#include "enums/BGSTerrainUpdateType.h"

// @f4 0x1407c8530  shared/distantterrain/BGSTerrainUpdateManager.cpp:429
namespace ns_BGSQueuedTerrainUpgrade_ctor {
// addr: 0x1407c8530
// src: reasoned name, PC_PDB_2019 0x1407c8530, terrain upgrade request constructor

struct TerrainNode
{
    uint8_t pad00[0x30];
    TerrainNode* pChildren;
    uint8_t pad38[8];
    uint32_t uiNodeState;
    uint8_t pad44[4];
    int16_t sBaseCellX;
    int16_t sBaseCellY;
    uint8_t pad4c[4];
};

struct ChunkHandle
{
    void* pEntry;
};

extern void* BGSQueuedTerrainUpgrade_vftable[];

int BGSBtrDB_Request(ChunkHandle* apHandle, TerrainNode* apNode, int aiFlags, int16_t asX, int16_t asY);

struct QueuedTerrainUpgrade
{
    void** pVTable;
    TerrainNode* pNode;
    uint32_t uiState;
    uint8_t ucFlag;
    ChunkHandle aChunks[4];

    QueuedTerrainUpgrade(TerrainNode* apNode);
};

QueuedTerrainUpgrade::QueuedTerrainUpgrade(TerrainNode* apNode)
{
    ChunkHandle* pHandle = aChunks;
    ucFlag = 0;
    pVTable = BGSQueuedTerrainUpgrade_vftable;
    pHandle[0].pEntry = 0;
    pHandle[1].pEntry = 0;
    pHandle[2].pEntry = 0;
    pHandle[3].pEntry = 0;
    uiState = 1;
    pNode = apNode;
    for (int i = 0; i < 4; i++)
    {
        TerrainNode* pChild = apNode->pChildren ? &apNode->pChildren[i] : 0;
        BGSBtrDB_Request(&aChunks[i], pChild, (pChild->uiNodeState >> 21) & 0x3fc, pChild->sBaseCellX, pChild->sBaseCellY);
    }
}
}   // namespace ns_BGSQueuedTerrainUpgrade_ctor

// @f4 0x1407c8600  shared/distantterrain/BGSTerrainUpdateManager.cpp:446
// src: PC_PDB_2019 0x1407c8600

struct TESForm
{
    char cPad0[0xC];
    unsigned int uiFormFlags;    // 0xC
};

static bool IsReferenceForm(const TESForm* pForm)
{
    if (!pForm)
        return false;

    unsigned int uiType = pForm->uiFormFlags & 0x70000000;

    if (uiType != 0x30000000 && uiType != 0x40000000)
        return false;

    return true;
}

class FormList
{
public:
    char cPad0[0x18];
    TESForm* pForm18;    // 0x18
    TESForm* pForm20;    // 0x20
    TESForm* pForm28;    // 0x28
    TESForm* pForm30;    // 0x30

    bool AreAllReferences() const;
};

bool FormList::AreAllReferences() const
{
    if (!IsReferenceForm(this->pForm18))
        return false;

    if (!IsReferenceForm(this->pForm20))
        return false;

    if (!IsReferenceForm(this->pForm28))
        return false;

    if (!IsReferenceForm(this->pForm30))
        return false;

    return true;
}

// @f4 0x1407c8680  shared/distantterrain/BGSTerrainUpdateManager.cpp:455
namespace ns_BGSQueuedTerrainUpgrade_Perform {

namespace BGSBtrDB {
struct DBTraits;
}

namespace BSResource {
struct EntryBase {
    char opaque[0x20];
};

class EntryDBBaseUtil {
public:
    static bool ReleaseEntryAction(EntryBase*);
};

template <class Traits> class EntryDB;
template <class Traits, class Database> struct EntryDBTraits {
    struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {
public:
    T data;
};
template <class T> class EntryQueue {
public:
    void Push(T*);
    uint32_t lock;
    T* head;
    T** tail;
};
}

typedef BSResource::EntryDB<BGSBtrDB::DBTraits> TerrainDB;
typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, TerrainDB>::CArgs> TerrainEntry;

namespace BSResource {
template <> class EntryDB<BGSBtrDB::DBTraits> {
public:
    char prefix[0x13700];
    EntryQueue<TerrainEntry> releaseQueues[128];
    volatile unsigned int releaseIndex;

    EntryQueue<TerrainEntry>& GetQueue(unsigned int index)
    {
        return releaseQueues[index & 127];
    }

    void Release(TerrainEntry* entry)
    {
        if (EntryDBBaseUtil::ReleaseEntryAction(entry))
            GetQueue(releaseIndex + 127).Push(entry);
    }
};
}

extern TerrainDB* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource {
template <class T, class Database> class RHandleType {
public:
    T* entry;

    void Take(RHandleType& other)
    {
        T* incoming = other.entry;
        T* old = entry;
        if (incoming != old) {
            other.entry = 0;
            entry = incoming;
            if (old)
                BSTSingletonSDMBase_pinstanceS_BGSBtrDB->Release(old);
        }
    }
};
}

typedef BSResource::RHandleType<TerrainEntry, TerrainDB> TerrainHandle;

class BGSTerrainNode {
public:
    enum CONTENT_TYPE { kTerrain = 1 };
    void UnloadData(CONTENT_TYPE);
    char prefix[8];
    TerrainHandle chunk;
    char middle[0x20];
    BGSTerrainNode* children;
    char beforeFlags[8];
    unsigned int flags;
    char suffix[12];
};

class BGSQueuedTerrainUpdate {
public:
    virtual void Perform() = 0;
    BGSTerrainNode* node;
    char tail[8];
};

class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
public:
    virtual void Perform();
    TerrainHandle NewChunks[4];
};

// src: PC_PDB_2019 0x1407c8680
void BGSQueuedTerrainUpgrade::Perform()
{
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->children ? &node->children[i] : 0;
        NewChunks[i].entry->data->Attach();
        child->chunk.Take(NewChunks[i]);
        child->flags &= ~0x1Au;
        child->flags |= 4;
    }
    node->UnloadData(BGSTerrainNode::kTerrain);
    BGSTerrainNode* parent = node;
    parent->flags &= ~0x16u;
    parent->flags |= 8;
}
}   // namespace ns_BGSQueuedTerrainUpgrade_Perform

// @f4 0x1407c8780  shared/distantterrain/BGSTerrainUpdateManager.cpp:500
namespace ns_BGSQueuedTerrainUpgrade_Cancel {
struct DeferredResource;
struct RetirementList
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct RetirementBuckets
{
    RetirementList buckets[128];
    volatile uint32_t currentBucket;
};

struct ResourceRetirementManager
{
    uint8_t managerState[0x13700];
    RetirementBuckets retirement;

    RetirementBuckets& Releases() { return retirement; }
};

extern ResourceRetirementManager* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(DeferredResource* resource);
void BSResource_EntryQueue_Push_BGSTerrainChunk(RetirementList* bucket, DeferredResource* resource);

class BGSTerrainNode;
struct BGSQueuedTerrainUpgrade
{
    void* dispatch;
    BGSTerrainNode* pNode;
    uint32_t eContentType;
    bool bCancelled;
    DeferredResource* resources[4];

    void BGSQueuedTerrainUpgrade_Cancel();
};

void BGSQueuedTerrainUpgrade::BGSQueuedTerrainUpgrade_Cancel()
{
    DeferredResource** slot = resources;
    size_t remaining = 4;
    do
    {
        DeferredResource* resource = *slot;
        if (resource)
        {
            *slot = 0;
            ResourceRetirementManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
            {
                RetirementBuckets& releases = manager->Releases();
                uint32_t previous = releases.currentBucket + 127;
                previous &= 127;
                BSResource_EntryQueue_Push_BGSTerrainChunk(&releases.buckets[previous], resource);
            }
        }
        ++slot;
    } while (--remaining);
    bCancelled = true;
}
}   // namespace ns_BGSQueuedTerrainUpgrade_Cancel

// @f4 0x1407c8870  shared/distantterrain/BGSTerrainUpdateManager.cpp:371
namespace ns_BGSQueuedTerrainDowngrade_ctor {
extern "C" uint8_t BGSQueuedTerrainDowngrade_vftable[];
void BGSBtrDB_Request(uint64_t, uint64_t, uint32_t, uint64_t, uint16_t);

uint64_t * BGSQueuedTerrainDowngrade_ctor(uint64_t *self, int64_t apNode)
{
  *(uint8_t *)&((fields::BGSQueuedTerrainDowngrade *)self)->bCancelled = 0;
  *self = (uint64_t)BGSQueuedTerrainDowngrade_vftable;
  self[3] = 0;
  *(uint32_t *)(self + 2) = 1;
  self[1] = apNode;
  BGSBtrDB_Request((uint64_t)(self + 3), (uint64_t)(apNode), (uint32_t)(((fields::BGSTerrainNode *)apNode)->uiNodeState >> 0x15 & 0x3fc), (uint64_t)(*(uint16_t *)&((fields::BGSTerrainNode *)apNode)->sBaseCellX), (uint64_t)(*(uint16_t *)&((fields::BGSTerrainNode *)apNode)->sBaseCellY));
  return self;
}
}   // namespace ns_BGSQueuedTerrainDowngrade_ctor

// @f4 0x1407c88d0  shared/distantterrain/BGSTerrainUpdateManager.cpp:383
namespace ns_BGSQueuedTerrainDowngrade_QReady {
// Tests whether the queued task is in either of its two downgrade states (bits 28-30 of its state word).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; field names are our own words.
struct QueuedTask
{
    uint8_t unknown000[0xC];
    uint32_t state;
};

// src: RTTI (BGSQueuedTerrainDowngrade)
class BGSQueuedTerrainDowngrade
{
public:
    bool QReady() const;

    uint8_t unknown000[0x18];
    QueuedTask* task;
};

bool BGSQueuedTerrainDowngrade::QReady() const
{
    bool result = false;
    if (task) {
        const uint32_t step = task->state & 0x70000000;
        result = step == 0x30000000 || step == 0x40000000;
    }
    return result;
}
}   // namespace ns_BGSQueuedTerrainDowngrade_QReady

// @f4 0x1407c8900  shared/distantterrain/BGSTerrainUpdateManager.cpp:389
namespace ns_BGSQueuedTerrainDowngrade_Perform {
struct BGSTerrainNode
{
    uint8_t data[0x50];
};

struct Terrain
{
    uint8_t pad[8];
    uint8_t part[0x38];     // 0x8
    uint32_t flags;         // 0x40
    uint8_t pad2[0xc];
    BGSTerrainNode* cells;            // 0x30 overlaps? see below
};

struct Inner
{
    uint8_t pad[0x30];
    BGSTerrainNode* cells;            // 0x30
    uint8_t pad2[8];
    uint32_t flags;         // 0x40
};

struct Owner
{
    uint8_t pad[0x20];
    void* handle;           // 0x20
};

struct BGSQueuedTerrainDowngrade
{
    uint8_t pad[8];
    Inner* inner;           // 0x8
    uint8_t pad2[8];
    Owner* owner;           // 0x18
};

void BGSTerrainChunk_Attach(void* handle);
void BSResource_RHandleType_operator_assign_BGSTerrainChunk_BGSTerrainUpdateManager(void* inner, void* owner);
void BGSTerrainNode_UnloadDataRecurse(BGSTerrainNode* cell, int arg);

void BGSQueuedTerrainDowngrade_Perform(BGSQueuedTerrainDowngrade* self)
{
    BGSTerrainChunk_Attach(self->owner->handle);
    BSResource_RHandleType_operator_assign_BGSTerrainChunk_BGSTerrainUpdateManager((uint8_t*)self->inner + 8, &self->owner);
    Inner* inner = self->inner;
    inner->flags &= 0xffffffe5;
    inner->flags |= 4;
    for (uint32_t i = 0; i < 4; ++i)
    {
        BGSTerrainNode* cells = self->inner->cells;
        BGSTerrainNode_UnloadDataRecurse(cells ? &cells[i] : 0, ::BGSTerrainNode::LAND);
    }
}
}   // namespace ns_BGSQueuedTerrainDowngrade_Perform

// @f4 0x1407c8980  shared/distantterrain/BGSTerrainUpdateManager.cpp:422
namespace ns_BGSQueuedTerrainDowngrade_Cancel {
struct BGSQueuedTerrainDowngrade;

struct BGSQueuedTerrainDowngrade
{
	char pad00[0x14];
	unsigned char u14;
	char pad15[0x3];
	Member18_Object k18;
};

unsigned __int64 BSResource_RHandleType_operator_assign_BGSTerrainChunk(void*, unsigned int);

void BGSQueuedTerrainDowngrade_Cancel(BGSQueuedTerrainDowngrade* apThis)
{
	unsigned __int64 bGSTerrainChunk = BSResource_RHandleType_operator_assign_BGSTerrainChunk(&apThis->k18, 0);
	unsigned __int64 v0 = bGSTerrainChunk;
	apThis->u14 = 1;
}
}   // namespace ns_BGSQueuedTerrainDowngrade_Cancel

// @f4 0x1407c8a00  shared/distantterrain/BGSTerrainUpdateManager.cpp:331
// The load task holding the object.  src: RTTI (BGSQueuedTerrainInitialLoad)
struct QueuedTerrainInitialLoad {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedTerrainInitialLoad, virtual function slot 1)
char BGSQueuedTerrainInitialLoad_QReady(QueuedTerrainInitialLoad* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}

// @f4 0x1407c8a30  shared/distantterrain/BGSTerrainUpdateManager.cpp:355
namespace ns_BGSQueuedTerrainInitialLoad_Perform {
uint64_t BGSTerrainChunk_Attach(uint64_t);
uint64_t BSResource_RHandleType_operator_assign_BGSTerrainChunk_BGSTerrainUpdateManager(uint64_t, uint64_t);

void BGSQueuedTerrainInitialLoad_Perform(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x18);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(value131 + 0x20);
    BGSTerrainChunk_Attach(value171);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    BSResource_RHandleType_operator_assign_BGSTerrainChunk_BGSTerrainUpdateManager((value261 + 8), self + 0x18);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint32_t*>(value431 + 0x40) = (*reinterpret_cast<const uint32_t*>(value431 + 0x40) & 0xffffffe5u);
    *reinterpret_cast<uint32_t*>(value431 + 0x40) = (*reinterpret_cast<const uint32_t*>(value431 + 0x40) | 4);
    const uint64_t value551 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value551 + 0x38);
    if (value591 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value591;
        for (;;) {
            const uint32_t value681 = *reinterpret_cast<const uint32_t*>(loopValue1 + 0x40);
            if ((static_cast<uint8_t>((value681 >> 1)) & 1) == 0) {
                return;
            } else {
                *reinterpret_cast<uint32_t*>(loopValue1 + 0x40) = ((value681 & 0xffffffe9u) | 8);
                const uint64_t value891 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x38);
                loopValue1 = value891;
                if (loopValue1 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace ns_BGSQueuedTerrainInitialLoad_Perform

// @f4 0x1407c8b00  shared/distantterrain/BGSTerrainUpdateManager.cpp:624
namespace ns_BGSQueuedObjectUpgrade_ctor {
// src: PC_PDB_2019 0x1407c8b00
// Stand-ins for the resource handles and node types used by the upgrade queue.

class BGSTerrainNode;

namespace BSResource {
    enum ErrorCode {
        kError_Success = 1
    };

    template<class Traits> class EntryDB {};
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
    template<class T, class Args> class Entry {};

    template<class E, class DB> class RHandleType {
    public:
        RHandleType() : handle(nullptr) {}
        void* handle;
    };
}

namespace BGSBtoDB {
    struct DBTraits {};
}

typedef BSResource::RHandleType<
    BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BSResource::EntryDB<BGSBtoDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BGSBtoDB::DBTraits> > ObjectBlockHandle;

namespace BGSBtoDB {
    BSResource::ErrorCode Request(ObjectBlockHandle& aResult, BGSTerrainNode* apNode, int aCell, short aX, short aY);
}

class BGSTerrainNode {
public:
    union NodeState {
        uint32_t uiValue;
        struct {
            uint32_t uiUnused0 : 5;
            uint32_t uiContent : 3;
            uint32_t bObjectRequested : 1;
            uint32_t uiUnused9 : 23;
        };
    };

    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    NodeState uiNodeState;
    uint32_t uiNodeNumber;
    uint16_t sBaseCellX;
    uint16_t sBaseCellY;
    float fFade;
};

class BGSQueuedObjectUpgrade {
public:
    BGSQueuedObjectUpgrade(BGSTerrainNode* apNode);
    virtual bool CheckValid() = 0;
    virtual void Perform() = 0;
    virtual void Cancel() = 0;

protected:
    BGSTerrainNode* pNode;
    uint32_t uiType;
    bool bInvalid;
    ObjectBlockHandle NewBlocks[4];
    bool bBlockExists[4];
};

// src: PC_PDB_2019 0x1407c8b00
BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade(BGSTerrainNode* apNode) : bInvalid(false), NewBlocks()
{
    uiType = 2;
    pNode = apNode;

    for (uint32_t i = 0; i < 4; ++i) {
        BGSTerrainNode* child = apNode->pChildren ? apNode->pChildren + i : nullptr;
        uint32_t state = child->uiNodeState.uiValue;
        bool requested = child->uiNodeState.bObjectRequested != 0;
        if (requested)
            continue;
        uint16_t cellX = child->sBaseCellX;
        uint16_t cellY = child->sBaseCellY;
        BSResource::ErrorCode result = BGSBtoDB::Request(NewBlocks[i], child,
                                                         static_cast<int>((state >> 21) & 0x3fc),
                                                         static_cast<short>(cellX),
                                                         static_cast<short>(cellY));
        bool failed = result != BSResource::kError_Success;
        bBlockExists[i] = failed;
        if (failed)
            continue;
        child->uiNodeState.uiContent = 0;
        child->uiNodeState.bObjectRequested = 1;
    }

    if (!bBlockExists[0] && !bBlockExists[1] && !bBlockExists[2] && !bBlockExists[3])
        bInvalid = true;
}
}   // namespace ns_BGSQueuedObjectUpgrade_ctor

// @f4 0x1407c8c10  shared/distantterrain/BGSTerrainUpdateManager.cpp:647
namespace ns_BGSQueuedObjectUpgrade_QReady {
struct Entry {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;

    bool IsReady() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }
};

struct BGSQueuedObjectUpgrade {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Entry* entries[4];
    bool used[4];

    bool IsSlotReady(int slot) const { return !used[slot] || (entries[slot] && entries[slot]->IsReady()); }
    bool BGSQueuedObjectUpgrade_QReady() const;
};

// True when every used slot holds an entry in a ready state.
bool BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade_QReady() const
{
    return IsSlotReady(0) && IsSlotReady(1) && IsSlotReady(2) && IsSlotReady(3);
}
}   // namespace ns_BGSQueuedObjectUpgrade_QReady

// @f4 0x1407c8cb0  shared/distantterrain/BGSTerrainUpdateManager.cpp:656
namespace ns_BGSQueuedObjectUpgrade_Perform {
// src: PC_PDB_2019 0x1407c8cb0
// BGSQueuedObjectUpgrade::Perform (Shared/DistantTerrain/BGSTerrainUpdateManager.cpp)
//
// For each of the four new object blocks that has finished loading: attach the
// block, hand its handle over to the matching child terrain node, update that
// child's flags and start its fade. Then start the fade of the node itself.

class BGSDistantObjectBlock
{
public:
    void Attach();
};

namespace BSResource
{
    struct EntryBase
    {
        enum
        {
            STATE_MASK   = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY  = 0x40000000
        };

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a
        // volatile; with a plain member the handle is not read again after the
        // state test.
        volatile unsigned int uiCtrl;   // 0x0c
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// BSResource::Entry<BGSDistantObjectBlock*, ...>: a database entry and its block.
struct BtoEntry : BSResource::EntryBase
{
    unsigned char          pad_10[0x10];
    BGSDistantObjectBlock* pData;      // 0x20
};

// One of the queues the object block database parks released entries in.
struct BtoEntryQueue
{
    void* pHead;   // 0x00
    void* pTail;   // 0x08
    void* pLock;   // 0x10
};

void BSResource_EntryQueue_Push_BGSDistantObjectBlock(BtoEntryQueue* apQueue, BSResource::EntryBase* apEntry);   // BSResource::EntryQueue<...>::Push

// The database's ring of release queues and the index of the one in use.
struct BtoEntryQueueRing
{
    enum { QUEUE_COUNT = 128 };

    // A released entry goes on the queue before the current one.
    void PushReleased(BSResource::EntryBase* apEntry)
    {
        // Q14: the un-wrapped index is given a second use (the range hint), which
        // keeps the add and the wrap as two separate steps.
        unsigned int uiIndex = uiCurrentQueue + (QUEUE_COUNT - 1);
        __assume(uiIndex < 2 * QUEUE_COUNT);
        BSResource_EntryQueue_Push_BGSDistantObjectBlock(&aQueues[uiIndex % QUEUE_COUNT], apEntry);
    }

    BtoEntryQueue aQueues[QUEUE_COUNT];   // 0x000
    unsigned int  uiCurrentQueue;         // 0xc00
};

// BSResource::EntryDB<BGSBtoDB::DBTraits>, as far as this function uses it.
struct BtoEntryDB
{
    unsigned char     pad_00000[0x14700];
    BtoEntryQueueRing kReleaseQueues;     // 0x14700
};

extern BtoEntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;   // BSResource::EntryDB<BGSBtoDB::DBTraits> instance pointer

// BSResource::RHandleType<Entry<BGSDistantObjectBlock*>, EntryDB<BGSBtoDB::DBTraits>>:
// a counted reference to an object block database entry.
class BtoHandle
{
public:
    static void Release(BSResource::EntryBase* apEntry)
    {
        BtoEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry))
            pDB->kReleaseQueues.PushReleased(apEntry);
    }

    // Hands this handle's entry over to arTarget and leaves this one empty.
    void MoveTo(BtoHandle& arTarget)
    {
        BtoEntry* pNew = pEntry;
        BtoEntry* pOld = arTarget.pEntry;
        if (pNew != pOld)
        {
            pEntry = 0;
            arTarget.pEntry = pNew;
            if (pOld)
                Release(pOld);
        }
    }

    bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    BtoEntry* QEntry() const { return pEntry; }

    BtoEntry* pEntry;   // 0x0
};

class BGSTerrainNode
{
public:
    enum NodeState
    {
        NODE_STATE_8000  = 0x8000,
        NODE_STATE_20000 = 0x20000
    };

    void StartFade(NodeState aeState);

    BGSTerrainNode* GetChild(unsigned int auiIndex) { return pChildren ? &pChildren[auiIndex] : 0; }

    unsigned char   pad_00[0x10];
    BtoHandle       hObjects;      // 0x10
    unsigned char   pad_18[0x18];
    BGSTerrainNode* pChildren;     // 0x30
    unsigned char   pad_38[0x8];
    unsigned int    uiFlags;       // 0x40
    unsigned char   pad_44[0xc];
};

class BGSQueuedTerrainUpdate
{
public:
    virtual void Perform() = 0;

    BGSTerrainNode* pNode;        // 0x08
    void*           pUnknown10;   // 0x10
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate
{
public:
    virtual void Perform();

    BtoHandle NewBlocks[4];      // 0x18
    bool      bBlockExists[4];   // 0x38
};

void BGSQueuedObjectUpgrade::Perform()
{
    for (unsigned int i = 0; i < 4; ++i)
    {
        if (NewBlocks[i].IsLoaded())
        {
            BGSTerrainNode* pChild = pNode->GetChild(i);
            NewBlocks[i].QEntry()->pData->Attach();
            NewBlocks[i].MoveTo(pChild->hObjects);
            pChild->uiFlags &= ~0x160;
            pChild->uiFlags |= 0x80;
            pChild->StartFade(BGSTerrainNode::NODE_STATE_8000);
        }
    }
    pNode->StartFade(BGSTerrainNode::NODE_STATE_20000);
}
}   // namespace ns_BGSQueuedObjectUpgrade_Perform

// @f4 0x1407c8de0  shared/distantterrain/BGSTerrainUpdateManager.cpp:704

namespace BGSBtoDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BGSBtoDB::DBTraits> BtoDB;
typedef BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BtoDB>::CArgs> BtoEntry;

namespace BSResource {
    template <> class EntryDB<BGSBtoDB::DBTraits> {
    public:
        uint8_t unk000[0x14700];
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    };
}

extern "C" BtoDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;

        void Release() {
            T* pOld = pEntry;
            if (pOld) {
                pEntry = 0;
                DB* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pOld))
                    pDB->ReleaseQueue.Push(pOld);
            }
        }
    };
}


class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate {
public:
    BSResource::RHandleType<BtoEntry, BtoDB> NewBlocks[4];
    bool bBlockExists[4];

    virtual void Cancel();
};

// src: PC_PDB_2019 0x1407c8de0
void BGSQueuedObjectUpgrade::Cancel() {
    for (int i = 0; i < 4; ++i)
        NewBlocks[i].Release();
    bCancelled = true;
}

// @f4 0x1407c8f40  shared/distantterrain/BGSTerrainUpdateManager.cpp:576
// The downgrade task holding the object.  src: RTTI (BGSQueuedObjectDowngrade)
struct QueuedObjectDowngrade {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedObjectDowngrade, virtual function slot 1)
char BGSQueuedObjectDowngrade_QReady(QueuedObjectDowngrade* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}

// @f4 0x1407c8f70  shared/distantterrain/BGSTerrainUpdateManager.cpp:582
namespace ns_BGSQueuedObjectDowngrade_Perform {
struct BGSTerrainNode { char pad[0x50]; };

struct Target
{
    char pad00[0x10];
    char sub10[0x20];
    BGSTerrainNode* elems;   // 0x30
    char pad38[8];
    uint32_t flags;          // 0x40
};

struct Holder
{
    char pad00[0x20];
    void* handle;            // 0x20
};

void BGSDistantObjectBlock_Attach(void* p);
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager(void* a, void* b);
void BGSTerrainNode_StartFade(void* a, uint32_t b);
void BGSTerrainNode_StartFadeRecurse(void* a, uint32_t b);

class BGSQueuedObjectDowngrade
{
public:
    virtual void Slot0();
    virtual void QReady();
    virtual void Perform();

    Target* target;    // 0x08
    char pad10[8];
    Holder* holder;    // 0x18
};

void BGSQueuedObjectDowngrade::Perform()
{
    BGSDistantObjectBlock_Attach(holder->handle);
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager(&target->sub10, &holder);
    Target* t = target;
    t->flags &= 0xfffffe9f;
    t->flags |= 0x80;
    BGSTerrainNode_StartFade(target, ::BGSTerrainNode::FADE_IN);
    for (uint32_t i = 0; i < 4; ++i) {
        BGSTerrainNode* e = target->elems;
        BGSTerrainNode_StartFadeRecurse(e ? &e[i] : 0, ::BGSTerrainNode::FADE_OUT_UNLOAD);
    }
}
}   // namespace ns_BGSQueuedObjectDowngrade_Perform

// @f4 0x1407c9000  shared/distantterrain/BGSTerrainUpdateManager.cpp:617
namespace ns_BGSQueuedObjectDowngrade_Cancel {
struct BGSQueuedObjectDowngrade;

struct BGSQueuedObjectDowngrade
{
	char pad00[0x14];
	unsigned char bCancelled;
	char pad15[0x3];
	Member18_Object k18;
};

unsigned __int64 BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(void*, unsigned int);

void BGSQueuedObjectDowngrade_Cancel(BGSQueuedObjectDowngrade* apThis)
{
	unsigned __int64 bGSDistantObjectBlock = BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(&apThis->k18, 0);
	unsigned __int64 v0 = bGSDistantObjectBlock;
	apThis->bCancelled = 1;
}
}   // namespace ns_BGSQueuedObjectDowngrade_Cancel

// @f4 0x1407c9080  shared/distantterrain/BGSTerrainUpdateManager.cpp:522
// The initial-load task holding the object.  src: RTTI (BGSQueuedObjectInitialLoad)
struct QueuedObjectInitialLoad {
    uint8_t m_pad00[0x18];
    QueuedObject* m_pObject18;   // +0x18
};

// Tells whether the held object is in one of the two ready states.
// src: RTTI (BGSQueuedObjectInitialLoad, virtual function slot 1)
char BGSQueuedObjectInitialLoad_QReady(QueuedObjectInitialLoad* self)
{
    QueuedObject* pObject = self->m_pObject18;
    if (pObject != NULL)
    {
        uint32_t uState = pObject->m_uFlags0c & 0x70000000;
        return (char)(uState == 0x30000000 || uState == 0x40000000);
    }

    return (char)(uintptr_t)pObject;
}

// @f4 0x1407c90b0  shared/distantterrain/BGSTerrainUpdateManager.cpp:546
namespace ns_BGSQueuedObjectInitialLoad_Perform {
uint64_t BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager(uint64_t, uint64_t);
uint64_t BGSDistantObjectBlock_Attach(uint64_t);
uint64_t BGSTerrainNode_StartFade(uint64_t, uint32_t);

void BGSQueuedObjectInitialLoad_Perform(uint64_t self)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager((value131 + 16), self + 0x18);
    const uint64_t value261 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint32_t*>(value261 + 0x40) = (*reinterpret_cast<const uint32_t*>(value261 + 0x40) & 0xfffffe9fu);
    *reinterpret_cast<uint32_t*>(value261 + 0x40) = (*reinterpret_cast<const uint32_t*>(value261 + 0x40) | 0x80);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value441 + 0x10);
    const uint64_t value521 = *reinterpret_cast<const uint64_t*>(value481 + 0x20);
    BGSDistantObjectBlock_Attach(value521);
    const uint64_t value611 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    BGSTerrainNode_StartFade(value611, BGSTerrainNode::FADE_IN);
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value751 + 0x38);
    if (value791 == 0) {
        return;
    } else {
        uint64_t loopValue1 = value791;
        for (;;) {
            const uint32_t value961 = *reinterpret_cast<const uint32_t*>(loopValue1 + 0x40);
            if ((static_cast<uint8_t>((value961 >> 5)) & 1) == 0) {
                return;
            } else {
                *reinterpret_cast<uint32_t*>(loopValue1 + 0x40) = ((value961 & 0xfffffe5fu) | 0x40);
                const uint64_t value1201 = *reinterpret_cast<const uint64_t*>(loopValue1 + 0x38);
                loopValue1 = value1201;
                if (loopValue1 != 0) {
                    continue;
                } else {
                    return;
                }
            }
        }
    }
}
}   // namespace ns_BGSQueuedObjectInitialLoad_Perform

// @f4 0x1407c91a0  shared/distantterrain/BGSTerrainUpdateManager.cpp:23
bool BGSTerrainUpdateManager_RequestTerrainExistence(void* a, void* b, int* c);
bool BGSTerrainUpdateManager_RequestObjectExistence(void* a, void* b, int* c);

bool BGSTerrainUpdateManager_RequestExistence(void* a, void* b, int* c)
{
    int kind = *c;
    if (kind == 1)
    {
        return BGSTerrainUpdateManager_RequestTerrainExistence(a, b, c);
    }
    if (kind == 2)
    {
        return BGSTerrainUpdateManager_RequestObjectExistence(a, b, c);
    }
    return false;
}

// @f4 0x1407c91c0  shared/distantterrain/BGSTerrainUpdateManager.cpp:232
struct Item
{
    virtual void unk00(int flags) = 0;
    virtual bool unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20() = 0;
};

struct Container
{
    Item** items;
    uint8_t unk08[8];
    BSTArrayBase base;
};

extern void* tes_2;

void TES_InitDistantTextureBlending(void* target);

void BGSTerrainUpdateManager_ProcessUpdates(Container* container)
{
    bool changed = false;
    uint32_t i = 0;
    while (i < container->base.size)
    {
        Item* item = container->items[i];
        if (!item->unk18())
        {
            item->unk20();
        }
        else if (item->unk08())
        {
            item->unk10();
            changed = true;
        }
        else
        {
            ++i;
            continue;
        }

        Item* current = container->items[i];
        if (current != 0)
            current->unk00(1);

        uint32_t size = container->base.size;
        if (size == 1)
        {
            if (container->items != 0)
                container->base.size = 0;
        }
        else
        {
            container->base.MoveItems(container->items, i, i + 1, size - i - 1, 8);
            --container->base.size;
        }
    }

    if (changed)
        TES_InitDistantTextureBlending(tes_2);
}

// @f4 0x1407c92d0  shared/distantterrain/BGSTerrainUpdateManager.cpp:286
// An array element with a virtual release entry point.  src: reasoned name
struct Element {
    virtual void DeleteThis(int32_t freeMemory);
};

// The heap-backed array of element pointers.  src: reasoned name
struct ElementArray {
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// Releases every element and frees the array's block.  src: reasoned name
void ReleaseAll(ElementArray* self)
{
    for (uint32_t i = 0; i < self->base.size; ++i) {
        Element* element = ((Element**)self->allocator.data)[i];
        if (element != NULL)
            element->DeleteThis(1);
    }

    if (self->allocator.data != NULL) {
        self->allocator.Deallocate();
        self->base.size = 0;
    }
}

// @f4 0x1407c9330  shared/distantterrain/BGSTerrainUpdateManager.cpp:36
namespace ns_BGSTerrainUpdateManager_RequestTerrainExistence {
class BGSTerrainChunk;
class BGSTerrainNode;
namespace BGSBtrDB {
struct DBTraits;
}
namespace BSResource {
struct EntryBase {
  unsigned long long key;
  unsigned flags, state;
};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits {
  struct CArgs;
};
template <class T, class Args> class Entry : public EntryBase {};
template <class T> class EntryQueue {
  unsigned lock;
  T *head;
  T **tail;

public:
  void Push(T *apEntry) throw();
};
template <class T, unsigned Count> struct EntryBucketQueue {
  EntryQueue<T> Buckets[Count];
  volatile unsigned uiStep;
  void PushAbsolute(T *apEntry, unsigned step) {
    Buckets[step % Count].Push(apEntry);
  }
  void Push(T *apEntry, unsigned auiStepDelay) {
    PushAbsolute(apEntry, uiStep + auiStepDelay);
  }
};
typedef EntryDB<BGSBtrDB::DBTraits> BtrDB;
typedef Entry<BGSTerrainChunk *,
              EntryDBTraits<BGSBtrDB::DBTraits, BtrDB>::CArgs>
    BtrEntry;
template <> class EntryDB<BGSBtrDB::DBTraits> {
public:
  char dbHeader[0x100];
  struct Cache {
    char table[0x13600];
    EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
    void Flush();
  } cache;
  static EntryDB *Instance();
};
} // namespace BSResource
extern BSResource::BtrDB *BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
inline BSResource::BtrDB *BSResource::BtrDB::Instance() {
  return BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
}
namespace BSResource {
template <class T, class DB> class RHandleType {
public:
  T *pEntry;
  RHandleType() : pEntry(0) {}
  ~RHandleType() throw() { Release(pEntry); }
  void Take(RHandleType &other) {
    T *old = pEntry;
    if (other.pEntry != old) {
      T *incoming = other.pEntry;
      other.pEntry = 0;
      pEntry = incoming;
      Release(old);
    }
  }
  static void Release(T *entry) {
    if (entry) {
      DB *db = DB::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->cache.ReleaseQueue.Push(entry, 127);
    }
  }
};
} // namespace BSResource

typedef BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB>
    TerrainHandle;
class BGSTerrainManager {
public:
  bool bMapMode;
  class TESWorldSpace *pWorld;
  BGSTerrainNode *pRootNode;
  short sMinCellX, sMinCellY;
  unsigned iMaxLevel;
};
class BGSTerrainNode {
public:
  enum CONTENT_TYPE { Terrain = 1 };
  BGSTerrainManager *pManager;
  TerrainHandle ChunkHandle;
  void *BlockHandle, *TreeHandle, *MapChunkHandle, *MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  bool stateBit(unsigned bit) const { return ((uiNodeState >> bit) & 1) != 0; }
  unsigned level() const { return (uiNodeState >> 21) & 0x3fc; }
  void UnloadDataRecurse(CONTENT_TYPE);
  void UnloadData(CONTENT_TYPE);
};
class BGSQueuedTerrainUpdate {
public:
  virtual ~BGSQueuedTerrainUpdate();
  virtual bool QReady();
  virtual void Perform();
  virtual bool CheckValid();
  virtual void Cancel();
  virtual unsigned QUpdateType();
  BGSTerrainNode *pNode;
  unsigned contentType;
  bool canceled;
  BGSQueuedTerrainUpdate() : canceled(false) {}
};
class BGSQueuedTerrainUpgrade : public BGSQueuedTerrainUpdate {
  TerrainHandle NewChunks[4];

public:
  BGSQueuedTerrainUpgrade(BGSTerrainNode *);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BGSQueuedTerrainDowngrade : public BGSQueuedTerrainUpdate {
  TerrainHandle NewChunk;

public:
  BGSQueuedTerrainDowngrade(BGSTerrainNode *);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
  TerrainHandle NewChunk;
  BGSQueuedTerrainInitialLoad(BGSTerrainNode *node) {
    contentType = 1;
    pNode = node;
  }
  virtual ~BGSQueuedTerrainInitialLoad();
  virtual bool QReady();
  virtual void Perform();
  virtual bool CheckValid();
  virtual void Cancel();
  virtual unsigned QUpdateType();
};
template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
  T operator[](unsigned i) const {
    return static_cast<const T *>(this->data)[i];
  }
  template <class U> unsigned Add(U item);
};
extern bool BGSTerrainManager_bLoadScreen;
extern void
BSResource_EntryBucketQueue_Process_lambda_54adc901(BSResource::EntryBucketQueue<BSResource::BtrEntry, 128> *,
              BSResource::BtrDB::Cache **);
inline void BSResource::BtrDB::Cache::Flush() {
  Cache *context = this;
  for (unsigned i = 0; i < 128; ++i)
    BSResource_EntryBucketQueue_Process_lambda_54adc901(&ReleaseQueue, &context);
}
extern int BGSBtrDB_Request(TerrainHandle &, BGSTerrainNode *, int, short, short);
class BGSTerrainUpdateManager {
  BSTArray<BGSQueuedTerrainUpdate *> PendingUpdates;
  bool RequestTerrainExistence(BGSTerrainNode *) throw();
};
// src: PC_PDB_2019 0x1407c9330
bool BGSTerrainUpdateManager::RequestTerrainExistence(
    BGSTerrainNode *apNode) throw() {
  bool result = true;
  for (unsigned i = 0; i < PendingUpdates.size; ++i) {
    BGSQueuedTerrainUpdate *update = PendingUpdates[i];
    if (update->contentType == 1) {
      if (update->QUpdateType() == 0 || update->QUpdateType() == 3) {
        if (update->pNode == apNode->pParent || update->pNode == apNode)
          return true;
      } else if (update->pNode == apNode)
        return true;
    }
  }
  if (BGSTerrainManager_bLoadScreen) {
    apNode->UnloadDataRecurse(BGSTerrainNode::Terrain);
    for (BGSTerrainNode *node = apNode->pParent;
         node && node->level() <= apNode->pManager->iMaxLevel;
         node = node->pParent)
      node->UnloadData(BGSTerrainNode::Terrain);
    BSTSingletonSDMBase_pinstanceS_BGSBtrDB->cache.Flush();
  }
  BGSTerrainNode *parent = apNode->pParent;
  if (parent && !parent->stateBit(2)) {
    while (parent) {
      if (parent->ChunkHandle.pEntry) {
        unsigned state = parent->ChunkHandle.pEntry->state & 0x70000000;
        if (state == 0x30000000 || state == 0x40000000)
          break;
      }
      parent = parent->pParent;
    }
  }
  if (apNode->stateBit(1)) {
    if (parent) {
      PendingUpdates.Add(new BGSQueuedTerrainUpgrade(parent));
    } else {
      TerrainHandle newChunk;
      if (BGSBtrDB_Request(newChunk, apNode, apNode->level(), apNode->sBaseCellX,
                        apNode->sBaseCellY) != 1) {
        BGSQueuedTerrainInitialLoad *update =
            new BGSQueuedTerrainInitialLoad(apNode);
        if (update->CheckValid()) {
          update->NewChunk.Take(newChunk);
          PendingUpdates.Add(update);
        } else {
          delete update;
          result = false;
        }
      } else
        result = false;
    }
  }
  if (apNode->stateBit(3))
    PendingUpdates.Add(new BGSQueuedTerrainDowngrade(apNode));
  return result;
}
}   // namespace ns_BGSTerrainUpdateManager_RequestTerrainExistence

// @f4 0x1407c99d0  shared/distantterrain/BGSTerrainUpdateManager.cpp:296
namespace ns_BGSTerrainUpdateManager_CheckForRedundantUpdates {
struct BGSQueuedTerrainUpdate {
    virtual void unk00();
    virtual void QReady();
    virtual void Perform();
    virtual void CheckValid();
    virtual void Cancel();
    virtual int QUpdateType();
    uint64_t pNode;
    uint32_t eContentType;
};

struct BGSTerrainUpdateManager {
    BGSQueuedTerrainUpdate** PendingUpdates_pBuffer;
    uint64_t field08;
    uint32_t PendingUpdates_iSize;
};


bool BGSTerrainUpdateManager_CheckForRedundantUpdates(BGSTerrainUpdateManager* list, BGSTerrainNode* apNode, uint32_t* eContentType)
{
    for (uint32_t i = 0; i < list->PendingUpdates_iSize; ++i) {
        BGSQueuedTerrainUpdate* entry = list->PendingUpdates_pBuffer[i];
        if (entry->eContentType != *eContentType)
            continue;
        if (entry->QUpdateType() != 0 && entry->QUpdateType() != 3) {
            if (entry->pNode == (uint64_t)apNode)
                return true;
        } else {
            uint64_t v = entry->pNode;
            if (v == (uint64_t)apNode->pParent || v == (uint64_t)apNode)
                return true;
        }
    }
    return false;
}
}   // namespace ns_BGSTerrainUpdateManager_CheckForRedundantUpdates

// @f4 0x1407c9ad0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSQueuedObjectDowngrade {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSQueuedObjectDowngrade(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSQueuedObjectDowngrade

// @f4 0x1407c9b30  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSQueuedObjectInitialLoad {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSQueuedObjectInitialLoad(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSQueuedObjectInitialLoad

// @f4 0x1407c9b90  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSQueuedObjectUpgrade {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSQueuedObjectUpgrade(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSQueuedObjectUpgrade

// @f4 0x1407c9bf0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSQueuedTerrainDowngrade {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSQueuedTerrainDowngrade(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSQueuedTerrainDowngrade

// @f4 0x1407c9c50  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSQueuedTerrainInitialLoad {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSQueuedTerrainInitialLoad(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSQueuedTerrainInitialLoad

// @f4 0x1407c9cb0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BGSQueuedTerrainUpgrade {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BGSQueuedTerrainUpgrade(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSQueuedTerrainUpgrade

// @f4 0x1407c9e30  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_54adc901 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t fields[0x18];
    QueueNode* next;
};

struct Owner {
    void* context;
};

struct QueueSlot {
    uint32_t lock;
    uint32_t reserved;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[128];
    uint32_t cursor;
};

void BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(void* context, QueueNode* node, uint32_t index);

inline bool TakeHead(QueueSlot* slot, QueueNode*& taken)
{
    QueueNode* head = slot->head;
    if (head == 0) {
        return false;
    }
    taken = head;
    slot->head = head->next;
    head->next = 0;
    return true;
}

// Takes the next slot of a ring and hands each queued node of that slot to a callback.
void BSResource_EntryBucketQueue_Process_lambda_54adc901(SlotRing* ring, Owner* aFunctor)
{
    uint32_t index;
    do {
        index = ring->cursor;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->cursor), (index + 1) & 0x7f, index) != static_cast<long>(index));

    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&slot->lock), 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        bool found = TakeHead(slot, node);
        if (found && slot->head == 0) {
            slot->tail = &slot->head;
        }
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&slot->lock), 0);
        if (!found) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BGSBtrDB(aFunctor->context, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_54adc901

// @f4 0x1407c9f40
namespace ns_BGSQueuedObjectDowngrade_dtor {
// src: PC_PDB_2019 0x1407c9f40
//
// Destructor for the geometry entry database: if a live entry is attached and the release
// action accepts it, push it onto the tail of the release queue. The queue buckets are 24
// bytes each and the live count follows the 128-bucket array; the bucket is chosen from the
// count, so releases cycle through the ring.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void *apBucket, Entry *apEntry);

extern "C" void *BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern "C" char  BGSQueuedTerrainUpdate_vftable;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14700];
    EntryBucketQueue ReleaseQueue;      // +0x14700
};

struct EntryDB
{
    void  *m_pVTable;                   // +0x00
    char   m_pad08[0x10];
    Entry *m_pEntry;                    // +0x18

    ~EntryDB();
};

EntryDB::~EntryDB()
{
    Entry *entry = m_pEntry;

    if (entry)
    {
        EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 127;

            Bucket *bucket = &queue.m_Buckets[a[0] & 127];
            BSResource_EntryQueue_Push_BGSDistantObjectBlock(bucket, entry);
        }
    }

    m_pVTable = &BGSQueuedTerrainUpdate_vftable;
}
}   // namespace ns_BGSQueuedObjectDowngrade_dtor

// @f4 0x1407c9fc0
namespace ns_BGSQueuedObjectInitialLoad_dtor {
// src: PC_PDB_2019 0x1407c9fc0
//
// Destructor for a geometry entry database instance: if a live entry is attached and the
// release action accepts it, push it onto the tail of the release queue. Buckets are 24
// bytes each and the live count follows the 128-bucket array, so the bucket is chosen from
// the count and releases cycle through the ring.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSDistantObjectBlock(void *apBucket, Entry *apEntry);

extern "C" void *BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern "C" char  BGSQueuedTerrainUpdate_vftable;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[128];        // +0x0000
    unsigned int m_uiCount;             // +0x0c00
};

struct EntryDBBase
{
    char             m_pad00[0x14700];
    EntryBucketQueue ReleaseQueue;      // +0x14700
};

struct EntryDB_A
{
    void  *m_pVTable;                   // +0x00
    char   m_pad08[0x10];
    Entry *m_pEntry;                    // +0x18

    ~EntryDB_A();
};

EntryDB_A::~EntryDB_A()
{
    Entry *entry = m_pEntry;

    if (entry)
    {
        EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 127;

            Bucket *bucket = &queue.m_Buckets[a[0] & 127];
            BSResource_EntryQueue_Push_BGSDistantObjectBlock(bucket, entry);
        }
    }

    m_pVTable = &BGSQueuedTerrainUpdate_vftable;
}
}   // namespace ns_BGSQueuedObjectInitialLoad_dtor

// @f4 0x1407ca040
namespace ns_BGSQueuedObjectUpgrade_dtor {
struct TerrainResource;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TerrainResource* resource);

struct ReleaseQueue
{
    void* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;

    void BSResource_EntryQueue_Push_BGSDistantObjectBlock(TerrainResource* resource);
};

struct ReleaseQueues
{
    ReleaseQueue queues[128];
    uint32_t frame;
};

struct TerrainManager
{
    ReleaseQueues& GetReleaseQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x14700); }
};

extern TerrainManager* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern const void* BGSQueuedTerrainUpdate_vftable[];

struct BGSQueuedObjectUpgrade
{
    const void* const* vtable;
    uint64_t pNode;
    uint64_t unk10;
    TerrainResource* resources[4];

    void BGSQueuedObjectUpgrade_dtor();
};

// Releases the four held resources (last first), then restores the base vtable.
void BGSQueuedObjectUpgrade::BGSQueuedObjectUpgrade_dtor()
{
    TerrainResource** slot = resources + 4;
    int remaining = 3;
    do
    {
        --slot;
        TerrainResource* resource = *slot;
        if (resource)
        {
            TerrainManager* manager = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
            {
                // Defer the release to the previous frame's queue.
                ReleaseQueues& release = manager->GetReleaseQueues();
                uint32_t previous = release.frame + 127;
                const uint32_t* index = &previous;
                release.queues[*index & 127].BSResource_EntryQueue_Push_BGSDistantObjectBlock(resource);
            }
        }
    } while (--remaining >= 0);
    vtable = BGSQueuedTerrainUpdate_vftable;
}
}   // namespace ns_BGSQueuedObjectUpgrade_dtor

// @f4 0x1407ca0e0
namespace ns_BGSQueuedTerrainDowngrade_dtor {
// src: PC_PDB_2019 0x1407ca0e0
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(void* queue, void* entry);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern "C" uint8_t BGSQueuedTerrainUpdate_vftable[];
struct Mgr {
    uint8_t pad[0x14300];
    volatile uint32_t count;
};
struct BGSQueuedTerrainDowngrade { void* vtable; uint8_t pad[0x10]; void* entry; };
void BGSQueuedTerrainDowngrade_dtor(BGSQueuedTerrainDowngrade* self)
{
    void* e = self->entry;
    if (e) {
        Mgr* m = (Mgr*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(e)) {
            uint32_t idx = m->count + 0x7f;
            idx &= 0x7f;
            uint64_t k = (uint64_t)idx;
            void* queue = (uint8_t*)m + (k + 0x26e0 + k * 2) * 8;
            BSResource_EntryQueue_Push_BGSTerrainChunk(queue, e);
        }
    }
    self->vtable = BGSQueuedTerrainUpdate_vftable;
}
}   // namespace ns_BGSQueuedTerrainDowngrade_dtor

// @f4 0x1407ca160
namespace ns_BGSQueuedTerrainInitialLoad_dtor {
// src: PC_PDB_2019 0x1407ca160
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSResource_EntryQueue_Push_BGSTerrainChunk(void* queue, void* entry);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern "C" uint8_t BGSQueuedTerrainUpdate_vftable[];
struct Mgr {
    uint8_t pad[0x14300];
    volatile uint32_t count;
};
struct BGSQueuedTerrainInitialLoad { void* vtable; uint8_t pad[0x10]; void* entry; };
void BGSQueuedTerrainInitialLoad_dtor(BGSQueuedTerrainInitialLoad* self)
{
    void* e = self->entry;
    if (e) {
        Mgr* m = (Mgr*)BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(e)) {
            uint32_t idx = m->count + 0x7f;
            idx &= 0x7f;
            uint64_t k = (uint64_t)idx;
            void* queue = (uint8_t*)m + (k + 0x26e0 + k * 2) * 8;
            BSResource_EntryQueue_Push_BGSTerrainChunk(queue, e);
        }
    }
    self->vtable = BGSQueuedTerrainUpdate_vftable;
}
}   // namespace ns_BGSQueuedTerrainInitialLoad_dtor

// @f4 0x1407ca1f0
namespace ns_BGSQueuedTerrainUpgrade_dtor {
class BGSTerrainChunk;
class BGSTerrainNode;

namespace BGSBtrDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* unk00;
    };

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    };

    template <class E>
    class EntryQueue
    {
    public:
        void Push(E* apEntry);

        void* unk00;
        void* unk08;
        void* unk10;
    };

    template <class Traits>
    class EntryDB
    {
    public:
        typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;

        // Entries released this frame are queued for deferred cleanup in a 128-slot ring.
        struct ReleaseQueues
        {
            EntryQueue<EntryType> queues[128];
            uint32_t frame;
        };

        ReleaseQueues& GetReleaseQueues() { return *reinterpret_cast<ReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x13700); }
    };

}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource
{
    template <class E, class DB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            E* entry = pEntry;
            if (entry)
            {
                DB* db = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
                if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                {
                    typename DB::ReleaseQueues& release = db->GetReleaseQueues();
                    uint32_t previous = release.frame + 127;
                    const uint32_t* index = &previous;
                    release.queues[*index & 127].Push(entry);
                }
            }
        }

        E* pEntry;
    };
}

typedef BSResource::EntryDB<BGSBtrDB::DBTraits> BtrEntryDB;

extern const void* BGSQueuedTerrainUpdate_vftable[];

class BGSQueuedTerrainUpgrade
{
public:
    void BGSQueuedTerrainUpgrade_dtor();

    const void* const* vtable;
    BGSTerrainNode* pNode;
    uint32_t uiState;
    bool bDone;
    BSResource::RHandleType<BtrEntryDB::EntryType, BtrEntryDB> NewChunks[4];
};

// Destroys the chunk handles in reverse order, then falls back to the base class vtable.
void BGSQueuedTerrainUpgrade::BGSQueuedTerrainUpgrade_dtor()
{
    BSResource::RHandleType<BtrEntryDB::EntryType, BtrEntryDB>* handle = NewChunks + 4;
    int remaining = 3;
    do
    {
        --handle;
        handle->~RHandleType();
    } while (--remaining >= 0);
    vtable = BGSQueuedTerrainUpdate_vftable;
}
}   // namespace ns_BGSQueuedTerrainUpgrade_dtor

// @f4 0x1407ca290  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager {
// addr: 0x1407ca290
// src: PC_PDB_2019 0x1407ca290
// src: public symbol name, PC_PDB_2019 0x1407ca290

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_BGSDistantObjectBlock(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for distant object blocks
struct LocalEntryDB
{
    uint8_t pad00000[0x14700];
    LocalEntryQueue queues[128];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    // operator=
    RHandle* BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager(RHandle* apRhs);
};

RHandle* RHandle::BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager(RHandle* arRhs)
{
    LocalEntryBase* pNew = arRhs->pEntry;
    LocalEntryBase* pOld = pEntry;
    if (pNew != pOld)
    {
        arRhs->pEntry = 0;
        pEntry = pNew;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 127;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~127u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_BGSDistantObjectBlock(pOld);
            }
        }
    }
    return this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSTerrainUpdateManager

// @f4 0x1407ca320  bsresource/BSResourceEntryDB.h:363
namespace ns_BSResource_RHandleType_operator_assign_BGSTerrainChunk_BGSTerrainUpdateManager {
// src: PC_PDB_2019 0x1407ca320

class BGSTerrainChunk;
namespace BGSBtrDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<BGSTerrainChunk*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[4960];
    EntryBucketQueue<EntryType, 128> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource {

template <>
RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>& RHandleType<
    Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs>,
    EntryDB<BGSBtrDB::DBTraits>
>::operator=(const RHandleType& arRhs) {
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> EntryT;
    EntryT* rhs = arRhs.pEntry;
    EntryT* old = pEntry;
    if (rhs != old) {
        arRhs.pEntry = nullptr;
        pEntry = rhs;
        if (old) {
            EntryDB<BGSBtrDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_BGSTerrainChunk_BGSTerrainUpdateManager

// @f4 0x1407ca3c0
namespace ns_BGSQueuedObjectDowngrade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQueuedObjectDowngrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedObjectDowngrade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSQueuedObjectDowngrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSQueuedObjectDowngrade_scalar_deleting_dtor

// @f4 0x1407ca420
namespace ns_BGSQueuedObjectInitialLoad_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQueuedObjectInitialLoad_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedObjectInitialLoad_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSQueuedObjectInitialLoad_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSQueuedObjectInitialLoad_scalar_deleting_dtor

// @f4 0x1407ca480
namespace ns_BGSQueuedObjectUpgrade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQueuedObjectUpgrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedObjectUpgrade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSQueuedObjectUpgrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSQueuedObjectUpgrade_scalar_deleting_dtor

// @f4 0x1407ca4e0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQueuedTerrainDowngrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedTerrainDowngrade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSQueuedTerrainDowngrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1407ca540
namespace ns_BGSQueuedTerrainInitialLoad_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQueuedTerrainInitialLoad_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedTerrainInitialLoad_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSQueuedTerrainInitialLoad_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSQueuedTerrainInitialLoad_scalar_deleting_dtor

// @f4 0x1407ca5a0
namespace ns_BGSQueuedTerrainUpdate_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BGSQueuedTerrainUpdate_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSQueuedTerrainUpdate_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BGSQueuedTerrainUpdate_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSQueuedTerrainUpdate_scalar_deleting_dtor

// @f4 0x1407ca5f0
namespace ns_BGSQueuedTerrainUpgrade_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSQueuedTerrainUpgrade_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSQueuedTerrainUpgrade_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSQueuedTerrainUpgrade_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSQueuedTerrainUpgrade_scalar_deleting_dtor

// @f4 0x1407ca650  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_AddUninitialized {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSQueuedTerrainUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSQueuedTerrainUpdate*));
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407ca690  shared/distantterrain/BGSTerrainUpdateManager.h:148
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(unsigned __int64, unsigned int);

void BGSQueuedObjectInitialLoad_Cancel(unsigned __int64 auiArg0)
{
	BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(auiArg0 + 0x18, 0);
}

// @f4 0x1407ca6a0  shared/distantterrain/BGSTerrainUpdateManager.h:101
namespace ns_BGSQueuedTerrainInitialLoad_Cancel {
void BSResource_RHandleType_operator_assign_BGSTerrainChunk(unsigned __int64, unsigned int);

void BGSQueuedTerrainInitialLoad_Cancel(unsigned __int64 auiArg0)
{
	BSResource_RHandleType_operator_assign_BGSTerrainChunk(auiArg0 + 0x18, 0);
}
}   // namespace ns_BGSQueuedTerrainInitialLoad_Cancel

// @f4 0x1407ca6b0  shared/distantterrain/BGSTerrainUpdateManager.h:131
namespace ns_BGSQueuedObjectDowngrade_CheckValid {
struct BGSQueuedObjectDowngrade;

struct BGSQueuedObjectDowngrade
{
	char pad00[0x8];
	BGSTerrainNode* pNode;
	char pad10[0x4];
	unsigned char bCancelled;
};


unsigned char BGSQueuedObjectDowngrade_CheckValid(BGSQueuedObjectDowngrade* apThis)
{
	BGSTerrainNode* v0 = apThis->pNode;
	if (((unsigned char)(apThis->pNode->uiNodeState >> 6) & 1))
	{
	if (!apThis->bCancelled)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSQueuedObjectDowngrade_CheckValid

// @f4 0x1407ca6d0  shared/distantterrain/BGSTerrainUpdateManager.h:147
namespace ns_BGSQueuedObjectInitialLoad_CheckValid {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fFade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
protected:
    BGSTerrainNode* node;
    unsigned int contentType;
    bool cancelled;
};

class BGSQueuedObjectInitialLoad : public BGSQueuedTerrainUpdate {
public:
    virtual bool CheckValid();
private:
    ObjectHandle request;
};

// src: PC_PDB_2019 0x1407ca6d0
bool BGSQueuedObjectInitialLoad::CheckValid() {
    if (node->parent && node->parent->HasState(BGSTerrainNode::ObjectsAttached))
        return false;
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->GetChild(i);
        if (child && !child->HasState(BGSTerrainNode::ObjectsUnloaded) && !child->HasState(BGSTerrainNode::ObjectsMapOnly))
            return false;
    }
    return true;
}
}   // namespace ns_BGSQueuedObjectInitialLoad_CheckValid

// @f4 0x1407ca730  shared/distantterrain/BGSTerrainUpdateManager.h:115
namespace ns_BGSQueuedObjectUpgrade_CheckValid {
// Stand-in for the per-block record held by the update manager.
struct BGSTerrainNode {
    uint8_t reserved[0x40];
    unsigned int unused0_4 : 5;
    unsigned int bNear : 1;
    unsigned int unused6_7 : 2;
    unsigned int bFar : 1;
    unsigned int unused9_31 : 23;
    uint8_t reserved2[0xc];
};

// Stand-in for the manager reached through the queued upgrade.
struct TerrainUpdateManager {
    uint8_t reserved0[0x30];
    BGSTerrainNode* blocks;
    uint8_t reserved1[8];
    unsigned int unused0_6 : 7;
    unsigned int bReady : 1;
    unsigned int unused8_31 : 24;
};

class BGSQueuedObjectUpgrade {
public:
    virtual bool CheckValid();

private:
    TerrainUpdateManager* manager;
    uint8_t reserved[4];
    bool bInvalid;
};

// src: PC_PDB_2019 0x1407ca730
bool BGSQueuedObjectUpgrade::CheckValid() {
    TerrainUpdateManager* mgr = manager;
    bool ready = mgr->bReady;
    if (ready) {
        BGSTerrainNode* blocks = mgr->blocks;
        for (uint32_t i = 0; i < 4; ++i) {
            BGSTerrainNode* block = blocks ? (blocks + i) : nullptr;
            bool near = block->bNear;
            bool far = block->bFar;
            if (!(near || far)) {
                return false;
            }
        }

        if (!bInvalid) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSQueuedObjectUpgrade_CheckValid

// @f4 0x1407ca790  shared/distantterrain/BGSTerrainUpdateManager.h:84
namespace ns_BGSQueuedTerrainDowngrade_CheckValid {
struct BGSQueuedTerrainDowngrade;

struct BGSQueuedTerrainDowngrade
{
	char pad00[0x8];
	BGSTerrainNode* p8;
	char pad10[0x4];
	unsigned char u14;
};


unsigned char BGSQueuedTerrainDowngrade_CheckValid(BGSQueuedTerrainDowngrade* apThis)
{
	BGSTerrainNode* v0 = apThis->p8;
	if (((unsigned char)(apThis->p8->uiNodeState >> 3) & 1))
	{
	if (!apThis->u14)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSQueuedTerrainDowngrade_CheckValid

// @f4 0x1407ca7b0  shared/distantterrain/BGSTerrainUpdateManager.h:100
namespace ns_BGSQueuedTerrainInitialLoad_CheckValid {
class BGSTerrainManager;
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }

namespace BSResource {
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template <class Resource, class Args> class Entry;
template <class EntryType, class DB> class RHandleType {
    EntryType* entry;
};
}

template <class Resource, class Traits> struct TerrainResource {
    typedef BSResource::EntryDB<Traits> DB;
    typedef typename BSResource::EntryDBTraits<Traits, DB>::CArgs Args;
    typedef BSResource::RHandleType<BSResource::Entry<Resource*, Args>, DB> Handle;
};
typedef TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle TerrainHandle;
typedef TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle ObjectHandle;
typedef TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;

class BGSTerrainNode {
public:
    enum NodeState {
        TerrainUnloaded = 0x2, TerrainAttached = 0x4,
        ObjectsUnloaded = 0x20, ObjectsAttached = 0x80, ObjectsMapOnly = 0x100
    };

    BGSTerrainManager* manager;
    TerrainHandle terrain;
    ObjectHandle objects;
    TreeHandle trees;
    TerrainHandle mapTerrain;
    ObjectHandle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    unsigned int visibilityIndex;
    short cellX;
    short cellY;
    float fFade;

    BGSTerrainNode* GetChild(unsigned int index) const {
        return children ? &children[index] : 0;
    }
    bool HasState(NodeState flag) const { return (state & flag) != 0; }
};

class BGSQueuedTerrainUpdate {
public:
    virtual ~BGSQueuedTerrainUpdate();
    virtual bool QReady() = 0;
    virtual void Perform() = 0;
    virtual bool CheckValid() = 0;
    virtual void Cancel() = 0;
protected:
    BGSTerrainNode* node;
    unsigned int contentType;
    bool cancelled;
};

class BGSQueuedTerrainInitialLoad : public BGSQueuedTerrainUpdate {
public:
    virtual bool CheckValid();
private:
    TerrainHandle request;
};

// src: PC_PDB_2019 0x1407ca7b0
bool BGSQueuedTerrainInitialLoad::CheckValid() {
    if (node->parent->HasState(BGSTerrainNode::TerrainAttached))
        return false;
    for (unsigned int i = 0; i < 4; ++i) {
        BGSTerrainNode* child = node->GetChild(i);
        if (child && !child->HasState(BGSTerrainNode::TerrainUnloaded))
            return false;
    }
    return true;
}
}   // namespace ns_BGSQueuedTerrainInitialLoad_CheckValid

// @f4 0x1407ca800  shared/distantterrain/BGSTerrainUpdateManager.h:69
struct CellNode
{
    std::aligned_storage<0x30, 8>::type nodeData;
    CellNode* children;
    CellNode* parent;
    uint32_t flags;
    uint32_t childCount;
    void* payload;

    bool HasChildren() const { return (flags >> 2) & 1; }
    bool IsReady() const { return (flags >> 1) & 1; }
};

struct CellQuery
{
    void* context;
    const CellNode* node;
    uint32_t queryId;
    bool cancelled;
};

bool BGSQueuedTerrainUpgrade_CheckValid(const CellQuery* query)
{
    const CellNode* node = query->node;
    const CellNode* children;
    if (!node->HasChildren())
    {
        goto notReady;
    }

    children = node->children;
    for (uint32_t index = 0; index < 4; ++index)
    {
        const CellNode* child = children ? children + index : 0;
        if (!child->IsReady())
        {
            goto notReady;
        }
    }

    if (!query->cancelled)
    {
        return true;
    }

notReady:
    return false;
}

// @f4 0x1407ca850  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_MoveItems {
struct BGSQueuedTerrainUpdate;  // BGSQueuedTerrainUpdate

// BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator>
struct BGSQueuedTerrainUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSQueuedTerrainUpdatePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BGSQueuedTerrainUpdate*));
}
}   // namespace ns_BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_MoveItems

// @f4 0x1407ca8d0  shared/distantterrain/BGSTerrainUpdateManager.h:133
// src: RTTI .?AVBGSQueuedObjectDowngrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectDowngrade {
public:
    virtual uint32_t QUpdateType();  // vtable slot 5
};

// Returns the constant 4 for this class.
uint32_t BGSQueuedObjectDowngrade::QUpdateType()
{
    return 4;
}

// @f4 0x1407ca8e0  shared/distantterrain/BGSTerrainUpdateManager.h:149
// src: RTTI .?AVBGSQueuedObjectInitialLoad@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectInitialLoad {
public:
    virtual uint32_t QUpdateType();  // vtable slot 5
};

// Returns the constant 5 for this class.
uint32_t BGSQueuedObjectInitialLoad::QUpdateType()
{
    return 5;
}

// @f4 0x1407ca8f0  shared/distantterrain/BGSTerrainUpdateManager.h:117
namespace ns_BGSQueuedObjectUpgrade_QUpdateType {
// src: RTTI .?AVBGSQueuedObjectUpgrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedObjectUpgrade {
public:
    virtual uint32_t QUpdateType();  // vtable slot 5
};

// Returns the constant 3 for this class.
uint32_t BGSQueuedObjectUpgrade::QUpdateType()
{
    return BGSTerrainUpdateType::OBJECT_UPGRADE;
}
}   // namespace ns_BGSQueuedObjectUpgrade_QUpdateType

// @f4 0x1407ca900  shared/distantterrain/BGSTerrainUpdateManager.h:86
// src: RTTI .?AVBGSQueuedTerrainDowngrade@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedTerrainDowngrade {
public:
    virtual uint32_t QUpdateType();  // vtable slot 5
};

// Returns the constant 1 for this class.
uint32_t BGSQueuedTerrainDowngrade::QUpdateType()
{
    return 1;
}

// @f4 0x1407ca910  shared/distantterrain/BGSTerrainUpdateManager.h:102
// src: RTTI .?AVBGSQueuedTerrainInitialLoad@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSQueuedTerrainInitialLoad {
public:
    virtual uint32_t QUpdateType();  // vtable slot 5
};

// Returns the constant 2 for this class.
uint32_t BGSQueuedTerrainInitialLoad::QUpdateType()
{
    return 2;
}

// @f4 0x1407ca920  shared/distantterrain/BGSTerrainUpdateManager.h:71
namespace ns_BGSQueuedTerrainUpgrade_QUpdateType {
class BGSQueuedTerrainUpgrade;

int BGSQueuedTerrainUpgrade_QUpdateType(const BGSQueuedTerrainUpgrade*)
{
    return BGSTerrainUpdateType::LAND_UPGRADE;
}
}   // namespace ns_BGSQueuedTerrainUpgrade_QUpdateType

// @f4 0x1407ca930  bscore/BSTArray.inl:1040
void BSTArray_BGSQueuedTerrainUpdate_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
