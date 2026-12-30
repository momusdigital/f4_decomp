// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <cmath>
#include "BSFixedString.h"
#include <math.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "types/NiCloningProcess.h"
#include "types/BSCloningProcess.h"
#include "types/BSGeometrySegmentData.h"
#include "types/DISMEMBERMENT_CREATION_DATA.h"
#include "enums/BSContainer.h"

// @f4 0x1402af2d0  shared/tempeffects/BSDismember.cpp:3284
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BGSDismembermentManager_AddDismembermentVelocityToLimb {
#define NIPOINT3OPS_SPECIAL_MEMBERS

extern float fCombatDismemberedLimbVelocity_uValue_str;

class NiAVObject {
public:
    char pad00[0xa0];
    NiPoint3 m_kWorldTranslate;
    char padac[4];
    NiPoint3 m_kWorldBoundCenter;
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

class Actor {
public:
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void v5(); virtual void v6(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound(); virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void v50(); virtual void v51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void GetObjectTemplate(); virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent(); virtual void GetFilledSlots(); virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy();
    virtual void PreModelLoaderQueueing(); virtual void v76(); virtual void v77(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC(); virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer(); virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage(); virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch(); virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter(); virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition(); virtual void UpdateRefLight(); virtual void RemoveItem();
    virtual void AddWornOutfitImpl(); virtual void AddWornItem(); virtual void v112(); virtual void v113(); virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent(); virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation(); virtual void GetMagicCaster();
    virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase(); virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode(); virtual void ClampToGround(); virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D();
    virtual void Release3DRelatedData(); virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
};

namespace ActorUtils {
NiAVObject* GetBodyPart3D(Actor const& arActor, BGSBodyPartDefs::LIMB_ENUM const& aeLimb, bool ab1, bool ab2);
}

namespace bhkUtilFunctions {
void AddVelocity(NiAVObject* apObject, NiPoint3 const& arVelocity, bool abFlag);
}

class BGSDismembermentManager {
public:
    void AddDismembermentVelocityToLimb(Actor const& arActor, NiAVObject& arLimb3d);
};

// src: PC_PDB_2019 0x1402af2d0
void BGSDismembermentManager::AddDismembermentVelocityToLimb(Actor const& arActor, NiAVObject& arLimb3d)
{
    NiAVObject* root = arActor.Get3D(false);
    if (!root) {
        return;
    }

    BGSBodyPartDefs::LIMB_ENUM limb = BGSBodyPartDefs::LIMB_NONE;
    NiAVObject* head = ActorUtils::GetBodyPart3D(arActor, limb, false, false);
    const NiPoint3& origin = head ? head->m_kWorldTranslate : root->m_kWorldBoundCenter;

    NiPoint3 velocity = arLimb3d.m_kWorldTranslate - origin;
    float len = sqrtf(velocity.y * velocity.y + velocity.x * velocity.x + velocity.z * velocity.z);
    if (len > 1e-6f) {
        float inv = 1.0f / len;
        velocity.x *= inv;
        velocity.y *= inv;
        velocity.z *= inv;
    } else {
        velocity.x = 0.0f;
        velocity.y = 0.0f;
        velocity.z = 0.0f;
    }

    bhkUtilFunctions::AddVelocity(&arLimb3d, velocity * fCombatDismemberedLimbVelocity_uValue_str, false);
}
}   // namespace ns_BGSDismembermentManager_AddDismembermentVelocityToLimb
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1402b20e0  shared/tempeffects/BSDismember.cpp:313
namespace ns_BSDismember_CloneBone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();


class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();
    long m_uiRefCount;
};
class NiObject : public NiRefObject {
public:
    NiObject* Clone(NiCloningProcess& kCloning) throw();
};
class NiObjectNET;
extern void NiObjectNET_SetName(NiObjectNET* self, const BSFixedString& amName) throw();
class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    char pad18[0x30 - 0x18];
    void SetName(const BSFixedString& amName) throw() { NiObjectNET_SetName(this, amName); }
};
template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer& operator=(T* apObject) throw() {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->m_uiRefCount);
            m_pObject = apObject;
            if (pOld) {
                unsigned int newRefCount = _InterlockedDecrement(&pOld->m_uiRefCount);
                if (newRefCount == 0)
                    pOld->DeleteThis();
            }
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
};
class NiPoint4 {
public:
    float x, y, z, w;
    NiPoint4& operator=(const NiPoint4& p) throw() { float fw = p.w, fz = p.z, fy = p.y, fx = p.x; x = fx; y = fy; z = fz; w = fw; return *this; }
};
class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];
};
class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class NiAVObject;
class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pSceneObject;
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
    virtual void SetSceneObject(NiAVObject* apSceneObject) throw();
};
class NiAVObject : public NiObjectNET {
public:
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    void SetCollisionObject(NiCollisionObject* apCollisionObject) throw() {
        m_spCollisionObject = apCollisionObject;
        if (m_spCollisionObject && m_spCollisionObject->m_pSceneObject != this)
            m_spCollisionObject->SetSceneObject(this);
    }
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned int uiChildArraySize) throw();
    char pad108[0x140 - 0x108];
    static void* operator new(unsigned __int64 aSize) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), aSize, 0x10, true);
    }
    static void operator delete(void*) throw();
};

namespace BSDismember {
// src: PC_PDB_2019 0x1402b20e0
NiNode* CloneBone(NiNode* apBone, BSCloningProcess& arCProc, bool abCollisionNeeded)
{
    NiNode* pClone = new NiNode(0);
    pClone->SetName(apBone->m_kName);
    pClone->m_kLocal.m_Translate = apBone->m_kLocal.m_Translate;
    pClone->m_kLocal.m_Rotate = apBone->m_kLocal.m_Rotate;
    pClone->m_kLocal.m_fScale = fabsf(apBone->m_kLocal.m_fScale);
    if (abCollisionNeeded && apBone->m_spCollisionObject)
        pClone->SetCollisionObject(static_cast<NiCollisionObject*>(apBone->m_spCollisionObject->Clone(arCProc)));
    return pClone;
}
}
}   // namespace ns_BSDismember_CloneBone

// @f4 0x1402b3c70  shared/tempeffects/BSDismember.cpp:1694
namespace ns_BSDismember_lambda_49bfad98_operator_call {
struct VTable59
{
    uint8_t pad0[0x1d8];
    void* fn1d8;
};

struct SourceObj
{
    VTable59* vtbl;
};

struct StringHolder
{
    void* str;
};

struct CutData
{
    uint8_t pad0[0x80];
    float f80;
    uint8_t pad84[0x10];
    uint32_t i94;
};

struct ResultData
{
    CutData* data;
    StringHolder* nameHolder;
    float* best;
    float* threshold;
    uint8_t* changed;
};

extern const float real_7f7fffff;

float BSGeometrySegmentData_FindClosestValidCutOffset(void*, uint32_t, void*, float);

int BSDismember_lambda_49bfad98_operator_call(ResultData* apArg1, SourceObj** arShape)
{
    SourceObj* source = *arShape;
    VTable59* vtbl = source->vtbl;
    void* blade = ((void* (*)(void*))vtbl->fn1d8)(source);

    StringHolder* nameHolder = apArg1->nameHolder;
    void* name = nameHolder->str;
    CutData* data = apArg1->data;

    float result = BSGeometrySegmentData_FindClosestValidCutOffset(blade, data->i94, (uint8_t*)name + 0x10, (&data->f80)[0]);

    if (result != real_7f7fffff)
    {
        float* best = apArg1->best;
        float* threshold = apArg1->threshold;
        float diff = result - *best;
        diff = diff < 0.0f ? -diff : diff;
        if (diff < *threshold)
        {
            uint8_t* changed = apArg1->changed;
            *best = result;
            *changed = 1;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSDismember_lambda_49bfad98_operator_call

// @f4 0x1402b85f0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_49bfad98 {
// addr: 0x1402b85f0
// src: reasoned, PC_PDB_2019 0x1402b85f0 (BSTArray of BSSubIndexTriShape pointers, ForEach with a BSDismember lambda)



// BSGeometrySegmentData::FindClosestValidCutOffset
extern "C" float BSGeometrySegmentData_FindClosestValidCutOffset(const BSGeometrySegmentData* self, unsigned int auiBone, const BSFixedString* arName, float afOffset);

class BSSubIndexTriShape
{
public:
    virtual void Vf00(); virtual void DeleteThis(); virtual void GetRTTI(); virtual void Vf03();
    virtual void Vf04(); virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode();
    virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape(); virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom();
    virtual void IsLight(); virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary();
    virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize(); virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager();
    virtual void UpdateControllers(); virtual void PerformOp(); virtual void AttachProperty(); virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag(); virtual void SetAppCulled(); virtual void GetObjectByName(); virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass(); virtual void UpdateSelectedDownwardPass(); virtual void UpdateRigidDownwardPass(); virtual void UpdateWorldBound();
    virtual void UpdateWorldData(); virtual void UpdateTransformAndBounds(); virtual void UpdateTransforms(); virtual void PreAttachUpdate();
    virtual void PostAttachUpdate(); virtual void OnVisible(); virtual void UpdatePropertyControllers();
    virtual BSGeometrySegmentData* GetSegmentData();   // 0x1d8
};


struct NiNode
{
    uint8_t pad[0x10];
    BSFixedString name;
};

struct Functor
{
    DISMEMBERMENT_CREATION_DATA* pCut;            // 0x00
    NiNode** ppNameOwner;              // 0x08
    float* pfBest;                      // 0x10
    float* pfTolerance;                 // 0x18
    bool* pbFound;                      // 0x20
};

struct Array
{
    BSSubIndexTriShape** data;
    uint64_t capacity;
    unsigned int size;
};


int BSTArray_ForEach_lambda_49bfad98(Array* self, const Functor* functor)
{
    BSSubIndexTriShape** it = self->size == 0 ? 0 : self->data;
    BSSubIndexTriShape** end = self->size == 0 ? 0 : self->data + self->size;
    for (; it != end; ++it) {
        BSGeometrySegmentData* seg = (*it)->GetSegmentData();
        NiNode* o = *functor->ppNameOwner;
        float f = BSGeometrySegmentData_FindClosestValidCutOffset(seg, functor->pCut->uiSeg, &o->name, functor->pCut->fCutOffset);
        if (f != 3.402823466e+38F) {
            float d = f - *functor->pfBest;
            if (!((d < 0.0f ? -d : d) >= *functor->pfTolerance)) {
                *functor->pfBest = f;
                *functor->pbFound = true;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_49bfad98
