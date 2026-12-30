// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "shared/OwnerStandIn.h"
#include "NiAVObject.h"
#include "fields/BGSTerrainNode.h"

// @f4 0x1407c5010  shared/distantterrain/BGSTerrainNode.cpp:134
namespace ns_BGSTerrainNode_dtor {
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;
class BGSTerrainNode;
namespace BGSBtrDB { struct DBTraits; }
namespace BGSBtoDB { struct DBTraits; }
namespace BGSBttDB { struct DBTraits; }
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {
public:
  static bool ReleaseEntryAction(EntryBase *apEntry) throw();
};
template <class Traits> class EntryDB;
template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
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
  void PushAbsolute(T *apEntry, unsigned step) { Buckets[step % Count].Push(apEntry); }
  void Push(T *apEntry, unsigned auiStepDelay) { PushAbsolute(apEntry, uiStep + auiStepDelay); }
};
typedef EntryDB<BGSBtrDB::DBTraits> BtrDB;
typedef EntryDB<BGSBtoDB::DBTraits> BtoDB;
typedef EntryDB<BGSBttDB::DBTraits> BttDB;
typedef Entry<BGSTerrainChunk *, EntryDBTraits<BGSBtrDB::DBTraits, BtrDB>::CArgs> BtrEntry;
typedef Entry<BGSDistantObjectBlock *, EntryDBTraits<BGSBtoDB::DBTraits, BtoDB>::CArgs> BtoEntry;
typedef Entry<BGSDistantTreeBlock *, EntryDBTraits<BGSBttDB::DBTraits, BttDB>::CArgs> BttEntry;
template <> class EntryDB<BGSBtrDB::DBTraits> {
  unsigned char dbState[0x13700];
public:
  EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
  static EntryDB *Instance();
};
template <> class EntryDB<BGSBtoDB::DBTraits> {
  unsigned char dbState[0x14700];
public:
  EntryBucketQueue<BtoEntry, 128> ReleaseQueue;
  static EntryDB *Instance();
};
template <> class EntryDB<BGSBttDB::DBTraits> {
  unsigned char dbState[0x22700];
public:
  EntryBucketQueue<BttEntry, 128> ReleaseQueue;
  static EntryDB *Instance();
};
}
extern BSResource::BtrDB *BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern BSResource::BtoDB *BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern BSResource::BttDB *BSTSingletonSDMBase_pinstanceS_BGSBttDB;
inline BSResource::BtrDB *BSResource::BtrDB::Instance() { return BSTSingletonSDMBase_pinstanceS_BGSBtrDB; }
inline BSResource::BtoDB *BSResource::BtoDB::Instance() { return BSTSingletonSDMBase_pinstanceS_BGSBtoDB; }
inline BSResource::BttDB *BSResource::BttDB::Instance() { return BSTSingletonSDMBase_pinstanceS_BGSBttDB; }
namespace BSResource {
template <class T, class DB> class RHandleType {
  T *pEntry;
public:
  ~RHandleType() throw() {
    T *entry = pEntry;
    if (entry) {
      DB *db = DB::Instance();
      if (EntryDBBaseUtil::ReleaseEntryAction(entry))
        db->ReleaseQueue.Push(entry, 127);
    }
  }
};
}
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
  ~MemoryContext() { etMemContextS = previous; }
};
class BGSTerrainManager {
public:
  void RemoveFadeNode(BGSTerrainNode *apNode) throw();
};
class BGSTerrainNode {
public:
  enum CONTENT_TYPE { CT_ALL = 0x7f };
  BGSTerrainManager *pManager;
  BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB> ChunkHandle;
  BSResource::RHandleType<BSResource::BtoEntry, BSResource::BtoDB> BlockHandle;
  BSResource::RHandleType<BSResource::BttEntry, BSResource::BttDB> TreeHandle;
  BSResource::RHandleType<BSResource::BtrEntry, BSResource::BtrDB> MapChunkHandle;
  BSResource::RHandleType<BSResource::BtoEntry, BSResource::BtoDB> MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  void UnloadData(CONTENT_TYPE aeDataToUnload) throw();
  ~BGSTerrainNode();
};
// src: PC_PDB_2019 0x1407c5010
BGSTerrainNode::~BGSTerrainNode() {
  MemoryContext context(0x51);
  pManager->RemoveFadeNode(this);
  UnloadData(CT_ALL);
}
}   // namespace ns_BGSTerrainNode_dtor

// @f4 0x1407c5ad0  shared/distantterrain/BGSTerrainNode.cpp:643
namespace ns_BGSTerrainNode_StartFade {
class BGSDistantObjectBlock
{
public:
    void UpdateLODFade(float afFade, bool abFadeIn);
};

namespace BSResource
{
    struct EntryBase
    {
        char pad00[0xc];
        volatile uint32_t uiCtrl;       // 0x0c state bits 28..30, changed by the streaming threads
        char pad10[0x10];
    };

    template <class T, class CArgs>
    class Entry : public EntryBase
    {
    public:
        T Data;                         // 0x20
    };

    template <class E, class DB>
    class RHandleType
    {
    public:
        bool IsLoaded() const
        {
            if (!pEntry)
                return false;
            uint32_t uiState = pEntry->uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
        E* GetEntry() const { return pEntry; }

        E* pEntry;
    };
}

class BGSTerrainManager;

typedef BSResource::Entry<BGSDistantObjectBlock*, int> BlockEntry;

extern bool bEnableCrossfading_uValue_str;
extern bool BGSTerrainManager_bLoadScreen;
extern float real_3f800000;
extern BGSTerrainManager* BGSTerrainManager_pActiveManager;

class BGSTerrainNode
{
public:
    enum NodeState
    {
        NS_FADE_IN = 0x8000,
        NS_FADE_OUT = 0x10000,
        NS_FADE_OUT_UNLOAD = 0x20000
    };
    enum CONTENT_TYPE
    {
        CT_TERRAIN = 0,
        CT_OBJECTS = 1,
        CT_BLOCK = 2
    };

    void StartFade(NodeState aeFadeState);
    void UnloadData(CONTENT_TYPE aeType);

    BGSTerrainManager* pManager;                                        // 0x00
    void* ChunkHandle;                                                  // 0x08
    BSResource::RHandleType<BlockEntry, int> BlockHandle;     // 0x10
    void* TreeHandle;                                                   // 0x18
    void* MapChunkHandle;                                               // 0x20
    void* MapBlockHandle;                                               // 0x28
    BGSTerrainNode* pChildren;                                          // 0x30
    BGSTerrainNode* pParent;                                            // 0x38
    unsigned int uiNodeState;                                           // 0x40
    unsigned int uiNodeNumber;                                          // 0x44
    short sBaseCellX;                                                   // 0x48
    short sBaseCellY;                                                   // 0x4a
    float fFade;                                                        // 0x4c
};

class BGSTerrainManager
{
public:
    void AddFadeNode(BGSTerrainNode* apNode);
};

// src: PC_PDB_2019 0x1407c5ad0
void BGSTerrainNode::StartFade(NodeState aeFadeState)
{
    if (!BlockHandle.IsLoaded())
        return;
    if (!BlockHandle.GetEntry()->Data)
        return;
    if (bEnableCrossfading_uValue_str && !BGSTerrainManager_bLoadScreen)
    {
        uiNodeState &= ~(NS_FADE_IN | NS_FADE_OUT | NS_FADE_OUT_UNLOAD);
        uiNodeState |= aeFadeState;
        fFade = (aeFadeState == NS_FADE_IN) ? 0.0f : real_3f800000;
        BlockHandle.GetEntry()->Data->UpdateLODFade(fFade, !(uiNodeState & NS_FADE_IN));
        BGSTerrainManager_pActiveManager->AddFadeNode(this);
    }
    else if (aeFadeState == NS_FADE_OUT)
    {
        UnloadData(CT_BLOCK);
    }
    else if (aeFadeState == NS_FADE_OUT_UNLOAD)
    {
        UnloadData(CT_BLOCK);
        uiNodeState &= 0xfffffe5f;
        uiNodeState |= 0x40;
    }
}
}   // namespace ns_BGSTerrainNode_StartFade

// @f4 0x1407c5bc0  shared/distantterrain/BGSTerrainNode.cpp:680
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x1407c5bc0 (declaration types; members are read and written at byte offsets)

void BGSTerrainNode_StartFade(uint8_t*, int32_t);
void BGSTerrainNode_StartFadeRecurse(uint8_t*, int32_t);

void BGSTerrainNode_StartFadeRecurse(uint8_t* self, int32_t aeFadeState)
{
    uint32_t v0;
    BGSTerrainNode_StartFade(self, aeFadeState);
    v0 = 0;
    do {
        if ((*(int64_t *)&((fields::BGSTerrainNode *)self)->pChildren != (int64_t)0)) {
            if ((((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t *)&((fields::BGSTerrainNode *)self)->pChildren) != (int64_t)0)) {
                BGSTerrainNode_StartFadeRecurse((uint8_t*)((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t *)&((fields::BGSTerrainNode *)self)->pChildren), aeFadeState);
            }
        }
        v0 = (v0 + 1);
    } while (((int32_t)v0 < 4));
}

// @f4 0x1407c5c20  shared/distantterrain/BGSTerrainNode.cpp:694
namespace ns_BGSTerrainNode_UpdateFade {
// frame time in seconds (unbound global)
extern float BSShaderManager_St_fTimerValues_1;
// distant-terrain fade duration (unbound global)
extern float fFadeSeconds_uValue_str;

// src: PC_PDB_2019 (BGSDistantObjectBlock, reduced)
class BGSDistantObjectBlock
{
public:
    void UpdateLODFade(float afFade, bool abFadingOut);
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::Entry: state in bits 28-30 of the control word, data after the header)
    template <class T>
    class Entry
    {
    public:
        enum
        {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_RELEASING = 0x40000000
        };

        bool HasData() const
        {
            unsigned state = uiCtrl & STATE_MASK;
            return state == STATE_LOADED || state == STATE_RELEASING;
        }

        char m_entryHeader[0xc];
        volatile unsigned uiCtrl;   // 0c
        char m_entryLinks[0x10];
        T data;            // 20
    };

    // src: PC_PDB_2019 (BSResource::RHandleType, reduced)
    template <class T>
    class RHandleType
    {
    public:
        T GetData() const
        {
            if (pEntry && pEntry->HasData())
                return pEntry->data;
            return 0;
        }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (BGSTerrainNode, reduced)
class BGSTerrainManager;
class BGSTerrainNode
{
public:
    enum CONTENT_TYPE
    {
        CT_OBJECTS = 2
    };

    void UpdateFade();
    void UnloadData(CONTENT_TYPE aeType);

    BGSTerrainManager* pManager;                                              // 00
    void* ChunkHandle;                                           // 08
    BSResource::RHandleType<BGSDistantObjectBlock*> BlockHandle; // 10
    char m_unk18[0x28];
    enum NODE_STATE
    {
        NS_LOAD_STATE_MASK = 0x1e0,
        NS_LOAD_STATE_UNLOADED = 0x40,
        NS_FADING_IN = 15,
        NS_FADING_OUT = 16,
        NS_FADING_TO_UNLOAD = 17
    };

    bool GetState(unsigned auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }

    unsigned uiNodeState;    // 40
    unsigned uiNodeNumber;   // 44
    short sBaseCellX;        // 48
    short sBaseCellY;        // 4a
    float fFade;             // 4c
};

// src: PC_PDB_2019 0x1407c5c20
void BGSTerrainNode::UpdateFade()
{
    float fStep = BSShaderManager_St_fTimerValues_1 / fFadeSeconds_uValue_str;
    if (fStep >= 0.1f)
        fStep = 0.1f;

    if (GetState(NS_FADING_IN))
    {
        fFade += fStep;
        if (fFade > 1.0f)
        {
            fFade = 1.0f;
            uiNodeState &= ~(1u << NS_FADING_IN);
        }
    }
    else if (GetState(NS_FADING_OUT) || GetState(NS_FADING_TO_UNLOAD))
    {
        fFade -= fStep;
        if (!(fFade >= 0.0f))
        {
            fFade = 0.0f;
            UnloadData(CT_OBJECTS);
            if (GetState(NS_FADING_OUT))
                uiNodeState &= ~(1u << NS_FADING_OUT);
            else
                uiNodeState = (uiNodeState & ~((1u << NS_FADING_TO_UNLOAD) | NS_LOAD_STATE_MASK)) | NS_LOAD_STATE_UNLOADED;
        }
    }

    BGSDistantObjectBlock* pBlock = BlockHandle.GetData();
    if (pBlock)
        pBlock->UpdateLODFade(fFade, !GetState(NS_FADING_IN));
}
}   // namespace ns_BGSTerrainNode_UpdateFade

// @f4 0x1407c5f20  shared/distantterrain/BGSTerrainNode.cpp:209
// rewrite: sign (insights R1780)

// src: PC_PDB_2019 0x1407c5f20 (declaration types; members are read and written at byte offsets)

void BGSTerrainNode_UnloadData(uint8_t*, int32_t);
void BGSTerrainNode_UnloadDataRecurse(uint8_t*, int32_t);

void BGSTerrainNode_UnloadDataRecurse(uint8_t* self, int32_t aeDataToUnload)
{
    uint32_t v0;
    if (((uint8_t)(*(uint8_t*)(self + 0x40) & (uint8_t)0x1) == (uint8_t)0x0)) {
        BGSTerrainNode_UnloadData(self, aeDataToUnload);
    }
    if (((uint8_t)((uint8_t)aeDataToUnload & (uint8_t)0x2) != (uint8_t)0x0)) {
        ((fields::BGSTerrainNode *)self)->uiNodeState = (((fields::BGSTerrainNode *)self)->uiNodeState & 0xfffffe3fu);
        ((fields::BGSTerrainNode *)self)->uiNodeState = (((fields::BGSTerrainNode *)self)->uiNodeState | 0x20);
    }
    if (((uint8_t)((uint8_t)aeDataToUnload & (uint8_t)0x4) != (uint8_t)0x0)) {
        ((fields::BGSTerrainNode *)self)->uiNodeState = (((fields::BGSTerrainNode *)self)->uiNodeState & 0xfffff3ffu);
        ((fields::BGSTerrainNode *)self)->uiNodeState = (((fields::BGSTerrainNode *)self)->uiNodeState | 0x200);
    }
    v0 = 0;
    do {
        if ((*(int64_t *)&((fields::BGSTerrainNode *)self)->pChildren != (int64_t)0)) {
            if ((((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t *)&((fields::BGSTerrainNode *)self)->pChildren) != (int64_t)0)) {
                BGSTerrainNode_UnloadDataRecurse((uint8_t*)((((int64_t)v0 + ((int64_t)v0 * (int64_t)4)) << (uint8_t)0x4) + *(int64_t *)&((fields::BGSTerrainNode *)self)->pChildren), aeDataToUnload);
            }
        }
        v0 = (v0 + 1);
    } while (((int32_t)v0 < 4));
}

// @f4 0x1407c5fa0  shared/distantterrain/BGSTerrainNode.cpp:997
namespace ns_BGSTerrainNode_CheckIntersectsLoadedRange {
class TESWorldSpace;
struct BGSTerrainManager {
    uint8_t unk00[8];
    TESWorldSpace* key;
};

struct Holder {
    BGSTerrainManager* source;
};

struct View {
    uint8_t unk00[0x48];
    uint32_t extent;
    uint32_t origin;
    uint8_t unk50[8];
    void* blocker;
};

struct BGSTerrainNode {
    BGSTerrainManager* pManager;
    uint8_t unk08[0x38];
    uint32_t uiNodeState;
    uint8_t unk44[4];
    int16_t sBaseCellX;
    int16_t sBaseCellY;
    void CheckIntersectsLoadedRange();
};

extern View* tes_2;
extern uint32_t BGSTerrainNode_Settings_uGridsToLoad;
extern int32_t uGridsToLoad_uValue_str;
void* TES_GetWorldSpace(View* view);

void BGSTerrainNode::CheckIntersectsLoadedRange()
{
    void* key = pManager->key;
    if (key != TES_GetWorldSpace(tes_2) || tes_2->blocker != 0) {
        uiNodeState &= 0xffffbfff;
        return;
    }
    View* view = tes_2;
    int32_t left = view->extent;
    int32_t top = view->origin;
    uint32_t flags = uiNodeState;
    int32_t margin = BGSTerrainNode_Settings_uGridsToLoad >> 1;
    int32_t span = (flags >> 0x15) & 0x3fc;
    left -= margin;
    top -= margin;
    if (uGridsToLoad_uValue_str + left < sBaseCellX || left > sBaseCellX + span || uGridsToLoad_uValue_str + top < sBaseCellY || top > sBaseCellY + span)
        flags &= ~0x4000u;
    else
        flags |= 0x4000;
    uiNodeState = flags;
}
}   // namespace ns_BGSTerrainNode_CheckIntersectsLoadedRange

// @f4 0x1407c6100  shared/distantterrain/BGSTerrainNode.cpp:926
namespace ns_BGSTerrainNode_GetChunkForPoint {
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;

namespace BSResource {
    // A database entry: its state in the high bits of +0x0c, the loaded object at +0x20.
    // src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        enum {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY = 0x40000000
        };

        bool IsLoaded() const
        {
            const unsigned int uiState = uiFlags & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x20 - 0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    bool GetPointIsInNode(const NiPoint3& aPoint);
    BGSTerrainChunk* GetChunkForPoint(const NiPoint3& aPoint, bool abMapChunk);
    BGSDistantTreeBlock* GetTreeBlockForPoint(const NiPoint3& aPoint);

    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<BGSDistantTreeBlock> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6100
BGSTerrainChunk* BGSTerrainNode::GetChunkForPoint(const NiPoint3& aPoint, bool abMapChunk)
{
    if (GetPointIsInNode(aPoint)) {
        if (!GetStateBit(3) && ChunkHandle.IsLoaded()) {
            return ChunkHandle.Get();
        }
        if (abMapChunk && MapChunkHandle.IsLoaded()) {
            return MapChunkHandle.Get();
        }
        if (pChildren) {
            for (int i = 0; i < 4; ++i) {
                BGSTerrainChunk* pChunk = GetChild(i)->GetChunkForPoint(aPoint, abMapChunk);
                if (pChunk) {
                    return pChunk;
                }
            }
        }
    }
    return nullptr;
}
}   // namespace ns_BGSTerrainNode_GetChunkForPoint

// @f4 0x1407c61e0  shared/distantterrain/BGSTerrainNode.cpp:1141
namespace ns_BGSTerrainNode_GetTreeBlockForPoint {
class BGSTerrainChunk;
class BGSDistantObjectBlock;
class BGSDistantTreeBlock;

namespace BSResource {
    // A database entry: its state in the high bits of +0x0c, the loaded object at +0x20.
    // src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        enum {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY = 0x40000000
        };

        bool IsLoaded() const
        {
            const unsigned int uiState = uiFlags & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x20 - 0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    bool GetPointIsInNode(const NiPoint3& aPoint);
    BGSTerrainChunk* GetChunkForPoint(const NiPoint3& aPoint, bool abMapChunk);
    BGSDistantTreeBlock* GetTreeBlockForPoint(const NiPoint3& aPoint);

    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<BGSDistantTreeBlock> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c61e0
BGSDistantTreeBlock* BGSTerrainNode::GetTreeBlockForPoint(const NiPoint3& aPoint)
{
    if (GetPointIsInNode(aPoint)) {
        if (GetLevel() == pManager->iTreeLevel && TreeHandle.IsLoaded()) {
            return TreeHandle.Get();
        }
        if (GetLevel() > pManager->iTreeLevel && pChildren) {
            BGSDistantTreeBlock* pBlock = nullptr;
            for (int i = 0; i < 4; ++i) {
                pBlock = GetChild(i)->GetTreeBlockForPoint(aPoint);
                if (pBlock) {
                    break;
                }
            }
            return pBlock;
        }
    }
    return nullptr;
}
}   // namespace ns_BGSTerrainNode_GetTreeBlockForPoint

// @f4 0x1407c62c0  shared/distantterrain/BGSTerrainNode.cpp:963
struct Point2
{
    float x;
    float y;
};

struct TerrainNode;
bool BGSTerrainNode_GetPointIsInNode(const TerrainNode* node, const Point2& point);

struct TerrainNode
{
    uint8_t nodeData[0x30];
    TerrainNode* children;
    TerrainNode* parent;
    uint32_t packedSize;
    uint32_t nodeFlags;
    int16_t originX;
    int16_t originY;

    TerrainNode* Child(uint32_t index)
    {
        return children ? children + index : 0;
    }

    TerrainNode* BGSTerrainNode_GetNodeForPoint(const Point2& point, uint32_t size);
};

TerrainNode* TerrainNode::BGSTerrainNode_GetNodeForPoint(const Point2& point, uint32_t size)
{
    TerrainNode* found = 0;
    if (BGSTerrainNode_GetPointIsInNode(this, point))
    {
        if (size == ((packedSize >> 21) & 0x3fc))
            return this;

        if (children)
        {
            for (int32_t index = 0; index < 4; ++index)
            {
                found = Child(index)->BGSTerrainNode_GetNodeForPoint(point, size);
                if (found)
                    break;
            }
        }
    }
    return found;
}

// @f4 0x1407c6860  shared/distantterrain/BGSTerrainNode.cpp:863

float BGSTerrainNode_DistToSquareSq(NiPoint2 const& aCenter, float afWidth, NiPoint2 const& aPt)
{
    NiPoint2 corner = aCenter;
    float halfWidth = afWidth * 0.5f;
    corner.x -= halfWidth;
    corner.y -= halfWidth;

    float dx = 0.0f;
    if (aPt.x > corner.x) {
        corner.x += afWidth;
        if (aPt.x > corner.x)
            dx = aPt.x - corner.x;
    } else {
        dx = corner.x - aPt.x;
    }

    float dy = 0.0f;
    if (aPt.y > corner.y) {
        corner.y += afWidth;
        if (aPt.y > corner.y)
            dy = aPt.y - corner.y;
    } else {
        dy = corner.y - aPt.y;
    }

    return dy * dy + dx * dx;
}

// @f4 0x1407c6900  shared/distantterrain/BGSTerrainNode.cpp:1507
namespace ns_BGSTerrainNode_SetMapMode {

namespace BSResource {
    enum ErrorCode : int;

    // A cache entry: state in bits 28-30 of the flags, the loaded object at +0x20.  Reasoned layout.
    struct EntryBase {
        unsigned int GetState() const { return flags & 0x70000000; }
        bool IsLoaded() const { unsigned int s = GetState(); return s == 0x30000000 || s == 0x40000000; }

        uint8_t pNode[0x0c];
        volatile unsigned int flags;
        uint8_t unk10[0x20 - 0x10];
        void* pData;
    };
}

// src: PC_PDB_2019 (class name)
class BGSTerrainChunk {
public:
    void Attach();
    void Hide();
    void Show();

    uint8_t pNode[0x21];
    bool bAttached;
};


// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void Attach();

    void* pNode;
    NiAVObject* spNode;
    uint8_t unk10[0x29 - 0x10];
    bool bAttached;
};

class BGSTerrainNode;

// BGSBtrDB::Demand / BGSBtoDB::Demand (bound in the shared symbol map)
BSResource::ErrorCode BGSBtrDB_Demand(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);
BSResource::ErrorCode BGSBtoDB_Demand(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);

extern unsigned int BGSTerrainNode_Settings_uLockedTerrainLOD;   // land LOD level shown in map mode
extern unsigned int BGSTerrainNode_Settings_uLockedObjectMapLOD;   // object LOD level shown in map mode

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    uint8_t pNode[0x20];
    unsigned int uiMinLevel;
};

// src: PC_PDB_2019 (layout of the members used here)
class BGSTerrainNode {
public:
    void SetMapMode();

    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (flags >> 21) & 0x3fc; }
    bool IsLandRequested() const { return (flags >> 4) & 1; }
    bool AreObjectsRequested() const { return (flags >> 8) & 1; }

    BGSTerrainManager* pManager;
    BSResource::EntryBase* spPrevLand;
    BSResource::EntryBase* spPrevObjects;
    uint8_t unk18[0x20 - 0x18];
    BSResource::EntryBase* spLand;
    BSResource::EntryBase* spObjects;
    BGSTerrainNode* pChildren;     // four children, 0x50 bytes each
    uint8_t unk38[0x40 - 0x38];
    unsigned int flags;
    uint8_t unk44[0x48 - 0x44];
    short sX;
    short sY;
    uint8_t unk4C[0x50 - 0x4c];
};

// src: PC_PDB_2019 0x1407c6900
void BGSTerrainNode::SetMapMode()
{
    // Land LOD: show this node's chunk when it is at the map-mode level, otherwise hide the previous one.
    if (GetLODCellSize() == BGSTerrainNode_Settings_uLockedTerrainLOD && !IsLandRequested()) {
        if (!spLand && BGSBtrDB_Demand(spLand, this, GetLODCellSize(), sX, sY) == 1) {
            flags = (flags & ~0xeu) | 0x10;
        }
        if (spLand && spLand->IsLoaded()) {
            static_cast<BGSTerrainChunk*>(spLand->pData)->Attach();
            static_cast<BGSTerrainChunk*>(spLand->pData)->Show();
        }
    } else if (spPrevLand && spPrevLand->IsLoaded() && static_cast<BGSTerrainChunk*>(spPrevLand->pData)->bAttached) {
        static_cast<BGSTerrainChunk*>(spPrevLand->pData)->Hide();
    }

    // Object LOD, the same way.
    if (GetLODCellSize() == BGSTerrainNode_Settings_uLockedObjectMapLOD && !AreObjectsRequested()) {
        if (!spObjects && BGSBtoDB_Demand(spObjects, this, GetLODCellSize(), sX, sY) == 1) {
            flags = (flags & ~0xe0u) | 0x100;
        }
        if (spObjects && spObjects->IsLoaded()) {
            static_cast<BGSDistantObjectBlock*>(spObjects->pData)->Attach();
            static_cast<BGSDistantObjectBlock*>(spObjects->pData)->spNode->SetAppCulled(false);
        }
    } else if (spPrevObjects && spPrevObjects->IsLoaded() &&
               static_cast<BGSDistantObjectBlock*>(spPrevObjects->pData)->bAttached) {
        static_cast<BGSDistantObjectBlock*>(spPrevObjects->pData)->spNode->SetAppCulled(true);
    }

    if (GetLODCellSize() > pManager->uiMinLevel) {
        for (unsigned int i = 0; i < 4; ++i) {
            if (pChildren && &pChildren[i]) {
                pChildren[i].SetMapMode();
            }
        }
    }
}
}   // namespace ns_BGSTerrainNode_SetMapMode

// @f4 0x1407c6ae0  shared/distantterrain/BGSTerrainNode.cpp:1571
namespace ns_BGSTerrainNode_LeaveMapMode {

class BGSTerrainChunk
{
public:
    void Hide();
    void Detach();
    void Show();

    unsigned char terrainMeshData[0x21];
    bool attached;
};

class BGSDistantObjectBlock
{
public:
    void Detach();

    unsigned char blockData[8];
    NiAVObject* objectRoot;
    unsigned char instanceData[0x19];
    bool attached;
};

namespace BGSBtrDB
{
struct DBTraits;
}
namespace BGSBtoDB
{
struct DBTraits;
}

namespace BSResource
{
template <class Traits>
class EntryDB;
template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};
template <class Resource, class Args>
class Entry
{
public:
    bool IsReady() const
    {
        unsigned int state = status & 0x70000000u;
        return state == 0x30000000u || state == 0x40000000u;
    }

private:
    unsigned char resourceID[0xc];
    volatile unsigned int status;
    unsigned char entryLinks[0x10];

public:
    Resource resource;
};

template <class EntryType, class DB>
class RHandleType
{
public:
    EntryType* entry;

    bool IsReady() const { return entry && entry->IsReady(); }
};
}

namespace BGSBtrDB
{
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> Entry;
typedef BSResource::RHandleType<Entry, Database> Handle;
}
namespace BGSBtoDB
{
typedef BSResource::EntryDB<DBTraits> Database;
typedef BSResource::Entry<BGSDistantObjectBlock*, BSResource::EntryDBTraits<DBTraits, Database>::CArgs> Entry;
typedef BSResource::RHandleType<Entry, Database> Handle;
}

class BGSTerrainManager
{
public:
    unsigned char allocatorData[0x20];
    unsigned int minimumNodeSize;
};

extern unsigned int BGSTerrainNode_Settings_uLockedTerrainLOD;
extern unsigned int BGSTerrainNode_Settings_uLockedObjectMapLOD;

class BGSTerrainNode
{
public:
    void LeaveMapMode();

private:
    unsigned int GetNodeSize() const { return (state >> 21) & 0x3fcu; }
    BGSTerrainNode* GetChild(unsigned int index) const { return children ? &children[index] : 0; }

    BGSTerrainManager* manager;
    BGSBtrDB::Handle terrain;
    BGSBtoDB::Handle objects;
    void* trees;
    BGSBtrDB::Handle mapTerrain;
    BGSBtoDB::Handle mapObjects;
    BGSTerrainNode* children;
    BGSTerrainNode* parent;
    unsigned int state;
    float uiNodeNumber;
    short x;
    short y;
};

// src: PC_PDB_2019 0x1407c6ae0
void BGSTerrainNode::LeaveMapMode()
{
    if (GetNodeSize() == BGSTerrainNode_Settings_uLockedTerrainLOD) {
        if (mapTerrain.IsReady() && mapTerrain.entry != terrain.entry) {
            mapTerrain.entry->resource->Hide();
            mapTerrain.entry->resource->Detach();
        }
    } else if (terrain.IsReady() && terrain.entry->resource->attached) {
        terrain.entry->resource->Show();
    }

    if (GetNodeSize() == BGSTerrainNode_Settings_uLockedObjectMapLOD) {
        if (mapObjects.IsReady() && mapObjects.entry != objects.entry) {
            mapObjects.entry->resource->objectRoot->SetAppCulled(true);
            mapObjects.entry->resource->Detach();
        }
    } else if (objects.IsReady()) {
        BGSDistantObjectBlock* block = objects.entry->resource;
        if (block && block->attached) {
            block->objectRoot->SetAppCulled(false);
        }
    }

    if (GetNodeSize() > manager->minimumNodeSize) {
        for (unsigned int index = 0; index < 4; ++index) {
            BGSTerrainNode* child = GetChild(index);
            if (child) {
                child->LeaveMapMode();
            }
        }
    }
}
}   // namespace ns_BGSTerrainNode_LeaveMapMode

// @f4 0x1407c6c60  shared/distantterrain/BGSTerrainNode.cpp:1624
namespace ns_BGSTerrainNode_LoadMapData {

namespace BSResource {
    enum ErrorCode : int;

    // A cache entry: state in bits 28-30 of the flags, the loaded object at +0x20.  Reasoned layout.
    struct EntryBase {
        unsigned int GetState() const { return flags & 0x70000000; }
        bool IsLoaded() const { unsigned int s = GetState(); return s == 0x30000000 || s == 0x40000000; }

        uint8_t pNode[0x0c];
        volatile unsigned int flags;
        uint8_t unk10[0x20 - 0x10];
        void* pData;
    };
}

// src: PC_PDB_2019 (class name)
class BGSTerrainChunk {
public:
    void Attach();
    void Hide();
    void Show();

    uint8_t pNode[0x21];
    bool bAttached;
};


// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void Attach();

    void* pNode;
    NiAVObject* spNode;
    uint8_t unk10[0x29 - 0x10];
    bool bAttached;
};

class BGSTerrainNode;

// BGSBtrDB::Request / BGSBtoDB::Request (bound in the shared symbol map)
BSResource::ErrorCode BGSBtrDB_Request(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);
BSResource::ErrorCode BGSBtoDB_Request(BSResource::EntryBase*& arHandle, BGSTerrainNode* apNode, int aiLevel, short aX,
                                    short aY);
// BSResource::Replicate for terrain chunks / object blocks (bound in the shared symbol map): share a loaded handle
void BSResource_Replicate_BGSTerrainChunk(BSResource::EntryBase*& arTarget, BSResource::EntryBase* const& arSource);
void BSResource_Replicate_BGSDistantObjectBlock(BSResource::EntryBase*& arTarget, BSResource::EntryBase* const& arSource);

extern unsigned int BGSTerrainNode_Settings_uLockedTerrainLOD;   // land LOD level shown in map mode
extern unsigned int BGSTerrainNode_Settings_uLockedObjectMapLOD;   // object LOD level shown in map mode

// src: PC_PDB_2019 (class name)
class BGSTerrainManager {
public:
    uint8_t pNode[0x20];
    unsigned int uiMinLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    void LoadMapData();

    // LOD level (bits 23-30) times 4: the cell size of this node's level (4, 8, 16 or 32).
    uint32_t GetLODCellSize() const { return (uiNodeState >> 21) & 0x3fc; }
    bool IsLandRequested() const { return (uiNodeState >> 4) & 1; }
    bool AreObjectsRequested() const { return (uiNodeState >> 8) & 1; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::EntryBase* ChunkHandle;
    BSResource::EntryBase* BlockHandle;
    BSResource::EntryBase* TreeHandle;
    BSResource::EntryBase* MapChunkHandle;
    BSResource::EntryBase* MapBlockHandle;
    BGSTerrainNode* pChildren;     // four children, 0x50 bytes each
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6c60
void BGSTerrainNode::LoadMapData()
{
    // Map-mode land: share the normal chunk when there is one, otherwise request it.
    if (GetLODCellSize() == BGSTerrainNode_Settings_uLockedTerrainLOD && !IsLandRequested() && !MapChunkHandle) {
        if (ChunkHandle) {
            BSResource_Replicate_BGSTerrainChunk(MapChunkHandle, ChunkHandle);
        } else if (BGSBtrDB_Request(MapChunkHandle, this, GetLODCellSize(), sBaseCellX, sBaseCellY) == 1) {
            uiNodeState = (uiNodeState & ~0xeu) | 0x10;
        }
    }

    // Map-mode objects: share the loaded block, otherwise request it.
    if (GetLODCellSize() == BGSTerrainNode_Settings_uLockedObjectMapLOD && !AreObjectsRequested() && !MapBlockHandle) {
        if (BlockHandle && BlockHandle->IsLoaded()) {
            BSResource_Replicate_BGSDistantObjectBlock(MapBlockHandle, BlockHandle);
        } else if (BGSBtoDB_Request(MapBlockHandle, this, GetLODCellSize(), sBaseCellX, sBaseCellY) == 1) {
            uiNodeState = (uiNodeState & ~0xe0u) | 0x100;
        }
    }

    if (GetLODCellSize() > pManager->uiMinLevel) {
        for (unsigned int i = 0; i < 4; ++i) {
            GetChild(i)->LoadMapData();
        }
    }
}
}   // namespace ns_BGSTerrainNode_LoadMapData

// @f4 0x1407c6dd0  shared/distantterrain/BGSTerrainNode.cpp:1674
namespace ns_BGSTerrainNode_Show {
// src: PC_PDB_2019 (class name).  Reasoned: the culling setter is virtual slot 45; the flags word at +0x108.
class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual void VirtualFunction08();
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void VirtualFunction14();
    virtual void VirtualFunction15();
    virtual void VirtualFunction16();
    virtual void VirtualFunction17();
    virtual void VirtualFunction18();
    virtual void VirtualFunction19();
    virtual void VirtualFunction20();
    virtual void VirtualFunction21();
    virtual void VirtualFunction22();
    virtual void VirtualFunction23();
    virtual void VirtualFunction24();
    virtual void VirtualFunction25();
    virtual void VirtualFunction26();
    virtual void VirtualFunction27();
    virtual void VirtualFunction28();
    virtual void VirtualFunction29();
    virtual void VirtualFunction30();
    virtual void VirtualFunction31();
    virtual void VirtualFunction32();
    virtual void VirtualFunction33();
    virtual void VirtualFunction34();
    virtual void VirtualFunction35();
    virtual void VirtualFunction36();
    virtual void VirtualFunction37();
    virtual void VirtualFunction38();
    virtual void VirtualFunction39();
    virtual void VirtualFunction40();
    virtual void VirtualFunction41();
    virtual void VirtualFunction42();
    virtual void VirtualFunction43();
    virtual void VirtualFunction44();
    virtual void SetAppCulled(bool abAppCulled);   // slot 45

    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    uint8_t unk08[0x108 - 0x08];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();
    bool IsHidden() const { return !pNode || pNode->GetAppCulled(); }

    void* pUnk00;
    NiAVObject* pNode;
};

// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void* pUnk00;
    NiAVObject* pNode;
};

// src: PC_PDB_2019 (class and member names)
class BGSDistantTreeBlock {
public:
    void CullTrees(bool abCull);
};

namespace BSResource {
    // A database entry: its state in the high bits of +0x0c, the loaded object at +0x20.
    // src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        enum {
            STATE_MASK = 0x70000000,
            STATE_LOADED = 0x30000000,
            STATE_READY = 0x40000000
        };

        bool IsLoaded() const
        {
            const unsigned int uiState = uiFlags & STATE_MASK;
            return uiState == STATE_LOADED || uiState == STATE_READY;
        }

        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x20 - 0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
        T* Get() const { return pEntry->pData; }

        Entry<T>* pEntry;
    };
}

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace* pWorld;
    void* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    void Show(bool abShow);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<BGSDistantTreeBlock> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6dd0
void BGSTerrainNode::Show(bool abShow)
{
    if (GetLevel() <= 32) {
        BGSTerrainChunk* pChunk;
        if (ChunkHandle.pEntry && (pChunk = ChunkHandle.Get()) != nullptr && ChunkHandle.IsLoaded() &&
            abShow == pChunk->IsHidden()) {
            if (abShow) {
                ChunkHandle.Get()->Show();
            } else {
                ChunkHandle.Get()->Hide();
            }
        }
        if (BlockHandle.IsLoaded()) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock) {
                if (abShow) {
                    pBlock->pNode->SetAppCulled(false);
                } else {
                    pBlock->pNode->SetAppCulled(true);
                }
            }
        }
        if (TreeHandle.IsLoaded()) {
            BGSDistantTreeBlock* pTrees = TreeHandle.Get();
            if (pTrees) {
                pTrees->CullTrees(!abShow);
            }
        }
    }

    if (GetLevel() > pManager->iMinLevel) {
        for (unsigned int i = 0; i < 4; ++i) {
            BGSTerrainNode* pChild = pChildren ? &pChildren[i] : nullptr;
            pChild->Show(abShow);
        }
    }
}
}   // namespace ns_BGSTerrainNode_Show

// @f4 0x1407c6f30  shared/distantterrain/BGSTerrainNode.cpp:1435
namespace ns_BGSTerrainNode_CheckNodeIntersectsViewFrustum2D {
class NiPoint2 {
public:
    NiPoint2() {}
    NiPoint2(float x, float y) : x(x), y(y) {}

    float x, y;
};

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

class BGSTerrainManager {
    friend class BGSTerrainNode;
    unsigned char terrainState[0x40];
    NiPoint2 viewFrustumCorners[4];
};

class BGSTerrainNode {
public:
    bool CheckNodeIntersectsViewFrustum2D();

private:
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2&, const NiPoint2&, const NiPoint2* const);

    BGSTerrainManager* pManager;
    TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle ChunkHandle;
    TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle BlockHandle;
    TerrainResource<BGSDistantTreeBlock, BGSBttDB::DBTraits>::Handle TreeHandle;
    TerrainResource<BGSTerrainChunk, BGSBtrDB::DBTraits>::Handle MapChunkHandle;
    TerrainResource<BGSDistantObjectBlock, BGSBtoDB::DBTraits>::Handle MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

// src: PC_PDB_2019 0x1407c6f30
bool BGSTerrainNode::CheckNodeIntersectsViewFrustum2D()
{
    const int cellCount = (uiNodeState >> 21) & 0x3FC;
    const float side = static_cast<float>(cellCount * 4096);
    const float x = static_cast<float>(sBaseCellX * 4096);
    const float y = static_cast<float>(sBaseCellY * 4096);
    NiPoint2 corners[4];
    corners[0] = NiPoint2(x, y);
    corners[1] = NiPoint2(x, y + side);
    corners[2] = NiPoint2(x + side, y);
    corners[3] = NiPoint2(x + side, y + side);

    const NiPoint2* view = pManager->viewFrustumCorners;
    if (CheckBoxOnPositiveSideOfLine(view[2], view[0], corners)) {
        return false;
    }
    if (CheckBoxOnPositiveSideOfLine(view[1], view[0], corners)) {
        return false;
    }
    if (CheckBoxOnPositiveSideOfLine(view[3], view[1], corners)) {
        return false;
    }
    return !CheckBoxOnPositiveSideOfLine(view[2], view[3], corners);
}
}   // namespace ns_BGSTerrainNode_CheckNodeIntersectsViewFrustum2D

// @f4 0x1407c7070  shared/distantterrain/BGSTerrainNode.cpp:1697
extern "C" float fBlockLevel0Distance_uValue_str;
extern "C" float fBlockLevel1Distance_uValue_str;
extern "C" float fBlockLevel2Distance_uValue_str;
extern "C" float fBlockMaximumDistance_uValue_str;
extern "C" float fTreeLoadDistance_uValue_str;
extern "C" float fSplitDistanceMult_uValue_str;
extern "C" uint32_t uLockedTerrainLOD_uValue_str;
extern "C" uint32_t uLockedObjectMapLOD_uValue_str;
extern "C" uint32_t uGridsToLoad_uValue_str;

extern "C" float BGSTerrainNode_Settings;
extern "C" float BGSTerrainNode_Settings_fBlockLevel1DistanceSq;
extern "C" float BGSTerrainNode_Settings_fBlockLevel2DistanceSq;
extern "C" float BGSTerrainNode_Settings_fBlockMaximumDistanceSq;
extern "C" float BGSTerrainNode_Settings_fTreeLoadDistanceSq;
extern "C" float BGSTerrainNode_Settings_fSplitDistanceMult;
extern "C" uint32_t BGSTerrainNode_Settings_uLockedTerrainLOD;
extern "C" uint32_t BGSTerrainNode_Settings_uLockedObjectMapLOD;
extern "C" uint32_t BGSTerrainNode_Settings_uGridsToLoad;

// Fills the derived float table from the source values, squaring five of
// them and copying the remaining settings.  src: reasoned name
void InitGlobals()
{
    float a = fBlockLevel0Distance_uValue_str;
    float b = fBlockLevel1Distance_uValue_str;
    float c = fBlockLevel2Distance_uValue_str;

    BGSTerrainNode_Settings_uLockedTerrainLOD = uLockedTerrainLOD_uValue_str;
    BGSTerrainNode_Settings_uLockedObjectMapLOD = uLockedObjectMapLOD_uValue_str;

    BGSTerrainNode_Settings = a * a;
    BGSTerrainNode_Settings_fBlockLevel1DistanceSq = b * b;
    BGSTerrainNode_Settings_uGridsToLoad = uGridsToLoad_uValue_str;
    BGSTerrainNode_Settings_fBlockLevel2DistanceSq = c * c;

    float d = fBlockMaximumDistance_uValue_str;
    BGSTerrainNode_Settings_fBlockMaximumDistanceSq = d * d;

    float e = fTreeLoadDistance_uValue_str;
    BGSTerrainNode_Settings_fTreeLoadDistanceSq = e * e;

    BGSTerrainNode_Settings_fSplitDistanceMult = fSplitDistanceMult_uValue_str;
}

// @f4 0x1407c7110  shared/distantterrain/BGSTerrainNode.cpp:1716
struct Cell {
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
};

struct Grid {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* result;
    uint64_t unk38;
    uint64_t unk40;
    uint16_t low;
    uint16_t high;
};

Cell* BGSTerrainManager_AllotChildNodes(void* arg);
void* BGSTerrainNode_ctor(Cell* cell, void* owner, Grid* grid, uint32_t a, uint16_t b, uint32_t c);

void BGSTerrainNode_CreateChildren(Grid* self, uint32_t size)
{
    uint16_t low = self->low;
    uint16_t high = self->high;
    uint32_t half = size >> 1;
    uint16_t lowEnd = low + (uint16_t)half;
    uint16_t highEnd = high + (uint16_t)half;

    Cell* cell = BGSTerrainManager_AllotChildNodes(self->unk00);
    if (!cell)
        return;

    self->result = BGSTerrainNode_ctor(cell, self->unk00, self, self->low, self->high, half);

    cell = cell + 1;
    if (cell)
        BGSTerrainNode_ctor(cell, self->unk00, self, self->low, highEnd, half);

    cell = cell + 1;
    if (cell)
        BGSTerrainNode_ctor(cell, self->unk00, self, lowEnd, self->high, half);

    if (cell + 1)
        BGSTerrainNode_ctor(cell + 1, self->unk00, self, lowEnd, highEnd, half);
}

// @f4 0x1407c72f0  shared/distantterrain/BGSTerrainNode.cpp:790
namespace ns_BGSTerrainNode_ShouldSplitObjects {
// BGSTerrainNode::ShouldSplitObjects  // src: PDB 1.10.155

struct TESWorldSpace {
    char pad0[0x220];
    float fDistantLODMult;  // +0x220  // src: PDB 1.10.155
};

struct BGSTerrainManager {
    bool bMapMode;                 // +0x00
    char pad0[7];
    TESWorldSpace* pWorld;         // +0x08
    char pad1[0x10];
    unsigned int iMinLevel;        // +0x20
    char pad2[0x84];
    bool bLockedLOD;               // +0xa8
    char pad3[3];
    unsigned int uiLockedTerrainLOD;  // +0xac
};

struct BGSTerrainNode {
    BGSTerrainManager* pManager;   // +0x00
    char pad0[0x38];
    unsigned int uiNodeState;      // +0x40  // src: PDB 1.10.155

    bool QIntersectsLoadedRange() const { return ((uiNodeState >> 14) & 1) != 0; }  // src: reasoned
    BGSTerrainManager* QManager() { return pManager; }  // src: PDB 1.10.155

    char ShouldSplitObjects(const NiPoint3& viewPosition);
};

struct PlayerRegionState {
    char pad0[0x18];
    struct Data {
        char pad0[0x40];
        float OcclusionAccuracy;   // +0x58
        float LODMult;             // +0x5c  // src: PDB 1.10.155
    } MyData;
};

struct TerrainSettings {  // BGSTerrainNode::TerrainSettings  // src: PDB 1.10.155
    float fBlockLevel0DistanceSq;
    float fBlockLevel1DistanceSq;
    float fBlockLevel2DistanceSq;
    float fBlockMaximumDistanceSq;
    float fTreeLoadDistanceSq;
    float fSplitDistanceMult;
    unsigned int uLockedTerrainLOD;
    unsigned int uLockedObjectMapLOD;
    unsigned int uGridsToLoad;
};

struct TES {
    char pad0[0xd8];
    TESWorldSpace* pWorldSpace;  // +0xd8, returned by TES::GetWorldSpace
};

extern "C" TES* tes_2;
extern "C" PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;  // PlayerRegionState::QInstancePtr::pinstanceS  // src: PDB 1.10.155
extern "C" TerrainSettings BGSTerrainNode_Settings;     // BGSTerrainNode::Settings  // src: PDB 1.10.155

extern "C" TESWorldSpace* TES_GetWorldSpace(const TES* tes);  // TES::GetWorldSpace  // src: PDB 1.10.155
extern "C" float BGSTerrainNode_GetRangeSq(const BGSTerrainNode* node, const NiPoint3& viewPosition);  // BGSTerrainNode::GetRangeSq  // src: PDB 1.10.155

char BGSTerrainNode::ShouldSplitObjects(const NiPoint3& aViewPosition)
{
    unsigned int level = (uiNodeState >> 21) & 0x3FC;

    float distantLODMult;
    if (TES_GetWorldSpace(tes_2) != nullptr)
        distantLODMult = TES_GetWorldSpace(tes_2)->fDistantLODMult;
    else
        distantLODMult = pManager->pWorld->fDistantLODMult;
    distantLODMult *= BSTSingletonSDMBase_pinstanceS_PlayerRegionState->MyData.LODMult;

    if (level == pManager->iMinLevel)
        return false;
    if (pManager->bLockedLOD)
        return level != pManager->uiLockedTerrainLOD;
    if (QIntersectsLoadedRange())
        return true;

    float rangeSq = BGSTerrainNode_GetRangeSq(this, aViewPosition);

    float distanceSq;
    switch (level) {
    case 8:
        distanceSq = BGSTerrainNode_Settings.fBlockLevel0DistanceSq;
        break;
    case 0x10:
        distanceSq = BGSTerrainNode_Settings.fBlockLevel1DistanceSq;
        break;
    case 0x20:
        distanceSq = BGSTerrainNode_Settings.fBlockLevel2DistanceSq;
        break;
    default:
        return false;
    }
    return (distanceSq * distantLODMult > rangeSq) ? 1 : 0;
}
}   // namespace ns_BGSTerrainNode_ShouldSplitObjects

// @f4 0x1407c73f0  shared/distantterrain/BGSTerrainNode.cpp:842
namespace ns_BGSTerrainNode_ShouldLoadBlock {
extern float BGSTerrainNode_Settings_fBlockMaximumDistanceSq;
float BGSTerrainNode_GetRangeSq(void* a);

bool BGSTerrainNode_ShouldLoadBlock(void* a)
{
    return BGSTerrainNode_Settings_fBlockMaximumDistanceSq > BGSTerrainNode_GetRangeSq(a);
}
}   // namespace ns_BGSTerrainNode_ShouldLoadBlock

// @f4 0x1407c7420  shared/distantterrain/BGSTerrainNode.cpp:848
namespace ns_BGSTerrainNode_ShouldLoadTrees {
extern float BGSTerrainNode_Settings_fTreeLoadDistanceSq;  // threshold

struct BGSTerrainNode
{
	float BGSTerrainNode_GetRangeSq();  // current value

	bool BGSTerrainNode_ShouldLoadTrees();
};

// src: reasoned - true while the subject's value is below the threshold.
bool BGSTerrainNode::BGSTerrainNode_ShouldLoadTrees()
{
	return BGSTerrainNode_GetRangeSq() < BGSTerrainNode_Settings_fTreeLoadDistanceSq;
}
}   // namespace ns_BGSTerrainNode_ShouldLoadTrees

// @f4 0x1407c7450  shared/distantterrain/BGSTerrainNode.cpp:1380
namespace ns_BGSTerrainNode_CheckNodeVisible {
class BGSTerrainNode;
class TESWorldSpace;

// Switches that turn terrain visibility checks on or off (unnamed data).
extern bool BGSTerrainManager_bEnablePrecompVis;
extern bool BGSTerrainManager_bCameraAboveMaxHeight;

// Reasoned: an unnamed global whose pointer at +0x58 turns the checks off while set.
struct UnkVisibilityOwner {
    uint8_t unk00[0x58];
    void* pOverride;
};
extern UnkVisibilityOwner* tes_2;

// src: PC_PDB_2019 (class and member names)
class BGSTerrainVisibilityData {
public:
    bool QVisible(BGSTerrainNode* apNode) const;
};

// src: PC_PDB_2019 (class and member names)
class TESWorldSpace {
public:
    class TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

// src: PC_PDB_2019 (class and member names)
class TESObjectCELL {
public:
    bool IsInterior() const { return (sCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? nullptr : pWorldSpace; }
    BGSTerrainVisibilityData* GetVisibilityData();
    void GetDataXandY(int& arX, int& arY) const;

    uint8_t unk00[0x40];
    unsigned short sCellFlags;
    uint8_t unk42[0xc8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace* pWorld;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    bool CheckNodeVisible(TESObjectCELL* apCurrentCell, bool abStrict);

    BGSTerrainManager* pManager;
};

// src: PC_PDB_2019 0x1407c7450
bool BGSTerrainNode::CheckNodeVisible(TESObjectCELL* apCurrentCell, bool abStrict)
{
    if (!BGSTerrainManager_bEnablePrecompVis) {
        return true;
    }
    if (tes_2->pOverride || BGSTerrainManager_bCameraAboveMaxHeight) {
        return true;
    }

    TESWorldSpace* pManagerWorld = pManager->pWorld;
    const bool bSameWorld = pManagerWorld == apCurrentCell->GetWorldSpace();
    if (abStrict) {
        BGSTerrainVisibilityData* pData = apCurrentCell->GetVisibilityData();
        if (pData && bSameWorld) {
            return pData->QVisible(this);
        }
        return true;
    }

    {
        int iy32;
        int ix32;
        apCurrentCell->GetDataXandY(ix32, iy32);
        TESWorldSpace* pWorld = apCurrentCell->GetWorldSpace();
        if (bSameWorld) {
            const int iCellX = static_cast<short>(ix32);
            const int iCellY = static_cast<short>(iy32);
            for (short i = -1; i <= 1; ++i) {
                for (short j = -1; j <= 1; ++j) {
                    const unsigned int uiKey = ((iCellX + i) << 16) | static_cast<unsigned short>(iCellY + j);
                    TESObjectCELL* pCell = pWorld->GetCellFromKey(uiKey);
                    if (!pCell) {
                        return true;
                    }
                    BGSTerrainVisibilityData* pData = pCell->GetVisibilityData();
                    if (!pData) {
                        return true;
                    }
                    if (pData->QVisible(this)) {
                        return true;
                    }
                }
            }
            return false;
        }
        return true;
    }
}
}   // namespace ns_BGSTerrainNode_CheckNodeVisible

// @f4 0x1407c75e0  shared/distantterrain/BGSTerrainNode.cpp:1461
namespace ns_BGSTerrainNode_CheckBoxOnPositiveSideOfLine {
class NiPoint2
{
public:
    float x;
    float y;

    NiPoint2 operator-(const NiPoint2& other) const
    {
        NiPoint2 difference = *this;
        difference.x -= other.x;
        difference.y -= other.y;
        return difference;
    }
};

class BGSTerrainNode
{
    bool CheckBoxOnPositiveSideOfLine(const NiPoint2& start, const NiPoint2& end, const NiPoint2* const corners);
};

// src: PC_PDB_2019 0x1407c75e0
bool BGSTerrainNode::CheckBoxOnPositiveSideOfLine(const NiPoint2& start, const NiPoint2& aLine1,
                                                 const NiPoint2* const aCorners)
{
    {
        const NiPoint2 edge = aLine1 - start;
        const NiPoint2 offset = aCorners[0] - start;
        if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
            return false;
        }
    }
    {
        const NiPoint2 edge = aLine1 - start;
        const NiPoint2 offset = aCorners[1] - start;
        if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
            return false;
        }
    }
    {
        const NiPoint2 edge = aLine1 - start;
        const NiPoint2 offset = aCorners[2] - start;
        if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
            return false;
        }
    }
    const NiPoint2 edge = aLine1 - start;
    const NiPoint2 offset = aCorners[3] - start;
    if (edge.x * offset.y - offset.x * edge.y > 0.0f) {
        return false;
    }
    return true;
}
}   // namespace ns_BGSTerrainNode_CheckBoxOnPositiveSideOfLine

// @f4 0x1407c78d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSTerrainNode_lambda_f20c04a7_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSTerrainNode_lambda_f20c04a7_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSTerrainNode_lambda_f20c04a7_operator_call

// @f4 0x1407c79c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSTerrainNode_lambda_0db21b38_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSTerrainNode_lambda_0db21b38_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSTerrainNode_lambda_0db21b38_operator_call

// @f4 0x1407c79e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTerrainNode_lambda_0db21b38_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x1407c7a80  bsresource/bsresourceentryqueue.h:275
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

void BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(void* context, QueueNode* node, uint32_t index);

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
void BSResource_EntryBucketQueue_Process_lambda_43a7d6e3(SlotRing* ring, Owner* owner)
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
        BSResource_EntryDBBase_ReleaseEntry_BGSBttDB(owner->context, node, index);
    }
}

// @f4 0x1407c7ef0  shared/distantterrain/BGSTerrainManager.h:190
namespace ns_BGSTerrainManager_AddFadeNode {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        uint32_t currentCapacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(T));
        if (index != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class TESWorldSpace;
class BGSTerrainNode;

class BGSTerrainManager {
public:
    struct CullState {
        bool unk0;
        bool unk1;
        bool unk2;
        bool unk3;
        bool unk4;
    };

    struct QuickCullData {
        float unk00[8];
    };

    void AddFadeNode(BGSTerrainNode* apNode);

    bool bMapMode;
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    int16_t sMinCellX;
    int16_t sMinCellY;
    uint32_t iMaxLevel;
    uint32_t iMinLevel;
    uint32_t iRootLevel;
    uint32_t iSegmentedBlockLevel;
    uint32_t iTreeLevel;
    CullState SavedCullState;
    CullState ActiveCullState;
    bool bCullActive;
    bool bNeedsImmediateUpdate;
    bool bInitialUpdateDone;
    bool bHasLOD;
    QuickCullData CullData;
    bool bStaticDataLoaded;
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> UpdateNodes;
    uint32_t uiNextUpdateNode;
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    uint32_t uiLockedTerrainLOD;
    uint32_t uiLockedObjectLOD;
    uint32_t uiTotalChildNodes;
    uint8_t* pChildNodeBufferStart;
    uint8_t* pChildNodeBufferCurr;
    uint8_t* pChildNodeBufferEnd;
    uint32_t uiNodeCount;
    uint32_t LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator> FadeNodeA;
};

// src: PC_PDB_2019 0x1407c7ef0
void BGSTerrainManager::AddFadeNode(BGSTerrainNode* apNode)
{
    FadeNodeA.Add(apNode);
}
}   // namespace ns_BGSTerrainManager_AddFadeNode

// @f4 0x1407c7f50  shared/distantterrain/BGSTerrainManager.h:189
namespace ns_BGSTerrainManager_AddUpdateNode {
struct ListedObject;

// BSTArray<ListedObject*>: the shared heap block followed by the element count.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ListedObject** items() const { return static_cast<ListedObject**>(data); }

    // Grows the array by one slot and stores the pointer in it.
    void PushBack(ListedObject* const& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(ListedObject*));
        if (index != (uint32_t)-1)
            new (&items()[index]) ListedObject*(item);
    }
};

// Owner of an object list at 0x68.
struct BGSTerrainManager
{
    uint8_t unk00[0x68];
    ObjectPointerArray objects;  // 0x68

    void BGSTerrainManager_AddUpdateNode(ListedObject* object);
};

// Appends an object to the list.
void BGSTerrainManager::BGSTerrainManager_AddUpdateNode(ListedObject* apNode)
{
    objects.PushBack(apNode);
}
}   // namespace ns_BGSTerrainManager_AddUpdateNode

// @f4 0x1407c8040  shared/distantterrain/BGSTerrainNode.cpp:741
namespace ns_BGSTerrainNode_GetInRangeSq {
class BGSTerrainNode;
float BGSTerrainNode_GetRangeSq(void* a, void* b);

bool BGSTerrainNode_GetInRangeSq(BGSTerrainNode* a, void* aViewPosition, float afRangeSq)
{
    return afRangeSq > BGSTerrainNode_GetRangeSq(a, aViewPosition);
}
}   // namespace ns_BGSTerrainNode_GetInRangeSq

// @f4 0x1407c8090  shared/distantterrain/BGSTerrainNode.cpp:749
namespace ns_BGSTerrainNode_GetRangeSq {
// src: PC_PDB_2019 0x1407c8090
// BGSTerrainNode::GetRangeSq: squared 2D distance from the view position to the node's square footprint.

class BGSTerrainManager;


// The world size of one cell (a runtime-initialised float in .data).
extern float BGSTerrainNode_fCellWidth;

// src: PC_PDB_2019 (BGSTerrainNode, 0x50 bytes; the resource handles are opaque here)
class BGSTerrainNode
{
public:
    float GetRangeSq(const NiPoint3& aViewPosition);

    unsigned int GetLODLevel() const { return (uiNodeState >> 23) & 0xff; }
    unsigned int GetCellCount() const { return GetLODLevel() << 2; }

    NiPoint2 GetOrigin2D() const
    {
        NiPoint2 kOrigin;
        kOrigin.x = (float)sBaseCellX * BGSTerrainNode_fCellWidth;
        kOrigin.y = (float)sBaseCellY * BGSTerrainNode_fCellWidth;
        return kOrigin;
    }

    NiPoint2 GetCenter2D(__int64 auiCells) const
    {
        const float fHalfSize = (float)auiCells * BGSTerrainNode_fCellWidth * 0.5f;
        const NiPoint2 kOrigin = GetOrigin2D();
        NiPoint2 kCenter;
        kCenter.x = kOrigin.x + fHalfSize;
        kCenter.y = kOrigin.y + fHalfSize;
        return kCenter;
    }

    BGSTerrainManager* pManager;
    void* ChunkHandle;
    void* BlockHandle;
    void* TreeHandle;
    void* MapChunkHandle;
    void* MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;
};

float BGSTerrainNode::GetRangeSq(const NiPoint3& aViewPosition)
{
    NiPoint2 center2D;
    center2D = GetCenter2D(GetCellCount());
    const float fSize = (float)((int)GetCellCount() << 12);
    const float fViewX = aViewPosition.x;
    const float fViewY = aViewPosition.y;

    float fMinX = center2D.x - fSize * 0.5f;
    float fMinY = center2D.y - fSize * 0.5f;

    float fDX = 0.0f;
    if (fViewX > fMinX)
    {
        const float fMaxX = fMinX + fSize;
        if (fViewX > fMaxX)
            fDX = fViewX - fMaxX;
    }
    else
    {
        fDX = fMinX - fViewX;
    }

    float fDY = 0.0f;
    if (fViewY > fMinY)
    {
        const float fMaxY = fMinY + fSize;
        if (fViewY > fMaxY)
            fDY = fViewY - fMaxY;
    }
    else
    {
        fDY = fMinY - fViewY;
    }

    return fDX * fDX + fDY * fDY;
}
}   // namespace ns_BGSTerrainNode_GetRangeSq

// @f4 0x142a677e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode

// @f4 0x142a677f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode

// @f4 0x142a67800  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainNode);
}

// @f4 0x142a67810  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainNode {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainNode

// @f4 0x142a67820  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode

// @f4 0x142a67830  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode

// @f4 0x142a67840  shared/distantterrain/BGSTerrainNode.cpp:70
extern float BGSTerrainNode_fCellWidth;

void init_BGSTerrainNode_fCellWidth()
{
    BGSTerrainNode_fCellWidth = 4096.0f;
}

// @f4 0x142bbee90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTerrainNode

// @f4 0x142bbeea0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantObjectBlock_BGSTerrainNode

// @f4 0x142bbeeb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDistantTreeBlock_BGSTerrainNode

// @f4 0x142bbeec0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainChunk_BGSTerrainNode()
{
}

// @f4 0x142bbeed0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSTerrainNode

// @f4 0x142bbeee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSTerrainNode

// @f4 0x142bbf070
namespace ns_atexit_fFadeSeconds {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fFadeSeconds:TerrainManager".
extern SettingT<INISettingCollection> fFadeSeconds;

// Exit-time destructor of the INI setting "fFadeSeconds:TerrainManager".  src: STRING "fFadeSeconds:TerrainManager" (the setting's key)
void DestroyINISetting_fFadeSeconds_TerrainManager()
{
    fFadeSeconds.~SettingT();
}
}   // namespace ns_atexit_fFadeSeconds

// @f4 0x142bbf0f0
namespace ns_atexit_fTreeLoadDistance {
extern "C" void SettingT_INIPrefSettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INIPrefSettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INIPrefSettingCollection_pCollection;

// src: STRING "fTreeLoadDistance:TerrainManager" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fTreeLoadDistance;

void SettingDestructor_fTreeLoadDistance_TerrainManager()
{
    fTreeLoadDistance = &SettingT_INIPrefSettingCollection_vftable;

    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Remove(&fTreeLoadDistance);

    Setting_dtor(&fTreeLoadDistance);
}
}   // namespace ns_atexit_fTreeLoadDistance
