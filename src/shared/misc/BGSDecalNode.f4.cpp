// Functions of shared/misc/BGSDecalNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "NiAVObject.h"
#include "shared/NiTObjectArray.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTArrayIterator.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/TESObjectCELL.h"
#include "types/BSTempEffect.h"

// @f4 0x14018a690  shared/misc/BGSDecalNode.cpp:39
namespace ns_BGSDecalNode_ctor_NiNode {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAlloc);
extern void BSTArrayBase_ctor(BSTArrayBase* apBase);

struct NiUpdateData
{
    float fTime;
    uint32_t pad04;
    uint64_t pCamera;
    uint64_t unk10;
    uint32_t FadeNodeDepth;
    uint32_t pad1C;

    inline void Init()
    {
        pCamera = 0;
        unk10 = 0;
        FadeNodeDepth = 0;
        fTime = 0.0f;
    }
};

extern BSFixedString FixedStrings_strSkinnedDecalNode;
extern BSFixedString FixedStrings_strDecalNode;
extern uint32_t S19_BGSDecalNode;
extern NiUpdateData UpdateData;

class NiNode;

extern void NiObjectNET_SetName(NiNode* apThis, const BSFixedString& arName);
extern void NiAVObject_Update(NiNode* apThis, NiUpdateData& arData);

template <class T>
class DecalArray
{
public:
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;

    inline DecalArray()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&base);
    }
};

class NiNode
{
public:
    NiNode(unsigned int auiNumChildren);
    virtual ~NiNode();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void Slot03(); virtual void Slot04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry();
    virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject();
    virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone();
    virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void UpdateControllers();
    virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate(); virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags(); virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound(); virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate(); virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t pExtra; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
};

class BGSDecalNode : public NiNode
{
public:
    DecalArray<void*> DecalA;
    DecalArray<uint32_t> DecalCreationFrameA;
    bool bSkinnedNode;

    BGSDecalNode(NiNode* apNode, bool abSkinnedNode);
};

// src: PC_PDB_2019 0x14018a690
BGSDecalNode::BGSDecalNode(NiNode* apNode, bool abSkinnedNode)
    : NiNode(0)
    , DecalA()
    , DecalCreationFrameA()
    , bSkinnedNode(abSkinnedNode)
{
    if (abSkinnedNode)
    {
        NiObjectNET_SetName(this, FixedStrings_strSkinnedDecalNode);
    }
    else
    {
        NiObjectNET_SetName(this, FixedStrings_strDecalNode);
    }
    if (apNode)
    {
        apNode->AttachChild(reinterpret_cast<NiAVObject*>(this), true);
    }
    if ((S19_BGSDecalNode & 1) == 0)
    {
        S19_BGSDecalNode |= 1;
        UpdateData.Init();
    }
    NiAVObject_Update(this, UpdateData);
}
}   // namespace ns_BGSDecalNode_ctor_NiNode

// @f4 0x14018a790  shared/misc/BGSDecalNode.cpp:52
namespace ns_BGSDecalNode_dtor {
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
template<class T,class Allocator=BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    bool empty() const { return this->size==0; }
    iterator begin() { return iterator(empty()?0:static_cast<T*>(this->data)); }
    iterator end() { return iterator(empty()?0:static_cast<T*>(this->data)+this->size); }
    ~BSTArray() {
        if (this->data) {
            T* current=static_cast<T*>(this->data);
            if (this->size) {
                size_t remaining=this->size;
                do { current->~T(); ++current; } while(--remaining);
            }
            this->Deallocate();
            this->size=0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};
class BGSDecalManager { public: void RemoveDecal(unsigned int,bool); };
extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;
class BGSDecalNode : public NiNode {
public:
    BSTArray<NiPointer<BSTempEffect> > DecalA;
    BSTArray<unsigned int> DecalCreationFrameA;
    bool bSkinnedNode;
    virtual ~BGSDecalNode();
};
// src: PC_PDB_2019 0x14018a790
BGSDecalNode::~BGSDecalNode() {
    for (NiPointer<BSTempEffect>& effect : DecalA)
        BSTSingletonSDMBase_pinstanceS_BGSDecalManager->RemoveDecal(effect->uiEffectID,false);
}
static_assert(sizeof(NiObjectNET)==40,"Object NET layout");
static_assert(sizeof(NiAVObject)==288,"AV object layout");
static_assert(sizeof(NiNode)==320,"Node layout");
static_assert(offsetof(BGSDecalNode,DecalA)==320,"Decal array layout");
static_assert(offsetof(BSTempEffect,uiEffectID)==40,"Effect ID layout");
}   // namespace ns_BGSDecalNode_dtor
