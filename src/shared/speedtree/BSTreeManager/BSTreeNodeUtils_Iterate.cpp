// Source: disassembly of 0x140697830 and 0x140698010 + PC_PDB_2019 function facts (names, parameters, locals) and PC_PDB_2019
// class layouts of UpdateSkinnedTreeAnimationsFunctor, BSTreeManager, BSTreeNode, BSLeafAnimNode, BSFadeNode, NiNode,
// NiAVObject, NiObjectNET, NiTransform, NiMatrix3, NiPoint4, NiBound, NiTArray, NiUpdateData, BSShaderPropertyLightData,
// TESObjectTREE, TESBoundObject, BGSModelMaterialSwap, TESModel, TESFullName, TESProduceForm, BaseTreeData, OBJ_TREE;
// shared TESObjectREFR.h, NiRefObject.h, NiPoint3.h, BSFixedString.h, BSTArray.h, BSTArray_inst.h, BSSpinLock.h.
#include "f4_common.h"
#include "NiBound.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BGSLocalizedString.h"

class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;
class NiCamera;
class BSLight;
class BGSMaterialSwap;
class BGSSoundDescriptorForm;
class BGSTransform;
namespace BSResource { struct ID; }
namespace BSStringPool { class Entry; }
namespace BGSMod { namespace Template { class Item; } }
template<class T> class NiTNewInterface;

// src: PC_PDB_2019 BSPrecisionTimer::GetTimer (map 0x141b158f0)
class BSPrecisionTimer
{
public:
    static __int64 GetTimer();
};

extern "C" __int64 BSTreeNodeUtils_kTreeAnimationTimer;   // src: reasoned (start time of this frame's tree update)
extern "C" __int64 BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime;   // src: reasoned (time budget of the tree update)

// src: PC_PDB_2019 NiPointer<NiTimeController>
template<class T> class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 NiObject
// src: PC_PDB_2019 NiObjectNET
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PC_PDB_2019 NiPoint4
class NiPoint4
{
public:
    float m_pt[4];
};

// src: PC_PDB_2019 NiMatrix3
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 NiTransform
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


// src: PC_PDB_2019 NiTFlags<unsigned __int64,NiAVObject>
template<class T, class C> class NiTFlags
{
public:
    T Flags;
};

// src: PC_PDB_2019 NiUpdateData
class NiUpdateData
{
public:
    NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}   // src: reasoned (all members zeroed, disasm 0x140698010)
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

// src: PC_PDB_2019 NiAVObject
class NiAVObject : public NiObjectNET
{
public:
    void UpdateSelected(NiUpdateData& arData);   // src: PC_PDB_2019 (map 0x141ba3c40)
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    unsigned __int64 uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

// src: PC_PDB_2019 NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >
template<class T, class A> class NiTArray
{
public:
    virtual ~NiTArray();   // src: reasoned (the class layout has a vftable pointer at +0x0)
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PC_PDB_2019 NiTObjectArray<NiPointer<NiAVObject> >
template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};


// src: PC_PDB_2019 NiNode
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    BSTAtomicValue<unsigned int> DirtyState;
    float fMeshLODFadeAmount;
};

// src: PC_PDB_2019 BSShaderPropertyLightData
struct BSShaderPropertyLightData
{
    unsigned int uiLightListFence;
    unsigned int uiShadowAccumFlags;
    unsigned int uiLightListChanged;
    BSTArray<BSLight*, BSTArrayHeapAllocator> lLightList;
};

// src: PC_PDB_2019 BSFadeNode
class BSFadeNode : public NiNode
{
public:
    struct FlattenedGeometryData;   // src: PC_PDB_2019 BSFadeNode::FlattenedGeometryData
    BSShaderPropertyLightData kLightData;
    BSTArray<FlattenedGeometryData, BSTArrayHeapAllocator> kGeomArray;
    BSTArray<NiBound, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> MergedGeomBounds;
    float fNearDistSqr;
    float fFarDistSqr;
    float fCurrentFade;
    float fCurrentDecalFade;
    float fBoundRadius;
    float fTimeSinceUpdate;
    int iFrameCounter;
    float fPreviousMaxA;
    float fCurrentShaderLODLevel;
    float fPreviousShaderLODLevel;
};

// src: PC_PDB_2019 BSLeafAnimNode
class BSLeafAnimNode : public BSFadeNode
{
public:
    float fSqrDistanceToCamera;
    float fLeafAmplitudeRefr;
    float fLeafFrequency;
    float fRunningTime;
    float fPreviousTimer;
};

// src: PC_PDB_2019 BSTreeNode
class BSTreeNode : public BSLeafAnimNode
{
public:
    float fDistanceBetweenLODTrees;
    unsigned int uiBranchAnimationRangeStart;
    unsigned int uiNumBranchesToAnimate;
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> kTrunkBones;
    BSTArray<NiAVObject*, BSTArrayHeapAllocator> kBranchBones;
};

// src: PC_PDB_2019 OBJ_TREE
struct OBJ_TREE
{
    float fTrunkFlexibility;
    float fBranchFlexibility;
    float fTrunkAmplitude;
    float fFrontAmplitude;
    float fBackAmplitude;
    float fSideAmplitude;
    float fFrontFrequency;
    float fBackFrequency;
    float fSideFrequency;
    float fLeafFlexibility;
    float fLeafAmplitude;
    float fLeafFrequency;
};

// src: PC_PDB_2019 BoneData
struct BoneData
{
    NiMatrix3 kLocalBoneRotation;
    NiPoint3 kWorldBoneDir;
    unsigned int uiParentWorldBoneRotationIndex;
};


// src: PC_PDB_2019 BaseTreeData
class BaseTreeData : public BSIntrusiveRefCounted
{
public:
    BSTArray<BoneData, BSTArrayHeapAllocator> kBranchBoneData;
    BSTArray<NiMatrix3, BSTArrayHeapAllocator> kParentWorldBoneRotations;
};

// src: PC_PDB_2019 NiNPShortPoint3
struct NiNPShortPoint3
{
    short x;
    short y;
    short z;
};

// src: PC_PDB_2019 BGSMod::Template::Items
namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    BSTArray<Item*, BSTArrayHeapAllocator> ItemA;
};
} }

// src: PC_PDB_2019 BGSPreviewTransform
class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;
};

// src: PC_PDB_2019 BGSSoundTagComponent
class BGSSoundTagComponent : public BaseFormComponent
{
};

// src: PC_PDB_2019 TESObject
class TESObject : public TESForm
{
};

// src: PC_PDB_2019 TESBoundObject
class TESBoundObject : public TESObject
{
public:
    // src: PC_PDB_2019 TESBoundObject::BOUND_DATA
    struct BOUND_DATA
    {
        NiNPShortPoint3 BoundMin;
        NiNPShortPoint3 BoundMax;
    };
    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

// src: PC_PDB_2019 TESModel
class TESModel : public BaseFormComponent
{
public:
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

// src: PC_PDB_2019 BGSModelMaterialSwap
class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

// src: PC_PDB_2019 BSFixedStringCS
class BSFixedStringCS
{
public:
    BSStringPool::Entry* pData;
};


// src: PC_PDB_2019 TESFullName
class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString strFullName;
};

// src: PC_PDB_2019 TESProduceForm
class TESProduceForm : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pHarvestSound;
    TESBoundObject* pProduceItem;
    unsigned char iProduceChance[4];
};

// src: PC_PDB_2019 TESObjectTREE
class TESObjectTREE : public TESBoundObject, public BGSModelMaterialSwap, public TESFullName, public TESProduceForm
{
public:
    OBJ_TREE Data;
    BaseTreeData* pBaseData;
};

void UpdateBranchAnimations_Impl(BSTreeNode* apTreeNode, const OBJ_TREE& arData, const BoneData* apBones, const NiMatrix3* apParentRots, float afWindStrength);   // src: PC_PDB_2019 0x1406968e0

// src: PC_PDB_2019 BSTSDMTraits / BSTSingletonSDMOpStaticBuffer / BSTSingletonSDMBase / BSTSingletonSDM (empty bases)
template<class T, class B> struct BSTSDMTraits
{
};
template<class T> struct BSTSingletonSDMOpStaticBuffer
{
};
template<class Traits> struct BSTSingletonSDMBase;
template<class T, class B> struct BSTSingletonSDMBase<BSTSDMTraits<T, B> > : public BSTSDMTraits<T, B>, public B
{
};
template<class T, template<class> class B> struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, B<T> > >
{
};


// src: PC_PDB_2019 BSTreeManager
class BSTreeManager : public BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    class IQueryCullingCamera;   // src: PC_PDB_2019 BSTreeManager::IQueryCullingCamera
    bool bTreesEnabled;
    bool bTreeAnimationsEnabled;
    bool m_bForceFullDetail;
    IQueryCullingCamera* pICamera;
    BSSpinLock kSkinnedLock;
    BSSpinLock kTreeLock;
    BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator> kSkinnedTreeList;
    BSTArray<BSTreeNode*, BSTArrayHeapAllocator> kSortedVisibleTreeA;
    BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator> kTreeList;
    unsigned int uiNumSkinnedTreesUpdated;
    unsigned int uiNumTreesUpdated;
    NiPoint2 kWindDir;
    float fWindStrength;
    float fLastUpdateTime;
    float fLodDistSqr;
};

// src: reasoned (the reference's base object, read through an inline accessor); Q14: the accessor call keeps the game's re-test of a null base
inline TESBoundObject* GetObjectReference(const TESObjectREFR* apRef) { return apRef->data.pObjectReference; }

// src: PC_PDB_2019 UpdateSkinnedTreeAnimationsFunctor
struct UpdateSkinnedTreeAnimationsFunctor
{
    // @f4-second-body 0x140698010
    void operator()(BSTreeNode* apTreeNode)   // src: PC_PDB_2019 0x140698010
    {
        if (apTreeNode)
        {
            TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(apTreeNode->uiUserData);   // src: reasoned (the node's user data is its reference)
            TESObjectTREE* pTree = pRef ? static_cast<TESObjectTREE*>(GetObjectReference(pRef)) : 0;   // src: reasoned (the reference's base tree)
            if (pTree && pTree->pBaseData)
            {
                BaseTreeData* pBaseData = pTree->pBaseData;   // src: reasoned (the tree's bone data)
                apTreeNode->fRunningTime += fUpdateTime;
                UpdateBranchAnimations_Impl(apTreeNode, pTree->Data, static_cast<const BoneData*>(pBaseData->kBranchBoneData.data), static_cast<const NiMatrix3*>(pBaseData->kParentWorldBoneRotations.data), rManager.fWindStrength);
                apTreeNode->m_uFlags.Flags |= 0x10;
                NiUpdateData UpdateData;
                UpdateData.Flags = 0x200;
                apTreeNode->UpdateSelected(UpdateData);
                ++uiNumTreesUpdated;
            }
        }
    }

    float fUpdateTime;
    unsigned int& uiNumTreesUpdated;
    BSTreeManager& rManager;
};

namespace BSTreeNodeUtils
{
    // src: PC_PDB_2019 0x140697830
    template<class Container, class Functor>
    void Iterate(const Container& arContainer, Functor& arFunc)
    {
        for (unsigned int i = 0; i < arContainer.size; ++i)   // src: reasoned (element index)
        {
            if ((i & 3) == 0 && BSPrecisionTimer::GetTimer() - BSTreeNodeUtils_kTreeAnimationTimer > BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime)
                break;
            arFunc(static_cast<BSTreeNode* const*>(arContainer.data)[i]);
        }
    }

    template void Iterate<BSTArray<BSTreeNode*, BSTArrayHeapAllocator>, UpdateSkinnedTreeAnimationsFunctor>(const BSTArray<BSTreeNode*, BSTArrayHeapAllocator>& arContainer, UpdateSkinnedTreeAnimationsFunctor& arFunc);
}
