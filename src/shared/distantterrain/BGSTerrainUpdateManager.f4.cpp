// Functions of shared/distantterrain/BGSTerrainUpdateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BGSTerrainNode.h"

// @f4 0x1407c8ee0  shared/distantterrain/BGSTerrainUpdateManager.cpp:566
namespace ns_BGSQueuedObjectDowngrade_ctor {

struct BlockHandle { BlockHandle() : p(0) {} void* p; };
int BGSBtoDB_Request(BlockHandle& h, BGSTerrainNode* n, int level, short x, short y);

class BGSQueuedTerrainUpdate
{
public:
    BGSQueuedTerrainUpdate() : bDone(false) {}
    virtual ~BGSQueuedTerrainUpdate();
    virtual void Run();

    BGSTerrainNode* pNode;  // 0x08
    uint32_t eState;        // 0x10
    bool bDone;             // 0x14
};

class BGSQueuedObjectDowngrade : public BGSQueuedTerrainUpdate
{
public:
    BGSQueuedObjectDowngrade(BGSTerrainNode* apNode);
    virtual ~BGSQueuedObjectDowngrade();
    virtual void Run();

    BlockHandle NewBlock;   // 0x18
};

// src: PC_PDB_2019 0x1407c8ee0
BGSQueuedObjectDowngrade::BGSQueuedObjectDowngrade(BGSTerrainNode* apNode)
{
    eState = 2;
    pNode = apNode;
    BGSBtoDB_Request(NewBlock, apNode, (apNode->uiNodeState >> 21) & 0x3fc, apNode->sBaseCellX, apNode->sBaseCellY);
}
}   // namespace ns_BGSQueuedObjectDowngrade_ctor

// @f4 0x1407c96b0  shared/distantterrain/BGSTerrainUpdateManager.cpp:131
namespace ns_BGSTerrainUpdateManager_RequestObjectExistence {
class BGSTerrainNode;
class BGSDistantObjectBlock;

namespace BGSBtoDB {
    struct DBTraits {};
}

namespace BSResource {
    enum ErrorCode {
        RC_OK = 0,
        RC_FAILED = 1
    };

    struct EntryBase;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry {
    public:
        void* pNext;
        uint32_t uiRefCount;
        uint32_t uiState;  // +0xc, load state in bits 28-30

        // States 3 and 4 have the block data available.
        bool IsLoaded() const {
            uint32_t uiCur = uiState & 0x70000000;
            return uiCur == 0x30000000 || uiCur == 0x40000000;
        }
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
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        RHandleType() : pEntry(0) {}
        ~RHandleType() { Release(pEntry); }

        RHandleType& operator=(RHandleType&& arHandle) {
            T* pOld = pEntry;
            T* pNew = arHandle.pEntry;
            if (pNew != pOld) {
                arHandle.pEntry = 0;
                pEntry = pNew;
                Release(pOld);
            }
            return *this;
        }

        static void Release(T* apEntry);

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BGSBtoDB::DBTraits> BtoDB;
typedef BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<BGSBtoDB::DBTraits, BtoDB>::CArgs> BtoEntry;
typedef BSResource::RHandleType<BtoEntry, BtoDB> BtoHandle;

namespace BSResource {
    template <> class EntryDB<BGSBtoDB::DBTraits> {
    public:
        uint8_t unk00000[0x14700];
        EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
    };
}

extern BtoDB* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

namespace BSResource {
    template <>
    inline void RHandleType<BtoEntry, BtoDB>::Release(BtoEntry* apEntry) {
        if (apEntry) {
            BtoDB* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)apEntry))
                pDB->ReleaseQueue.Push(apEntry);
        }
    }
}

namespace BGSBtoDB {
    BSResource::ErrorCode Request(BtoHandle& arHandle, BGSTerrainNode* apNode, int aiLOD, short asX, short asY);
}

class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class TESWorldSpace;
class BGSTerrainManager {
public:
    void* unk00;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    uint32_t unk18;
    uint32_t uiMaxLOD;  // +0x1c
};

class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CT_CHUNK = 0,
        CT_TREES = 1,
        CT_OBJECTS = 2
    };

    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);

    bool GetState(uint32_t auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    uint32_t GetLOD() const { return (uiNodeState >> 21) & 0x3FC; }

    BGSTerrainManager* pManager;
    void* ChunkHandle;
    BtoHandle BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    uint32_t uiNodeState;
    uint32_t uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

class BGSQueuedTerrainUpdate {
public:
    BGSQueuedTerrainUpdate() : bDone(false) {}
    virtual ~BGSQueuedTerrainUpdate();
    virtual void QReady();
    virtual void Perform();
    virtual bool Start();
    virtual void Cancel();
    virtual int GetState();

    BGSTerrainNode* pNode;
    uint32_t eType;
    bool bDone;
};

class BGSQueuedObjectUpgrade : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedObjectUpgrade(BGSTerrainNode* apNode);
    BtoHandle NewBlock;  // +0x18
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class BGSQueuedObjectInitialLoad : public BGSQueuedTerrainUpdate {
public:
    BGSQueuedObjectInitialLoad(BGSTerrainNode* apNode) {
        eType = 2;
        pNode = apNode;
    }
    virtual ~BGSQueuedObjectInitialLoad();
    virtual bool Start();

    BtoHandle NewBlock;
};

class BGSQueuedObjectDowngrade : public BGSQueuedTerrainUpdate {
public:
    void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
    }
    void operator delete(void* apMem);

    BGSQueuedObjectDowngrade(BGSTerrainNode* apNode);
    virtual ~BGSQueuedObjectDowngrade();

    BtoHandle NewBlock;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    template <class U> uint32_t Add(U aItem);
};

extern bool BGSTerrainManager_bLoadScreen;

class BGSTerrainUpdateManager {
    bool RequestObjectExistence(BGSTerrainNode* apNode);

    BSTArray<BGSQueuedTerrainUpdate*, BSTArrayHeapAllocator> PendingUpdates;
};

// src: PC_PDB_2019 0x1407c96b0
bool BGSTerrainUpdateManager::RequestObjectExistence(BGSTerrainNode* apNode) {
    bool bResult = true;
    for (uint32_t i = 0; i < PendingUpdates.size; ++i) {
        BGSQueuedTerrainUpdate* pUpdate = PendingUpdates[i];
        if (pUpdate->eType == 2) {
            if (pUpdate->GetState() == 0 || pUpdate->GetState() == 3) {
                if (pUpdate->pNode == apNode->pParent || pUpdate->pNode == apNode)
                    return true;
            } else if (pUpdate->pNode == apNode) {
                return true;
            }
        }
    }

    if (BGSTerrainManager_bLoadScreen) {
        apNode->UnloadDataRecurse(BGSTerrainNode::CT_OBJECTS);
        for (BGSTerrainNode* pNode = apNode->pParent; pNode && pNode->GetLOD() <= apNode->pManager->uiMaxLOD; pNode = pNode->pParent)
            pNode->UnloadData(BGSTerrainNode::CT_OBJECTS);
    }

    BGSTerrainNode* pLoaded = apNode->pParent;
    if (pLoaded && !pLoaded->GetState(7)) {
        for (; pLoaded; pLoaded = pLoaded->pParent) {
            BtoEntry* pEntry = pLoaded->BlockHandle.pEntry;
            if (pEntry && pEntry->IsLoaded())
                break;
        }
    }

    if (apNode->GetState(5)) {
        if (pLoaded) {
            if (!apNode->GetState(8))
                PendingUpdates.Add(new BGSQueuedObjectUpgrade(pLoaded));
        } else {
            BtoHandle newBlock;
            if (BGSBtoDB::Request(newBlock, apNode, apNode->GetLOD(), apNode->sBaseCellX, apNode->sBaseCellY) == BSResource::RC_FAILED) {
                bResult = false;
            } else {
                BGSQueuedObjectInitialLoad* pLoad = new BGSQueuedObjectInitialLoad(apNode);
                if (pLoad->Start()) {
                    pLoad->NewBlock = static_cast<BtoHandle&&>(newBlock);
                    PendingUpdates.Add(pLoad);
                } else {
                    delete pLoad;
                    bResult = false;
                }
            }
        }
    }

    if (apNode->GetState(6))
        PendingUpdates.Add(new BGSQueuedObjectDowngrade(apNode));

    return bResult;
}
}   // namespace ns_BGSTerrainUpdateManager_RequestObjectExistence
