// Functions of shared/water/BGSAutoWater in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "NiTransform.h"
#include "NiObjectNET.h"
#include "shared/NiTFlags.h"
#include "shared/NiTObjectArray.h"
#include "BSTSingletonSDM.h"
#include "types/NiCamera.h"
#include "types/NiNode.h"
#include "NiPointer.h"

// @f4 0x1407d1080  shared/water/BGSAutoWater.cpp:195
namespace ns_BGSAutoWater_ctor {
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;



template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};







class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSResource { enum ErrorCode : int; }
namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiUnknown00(0), uiUnknown04(0), bFlag0(true), bFlag1(false), bFlag2(true), bFlag3(true), bFlag4(false), bFlag5(true) {}
            unsigned int uiUnknown00;
            unsigned int uiUnknown04;
            bool bFlag0 : 1;
            bool bFlag1 : 1;
            bool bFlag2 : 1;
            bool bFlag3 : 1;
            bool bFlag4 : 1;
            bool bFlag5 : 1;
        };
    };

    BSResource::ErrorCode Demand(const char*, NiPointer<NiNode>&, const DBTraits::ArgsType&);
}

class BSShaderUtil
{
public:
    static void SetTexturesCanDegrade(NiAVObject*, bool);
};

int BSsprintf(char*, size_t, const char*, ...);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);

template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

class BGSAutoWater;
extern BGSAutoWater* BSTSingletonSDMBase_pinstanceS_BGSAutoWater; // pInstanceS

template<class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template<class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template<class T, template<class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > >
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_BGSAutoWater = static_cast<T*>(this); }
};

class BSMultiBoundAABB;
class BGSAutoWater : public BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSAutoWater();
    BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundsA;
    NiPointer<NiAVObject> spDefaultCellWaterObject;
    NiPointer<NiAVObject> spDefaultCellWaterRipplesObject;
};

// src: PC_PDB_2019 0x1407d1080
BGSAutoWater::BGSAutoWater()
{
    MemoryContextScope context(34);
    NiPointer<NiNode> spmodel;
    char pfilename[260]; // Windows mesh path buffer.
    BSsprintf(pfilename, sizeof(pfilename), "%s\\Water\\DefaultProceduralWater.NIF", "Meshes");
    BSModelDB::Demand(pfilename, spmodel, BSModelDB::DBTraits::ArgsType());
    spDefaultCellWaterObject = spmodel && spmodel->m_kChildren.m_usESize ?
        spmodel->m_kChildren.m_pBase[0].m_pObject : 0;

    BSsprintf(pfilename, sizeof(pfilename), "%s\\Water\\DefaultWaterRipples.NIF", "Meshes");
    BSModelDB::Demand(pfilename, spmodel, BSModelDB::DBTraits::ArgsType());
    spDefaultCellWaterRipplesObject = spmodel;
    BSShaderUtil::SetTexturesCanDegrade(spmodel, false);
}
}   // namespace ns_BGSAutoWater_ctor

// @f4 0x1407d12f0  shared/water/BGSAutoWater.cpp:251
namespace ns_BGSAutoWater_GeneratePlaceableWaterForCell {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS; etMemContextS = v; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis() throw();

    NiObject* Clone() throw();

    uint32_t m_uiRefCount;      // 0x08
};


class BSMultiBoundAABB : public NiObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw()
    {
        T* p = m_pObject;
        if (p && AtomicDecrement((long*)&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class TESObjectCELL
{
public:
    bool HasWater() const { return (sCellFlags >> 1) & 1; }

    char pad00[0x40];
    unsigned short sCellFlags;      // 0x40
};

class BGSAutoWater
{
public:
    void GeneratePlaceableWaterForCell(TESObjectCELL* apCell);

private:
    void GenerateMultibounds(TESObjectCELL* apCell) throw();
    void GeneratePlaceableWater(TESObjectCELL* apCell, NiAVObject* apWater) throw();

public:
    char pad00[0x08];
    BSTArray<NiPointer<BSMultiBoundAABB> > MultiBoundsA;    // 0x08
    NiPointer<NiAVObject> spDefaultCellWaterObject;         // 0x20
    NiPointer<NiAVObject> spDefaultCellWaterRipplesObject;  // 0x28
};

// src: PC_PDB_2019 0x1407d12f0
void BGSAutoWater::GeneratePlaceableWaterForCell(TESObjectCELL* apCell)
{
    ScopedMemoryContext scope(0x22);
    if (apCell && apCell->HasWater())
    {
        NiAVObject* pWater = (NiAVObject*)spDefaultCellWaterObject.m_pObject->Clone();
        if (pWater)
        {
            GenerateMultibounds(apCell);
            GeneratePlaceableWater(apCell, pWater);
            BSTArray<NiPointer<BSMultiBoundAABB> >& array = MultiBoundsA;
            NiPointer<BSMultiBoundAABB>* items = (NiPointer<BSMultiBoundAABB>*)array.data;
            if (items)
            {
                uint32_t count = array.size;
                if (count)
                {
                    size_t n = count;
                    do
                    {
                        items->~NiPointer<BSMultiBoundAABB>();
                        ++items;
                        --n;
                    } while (n);
                }
                array.Deallocate();
                array.size = 0;
            }
        }
    }
}
}   // namespace ns_BGSAutoWater_GeneratePlaceableWaterForCell

// @f4 0x1407d19c0  shared/water/BGSAutoWater.cpp:332
namespace ns_BGSAutoWater_GeneratePlaceableWater {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    void Set(float afX, float afY, float afZ) { x = afX; y = afY; z = afZ; }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;



struct NiUpdateData
{
    NiUpdateData() : fTime(0.0f), pCamera(0), uiFlags(0), uiUnk18(0) {}
    float fTime;
    NiCamera* pCamera;
    uint64_t uiFlags;
    uint32_t uiUnk18;
};



class BSFadeNode
{
public:
    BSFadeNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    virtual void Unk000();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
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
    virtual void AttachChild(void* apChild, bool abFlag);
    uint8_t unk008[0x58];
    NiPoint3 m_kTranslate;
    uint8_t unk06c[0x9c];
    void SetLocalTranslate(const NiPoint3& arPt) { m_kTranslate = arPt; }
    uint64_t m_uFlags;
    uint8_t unk110[0x90];
    float fCurrentFade;
    uint8_t unk1a4[0x1c];
};

class BSMultiBoundShape : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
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
    virtual void QType();
    virtual void QMultiBoundRadius();
    virtual void Unk150();
    virtual void Unk158();
    virtual void WithinFrustum();
    virtual void CompletelyWithinFrustum();
    virtual void GetNiBound();
    virtual void GetPointWithin();
    virtual void SetCenter(const NiPoint3& arCenter);
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    BSMultiBoundAABB();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    uint8_t unk10[0x20];
    NiPoint3 kHalfExtents;
    uint8_t unk3c[4];
};

class BSMultiBound : public NiRefObject
{
public:
    BSMultiBound();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    uint8_t unk10[8];
    NiPointer<BSMultiBoundShape> spShape;
};

class BSMultiBoundNode : public NiRefObject
{
public:
    virtual void GetRTTI();
    virtual void Unk018();
    virtual void Unk020();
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
    virtual void AttachChild(void* apChild, bool abFlag);
    BSMultiBoundNode();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    uint8_t unk10[0x130];
    NiPointer<BSMultiBound> spMultiBound;
    uint8_t unk148[8];
};

class TESObjectACTI;
class TESWaterForm
{
public:
    TESObjectACTI* GetProceduralWater();
};

class TESObjectLAND
{
public:
    NiPoint3 GetWorldOffsetForBlock(int aiBlock);
};

class TESObjectREFR;
class TESObjectCELL
{
public:
    float GetExteriorWaterHeight();
    TESObjectLAND* GetLand();
    TESWaterForm* GetWaterType() const;
    void AddReference(TESObjectREFR* apRef, bool abFlag);
};

class TESForm
{
public:
    void SetTemporary();
    virtual void Unk000();
    uint8_t unk008[0xc];
    uint32_t uiFormID;
    uint8_t unk018[8];
};

class TESObjectREFR : public TESForm
{
public:
    TESObjectREFR();
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0x10, true); }
    void RegisterWithPrecomputedVisibility() const;
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk028();
    virtual void Unk030();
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
    virtual void Unk190();
    virtual void Unk198();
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
    virtual void Unk260();
    virtual void Unk268();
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
    virtual void Unk380();
    virtual void Unk388();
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
    virtual void Set3D(BSFadeNode* apNode, bool abFlag);
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk458();
    virtual void Unk460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk508();
    virtual void Unk510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference(TESObjectACTI* apObject);
    uint8_t unk020[0xb0];
    void SetLocation(const NiPoint3& arPt) { kLocation = arPt; }
    NiPoint3 kLocation;
    uint8_t unkdc[0x34];
};

namespace BSPreCulledObjects
{
    void UpdateIDto3DMap(uint32_t auiFormID, NiAVObject* apObject);
}

class TaskQueueInterface
{
public:
    void QueueHavokInit(TESObjectREFR* apRef);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

void ProcessForwardableRequest(void* apObject, void* apData);

typedef void (*SetObjectReferenceFn)(TESObjectREFR*, TESObjectACTI*);
typedef void (*Set3DFn)(TESObjectREFR*, BSFadeNode*, bool);
typedef void (*SetCenterFn)(BSMultiBoundAABB*, const NiPoint3&);
typedef void (*AttachChildFn)(void*, void*, bool);

template<class F> inline F VFn(void* apObject, uint32_t auiOffset)
{
    return reinterpret_cast<F>((*apObject)[auiOffset / 8]);
}

class BGSAutoWater
{
private:
    void GeneratePlaceableWater(TESObjectCELL* apCell, NiAVObject* apWater);
};

// src: PC_PDB_2019 0x1407d19c0 (Shared/Water/BGSAutoWater.cpp)
void BGSAutoWater::GeneratePlaceableWater(TESObjectCELL* apCell, NiAVObject* apWater)
{
    MemoryContextScope scope(0x22);

    TESObjectREFR* pRef = new TESObjectREFR;
    float fHeight = apCell->GetExteriorWaterHeight();
    float fY = apCell->GetLand()->GetWorldOffsetForBlock(0).y;
    float fX = apCell->GetLand()->GetWorldOffsetForBlock(0).x;

    pRef->SetObjectReference(apCell->GetWaterType()->GetProceduralWater());
    BSFadeNode* pNode = new BSFadeNode;
    pNode->m_uFlags |= 0x8000;
    pNode->fCurrentFade = 1.0f;
    pRef->Set3D(pNode, true);
     pNode->m_kTranslate.Set(fX, fY, fHeight);
    pRef->kLocation.Set(fX, fY, fHeight);

    BSMultiBoundAABB* pAABB = new BSMultiBoundAABB;
    pAABB->SetCenter(NiPoint3_ZERO);
    pAABB->kHalfExtents.x = 2048.0f;
    pAABB->kHalfExtents.y = 2048.0f;
    pAABB->kHalfExtents.z = 0.0f;
    BSMultiBound* pBound = new BSMultiBound;
    pBound->spShape = pAABB;
    BSMultiBoundNode* pMBNode = new BSMultiBoundNode;
    pMBNode->spMultiBound = pBound;

    pNode->AttachChild(pMBNode, true);
    pMBNode->AttachChild(apWater, true);
    NiUpdateData tmp;
    ProcessForwardableRequest(pNode, &tmp);
    apCell->AddReference(pRef, false);
    pRef->SetTemporary();
    BSPreCulledObjects::UpdateIDto3DMap(pRef->uiFormID, 0);
    pRef->RegisterWithPrecomputedVisibility();
    TaskQueueInterface_pInstance->QueueHavokInit(pRef);

}
}   // namespace ns_BGSAutoWater_GeneratePlaceableWater

// @f4 0x1407d2b00  shared/water/BGSAutoWater.cpp:122
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_SubBound_CreateMultiBound {
#define NIPOINT3_SPECIAL_MEMBERS
extern const float real_3f000000;

class BSMultiBoundShape : public NiObject
{
public:
    BSMultiBoundShape();
    enum BSMBCullResult : int;
    BSMBCullResult kCullResult;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
};

class BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 16, true); }
    BSMultiBoundAABB(const NiPoint3& center, const NiPoint3& halfExtents)
        : Center(center), HalfExtents(halfExtents) {}
    NiPoint3A Center;
    NiPoint3A HalfExtents;
};

namespace
{
struct SubBound
{
    float fMinX; // reasoned: center = (min + max) * k, half extent = (max - min) * k
    float fMinY; // reasoned
    float fMaxX; // reasoned
    float fMaxY; // reasoned
    BSMultiBoundAABB* CreateMultiBound(float afWaterHeight) const;
};
}

// src: PC_PDB_2019 0x1407d2b00
BSMultiBoundAABB* SubBound::CreateMultiBound(float afWaterHeight) const
{
    return new BSMultiBoundAABB(
        NiPoint3((fMinX + fMaxX) * real_3f000000, (fMinY + fMaxY) * real_3f000000, afWaterHeight),
        NiPoint3((fMaxX - fMinX) * real_3f000000, (fMaxY - fMinY) * real_3f000000, 0.0f));
}
}   // namespace ns_SubBound_CreateMultiBound
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
