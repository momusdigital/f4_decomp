// Functions of shared/distantterrain/BGSTerrainManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include <intrin.h>
#include "NiMatrix3.h"
#include <xmmintrin.h>
#include "shared/BSTIteratorBase.h"
#include "NiPointer.h"
#include "NiAVObject.h"
#include "shared/NiTNewInterface.h"
#include "types/NiCamera.h"
#include "types/BGSTerrainManager.h"

// @f4 0x1407c0ec0  shared/distantterrain/BGSTerrainManager.cpp:97
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BGSTerrainManager_ctor {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiNode;
class NiAVObject;

class BSFixedString {
public:
    BSFixedString(const char* pcText);
    ~BSFixedString();

    void* pData;
};

class NiAVObject : public NiRefObject {
public:
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual void unknownVirtual0e8();
    virtual void unknownVirtual0f0();
    virtual void unknownVirtual0f8();
    virtual void unknownVirtual100();
    virtual void unknownVirtual108();
    virtual void unknownVirtual110();
    virtual void unknownVirtual118();
    virtual void unknownVirtual120();
    virtual void unknownVirtual128();
    virtual void unknownVirtual130();
    virtual void unknownVirtual138();
    virtual void unknownVirtual140();
    virtual void unknownVirtual148();
    virtual void unknownVirtual150();
    virtual void unknownVirtual158();
    virtual void unknownVirtual160();
    virtual void unknownVirtual168();
    virtual void unknownVirtual170();
    virtual void unknownVirtual178();
    virtual void unknownVirtual180();
    virtual void unknownVirtual188();
    virtual void unknownVirtual190();
    virtual void unknownVirtual198();
    virtual void unknownVirtual1a0();
    virtual void unknownVirtual1a8();
    virtual void unknownVirtual1b0();
    virtual void unknownVirtual1b8();
    virtual void unknownVirtual1c0();
    virtual void unknownVirtual1c8();

    static void* operator new(size_t blocksize) {
        return MemoryManager::Instance().Allocate(blocksize, 0x10, true);
    }

    uint8_t unknown010[0x18];
    NiNode* m_pkParent;
    uint8_t unknown030[0x8c];
    float m_kWorldBound_m_iRadiusAsInt;
    uint8_t unknown0c0[0x48];
    uint64_t m_uFlags;
    uint8_t unknown110[0x10];
};

class NiNode : public NiAVObject {
public:
    NiNode(unsigned int auiNumChildren);

    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    uint8_t unknown120[0x20];
};

void NiObjectNET_SetName_2(NiAVObject* apObject, BSFixedString&& aName); // NiObjectNET::SetName


class TESWorldSpace : public TESForm {
public:
    virtual const char* GetFormEditorID() const;
};

struct BGSTerrainSettings {
    ~BGSTerrainSettings() {}

    bool bHasLOD;
    uint8_t unknown001;
    short sMinX;
    short sMinY;
    uint8_t unknown006[2];
    unsigned int uiDimension;
    unsigned int uiMinLevelWithData;
    unsigned int uiMaxLevelWithData;
};

class BGSTerrainManager;
class BGSTerrainNode;

class BGSTerrainUtils {
public:
    static BGSTerrainSettings ReadSettingsFile(const char* pcFileName);
};

class BSPrecomputedVisibility {
public:
    class MultiCellVisibilityData {
    public:
        void RegisterDynamicObject(NiAVObject* apObject);
    };
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(unsigned int auiReserve) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        InitialReserve(functor, auiReserve, sizeof(T));
    }
};

enum MEM_CONTEXT {
    MC_51 = 0x51
};

class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine) : m_ePreviousContext(static_cast<MEM_CONTEXT>(etMemContextS)) {
        etMemContextS = memContext;
    }
    ~AutoMemContext() { etMemContextS = m_ePreviousContext; }

    MEM_CONTEXT m_ePreviousContext;
};

struct BSSpinLock {
    BSSpinLock() : owningThread(0), lockCount(0) {}

    uint32_t owningThread;
    volatile uint32_t lockCount;
};

class BGSTerrainManager {
public:
    struct CullState {
        CullState()
            : bCullRoot(false), unknown001(false), unknown002(false), bCullObjects(false), unknown004(false) {}

        bool bCullRoot;
        bool unknown001;
        bool unknown002;
        bool bCullObjects;
        bool unknown004;
    };

    struct QuickCullData {
        uint8_t unknown000[0x20];
    };

    BGSTerrainManager(TESWorldSpace* apWorld);

    bool bMapMode;
    uint8_t unknown001[7];
    TESWorldSpace* pWorld;
    BGSTerrainNode* pRootNode;
    short sMinCellX;
    short sMinCellY;
    unsigned int iMaxLevel;
    unsigned int iMinLevel;
    unsigned int iRootLevel;
    unsigned int iSegmentedBlockLevel;
    unsigned int iTreeLevel;
    CullState SavedCullState;
    CullState ActiveCullState;
    bool bCullActive;
    bool bNeedsImmediateUpdate;
    bool bInitialUpdateDone;
    bool bHasLOD;
    uint8_t unknown03e[2];
    QuickCullData CullData;
    bool bStaticDataLoaded;
    uint8_t unknown061[7];
    BSTArray<BGSTerrainNode*> UpdateNodes;
    unsigned int uiNextUpdateNode;
    uint8_t unknown084[4];
    BSTArray<BGSTerrainNode*> ImmediateUpdates;
    BSSpinLock ImmediateUpdateLock;
    bool bLockedLOD;
    uint8_t unknown0a9[3];
    unsigned int uiLockedTerrainLOD;
    unsigned int uiLockedObjectLOD;
    unsigned int uiTotalChildNodes;
    unsigned char* pChildNodeBufferStart;
    unsigned char* pChildNodeBufferCurr;
    unsigned char* pChildNodeBufferEnd;
    unsigned int uiNodeCount;
    unsigned int LoadedRectUpdateDelay;
    NiPoint3 InteriorAdjustedOffset;
    uint8_t unknown0e4[4];
    BSTArray<BGSTerrainNode*> FadeNodeA;

private:
    unsigned char* InitChildNodeBuffer();
};

class BGSTerrainNode {
public:
    BGSTerrainNode(BGSTerrainManager* apManager, BGSTerrainNode* apParent, short asCellX, short asCellY, unsigned int auiLevel);
    static void RefreshSettings();

    uint8_t unknown000[0x50];
};

struct SceneRootHolder {
    uint8_t unknown000[0x28];
    NiPointer<NiNode> spRootNode;
};

extern NiPointer<NiNode> BGSTerrainManager_spLODRoot; // BGSTerrainManager::spLODRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODLandRoot; // BGSTerrainManager::spLODLandRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODObjectRoot; // BGSTerrainManager::spLODObjectRoot (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODLandRootPerLevel[4]; // BGSTerrainManager::spLODLandRootPerLevel (src: PC_PDB_2019)
extern NiPointer<NiNode> BGSTerrainManager_spLODObjectRootPerLevel[4]; // BGSTerrainManager::spLODObjectRootPerLevel (src: PC_PDB_2019)
extern BSTArray<BGSTerrainNode*>* BGSTerrainManager_pUpdateManager;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
extern SceneRootHolder* tes_2;

// src: PC_PDB_2019 0x1407c0ec0
BGSTerrainManager::BGSTerrainManager(TESWorldSpace* apWorld)
    : bMapMode(false), SavedCullState(), ActiveCullState(), bInitialUpdateDone(false), bStaticDataLoaded(false),
      UpdateNodes(), uiNextUpdateNode(0), ImmediateUpdates(), ImmediateUpdateLock(), uiTotalChildNodes(0),
      pChildNodeBufferStart(0), pChildNodeBufferCurr(0), pChildNodeBufferEnd(0), uiNodeCount(0),
      LoadedRectUpdateDelay(0), InteriorAdjustedOffset(NiPoint3::ZERO), FadeNodeA(16)
{
    AutoMemContext memContext(MC_51, false, 0, 0); // Q14: holds the previous memory context and restores it at exit (the PDB lists no such local); 1912 B with it, 1840 B without
    BGSTerrainNode::RefreshSettings();
    bHasLOD = false;
    bLockedLOD = false;
    bCullActive = false;
    pWorld = apWorld;

    BGSTerrainSettings settings = BGSTerrainUtils::ReadSettingsFile(apWorld->GetFormEditorID());
    iMinLevel = settings.uiMinLevelWithData;
    iSegmentedBlockLevel = 4;
    iMaxLevel = settings.uiMaxLevelWithData;
    iTreeLevel = 4;
    iRootLevel = settings.uiDimension;
    sMinCellX = settings.sMinX;
    sMinCellY = settings.sMinY;

    if (settings.bHasLOD) {
        unsigned char* pNodeMemory = InitChildNodeBuffer(); // Q14: holds the child-buffer memory (or null) for the fallback allocation and construction (the PDB lists no such local); 1912 B with it, 1921 B spelled through the node's allocation operator
        pRootNode = new (pNodeMemory ? pNodeMemory : (MemoryManager::Instance().Allocate(sizeof(BGSTerrainNode), 0, false))) BGSTerrainNode(this, 0, settings.sMinX, settings.sMinY, settings.uiDimension);
        bHasLOD = true;
    } else {
        pRootNode = 0;
    }

    if (!BGSTerrainManager_spLODRoot)
        BGSTerrainManager_spLODRoot = tes_2->spRootNode;

    if (BGSTerrainManager_spLODRoot) {
        NiNode* pLODRoot = BGSTerrainManager_spLODRoot; // Q14: holds the LOD root pointer for its two stores (the PDB lists no such local); 1912 B with it, 1921 B without
        pLODRoot->m_uFlags |= 0x800;
        pLODRoot->m_kWorldBound_m_iRadiusAsInt = 1.0f;
        NiNode* pParent = BGSTerrainManager_spLODRoot->m_pkParent; // Q14: holds the parent pointer for its two stores (the PDB lists no such local); 1912 B with it, 1928 B without
        pParent->m_uFlags |= 0x800;
        pParent->m_kWorldBound_m_iRadiusAsInt = 1.0f;
    }

    bNeedsImmediateUpdate = false;

    if (!BGSTerrainManager_spLODLandRoot && BGSTerrainManager_spLODRoot) {
        BGSTerrainManager_spLODLandRoot = new NiNode(0);
        NiObjectNET_SetName_2(BGSTerrainManager_spLODLandRoot, BSFixedString("Land"));
        BGSTerrainManager_spLODRoot->AttachChild(BGSTerrainManager_spLODLandRoot, true);

        for (unsigned int i = 0; i < 4; ++i) {
            BGSTerrainManager_spLODLandRootPerLevel[i] = new NiNode(0);
            BGSTerrainManager_spLODLandRoot->AttachChild(BGSTerrainManager_spLODLandRootPerLevel[i], true);
        }

        NiObjectNET_SetName_2(BGSTerrainManager_spLODLandRootPerLevel[0], BSFixedString("4"));
        NiObjectNET_SetName_2(BGSTerrainManager_spLODLandRootPerLevel[1], BSFixedString("8"));
        NiObjectNET_SetName_2(BGSTerrainManager_spLODLandRootPerLevel[2], BSFixedString("16"));
        NiObjectNET_SetName_2(BGSTerrainManager_spLODLandRootPerLevel[3], BSFixedString("32"));

        BGSTerrainManager_spLODObjectRoot = new NiNode(0);
        NiObjectNET_SetName_2(BGSTerrainManager_spLODObjectRoot, BSFixedString("Objects"));
        BGSTerrainManager_spLODRoot->AttachChild(BGSTerrainManager_spLODObjectRoot, true);

        for (unsigned int i = 0; i < 4; ++i) {
            BGSTerrainManager_spLODObjectRootPerLevel[i] = new NiNode(0);
            BGSTerrainManager_spLODObjectRoot->AttachChild(BGSTerrainManager_spLODObjectRootPerLevel[i], true);
        }

        NiObjectNET_SetName_2(BGSTerrainManager_spLODObjectRootPerLevel[0], BSFixedString("4"));
        NiObjectNET_SetName_2(BGSTerrainManager_spLODObjectRootPerLevel[1], BSFixedString("8"));
        NiObjectNET_SetName_2(BGSTerrainManager_spLODObjectRootPerLevel[2], BSFixedString("16"));
        NiObjectNET_SetName_2(BGSTerrainManager_spLODObjectRootPerLevel[3], BSFixedString("32"));
    }

    if (BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData) {
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(BGSTerrainManager_spLODObjectRoot);
        BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData->RegisterDynamicObject(BGSTerrainManager_spLODLandRoot);
    }

    if (!BGSTerrainManager_pUpdateManager) {
        BGSTerrainManager_pUpdateManager = new (MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSTerrainNode*>), 0, false)) BSTArray<BGSTerrainNode*>();
    }
}
}   // namespace ns_BGSTerrainManager_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x1407c2390  shared/distantterrain/BGSTerrainManager.cpp:1145
namespace ns_BGSTerrainManager_UpdateNodeFade {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BGSTerrainNode: its fade flags at 0x40)
class BGSTerrainNode
{
public:
    void UpdateFade();

    // Whether any fade (in, out or a pending one) still runs.
    bool IsFading() const { return (uiFlags & 0x38000) != 0; }

    char cData00[0x40];
    unsigned int uiFlags;   // 0x40
};

// src: PC_PDB_2019 (BGSTerrainManager: the fading nodes at 0xe8)
class BGSTerrainManager
{
public:
    void UpdateNodeFade();

    char cData00[0xe8];
    BSTArray<BGSTerrainNode*> FadingNodes;   // 0xe8
};

// Advances the fade of every fading node and drops the nodes whose fade has ended.
// src: PC_PDB_2019 0x1407c2390
void BGSTerrainManager::UpdateNodeFade()
{
    FadingNodes.ConditionalRemove([](BGSTerrainNode* apNode, bool& rbRemove) -> BSContainer::ForEachResult
    {
        apNode->UpdateFade();
        rbRemove = !apNode->IsFading();
        return BSContainer::Continue;
    }, true);
}
}   // namespace ns_BGSTerrainManager_UpdateNodeFade

// @f4 0x1407c2490  shared/distantterrain/BGSTerrainManager.cpp:530
namespace ns_BGSTerrainManager_UnloadAll {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};


class NiTexture;




template <class T, class TAlloc> class NiTArray {
public:
    virtual ~NiTArray();
    T *m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    void Compact() throw();
    void UpdateSize() {
        while (m_usSize > 0) {
            if (m_pBase[m_usSize - 1] != T(0))
                break;
            m_usSize--;
        }
    }
};

class NiNode {
public:
    char pad0[0x120];
    NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > > m_kChildren;

    void DetachAllChildren() throw();
    void CompactChildArray() {
        m_kChildren.Compact();
        m_kChildren.UpdateSize();
    }
};

class BGSTerrainNode {
public:
    enum CONTENT_TYPE {};
    void UnloadDataRecurse(CONTENT_TYPE aeDataToUnload) throw();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abShutdown) throw();
};

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData() throw();
};

class BSDistantObjectInstanceRenderer {
public:
    static BSDistantObjectInstanceRenderer &QInstance() throw();
    void SetTextures(NiTexture *apDiffuse, NiTexture *apNormal, NiTexture *apSpecular) throw();
};

struct ElementArray;
void ReleaseAll(ElementArray *apArray) throw();
extern ElementArray *BGSTerrainManager_pUpdateManager;

template <unsigned int SIZE> struct LODBlock {
    char data[SIZE];
};
template <class TBlock> struct LODBlockCache {
    virtual void Unk00() throw();
    virtual void Reset() throw();
    char pad08[0xf8];
    TBlock aBlocks[128];
    char kBlockPool[8];
};
typedef LODBlock<0x26c> LODBlockA;
typedef LODBlock<0x28c> LODBlockB;
typedef LODBlock<0x44c> LODBlockC;
extern LODBlockCache<LODBlockA> *BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern LODBlockCache<LODBlockB> *BSTSingletonSDMBase_pinstanceS_BGSBtoDB;
extern LODBlockCache<LODBlockC> *BSTSingletonSDMBase_pinstanceS_BGSBttDB;
extern void BSResource_EntryBucketQueue_Process_lambda_bfe0b102(void *self, LODBlockA **appBlock) throw();
extern void BSResource_EntryBucketQueue_Process_lambda_ea97aef0(void *self, LODBlockB **appBlock) throw();
extern void BSResource_EntryBucketQueue_Process_lambda_bfd1e5af(void *self, LODBlockC **appBlock) throw();
extern NiNode *BGSTerrainManager_spTreeNode;

class TESWorldSpace;
class BGSTerrainManager {
public:
    bool bMapMode;
    TESWorldSpace *pWorld;
    BGSTerrainNode *pRootNode;
    char pad18[0x3d - 0x18];
    bool bHasLOD;
    char pad3e[0x60 - 0x3e];
    bool bStaticDataLoaded;

    void UnloadAll(bool abUnloadStaticData, bool abShutdown);
};

// src: PC_PDB_2019 0x1407c2490
void BGSTerrainManager::UnloadAll(bool abUnloadStaticData, bool abShutdown) {
    MemoryContext context(0x51);
    if (!bHasLOD)
        return;
    BGSTerrainNode::CONTENT_TYPE eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x7f;
    if (!abShutdown)
        eDataToUnload = (BGSTerrainNode::CONTENT_TYPE)0x6f;
    if (pRootNode)
        pRootNode->UnloadDataRecurse(eDataToUnload);
    ReleaseAll(BGSTerrainManager_pUpdateManager);
    BSTSingletonSDMBase_pinstanceS_BGSBtrDB->Reset();
    BSTSingletonSDMBase_pinstanceS_BGSBtoDB->Reset();
    BSTSingletonSDMBase_pinstanceS_BGSBttDB->Reset();
    {
        LODBlockA *pBlock = BSTSingletonSDMBase_pinstanceS_BGSBtrDB->aBlocks;
        LODBlockA *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_lambda_bfe0b102(pEnd, &pBlock);
    }
    {
        LODBlockB *pBlock = BSTSingletonSDMBase_pinstanceS_BGSBtoDB->aBlocks;
        LODBlockB *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_lambda_ea97aef0(pEnd, &pBlock);
    }
    {
        LODBlockC *pBlock = BSTSingletonSDMBase_pinstanceS_BGSBttDB->aBlocks;
        LODBlockC *pEnd = pBlock + 128;
        for (int i = 0; i < 128; ++i)
            BSResource_EntryBucketQueue_Process_lambda_bfd1e5af(pEnd, &pBlock);
    }
    if (abUnloadStaticData) {
        BGSTerrainChunk::DeallocateStaticData(false);
        BGSDistantTreeBlock::DeallocateStaticData();
        bStaticDataLoaded = false;
    }
    if (BGSTerrainManager_spTreeNode) {
        BGSTerrainManager_spTreeNode->DetachAllChildren();
        BGSTerrainManager_spTreeNode->CompactChildArray();
    }
    if (abShutdown)
        BSDistantObjectInstanceRenderer::QInstance().SetTextures(0, 0, 0);
}
}   // namespace ns_BGSTerrainManager_UnloadAll

// @f4 0x1407c27c0  shared/distantterrain/BGSTerrainManager.cpp:692
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSTerrainManager_KillSDM {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern __declspec(thread) int32_t etMemContextS;

struct AutoMemContext {
    int32_t previous;
    AutoMemContext(int32_t aiContext)
    {
        previous = etMemContextS;
        etMemContextS = aiContext;
    }
    ~AutoMemContext()
    {
        etMemContextS = previous;
    }
};



namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    static MultiCellVisibilityData* GetSingleton();
    void UnregisterDynamicObject(NiAVObject* apObject);
};
}

class BGSDistantTreeBlock {
public:
    static void DeallocateStaticData();
};

class BGSTerrainChunk {
public:
    static void DeallocateStaticData(bool abFull);
};

class BSDistantObjectInstanceRenderer {
public:
    ~BSDistantObjectInstanceRenderer();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

extern NiPointer<NiAVObject> BGSTerrainManager_spTreeNode;
extern NiPointer<NiAVObject> BGSTerrainManager_spLODLandRoot;
extern NiPointer<NiAVObject> BGSTerrainManager_spLODObjectRoot;
extern BSPrecomputedVisibility::MultiCellVisibilityData* BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
inline BSPrecomputedVisibility::MultiCellVisibilityData* BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_MultiCellVisibilityData;
}
extern BSDistantObjectInstanceRenderer* BSDistantObjectInstanceRenderer_pInstance;
extern BSTArray<uint32_t>* BGSTerrainManager_pUpdateManager;

class BGSTerrainManager {
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x1407c27c0
void BGSTerrainManager::KillSDM()
{
    AutoMemContext memContext(0x51);

    BGSTerrainManager_spTreeNode = 0;

    if (BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()) {
        if (BGSTerrainManager_spLODLandRoot)
            BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()->UnregisterDynamicObject(BGSTerrainManager_spLODLandRoot);
        if (BGSTerrainManager_spLODObjectRoot)
            BSPrecomputedVisibility::MultiCellVisibilityData::GetSingleton()->UnregisterDynamicObject(BGSTerrainManager_spLODObjectRoot);
    }

    BGSTerrainManager_spLODObjectRoot = 0;
    BGSTerrainManager_spLODLandRoot = 0;

    BGSDistantTreeBlock::DeallocateStaticData();
    BGSTerrainChunk::DeallocateStaticData(true);

    delete BSDistantObjectInstanceRenderer_pInstance;
    delete BGSTerrainManager_pUpdateManager;
}
}   // namespace ns_BGSTerrainManager_KillSDM
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1407c3590  shared/distantterrain/BGSTerrainManager.cpp:1028
namespace ns_BGSTerrainManager_UpdateLODLighting {
class NiColor
{
  public:
    float r, g, b;
    NiColor() : r(0), g(0), b(0) {}
    NiColor& operator=(const NiColor& color)
    {
        r = color.r;
        g = color.g;
        b = color.b;
        return *this;
    }
};
static inline void CopyRow(NiPoint4& dst, const NiPoint4& src)
{
    dst.v.x = src.v.x;
    dst.v.y = src.v.y;
    dst.v.z = src.v.z;
    dst.v.w = src.v.w;
}
extern const NiMatrix3 NiMatrix3_IDENTITY;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2, DirectX_g_XMNegateZ, DirectX_g_XMIdentityR1;
extern float DEG_TO_RAD_BGSTerrainManager;
struct NiUpdateData
{
    float fTime;
    NiCamera* pCamera;
    unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
    NiUpdateData() : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0), uiFadeNodeDepth(0) {}
};
class NiAVObject
{
  public:
    char objectState[0x30];
    NiMatrix3 m_kLocalRotate;
    char transformState[0x120 - 0x60];
};
class NiDirectionalLight : public NiAVObject
{
  public:
    NiColor m_kAmb, m_kDiff, m_kSpec;
    char lightState[0x190 - 0x144];
    NiDirectionalLight();
};
static inline NiDirectionalLight* CreateLight()
{
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiDirectionalLight), 16, true);
    return memory ? new (memory) NiDirectionalLight : 0;
}
class TESObjectCELL
{
  public:
    char formState[64];
    unsigned short sCellFlags;
    bool HasFlag(unsigned bit) const { return (sCellFlags >> bit) & 1; }
};
class TES;
class ShadowSceneNode;
extern TES* tes_2;
extern ShadowSceneNode* BSShaderManager_St;
extern bool BGSTerrainManager_Debug_LODLightingEnabled;
extern TESObjectCELL* TES_GetCurrentCell(TES*);
extern unsigned TESObjectCELL_GetDataDirectionalXY(TESObjectCELL*);
extern unsigned TESObjectCELL_GetDataDirectionalZ(TESObjectCELL*);
extern void DirectX_XMScalarSinCos(float*, float*, float);
extern void TESObjectCELL_GetDataDirectionalColor(TESObjectCELL*, NiColor&);
extern void ShadowSceneNode_SetLocalSunLight(ShadowSceneNode*, NiDirectionalLight*);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern void TESObjectCELL_GetDataDirectionalAmbientColors_NiColor(const TESObjectCELL*, NiColor (*)[2], NiColor&, float&);
extern void BSShaderManager_SetLocalDirectionalAmbientColors(const NiColor (*)[2]);

struct PackedRow
{
    __m128 lanes;
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct RotationRows
{
    __m128 x, y, z;
};
static inline RotationRows RotationZ(float angle)
{
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 cs = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    RotationRows r = {cs, _mm_mul_ps(_mm_shuffle_ps(cs, cs, 0xe1), DirectX_g_XMNegateX), DirectX_g_XMIdentityR2};
    return r;
}
static inline RotationRows RotationY(float angle)
{
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 sc = _mm_shuffle_ps(_mm_set_ss(sine), _mm_set_ss(cosine), 0xcc);
    RotationRows r;
    r.x = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xc6), DirectX_g_XMNegateZ);
    r.y = DirectX_g_XMIdentityR1;
    r.z = sc;
    return r;
}
class BGSTerrainManager
{
  public:
    static void UpdateLODLighting();
};
// src: PC_PDB_2019 0x1407c3590
void BGSTerrainManager::UpdateLODLighting()
{
    TESObjectCELL* cell = TES_GetCurrentCell(tes_2);
    if (cell && cell->HasFlag(8) && cell->HasFlag(12) && BGSTerrainManager_Debug_LODLightingEnabled)
    {
        NiDirectionalLight* light = CreateLight();
        NiMatrix3 lightDir = NiMatrix3_IDENTITY;
        RotationRows xy = RotationZ(-(TESObjectCELL_GetDataDirectionalXY(cell) * DEG_TO_RAD_BGSTerrainManager));
        RotationRows z = RotationY(-(TESObjectCELL_GetDataDirectionalZ(cell) * DEG_TO_RAD_BGSTerrainManager));
        NiMatrix3 vertical;
        _mm_store_ps(vertical.m_pEntry[0].m_pt, z.x);
        _mm_store_ps(vertical.m_pEntry[1].m_pt, z.y);
        _mm_store_ps(vertical.m_pEntry[2].m_pt, z.z);
        PackedRow basisX = xy.x, basisY = xy.y, basisZ = xy.z;
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[0].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[0].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[1].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[1].m_pt,
                         (row.splat<1>() * basisY + xPart + row.splat<2>() * basisZ).lanes);
        }
        {
            PackedRow row = _mm_load_ps(vertical.m_pEntry[2].m_pt);
            PackedRow xPart = row.splat<0>() * basisX;
            _mm_store_ps(lightDir.m_pEntry[2].m_pt,
                         (xPart + row.splat<1>() * basisY + row.splat<2>() * basisZ).lanes);
        }
        for (int i = 0; i < 3; ++i)
            CopyRow(light->m_kLocalRotate.m_pEntry[i], lightDir.m_pEntry[i]);
        NiColor kcolor;
        TESObjectCELL_GetDataDirectionalColor(cell, kcolor);
        light->m_kDiff = kcolor;
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, light);
        NiUpdateData kupdate;
        NiAVObject_Update(light, kupdate);
        NiColor directionalambient[3][2], ambientspecular;
        float ffresnel = 1;
        TESObjectCELL_GetDataDirectionalAmbientColors_NiColor(cell, directionalambient, ambientspecular, ffresnel);
        BSShaderManager_SetLocalDirectionalAmbientColors(directionalambient);
    }
    else
    {
        ShadowSceneNode_SetLocalSunLight(BSShaderManager_St, 0);
    }
}
}   // namespace ns_BGSTerrainManager_UpdateLODLighting

// @f4 0x1407c3fc0  bscore/BSTArray.h:614
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_BGSTerrainNode {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Empties the array (the buffer is kept).
    void clear()
    {
        if (this->QBuffer())
            size = 0;
    }

    // Removes items, keeping the order of the rest.  src: PC_PDB_2019 (kept copies, e.g. 0x1400b4660)
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            clear();
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

};

// src: PC_PDB_2019 (BGSTerrainNode); only the fade update and the flags it reads are used here
class BGSTerrainNode
{
public:
    void UpdateFade();                  // 0x1407c5c20

    BGSTerrainManager* pUnk00;                      // 0x00
    void* pUnk08;                      // 0x08
    void* pUnk10;                      // 0x10
    void* pUnk18;                      // 0x18
    void* pUnk20;                      // 0x20
    void* pUnk28;                      // 0x28
    BGSTerrainNode* pUnk30;                      // 0x30
    BGSTerrainNode* pUnk38;                      // 0x38
    unsigned int uiFlags;               // 0x40 src: reasoned name (state bits; 0x38000 keep the node in the fade list)
};

// The functor the terrain fade update hands to ConditionalRemove.  src: PC_PDB_2019 (<lambda_03b557a20f648fdc90a7d988c219609e>)
struct lambda_03b557a20f648fdc90a7d988c219609e
{
    BSContainer::ForEachResult operator()(BGSTerrainNode* apNode, bool& abShouldDelete) const
    {
        apNode->UpdateFade();
        if ((apNode->uiFlags & 0x38000) == 0)
            abShouldDelete = true;
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1407c3fc0
template void BSTArray<BGSTerrainNode*, BSTArrayHeapAllocator>::ConditionalRemove<const lambda_03b557a20f648fdc90a7d988c219609e>(
    const lambda_03b557a20f648fdc90a7d988c219609e& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_BGSTerrainNode
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x142a675c0  shared/distantterrain/BGSTerrainManager.cpp:54
namespace ns_init_bShowLODInEditor {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace ns_init_bShowLODInEditor

// @f4 0x142a67620  shared/distantterrain/BGSTerrainManager.cpp:53
namespace ns_init_bUseNewTerrainSystem {
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
}   // namespace ns_init_bUseNewTerrainSystem

// @f4 0x142bbedd0
namespace ns_atexit_bShowLODInEditor {
// src: PC_PDB_2019 0x142a675c0: bShowLODInEditor. One definition, two functions: its dynamic initializer 0x142a675c0 and its atexit
// destructor 0x142bbedd0.
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
}   // namespace ns_atexit_bShowLODInEditor

// @f4 0x142bbee10
// src: PC_PDB_2019 0x142a67620: bUseNewTerrainSystem. One definition, two functions: its dynamic initializer 0x142a67620 and its atexit
// destructor 0x142bbee10.
SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);

// @f4 0x142bbee50
// src: PC_PDB_2019 0x142a676b0: fCameraAboveMaxHeightThreshold. One definition, two functions: its dynamic initializer 0x142a676b0 and its atexit
// destructor 0x142bbee50.
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);
