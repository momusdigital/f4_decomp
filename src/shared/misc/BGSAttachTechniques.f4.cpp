// Functions of shared/misc/BGSAttachTechniques in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include "Setting.h"
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>
#include "TESObjectREFR.h"
#include "shared/ArrayCount.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"
#include "types/NiRTTI.h"
#include "types/NiSwitchNode.h"
#include "types/NiStringsExtraData.h"
#include "types/NiTimeController.h"
#include "types/bhkWorld.h"

// @f4 0x140171470  shared/misc/BGSAttachTechniques.cpp:325
namespace ns_BGSAttachTechniques_AttachItem {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Target
{
    virtual void Dummy0();
};

struct NiObject
{
    virtual void Dummy0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Dummy3();
    virtual Target* Get();
};

struct Item
{
    char pad[0x28];
    void* link;
    char pad2[0x134 - 0x30];
    uint16_t count;
    bool Has() const { return count > 0; }
};

struct NiNode
{
    virtual void Dummy0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void Attach(Item* item, bool flag);
};

class BGSAttachTechniquesUtil
{
public:
    class AttachTechniquesFunctor
    {
    public:
        virtual void Run();
    };
};

class NiAVObject;
struct RefAttachTechniqueInput
{
    char pad[8];
    NiNode* owner;
    NiAVObject* source;

    bool BGSAttachTechniques_AttachItem();
};

void BGSAttachTechniquesUtil_ProcessAttachTechniques(RefAttachTechniqueInput* self, BGSAttachTechniquesUtil::AttachTechniquesFunctor* functor);
void BGSAttachTechniques_AddLightsAndAddonNodes(Item* item);
void* NiControllerManager_GetNiControllerManager(Item* item);

bool RefAttachTechniqueInput::BGSAttachTechniques_AttachItem()
{
    if (source)
    {
        ScopedMemoryContext guard(0x5c);
        BGSAttachTechniquesUtil::AttachTechniquesFunctor functor;
        BGSAttachTechniquesUtil_ProcessAttachTechniques(this, &functor);
        Item* item = (Item*)((NiObject*)source)->Get();
        if (item && !item->link)
        {
            bool found = item->Has();
            if (!found)
                found = NiControllerManager_GetNiControllerManager(item) != 0;
            if (found)
                owner->Attach(item, true);
        }
        BGSAttachTechniques_AddLightsAndAddonNodes(item);
    }
    return true;
}
}   // namespace ns_BGSAttachTechniques_AttachItem

// @f4 0x140171780  shared/misc/BGSAttachTechniques.cpp:222
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BGSAttachTechniquesUtil_ProcessAttachTechniques {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern BSFixedString attachTag;
extern BSFixedString AttachPrefix;

class BSFadeNode;
class NiNode;
class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual const NiNode *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
};
class NiObjectNET : public NiObject {
public:
    NiExtraData *GetExtraData(const BSFixedString &kKey) const;
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
};
class NiAVObject : public NiObjectNET {
public:
    NiNode *m_pkParent;
    char transformsAndBound[0xd0];
    NiCollisionObject* m_spCollisionObject;
    unsigned long long m_uFlags;

    bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
};
class NiNode : public NiAVObject {};
class BSFadeNode : public NiNode {
public:
    static BSFadeNode *FindParentFadeNode(NiAVObject *apObject);
};

class BGSKeywordForm {
public:
    template<class F> void ForEachKeyword(F &arFunc) const;
};
class TESRace : public TESForm {
public:
    char raceComponents[0x58];
    BGSKeywordForm keywords;
};

namespace BSAttachTechniques {
    class BSAttachTechnique;
    BSAttachTechnique *GetTechnique(BSFixedString &arTag);
    struct AttachTechniqueInput {
        virtual ~AttachTechniqueInput();
        NiNode *spRoot;
        NiAVObject *spAttaching;
        unsigned uiAttachPoint;
    };
}

struct RefAttachTechniqueInput : BSAttachTechniques::AttachTechniqueInput {
    TESObjectREFR *pObject;
    TESRace *pRace;
    bhkWorld *pHavokWorld;
    unsigned uiCollisionGroup;
    BSFixedString TechniqueSuffix;
};

namespace BGSAttachTechniquesUtil {
    struct ProcessTechniquesFunctor {
        virtual ~ProcessTechniquesFunctor();
        virtual bool operator()(RefAttachTechniqueInput& arData, BSAttachTechniques::BSAttachTechnique* apTechnique);
    };
    struct AttachTechniqueKeywordFinder {
        char pKeywordA[256];
        char* pResult;
        unsigned uiLen;
        AttachTechniqueKeywordFinder(const char* prefix) {
            strcpy_s(pKeywordA, prefix);
            uiLen = static_cast<unsigned>(strlen(pKeywordA));
            pKeywordA[uiLen++] = '_';
            pKeywordA[uiLen] = 0;
        }
        void Append(const char* technique) {
            strcat_s(pKeywordA, technique);
            uiLen = static_cast<unsigned>(strlen(pKeywordA));
            pResult = 0;
        }
    };
    bool ProcessAttachTechniques(RefAttachTechniqueInput& arData, ProcessTechniquesFunctor& arFunctor);
}

// src: PC_PDB_2019 0x140171780
bool BGSAttachTechniquesUtil::ProcessAttachTechniques(RefAttachTechniqueInput& arData, ProcessTechniquesFunctor& arFunctor) {
    bool result = false;
    NiStringsExtraData* extra = arData.spAttaching
        ? static_cast<NiStringsExtraData*>(arData.spAttaching->GetExtraData(attachTag))
        : 0;
    if (extra) {
        extra->IncRefCount();
        unsigned count = extra->m_uiSize;
        char** names = extra->m_ppcValue;

        AttachTechniqueKeywordFinder finder(AttachPrefix.QString());
        char empty[256];
        empty[0] = 0;
        finder.Append(empty);
        for (unsigned i = 0; i < count; ++i, ++names) {
            char ctechniqueNameA[256];
            strcpy_s(ctechniqueNameA, *names);
            if (arData.pRace) {
                new (&finder) AttachTechniqueKeywordFinder(AttachPrefix.QString());
                char encoded[256];
                size_t n = strlen(ctechniqueNameA);
                unsigned out = 0;
                for (unsigned j = 0; j < n; ++j) {
                    switch (ctechniqueNameA[j]) {
                    case ' ':
                        encoded[out++] = '%';
                        encoded[out++] = 'S';
                        encoded[out++] = 'P';
                        encoded[out++] = 'C';
                        break;
                    case '[':
                        encoded[out++] = '%';
                        encoded[out++] = 'L';
                        encoded[out++] = 'B';
                        encoded[out++] = 'R';
                        break;
                    case ']':
                        encoded[out++] = '%';
                        encoded[out++] = 'R';
                        encoded[out++] = 'B';
                        encoded[out++] = 'R';
                        break;
                    default:
                        encoded[out++] = ctechniqueNameA[j];
                        continue;
                    }
                    encoded[out++] = '%';
                }
                encoded[out] = 0;
                finder.Append(encoded);
                arData.pRace->keywords.ForEachKeyword(finder);
                if (finder.pResult)
                    strcpy_s(ctechniqueNameA, finder.pResult + (finder.uiLen + 1));
            }
            if (ctechniqueNameA[0]) {
                char* amp = strchr(ctechniqueNameA, '&');
                if (amp && strlen(amp) > 1) {
                    // Copy the suffix and release its temporary before splitting the name.
                    arData.TechniqueSuffix = static_cast<const BSFixedString&>(BSFixedString(amp + 1));
                    *amp = 0;
                }
            }
            BSFixedString technique(ctechniqueNameA);
            result |= arFunctor(arData, BSAttachTechniques::GetTechnique(technique));
        }
        if (count > 0) {
            BSFadeNode* fade = 0;
            if (arData.spRoot && arData.spRoot->TestFlag(14))
                fade = arData.spRoot->IsFadeNode();
            if (!fade)
                fade = BSFadeNode::FindParentFadeNode(arData.spAttaching);
            if (fade)
                fade->m_uFlags &= ~0x40000000ull;
        }
        extra->DecRefCount();
    } else {
        result = arFunctor(arData, 0);
    }
    return result;
}
}   // namespace ns_BGSAttachTechniquesUtil_ProcessAttachTechniques
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x140171c30  shared/misc/BGSAttachTechniques.cpp:646
namespace ns_BGSParticleArrayAttach_Attach {

// Attach: BGSParticleArrayAttach, virtual function slot 1. Collects the emitters of
// both attach sources into a temporary policy, lets the policy finish, then releases it.

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};


void BSTArrayHeapAllocator_ctor(ArrayAllocator* a_alloc) throw();
void BSTArrayHeapAllocator_dtor(ArrayAllocator* a_alloc) throw();
void BSTArrayHeapAllocator_Deallocate(ArrayAllocator* a_alloc) throw();
void BSTArrayBase_ctor(ArrayCount* a_count) throw();
void BSTArrayBase_dtor(ArrayCount* a_count) throw();

struct EmitterArray
{
    EmitterArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&count);
    }

    ~EmitterArray() throw()
    {
        clear();
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    void clear() throw()
    {
        if (alloc.data) {
            BSTArrayHeapAllocator_Deallocate(&alloc);
            count.size = 0;
        }
    }

    ArrayAllocator alloc;
    ArrayCount count;
};

class BGSParticleArrayAttach
{
public:
    class CollectEmitterPolicy
    {
    public:
        virtual void Unk_00();
        virtual void Unk_01();
        virtual void Finish() throw();

        CollectEmitterPolicy() throw() {}

        ~CollectEmitterPolicy() throw()
        {
            for (unsigned int i = 0; i < emitters.count.size; ++i) {
                static_cast<void**>(emitters.alloc.data)[i] = 0;
            }
            emitters.clear();
        }

        EmitterArray emitters;
    };

    virtual void Unk_00();
    virtual bool Attach(void* a_args);
};

struct PolicyRef
{
    BGSParticleArrayAttach::CollectEmitterPolicy* policy;
};

struct AttachSource
{
    unsigned char pad00[0x28];
    void* emitterRoot;
};

struct AttachArgs
{
    void* unk00;
    AttachSource* source;
    void* node;
};

void BSVisit_TraverseScenegraphAVObjects_EmitterVisitor(void* a_node, PolicyRef* a_ref) throw();
void BSVisit_TraverseScenegraphAVObjects_AttachNodeVisitor(void* a_root, PolicyRef* a_ref) throw();

bool BGSParticleArrayAttach::Attach(void* a_args)
{
    AttachArgs* args = static_cast<AttachArgs*>(a_args);
    CollectEmitterPolicy collectPolicy;
    PolicyRef nodeRef = { &collectPolicy };
    BSVisit_TraverseScenegraphAVObjects_EmitterVisitor(args->node, &nodeRef);
    PolicyRef attachVisitor = { &collectPolicy };
    BSVisit_TraverseScenegraphAVObjects_AttachNodeVisitor(args->source->emitterRoot, &attachVisitor);
    nodeRef.policy->Finish();
    return true;
}
}   // namespace ns_BGSParticleArrayAttach_Attach

// @f4 0x140171d70  shared/misc/BGSAttachTechniques.cpp:619
namespace ns_BGSParticleArrayAttach_Init {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The separators between the names of the list.
extern const char str_empty_14[];

// The game setting sParticleArrayAttachExcludeList.  src: f4decomp_symbols.json
extern SettingT<GameSettingCollection> BGSParticleArrayAttach_sParticleArrayAttachExcludeList;



// A BSTArray<BSFixedString>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Add(BSFixedString&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The names of the nodes particle arrays are not attached to.  src: PC_PDB_2019 (BGSParticleArrayAttach::ExcludeListA)
extern Unknown_Array BGSParticleArrayAttach_ExcludeListA;

namespace BSAttachTechniques {
// src: PC_PDB_2019 BSAttachTechniques::BSAttachTechnique
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
    virtual void Init();
};
}

// src: PC_PDB_2019 BGSParticleArrayAttach
class BGSParticleArrayAttach : public BSAttachTechniques::BSAttachTechnique {
public:
    virtual void Init();
};

// Rebuilds the exclude list from the game setting's names.
// src: PC_PDB_2019 0x140171d70
void BGSParticleArrayAttach::Init()
{
    const char* setting = BGSParticleArrayAttach_sParticleArrayAttachExcludeList.uValue.str;
    uint32_t length = static_cast<uint32_t>(strlen(setting)) + 1;
    MemoryManager::AutoScrapBuffer buffer(length, 8);
    char* text = static_cast<char*>(buffer.pPtr);
    strcpy_s(text, length, setting);
    BGSParticleArrayAttach_ExcludeListA.Clear();
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, str_empty_14, &ptokContext); token; token = strtok_s(nullptr, str_empty_14, &ptokContext)) {
        BGSParticleArrayAttach_ExcludeListA.Add(BSFixedString(token));
    }
}
}   // namespace ns_BGSParticleArrayAttach_Init

// @f4 0x1401723f0  shared/misc/BGSAttachTechniques.cpp:1307
namespace ns_BGSAttachTechniques_lambda_7639f01d_operator_call {
namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}



extern const NiTransform NiTransform_IDENTITY;


class NiObject : public NiRefObject {
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_name;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_spExtra;
};


class NiAVObject : public NiObjectNET {
public:
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void HandleMissingAttachBone(NiAVObject* apBone, bool abWarn);

    NiNode* m_pkParent;
    NiTransform m_local;
    NiTransform m_world;
    NiBound m_kWorldBound;
    NiTransform m_previousWorld;
    NiCollisionObject* m_spCollisionObject;
    unsigned long long m_flags;
};

class NiNode : public NiAVObject {
public:
    void* m_pChildrenVTable;
    void* m_pChildrenBase;
    unsigned short m_usChildrenSize;
    unsigned short m_usChildrenESize;
    unsigned short m_usChildrenTSize;
    unsigned short m_usChildrenGrowBy;
    void* m_pExtraNodeData128;
    void* m_pExtraNodeData130;
    void* m_pExtraNodeData138;
};

class BSFlattenedBoneTree : public NiNode {
public:
    struct BoneEntry {
        NiTransform m_local;
        NiTransform m_world;
        short m_sParentIndex;
        short m_sChildIndex;
        short m_sNextIndex;
        short m_sFlags;
        NiPointer<NiAVObject> m_spNode;
        BSFixedString m_name;
        void* m_pUserData;
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, class BSFlattenedBoneRef& arFoundBone);

    unsigned int m_uiNumBones;
    unsigned int m_uiBonePad;
    BoneEntry* m_pBones;
};

class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : spTree(NULL), iBoneIndex(-1) {}

    const NiTransform& GetWorldTransform() const {
        const NiTransform* pTransform = &NiTransform_IDENTITY;
        if (spTree) {
            if (iBoneIndex >= 0) {
                const BSFlattenedBoneTree::BoneEntry& rEntry = spTree->m_pBones[iBoneIndex];
                pTransform = rEntry.m_spNode ? &rEntry.m_spNode->m_world : &rEntry.m_world;
            } else {
                pTransform = &spTree->m_world;
            }
        }
        return *pTransform;
    }

    NiPointer<BSFlattenedBoneTree> spTree;
    int iBoneIndex;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

struct BoneAttachData {
    void* m_pUnk00;
    void* m_pUnk08;
    BSTArray<NiAVObject*> m_kBoneObjects;
    BSTArray<const NiTransform*> m_kTransforms;
};

struct AttachBoneClosure {
    NiAVObject** m_ppRoot;
    BoneAttachData** m_ppData;
    uint32_t* m_pIndex;
};

inline void SetBoneEntry(BoneAttachData* pData, uint32_t uiIndex, NiAVObject* pObj) {
    pData->m_kBoneObjects[uiIndex] = pObj;
    pData->m_kTransforms[uiIndex] = pObj ? &pObj->m_world : NULL;
}

// src: PC_PDB_2019 0x1401723f0
BSContainer::ForEachResult BGSAttachTechniques_lambda_7639f01d_operator_call(AttachBoneClosure* pThis, const NiPointer<NiAVObject>& apBone) {
    BSFlattenedBoneRef foundBone;
    if (BSFlattenedBoneTree::GetBoneByName(*pThis->m_ppRoot, apBone->m_name, foundBone)) {
        if (foundBone.iBoneIndex < 0) {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, foundBone.spTree);
        } else {
            SetBoneEntry(*pThis->m_ppData, *pThis->m_pIndex, NULL);
            (*pThis->m_ppData)->m_kTransforms[*pThis->m_pIndex] = &foundBone.GetWorldTransform();
        }
    } else {
        (*pThis->m_ppRoot)->HandleMissingAttachBone(apBone, true);
    }
    ++(*pThis->m_pIndex);
    return BSContainer::CONTINUE;
}
}   // namespace ns_BGSAttachTechniques_lambda_7639f01d_operator_call

// @f4 0x140172f50  bscore/BSStringUtilities.h:33
namespace ns_BSStringUtilities_Split_BSFixedString_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// The empty string.
extern const char str_empty[];



// A BSTArray<BSFixedString, BSTArrayHeapAllocator>.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_Array {
    // BSTArray<BSFixedString,BSTArrayHeapAllocator>::Add, out of line.  src: PC_PDB_2019 0x140174a80
    uint32_t BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSAttachTechniques(BSFixedString&& amValue);

    void Clear()
    {
        if (allocator.data) {
            BSFixedString* item = static_cast<BSFixedString*>(allocator.data);
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~BSFixedString();
                ++item;
            }
            allocator.Deallocate();
            base.size = 0;
        }
    }

    void Push(BSFixedString&& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        BSFixedString* slot = static_cast<BSFixedString*>(allocator.data) + index;
        if (slot) {
            new (slot) BSFixedString(static_cast<BSFixedString&&>(item));
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Splits the string at every character of apSplitOn into arSplitStrings; with abAllowEmptyFields, separators that
// follow each other, and separators at either end, give empty strings.
// src: PC_PDB_2019 0x140172f50 (BSStringUtilities::Split<BSFixedString,BSTArrayHeapAllocator>)
void BSStringUtilities_Split_BSFixedString_BSTArrayHeapAllocator(const char* apString, const char* apSplitOn, Unknown_Array& arSplitStrings, bool abAllowEmptyFields)
{
    uint32_t length = static_cast<uint32_t>(strlen(apString)) + 1;
    MemoryManager::AutoScrapBuffer buff(length, 8);
    char* text = static_cast<char*>(buff.pPtr);
    strcpy_s(text, length, apString);
    arSplitStrings.Clear();
    if (abAllowEmptyFields && length > 1 && apSplitOn && *apString == *apSplitOn) {
        arSplitStrings.BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSAttachTechniques(BSFixedString(str_empty));
    }
    char* ptokContext = nullptr;
    for (char* token = strtok_s(text, apSplitOn, &ptokContext); token; token = strtok_s(nullptr, apSplitOn, &ptokContext)) {
        arSplitStrings.Push(BSFixedString(token));
        if (abAllowEmptyFields) {
            while (*ptokContext && strchr(apSplitOn, *ptokContext)) {
                *ptokContext = '\0';
                arSplitStrings.Push(BSFixedString(ptokContext));
                ++ptokContext;
            }
        }
    }
    if (abAllowEmptyFields && length > 1 && strchr(apSplitOn, apString[length - 2])) {
        arSplitStrings.BSTArray_BSFixedString_BSTArrayHeapAllocator_Add_BGSAttachTechniques(BSFixedString(str_empty));
    }
}
}   // namespace ns_BSStringUtilities_Split_BSFixedString_BSTArrayHeapAllocator

// @f4 0x140173d50  shared/misc/BGSAttachTechniques.cpp:486
namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_dtor {
void BSTArrayBase_dtor(BSTArrayBase*);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSPSysArrayEmitter;

struct LocalAllocator : BSTArrayHeapAllocator {
    ~LocalAllocator() {
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct LocalBase : BSTArrayBase {
    ~LocalBase() {
        BSTArrayBase_dtor(this);
    }
};

template <class T>
class LocalBSTArray : public LocalAllocator, public LocalBase {
public:
    ~LocalBSTArray() {
        Clear();
    }

    void Clear() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace BGSParticleArrayAttach {

class EmitterPolicy {
public:
    virtual ~EmitterPolicy() {}
};

class CollectEmitterPolicy : public EmitterPolicy {
public:
    virtual ~CollectEmitterPolicy();
    LocalBSTArray<BSPSysArrayEmitter*> EmittersA;
};

// src: PC_PDB_2019 0x140173d50
CollectEmitterPolicy::~CollectEmitterPolicy() {
    for (uint32_t i = 0; i < EmittersA.size; ++i) {
        static_cast<BSPSysArrayEmitter**>(EmittersA.data)[i] = 0;
    }
    EmittersA.Clear();
}

} // namespace BGSParticleArrayAttach
}   // namespace ns_BGSParticleArrayAttach_CollectEmitterPolicy_dtor

// @f4 0x140175320  shared/misc/BGSAttachTechniques.cpp:1040
namespace ns_BGSMultiTechniqueAttach_PerformMultiAttach {
class NiNode;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &p) {
    Set(p.x, p.y, p.z, p.w);
    return *this;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
};
extern const NiPoint3 NiPoint3_ZERO;
extern const NiMatrix3 NiMatrix3_IDENTITY;
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject {
public:
  void **methods;
  long m_uiRefCount;
  char objectState[36];
  NiTransform m_kLocal;
  char worldState[176];
  NiNode *AsNode() {
    typedef NiNode *(*AsNodeFn)(NiAVObject *);
    return reinterpret_cast<AsNodeFn>(methods[4])(this);
  }
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    unsigned count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0) {
      typedef void (*DeleteFn)(NiAVObject *);
      reinterpret_cast<DeleteFn>(methods[1])(this);
    }
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (p)
      p->IncRefCount();
  }
  NiPointer(const NiPointer &p) : m_pObject(p.m_pObject) {
    Acquire(p.m_pObject);
  }
  void Acquire(T *p) {
    if (p)
      p->IncRefCount();
    m_pObject = p;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &p) {
    T *old = m_pObject;
    if (old != p.m_pObject) {
      if (p.m_pObject)
        p.m_pObject->IncRefCount();
      m_pObject = p.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiNode : public NiAVObject {
public:
  void *arrayVtable;
  NiPointer<NiAVObject> *m_children;
  unsigned short m_capacity, m_emptyRunStart;
};
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool contains(const T &item) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if (static_cast<T *>(data)[i].m_pObject == item.m_pObject)
        found = i;
    return found != ~0u;
  }
  void push(const T &item) {
    struct Functor {
      const void **table;
      Allocator *allocator;
    } functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (i != ~0u)
      new (static_cast<T *>(data) + i) T(item);
  }
};
struct RefAttachTechniqueInput {
  void *attachState[2];
  NiPointer<NiAVObject> pAttachNode;
};
extern const void *BGSAttachTechniquesUtil_AttachTechniquesFunctor_vftable[], *BGSAttachTechniquesUtil_ProcessTechniquesFunctor_vftable[];
namespace BGSAttachTechniquesUtil {
struct ProcessTechniquesFunctor {
  const void **table;
};
struct AttachTechniquesFunctor : ProcessTechniquesFunctor {
  AttachTechniquesFunctor() { table = BGSAttachTechniquesUtil_AttachTechniquesFunctor_vftable; }
  ~AttachTechniquesFunctor() { table = BGSAttachTechniquesUtil_ProcessTechniquesFunctor_vftable; }
};
bool ProcessAttachTechniques(RefAttachTechniqueInput &,
                             ProcessTechniquesFunctor &);
} // namespace BGSAttachTechniquesUtil
class BGSMultiTechniqueAttach {
  static void PerformMultiAttach(BSTArray<NiPointer<NiAVObject>> &,
                                 RefAttachTechniqueInput &);
};
// src: PC_PDB_2019 0x140175320
void BGSMultiTechniqueAttach::PerformMultiAttach(
    BSTArray<NiPointer<NiAVObject>> &arAttachObjsA,
    RefAttachTechniqueInput &arData) {
  NiPointer<NiNode> root = arData.pAttachNode.m_pObject->AsNode();
  for (unsigned i = 0; i < root.m_pObject->m_emptyRunStart; ++i) {
    NiPointer<NiAVObject> child = root.m_pObject->m_children[i].m_pObject;
    if (child.m_pObject) {
      arData.pAttachNode = child.m_pObject;
      BGSAttachTechniquesUtil::AttachTechniquesFunctor attachFunctor;
      if (BGSAttachTechniquesUtil::ProcessAttachTechniques(arData,
                                                           attachFunctor)) {
        child.m_pObject->m_kLocal.m_Translate = NiPoint3_ZERO;
        child.m_pObject->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        child.m_pObject->m_kLocal.m_fScale = static_cast<float>(fabs(1.0));
        if (!arAttachObjsA.contains(child))
          arAttachObjsA.push(child);
      }
    }
  }
  arData.pAttachNode = root.m_pObject;
}
}   // namespace ns_BGSMultiTechniqueAttach_PerformMultiAttach
