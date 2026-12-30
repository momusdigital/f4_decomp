// Functions of shared/misc/BGSDecalManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiBound.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint4.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "hkcdRay.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <emmintrin.h>
#include <DirectXMath.h>
#include <new>
#include "NiPointer_NiTexture.h"
#include "shared/BSTIteratorBase.h"
#include "shared/BSTMessageQueue.h"
#include "BSTSingletonSDM.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/hknpQueryFilterData.h"
#include "NiObject.h"
#include "types/BSMultiBound.h"
#include "types/BSTempEffect.h"
#include "types/BGSImpactData.h"
#include "types/BSTempEffectParticle.h"

// @f4 0x140180860  shared/misc/BGSDecalManager.cpp:811
namespace ns_BGSDecalManager_AddDecal {
// src: PC_PDB_2019 0x140180860

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


extern const __m128 DirectX_g_XMInfinity;   // all lanes +infinity

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A() {}
    NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x)));
        return kResult;
    }
    float Length() const
    {
        __m128 kSq = _mm_load_ps(&x);
        kSq = _mm_mul_ps(kSq, kSq);
        __m128 kT = _mm_shuffle_ps(kSq, kSq, 0x66);
        kSq = _mm_add_ss(kSq, kT);
        kT = _mm_shuffle_ps(kT, kT, 0x55);
        kSq = _mm_add_ss(kSq, kT);
        kSq = _mm_shuffle_ps(kSq, kSq, 0);
        __m128 kLen = _mm_sqrt_ps(kSq);
        kLen = _mm_and_ps(_mm_cmpneq_ps(DirectX_g_XMInfinity, kLen), kLen);
        return _mm_cvtss_f32(kLen);
    }

    float x;
    float y;
    float z;
    float w;
};

class NiAVObject : public NiRefObject {
public:
    unsigned char pad010[0x108 - 0x10];
    uint64_t uiFlags;   // 0x108
};

class NiNode : public NiAVObject {
};

class BSFadeNode : public NiNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class PlayerCharacter {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual NiAVObject* Get3D(bool abFirstPerson);

    unsigned char pad008[0xd0 - 8];
    NiPoint3A kLocation;   // 0xd0
};

extern PlayerCharacter* pPlayer_2;

class DECAL_CREATION_DATA {
public:
    unsigned char pad000[0x30];
    NiPoint3A pOrigin;                 // 0x30
    NiPoint3A pDirection;              // 0x40
    NiPoint3A pSurfaceNormal;          // 0x50
    uint32_t hObjRefr;                 // 0x60
    NiPointer<NiAVObject> spAVObj;     // 0x68
    unsigned char pad070[0xd3 - 0x70];
    bool bModelSpace;                  // 0xd3
    unsigned char pad0d4[4];
    unsigned int uiSceneGraphIndex;    // 0xd8
    float fDecalLifetime;              // 0xdc
    bool bDynamic;                     // 0xe0
    bool bUseGbufferNormal;            // 0xe1
};

class BGSDecalGroup {
public:
    void AddDecalID(unsigned int auiID);
};


extern SettingT<INISettingCollection> BGSDecalManager_bDecals;   // bDecals
extern SettingT<INISettingCollection> BGSDecalManager_bForceAllDecals;   // bForceAllDecals
extern SettingT<INIPrefSettingCollection> BGSDecalManager_iMaxDecalsPerFrame;   // iMaxDecalsPerFrame
extern SettingT<GameSettingCollection> fDecalLODStart;   // the decal distance

namespace {
    struct DoAddDecal {
        DoAddDecal(DECAL_CREATION_DATA& arData, unsigned int auiCount, bool abForce, bool abSceneGraph)
            : pData(&arData), uiCount(auiCount), uiAdded(0), bForce(abForce), bSceneGraph(abSceneGraph) {}

        DECAL_CREATION_DATA* pData;
        unsigned int uiCount;
        unsigned int uiAdded;
        bool bForce;
        bool bSceneGraph;
    };
}

void BSVisit_TraverseScenegraphAVObjects_DoAddDecal(NiAVObject* apObject, DoAddDecal& arFunctor);

class BGSDecalManager : public BSTSingletonSDM<BGSDecalManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void AddDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd, BGSDecalGroup* apDecalGroup);
    unsigned int InitializeNonSkinnedDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd);

    unsigned int uiDecalsThisFrame;         // 0x4
    unsigned int uiSkinnedDecalsThisFrame;  // 0x8
    unsigned int uiDecalCount;              // 0xc
    unsigned int uiSkinnedDecalCount;       // 0x10
};

extern BGSDecalManager* BSTSingletonSDMBase_pinstanceS_BGSDecalManager;

void BGSDecalManager::AddDecal(DECAL_CREATION_DATA& arDecalData, bool abForceAdd, BGSDecalGroup* apDecalGroup)
{
    MemoryContextScope kContext(0x21);
    if (!BGSDecalManager_bDecals.uValue.b && !abForceAdd)
        return;
    NiPoint3A kDiff = arDecalData.pOrigin - pPlayer_2->kLocation;
    if (kDiff.Length() > fDecalLODStart.uValue.f && !arDecalData.bModelSpace && !abForceAdd)
        return;
    if (arDecalData.spAVObj && !arDecalData.bDynamic) {
        NiAVObject* p3D = pPlayer_2->Get3D(true);
        if (arDecalData.spAVObj != p3D) {
            DoAddDecal doAddDecalFunctor(arDecalData, uiSkinnedDecalsThisFrame, BGSDecalManager_bForceAllDecals.uValue.b | abForceAdd,
                                         arDecalData.uiSceneGraphIndex > 0);
            BSVisit_TraverseScenegraphAVObjects_DoAddDecal(arDecalData.spAVObj, doAddDecalFunctor);
        }
    } else if (uiDecalsThisFrame < BGSDecalManager_iMaxDecalsPerFrame.uValue.u || abForceAdd) {
        unsigned int uiID = BSTSingletonSDMBase_pinstanceS_BGSDecalManager->InitializeNonSkinnedDecal(arDecalData, abForceAdd);
        if (uiID != (unsigned int)-1) {
            ++uiDecalsThisFrame;
            if (apDecalGroup)
                apDecalGroup->AddDecalID(uiID);
        }
    }
    BSFadeNode* pFadeNode = BSFadeNode::FindParentFadeNode(arDecalData.spAVObj);
    if (pFadeNode) {
        pFadeNode->IncRefCount();
        pFadeNode->uiFlags &= ~0x40000000ULL;
        pFadeNode->DecRefCount();
    }
}
}   // namespace ns_BGSDecalManager_AddDecal

// @f4 0x140181900  shared/misc/BGSDecalManager.cpp:1255
namespace ns_BGSDecalManager_ProcessQueuedSkinnedDecals {
// BGSDecalManager::ProcessQueuedSkinnedDecals


class BSTempEffectGeometryDecal : public NiRefObject
{
public:
	void DecalProjection();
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
	virtual void Initialize();
	virtual void Attach();   // slot 41 (+0x148)
};


template <class T, unsigned int N>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
	char cStorage[0x2100 - 8];
};

class BGSDecalManager
{
public:
	struct PendingSkinnedDecal
	{
		NiPointer<BSTempEffectGeometryDecal> spDecal;
		NiPointer<NiAVObject> spTarget;
		unsigned __int64 uiUnk10;   // 0x10, not touched here (an 8-byte field sizes the local to 0x18, the frame to 0x40)
	};

	void ProcessQueuedSkinnedDecals();

	unsigned int uiSingletonFlag;
	unsigned int uiDecalsThisFrame;
	unsigned int uiSkinnedDecalsThisFrame;
	unsigned int uiDecalCount;
	unsigned int uiSkinnedDecalCount;
	char unk14[0x6c];
	BSTCommonStaticMessageQueue<PendingSkinnedDecal, 128> PendingSkinnedDecalAttachQueue;
};

// src: PC_PDB_2019 0x140181900
void BGSDecalManager::ProcessQueuedSkinnedDecals()
{
	unsigned int uiCount = 2;
	PendingSkinnedDecal decal;
	while (uiCount && PendingSkinnedDecalAttachQueue.TryPop(decal))
	{
		--uiCount;
		if (decal.spTarget->GetRefCount() > 1)
		{
			decal.spDecal->DecalProjection();
			decal.spDecal->Attach();
		}
		else
		{
			decal.spDecal = 0;
			decal.spTarget = 0;
		}
	}
}
}   // namespace ns_BGSDecalManager_ProcessQueuedSkinnedDecals

// @f4 0x140182210  shared/misc/BGSDecalManager.cpp:1797
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSDecalManager_LoadAllDecals {
#define BSTARRAY_SPECIAL_MEMBERS

void MemoryManager_UpdateInitState(char* apBuffer, uint32_t* apFence);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class BGSLoadGameBuffer
{
public:
    uint32_t LoadVariableSizedValue();
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};


class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk18();
    virtual NiNode* IsNode();

    void NiObjectNET_SetName(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { NiObjectNET_SetName(arName); }

    char pad10[0x108 - 0x10];
    uint64_t uiFlags;
};

class NiNode : public NiAVObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0x10, true); }
    NiNode(uint32_t auiChildCount);
    virtual void Node28();
    virtual void Node30();
    virtual void Node38();
    virtual void Node40();
    virtual void Node48();
    virtual void Node50();
    virtual void Node58();
    virtual void Node60();
    virtual void Node68();
    virtual void Node70();
    virtual void Node78();
    virtual void Node80();
    virtual void Node88();
    virtual void Node90();
    virtual void Node98();
    virtual void Nodea0();
    virtual void Nodea8();
    virtual void Nodeb0();
    virtual void Nodeb8();
    virtual void Nodec0();
    virtual void Nodec8();
    virtual void Noded0();
    virtual void Noded8();
    virtual void Nodee0();
    virtual void Nodee8();
    virtual void Nodef0();
    virtual void Nodef8();
    virtual void Node100();
    virtual void Node108();
    virtual void Node110();
    virtual void Node118();
    virtual void Node120();
    virtual void Node128();
    virtual void Node130();
    virtual void Node138();
    virtual void Node140();
    virtual void Node148();
    virtual void Node150();
    virtual void Node158();
    virtual void Node160();
    virtual void Node168();
    virtual void Node170();
    virtual void Node178();
    virtual void Node180();
    virtual void Node188();
    virtual void Node190();
    virtual void Node198();
    virtual void Node1a0();
    virtual void Node1a8();
    virtual void Node1b0();
    virtual void Node1b8();
    virtual void Node1c0();
    virtual void Node1c8();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);

    char pad110[0x140 - 0x110];
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
};

class BGSDecalNode : public NiNode
{
};


struct BSDecalGeometry
{
    char pad00[0x60];
    NiAVObject* pGeometry;
    char pad68[0xc4 - 0x68];
    uint16_t usLightIndex;
};

class BSTempEffect : public NiRefObject
{
public:
    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    BSTempEffect();
    virtual void TempEffect10();
    virtual void TempEffect18();
    virtual void TempEffect20();
    virtual void TempEffect28();
    virtual void TempEffect30();
    virtual void TempEffect38();
    virtual void TempEffect40();
    virtual void TempEffect48();
    virtual void TempEffect50();
    virtual void TempEffect58();
    virtual void TempEffect60();
    virtual void TempEffect68();
    virtual void TempEffect70();
    virtual void TempEffect78();
    virtual void TempEffect80();
    virtual void TempEffect88();
    virtual void TempEffect90();
    virtual void TempEffect98();
    virtual void TempEffecta0();
    virtual void TempEffecta8();
    virtual void TempEffectb0();
    virtual void TempEffectb8();
    virtual void TempEffectc0();
    virtual void TempEffectc8();
    virtual void TempEffectd0();
    virtual void TempEffectd8();
    virtual void TempEffecte0();
    virtual void TempEffecte8();
    virtual void TempEffectf0();
    virtual void TempEffectf8();
    virtual void TempEffect100();
    virtual void TempEffect108();
    virtual void TempEffect110();
    virtual void TempEffect118();
    virtual void TempEffect120();
    virtual void TempEffect128();
    virtual void TempEffect130();
    virtual void TempEffect138();
    virtual void TempEffect140();
    virtual void TempEffect148();
    virtual void TempEffect150();
    virtual void TempEffect158();
    virtual void TempEffect160();
    virtual void TempEffect168();
    virtual void TempEffect170();
    virtual void TempEffect178();
    virtual void TempEffect180();
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};

extern const void* const BSTempEffectScreenSpaceDecal_vftable[];

class BSTempEffectScreenSpaceDecal : public BSTempEffect
{
public:
    BSTempEffectScreenSpaceDecal()
    {
        *reinterpret_cast<const void* const**>(this) = BSTempEffectScreenSpaceDecal_vftable;
        bLoaded = false;
        pDecal = 0;
    }

    BSDecalGeometry* GetDecal() const { return pDecal; }
    NiAVObject* GetGeometry() const { return pDecal->pGeometry; }
    char pad10[0x30 - 0x10];
    bool bLoaded;
    BSDecalGeometry* pDecal;
};

bool BSLoadGameAVObject(BGSLoadGameBuffer* apBuffer, NiAVObject*& arpObject, bool abA, bool abB);

struct DecalArrayT : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~DecalArrayT();
    void push_back(BSTempEffect* const& arItem)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, sizeof(void*));
        if (index != 0xffffffff) {
            BSTempEffect** pSlot = (BSTempEffect**)data + index;
            if (pSlot) {
                *pSlot = arItem;
                arItem->IncRefCount();
            }
        }
    }
};

class BGSDecalManager
{
public:
    void LoadAllDecals(BGSLoadGameBuffer* apLoadGameBuffer);
    void RemoveAllDecals();
    BGSDecalNode* CreateDecalNode(NiNode* apParent, bool abSkinned);
private:
    void UpdateDecalLighting(NiAVObject& arObject, uint16_t& arIndex);
public:
    char pad00[0x10];
    uint32_t uiDecalNodeCount;
    char pad14[0x21b8 - 0x14];
    DecalArrayT DecalArray;
};

extern BSFixedString FixedStrings_strSkinnedDecalNode;

// src: PC_PDB_2019 0x140182210
void BGSDecalManager::LoadAllDecals(BGSLoadGameBuffer* apLoadGameBuffer)
{
    RemoveAllDecals();
    uint32_t decalCount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < decalCount; ++i) {
        BSTempEffectScreenSpaceDecal* pEffect = new BSTempEffectScreenSpaceDecal;
        pEffect->LoadGame(apLoadGameBuffer);
        if (pEffect->pDecal) {
            uint16_t usIndex = pEffect->pDecal->usLightIndex;
            if (usIndex) {
                if (pEffect->pDecal->pGeometry) {
                    uint16_t stencilRef = usIndex;
                    UpdateDecalLighting(*pEffect->pDecal->pGeometry, stencilRef);
                    pEffect->pDecal->usLightIndex = stencilRef;
                } else {
                    pEffect->pDecal->usLightIndex = 1;
                }
            }
            BSFadeNode* pparent = BSFadeNode::FindParentFadeNode(pEffect->GetGeometry());
            if (pparent) {
                pparent->IncRefCount();
                pparent->uiFlags &= ~0x40000000ull;
            }
            DecalArray.push_back(pEffect);
            if (pparent)
                pparent->DecRefCount();
        } else {
            delete pEffect;
        }
    }
    uint32_t nodeCountTotal = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t j = 0; j < nodeCountTotal; ++j) {
        bool skinned = false;
        apLoadGameBuffer->LoadDataEndian(&skinned, 1, 1);
        NiAVObject* pObject = 0;
        BSLoadGameAVObject(apLoadGameBuffer, pObject, true, true);
        uint32_t nodeCount = 0;
        apLoadGameBuffer->LoadDataEndian(&nodeCount, 4, 4);
        if (pObject) {
            NiNode* pNode = pObject->IsNode();
            if (pNode) {
                BGSDecalNode* pDecalNode = CreateDecalNode(pNode, skinned);
                for (uint32_t i = 0; i < nodeCount; ++i) {
                    NiNode* pChild = new NiNode(0);
                    pChild->SetName(FixedStrings_strSkinnedDecalNode);
                    pDecalNode->AttachChild(pChild, true);
                    ++uiDecalNodeCount;
                }
            }
        }
    }
}
}   // namespace ns_BGSDecalManager_LoadAllDecals
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140182e10  shared/misc/BGSDecalManager.cpp:1329
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BGSDecalEmitter_Update {
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

class TESObjectCELL;
class BGSTextureSet;

extern const __m128 DirectX_g_XMInfinity;   // g_XMInfinity

inline __m128 LoadRow(const NiPoint4& arRow)
{
	const NiPoint4* const& _r0 = &arRow + 0; (void)_r0;
	const NiPoint4* const& _r1 = &arRow + 1; (void)_r1;
	const NiPoint4* const& _r2 = &arRow + 2; (void)_r2;
	const NiPoint4* const& _r3 = &arRow + 3; (void)_r3;
	const NiPoint4* const& _r4 = &arRow + 4; (void)_r4;
	const NiPoint4* const& _r5 = &arRow + 5; (void)_r5;
	const NiPoint4* const& _r6 = &arRow + 6; (void)_r6;
	const NiPoint4* const& _r7 = &arRow + 7; (void)_r7;
	const NiPoint4* const& _r8 = &arRow + 8; (void)_r8;
	const NiPoint4* const& _r9 = &arRow + 9; (void)_r9;
	const NiPoint4* const& _r10 = &arRow + 10; (void)_r10;
	return _mm_load_ps(arRow.m_pt);
}

struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
	AlignedPoint3A() {}
	AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
	AlignedPoint3A(const AlignedPoint3A& pt) { *this = pt; }
	AlignedPoint3A(const __m128& kV) { *reinterpret_cast<__m128*>(this) = kV; }

	void Unitize()
	{
		__m128 vValue = _mm_load_ps(&x);
		__m128 vSquared = _mm_mul_ps(vValue, vValue);
		__m128 vShuffle = _mm_shuffle_ps(vSquared, vSquared, 0x99);
		__m128 vSum = _mm_add_ss(vSquared, vShuffle);
		vShuffle = _mm_shuffle_ps(vShuffle, vShuffle, 0x55);
		vSum = _mm_add_ss(vSum, vShuffle);
		vSum = _mm_shuffle_ps(vSum, vSum, 0);
		__m128 vLength = _mm_sqrt_ps(vSum);
		vValue = _mm_div_ps(vValue, vLength);
		__m128 vZero = _mm_setzero_ps();
		__m128 vNotZero = _mm_cmpneq_ps(vLength, vZero);
		__m128 vNotInf = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
		vValue = _mm_and_ps(vValue, vNotZero);
		vValue = _mm_and_ps(vValue, vNotInf);
		_mm_store_ps(&x, vValue);
	}

	const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { _mm_store_ps(&x, _mm_load_ps(&pt.x)); return *this; }
	AlignedPoint3A operator-() const { AlignedPoint3A r; _mm_store_ps(&r.x, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x))); return r; }
	AlignedPoint3A operator+(const AlignedPoint3A& pt) const { AlignedPoint3A r; _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x))); return r; }
	AlignedPoint3A operator*(float fScalar) const { AlignedPoint3A r; _mm_store_ps(&r.x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(fScalar))); return r; }
};

namespace BSRandom
{
	float Float(float fMin, float fMax);
	float FloatTwoPi();
	int Int(int iMin, int iMax);
}

namespace DecalCaster
{
	enum CUSTOM_PICK
	{
		CUSTOM_PICK_DEFAULT = 0
	};
	unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK ePick, bool bGenerate);
}

class BSUtilities
{
public:
	static void GetRotationZToVectorTranspose(const NiPoint3A& av3Dir, NiMatrix3& arMat);
};

// src: Havok 2014.1.0 SDK, hknpBodyId
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0x7fffffff,
	};

	hknpBodyId() {}
	hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};


// src: Havok 2014.1.0 SDK, hknpBody (the quality at its offset)
struct hknpBody
{
	hkTransform m_transform;          // 0x00
	hkUint32 m_flags;                 // 0x40
	hkUint16 m_materialId;            // 0x44
	hkUint16 m_qualityId;             // 0x46
	const hknpShape* m_shape;         // 0x48
	hkUint64 m_aabbMin;               // 0x50
	hkUint64 m_aabbMax;               // 0x58
	hknpBodyId m_id;                  // 0x60
	hkUint32 m_motionId;              // 0x64
	hkUint64 unknown068;
	hkUint64 unknown070;
	hkUint64 unknown078;
	hkUint64 unknown080;
	hkUint64 unknown088;
};


// src: Havok 2014.1.0 SDK, hknpWorld (the bodies and the thread check at their offsets)
class hknpBSWorld
{
public:
	__forceinline const hknpBody& getBody(hknpBodyId aId)
	{
		m_threadSafetyCheck.acquireReadAccess();
		const hknpBody& rBody = m_bodies[aId.value()];
		m_threadSafetyCheck.releaseReadAccess();
		return rBody;
	}

	hkUint64 unknown000;
	hkUint64 unknown008;
	hkUint64 unknown010;
	hkUint64 unknown018;
	hkArray<hknpBody> m_bodies;       // 0x20
	hkUint64 unknown030[0xcc];
	hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 (bhkWorld: the Havok world at its offset)
class bhkWorld
{
public:
	bool PickObject(class bhkPickData& arPickData);

	hkUint64 unknown000[0xc];
	hknpBSWorld* pWorld;   // 0x60
};

class TESObjectCELL
{
public:
	bhkWorld* GetHavokWorld();
	void AddDecal(class DECAL_CREATION_DATA& arDecalData, bool abForceAdd);
};

class TES
{
public:
	TESObjectCELL* GetCellForPoint(NiPoint3 kPoint);
};

extern TES* tes;

namespace bhkUtilFunctions
{
	NiAVObject* GetAVObjectFromBodyID(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

TESObjectREFR* TESObjectREFR_FindReferenceFor3D(NiAVObject* apObject);   // TESObjectREFR::FindReferenceFor3D

// src: Havok 2014.1.0 SDK, hknpCollisionResult
struct hknpCollisionResult
{
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hkUint16 m_shapeMaterialId;
		hkPadSpu<hkUint32> m_shapeKey;
		hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
		hkPadSpu<hkUint64> m_shapeUserData;
	};

	hknpCollisionResult() { clear(); }

	void clear()
	{
		m_queryType = 0;
		m_position.setZero();
		m_normal.setZero();
		m_hitResult = 0;
		m_fraction = 3.40282e+38f;
		m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
		m_queryBodyInfo.m_shapeKey = 0xffffffff;
		(&m_queryBodyInfo.m_shapeMaterialId)[0] = 0xffff;
		m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_queryBodyInfo.m_shapeUserData = 0;
		m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
		m_hitBodyInfo.m_shapeKey = 0xffffffff;
		m_hitBodyInfo.m_shapeMaterialId = 0xffff;
		m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
		m_hitBodyInfo.m_shapeUserData = 0;
	}

	hkVector4 m_position;
	hkVector4 m_normal;
	hkPadSpu<hkReal> m_fraction;
	BodyInfo m_queryBodyInfo;
	BodyInfo m_hitBodyInfo;
	hkUint32 m_queryType;
	hkPadSpu<hkUint32> m_hitResult;
};

// src: Havok 2014.1.0 SDK, hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	hknpCollisionQueryCollector() : m_hints(0) {}
	virtual ~hknpCollisionQueryCollector() {}
	virtual void reset() = 0;
	virtual void addHit(const hknpCollisionResult& hit) = 0;
	virtual bool hasHit() const = 0;
	virtual int getNumHits() const = 0;
	virtual const hknpCollisionResult* getHits() const = 0;

	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, hknpAllHitsCollector.h
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
	__forceinline hknpAllHitsCollector() { reset(); }
	virtual __forceinline ~hknpAllHitsCollector() { reset(); }

	virtual void reset()
	{
		m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
		m_hits.clear();
	}
	virtual void addHit(const hknpCollisionResult& hit);
	virtual bool hasHit() const { return m_hits.getSize() > 0; }
	virtual int getNumHits() const { return m_hits.getSize(); }
	virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

	hkInplaceArray<hknpCollisionResult, 10> m_hits;
};


class hknpCollisionFilter;
struct hknpCollisionQuery
{
	hknpCollisionFilter* m_filter;                      // 00
	hknpQueryFilterData m_filterData;    // 08
	hkUint8 m_levelOfDetail;             // 18
};

// src: PDB 1.10.155 (struct hknpRayCastQuery: the ray and the flags at their offsets, the size, 0x60)
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hkcdRay m_ray;                       // 20
	hkUint32 m_flags;                    // 50
};

extern float fBS2HkScaleSC_BGSDecalManager;   // the scale from game units to Havok units

// src: PDB 1.10.155 (class bhkPickData: members at their offsets, the size, 0xe0)
class bhkPickData
{
public:
	enum COLLECTOR_TYPE
	{
		COLLECTOR_ALL_HITS = 0,
		COLLECTOR_CLOSEST = 3
	};

	bhkPickData();
	~bhkPickData();

	void SetStartEnd(const NiPoint3& arFrom, const NiPoint3& arTo)
	{
		hkVector4f kstart;
		hkVector4f kend;
		kend.m_quad.m128_f32[0] = arTo.x * fBS2HkScaleSC_BGSDecalManager;
		kend.m_quad.m128_f32[1] = arTo.y * fBS2HkScaleSC_BGSDecalManager;
		kend.m_quad.m128_f32[2] = (&arTo.z)[0] * fBS2HkScaleSC_BGSDecalManager;
		kend.m_quad.m128_f32[3] = 0.0f;
		kstart.m_quad.m128_f32[0] = arFrom.x * fBS2HkScaleSC_BGSDecalManager;
		kstart.m_quad.m128_f32[1] = arFrom.y * fBS2HkScaleSC_BGSDecalManager;
		kstart.m_quad.m128_f32[2] = arFrom.z * fBS2HkScaleSC_BGSDecalManager;
		kstart.m_quad.m128_f32[3] = 0.0f;
		hkcdRay& rray = npCastQuery.m_ray;
		hkVector4f kdir;
		kdir.setSub(kend, kstart);
		hkVector4f kdirection;
		kdirection.setXYZ_W(kdir, hkSimdReal::getConstant<HK_QUADREAL_1>());
		kdirection.zeroIfTrue(kdirection.equalZero());
		hkVector4f kinvDirection;
		kinvDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(kdirection);
		kinvDirection.setInt24W(kdirection.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		rray.m_direction = kdirection;
		rray.m_origin = kstart;
		rray.m_invDirection = kinvDirection;
	}

	hknpRayCastQuery npCastQuery;                  // 00
	hknpCollisionResult npResult;                  // 60
	hkUint64 spCastWorld;                          // c0
	unsigned __int64 CustomCollideLayers;          // c8
	hknpCollisionQueryCollector* pnpCollector;     // d0
	COLLECTOR_TYPE eCollectorType;                 // d8
	bool IncrementPickTime;                        // dc
	bool AllowFailedPicks;                         // dd
	bool bPickFailed;                              // de
};

// the engine's colour: red, green and blue
class NiColor
{
public:
	NiColor(float afR, float afG, float afB) : r(afR), g(afG), b(afB) {}

	float r;
	float g;
	float b;
};

// src: PC_PDB_2019 (DECAL_CREATION_DATA: members at their offsets, the out-of-line constructor)
class DECAL_CREATION_DATA
{
public:
	DECAL_CREATION_DATA();

	NiMatrix3 kProjection;                  // 0x00
	AlignedPoint3A pOrigin;                      // 0x30
	AlignedPoint3A pDirection;                   // 0x40
	AlignedPoint3A pSurfaceNormal;               // 0x50
	unsigned int hObjRefr;                  // 0x60
	NiPointer<NiAVObject> spAVObj;          // 0x68
	NiAVObject* pClone;                     // 0x70
	BGSTextureSet* pTexSet;                 // 0x78
	BGSTextureSet* pTexSet2;                // 0x80
	int iIndex;                             // 0x88
	float fDecalWidth;                      // 0x8c
	float fDecalHeight;                     // 0x90
	float fDecalDepth;                      // 0x94
	TESObjectCELL* pParentCell;             // 0x98
	float fParallaxOcclusionScale;          // 0xa0
	NiAVObject* pSkinnedDecalNode;          // 0xa8
	float fSpecular;                        // 0xb0
	float fDecalEpsilon;                    // 0xb4
	float fPlacementRadius;                 // 0xb8
	NiColor kVertexColor;                   // 0xbc
	int iBodyParts;                         // 0xc8
	unsigned char cSubTex;                  // 0xcc
	bool bPermanent;                        // 0xcd
	bool bParallaxOcclusionShadows;         // 0xce
	bool bAlphaTesting;                     // 0xcf
	bool bAlphaBlending;                    // 0xd0
	bool bMultiplicativeBlending;           // 0xd1
	unsigned char ucParallaxOcclusionMaxPasses;   // 0xd2
	bool bModelSpace;                       // 0xd3
	bool bForceFade;                        // 0xd4
	bool bTwoSided;                         // 0xd5
	bool bPreprocessed;                     // 0xd6
	bool bManualSaveLoad;                   // 0xd7
	unsigned int uiSceneGraphIndex;         // 0xd8
	float fDecalLifetime;                   // 0xdc
	bool bDynamic;                          // 0xe0
};

class BGSDecalManager
{
public:
	static bool IsValidDecalImpact(TESObjectREFR* apReference);
};

// src: PC_PDB_2019 (DecalData: the sizes, the parallax values, the flags and the colour)
struct DecalData
{
	float fDecalMinWidth;                 // 0x00
	float fDecalMaxWidth;                 // 0x04
	float fDecalMinHeight;                // 0x08
	float fDecalMaxHeight;                // 0x0c
	float fDepth;                         // 0x10
	float fShininess;                     // 0x14
	float fParallaxScale;                 // 0x18
	unsigned char cParallaxPasses;        // 0x1c
	unsigned char cFlags;                 // 0x1d
	unsigned char unknown01E;
	unsigned char unknown01F;
	unsigned char ucColorR;               // 0x20
	unsigned char ucColorG;               // 0x21
	unsigned char ucColorB;               // 0x22
};

// src: PC_PDB_2019 (BGSImpactData: Data, the texture sets and DData at their offsets)
class BGSImpactData
{
public:
	hkUint64 unknown000[0xa];
	float fEffectDuration;                // 0x50
	unsigned int eOrient;                 // 0x54
	float fAngleThreshold;                // 0x58
	float fPlacementRadius;               // 0x5c
	hkUint64 unknown060;
	BGSTextureSet* pDecalTextureSet;      // 0x68
	BGSTextureSet* pDecalTextureSet2;     // 0x70
	hkUint64 unknown078[4];
	DecalData DData;                      // 0x98
};

// src: PC_PDB_2019 (NiAVObject: the world transform at its offset)
class NiAVObject
{
public:
	hkUint64 unknown000[0xe];
	NiMatrix3 kWorldRotate;               // 0x70
	NiPoint3 kWorldTranslate;             // 0xa0
	float m_kWorld_m_fScale;                    // 0xac
};

// src: PC_PDB_2019 (BSTempEffect: the lifetime, the cell and the age; BSTempEffectParticle: the particle object)
class BSTempEffectParticle : public NiRefObject
{
public:
	float fLifetime;                      // 0x10
	TESObjectCELL* pParentCell;           // 0x18
	float fAge;                           // 0x20
	bool bInitialized;                    // 0x24
	unsigned int uiEffectID;              // 0x28
	NiAVObject* spParticleObject;    // 0x30
};

class BGSDecalEmitter
{
public:
	int iDecalsToEmit;
	bool bFinished;
	BGSImpactData* pDecalImpactData;
	NiPointer<BSTempEffectParticle> spParticleData;

	void Update();
};

struct DecalCountHolder
{
	hkUint64 unknown000[0x3c];
	unsigned int uiCount;                 // 0x1e0
};

extern DecalCountHolder* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern SettingT<GameSettingCollection> fSprayDecalsDistance;
extern SettingT<GameSettingCollection> fSprayDecalsGravity;
extern AlignedPoint3A vHk2BSScaleSC_BGSDecalManager;   // the scale from Havok units to game units
extern unsigned __int64 customDecalLayerCollision_BGSDecalManager;
extern unsigned int S20_BGSDecalManager;

inline void MakeZRotation(NiMatrix3& arMatrix, float afAngle)
{
	float fSin;
	float fCos;
	DirectX::XMScalarSinCos(&fSin, &fCos, -afAngle);
	__m128 vSin = _mm_set_ss(fSin);
	__m128 vCos = _mm_set_ss(fCos);
	vCos = _mm_unpacklo_ps(vCos, vSin);
	DirectX::XMMATRIX kRotation;
	kRotation.r[0] = vCos;
	vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
	vCos = _mm_mul_ps(vCos, DirectX::g_XMNegateX);
	kRotation.r[1] = vCos;
	_mm_store_ps(arMatrix.m_pEntry[0].m_pt, kRotation.r[0]);
	_mm_store_ps(arMatrix.m_pEntry[1].m_pt, kRotation.r[1]);
	_mm_store_ps(arMatrix.m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}

inline NiMatrix3 MulMatrix3(const NiMatrix3& arA, const NiMatrix3& arB)
{
	__m128 kR0 = LoadRow(arA.m_pEntry[0]);
	__m128 kR1 = LoadRow(arA.m_pEntry[1]);
	__m128 kR2 = LoadRow(arA.m_pEntry[2]);
	NiMatrix3 kRes;
	__m128 w = LoadRow(arB.m_pEntry[0]);
	__m128 x = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x00), kR0);
	__m128 y = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), kR1);
	__m128 z = _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), kR2);
	w = LoadRow(arB.m_pEntry[1]);
	_mm_store_ps(kRes.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
	x = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x00), kR0);
	y = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), kR1);
	z = _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), kR2);
	_mm_store_ps(kRes.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
	w = LoadRow(arB.m_pEntry[2]);
	x = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x00), kR0);
	y = _mm_mul_ps(_mm_shuffle_ps(w, w, 0x55), kR1);
	z = _mm_mul_ps(_mm_shuffle_ps(w, w, 0xaa), kR2);
	_mm_store_ps(kRes.m_pEntry[2].m_pt, _mm_add_ps(_mm_add_ps(y, x), z));
	return kRes;
}

// src: PC_PDB_2019 0x140182e10
void BGSDecalEmitter::Update()
{
	BGSTextureSet* pTexSet = pDecalImpactData ? pDecalImpactData->pDecalTextureSet : 0;
	if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->uiCount > 0 || !pTexSet)
		return;
	if (spParticleData->pParentCell && spParticleData->spParticleObject && iDecalsToEmit > 0 && pDecalImpactData &&
		spParticleData->fAge <= spParticleData->fLifetime)
	{
		AlignedPoint3A dir(LoadRow(spParticleData->spParticleObject->kWorldRotate.m_pEntry[2]));
		dir.Unitize();
		AlignedPoint3A origin = spParticleData->spParticleObject->kWorldTranslate;

		float fSize = BSRandom::Float(pDecalImpactData->DData.fDecalMinWidth, pDecalImpactData->DData.fDecalMaxWidth);

		TESObjectCELL* pCell = spParticleData->pParentCell;
		bhkWorld* pWorld = pCell ? pCell->GetHavokWorld() : 0;

		bhkPickData pd;
		if (pWorld)
		{
			AlignedPoint3A to = dir * fSprayDecalsDistance.Float() + origin;
			to.x += BSRandom::Float(-20.0f, 20.0f);
			to.y += BSRandom::Float(-20.0f, 20.0f);
			float fRandZ = BSRandom::Float(-20.0f, 20.0f);
			float fZ = fRandZ + to.z;
			float fDrop = -(spParticleData->fAge / spParticleData->fLifetime * fSprayDecalsGravity.Float());
			to.z = fDrop + fZ;

			pd.npCastQuery.m_filterData.m_collisionFilterInfo = 0x60000;
			pd.SetStartEnd(origin, to);
			hknpAllHitsCollector collector;
			pd.pnpCollector = &collector;
			pd.eCollectorType = bhkPickData::COLLECTOR_ALL_HITS;

			if ((S20_BGSDecalManager & 1) == 0)
			{
				S20_BGSDecalManager |= 1;
				customDecalLayerCollision_BGSDecalManager = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_DEFAULT, true);
			}
			pd.CustomCollideLayers = customDecalLayerCollision_BGSDecalManager;

			pWorld->PickObject(pd);

			bool bDecalAdded = false;
			unsigned int uiNumHits = collector.getNumHits();
			for (unsigned int i = 0; !bDecalAdded && i < uiNumHits; ++i)
			{
				const hknpCollisionResult& rHit = collector.getHits()[i];
				hknpBSWorld* pHkWorld = pWorld->pWorld;
				const hknpBody& rBody = pHkWorld->getBody(rHit.m_hitBodyInfo.m_bodyId);

				AlignedPoint3A hitpos(_mm_mul_ps(rHit.m_position.m_quad, vHk2BSScaleSC_BGSDecalManager));
				AlignedPoint3A hitnormal(rHit.m_normal.m_quad);
				bool bIsCharacter = (rBody.m_qualityId == 1 || (&rBody.m_qualityId)[0] == 7);

				NiPointer<TESObjectREFR> spReference = TESObjectREFR_FindReferenceFor3D(bhkUtilFunctions::GetAVObjectFromBodyID(*pWorld->pWorld, rHit.m_hitBodyInfo.m_bodyId));

				if (!bIsCharacter && (!spReference || !BGSDecalManager::IsValidDecalImpact(spReference)))
					continue;
				NiMatrix3 rot;
				BSUtilities::GetRotationZToVectorTranspose(-hitnormal, rot);

				NiMatrix3 kzrot;
				MakeZRotation(kzrot, BSRandom::FloatTwoPi());
				rot = MulMatrix3(rot, kzrot);

				int iSubTex = BSRandom::Int(0, 4);

				TESObjectCELL* pHitCell = tes->GetCellForPoint(hitpos);

				DECAL_CREATION_DATA data;
				data.fDecalWidth = fSize;
				data.fDecalHeight = fSize;
				data.kProjection = rot;
				data.pOrigin = hitpos;
				data.fDecalDepth = 48.0f;
				data.pDirection = -hitnormal;
				data.pSurfaceNormal = hitnormal;
				data.cSubTex = (pDecalImpactData->DData.cFlags & 8) ? 0xff : static_cast<unsigned char>(iSubTex);
				data.spAVObj = 0;
				data.pTexSet = pTexSet;
				data.pTexSet2 = pDecalImpactData->pDecalTextureSet2;
				data.bParallaxOcclusionShadows = pDecalImpactData->DData.cFlags & 1;
				data.fParallaxOcclusionScale = pDecalImpactData->DData.fParallaxScale;
				data.ucParallaxOcclusionMaxPasses = pDecalImpactData->DData.cParallaxPasses;
				data.bAlphaTesting = (pDecalImpactData->DData.cFlags >> 2) & 1;
				data.bAlphaBlending = (pDecalImpactData->DData.cFlags >> 1) & 1;
				data.bMultiplicativeBlending = (pDecalImpactData->DData.cFlags >> 4) & 1;
				data.fSpecular = pDecalImpactData->DData.fShininess;
				data.fDecalEpsilon = pDecalImpactData->fAngleThreshold;
				data.fPlacementRadius = pDecalImpactData->fPlacementRadius;
				data.kVertexColor = NiColor(pDecalImpactData->DData.ucColorR * (1.0f / 255.0f), pDecalImpactData->DData.ucColorG * (1.0f / 255.0f),
					(&pDecalImpactData->DData.ucColorB)[0] * (1.0f / 255.0f));

				pHitCell->AddDecal(data, false);

				bDecalAdded = true;
			}
			if (bDecalAdded)
				--iDecalsToEmit;
		}
	}
	else
	{
		bFinished = true;
	}
}
}   // namespace ns_BGSDecalEmitter_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x140183be0  shared/misc/BGSDecalManager.cpp:1293
namespace ns_BGSDecalManager_lambda_b048149b_operator_call {
extern long NiRefObject_ms_uiObjects;
extern const void* BSTempEffectScreenSpaceDecal_ms_RTTI;



struct __declspec(align(16)) NiMatrix3
{
    NiPoint3A row0;
    NiPoint3A row1;
    NiPoint3A row2;
};



class BSMultiBoundShape : public NiRefObject
{
public:
    enum BSMBIntersectResult
    {
        kNoIntersect = 0
    };

    uint32_t m_eCullResult;
    uint32_t m_pad14;
    uint64_t m_pad18;

    BSMultiBoundShape();
    virtual ~BSMultiBoundShape() {}
};

class BSMultiBoundOBB : public BSMultiBoundShape
{
public:
    NiPoint3A m_kCenter;
    NiPoint3A m_kSize;
    NiMatrix3 m_kRotation;

    BSMultiBoundOBB(const NiPoint3& center, const NiPoint3& size, const NiMatrix3& rotation)
    {
        m_kCenter.x = center.x;
        m_kCenter.y = center.y;
        m_kCenter.z = center.z;
        m_kSize.x = size.x;
        m_kSize.y = size.y;
        m_kSize.z = size.z;
        m_kRotation = rotation;
    }

    virtual ~BSMultiBoundOBB() {}
    virtual BSMBIntersectResult CheckBound(const BSMultiBound& bound) const;
    virtual BSMBIntersectResult CheckBound(const NiBound& bound) const;
};

struct __declspec(align(16)) BSDFDecal
{
    void* vftable;
    uint64_t refCount;
    uint64_t textureSlot0;
    uint64_t textureSlot1;
    uint64_t textureSlot2;
    uint64_t textureSlot3;
    uint64_t textureSlot4;
    uint64_t textureSlot5;
    uint64_t textureSlot6;
    uint64_t textureSlot7;
    uint64_t decalFlags;
    uint64_t decalState;
    void* spDynamicObject;
    void* pMultiBound;
    NiMatrix3 kProjection;
    NiPoint3 kOrigin;
    float originPad;
    float fDecalWidth;
    float fDecalHeight;
    float fDecalDepth;
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;

    uint64_t refCount;
    uint64_t lifetime;
    uint64_t cellPtr;
    uint64_t ageAndState;
    uint64_t flags;
    uint64_t ownerData;
    BSDFDecal* spDecal;
};


namespace BSContainer
{
    enum ForEachResult
    {
        kAbort = 0,
        kContinue = 1
    };
}

struct DecalRemoveFunctor
{
    const BSMultiBound* pMultiBound;
    const NiAVObject* pObject;

    BSContainer::ForEachResult BGSDecalManager_lambda_b048149b_operator_call(BSTempEffect* peffect, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140183be0
BSContainer::ForEachResult DecalRemoveFunctor::BGSDecalManager_lambda_b048149b_operator_call(BSTempEffect* peffect, bool& abRemove) const
{
    if (peffect && peffect->GetRTTI() == &BSTempEffectScreenSpaceDecal_ms_RTTI)
    {
        BSDFDecal* decal = peffect->spDecal;
        if (decal && !decal->spDynamicObject)
        {
            BSMultiBoundOBB decalObb(
                decal->kOrigin,
                NiPoint3(decal->fDecalWidth * 0.5f, decal->fDecalHeight * 0.5f, decal->fDecalDepth * 0.5f),
                decal->kProjection);

            BSMultiBoundShape::BSMBIntersectResult res;
            if (pMultiBound)
                res = decalObb.CheckBound(*pMultiBound);
            else
                res = decalObb.CheckBound(pObject->m_kWorldBound);

            if (res != BSMultiBoundShape::kNoIntersect)
                abRemove = true;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSDecalManager_lambda_b048149b_operator_call

// @f4 0x140184280  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BGSDecalNode {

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

    void Remove(uint32_t auiIndex, uint32_t auiCount);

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
        iterator curr = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*curr, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }

};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void DetachChild(NiAVObject* apChild);

    char pad10[0x18];
    NiNode* pParent;
};

class NiNode : public NiAVObject
{
};

class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);
    bool UpdateGeomArray(unsigned int auiFlags);

    char pad30[0xd8];
    unsigned long long uiFlags;
};


class BGSDecalNode : public NiNode
{
public:
    void RemoveTempDecals(bool abForce);   // BGSDecalNode::RemoveFromDecalList (no decorated name in the shared map)

    char pad30[0x110];
    BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator> DecalA;
};

namespace
{
// Detaches a temporary decal node that has no decals left (src: PC_PDB_2019 functor name; body from the game's code).
struct RemoveTempDecalNodeFunctor
{
    BSContainer::ForEachResult operator()(NiPointer<BGSDecalNode>& arspNode, bool& abShouldDelete) const
    {
        if (arspNode)
        {
            if (arspNode->pParent)
            {
                arspNode->RemoveTempDecals(false);
                if (arspNode->DecalA.size == 0)
                {
                    NiPointer<BSFadeNode> spFadeNode(BSFadeNode::FindParentFadeNode(arspNode));
                    arspNode->pParent->DetachChild(arspNode);
                    if (spFadeNode)
                    {
                        spFadeNode->uiFlags &= ~0x40000000ull;
                        spFadeNode->UpdateGeomArray(0xFFFFFFFF);
                    }
                    abShouldDelete = true;
                }
            }
            else
            {
                abShouldDelete = true;
            }
        }
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x140184280
template void BSTArray<NiPointer<BGSDecalNode>, BSTArrayHeapAllocator>::ConditionalRemove<const RemoveTempDecalNodeFunctor>(
    const RemoveTempDecalNodeFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_BGSDecalNode

// @f4 0x140184460  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_1a4c5243 {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};


template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" char BSTempEffectScreenSpaceDecal_ms_RTTI[];   // the RTTI object of the decal temp effect

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The decal manager's lambda: flags decal temp effects owned by the given cell.
struct RemoveDecalsInCell
{
    TESObjectCELL* const& rpCell;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
    {
        BSTempEffect* pEffect = arEffect.m_pObject;
        if (pEffect && pEffect->GetRTTI() == reinterpret_cast<const NiRTTI*>(BSTempEffectScreenSpaceDecal_ms_RTTI) && pEffect->pCell == rpCell)
            abRemove = true;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void BSTArray_ConditionalRemove_lambda_1a4c5243(const Predicate&, bool);
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<lambda_1a4c5243953402da975abf251f5e1129> (same body as 0x140184bd0)
// src: PC_PDB_2019 0x140184460
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove_lambda_1a4c5243(
    const RemoveDecalsInCell& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_1a4c5243

// @f4 0x1401845f0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_5b5d2d1a {
// BSTArray<BGSDecalEmitter*,BSTArrayHeapAllocator>::ConditionalRemove over the cell test of
// BGSDecalManager::RemoveAllDecalsFromCell: every emitter whose particle effect belongs to the cell
// being unloaded loses its back pointer, is deleted, and is dropped from the array.
// src: PC_PDB_2019 0x1401845f0


class TESObjectCELL;
class BGSImpactData;
class BGSDecalEmitter;
class BGSParticleObjectCloneTask;


// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pPrevious = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};



class NiNode : public NiAVObject {
};




// src: PC_PDB_2019 BSTempEffect
class BSTempEffect : public NiObject {
public:
    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    uint32_t uiEffectID;
};

// src: PC_PDB_2019 BSTempEffectParticle
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    uint32_t uiFlags;
    NiPointer<NiAVObject> spFollowObject;
    NiTransform kFollowOffset;
    BGSImpactData* pDecalImpactData;
    BGSDecalEmitter* pDecalEmitter;
    BSSoundHandle Sound1;
    BSSoundHandle Sound2;
};

// src: PC_PDB_2019 BGSDecalEmitter
class BGSDecalEmitter {
public:
    ~BGSDecalEmitter() { spParticleData = 0; }

    int iDecalsToEmit;
    bool bFinished;
    BGSImpactData* pDecalImpactData;
    NiPointer<BSTempEffectParticle> spParticleData;
};

// The game's allocator singleton: its buffer and the fence its initialisation state is read from.
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
    friend struct DecalEmitterCellTest;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// The predicate of BGSDecalManager::RemoveAllDecalsFromCell over its emitter array: the cell is held by
// reference, as the captured parameter.  src: BGSDecalManager_lambda_5b5d2d1a_operator_call (the predicate's own out-of-line body)
struct DecalEmitterCellTest {
    BSContainer::ForEachResult operator()(BGSDecalEmitter* apEmitter, bool& abRemove) const
    {
        if (apEmitter != 0) {
            BSTempEffectParticle* pParticle = apEmitter->spParticleData.m_pObject;
            if (pParticle != 0 && pParticle->pCell == pCell) {
                pParticle->pDecalEmitter = 0;
                apEmitter->~BGSDecalEmitter();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(apEmitter, false);
                abRemove = true;
            }
        }
        return BSContainer::kContinue;
    }

    TESObjectCELL*& pCell;
};

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() {}
    BSTArrayIterator(T* apItem) : m_pItem(apItem) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& aOther) const { return m_pItem != aOther.m_pItem; }
    T& operator*() const { return *m_pItem; }
    BSTArrayIterator& operator++()
    {
        ++m_pItem;
        return *this;
    }

    T* m_pItem;
};

// The engine's dynamic array over the shared base types.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> Iterator;

    Iterator QItemPtr(uint32_t auiIndex)
    {
        if (size == 0)
            return Iterator(0);
        return Iterator(static_cast<T*>(this->data) + auiIndex);
    }
    Iterator QBegin() { return QItemPtr(0); }
    Iterator QEnd() { return QItemPtr(size); }

    void Clear(bool abFreeMemory)
    {
        if (this->data != 0) {
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    void Remove(const Iterator& arPos, uint32_t auiCount, Iterator& arNext)
    {
        uint32_t auiIndex = static_cast<uint32_t>(arPos.m_pItem - static_cast<T*>(this->data));
        if (size == auiCount) {
            Clear(false);
        } else {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
        if (size == 0)
            arNext.m_pItem = 0;
        else
            arNext.m_pItem = static_cast<T*>(this->data) + auiIndex;
    }

    void RemoveFast(const Iterator& arPos, uint32_t auiCount, Iterator& arNext)
    {
        uint32_t auiIndex = static_cast<uint32_t>(arPos.m_pItem - static_cast<T*>(this->data));
        uint32_t uiMove = auiCount;
        if (size - auiIndex - auiCount < uiMove)
            uiMove = size - auiIndex - auiCount;
        MoveItems(this->data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
        if (size == 0)
            arNext.m_pItem = 0;
        else
            arNext.m_pItem = static_cast<T*>(this->data) + auiIndex;
    }

    struct Cur {
        Cur(const Iterator& aStart) : it(aStart) {}
        Iterator it;
    };

    struct Next {
        Iterator fast;
        Iterator ordered;
    };

    void ConditionalRemove(const DecalEmitterCellTest& aFunctor, bool abRemoveFast);
};

template <class T, class Allocator>
void BSTArray<T, Allocator>::ConditionalRemove(const DecalEmitterCellTest& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    typename BSTArray<T, Allocator>::Cur curr(QBegin());
    typename BSTArray<T, Allocator>::Next kNext;
    bool bRemove = false;
    while (curr.it != QEnd() && eResult == BSContainer::kContinue) {
        bRemove = false;
        eResult = aFunctor(*curr.it, bRemove);
        if (bRemove) {
            if (abRemoveFast) {
                RemoveFast(curr.it, 1, kNext.fast);
                curr.it = kNext.fast;
            } else {
                Remove(curr.it, 1, kNext.ordered);
                curr.it = kNext.ordered;
            }
        } else {
            ++curr.it;
        }
    }
}

template void BSTArray<BGSDecalEmitter*, BSTArrayHeapAllocator>::ConditionalRemove(
    const DecalEmitterCellTest& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_5b5d2d1a

// @f4 0x140184a00  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_b048149b {
// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove, Remove and
// the lambda's operator() are from the symbols).
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}




// The engine's array template; its iterator has a destructor (the loop test keeps a flag for the end() temporary).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        ~iterator() {}
        // Guess: the assignment operator is assumed to test for self-assignment.
        iterator& operator=(const iterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
        bool operator!=(const iterator& aRhs) const { return pEntry != aRhs.pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
    iterator IteratorAt(uint32_t auiIndex) { if (size == 0) return iterator(0); return iterator(GetData() + auiIndex); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Destroys the entry and fills its place with the last one.
    void RemoveFast(uint32_t auiIndex)
    {
        uint32_t uiCount = 1;
        uint32_t uiAfter = size - auiIndex - 1;
        if (uiAfter < uiCount)
            uiCount = uiAfter;
        GetData()[auiIndex].~T();
        MoveItems(this->data, auiIndex, size - uiCount, uiCount, sizeof(T));
        --size;
    }

    iterator RemoveFast(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        RemoveFast(uiIndex);
        return IteratorAt(uiIndex);
    }

    iterator RemoveAt(iterator aIter)
    {
        uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - GetData());
        Remove(uiIndex, 1);
        return IteratorAt(uiIndex);
    }

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);
};

// Stands in for the decal manager's lambda (its type has no source name); its operator() is not inlined here.
struct DecalRemoveTest;
BSContainer::ForEachResult BGSDecalManager_lambda_b048149b_operator_call(const DecalRemoveTest* apThis, BSTempEffect* apEffect, bool& abRemove);

struct DecalRemoveTest
{
    BSContainer::ForEachResult operator()(BSTempEffect* apEffect, bool& abRemove) const { return BGSDecalManager_lambda_b048149b_operator_call(this, apEffect, abRemove); }
};

// src: PC_PDB_2019 0x140184a00
template <class T, class Allocator>
template <class Functor>
void BSTArray<T, Allocator>::ConditionalRemove(const Functor& aFunctor, bool abRemoveFast)
{
    iterator curr = begin();
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (curr != end() && eResult == BSContainer::Continue)
    {
        // Guess: the raw pointer is read into a local before the flag is cleared; the original line is not known.
        BSTempEffect* pItem = *curr;
        bool bshouldDelete = false;
        eResult = aFunctor(pItem, bshouldDelete);
        if (bshouldDelete)
        {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        }
        else
        {
            ++curr;
        }
    }
}

template void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::ConditionalRemove<DecalRemoveTest>(const DecalRemoveTest& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_b048149b

// @f4 0x140184bd0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_c8617226 {
class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
struct bhkBlendCollisionObject;
struct bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
struct bhkNiCollisionObject;
struct bhkRigidBody;

class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual NiRTTI const * GetRTTI() const;
    virtual NiNode const * IsNode() const;
    virtual NiNode * IsNode();
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess & __formal);
    virtual void LinkObject(NiStream & __formal);
    virtual void unresolved_vfunc_28();
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream & __formal);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream & __formal);
    virtual NiRTTI const * GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup * __formal);
    virtual NiObjectGroup * GetGroup() const;
    virtual NiControllerManager * IsNiControllerManager();
    virtual void unresolved_vfunc_39();
};
class TESObjectCELL;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
enum TEMP_EFFECT_TYPE { TEMP_EFFECT_PARTICLE = 4 };

// src: PC_PDB_2019 0x140f15030
class BSTempEffect : public NiObject {
public:
    virtual void Initialize();
    virtual void Attach();
    virtual void Detach();
    virtual bool Update(float);
    virtual NiAVObject* Get3D() const;
    virtual bool GetManagerHandlesSaveLoad() const;
    virtual bool GetClearWhenCellIsUnloaded() const;
    virtual TEMP_EFFECT_TYPE GetType() const;

    float fLifetime;
    TESObjectCELL* pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
};


template<class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object) : m_pObject(object) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

class BGSParticleObjectCloneTask;
class BSTempEffectParticle : public BSTempEffect {
public:
    NiPointer<NiAVObject> spParticleObject;
    NiPointer<BGSParticleObjectCloneTask> spCloneTask;
    void* ModelHandle;
    NiPointer<NiNode> spParentNode;
    NiMatrix3 Rotation;
    NiPoint3 Position;
    float fScale;
    unsigned uiFlags;
    NiPointer<NiAVObject> spFollowObject;
};

extern "C" char BSTempEffectScreenSpaceDecal_ms_RTTI[];   // the RTTI object of the decal temp effect

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The decal manager's lambda: flags decal temp effects owned by the given cell.
struct RemoveDecalsInCell
{
    TESObjectCELL* const& rpCell;
    BSContainer::ForEachResult operator()(const NiPointer<BSTempEffect>& arEffect, bool& abRemove) const
    {
        BSTempEffect* pEffect = arEffect.m_pObject;
        if (pEffect && pEffect->GetRTTI() == reinterpret_cast<const NiRTTI*>(BSTempEffectScreenSpaceDecal_ms_RTTI) && pEffect->pCell == rpCell)
            abRemove = true;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    // src: PDB 1.10.155, destructor at 0x140185e50
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    // src: PDB 1.10.155, destructor at 0x140185e80
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* buffer() { return static_cast<T*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count);
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        buffer()[index].~T();
        MoveItems(data, index, size - count, count, sizeof(T));
        --size;
        return at(index);
    }
    template<class Predicate> void BSTArray_ConditionalRemove_lambda_c8617226(const Predicate&, bool);
};

// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ConditionalRemove<lambda_c8617226e8860518f994fb8>
// src: PC_PDB_2019 0x140184bd0
template<> template<>
void BSTArray<NiPointer<BSTempEffect>, BSTArrayHeapAllocator>::BSTArray_ConditionalRemove_lambda_c8617226(
    const RemoveDecalsInCell& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_c8617226

// @f4 0x140184dc0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSDecalEmitter {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
    static void UpdateInitState(char*,unsigned int*);
public:
    static MemoryManager& GetSingleton(){if(MemoryManager_Instance_uiinitFence!=2)UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer),&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer;}
    void Deallocate(void*,bool);
};
class BGSDecalEmitter {
public:
    int iDecalsToEmit;bool bFinished;BGSImpactData* pDecalImpactData;NiPointer<BSTempEffectParticle> spParticleData;
    ~BGSDecalEmitter(){spParticleData=0;}
    static void operator delete(void* memory){MemoryManager::GetSingleton().Deallocate(memory,false);}
};
namespace BSContainer {
    enum ForEachResult { Stop,Continue };
    template<class T> struct ArrayElementDeleter {ForEachResult operator()(T*& element){delete element;return Continue;}};
}
template<class T> class BSTArrayConstIterator {
protected: const T* pCurrent;
public:
    explicit BSTArrayConstIterator(const T* value=0):pCurrent(value){}
    BSTArrayConstIterator(const BSTArrayConstIterator& other):pCurrent(other.pCurrent){}
    ~BSTArrayConstIterator() {}
    const T& operator*()const{return *pCurrent;}
    BSTArrayConstIterator& operator++(){++pCurrent;return *this;}
    bool operator!=(const T* last)const{return pCurrent!=last;}
};
template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* value=0):BSTArrayConstIterator<T>(value){}
    BSTArrayIterator(const BSTArrayIterator& other):BSTArrayConstIterator<T>(other){}
    ~BSTArrayIterator() {}
    T& operator*()const{return const_cast<T&>(*this->pCurrent);}
    BSTArrayIterator& operator++(){++this->pCurrent;return *this;}
};
namespace BSContainer {
template<class Iterator,class End,class Functor> ForEachResult ForEach(Iterator& current,const End& end,Functor& functor) {
    for(;current!=end;++current) if(functor(*current)==Stop)return Stop;
    return Continue;
}
}
template<class T,class Allocator> class BSTArray : public Allocator,public BSTArrayBase {
public:
    BSTArrayIterator<T> begin(){return BSTArrayIterator<T>(size==0?0:static_cast<T*>(data));}
    T* EndPointer(){if(size==0)return 0;return static_cast<T*>(data)+size;}
    template<class Functor> BSContainer::ForEachResult ForEach(Functor& functor);
};
// src: PC_PDB_2019 0x140184dc0
template<> template<> BSContainer::ForEachResult BSTArray<BGSDecalEmitter*,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSDecalEmitter> >(BSContainer::ArrayElementDeleter<BGSDecalEmitter>& functor) {
    auto current=begin();
    const auto last=EndPointer();
    return BSContainer::ForEach(current,last,functor);
}
}   // namespace ns_BSTArray_ForEach_BGSDecalEmitter

// @f4 0x140187a00  shared/misc/BGSDecalManager.cpp:263
namespace ns_BSTempEffectScreenSpaceDecal_LoadGame {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class TESObjectCELL : public TESForm {};
class BGSLoadGameBuffer {
public:
    virtual ~BGSLoadGameBuffer();
    virtual unsigned char GetVersion() const;
    bool LoadFormID(unsigned &);
    void LoadDataEndian(void *, unsigned, unsigned);
    void LoadData(NiMatrix3 *, unsigned);
    void LoadData(NiPoint3A *, unsigned);
    template<class T> void Read(T &data) { LoadDataEndian(&data, sizeof(T), sizeof(T)); }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool BSLoadGameAVObject(BGSLoadGameBuffer *, NiAVObject *&, bool, bool);
template<class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer(T *p = 0) : m_pObject(p) { if (p) p->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    void operator=(T *p) {
        T *old = m_pObject;
        if (old != p) {
            if (p) p->IncRefCount();
            m_pObject = p;
            if (old) old->DecRefCount();
        }
    }
    T *operator->() const { return m_pObject; }
};

struct BSSafeSleep {
    unsigned uiCount;
    BSSafeSleep() : uiCount(0) {}
    void Wait() {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else
            Sleep(1);
    }
};
struct BSSimpleSpinLock {
    volatile long iLock;
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&iLock, 1, 0))
            sleeper.Wait();
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }
};
struct BSSimpleAutoLock {
    BSSimpleSpinLock *pLock;
    BSSimpleAutoLock(BSSimpleSpinLock &arLock) : pLock(&arLock) { pLock->Lock(); }
    ~BSSimpleAutoLock() {
        if (pLock)
            pLock->Unlock();
    }
};
namespace BSTextureDB { struct DBTraits; }
namespace BSResource {
struct EntryBase { unsigned ids[3]; unsigned state; void *data; EntryBase *pNext; };
class EntryDBBaseUtil { public: static bool ReleaseEntryAction(EntryBase *); };
template<class T> class EntryDB;
template<class T, class DB> struct EntryDBTraits { struct CArgs; };
template<class T, class Args> class Entry : public EntryBase {};
typedef EntryDB<BSTextureDB::DBTraits> TextureDB;
typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits,TextureDB>::CArgs> TextureEntry;
struct EntryQueue {
    BSSimpleSpinLock Lock;
    EntryBase *pHead, **ppTail;
    void push(EntryBase *entry) {
        BSSimpleAutoLock guard(Lock);
        *ppTail = entry;
        ppTail = &entry->pNext;
    }
};
template<> class EntryDB<BSTextureDB::DBTraits> {
public:
    char cache[0x22700];
    EntryQueue releaseQueue[64];
    volatile unsigned step;
    void pushAbsolute(EntryBase *entry, unsigned index) { releaseQueue[index % 64].push(entry); }
    void release(EntryBase *entry) { pushAbsolute(entry, step + 63); }
};
}
extern BSResource::TextureDB *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
namespace BSResource {
template<class T, class DB> class RHandleType {
public:
    T *pEntry;
    RHandleType() : pEntry(0) {}
    ~RHandleType() {
        T *entry = pEntry;
        if (entry) {
            DB *db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(entry))
                db->release(entry);
        }
    }
};
typedef RHandleType<TextureEntry,TextureDB> TextureHandle;
struct FileID { unsigned file, ext; FileID(unsigned, unsigned); };
struct ID : FileID {
    unsigned dir;
    ID(unsigned d, unsigned f, unsigned e) : FileID(f,e), dir(d) {}
};
}
extern int BSTextureDB_Request_ID(const BSResource::ID &, BSResource::TextureHandle &, bool, unsigned, unsigned, bool, bool, bool);
namespace BSDeferredDecal {
class BSDFDecal : public NiRefObject {
public:
    BSResource::TextureHandle hTextureHandles[10];
    NiPointer<NiAVObject> spDynamicObject;
    void *pMultibound;
    NiMatrix3 kProjection;
    NiPoint3A kOrigin;
    float fDecalWidth, fDecalHeight, fDecalDepth, fParallaxOcclusionScale, fAlpha;
    unsigned short uiStencilRef;
    unsigned char ucSubTex, maxParralaxOcclusionSteps;
    bool bMultiplicative, bUseGBufferNormals, bIsFirstInstance, bIntersectFrustrum, bParallaxOcclusionShadows;
    static void *operator new(size_t size) { return MemoryManager::Instance().Allocate(size,16,true); }
    BSDFDecal(const NiPoint3 &, const NiMatrix3 &, float, float, float,
              BSResource::TextureHandle *const, unsigned char, unsigned short, NiAVObject *,
              float, bool, unsigned char);
};
}
class ShadowSceneNode { public: void AddDecal(BSDeferredDecal::BSDFDecal *); };
extern ShadowSceneNode *BSShaderManager_St;
class BSTempEffect : public NiRefObject {
public:
    float fLifetime;
    TESObjectCELL *pCell;
    float fAge;
    bool bInitialized;
    unsigned uiEffectID;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
namespace {
class BSTempEffectScreenSpaceDecal : public BSTempEffect {
public:
    bool bPermanent;
    NiPointer<BSDeferredDecal::BSDFDecal> spDecal;
    virtual void LoadGame(BGSLoadGameBuffer *);
};
}

// src: PC_PDB_2019 0x140187a00
void BSTempEffectScreenSpaceDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    BSTempEffect::LoadGame(apLoadGameBuffer);
    unsigned cellID = 0;
    apLoadGameBuffer->LoadFormID(cellID);
    TESObjectCELL *cell = dynamic_cast<TESObjectCELL *>(TESForm_GetFormByNumericID(cellID));
    pCell = cell;
    apLoadGameBuffer->Read(bPermanent);
    BSResource::TextureHandle htextureHandles[10];
    for (unsigned i = 0; i < 10; ++i) {
        bool validTexture;
        apLoadGameBuffer->Read(validTexture);
        if (validTexture) {
            unsigned dir, file, ext, loadLevel;
            bool isSRGB, isCubeMap;
            apLoadGameBuffer->Read(dir);
            apLoadGameBuffer->Read(file);
            apLoadGameBuffer->Read(ext);
            apLoadGameBuffer->Read(loadLevel);
            apLoadGameBuffer->Read(isSRGB);
            apLoadGameBuffer->Read(isCubeMap);
            BSResource::ID resource(dir,file,ext);
            BSTextureDB_Request_ID(resource,htextureHandles[i],isCubeMap,loadLevel,0,false,isSRGB,true);
        }
    }
    NiMatrix3 projection;
    __declspec(align(16)) NiPoint3A origin;
    float decalWidth = 0, decalHeight = 0, decalDepth = 0;
    unsigned char subTex = 0;
    unsigned short stencilRef = 0;
    float alpha = 0;
    bool multiplicative = false, useGBufferNormals = true, isFirstInstance = false;
    bool intersectFrustrum = false, parralaxOcclusionShadows = true;
    float parallaxOcclusionScale = 0;
    unsigned char parallaxOcclusionMaxSteps = 72;
    bool isValidDecal;
    apLoadGameBuffer->Read(isValidDecal);
    if (isValidDecal) {
        bool hasCell = cell != 0;
        apLoadGameBuffer->LoadData(&projection,sizeof(projection));
        apLoadGameBuffer->LoadData(&origin,sizeof(origin));
        NiPointer<NiAVObject> object;
        NiAVObject *node = 0;
        BSLoadGameAVObject(apLoadGameBuffer,node,true,true);
        object = node;
        apLoadGameBuffer->Read(decalWidth);
        apLoadGameBuffer->Read(decalHeight);
        apLoadGameBuffer->Read(decalDepth);
        apLoadGameBuffer->Read(subTex);
        apLoadGameBuffer->Read(stencilRef);
        apLoadGameBuffer->Read(alpha);
        apLoadGameBuffer->Read(multiplicative);
        if (apLoadGameBuffer->GetVersion() >= 44)
            apLoadGameBuffer->Read(useGBufferNormals);
        else {
            bool dummy;
            apLoadGameBuffer->Read(dummy);
        }
        apLoadGameBuffer->Read(isFirstInstance);
        apLoadGameBuffer->Read(intersectFrustrum);
        apLoadGameBuffer->Read(parralaxOcclusionShadows);
        apLoadGameBuffer->Read(parallaxOcclusionScale);
        apLoadGameBuffer->Read(parallaxOcclusionMaxSteps);
        if (hasCell) {
            spDecal = new BSDeferredDecal::BSDFDecal(origin,projection,decalWidth,decalHeight,decalDepth,
                htextureHandles,subTex,stencilRef,object.m_pObject,parallaxOcclusionScale,
                parralaxOcclusionShadows,parallaxOcclusionMaxSteps);
            spDecal->fAlpha = alpha;
            spDecal->bMultiplicative = multiplicative;
            spDecal->bUseGBufferNormals = useGBufferNormals;
            spDecal->bIsFirstInstance = isFirstInstance;
            spDecal->bIntersectFrustrum = intersectFrustrum;
            BSShaderManager_St->AddDecal(spDecal.m_pObject);
        }
    }
}
}   // namespace ns_BSTempEffectScreenSpaceDecal_LoadGame

// @f4 0x1429adef0  shared/misc/BGSDecalManager.cpp:116
namespace ns_init_fSprayDecalsDistance {
// src: PC_PDB_2019 0x1429adef0: fSprayDecalsDistance. One definition, two functions: its dynamic initializer 0x1429adef0 and its atexit
// destructor 0x142b58d00.
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
}   // namespace ns_init_fSprayDecalsDistance

// @f4 0x1429adfd0  shared/misc/BGSDecalManager.cpp:118
// src: PC_PDB_2019 0x1429adfd0: iSprayDecalsDebug. One definition, two functions: its dynamic initializer 0x1429adfd0 and its atexit
// destructor 0x142b58d80.
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);

// @f4 0x142b58d00
namespace ns_atexit_fSprayDecalsDistance {
// src: PC_PDB_2019 0x1429adef0: fSprayDecalsDistance. One definition, two functions: its dynamic initializer 0x1429adef0 and its atexit
// destructor 0x142b58d00.
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
}   // namespace ns_atexit_fSprayDecalsDistance

// @f4 0x142b58d40
// src: PC_PDB_2019 0x1429adf60: fSprayDecalsGravity. One definition, two functions: its dynamic initializer 0x1429adf60 and its atexit
// destructor 0x142b58d40.
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);

// @f4 0x142b58d80
namespace ns_atexit_iSprayDecalsDebug {
// src: PC_PDB_2019 0x1429adfd0: iSprayDecalsDebug. One definition, two functions: its dynamic initializer 0x1429adfd0 and its atexit
// destructor 0x142b58d80.
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);
}   // namespace ns_atexit_iSprayDecalsDebug
