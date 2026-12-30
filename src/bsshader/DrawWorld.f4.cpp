// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3A.h"
#include "NiPoint2.h"
#include <new>
#include <string.h>
#include <DirectXMath.h>
#include "BSSpinLock.h"
#include "BSNonReentrantSpinLock.h"
#include "Setting.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/NiColorA.h"
#include "shared/BSTArrayIterator.h"
#include "shared/NiRect.h"
#include "shared/BSShader.h"
#include "NiAVObject.h"
#include "types/NiRTTI.h"
#include "types/NiCamera.h"
#include "types/BSCompoundFrustum.h"
#include "types/BSCuller.h"
#include "types/NiAccumulator.h"
#include "types/NiFrustumPlanes.h"
#include "types/BSGeometry.h"
#include "types/BSDFCompositeShader.h"
#include "types/BSComputeShader.h"
#include "types/NiBackToFrontAccumulator.h"
#include "types/NiAlphaAccumulator.h"

// @f4 0x14284df50  bsshader/DrawWorld.cpp:621
#pragma push_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DrawWorld_BuildSceneLists {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS

class NiNode;
class BSMultiBoundNode;
class BSMultiBoundRoom;
class BSPortal;
class BSPortalGraph;
class BSPortalGraphEntry;
namespace CullingJob { struct SubGroup; }

// The thread saves its current memory context while it builds the scene lists.
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
    explicit MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
    unsigned previous;
};


// Overloaded virtuals appear in reverse order here. The non-const IsNode is slot 4 (+0x20).
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;      // +0x10
    virtual NiNode* IsNode();                   // +0x20
    virtual const NiNode* IsNode() const;       // +0x18
    virtual void* IsSwitchNode();               // +0x28
    virtual void* IsFadeNode();                 // +0x30
    virtual BSMultiBoundNode* IsMultiBoundNode();   // +0x38
};

class NiAVObject : public NiObject {
public:
    bool GetAppCulled() const { return (m_uFlags & 1) != 0; }
    char sceneTransforms[0xb0 - 0x10];
    NiBound m_kWorldBound;   // 0xb0
    char previousTransformAndCollision[0x108 - 0xc0];
    unsigned __int64 m_uFlags;   // 0x108
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T> class NiTObjectArray {
public:
    virtual ~NiTObjectArray();
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned i) const { return m_pBase[i]; }
    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject {
public:
    unsigned GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned i) const {
        if (m_kChildren.GetSize() <= i)
            return 0;
        return m_kChildren.GetAt(i);
    }
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
    unsigned int m_uiAccumulatedNodeCount;
    char pad13c[4];
};

// GetMultiBoundRoom occupies slot 67 after the unused virtuals.
class BSMultiBoundNode : public NiNode {
public:
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate();
    virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void AttachChild(); virtual void InsertChildAt(); virtual void v60(); virtual void v61();
    virtual void v62(); virtual void v63(); virtual void v64(); virtual void v65(); virtual void UpdateUpwardPass();
    virtual BSMultiBoundRoom* GetMultiBoundRoom();   // +0x218
    char pad140[0x10];
};

template <class T> class NiTListItem {
public:
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};
template <class T> class NiTPointerList {
public:
    bool IsEmpty() const { return m_uiCount == 0; }
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& kPos) const {
        T& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    unsigned int m_uiCount;
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
    NiTPointerList<BSPortal*> kPortalList;   // 0x150
};

class BSPortalSharedNode : public NiNode {};

class BSPortal {
public:
    char occlusionPlane[0x130];
    BSMultiBoundRoom* pMultiBoundRoom[2];          // 0x130
    NiPointer<BSPortalSharedNode> spSharedGeometry;   // 0x140
};

class BSPortalGraph : public NiRefObject {
public:
    bool IsCompatibleEntry(BSPortalGraphEntry* apEntry);
    NiTPointerList<void*> lOccluderList;   // 0x10
    NiTPointerList<BSPortal*> lPortalList;   // 0x28
    BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> lMultiBoundRoomList;   // 0x40
    char pad58[0xc0 - 0x58];
    unsigned int uiWorldID;   // 0xc0
};

struct RoomArray : BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> {
    typedef NiPointer<BSMultiBoundRoom> Item;
    struct iterator {
        Item* pItem;
        iterator(Item* apItem) : pItem(apItem) {}
        Item& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& rhs) const { return pItem != rhs.pItem; }
    };
    bool empty() const { return !size; }
    iterator begin() { return empty() ? 0 : static_cast<Item*>(data); }
    iterator end() { return empty() ? 0 : static_cast<Item*>(data) + size; }
};

typedef NiPointer<BSMultiBoundRoom> RoomPtr;
class BSCullingGroup;
class BSCullingProcess;
// The array uses the 16-byte aligned allocator. Its shared nested type has a longer name.
typedef BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator GroupAllocator;
typedef BSTArray<BSCullingGroup, GroupAllocator> GroupArray;

namespace DrawWorld {
void LightUpdate();
void BuildSceneLists(BSCullingProcess* apCullingProcess, BSCullingGroup& aCullingGroup, BSCullingGroup& aNonShadowCullingGroup,
                     BSCullingGroup& aUmbraCullingGroup, GroupArray& aRoomAndPortalGroups, bool abExcludeRoomsAndPortals);
}

class BSPortalGraphEntry : public NiRefObject {
    friend void DrawWorld::BuildSceneLists(BSCullingProcess*, BSCullingGroup&, BSCullingGroup&, BSCullingGroup&, GroupArray&, bool);
public:
    void SetPortalGraph(BSPortalGraph* apPortalGraph);
    void ClearVisibility();
protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apSpace) const;
    void AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum);
public:
    BSPortalGraph* pPortalGraph;   // 0x10
    RoomArray lMultiBoundRoomAccumList;   // 0x18
    char pad30[0x138 - 0x30];
    bool bVisibleUnboundSpace;   // 0x138
    bool bEnableAccumulation;    // 0x139
    int kRootVisibilityType;     // 0x13c
    unsigned int uiWorldID;      // 0x140
};

class BSCullingProcess {
public:
    bool AddShared(NiAVObject* apObject);
    char pad0[0x18];
    const NiCamera* m_pkCamera;   // 0x18
    char pad20[0x150 - 0x20];
    BSPortalGraphEntry* pPortalGraphEntry;   // 0x150
};

template <class T, class A, int N> class BSTObjectArena {
public:
    ~BSTObjectArena();
    char data[0x38];
};

class BSCullingGroup {
public:
    struct CullerArenaAlloc {};
    ~BSCullingGroup() { Cleanup(true, true); }
    void Cleanup(bool abCleanP1, bool abCleanP2);
    void StartAdding(const NiCamera* apCamera);
    void Add(NiAVObject* apObj, const NiBound& aBound, unsigned int aFlags);
    void SetCompoundFrustum(BSCompoundFrustum* apCompoundFrustum);
    float pCullingPlanes[24];   // 0x0
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;   // 0x60
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;   // 0x98
    BSCuller* pCurN;   // 0xd0
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;   // 0xd8
    BSCuller* pCurP1;   // 0x110
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;   // 0x118
    BSCuller* pCurP2;   // 0x150
    BSCompoundFrustum* pCompoundFrustum;   // 0x158
    const NiCamera* pCamera;   // 0x160
    bool bUseExistingVis;   // 0x168
    bool bCallFadeNodeOnVisible;   // 0x169
    bool bIgnorePrecull;   // 0x16a
};

// The aligned array appends a default group and returns its index.
extern unsigned int BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Add(GroupArray* self);

inline bool SetGroupsAllocSize(GroupArray& arr, unsigned n) {
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&arr);
    return arr.SetAllocSize(functor, arr.iAllocSize, n, sizeof(BSCullingGroup));
}

class ShadowSceneNode : public NiNode {
public:
    class BSCompoundFrustum* BuildSharedCompoundFrustum(BSCullingProcess* apCullingProcess, BSPortal* apPortal);
    char pad140[0x14c - 0x140];
    unsigned int uiVisibleShadowLights;   // 0x14c
    char pad150[0x238 - 0x150];
    BSPortalGraph* pBSPortalGraph;   // 0x238
};

namespace BSPreCulledObjects {
bool QEnabled();
void AddToCullingGroup(BSCullingGroup& arCullingGroup, BSCullingGroup& arNonShadowCullingGroup);
}

extern ShadowSceneNode* BSShaderManager_St;
extern NiAVObject* DrawWorld_pInterior;
extern NiAVObject* DrawWorld_pWaterRoot;
extern NiAVObject* BSParticleSystemManager_spInstance;
extern bool DrawWorld_bFixedWorld;
extern const NiRTTI NiNode_ms_RTTI;

static inline void AddVisibleChild(NiNode* apNode, unsigned i, BSCullingGroup& arGroup) {
    NiAVObject* pChild = apNode->GetAt(i);
    if (pChild && !pChild->GetAppCulled())
        arGroup.Add(pChild, pChild->m_kWorldBound, 0);
}

static __forceinline void AddChildren(NiNode* node, BSCullingGroup& group) {
    for (unsigned i = 0; node && i < node->GetArrayCount(); ++i) {
        NiAVObject* child = node->m_kChildren.GetAt(i);
        if (child)
            group.Add(child, child->m_kWorldBound, 0);
    }
}

static __forceinline BSCullingGroup& AddGroup(GroupArray& groups) {
    unsigned index = BSTArray_BSCullingGroup_BSTAlignedHeapArrayAllocator_16_Allocator_Add(&groups);
    return static_cast<BSCullingGroup*>(groups.pBuffer)[index];
}

// src: PC_PDB_2019 0x14284df50
void DrawWorld::BuildSceneLists(BSCullingProcess* apCullingProcess, BSCullingGroup& aCullingGroup, BSCullingGroup& aNonShadowCullingGroup,
                                BSCullingGroup& aUmbraCullingGroup, GroupArray& aRoomAndPortalGroups, bool abExcludeRoomsAndPortals) {
    MemoryContext context(0x19);
    ShadowSceneNode* pShadowSceneNode = BSShaderManager_St;
    BSPortalGraphEntry* pEntry = apCullingProcess->pPortalGraphEntry;
    BSCullingGroup* pGroups = static_cast<BSCullingGroup*>(aRoomAndPortalGroups.pBuffer);
    if (pGroups) {
        unsigned uiGroups = aRoomAndPortalGroups.size;
        for (unsigned i = 0; i < uiGroups; ++i, ++pGroups)
            pGroups->~BSCullingGroup();
        aRoomAndPortalGroups.size = 0;
    }
    AddVisibleChild(pShadowSceneNode, 0, aNonShadowCullingGroup);
    AddVisibleChild(pShadowSceneNode, 1, aNonShadowCullingGroup);
    if (BSPreCulledObjects::QEnabled()) {
        BSPreCulledObjects::AddToCullingGroup(aUmbraCullingGroup, aNonShadowCullingGroup);
        DrawWorld::LightUpdate();
        aUmbraCullingGroup.Add(BSParticleSystemManager_spInstance, BSParticleSystemManager_spInstance->m_kWorldBound, 0);
    }
    bool bShadowsOnly = BSPreCulledObjects::QEnabled() && BSShaderManager_St->uiVisibleShadowLights > 0;
    if (!BSPreCulledObjects::QEnabled() || bShadowsOnly) {
        if (!bShadowsOnly) {
            NiAVObject* pChild2 = pShadowSceneNode->GetAt(2);
            if (pChild2 && !pChild2->GetAppCulled()) {
                NiNode* pNode2 = pChild2->IsNode();
                if (pNode2) {
                    NiAVObject* pSub = pNode2->GetAt(0);
                    if (pSub && !pSub->GetAppCulled()) {
                        NiNode* pSubNode = pSub->IsNode();
                        if (pSubNode) {
                            AddVisibleChild(pSubNode, 0, aNonShadowCullingGroup);
                            AddVisibleChild(pSubNode, 1, aNonShadowCullingGroup);
                            AddVisibleChild(pSubNode, 2, aCullingGroup);
                        }
                    }
                    AddVisibleChild(pNode2, 1, aNonShadowCullingGroup);
                    AddVisibleChild(pNode2, 2, aNonShadowCullingGroup);
                }
            }
        }
        bool bVisibleUnboundSpace = pEntry->bVisibleUnboundSpace;
        NiNode* pRoot = pShadowSceneNode->GetAt(3)->IsNode();
        BSPortalGraph* pPortalGraph = pEntry->pPortalGraph;
        SetGroupsAllocSize(aRoomAndPortalGroups, pPortalGraph->lMultiBoundRoomList.size * 10);
        if (bVisibleUnboundSpace) {
            if (!DrawWorld_pInterior) {
                if (pRoot && !pRoot->GetAppCulled()) {
                    for (unsigned i = 0; i < pRoot->GetArrayCount(); ++i) {
                        NiAVObject* pChild = pRoot->m_kChildren.GetAt(i);
                        if (!pChild)
                            continue;
                        NiNode* pNode = pChild->IsNode();
                        if (!pNode || pNode->GetAppCulled())
                            continue;
                        pNode->m_uFlags |= 0x40000000000ull;
                        if (i < 1) {
                            if (!bShadowsOnly)
                                aNonShadowCullingGroup.Add(pChild, pChild->m_kWorldBound, 0);
                            continue;
                        }
                        for (unsigned j = 0; j < pNode->GetArrayCount(); ++j) {
                            NiAVObject* pSub = pNode->m_kChildren.GetAt(j);
                            if (!pSub)
                                continue;
                            if (j == 0 || j == 1 || j == 4)
                                continue;
                            if (DrawWorld_bFixedWorld && j == 2)
                                continue;
                            NiNode* pSubNode = pSub->IsNode();
                            if (pSubNode) {
                                if (pSubNode->GetAppCulled())
                                    continue;
                                unsigned k = 0;
                                if (j == 3 || j == 9) {
                                    for (; k < pSubNode->GetArrayCount(); ++k) {
                                        NiAVObject* pObj = pSubNode->m_kChildren.GetAt(k);
                                        if (!pObj || pObj->GetAppCulled())
                                            continue;
                                        if (j == 3 && pObj->GetRTTI() == &NiNode_ms_RTTI) {
                                            AddChildren(static_cast<NiNode*>(pObj), aCullingGroup);
                                        } else
                                            aCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                                    }
                                } else if (j == 2) {
                                    if (!bShadowsOnly) {
                                        for (; k < pSubNode->GetArrayCount(); ++k) {
                                            NiAVObject* pObj = pSubNode->m_kChildren.GetAt(k);
                                            if (pObj && !pObj->GetAppCulled())
                                                aNonShadowCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                                        }
                                    }
                                }
                            } else if (!pSub->GetAppCulled())
                                aCullingGroup.Add(pSub, pSub->m_kWorldBound, 0);
                        }
                    }
                }
            } else {
                if (!bShadowsOnly)
                    AddVisibleChild(pRoot, 0, aNonShadowCullingGroup);
                NiNode* pLODRoot = DrawWorld_pInterior ? DrawWorld_pInterior->IsNode() : 0;
                if (pLODRoot && !pLODRoot->GetAppCulled()) {
                    pLODRoot->m_uFlags |= 0x40000000000ull;
                    for (unsigned i = 0; i < pLODRoot->GetArrayCount(); ++i) {
                        NiAVObject* pChild = pLODRoot->m_kChildren.GetAt(i);
                        if (!pChild)
                            continue;
                        if (i == 0 || i == 1 || i == 4)
                            continue;
                        NiNode* pNode = pChild->IsNode();
                        if (!pNode || pNode->GetAppCulled())
                            continue;
                        unsigned k = 0;
                        if (i == 3 || i == 9) {
                            for (; k < pNode->GetArrayCount(); ++k) {
                                NiAVObject* pObj = pNode->m_kChildren.GetAt(k);
                                if (!pObj || pObj->GetAppCulled())
                                    continue;
                                if (i == 3 && pObj->GetRTTI() == &NiNode_ms_RTTI) {
                                    AddChildren(static_cast<NiNode*>(pObj), aCullingGroup);
                                } else
                                    aCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                            }
                        } else if (i != 2) {
                            // Only the room branch remains once we set aside the non-shadow children.
                            if (i != 7)
                                continue;
                            for (; k < pNode->GetArrayCount(); ++k) {
                                NiAVObject* pObj = pNode->m_kChildren.GetAt(k);
                                BSMultiBoundNode* pMultiBound = pObj->IsMultiBoundNode();
                                if (pMultiBound && pMultiBound->GetMultiBoundRoom()) {
                                    if (!abExcludeRoomsAndPortals) {
                                        BSMultiBoundRoom* pRoom = pMultiBound->GetMultiBoundRoom();
                                        BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                                        group.StartAdding(apCullingProcess->m_pkCamera);
                                        group.bCallFadeNodeOnVisible = true;
                                        group.SetCompoundFrustum(pEntry->GetVisibilityFromMap(pRoom));
                                        for (unsigned m = 0; m < pRoom->GetArrayCount(); ++m) {
                                            NiAVObject* pLeaf = pRoom->m_kChildren.GetAt(m);
                                            if (pLeaf && !pLeaf->GetAppCulled())
                                                group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                                        }
                                    }
                                } else if (!pObj->GetAppCulled())
                                    aCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                            }
                        } else {
                            if (!bShadowsOnly) {
                                for (; k < pNode->GetArrayCount(); ++k) {
                                    NiAVObject* pObj = pNode->m_kChildren.GetAt(k);
                                    if (pObj && !pObj->GetAppCulled())
                                        aNonShadowCullingGroup.Add(pObj, pObj->m_kWorldBound, 0);
                                }
                            }
                        }
                    }
                }
            }
        } else if (!bShadowsOnly)
            aNonShadowCullingGroup.Add(DrawWorld_pWaterRoot, DrawWorld_pWaterRoot->m_kWorldBound, 0);

        if (!BSShaderManager_St->pBSPortalGraph || !BSShaderManager_St->pBSPortalGraph->IsCompatibleEntry(pEntry)) {
            pPortalGraph = BSShaderManager_St->pBSPortalGraph;
            pEntry->SetPortalGraph(pPortalGraph);
            pEntry->uiWorldID = pPortalGraph ? pPortalGraph->uiWorldID : 0;
            pEntry->ClearVisibility();
        }
        if (pEntry->bEnableAccumulation && !BSPreCulledObjects::QEnabled()) {
            RoomArray* pRooms;
            if (pPortalGraph && (pRooms = &pEntry->lMultiBoundRoomAccumList)) {
                RoomArray::iterator it = pRooms->begin(), last = pRooms->end();
                for (; it != last; ++it) {
                    RoomPtr spRoom(*it);
                    if (!spRoom)
                        continue;
                    if (!bVisibleUnboundSpace || !DrawWorld_pInterior) {
                        BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                        group.StartAdding(apCullingProcess->m_pkCamera);
                        group.bCallFadeNodeOnVisible = true;
                        group.SetCompoundFrustum(pEntry->GetVisibilityFromMap(spRoom));
                        for (unsigned m = 0; m < spRoom->GetArrayCount(); ++m) {
                            NiAVObject* pLeaf = spRoom->m_kChildren.GetAt(m);
                            if (pLeaf && !pLeaf->GetAppCulled())
                                group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                        }
                    }
                    if (!spRoom->kPortalList.IsEmpty()) {
                        NiTListItem<BSPortal*>* pos = spRoom->kPortalList.GetHeadPos();
                        while (pos) {
                            BSPortal* pPortal = spRoom->kPortalList.GetNext(pos);
                            if (pPortal && apCullingProcess->AddShared(pPortal->spSharedGeometry)) {
                                BSPortalSharedNode* pShared = pPortal->spSharedGeometry;
                                if (pShared) {
                                    BSCompoundFrustum* pFrustum = BSShaderManager_St->BuildSharedCompoundFrustum(apCullingProcess, pPortal);
                                    if (pFrustum) {
                                        BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                                        group.StartAdding(apCullingProcess->m_pkCamera);
                                        group.bCallFadeNodeOnVisible = true;
                                        group.SetCompoundFrustum(pFrustum);
                                        pEntry->AddVisibilityToMap(pPortal->spSharedGeometry, pFrustum);
                                        for (unsigned m = 0; m < pShared->GetArrayCount(); ++m) {
                                            NiAVObject* pLeaf = pShared->m_kChildren.GetAt(m);
                                            if (pLeaf && !pLeaf->GetAppCulled())
                                                group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (bVisibleUnboundSpace && pPortalGraph) {
                NiTListItem<BSPortal*>* pos = pPortalGraph->lPortalList.GetHeadPos();
                while (pos) {
                    BSPortal* pPortal = pPortalGraph->lPortalList.GetNext(pos);
                    if (pPortal && apCullingProcess->AddShared(pPortal->spSharedGeometry)) {
                        BSPortalSharedNode* pShared = pPortal->spSharedGeometry;
                        if (pShared) {
                            BSCullingGroup& group = AddGroup(aRoomAndPortalGroups);
                            group.StartAdding(apCullingProcess->m_pkCamera);
                            group.bCallFadeNodeOnVisible = true;
                            group.SetCompoundFrustum(pEntry->GetVisibilityFromMap(pShared));
                            for (unsigned m = 0; m < pShared->GetArrayCount(); ++m) {
                                NiAVObject* pLeaf = pShared->m_kChildren.GetAt(m);
                                if (pLeaf && !pLeaf->GetAppCulled())
                                    group.Add(pLeaf, pLeaf->m_kWorldBound, 0);
                            }
                        }
                    }
                }
            }
        }
    }
    AddVisibleChild(pShadowSceneNode, 6, aNonShadowCullingGroup);
    AddVisibleChild(pShadowSceneNode, 7, aNonShadowCullingGroup);
    AddVisibleChild(pShadowSceneNode, 10, aNonShadowCullingGroup);
}
}   // namespace ns_DrawWorld_BuildSceneLists
#pragma pop_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14284f350  bsshader/DrawWorld.cpp:1194
#pragma push_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DrawWorld_MainAccum {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS

class BSShaderAccumulator;
class BSCullingProcess;
class ShadowSceneNode;
class NiNode;
class NiAVObject;

struct NiAVObjectVirtuals {
    void *slots0[4];
    NiNode *(*IsNode)(NiAVObject *);
    void *slots1[1];
    void *(*IsSwitchNode)(NiAVObject *);
};
class NiAVObject {
public:
    NiAVObjectVirtuals *pVirtuals;
    char objectData[0xa8];
    NiBound WorldBound;
    char properties[0x48];
    unsigned __int64 uiFlags;
    NiNode *IsNode() { return pVirtuals->IsNode(this); }
    void *IsSwitchNode() { return pVirtuals->IsSwitchNode(this); }
    bool QAppCulled() const { return (uiFlags & 1) != 0; }
    bool QFlag14() const { return ((uiFlags >> 14) & 1) != 0; }
    bool QCastsShadow() const { return !((uiFlags >> 40) & 1); }
    const NiBound &QWorldBound() const { return WorldBound; }
};
class NiNode : public NiAVObject {
public:
    char nodeData[0x18];
    NiAVObject **pChildren;
    unsigned short usCapacity;
    unsigned short usCount;
    unsigned short GetArrayCount() const { return usCount; }
    NiAVObject *GetAt(unsigned int auiIndex) const { return pChildren[auiIndex]; }
};

template <class T> struct BSTArrayIterator {
    T *pItem;
    BSTArrayIterator(T *apItem) : pItem(apItem) {}
    T &operator*() const { return *pItem; }
    T *operator->() const { return pItem; }
    BSTArrayIterator &operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator &arOther) const { return pItem != arOther.pItem; }
};

struct CullingQueueState {
    void *firstBlock;
    void **nextBlockLink;
    void *lastBlock;
    void *writeCursor;
    void *writeEnd;
    void *readCursor;
    unsigned count;
};
struct SmallRecordQueue : CullingQueueState {
    void BSTObjectArena_dtor_CullingJob();
    ~SmallRecordQueue() { BSTObjectArena_dtor_CullingJob(); }
};
struct LargeRecordQueue : CullingQueueState {
    void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor();
    ~LargeRecordQueue() { BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_dtor(); }
};
struct CullingBatch {
    LargeRecordQueue queue;
    void *current;
};
class BSCullingGroup {
public:
    unsigned char cullingData[0x60];
    SmallRecordQueue smallRecords;
    CullingBatch firstPrimary;
    CullingBatch secondPrimary;
    CullingBatch secondary;
    BSCompoundFrustum* firstPending;
    NiCamera* lastPending;
    bool bState;
    bool bActive;
    bool bSkipShadow;
    void StartAdding(const NiCamera *apCamera);
    void SetCompoundFrustum(BSCompoundFrustum *apCompoundFrustum);
    void Add(NiAVObject *apObj, const NiBound &aBound, unsigned int aFlags);
    void Process(bool abFirstStageOnly);
    void AccumulatePasses(BSShaderAccumulator *apAccumulator) const;
    void Cleanup(bool abCleanP1, bool abCleanP2);
    ~BSCullingGroup() { Cleanup(true, true); }
};
typedef BSTArray<BSCullingGroup, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> GroupStorage;
extern void BSTArray_ConstructDefaultItems_BSCullingGroup(GroupStorage *self, unsigned int aiStartIndex, unsigned int aiCount);
struct CullingGroupArray : GroupStorage {
    typedef BSTArrayIterator<BSCullingGroup> iterator;
    iterator begin() {
        BSCullingGroup *pfirst = static_cast<BSCullingGroup *>(pBuffer);
        if (!size)
            pfirst = 0;
        return pfirst;
    }
    iterator end() {
        BSCullingGroup *plast;
        if (!size)
            plast = 0;
        else
            plast = static_cast<BSCullingGroup *>(pBuffer) + size;
        return plast;
    }
    void DestructItems(unsigned aiStartIndex, unsigned aiCount) {
        BSCullingGroup *pnext = static_cast<BSCullingGroup *>(pBuffer) + aiStartIndex;
        for (unsigned i = 0; i < aiCount; ++i, ++pnext)
            pnext->~BSCullingGroup();
    }
    void Clear() {
        if (pBuffer) {
            DestructItems(0, size);
            size = 0;
        }
    }
    unsigned AddDefault() {
        unsigned uiIndex = AddUninitialized(BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(this),
                                             iAllocSize, sizeof(BSCullingGroup));
        if (uiIndex != 0xffffffff)
            BSTArray_ConstructDefaultItems_BSCullingGroup(this, uiIndex, 1);
        return uiIndex;
    }
    BSCullingGroup &operator[](unsigned auiIndex) { return static_cast<BSCullingGroup *>(pBuffer)[auiIndex]; }
};

struct ObjectArray : BSTArray<NiAVObject *, BSTArrayHeapAllocator> {
    typedef BSTArrayIterator<NiAVObject *> iterator;
    bool empty() const { return !size; }
    iterator begin() {
        return empty() ? 0 : static_cast<NiAVObject **>(data);
    }
    iterator end() {
        return empty() ? 0 : static_cast<NiAVObject **>(data) + size;
    }
};
struct BSPortalGraph {
    char graphData[0x58];
    ObjectArray AlwaysRenderArray;
};
struct BSPortalGraphEntry {
    char entryData[0x10];
    BSPortalGraph *pPortalGraph;
    char entryData2[0x50];
    BSCompoundFrustum CompoundFrustum;
    BSCompoundFrustum *QCompoundFrustum() { return &CompoundFrustum; }
};
class BSCullingProcess {
public:
    void SetAccumulator(NiAccumulator *apAccumulator);
};
class BSGeometryListCullingProcess : public BSCullingProcess {
public:
    void ClearCollectedGeometry();
    char cullingData[0x18];
    const NiCamera *pCamera;
    char cullingData2[0x130];
    BSPortalGraphEntry *pPortalGraphEntry;
    char cullingData3[0x30];
    BSCompoundFrustum *pCompoundFrustum;
};

class FirstPersonAccumulator;
struct FirstPersonAccumulatorVirtuals {
    void *slots0[4];
    FirstPersonAccumulator *(*GetActive)(FirstPersonAccumulator *);
    void *slots1[40];
    void (*SetEnabled)(FirstPersonAccumulator *, bool);
};
class FirstPersonAccumulator {
public:
    FirstPersonAccumulatorVirtuals *pVirtuals;
    FirstPersonAccumulator *GetActive() { return pVirtuals->GetActive(this); }
    void SetEnabled(bool abEnabled) { pVirtuals->SetEnabled(this, abEnabled); }
};
class BSShaderAccumulator {
public:
    char accumulatorData[0x10];
    const NiCamera *pCamera;
};
struct CameraHolder {
    char holderData[0x18];
    const NiCamera *pCamera;
};
class ShadowSceneNode {
public:
    char nodeData[0x180];
    unsigned short usPreCulledCount;
    void PreOnVisible(BSCullingProcess &arCuller);
};
namespace BSGraphics {
class State {
public:
    void SetCameraData(const NiCamera *apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
};
}
typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> SceneArray;

namespace BSPreCulledObjects { bool QEnabled(); }
namespace DrawWorld {
    void Add1stPersonGeomToCuller();
    // The room and portal array reaches this call through its aligned storage base.
    void BuildSceneLists(BSCullingProcess *, BSCullingGroup &, BSCullingGroup &, BSCullingGroup &, GroupStorage &, bool);
}
namespace CullingJob {
    void BeginBatch();
    void AddGroupToBatch(BSCullingGroup *, bool, bool, BSShaderAccumulator *, const NiCamera *, const NiFrustumPlanes *);
}
class BSShaderUtil {
public:
    static void AccumulateSceneArray(NiCamera *, const SceneArray &, BSCullingProcess &, bool);
};
extern bool CullingJob_QBatchEnabled();
// The two synchronization calls have distinct targets.
extern void CullingJob_EndBatch();
extern void CullingJob_WaitBatch();

extern bool BSShaderManager_St_cSceneGraph;
extern BSGeometryListCullingProcess *DrawWorld_pDrawWorldGeomListCullProc0;
extern BSGeometryListCullingProcess *DrawWorld_pDrawWorldGeomListCullProc1;
extern FirstPersonAccumulator *DrawWorld_p1stPerson;
extern BSShaderAccumulator *DrawWorld_spDrawWorldAccum;
extern BSShaderAccumulator *DrawWorld_spDraw1stPersonAccum;
extern NiCamera *DrawWorld_pVisCamera;
extern BSGraphics::State BSGraphics_gState;
extern const NiCamera *BSShaderManager_spCamera;
extern CameraHolder *DrawWorld_pCullingProcess;
extern ShadowSceneNode *BSShaderManager_St;
extern BSCullingGroup DrawWorld_kCullingGroup[4];
extern CullingGroupArray DrawWorld_kRoomAndPortalGroups;
extern void (*DrawWorld_LandscapeCullFunc)();
extern bool DrawWorld_b1stPersonEnable;
extern SceneArray DrawWorld_kAccumOneA;
extern SceneArray DrawWorld_kAccumTwoA;
extern SceneArray DrawWorld_kAccumNonShadowA;

static inline bool InRange(const NiNode *apNode, unsigned auiIndex) { return apNode && auiIndex < apNode->GetArrayCount(); }

namespace DrawWorld {
// src: PC_PDB_2019 0x14284f350
void MainAccum() {
    BSShaderManager_St_cSceneGraph = false;
    DrawWorld_pDrawWorldGeomListCullProc0->ClearCollectedGeometry();
    DrawWorld_pDrawWorldGeomListCullProc1->ClearCollectedGeometry();
    DrawWorld_p1stPerson->SetEnabled(true);
    BSPortalGraphEntry *pentry = DrawWorld_pDrawWorldGeomListCullProc0->pPortalGraphEntry;
    DrawWorld_spDrawWorldAccum->pCamera = DrawWorld_pVisCamera;
    BSGraphics_gState.SetCameraData(DrawWorld_pVisCamera, false, 0.0f, 1.0f);
    BSShaderManager_spCamera = DrawWorld_pVisCamera;
    DrawWorld_pCullingProcess->pCamera = DrawWorld_pVisCamera;
    BSShaderManager_St->PreOnVisible(*DrawWorld_pDrawWorldGeomListCullProc0);
    bool bpreCulled = BSPreCulledObjects::QEnabled() && BSShaderManager_St->usPreCulledCount > 0;

    DrawWorld_kCullingGroup[3].StartAdding(DrawWorld_pVisCamera);
    BSCompoundFrustum *pfrustum = pentry->QCompoundFrustum();
    DrawWorld_kCullingGroup[3].bActive = true;
    DrawWorld_kCullingGroup[3].SetCompoundFrustum(pfrustum);
    DrawWorld_kCullingGroup[0].StartAdding(DrawWorld_pVisCamera);
    DrawWorld_kCullingGroup[0].bActive = true;
    DrawWorld_kCullingGroup[0].SetCompoundFrustum(pfrustum);
    DrawWorld_kCullingGroup[0].bSkipShadow = bpreCulled;
    DrawWorld_kCullingGroup[1].StartAdding(DrawWorld_pVisCamera);
    DrawWorld_kCullingGroup[1].bActive = true;
    DrawWorld_kCullingGroup[1].SetCompoundFrustum(pfrustum);
    DrawWorld_kRoomAndPortalGroups.Clear();
    BuildSceneLists(DrawWorld_pDrawWorldGeomListCullProc0, DrawWorld_kCullingGroup[0], DrawWorld_kCullingGroup[1], DrawWorld_kCullingGroup[3], DrawWorld_kRoomAndPortalGroups, BSPreCulledObjects::QEnabled());
    DrawWorld_LandscapeCullFunc();

    if (!BSPreCulledObjects::QEnabled() || bpreCulled) {
        BSPortalGraph *pgraph = pentry->pPortalGraph;
        BSCullingGroup &group = DrawWorld_kRoomAndPortalGroups[DrawWorld_kRoomAndPortalGroups.AddDefault()];
        group.StartAdding(DrawWorld_pDrawWorldGeomListCullProc0->pCamera);
        group.bActive = true;
        group.SetCompoundFrustum(0);
        for (NiAVObject *&object : pgraph->AlwaysRenderArray) {
            if (object->QAppCulled())
                continue;
            NiNode *pnode = object->IsNode();
            if (pnode && !(pnode->QFlag14() && pnode->IsSwitchNode())) {
                unsigned i = 0;
                while (InRange(pnode, i)) {
                    NiAVObject *pchild = pnode->GetAt(i);
                    if (pchild && !pchild->QAppCulled()) {
                        if (pchild->QCastsShadow())
                            DrawWorld_kCullingGroup[0].Add(pchild, pchild->QWorldBound(), 0);
                        else if (!bpreCulled)
                            DrawWorld_kCullingGroup[1].Add(pchild, pchild->QWorldBound(), 0);
                    }
                    ++i;
                }
            } else {
                group.Add(object, object->QWorldBound(), 0);
            }
        }
    }

    bool bbatch = CullingJob_QBatchEnabled();
    if (bbatch) {
        CullingJob::BeginBatch();
        if (BSPreCulledObjects::QEnabled())
            CullingJob::AddGroupToBatch(&DrawWorld_kCullingGroup[3], false, false, DrawWorld_spDrawWorldAccum, 0, 0);
        else
            CullingJob::AddGroupToBatch(&DrawWorld_kCullingGroup[0], false, false, DrawWorld_spDrawWorldAccum, 0, 0);
        CullingJob::AddGroupToBatch(&DrawWorld_kCullingGroup[1], false, false, DrawWorld_spDrawWorldAccum, 0, 0);
        if (!BSPreCulledObjects::QEnabled()) {
            for (CullingGroupArray::iterator pgroup = DrawWorld_kRoomAndPortalGroups.begin(), pend = DrawWorld_kRoomAndPortalGroups.end(); pgroup != pend; ++pgroup)
                CullingJob::AddGroupToBatch(&*pgroup, false, false, DrawWorld_spDrawWorldAccum, 0, 0);
        }
        if (DrawWorld_b1stPersonEnable) {
            FirstPersonAccumulator *pactive = DrawWorld_p1stPerson->GetActive();
            if (pactive) {
                pactive->SetEnabled(false);
                Add1stPersonGeomToCuller();
                CullingJob::AddGroupToBatch(&DrawWorld_kCullingGroup[2], false, false, DrawWorld_spDraw1stPersonAccum, 0, 0);
            }
        }
        CullingJob_EndBatch();
    } else {
        if (BSPreCulledObjects::QEnabled()) {
            DrawWorld_kCullingGroup[3].Process(false);
            DrawWorld_kCullingGroup[3].AccumulatePasses(DrawWorld_spDrawWorldAccum);
            DrawWorld_kCullingGroup[3].bActive = false;
        } else {
            DrawWorld_kCullingGroup[0].Process(false);
            DrawWorld_kCullingGroup[0].AccumulatePasses(DrawWorld_spDrawWorldAccum);
        }
        DrawWorld_kCullingGroup[0].bActive = false;
        DrawWorld_kCullingGroup[1].Process(false);
        DrawWorld_kCullingGroup[1].AccumulatePasses(DrawWorld_spDrawWorldAccum);
        DrawWorld_kCullingGroup[1].Cleanup(true, true);
        for (CullingGroupArray::iterator pgroup = DrawWorld_kRoomAndPortalGroups.begin(), pend = DrawWorld_kRoomAndPortalGroups.end(); pgroup != pend; ++pgroup) {
            if (!BSPreCulledObjects::QEnabled()) {
                pgroup->Process(false);
                pgroup->AccumulatePasses(DrawWorld_spDrawWorldAccum);
                pgroup->bActive = false;
                pgroup->Cleanup(true, true);
            } else {
                pgroup->bActive = false;
            }
        }
        DrawWorld_kRoomAndPortalGroups.Clear();
    }

    DrawWorld_pDrawWorldGeomListCullProc0->SetAccumulator(0);
    DrawWorld_pDrawWorldGeomListCullProc1->SetAccumulator(0);
    if (pfrustum)
        pfrustum->PrethreadOpList();
    DrawWorld_pDrawWorldGeomListCullProc0->pCamera = DrawWorld_pVisCamera;
    DrawWorld_pDrawWorldGeomListCullProc0->pCompoundFrustum = pfrustum;
    DrawWorld_pDrawWorldGeomListCullProc1->pCamera = DrawWorld_pVisCamera;
    DrawWorld_pDrawWorldGeomListCullProc1->pCompoundFrustum = pfrustum;
    BSShaderUtil::AccumulateSceneArray(DrawWorld_pVisCamera, DrawWorld_kAccumOneA, *DrawWorld_pDrawWorldGeomListCullProc0, false);
    BSShaderUtil::AccumulateSceneArray(DrawWorld_pVisCamera, DrawWorld_kAccumTwoA, *DrawWorld_pDrawWorldGeomListCullProc1, false);
    DrawWorld_pDrawWorldGeomListCullProc0->pCompoundFrustum = 0;
    BSShaderUtil::AccumulateSceneArray(DrawWorld_pVisCamera, DrawWorld_kAccumNonShadowA, *DrawWorld_pDrawWorldGeomListCullProc0, false);

    if (bbatch) {
        CullingJob_WaitBatch();
        DrawWorld_kCullingGroup[3].bActive = false;
        DrawWorld_kCullingGroup[0].bActive = false;
        DrawWorld_kCullingGroup[1].Cleanup(true, true);
        for (CullingGroupArray::iterator pgroup = DrawWorld_kRoomAndPortalGroups.begin(), pend = DrawWorld_kRoomAndPortalGroups.end(); pgroup != pend; ++pgroup) {
            pgroup->bActive = false;
            pgroup->Cleanup(true, true);
        }
        DrawWorld_kRoomAndPortalGroups.Clear();
        DrawWorld_kCullingGroup[2].Cleanup(true, true);
        DrawWorld_p1stPerson->SetEnabled(true);
    } else if (DrawWorld_b1stPersonEnable) {
        FirstPersonAccumulator *paccumulator = DrawWorld_p1stPerson;
        FirstPersonAccumulator *pactive = paccumulator->GetActive();
        paccumulator->SetEnabled(false);
        if (pactive) {
            Add1stPersonGeomToCuller();
            DrawWorld_kCullingGroup[2].Process(false);
            DrawWorld_kCullingGroup[2].AccumulatePasses(DrawWorld_spDraw1stPersonAccum);
            DrawWorld_kCullingGroup[2].Cleanup(true, true);
        }
        paccumulator->SetEnabled(true);
    }
}
} // namespace DrawWorld
}   // namespace ns_DrawWorld_MainAccum
#pragma pop_macro("BSTALIGNEDHEAPARRAYALLOCATOR_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142850100  bsshader/DrawWorld.cpp:1463
namespace ns_DrawWorld_Restore1stPersonToWorld {



class NiAVObject : public NiRefObject {
public:
    char pad10[0x60 - 0x10];
    NiPoint3 m_kLocalTranslate;  // 60
    char pad6c[0xa0 - 0x6c];
    NiPoint3 m_kWorldTranslate;  // A0
    char padac[0x108 - 0xac];
    unsigned __int64 m_uFlags;   // 108
};


// A BSTArray of scene objects kept by DrawWorld.
struct ObjectArray {
    typedef BSTArrayIterator<NiPointer<NiAVObject> > iterator;

    iterator begin()
    {
        NiPointer<NiAVObject>* first = static_cast<NiPointer<NiAVObject>*>(alloc.data);
        if (!base.size)
            first = 0;
        return iterator(first);
    }

    iterator end()
    {
        NiPointer<NiAVObject>* last = 0;
        if (base.size)
            last = static_cast<NiPointer<NiAVObject>*>(alloc.data) + base.size;
        return iterator(last);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

enum BSVisitControl {
    BSVC_CONTINUE = 0
};


// BSVisit::TraverseScenegraphGeometries<lambda>
template <class F>
struct BSVisit_TraverseScenegraphGeometries_lambda_a13b353f_ {
    static BSVisitControl Call(NiAVObject* apAVObject, const F& visitor)
#ifdef __clang__   // the only visitor does nothing
    { return BSVC_CONTINUE; }
#else
    ;
#endif
};

template <class F>
inline BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, const F& visitor)
{
    return BSVisit_TraverseScenegraphGeometries_lambda_a13b353f_<F>::Call(apAVObject, visitor);
}

class BSThreadStagesManager {
public:
    static void SetThreadStage(unsigned int uiStage);
};

class BSShaderManager {
public:
    static void SetRenderMode(unsigned int uiMode);
};

struct EyeHolder {
    char pad00[0x28];
    NiAVObject* pEyeObject;  // 28
};

struct AccumulatorState {
    char pad000[0x30c];
    NiPoint3 kEyePosition;  // 30C
};

extern ObjectArray DrawWorld_Additional1stPersonGeom;          // first-person objects moved into the world
extern NiPoint3 DrawWorld_k1stPersonCameraLocation;             // saved camera position
extern NiAVObject* DrawWorld_sp1stPersonCamera;          // the camera
extern unsigned int DrawWorld_ui1stPersonThreadStage;         // saved thread stage
extern EyeHolder* DrawWorld_pCamera;
extern AccumulatorState* DrawWorld_pShadowSceneNode;

namespace DrawWorld {
    void Restore1stPersonToWorld();
}

// src: PC_PDB_2019 0x142850100
void DrawWorld::Restore1stPersonToWorld()
{
    for (NiPointer<NiAVObject>& spObject : DrawWorld_Additional1stPersonGeom) {
        spObject->m_uFlags &= ~0x800ull;
        TraverseScenegraphGeometries(spObject, [](BSGeometry*) -> BSVisitControl { return BSVC_CONTINUE; });
    }

    if (DrawWorld_Additional1stPersonGeom.alloc.data) {
        NiPointer<NiAVObject>* pItem = static_cast<NiPointer<NiAVObject>*>(DrawWorld_Additional1stPersonGeom.alloc.data);
        uint32_t uiCount = DrawWorld_Additional1stPersonGeom.base.size;
        if (uiCount) {
            for (size_t i = uiCount; i; --i) {
                pItem->~NiPointer<NiAVObject>();
                ++pItem;
            }
        }
        DrawWorld_Additional1stPersonGeom.alloc.Deallocate();
        DrawWorld_Additional1stPersonGeom.base.size = 0;
    }

    DrawWorld_sp1stPersonCamera->m_kWorldTranslate = DrawWorld_k1stPersonCameraLocation;
    BSThreadStagesManager::SetThreadStage(DrawWorld_ui1stPersonThreadStage);
    DrawWorld_pShadowSceneNode->kEyePosition = DrawWorld_pCamera->pEyeObject->m_kLocalTranslate;
    BSShaderManager::SetRenderMode(0);
}
}   // namespace ns_DrawWorld_Restore1stPersonToWorld

// @f4 0x142851bd0  bsshader/DrawWorld.cpp:2230
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_DrawWorld_RenderDeferredDecals {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The engine's scrap-heap array: BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 (name, layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    explicit BSTArray(uint32_t auiInitialReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiInitialReserve, sizeof(T));
    }
    ~BSTArray()
    {
        Clear();
    }
    void Clear()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(static_cast<IAllocatorFunctor&>(BSTArrayAllocatorFunctor<Allocator>(this)), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1))
            new (static_cast<T*>(Allocator::QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiInitialReserve)
        : BSTArray<T, BSScrapArrayAllocator>(auiInitialReserve) {}
};


class NiCamera
{
public:
    char pad_000[0x184];
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    NiRect<float> m_kPort;   // 0x184
};

namespace BSGraphics
{
    class VertexShader;
    class HullShader;
    class DomainShader;
    class PixelShader;
    class StructuredBuffer;
    class TriShape;
    class VertexBuffer;

    enum SetRenderTargetMode
    {
        SRTM_NO_CLEAR = 3
    };

    class Renderer
    {
    public:
        static Renderer& QInstance();
        void SetShaders(VertexShader* apVertexShader, HullShader* apHullShader, DomainShader* apDomainShader, PixelShader* apPixelShader);
        void CSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void CSSetStructuredBufferUAV(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
        void SetComputeConstants(unsigned char* apData, unsigned int auiSize);
        void ClearComputeShader();
        void DrawInstancedTriShape(TriShape* apTriShape, unsigned int auiStartIndex, unsigned int auiNumTriangles, unsigned int auiInstanceCount, unsigned __int64 auiVertexDesc, VertexBuffer* apInstanceBuffer);
    };

    class State
    {
    public:
        static State& QInstance();
        void SetCameraViewPort(const NiRect<float>& arViewPort, float afMinDepth, float afMaxDepth);
    };

    class RenderTargetManager
    {
    public:
        static RenderTargetManager& QInstance();
        void AcquireRenderTarget(int aiTarget);
        void ReleaseRenderTarget(int aiTarget);
        void SetCurrentRenderTarget(int aiSlot, int aiTarget, SetRenderTargetMode aeMode);
        void SetCurrentDepthStencilTarget(int aiTarget, SetRenderTargetMode aeMode, int aiSlice, bool abReadOnly);
        void SetCurrentViewportDefault();
        void SetTextureRenderTarget(unsigned int auiStage, int aiTarget, bool abForceAniso);
    };

    struct ViewData
    {
        NiRect<float> kViewPort;          // 0x00
        NiPoint2 kViewDepthRange;         // 0x10
        char pad_018[0x8];
        __m128 kViewUp;                   // 0x20
        __m128 kViewRight;                // 0x30
        __m128 kViewDir;                  // 0x40
        DirectX::XMMATRIX kViewMat;       // 0x50
    };

    struct RendererShadowState
    {
        unsigned int uiDirty;                       // 0x000
        char pad_004[0x10];
        unsigned int uiPSTextureDirty;              // 0x014
        unsigned int uiPSTextureStateDirty;         // 0x018
        char pad_01c[0x8c];
        int eDepthStencilDepthMode;                 // 0x0a8
        int eDepthStencilStencilMode;               // 0x0ac
        int eDepthStencilExMode;                    // 0x0b0
        unsigned int uiStencilRef;                  // 0x0b4
        int eRasterStateFillMode;                   // 0x0b8
        int eRasterStateCullMode;                   // 0x0bc
        int eRasterStateDepthBiasMode;              // 0x0c0
        int eRasterStateScissorMode;                // 0x0c4
        int eAlphaBlendMode;                        // 0x0c8
        int eAlphaBlendAlphaToCoverage;             // 0x0cc
        int eAlphaBlendWriteMode;                   // 0x0d0
        char pad_0d4[0x28c];
        int ePSTextureAddressMode[16];              // 0x360
        int ePSTextureFilterMode[16];               // 0x3a0
        void* pPSTexture[16];                       // 0x3e0
        char pad_460[0x250];
        NiPoint3A PosAdjust;                        // 0x6b0
        NiPoint3A PreviousPosAdjust;                // 0x6c0
        ViewData CameraData;                        // 0x6d0

        static RendererShadowState& QInstance();

        void SetPSTextureAddressMode(unsigned int auiStage, int aeMode)
        {
            if (ePSTextureAddressMode[auiStage] != aeMode)
            {
                ePSTextureAddressMode[auiStage] = aeMode;
                uiPSTextureStateDirty |= 1 << auiStage;
            }
        }
        void SetPSTextureFilterMode(unsigned int auiStage, int aeMode)
        {
            if (ePSTextureFilterMode[auiStage] != aeMode)
            {
                uiPSTextureStateDirty |= 1 << auiStage;
                ePSTextureFilterMode[auiStage] = aeMode;
            }
        }
        void SetPSTexture(unsigned int auiStage, void* apTexture)
        {
            if (pPSTexture[auiStage] != apTexture)
            {
                uiPSTextureDirty |= 1 << auiStage;
                pPSTexture[auiStage] = apTexture;
            }
        }
        void SetDepthStencilDepthMode(int aeMode)
        {
            if (eDepthStencilDepthMode != aeMode)
            {
                uiDirty |= 4;
                eDepthStencilDepthMode = aeMode;
            }
        }
        void SetDepthStencilStencilMode(int aeMode, unsigned int auiStencilRef)
        {
            if (eDepthStencilStencilMode != aeMode || uiStencilRef != auiStencilRef)
            {
                uiDirty |= 4;
                eDepthStencilStencilMode = aeMode;
                uiStencilRef = auiStencilRef;
            }
        }
        void SetRasterStateCullMode(int aeMode)
        {
            if (eRasterStateCullMode != aeMode)
            {
                uiDirty |= 8;
                eRasterStateCullMode = aeMode;
            }
        }
        void SetAlphaBlendMode(int aeMode)
        {
            if (eAlphaBlendMode != aeMode)
            {
                uiDirty |= 0x10;
                eAlphaBlendMode = aeMode;
            }
        }
        void SetAlphaBlendWriteMode(int aeMode)
        {
            if (eAlphaBlendWriteMode != aeMode)
            {
                uiDirty |= 0x10;
                eAlphaBlendWriteMode = aeMode;
            }
        }
    };

    struct Context
    {
        char pad_0000[0x1b70];
        RendererShadowState ShadowState;   // 0x1b70
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;   // BSGraphics::pCurrentContext  src: PDB 1.10.155
extern BSGraphics::Context* BSGraphics_pDefaultContext;                      // BSGraphics::pDefaultContext  src: CommonLibF4

// The shadow state of this thread's render context.  src: reasoned
inline BSGraphics::RendererShadowState& BSGraphics::RendererShadowState::QInstance()
{
    Context* pContext = BSGraphics_pCurContext;
    return pContext ? pContext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}

namespace BSResource
{
    // A resource entry; the state sits in bits 28-30 of its control word.  src: reasoned
    struct EntryBase
    {
        char pad_00[0xc];
        volatile unsigned int uiCtrl;   // 0x0c (atomic state word, updated via interlocked ops)

        bool IsLoaded() const
        {
            unsigned int uiState = uiCtrl & 0x70000000;
            return uiState == 0x30000000 || uiState == 0x40000000;
        }
    };

    struct RHandle
    {
        EntryBase* pEntry;
        bool IsLoaded() const { return pEntry && pEntry->IsLoaded(); }
    };
}

namespace BSDeferredDecal
{
    class BSDFDecal : public NiRefObject
    {
    public:
        BSResource::RHandle hTextureHandles[10];   // 0x10
        char pad_060[0x64];
        unsigned short uiStencilRef;               // 0xc4
        unsigned char ucSubTex;                    // 0xc6
        unsigned char maxParralaxOcclusionSteps;   // 0xc7
        bool bMultiplicative;                      // 0xc8
        bool bUseGBufferNormals;                   // 0xc9
        bool bIsFirstInstance;                     // 0xca

        bool UseNormalTexture() const { return hTextureHandles[4].IsLoaded() || !bUseGBufferNormals; }
    };
}

class BSGeometry : public NiRefObject
{
public:
    unsigned __int64 GetVertexDesc() const;

    char pad_010[0x138];
    BSGraphics::TriShape* GetRendererData() const { return static_cast<BSGraphics::TriShape*>(pRendererData); }
    void* pRendererData;           // 0x148
    unsigned __int64 uiVertexDesc; // 0x150
    unsigned char ucType;          // 0x158
    bool Registered;               // 0x159
};

class BSTriShape : public BSGeometry
{
public:
    unsigned int GetTriangleCount() const { return TriangleCount; }
    unsigned int TriangleCount;    // 0x160
    unsigned short VertexCount;    // 0x164
};

class BSShaderUtil
{
public:
    static BSGeometry* GenerateBox(float afX, float afY, float afZ, NiColorA akColor, bool abWireframe);
};



class BSShaderManager
{
public:
    static BSShader* GetShader(int aeShaderType);
};

class ImageSpaceManager
{
public:
    static void Copy(int aiSource, int aiDest);
};

class BSDecalStructuredBufferManager
{
public:
    struct DecalBuffersDesc
    {
        unsigned int InputBufferElementSize;
        unsigned int OutputBufferElementSize;
        unsigned int ElementCount;
        const void* pInputData;
    };

    void AcquireBuffers(const DecalBuffersDesc& arDesc, BSGraphics::StructuredBuffer** appInput, BSGraphics::StructuredBuffer** appOutput);
    void ReleaseBuffers();
};


namespace DrawWorld
{
    struct ComputeShaderDecalsInput
    {
        void Set(const BSDeferredDecal::BSDFDecal* __restrict apDecal, bool abUseDecalNormals);

        char data[0xa0];
    };

    // The compute shader's constant buffer.  src: reasoned
    struct ComputeShaderDecalsConstants
    {
        float fViewMat[16];
        float fPosAdjust[4];
        unsigned int uiDecalCount;
    };

    void RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& arVisibleDecals, unsigned int auiInstanceGroupCount, bool aFromCreationKit);
}

extern NiPointer<BSTriShape> DrawWorld_spUnitBox;                    // DrawWorld::spUnitBox  src: PDB 1.10.155
extern const NiColorA NiColorA_WHITE;                           // NiColorA::WHITE  src: PDB 1.10.155
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;          // BSGraphics::gRenderTargetManager  src: PDB 1.10.155
extern BSGraphics::Renderer BSGraphics_gRenderer;                     // BSGraphics::gRenderer  src: PDB 1.10.155
extern BSGraphics::State BSGraphics_gState;                        // BSGraphics::gState  src: reasoned
inline BSGraphics::RenderTargetManager& BSGraphics::RenderTargetManager::QInstance() { return BSGraphics_gRenderTargetManager; }
inline BSGraphics::Renderer& BSGraphics::Renderer::QInstance() { return BSGraphics_gRenderer; }
inline BSGraphics::State& BSGraphics::State::QInstance() { return BSGraphics_gState; }
extern BSDecalStructuredBufferManager DrawWorld_decalBufferManager;           // DrawWorld::decalBufferManager  src: PDB 1.10.155
extern BSComputeShader* BSDFDecals_Compute_pDFDecalCS;                         // BSDFDecals_Compute::pDFDecalCS  src: PDB 1.10.155
extern NiCamera* DrawWorld_pCamera;                                // the world camera  src: reasoned
extern float DrawWorld_fFullNear;                                    // decal pass minimum depth  src: reasoned
extern float DrawWorld_fFullFar;                                    // decal pass maximum depth  src: reasoned

// src: PC_PDB_2019 0x142851bd0
void DrawWorld::RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& arVisibleDecals, unsigned int auiInstanceGroupCount, bool aFromCreationKit)
{
    unsigned int uiDecalCount = arVisibleDecals.QSize();
    if (uiDecalCount == 0)
        return;

    if (!DrawWorld_spUnitBox)
    {
        DrawWorld_spUnitBox = static_cast<BSTriShape*>(BSShaderUtil::GenerateBox(1.0f, 1.0f, 1.0f, NiColorA_WHITE, false));
    }

    BSGraphics::RenderTargetManager::QInstance().AcquireRenderTarget(28);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(1, -1, BSGraphics::SRTM_NO_CLEAR);
    ImageSpaceManager::Copy(27, 28);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(1, 27, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentViewportDefault();
    BSGraphics::Renderer::QInstance().SetShaders(nullptr, nullptr, nullptr, nullptr);

    MemoryManager::AutoScrapBuffer csInputBuffer(sizeof(ComputeShaderDecalsInput) * uiDecalCount, 16);
    ComputeShaderDecalsInput* pInput = static_cast<ComputeShaderDecalsInput*>(csInputBuffer.pPtr);
    for (unsigned int i = 0; i < uiDecalCount; ++i)
        pInput[i].Set(arVisibleDecals[i], !aFromCreationKit);

    BSDecalStructuredBufferManager::DecalBuffersDesc desc;
    desc.InputBufferElementSize = sizeof(ComputeShaderDecalsInput);
    desc.OutputBufferElementSize = 224;
    desc.ElementCount = uiDecalCount;
    desc.pInputData = csInputBuffer.pPtr;
    BSGraphics::StructuredBuffer* pDecalCSInput = nullptr;
    BSGraphics::StructuredBuffer* pDecalCSOutput = nullptr;
    DrawWorld_decalBufferManager.AcquireBuffers(desc, &pDecalCSInput, &pDecalCSOutput);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferSR(0, pDecalCSInput);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferUAV(0, pDecalCSOutput);

    ComputeShaderDecalsConstants constantBuffer;
    DirectX::XMMATRIX rviewMat = BSGraphics::RendererShadowState::QInstance().CameraData.kViewMat;
    memcpy_s(constantBuffer.fViewMat, sizeof(constantBuffer.fViewMat), &rviewMat, sizeof(rviewMat));
    memcpy_s(constantBuffer.fPosAdjust, sizeof(constantBuffer) - offsetof(ComputeShaderDecalsConstants, fPosAdjust),
             &BSGraphics::RendererShadowState::QInstance().PosAdjust, sizeof(NiPoint3A));
    constantBuffer.uiDecalCount = uiDecalCount;
    BSGraphics::Renderer::QInstance().SetComputeConstants(reinterpret_cast<unsigned char*>(&constantBuffer), sizeof(constantBuffer));
    BSDFDecals_Compute_pDFDecalCS->Run(0, (uiDecalCount + 63) >> 6, 1, 1);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferUAV(0, nullptr);
    BSGraphics::Renderer::QInstance().CSSetStructuredBufferSR(0, nullptr);
    BSGraphics::Renderer::QInstance().ClearComputeShader();

    BSScrapArray<unsigned int> rInstancesPerGroup(auiInstanceGroupCount);
    unsigned int uiInstanceCount = 0;
    for (unsigned int i = 0; i < uiDecalCount; ++i)
    {
        ++uiInstanceCount;
        if (i + 1 >= uiDecalCount)
        {
            rInstancesPerGroup.Add(uiInstanceCount);
        }
        else if (arVisibleDecals[i + 1]->bIsFirstInstance)
        {
            rInstancesPerGroup.Add(uiInstanceCount);
            uiInstanceCount = 0;
        }
        arVisibleDecals[i]->bIsFirstInstance = false;
    }

    NiPoint2 previousDepthRange = BSGraphics::RendererShadowState::QInstance().CameraData.kViewDepthRange;
    BSGraphics::State::QInstance().SetCameraViewPort(DrawWorld_pCamera->GetViewPort(), DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(0, 26, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(1, 27, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(2, 29, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentRenderTarget(3, 30, BSGraphics::SRTM_NO_CLEAR);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentDepthStencilTarget(1, BSGraphics::SRTM_NO_CLEAR, 0, false);
    BSGraphics::RenderTargetManager::QInstance().SetCurrentViewportDefault();

    BSTriShape* pUnitBox = DrawWorld_spUnitBox;
    BSDFCompositeShader* pShader = static_cast<BSDFCompositeShader*>(BSShaderManager::GetShader(6));
    BSGraphics::Renderer::QInstance().VSSetStructuredBufferSR(8, pDecalCSOutput);
    BSGraphics::Renderer::QInstance().PSSetStructuredBufferSR(8, pDecalCSOutput);
    BSGraphics::RenderTargetManager::QInstance().SetTextureRenderTarget(1, 28, false);

    BSGraphics::RendererShadowState& rState = BSGraphics::RendererShadowState::QInstance();
    rState.SetPSTextureAddressMode(1, 0);
    rState.SetPSTextureFilterMode(1, 0);
    BSGraphics::RendererShadowState::QInstance().SetDepthStencilDepthMode(1);
    unsigned int uiFirstDecal = 0;
    pShader->uiCurrentTechniqueID = 0;

    for (unsigned int uiGroup = 0; uiGroup < auiInstanceGroupCount; ++uiGroup)
    {
        BSDeferredDecal::BSDFDecal* pDecal = arVisibleDecals[uiFirstDecal];
        bool bUseNormalTexture = pDecal->UseNormalTexture();
        BSGraphics::Context* pContext = BSGraphics_pCurContext;
        unsigned int uiStencilRef = pDecal->uiStencilRef;
        BSGraphics::RendererShadowState* pDecalState = pContext ? &pContext->ShadowState : &BSGraphics_pDefaultContext->ShadowState;
        pDecalState->SetDepthStencilStencilMode(21, uiStencilRef);
        pShader->SetupDecalGeometry(pDecal, uiFirstDecal, bUseNormalTexture);
        unsigned int uiInstances = rInstancesPerGroup[uiGroup];
        BSGraphics::Renderer::QInstance().DrawInstancedTriShape(pUnitBox->GetRendererData(), 0, pUnitBox->GetTriangleCount(), uiInstances, pUnitBox->GetVertexDesc(), nullptr);
        uiFirstDecal += uiInstances;
    }

    BSGraphics::Renderer::QInstance().VSSetStructuredBufferSR(8, nullptr);
    BSGraphics::Renderer::QInstance().PSSetStructuredBufferSR(8, nullptr);
    BSGraphics::RendererShadowState::QInstance().SetPSTexture(1, nullptr);
    DrawWorld_decalBufferManager.ReleaseBuffers();
    BSGraphics::RenderTargetManager::QInstance().ReleaseRenderTarget(28);
    BSGraphics::RendererShadowState::QInstance().SetPSTexture(7, nullptr);
    BSGraphics::RendererShadowState::QInstance().SetRasterStateCullMode(1);
    BSGraphics::RendererShadowState::QInstance().SetAlphaBlendWriteMode(1);
    BSGraphics::RendererShadowState::QInstance().SetAlphaBlendMode(0);
    BSGraphics::RendererShadowState::QInstance().SetDepthStencilDepthMode(3);
    BSGraphics::RendererShadowState::QInstance().SetDepthStencilStencilMode(0, 255);
    BSGraphics::State::QInstance().SetCameraViewPort(DrawWorld_pCamera->GetViewPort(), previousDepthRange.x, previousDepthRange.y);
}
}   // namespace ns_DrawWorld_RenderDeferredDecals
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142852590  bsshader/DrawWorld.cpp:2425
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_DrawWorld_DeferredDecals {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (NiPlane: normal and constant)
class NiPlane
{
public:
    NiPlane(const NiPoint3& kNormal, const NiPoint3& kPoint);

    NiPoint3 m_kNormal;
    float m_fConstant;
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    explicit BSTArray(unsigned int uiCount)
    {
        BSTArrayAllocatorFunctor<Allocator> kAllocator(this);
        InitialReserve(kAllocator, static_cast<unsigned short>(uiCount), sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data)
        {
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(unsigned int uiCount) : BSTArray<T, BSScrapArrayAllocator>(uiCount) {}
};

// The engine's spin for a non-reentrant lock: yield 10000 times, then sleep.
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock>
{
    static void Lock(BSNonReentrantSpinLock& arLock)
    {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&arLock.uiLock), 1, 0) != 0)
        {
            if (uiSpins < 10000)
            {
                ++uiSpins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

namespace BSDeferredDecal
{
    class BSDFDecal;
}

// The deferred decal manager: the decals visible this frame and their lock.  src: reasoned
class DeferredDecalManager
{
public:
    char pad000[0x1d8];
    BSTArray<BSDeferredDecal::BSDFDecal*, BSTArrayHeapAllocator> kVisibleDecals;   // 0x1d8
    BSNonReentrantSpinLock kVisibleDecalsLock;                                      // 0x1f0
};

// The shader state's view: camera direction, position and near distance.  src: reasoned
class DecalView
{
public:
    char pad000[0x70];
    NiPoint3 kViewDir;          // 0x70
    char pad07c[0x24];
    NiPoint3 kViewPosition;     // 0xa0
    char pad0ac[0xc4];
    float fNearDistance;        // 0x170
};

// The decal test lambda: its captures, in order.
struct lambda_013b46da927b473b7e31c8b1de839da0
{
    const NiPlane& nearClipPlane;
    BSScrapArray<BSDeferredDecal::BSDFDecal*>& rVisibleDecals;
    unsigned int& uiInstanceGroupCount;
};
int DrawWorld_lambda_013b46da_operator_call(const lambda_013b46da927b473b7e31c8b1de839da0* pClosure, BSDeferredDecal::BSDFDecal* pDecal);

extern DeferredDecalManager* DrawWorld_pShadowSceneNode;
extern DecalView* DrawWorld_pCamera;

namespace DrawWorld
{
    void DeferredDecals();
    void RenderDeferredDecals(BSScrapArray<BSDeferredDecal::BSDFDecal*>& rVisibleDecals, unsigned int uiInstanceGroupCount, bool bImmediate);
}

// src: PC_PDB_2019 0x142852590
void DrawWorld::DeferredDecals()
{
    BSScrapArray<BSDeferredDecal::BSDFDecal*> rVisibleDecals(DrawWorld_pShadowSceneNode->kVisibleDecals.size);
    unsigned int uiInstanceGroupCount = 0;

    const DecalView* pView = DrawWorld_pCamera;
    NiPoint3 kPos = pView->kViewPosition;
    NiPoint3 kDVector = pView->kViewDir;
    NiPoint3 kPoint = kDVector;
    kPoint *= pView->fNearDistance;
    kPoint += kPos;
    NiPlane nearClipPlane(kDVector, kPoint);

    lambda_013b46da927b473b7e31c8b1de839da0 processDecal = {nearClipPlane, rVisibleDecals, uiInstanceGroupCount};
    DeferredDecalManager* pManager = DrawWorld_pShadowSceneNode;
    {
        BSAutoLock<BSNonReentrantSpinLock> kLocker(pManager->kVisibleDecalsLock);
        BSTArrayIterator<BSDeferredDecal::BSDFDecal*> kIter(0);
        kIter = pManager->kVisibleDecals.begin();
        for (BSTArrayIterator<BSDeferredDecal::BSDFDecal*> kEnd = pManager->kVisibleDecals.end(); kIter != kEnd; ++kIter)
        {
            if (DrawWorld_lambda_013b46da_operator_call(&processDecal, *kIter) != 1)
                break;
        }
    }
    RenderDeferredDecals(rVisibleDecals, uiInstanceGroupCount, false);
}
}   // namespace ns_DrawWorld_DeferredDecals
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x142857110  bsshader/DrawWorld.cpp:4359
namespace ns_DrawWorld_Imagespace {
enum MEM_CONTEXT { kImageSpaceMemoryContext = 0x1f };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };

class RenderTargetManager
{
public:
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetUseDynamicResolutionViewportAsDefaultViewport(bool enabled);
};
}


class NiCamera
{
public:
    const NiRect<float>& GetViewPort() const { return m_kPort; }
    void SetViewPort(const NiRect<float>& port) { m_kPort = port; }

private:
    unsigned char stateBeforeViewPort[0x184];
    NiRect<float> m_kPort;
};

class BSShaderAccumulator : public NiAlphaAccumulator {};

class BSCullingProcess
{
public:
    enum CullMode { kNormal, kAllPass };

    void SetCamera(const NiCamera* camera) { m_pkCamera = camera; }
    void SetCullMode(CullMode mode) { m_cullMode = mode; }
    void SetAccumulator(NiAccumulator* accumulator);

private:
    unsigned char stateBeforeCamera[0x18];
    const NiCamera* m_pkCamera;
    unsigned char stateBeforeCullMode[0x138];
    CullMode m_cullMode;
};

class ImageSpaceManager
{
public:
    void RenderEffectRange(int first, int last, int sourceTarget, int destinationTarget);
    static void Gamma(int sourceTarget, int destinationTarget, bool useDynamicResolution);
};

class BSBloodSplatterShader
{
public:
    static void ComputeScreenSpaceLightLoc(NiCamera* camera);
};

class BSShaderUtil
{
public:
    static void AccumulateScene(NiCamera*, NiAVObject*, BSCullingProcess&, bool);
    static void RenderScene(NiCamera*, BSShaderAccumulator*, bool);
};

extern "C" {
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool ImageSpaceManager_bEOFEnabled;
extern NiCamera* DrawWorld_pCamera;
extern const NiCamera* BSShaderManager_spCamera;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern void (*DrawWorld_CompanionLocalMapRenderFn)();
extern void (*DrawWorld_Interface3DRenderFn)(int);
extern int DrawWorld_iDestination;
extern void (*DrawWorld_Interface3DPostAARenderFn)(int);
extern bool DrawWorld_bScreenSplatter;
extern BSCullingProcess* DrawWorld_pCullingProcess;
extern NiCamera* DrawWorld_pScreenSplatterCamera;
extern NiAVObject* DrawWorld_pScreenSplatterRoot;
extern BSShaderAccumulator* DrawWorld_spScreenSplatterAccum;
}

namespace DrawWorld {
// src: PC_PDB_2019 0x142857110
void Imagespace()
{
    AutoMemContext memoryContext(kImageSpaceMemoryContext);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::kRestoreTarget, 0, false);
    BSShaderManager_spCamera = DrawWorld_pCamera;
    const NiRect<float> viewport = DrawWorld_pCamera->GetViewPort();

    if (ImageSpaceManager_bEOFEnabled) {
        ImageSpaceManager_pInstance->RenderEffectRange(0, 13, 1, 1);
        DrawWorld_CompanionLocalMapRenderFn();
        DrawWorld_Interface3DRenderFn(1);
        ImageSpaceManager_pInstance->RenderEffectRange(15, 21, 1, DrawWorld_iDestination);
        BSGraphics_gRenderTargetManager.SetUseDynamicResolutionViewportAsDefaultViewport(false);
        DrawWorld_Interface3DPostAARenderFn(DrawWorld_iDestination);
    } else {
        DrawWorld_Interface3DRenderFn(1);
        ImageSpaceManager::Gamma(1, DrawWorld_iDestination, false);
    }
    DrawWorld_pCamera->SetViewPort(viewport);

    if (DrawWorld_bScreenSplatter) {
        BSCullingProcess* culling = DrawWorld_pCullingProcess;
        culling->SetCullMode(BSCullingProcess::kAllPass);
        BSBloodSplatterShader::ComputeScreenSpaceLightLoc(DrawWorld_pCamera);
        culling->SetCamera(DrawWorld_pScreenSplatterCamera);
        culling->SetAccumulator(DrawWorld_spScreenSplatterAccum);
        BSShaderUtil::AccumulateScene(DrawWorld_pScreenSplatterCamera, DrawWorld_pScreenSplatterRoot, *culling, false);
        BSShaderUtil::RenderScene(DrawWorld_pScreenSplatterCamera, DrawWorld_spScreenSplatterAccum, false);
        culling->SetAccumulator(nullptr);
        culling->SetCullMode(BSCullingProcess::kNormal);
    }
}
}
}   // namespace ns_DrawWorld_Imagespace

// @f4 0x142858f20
namespace ns_BSCullingGroup_scalar_deleting_dtor {
// src: PC_PDB_2019 0x142858f20
// BSShader/DrawWorld.cpp: BSCullingGroup::`scalar deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class BSCuller;
class BSCompoundFrustum;
class NiCamera;

namespace CullingJob
{
struct SubGroup;
}

namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x, y, z, w;
};
}

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    ~BSTObjectArena();

    void* pHead;
    void* pTail;
    void* pFree;
    unsigned int uiSize;
    unsigned int uiCapacity;
    void* pPages;
    void* pAllocator;
    unsigned int uiPageCount;
};

class BSCullingGroup
{
public:
    struct CullerArenaAlloc;

    ~BSCullingGroup() { Cleanup(true, true); }

    void Cleanup(bool bClearArenas, bool bReleaseCullers);

    DirectX::XMFLOAT4A pCullingPlanes[6];
    BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
    BSCuller* pCurN;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
    BSCuller* pCurP1;
    BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
    BSCuller* pCurP2;
    BSCompoundFrustum* pCompoundFrustum;
    const NiCamera* pCamera;
    bool bUseExistingVis;
    bool bCallFadeNodeOnVisible;
    bool bIgnorePrecull;
};

void* BSCullingGroup_scalar_deleting_dtor(BSCullingGroup* pGroup, unsigned int uiFlags)
{
    pGroup->~BSCullingGroup();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pGroup, true);
    return pGroup;
}
}   // namespace ns_BSCullingGroup_scalar_deleting_dtor

// @f4 0x142b4c020  bsshader/DrawWorld.cpp:179
namespace ns_init_bComputeShaderDeferredTiledLighting {
// src: PC_PDB_2019 0x142b4c020: bComputeShaderDeferredTiledLighting. One definition, two functions: its dynamic initializer 0x142b4c020 and its atexit
// destructor 0x142c09640.
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
}   // namespace ns_init_bComputeShaderDeferredTiledLighting

// @f4 0x142b4c080  bsshader/DrawWorld.cpp:171
namespace ns_init_bForceIgnoreSmoothness {
// src: PC_PDB_2019 0x142b4c080: bForceIgnoreSmoothness. One definition, two functions: its dynamic initializer 0x142b4c080 and its atexit
// destructor 0x142c09680.
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
}   // namespace ns_init_bForceIgnoreSmoothness

// @f4 0x142b4c0e0  bsshader/DrawWorld.cpp:185
namespace ns_init_bNVGodrays_ForceCasters {
// src: PC_PDB_2019 0x142b4c0e0: bNVGodrays_ForceCasters. One definition, two functions: its dynamic initializer 0x142b4c0e0 and its atexit
// destructor 0x142c096c0.
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);
}   // namespace ns_init_bNVGodrays_ForceCasters

// @f4 0x142b4c140  bsshader/DrawWorld.cpp:169
// src: PC_PDB_2019 0x142b4c140: bSinglePassDirShadow. One definition, two functions: its dynamic initializer 0x142b4c140 and its atexit
// destructor 0x142c09700.
SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);

// @f4 0x142b4c1a0  bsshader/DrawWorld.cpp:205
namespace ns_init_bUseAutoDynamicResolution {
// src: PC_PDB_2019 0x142b4c1a0: bUseAutoDynamicResolution. One definition, two functions: its dynamic initializer 0x142b4c1a0 and its atexit
// destructor 0x142c09740.
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
}   // namespace ns_init_bUseAutoDynamicResolution

// @f4 0x142b4c200  bsshader/DrawWorld.cpp:181
namespace ns_init_bZPrePass {
// src: PC_PDB_2019 0x142b4c200: bZPrePass. One definition, two functions: its dynamic initializer 0x142b4c200 and its atexit
// destructor 0x142c09780.
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
}   // namespace ns_init_bZPrePass

// @f4 0x142b4c2f0  bsshader/DrawWorld.cpp:172
namespace ns_init_iMaxFocusShadows {
// src: PC_PDB_2019 0x142b4c2f0: iMaxFocusShadows. One definition, two functions: its dynamic initializer 0x142b4c2f0 and its atexit
// destructor 0x142c09810.
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
}   // namespace ns_init_iMaxFocusShadows

// @f4 0x142b4c350  bsshader/DrawWorld.cpp:173
// src: PC_PDB_2019 0x142b4c350: iMaxFocusShadowsDialogue. One definition, two functions: its dynamic initializer 0x142b4c350 and its atexit
// destructor 0x142c09850.
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);

// @f4 0x142b4c3b0  bsshader/DrawWorld.cpp:180
namespace ns_init_iTiledLightingMinLights {
// src: PC_PDB_2019 0x142b4c3b0: iTiledLightingMinLights. One definition, two functions: its dynamic initializer 0x142b4c3b0 and its atexit
// destructor 0x142c09890.
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
}   // namespace ns_init_iTiledLightingMinLights

// @f4 0x142c09640
namespace ns_atexit_bComputeShaderDeferredTiledLighting {
// src: PC_PDB_2019 0x142b4c020: bComputeShaderDeferredTiledLighting. One definition, two functions: its dynamic initializer 0x142b4c020 and its atexit
// destructor 0x142c09640.
SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting("bComputeShaderDeferredTiledLighting:Display", true);
}   // namespace ns_atexit_bComputeShaderDeferredTiledLighting

// @f4 0x142c09680
namespace ns_atexit_bForceIgnoreSmoothness {
// src: PC_PDB_2019 0x142b4c080: bForceIgnoreSmoothness. One definition, two functions: its dynamic initializer 0x142b4c080 and its atexit
// destructor 0x142c09680.
SettingT<INIPrefSettingCollection> bForceIgnoreSmoothness("bForceIgnoreSmoothness:Display", false);
}   // namespace ns_atexit_bForceIgnoreSmoothness

// @f4 0x142c096c0
// src: PC_PDB_2019 0x142b4c0e0: bNVGodrays_ForceCasters. One definition, two functions: its dynamic initializer 0x142b4c0e0 and its atexit
// destructor 0x142c096c0.
SettingT<INIPrefSettingCollection> bNVGodrays_ForceCasters("bVolumetricLightingForceCasters:Display", false);

// @f4 0x142c09700
namespace ns_atexit_bSinglePassDirShadow {
// src: PC_PDB_2019 0x142b4c140: bSinglePassDirShadow. One definition, two functions: its dynamic initializer 0x142b4c140 and its atexit
// destructor 0x142c09700.
SettingT<INIPrefSettingCollection> bSinglePassDirShadow("bSinglePassDirShadow:Display", true);
}   // namespace ns_atexit_bSinglePassDirShadow

// @f4 0x142c09740
namespace ns_atexit_bUseAutoDynamicResolution {
// src: PC_PDB_2019 0x142b4c1a0: bUseAutoDynamicResolution. One definition, two functions: its dynamic initializer 0x142b4c1a0 and its atexit
// destructor 0x142c09740.
SettingT<INISettingCollection> bUseAutoDynamicResolution("bUseAutoDynamicResolution:Display", false);
}   // namespace ns_atexit_bUseAutoDynamicResolution

// @f4 0x142c09780
namespace ns_atexit_bZPrePass {
// src: PC_PDB_2019 0x142b4c200: bZPrePass. One definition, two functions: its dynamic initializer 0x142b4c200 and its atexit
// destructor 0x142c09780.
SettingT<INISettingCollection> bZPrePass("bZPrePass:Display", true);
}   // namespace ns_atexit_bZPrePass

// @f4 0x142c097d0
// src: PC_PDB_2019 0x142b4c280: fBlendSplitDirShadow. One definition, two functions: its dynamic initializer 0x142b4c280 and its atexit
// destructor 0x142c097d0.
SettingT<INIPrefSettingCollection> fBlendSplitDirShadow("fBlendSplitDirShadow:Display", 100.0f);

// @f4 0x142c09810
namespace ns_atexit_iMaxFocusShadows {
// src: PC_PDB_2019 0x142b4c2f0: iMaxFocusShadows. One definition, two functions: its dynamic initializer 0x142b4c2f0 and its atexit
// destructor 0x142c09810.
SettingT<INIPrefSettingCollection> iMaxFocusShadows("iMaxFocusShadows:Display", 1);
}   // namespace ns_atexit_iMaxFocusShadows

// @f4 0x142c09850
namespace ns_atexit_iMaxFocusShadowsDialogue {
// src: PC_PDB_2019 0x142b4c350: iMaxFocusShadowsDialogue. One definition, two functions: its dynamic initializer 0x142b4c350 and its atexit
// destructor 0x142c09850.
SettingT<INIPrefSettingCollection> iMaxFocusShadowsDialogue("iMaxFocusShadowsDialogue:Display", 4);
}   // namespace ns_atexit_iMaxFocusShadowsDialogue

// @f4 0x142c09890
namespace ns_atexit_iTiledLightingMinLights {
// src: PC_PDB_2019 0x142b4c3b0: iTiledLightingMinLights. One definition, two functions: its dynamic initializer 0x142b4c3b0 and its atexit
// destructor 0x142c09890.
SettingT<INIPrefSettingCollection> iTiledLightingMinLights("iTiledLightingMinLights:Display", 40);
}   // namespace ns_atexit_iTiledLightingMinLights
