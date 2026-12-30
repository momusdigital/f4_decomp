// Functions of shared/distantterrain/BGSTerrainNode in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "Setting.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "types/BGSTerrainManager.h"
#include "types/BGSDistantTreeBlock.h"
#include "types/TESObjectCELL.h"
#include "types/BSGeometrySegmentData.h"
#include "types/NiNode.h"
#include "types/BGSTerrainNode.h"

// @f4 0x1407c4e50  shared/distantterrain/BGSTerrainNode.cpp:87
namespace ns_BGSTerrainNode_ctor {
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Adds an item when there is room.  src: reasoned
    uint32_t Add(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
};

class BGSTerrainNode;
// The distant terrain's node tree.  src: PC_PDB_2019 (class name, field names)
class BGSTerrainManager {
public:
    bool bMapMode;
    class TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    // The fields from iRootLevel to bStaticDataLoaded.  src: reasoned
    char iRootLevel[0x44];
    PointerArray<BGSTerrainNode*> UpdateNodes;
    // The fields from uiNextUpdateNode to pChildNodeBufferEnd.  src: reasoned
    char uiNextUpdateNode[0x50];
    unsigned int uiNodeCount;
};

// One node of the distant terrain tree.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSTerrainNode {
public:
    // src: PC_PDB_2019 (bound name)
    BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asBaseCellX, short asBaseCellY, unsigned int aiLevel);
    // The flag of a level of detail.  src: reasoned
    static __forceinline uint32_t GetLODFlag(unsigned int aiLevel)
    {
        switch (aiLevel) {
        case 4: return 0x800000;
        case 8: return 0x1000000;
        case 0x10: return 0x2000000;
        case 0x20: return 0x4000000;
        case 0x40: return 0x8000000;
        case 0x80: return 0x10000000;
        case 0x100: return 0x20000000;
        case 0x200: return 0x40000000;
        default: return 0;
        }
    }
    BGSTerrainManager* pManager;
    // Resource handles (BSResource::RHandleType) of the node's chunk, objects and trees.  src: PC_PDB_2019 (field names)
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
    // The fade value, 1 when built.  src: PC_PDB_2019 (field name); type src: reasoned (a float with a constructor)
    struct Fade { Fade() : f(1.0f) {} float f; } fFade;
private:
    // src: PC_PDB_2019 (bound name)
    void CreateChildren(unsigned int aiLevel);
};

BGSTerrainNode::BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asBaseCellX, short asBaseCellY,
                               unsigned int aiLevel)
    : pManager(apManager), ChunkHandle(0), BlockHandle(0), TreeHandle(0), MapChunkHandle(0), MapBlockHandle(0), uiNodeState(0)
{
    MemoryContextScope context(0x51);
    uint32_t uiNextID = pManager->uiNodeCount;
    pManager->uiNodeCount = uiNextID + 1;
    uiNodeNumber = uiNextID;
    pParent = apParent;
    sBaseCellX = asBaseCellX;
    sBaseCellY = asBaseCellY;
    pChildren = 0;
    if (aiLevel <= pManager->iMaxLevel)
        uiNodeState = (uiNodeState & 0xfffff223) | 0x222;
    else
        uiNodeState = 1;
    uiNodeState |= GetLODFlag(aiLevel);
    if (aiLevel > pManager->iMinLevel)
        CreateChildren(aiLevel);
    else
        pChildren = 0;
    if (aiLevel == pManager->iMaxLevel)
        pManager->UpdateNodes.Add(this);
}
}   // namespace ns_BGSTerrainNode_ctor

// @f4 0x1407c51b0  shared/distantterrain/BGSTerrainNode.cpp:250
namespace ns_BGSTerrainNode_Update {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class BGSTerrainNode;
class BGSDistantObjectBlock;



// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    void UpdateToggles();
    BGSTerrainNode* pUnk00;
    NiNode* pNode;
    uint8_t pad10[0x19];
    bool bHasToggles;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();

    BGSTerrainNode* pNode;
    NiAVObject* spLandMesh;
    NiNode* spWaterNode;
};

namespace BSResource {
    // A database entry; the loaded object is at +0x20.  src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        uint8_t unk00[0x0c];
        volatile unsigned int uiFlags;
        uint8_t unk10[0x10];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
        bool IsLoaded() const {
            if (!pEntry) {
                return false;
            }
            unsigned int uiState = pEntry->uiFlags & 0x70000000u;
            return uiState == 0x30000000u || uiState == 0x40000000u;
        }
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
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    uint8_t pad2c[0x7c];
    bool bForceVisible;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CONTENT_TERRAIN = 1,
        CONTENT_OBJECTS = 2
    };

    enum NodeState {
        NODE_FADE_OUT = 0x10000
    };

    void Update(const NiPoint3& aViewPos, TESObjectCELL* apCurrentCell, unsigned int aeUpdateWhat);
    void CheckIntersectsLoadedRange();
    bool UpdateTerrain(const NiPoint3& aViewPosition, bool abNodeVisibleLoose, bool abNodeVisibleStrict);
    bool UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                      bool abUpdateObjects, bool abUpdateVisibility);
    bool UpdateTrees(const NiPoint3& aViewPosition, bool abNodeVisibleLoose, bool abNodeVisibleStrict);
    void StartFadeRecurse(NodeState aeState);
    void UpdateBlockVisibility();
    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);
    void UpdateWaterVisibility(NiNode* apWaterNode);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return TestStateBit(uiNodeState, auiBit); }
    static bool TestStateBit(unsigned int auiState, unsigned int auiBit) { return ((auiState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<void> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<void> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

private:
    bool CheckNodeVisible(TESObjectCELL* apCurrentCell, bool abLoose);
    bool ShouldSplitObjects(const NiPoint3& aViewPosition);
    float GetRangeSq(const NiPoint3& aViewPosition);
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode* apNode, const BGSTerrainNode::CONTENT_TYPE& aeType);
};

// The terrain update manager and the object LOD range (unnamed data)
extern BGSTerrainUpdateManager* BGSTerrainManager_pUpdateManager;
extern float BGSTerrainNode_Settings_fBlockMaximumDistanceSq;


void BGSTerrainNode::Update(const NiPoint3& aViewPos, TESObjectCELL* apCurrentCell, unsigned int aeUpdateWhat) {
    if (pManager->bMapMode) {
        return;
    }

    CheckIntersectsLoadedRange();

    unsigned int uiChildUpdate = 0;
    bool bVisStrict;
    bool bVisLoose;
    if (apCurrentCell) {
        bVisStrict = CheckNodeVisible(apCurrentCell, false);
        bVisLoose = CheckNodeVisible(apCurrentCell, true);
    } else {
        bVisStrict = true;
        bVisLoose = true;
    }

    if (aeUpdateWhat == 0x20) {
        if (GetStateBit(14)) {
            UpdateBlocks(aViewPos, bVisLoose, bVisStrict, false, true);
        }
        return;
    }

    if (aeUpdateWhat == 0x80) {
        if (BlockHandle.IsLoaded()) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock->bHasToggles) {
                pBlock->UpdateToggles();
            }
        }
        uiChildUpdate = 0x80;
    } else {
        if (pManager->bForceVisible) {
            bVisStrict = true;
            bVisLoose = true;
        }

        unsigned int uiUpdateTerrain = aeUpdateWhat & 1;
        if (uiUpdateTerrain) {
            if (UpdateTerrain(aViewPos, bVisLoose, bVisStrict)) {
                uiChildUpdate = 1;
            }
        }

        bool bUpdateBlocks = (aeUpdateWhat & 2) != 0;
        bool bUpdateVis = (aeUpdateWhat & 0x20) != 0;
        if (bUpdateBlocks || bUpdateVis) {
            if (UpdateBlocks(aViewPos, bVisLoose, bVisStrict, bUpdateBlocks, bUpdateVis)) {
                if (bUpdateBlocks) {
                    uiChildUpdate |= 2;
                }
                if (bUpdateVis) {
                    uiChildUpdate |= 0x20;
                }
            }
        }

        if (aeUpdateWhat & 0x80) {
            if (BlockHandle.IsLoaded()) {
                BGSDistantObjectBlock* pBlock = BlockHandle.Get();
                if (pBlock->bHasToggles) {
                    pBlock->UpdateToggles();
                }
            }
            uiChildUpdate |= 0x80;
        }

        if (aeUpdateWhat & 4) {
            if (UpdateTrees(aViewPos, bVisLoose, bVisStrict)) {
                uiChildUpdate |= 4;
            }
        }

        if ((aeUpdateWhat & 0x40) && !uiUpdateTerrain) {
            uiChildUpdate |= 0x40;
            if (GetStateBit(2) && GetLevel() == pManager->iMinLevel) {
                NiNode* pWater = ChunkHandle.Get()->spWaterNode;
                if (pWater) {
                    UpdateWaterVisibility(pWater);
                }
            }
        }
    }

    if (uiChildUpdate) {
        for (int i = 0; i < 4; ++i) {
            BGSTerrainNode* pChild = GetChild(i);
            if (pChild) {
                pChild->Update(aViewPos, apCurrentCell, uiChildUpdate);
            }
        }
    }
}

// src: PC_PDB_2019 0x1407c5600
bool BGSTerrainNode::UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                                  bool abUpdateObjects, bool abUpdateVisibility)
{
    ScopedMemoryContext kContext(0x54);
    bool bSplit = false;
    const unsigned int uiState = uiNodeState;

    if (TestStateBit(uiState, 8)) {
        return false;
    }

    if (abUpdateObjects) {
        if (!abNodeVisibleLoose) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }
        if (GetRangeSq(aViewPosition) >= BGSTerrainNode_Settings_fBlockMaximumDistanceSq) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }

        const bool bSplitState = GetStateBit(0);
        const bool bShouldSplit = ShouldSplitObjects(aViewPosition);
        if (bSplitState || bShouldSplit) {
            bSplit = true;
        } else if (GetLevel() <= 32 && !BlockHandle.pEntry) {
            BGSTerrainManager_pUpdateManager->RequestExistence(this, CONTENT_OBJECTS);
        }

        if (GetStateBit(7)) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock) {
                if (abNodeVisibleStrict) {
                    pBlock->pNode->SetAppCulled(false);
                } else {
                    pBlock->pNode->SetAppCulled(true);
                }
            }
        }
    }

    if (abUpdateVisibility && GetLevel() == pManager->iSegmentedBlockLevel) {
        UpdateBlockVisibility();
    }
    return bSplit;
}
}   // namespace ns_BGSTerrainNode_Update

// @f4 0x1407c5470  shared/distantterrain/BGSTerrainNode.cpp:342
namespace ns_BGSTerrainNode_UpdateTerrain {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class NiNode;
class BGSTerrainNode;

// src: PC_PDB_2019 (class name).  Reasoned: the culled flag is bit 0 of the flags word at +0x108.
class NiAVObject {
public:
    bool GetAppCulled() const { return (uiFlags & 1) != 0; }

    uint8_t unk00[0x108];
    unsigned int uiFlags;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();

    BGSTerrainNode* pNode;
    NiAVObject* spLandMesh;
    NiNode* spWaterNode;
};

namespace BSResource {
    // A database entry; the loaded object is at +0x20.  src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        uint8_t unk00[0x20];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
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
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CONTENT_TERRAIN = 1
    };

    bool UpdateTerrain(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose);
    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);
    void UpdateWaterVisibility(NiNode* apWaterNode);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return ((uiNodeState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<void> BlockHandle;
    BSResource::RHandleType<void> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<void> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

private:
    bool ShouldSplitTerrain(const NiPoint3& aViewPosition);
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode* apNode, const BGSTerrainNode::CONTENT_TYPE& aeType);
};

// The terrain update manager (unnamed data)
extern BGSTerrainUpdateManager* BGSTerrainManager_pUpdateManager;

// src: PC_PDB_2019 0x1407c5470
bool BGSTerrainNode::UpdateTerrain(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose)
{
    ScopedMemoryContext kContext(0x52);
    bool bSplit = false;
    const unsigned int uiLevel = GetLevel();

    if (GetStateBit(4)) {
        return false;
    }

    if (!abNodeVisibleLoose) {
        if (GetStateBit(2) || GetStateBit(3)) {
            if (!GetStateBit(0)) {
                UnloadData(CONTENT_TERRAIN);
            }
            for (int i = 0; i < 4; ++i) {
                BGSTerrainNode* pChild = GetChild(i);
                if (pChild) {
                    pChild->UnloadDataRecurse(CONTENT_TERRAIN);
                }
            }
        }
        return false;
    }

    if (GetStateBit(0) || ShouldSplitTerrain(aViewPosition)) {
        bSplit = true;
    } else if (uiLevel <= 32 && !ChunkHandle.pEntry) {
        BGSTerrainManager_pUpdateManager->RequestExistence(this, CONTENT_TERRAIN);
    }

    if (GetStateBit(2)) {
        BGSTerrainChunk* pChunk = ChunkHandle.Get();
        NiNode* pWaterNode = pChunk->spWaterNode;
        if (pWaterNode && uiLevel == pManager->iMinLevel) {
            UpdateWaterVisibility(pWaterNode);
        }
        if (abNodeVisibleStrict) {
            if (!pChunk->spLandMesh || pChunk->spLandMesh->GetAppCulled()) {
                pChunk->Show();
            }
        } else {
            if (pChunk->spLandMesh && !pChunk->spLandMesh->GetAppCulled()) {
                pChunk->Hide();
            }
        }
    }
    return bSplit;
}
}   // namespace ns_BGSTerrainNode_UpdateTerrain

// @f4 0x1407c5600  shared/distantterrain/BGSTerrainNode.cpp:439
namespace ns_BGSTerrainNode_UpdateBlocks {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class BGSTerrainNode;
class BGSDistantObjectBlock;



// src: PC_PDB_2019 (class name)
class BGSDistantObjectBlock {
public:
    BGSTerrainNode* pUnk00;
    NiNode* pNode;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainChunk {
public:
    void Show();
    void Hide();

    BGSTerrainNode* pNode;
    NiAVObject* spLandMesh;
    NiNode* spWaterNode;
};

namespace BSResource {
    // A database entry; the loaded object is at +0x20.  src: PC_PDB_2019 (class name); reasoned layout.
    template <class T>
    class Entry {
    public:
        uint8_t unk00[0x20];
        T* pData;
    };

    // src: PC_PDB_2019 (class name)
    template <class T>
    class RHandleType {
    public:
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
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainNode {
public:
    enum CONTENT_TYPE {
        CONTENT_TERRAIN = 1,
        CONTENT_OBJECTS = 2
    };

    enum NodeState {
        NODE_FADE_OUT = 0x10000
    };

    bool UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                      bool abUpdateObjects, bool abUpdateVisibility);
    void StartFadeRecurse(NodeState aeState);
    void UpdateBlockVisibility();
    void UnloadData(CONTENT_TYPE aeType);
    void UnloadDataRecurse(CONTENT_TYPE aeType);
    void UpdateWaterVisibility(NiNode* apWaterNode);
    unsigned int GetLevel() const { return ((uiNodeState >> 23) & 0xff) << 2; }
    bool GetStateBit(unsigned int auiBit) const { return TestStateBit(uiNodeState, auiBit); }
    static bool TestStateBit(unsigned int auiState, unsigned int auiBit) { return ((auiState >> auiBit) & 1) != 0; }
    BGSTerrainNode* GetChild(unsigned int auiIndex) const { return pChildren ? &pChildren[auiIndex] : nullptr; }

    BGSTerrainManager* pManager;
    BSResource::RHandleType<BGSTerrainChunk> ChunkHandle;
    BSResource::RHandleType<BGSDistantObjectBlock> BlockHandle;
    BSResource::RHandleType<void> TreeHandle;
    BSResource::RHandleType<BGSTerrainChunk> MapChunkHandle;
    BSResource::RHandleType<void> MapBlockHandle;
    BGSTerrainNode* pChildren;
    BGSTerrainNode* pParent;
    unsigned int uiNodeState;
    unsigned int uiNodeNumber;
    short sBaseCellX;
    short sBaseCellY;
    float fFade;

private:
    bool ShouldSplitObjects(const NiPoint3& aViewPosition);
    float GetRangeSq(const NiPoint3& aViewPosition);
};

// src: PC_PDB_2019 (class and member names)
class BGSTerrainUpdateManager {
public:
    bool RequestExistence(BGSTerrainNode* apNode, const BGSTerrainNode::CONTENT_TYPE& aeType);
};

// The terrain update manager and the object LOD range (unnamed data)
extern BGSTerrainUpdateManager* BGSTerrainManager_pUpdateManager;
extern float BGSTerrainNode_Settings_fBlockMaximumDistanceSq;

// src: PC_PDB_2019 0x1407c5600
bool BGSTerrainNode::UpdateBlocks(const NiPoint3& aViewPosition, bool abNodeVisibleStrict, bool abNodeVisibleLoose,
                                  bool abUpdateObjects, bool abUpdateVisibility)
{
    ScopedMemoryContext kContext(0x54);
    bool bSplit = false;
    const unsigned int uiState = uiNodeState;

    if (TestStateBit(uiState, 8)) {
        return false;
    }

    if (abUpdateObjects) {
        if (!abNodeVisibleLoose) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }
        if (GetRangeSq(aViewPosition) >= BGSTerrainNode_Settings_fBlockMaximumDistanceSq) {
            if (TestStateBit(uiState, 7) || TestStateBit(uiState, 6)) {
                StartFadeRecurse(NODE_FADE_OUT);
            }
            return false;
        }

        const bool bSplitState = GetStateBit(0);
        const bool bShouldSplit = ShouldSplitObjects(aViewPosition);
        if (bSplitState || bShouldSplit) {
            bSplit = true;
        } else if (GetLevel() <= 32 && !BlockHandle.pEntry) {
            BGSTerrainManager_pUpdateManager->RequestExistence(this, CONTENT_OBJECTS);
        }

        if (GetStateBit(7)) {
            BGSDistantObjectBlock* pBlock = BlockHandle.Get();
            if (pBlock) {
                if (abNodeVisibleStrict) {
                    pBlock->pNode->SetAppCulled(false);
                } else {
                    pBlock->pNode->SetAppCulled(true);
                }
            }
        }
    }

    if (abUpdateVisibility && GetLevel() == pManager->iSegmentedBlockLevel) {
        UpdateBlockVisibility();
    }
    return bSplit;
}
}   // namespace ns_BGSTerrainNode_UpdateBlocks

// @f4 0x1407c5790  shared/distantterrain/BGSTerrainNode.cpp:545
namespace ns_BGSTerrainNode_UpdateTrees {
class BGSTerrainNode;
struct TreeEntry {
  char links[12];
  volatile unsigned control;
  char resourceData[16];
  BGSDistantTreeBlock *block;
  bool ready() const {
    unsigned state = control & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
extern float BGSTerrainNode_GetRangeSq(BGSTerrainNode *, const NiPoint3 &);
extern void BGSTerrainNode_UnloadData(BGSTerrainNode *, int);
extern void BGSTerrainNode_UnloadDataRecurse(BGSTerrainNode *, int);
extern int BGSBttDB_Request(void *, BGSTerrainNode *, int, short, short);
extern void BGSDistantTreeBlock_Attach(BGSDistantTreeBlock *);
extern void BGSDistantTreeBlock_UpdateTreeVisibility(BGSDistantTreeBlock *);
extern void BGSDistantTreeBlock_UpdateShaderProperties(BGSDistantTreeBlock *);
extern void BGSDistantTreeBlock_Detach(BGSDistantTreeBlock *);
extern void *BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(void *, void *);
struct TreeCache {
  char entries[0x22600];
  char queue[1];
};
struct TreeDatabase {
  char resourceBase[256];
  TreeCache cache;
};
extern TreeDatabase *BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern void BSResource_EntryBucketQueue_Process_lambda_43a7d6e3(void *, TreeCache **);
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
extern float BGSTerrainNode_Settings_fTreeLoadDistanceSq;
class BGSTerrainNode {
public:
  BGSTerrainManager *pManager;
  void *ChunkHandle, *BlockHandle;
  TreeEntry *TreeHandle;
  void *MapChunkHandle, *MapBlockHandle;
  BGSTerrainNode *pChildren, *pParent;
  unsigned uiNodeState, uiNodeNumber;
  short sBaseCellX, sBaseCellY;
  float fFade;
  static bool flag(unsigned value, unsigned bit) {
    return ((value >> bit) & 1) != 0;
  }
  bool state(unsigned bit) const { return ((uiNodeState >> bit) & 1) != 0; }
  bool UpdateTrees(const NiPoint3 &, bool, bool);
};

// src: PC_PDB_2019 0x1407c5790
bool BGSTerrainNode::UpdateTrees(const NiPoint3 &aViewPosition,
                                 bool abNodeVisibleStrict,
                                 bool abNodeVisibleLoose) {
  MemoryContext context(83);
  unsigned initialState = uiNodeState;
  unsigned level = (initialState >> 21) & 0x3fc;
  bool recurse = false;
  bool inRange = BGSTerrainNode_GetRangeSq(this, aViewPosition) < BGSTerrainNode_Settings_fTreeLoadDistanceSq;
  if (level == (unsigned)pManager->iTreeLevel) {
    if (!abNodeVisibleLoose) {
      if (TreeHandle) {
        if (!(initialState & 1))
          BGSTerrainNode_UnloadData(this, ::BGSTerrainNode::TREES);
        uiNodeState &= ~0xc00;
        uiNodeState |= 0x200;
        for (int i = 0; i < 4; ++i) {
          BGSTerrainNode *child =
              pChildren ? &pChildren[static_cast<unsigned>(i)] : 0;
          if (child)
            BGSTerrainNode_UnloadDataRecurse(child, ::BGSTerrainNode::TREES);
        }
      }
      return false;
    }
    if (!flag(initialState, 11) && inRange) {
      if (!TreeHandle) {
        if (BGSBttDB_Request(&TreeHandle, this, level, sBaseCellX, sBaseCellY) !=
            6) {
          uiNodeState &= ~0x600;
          uiNodeState |= 0x800;
        } else {
          for (BGSTerrainNode *node = this; node; node = node->pParent) {
            node->uiNodeState &= ~0xa00;
            node->uiNodeState |= 0x400;
          }
        }
      } else if (TreeHandle->ready()) {
        if (!TreeHandle->block->bAttached) {
          BGSDistantTreeBlock_Attach(TreeHandle->block);
          uiNodeState |= 0x2000;
        }
        if (state(13)) {
          if (state(14))
            BGSDistantTreeBlock_UpdateTreeVisibility(TreeHandle->block);
          else
            TreeHandle->block->bAllVisible = true;
          BGSDistantTreeBlock_UpdateShaderProperties(TreeHandle->block);
          uiNodeState &= ~0x2000;
        }
      }
    } else if (!inRange && TreeHandle && TreeHandle->ready() && !state(14)) {
      BGSDistantTreeBlock_Detach(TreeHandle->block);
      BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(&TreeHandle, 0);
      {
        TreeCache *cache = &BSTSingletonSDMBase_pinstanceS_BGSBttDB->cache;
        void *queue = cache->queue;
        for (unsigned i = 0; i < 128; ++i)
          BSResource_EntryBucketQueue_Process_lambda_43a7d6e3(queue, &cache);
      }
    }
  } else if (level > (unsigned)pManager->iTreeLevel) {
    if (inRange)
      recurse = true;
    else if (flag(initialState, 10)) {
      {
        if (!state(0))
          BGSTerrainNode_UnloadData(this, ::BGSTerrainNode::TREES);
        uiNodeState &= ~0xc00;
        uiNodeState |= 0x200;
        for (int i = 0; i < 4; ++i) {
          BGSTerrainNode *child =
              pChildren ? &pChildren[static_cast<unsigned>(i)] : 0;
          if (child)
            BGSTerrainNode_UnloadDataRecurse(child, ::BGSTerrainNode::TREES);
        }
      }
      {
        TreeCache *cache = &BSTSingletonSDMBase_pinstanceS_BGSBttDB->cache;
        void *queue = cache->queue;
        for (unsigned i = 0; i < 128; ++i)
          BSResource_EntryBucketQueue_Process_lambda_43a7d6e3(queue, &cache);
      }
    }
  }
  return recurse;
}
}   // namespace ns_BGSTerrainNode_UpdateTrees

// @f4 0x1407c5d30  shared/distantterrain/BGSTerrainNode.cpp:144
namespace ns_BGSTerrainNode_UnloadData {
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

// Switches the thread's allocation context for one scope.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    int32_t saved;
};

// The loaded data behind a resource handle.
struct ResourceData {
    uint8_t unknown00[0x21];
    bool firstReady;
    uint8_t unknown22[7];
    bool secondReady;
};

// A streamed resource entry.
struct ResourceEntry {
    bool IsLoaded() const
    {
        uint32_t state = flags & 0x70000000;
        return state == 0x30000000 || state == 0x40000000;
    }

    uint8_t unknown00[0xc];
    volatile uint32_t flags;
    uint8_t unknown10[0x10];
    ResourceData* data;
};

// A handle to a streamed resource.
struct ResourceHandle {
    ResourceEntry* operator->() const { return entry; }

    ResourceEntry* entry;
};

void BGSTerrainChunk_Detach(ResourceData* data);
void BSResource_RHandleType_operator_assign_BGSTerrainChunk(ResourceHandle* handle, void* replacement);
void BGSDistantObjectBlock_Detach(ResourceData* data);
void BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(ResourceHandle* handle, void* replacement);
void BGSDistantTreeBlock_Detach(ResourceData* data);
void BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(ResourceHandle* handle, void* replacement);

// An object whose resources stream in and out.
struct BGSTerrainNode {
    void BGSTerrainNode_UnloadData(uint32_t which);

    uint64_t pManager;
    ResourceHandle first;
    ResourceHandle second;
    ResourceHandle third;
    ResourceHandle firstAlternate;
    ResourceHandle secondAlternate;
    uint8_t unknown30[0x10];
    uint32_t unknownBit : 1;
    uint32_t firstState : 4;
    uint32_t secondState : 4;
    uint32_t thirdState : 3;
    uint32_t unknownBits : 11;
    uint32_t priority : 8;
};

// Releases the resources selected by which and marks them as unloaded.
void BGSTerrainNode::BGSTerrainNode_UnloadData(uint32_t aeDataToUnload)
{
    MemoryContextScope context(0x51);
    if (aeDataToUnload & 1) {
        if (priority <= 8 && first.entry && first->IsLoaded()) {
            BGSTerrainChunk_Detach(first->data);
        }
        BSResource_RHandleType_operator_assign_BGSTerrainChunk(&first, 0);
        firstState = 1;
    }
    if (aeDataToUnload & 2) {
        if (second.entry && second->IsLoaded() && second->data) {
            BGSDistantObjectBlock_Detach(second->data);
        }
        BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(&second, 0);
        secondState = 1;
    }
    if (aeDataToUnload & 0x10) {
        if (priority <= 8 && firstAlternate.entry && firstAlternate->IsLoaded() && firstAlternate->data->firstReady) {
            BGSTerrainChunk_Detach(firstAlternate->data);
        }
        BSResource_RHandleType_operator_assign_BGSTerrainChunk(&firstAlternate, 0);
        if (secondAlternate.entry && secondAlternate->IsLoaded() && secondAlternate->data->secondReady) {
            BGSDistantObjectBlock_Detach(secondAlternate->data);
        }
        BSResource_RHandleType_operator_assign_BGSDistantObjectBlock_BGSDistantObjectBlock(&secondAlternate, 0);
    }
    if (aeDataToUnload & 4) {
        if (third.entry && third->IsLoaded()) {
            BGSDistantTreeBlock_Detach(third->data);
        }
        thirdState = 1;
        BSResource_RHandleType_operator_assign_BGSDistantTreeBlock(&third, 0);
    }
}
}   // namespace ns_BGSTerrainNode_UnloadData

// @f4 0x1407c65a0  shared/distantterrain/BGSTerrainNode.cpp:1025
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTerrainNode_UpdateBlockVisibility {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSSubIndexTriShape {
public:
  struct Methods {
    void *geometryMethods[59];
    BSGeometrySegmentData *(*GetSegmentData)(BSSubIndexTriShape *);
  } *methods;
};
struct NiNode {
  char objectState[0x134];
  unsigned short m_kChildren_m_usESize;
};
class BGSDistantObjectBlock {
public:
  BGSTerrainNode* pNode;
  NiNode *spNode;
  BSSubIndexTriShape *GetMesh(const unsigned &) const;
  void UpdateInstanceVisibility(bool);
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
struct BlockEntry {
  char resource[12];
  volatile unsigned flags;
  char fileInfo[16];
  BGSDistantObjectBlock *object;
  bool Loaded() const {
    unsigned state = flags & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
struct TES {
  char grid[0x58];
  TESObjectCELL *pInteriorCell;
};
extern TES *tes_2;
extern bool BGSTerrainManager_bLoadScreen;
class BGSTerrainNode {
public:
  BGSTerrainManager* pManager;
  void *ChunkHandle;
  BlockEntry *BlockHandle;
  void *TreeHandle;
  void *MapChunkHandle;
  void *MapBlockHandle;
  BGSTerrainNode *pChildren;
  BGSTerrainNode *pParent;
  unsigned uiNodeState;
  bool HasState(unsigned n) const { return (uiNodeState >> n) & 1; }
  void UpdateBlockVisibility();

private:
  void BuildCellCache(BSScrapArray<TESObjectCELL *> &) const;
};
// src: PC_PDB_2019 0x1407c65a0
void BGSTerrainNode::UpdateBlockVisibility() {
  if (!BlockHandle || !BlockHandle->Loaded())
    return;
  BGSDistantObjectBlock *block = BlockHandle->object;
  if (!block)
    return;
  const bool &active = HasState(14);
  const bool &hideLOD = active && !tes_2->pInteriorCell;
  unsigned i;
  unsigned meshCount = block->spNode->m_kChildren_m_usESize;
  if (!hideLOD) {
    for (unsigned i = 0; i < meshCount; ++i) {
      BSSubIndexTriShape *mesh = block->GetMesh(i);
      mesh->methods->GetSegmentData(mesh)->EnableAllSegments();
    }
  } else {
    bool force = BGSTerrainManager_bLoadScreen;
    BSScrapArray<TESObjectCELL *> cellCache;
    BuildCellCache(cellCache);
    for (i = 0; i < meshCount; ++i) {
      BSSubIndexTriShape *mesh = block->GetMesh(i);
      BSGeometrySegmentData *segments = mesh->methods->GetSegmentData(mesh);
      unsigned count = segments->bIgnoreSegments ? 1 : segments->uiNumSegments;
      for (unsigned j = 0; j < count; ++j) {
        TESObjectCELL *cell = cellCache[j];
        bool enabled = segments->GetSegmentEnabled(j, 255);
        if (cell && !segments->GetSegmentEmpty(j, 255) &&
            (force || cell->QReadyToHideLOD()) && cell->cCellState == 8) {
          if (enabled)
            segments->DisableSegment(j, 255, false);
        } else if (!enabled) {
          segments->EnableSegment(j, 255, false);
        }
      }
      segments->UpdateDrawData();
    }
  }
  block->UpdateInstanceVisibility(!hideLOD);
}
}   // namespace ns_BGSTerrainNode_UpdateBlockVisibility
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407c7bd0  bsresource/bsresourceutil.h:96
namespace ns_BSResource_Replicate_BGSDistantObjectBlock {
class BGSDistantObjectBlock;


namespace BGSBtoDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BGSDistantObjectBlock*, EntryDBTraits<BGSBtoDB::DBTraits, EntryDB<BGSBtoDB::DBTraits> >::CArgs> TexEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(TexEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 127);
            }
        }

        uint8_t pad0[0x14600];
        EntryBucketQueue<TexEntry, 128> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BGSBtoDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtoDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<TexEntry, EntryDB<BGSBtoDB::DBTraits> > TexHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x1407c7bd0
    template <>
    void Replicate<TexEntry, EntryDB<BGSBtoDB::DBTraits> >(TexHandle& arDest, const TexHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? TexHandle(arSource.pEntry) : TexHandle());
    }
}
}   // namespace ns_BSResource_Replicate_BGSDistantObjectBlock

// @f4 0x1407c7cc0  bsresource/bsresourceutil.h:96
namespace ns_BSResource_Replicate_BGSTerrainChunk {
class BGSTerrainChunk;


namespace BGSBtrDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
        void* pVTable;
        uint32_t uiCtrl;
        volatile long iRefCount;
    };

    // src: RTTI (a base of EntryDBBase)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        T_Entry* pHead;
        T_Entry* pTail;
        uint64_t uiCount;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            // Q14: the offset is copied, then the current bucket added, as the game's out-of-line Push does.
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> TexEntry;

    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // Entries whose last handle went away wait one full turn of the release queue.
        void Release(TexEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 127);
            }
        }

        uint8_t pad0[0x13600];
        EntryBucketQueue<TexEntry, 128> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

extern BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    }

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}

        explicit RHandleType(T_Entry* apEntry)
        {
            if (apEntry)
            {
                _InterlockedIncrement(&apEntry->iRefCount);
            }
            pEntry = apEntry;
        }

        ~RHandleType()
        {
            Release(pEntry);
        }

        void Swap(RHandleType& arOther)
        {
            if (arOther.pEntry != pEntry)
            {
                T_Entry* pPrevious = pEntry;
                pEntry = arOther.pEntry;
                arOther.pEntry = pPrevious;
            }
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };

    template <class T_Entry, class T_EntryDB>
    void Replicate(RHandleType<T_Entry, T_EntryDB>& arDest, const RHandleType<T_Entry, T_EntryDB>& arSource);

    typedef RHandleType<TexEntry, EntryDB<BGSBtrDB::DBTraits> > TexHandle;

    // Gives arDest its own reference to arSource's entry; the handle it held before is released.
    // src: PC_PDB_2019 0x1407c7cc0
    template <>
    void Replicate<TexEntry, EntryDB<BGSBtrDB::DBTraits> >(TexHandle& arDest, const TexHandle& arSource)
    {
        arDest.Swap(arSource.pEntry ? TexHandle(arSource.pEntry) : TexHandle());
    }
}
}   // namespace ns_BSResource_Replicate_BGSTerrainChunk

// @f4 0x142a67860  shared/distantterrain/BGSTerrainNode.cpp:63
namespace ns_init_bEnableCrossfading {
// src: PC_PDB_2019 0x142a67860: bEnableCrossfading. One definition, two functions: its dynamic initializer 0x142a67860 and its atexit
// destructor 0x142bbeef0.
SettingT<INISettingCollection> bEnableCrossfading("bEnableCrossfading:TerrainManager", true);
}   // namespace ns_init_bEnableCrossfading

// @f4 0x142a678c0  shared/distantterrain/BGSTerrainNode.cpp:60
namespace ns_init_bKeepLowDetailTerrain {
// src: PC_PDB_2019 0x142a678c0: bKeepLowDetailTerrain. One definition, two functions: its dynamic initializer 0x142a678c0 and its atexit
// destructor 0x142bbef30.
SettingT<INISettingCollection> bKeepLowDetailTerrain("bKeepLowDetailTerrain:TerrainManager", true);
}   // namespace ns_init_bKeepLowDetailTerrain

// @f4 0x142a67c30  shared/distantterrain/BGSTerrainNode.cpp:68
namespace ns_init_uLockedObjectMapLOD {
// src: PC_PDB_2019 0x142a67c30: uLockedObjectMapLOD. One definition, two functions: its dynamic initializer 0x142a67c30 and its atexit
// destructor 0x142bbf130.
SettingT<INISettingCollection> uLockedObjectMapLOD("uLockedObjectMapLOD:MapMenu", 16u);
}   // namespace ns_init_uLockedObjectMapLOD

// @f4 0x142a67c90  shared/distantterrain/BGSTerrainNode.cpp:67
// src: PC_PDB_2019 0x142a67c90: uLockedTerrainLOD. One definition, two functions: its dynamic initializer 0x142a67c90 and its atexit
// destructor 0x142bbf170.
SettingT<INISettingCollection> uLockedTerrainLOD("uLockedTerrainLOD:MapMenu", 32u);

// @f4 0x142bbeef0
namespace ns_atexit_bEnableCrossfading {
// src: PC_PDB_2019 0x142a67860: bEnableCrossfading. One definition, two functions: its dynamic initializer 0x142a67860 and its atexit
// destructor 0x142bbeef0.
SettingT<INISettingCollection> bEnableCrossfading("bEnableCrossfading:TerrainManager", true);
}   // namespace ns_atexit_bEnableCrossfading

// @f4 0x142bbef30
namespace ns_atexit_bKeepLowDetailTerrain {
// src: PC_PDB_2019 0x142a678c0: bKeepLowDetailTerrain. One definition, two functions: its dynamic initializer 0x142a678c0 and its atexit
// destructor 0x142bbef30.
SettingT<INISettingCollection> bKeepLowDetailTerrain("bKeepLowDetailTerrain:TerrainManager", true);
}   // namespace ns_atexit_bKeepLowDetailTerrain

// @f4 0x142bbef70
// src: PC_PDB_2019 0x142a67920: fBlockLevel0Distance. One definition, two functions: its dynamic initializer 0x142a67920 and its atexit
// destructor 0x142bbef70.
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);

// @f4 0x142bbefb0
// src: PC_PDB_2019 0x142a67990: fBlockLevel1Distance. One definition, two functions: its dynamic initializer 0x142a67990 and its atexit
// destructor 0x142bbefb0.
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);

// @f4 0x142bbeff0
// src: PC_PDB_2019 0x142a67a00: fBlockLevel2Distance. One definition, two functions: its dynamic initializer 0x142a67a00 and its atexit
// destructor 0x142bbeff0.
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);

// @f4 0x142bbf030
// src: PC_PDB_2019 0x142a67a70: fBlockMaximumDistance. One definition, two functions: its dynamic initializer 0x142a67a70 and its atexit
// destructor 0x142bbf030.
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);

// @f4 0x142bbf0b0
// src: PC_PDB_2019 0x142a67b50: fSplitDistanceMult. One definition, two functions: its dynamic initializer 0x142a67b50 and its atexit
// destructor 0x142bbf0b0.
SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);

// @f4 0x142bbf130
// src: PC_PDB_2019 0x142a67c30: uLockedObjectMapLOD. One definition, two functions: its dynamic initializer 0x142a67c30 and its atexit
// destructor 0x142bbf130.
SettingT<INISettingCollection> uLockedObjectMapLOD("uLockedObjectMapLOD:MapMenu", 16u);

// @f4 0x142bbf170
namespace ns_atexit_uLockedTerrainLOD {
// src: PC_PDB_2019 0x142a67c90: uLockedTerrainLOD. One definition, two functions: its dynamic initializer 0x142a67c90 and its atexit
// destructor 0x142bbf170.
SettingT<INISettingCollection> uLockedTerrainLOD("uLockedTerrainLOD:MapMenu", 32u);
}   // namespace ns_atexit_uLockedTerrainLOD
