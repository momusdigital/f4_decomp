#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <xmmintrin.h>
#include <math.h>
#include "NiObjectNET.h"
#include "types/BGSLocation.h"
#include "types/BGSAnimationSequencer.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorCause.h"
#include "types/BGSScene.h"

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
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
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData & arData);
    virtual void PerformOp(PerformOpFunc & arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject * GetObjectByName(BSFixedString const & kName);
    virtual void SetSelectiveUpdateFlags(bool & bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool & bRigid);
    virtual void UpdateDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData * apData);
    virtual void UpdateTransformAndBounds(NiUpdateData & arData);
    virtual void UpdateTransforms(NiUpdateData & arData);
    virtual void PreAttachUpdate(NiNode * pEventualParent, NiUpdateData & arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiPoint3 m_kWorldBoundCenter;
    float m_fWorldBoundRadius;
    NiTransform m_kPreviousWorld;
    NiPointer<bhkNiCollisionObject> m_spCollisionObject;
    unsigned __int64 m_uFlags;
    bool TestFlag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
};
class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject * pkChild, bool bFirstAvail);
};

class BSFadeNode : public NiNode {
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject*);
};
struct LOADED_REF_DATA {
    char loadedState[0x20];
    unsigned short iFlags;
};

class TESTopicInfo;
class TESPackage;
class DialogueResponse;

// The reference extends the form table at slot 74. Slots 105 and 106
// return points by value, with a distinct result buffer for each call.
struct ReferenceDispatch : TESObjectREFR {
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual BGSLocation* GetEditorLocation() const;
    virtual bool GetEditorLocation(NiPoint3&, NiPoint3&, TESForm*&, TESForm*);
    virtual bool IsTalking() const;
    virtual void ForceEditorLocation(BGSLocation*);
    virtual void Update3DPosition(bool);
    virtual void UpdateSoundCallBack(bool);
    virtual bool SetDialoguewithPlayer(bool, bool, TESTopicInfo*);
    virtual void AddDynamicIdleCRC(unsigned);
    virtual void GetPreviousDynamicIdleCRCS(unsigned*, unsigned) const;
    virtual bool GetFullLODRef() const;
    virtual void SetFullLODRef(bool);
    virtual BGSAnimationSequencer* GetSequencer() const;
    virtual bool QCanUpdateSync() const;
    virtual bool GetAllowPromoteToPersistent() const;
    virtual bool DoesFloat() const;
    virtual TESPackage* CheckForCurrentAliasPackage();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene*);
    virtual bool UpdateInDialogue(DialogueResponse*, bool);
    virtual BGSDialogueBranch* GetExclusiveBranch() const;
    virtual void SetExclusiveBranch(BGSDialogueBranch*);
    virtual void StopCurrentDialogue(bool);
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause(ActorCause*);
    virtual ActorCause* GetActorCause() const;
    virtual float GetActorWidthOrRefDiameter() const;
    virtual float GetActorHeightOrRefBound() const;
    virtual NiPoint3 GetStartingAngle();
    virtual NiPoint3 GetStartingLocation();
};

// The parent uses the zero-argument Get3D overload in slot 140.
struct SceneMethods {
    void* formAndReferenceMethods[140];
    NiAVObject* (*Get3D)(const TESObjectREFR*);
};

static inline NiAVObject* Parent3D(const TESObjectREFR& ref) {
    const SceneMethods* methods = *reinterpret_cast<const SceneMethods* const*>(&ref);
    return methods->Get3D(&ref);
}

class ShadowSceneNode;
class BSPortalGraph;
class hknpBSWorld;
extern ShadowSceneNode* BSShaderManager_St;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void TESObjectCELL_UnqueueAttachChild(class TESObjectREFR * apRef);
extern bool ExtraDataList_GetAttachNodeInitialTransform(ExtraDataList const *self, class NiTransform & arOutTrans);
extern void ExtraDataList_SetAttachNodeInitialTransform(ExtraDataList *self, class NiTransform const & arTrans);
extern void ShadowSceneNode_RemoveObject(ShadowSceneNode *self, class BSFadeNode * apObject, bool abAlwaysRenderChild, bool abQueueAlwaysRenderDetach);
extern class BSPortalGraph * TESObjectCELL_GetPortalGraph(TESObjectCELL const *self);
extern void BSPortalGraph_DetachQAlwaysRenderChild(BSPortalGraph *self, class NiAVObject * pkChild);
extern bool TESObjectREFR_IsMarker(TESObjectREFR const *self);
extern float TESObjectREFR_GetScale(TESObjectREFR const *self);
extern class bhkNPCollisionObject * bhkUtilFunctions_FindFirstCollisionObject(class NiAVObject * apObject);
extern class hknpBSWorld * bhkNPCollisionObject_GetWorld(bhkNPCollisionObject const *self);
extern void hknpBSWorld_markForWrite(hknpBSWorld const *self);
extern void TESObjectREFR_ExtraDataNS_AttachToParentPhysics(class NiAVObject * apParent3D, class NiAVObject * apChild3D);
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self);
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self);

struct PhysicsWorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    PhysicsWorldLock(hknpBSWorld* owner) : world(owner), mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~PhysicsWorldLock() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

struct AxisValue
{
    __m128 data;
    AxisValue(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    AxisValue operator+(AxisValue v) const { return _mm_add_ps(data, v.data); }
    AxisValue operator*(AxisValue v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> AxisValue splat() const
    {
        return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane));
    }
};

static inline NiMatrix3 MultiplyRotation(const NiMatrix3 &world, const NiMatrix3 &relative) {
    NiMatrix3 product;
    AxisValue xAxis(_mm_load_ps(world.m_pEntry[0].m_pt));
    AxisValue yAxis(_mm_load_ps(world.m_pEntry[1].m_pt));
    AxisValue zAxis(_mm_load_ps(world.m_pEntry[2].m_pt));
    AxisValue first(_mm_load_ps(relative.m_pEntry[0].m_pt));
    AxisValue second(_mm_load_ps(relative.m_pEntry[1].m_pt));
    AxisValue firstX = first.splat<0>() * xAxis;
    _mm_store_ps(product.m_pEntry[0].m_pt, (first.splat<1>() * yAxis + firstX) + first.splat<2>() * zAxis);
    _mm_store_ps(product.m_pEntry[1].m_pt, (second.splat<1>() * yAxis + second.splat<0>() * xAxis) + second.splat<2>() * zAxis);
    AxisValue third(_mm_load_ps(relative.m_pEntry[2].m_pt));
    _mm_store_ps(product.m_pEntry[2].m_pt, (third.splat<1>() * yAxis + third.splat<0>() * xAxis) + third.splat<2>() * zAxis);
    return product;
}

static inline bool HasLoaded3D(const TESObjectREFR& ref) {
    if (!ref.pLoadedData)
        return false;
    return (ref.pLoadedData->iFlags & 1) != 0;
}

static inline void Scale3(NiPoint4& axis, float scale) {
    axis.v.x *= scale;
    axis.v.y *= scale;
    axis.v.z *= scale;
    axis.v.w = 0.0f;
}

// The inverse takes the matrix as its first argument and writes through the second.
// @f4-second-body 0x140244840
bool NiMatrix3_Inverse_Workshop(const NiMatrix3* self, NiMatrix3& inv) {
    inv.m_pEntry[0].v.x = self->m_pEntry[1].v.y * self->m_pEntry[2].v.z - self->m_pEntry[1].v.z * self->m_pEntry[2].v.y;
    inv.m_pEntry[0].v.y = self->m_pEntry[0].v.z * self->m_pEntry[2].v.y - self->m_pEntry[0].v.y * self->m_pEntry[2].v.z;
    inv.m_pEntry[0].v.z = self->m_pEntry[0].v.y * self->m_pEntry[1].v.z - self->m_pEntry[0].v.z * self->m_pEntry[1].v.y;
    inv.m_pEntry[1].v.x = self->m_pEntry[1].v.z * self->m_pEntry[2].v.x - self->m_pEntry[1].v.x * self->m_pEntry[2].v.z;
    inv.m_pEntry[1].v.y = self->m_pEntry[0].v.x * self->m_pEntry[2].v.z - self->m_pEntry[0].v.z * self->m_pEntry[2].v.x;
    inv.m_pEntry[1].v.z = self->m_pEntry[0].v.z * self->m_pEntry[1].v.x - self->m_pEntry[0].v.x * self->m_pEntry[1].v.z;
    inv.m_pEntry[2].v.x = self->m_pEntry[1].v.x * self->m_pEntry[2].v.y - self->m_pEntry[1].v.y * self->m_pEntry[2].v.x;
    inv.m_pEntry[2].v.y = self->m_pEntry[0].v.y * self->m_pEntry[2].v.x - self->m_pEntry[0].v.x * self->m_pEntry[2].v.y;
    inv.m_pEntry[2].v.z = self->m_pEntry[0].v.x * self->m_pEntry[1].v.y - self->m_pEntry[0].v.y * self->m_pEntry[1].v.x;
    float determinant = self->m_pEntry[0].v.x * inv.m_pEntry[0].v.x;
    determinant += self->m_pEntry[0].v.y * inv.m_pEntry[1].v.x;
    determinant += self->m_pEntry[0].v.z * inv.m_pEntry[2].v.x;
    if (fabsf(determinant) <= 1.0e-6f)
        return false;
    float scale = 1.0f / determinant;
    for (int row = 0; row < 3; ++row)
        Scale3(inv.m_pEntry[row], scale);
    return true;
}

namespace {
// src: PC_PDB_2019 0x140483650
void AttachRef3DToParent3D(TESObjectREFR& arParent, NiNode* apAttachNode,
                           TESObjectREFR& arChild, NiAVObject* apChild3D) {
    if (!apAttachNode)
        return;
    TESObjectCELL_UnqueueAttachChild(&arChild);
    NiTransform initialtransform;
    initialtransform.m_fScale = 1.0f;
    if (!ExtraDataList_GetAttachNodeInitialTransform(arParent.spExtraList.pPtr, initialtransform)) {
        initialtransform.m_Rotate = apAttachNode->m_kWorld.m_Rotate;
        initialtransform.m_Translate = apAttachNode->m_kWorld.m_Translate;
        initialtransform.m_fScale = apAttachNode->m_kWorld.m_fScale;
        ExtraDataList_SetAttachNodeInitialTransform(arParent.spExtraList.pPtr, initialtransform);
    }
    if (!apChild3D)
        return;
    ShadowSceneNode* scene = BSShaderManager_St;
    ShadowSceneNode_RemoveObject(scene, apChild3D->IsFadeNode(), true, false);
    NiPointer<BSFadeNode> root;
    NiPointer<BSFadeNode> fade = BSFadeNode::FindParentFadeNode(apAttachNode);
    while (fade) {
        fade->m_uFlags &= ~0x40000000ull;
        root = fade;
        fade = BSFadeNode::FindParentFadeNode(fade->m_pkParent);
    }
    apAttachNode->AttachChild(apChild3D, true);
    if (arChild.pParentCell) {
        BSPortalGraph* graph = TESObjectCELL_GetPortalGraph(arChild.pParentCell);
        if (graph)
            BSPortalGraph_DetachQAlwaysRenderChild(graph, apChild3D);
    }

    NiPoint3 position = arChild.data.Location;
    NiPoint3 angle = arChild.data.Angle;
    if (TESObjectREFR_IsMarker(&arChild)) {
        ReferenceDispatch& marker = static_cast<ReferenceDispatch&>(arChild);
        angle = marker.GetStartingAngle();
        position = marker.GetStartingLocation();
    }
    NiMatrix3 rot, rotparentinv;
    rot.FromEulerAnglesXYZ(angle.x, angle.y, angle.z);
    NiMatrix3_Inverse_Workshop(&initialtransform.m_Rotate, rotparentinv);
    rot = MultiplyRotation(rotparentinv, rot);
    apChild3D->m_kLocal.m_Rotate = rot;
    float inverseScale = 1.0f / initialtransform.m_fScale;
    apChild3D->m_kLocal.m_fScale = fabsf(TESObjectREFR_GetScale(&arChild) * inverseScale);
    NiPoint3 offset = (position - initialtransform.m_Translate) * inverseScale;
    apChild3D->m_kLocal.m_Translate = rotparentinv * offset;
    if (HasLoaded3D(arChild)) {
        bhkNPCollisionObject* collision = bhkUtilFunctions_FindFirstCollisionObject(apChild3D);
        PhysicsWorldLock lock(collision ? bhkNPCollisionObject_GetWorld(collision) : 0);
        TESObjectREFR_ExtraDataNS_AttachToParentPhysics(Parent3D(arParent), apChild3D);
    }
    if (root && apChild3D->TestFlag(12))
        root->m_uFlags |= 0x1000;
}
}
