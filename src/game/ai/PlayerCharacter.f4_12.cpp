// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "NiObjectNET.h"
#include "types/TESEffectShader.h"
#include "types/ShaderReferenceEffect.h"
#include "types/BSShaderProperty.h"
#include "types/BSLightingShaderProperty.h"

// @f4 0x140ec4430  game/ai/PlayerCharacter.cpp:17130
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_PerkUtilities_UpdateGrenadeTrajectory {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    BSHandleRefObject *object = rEntry.spPointer;
    spSmartPointerOut = static_cast<TESObjectREFR *>(object);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class NiAlphaProperty;
class NiNode;
class NiAVObject;

// Only the primary virtual slots used by this scene are known.
struct ReferenceMethods {
    void* formMethods[80];
    void (*UpdateTransform)(TESObjectREFR*, bool);
    void* referenceMethods[59];
    NiAVObject* (*Get3D)(TESObjectREFR*);
};
struct SceneMethods {
    void* objectMethods[4];
    NiNode* (*AsNode)(NiAVObject*);
    void* netMethods[37];
    void (*AttachProperty)(NiAVObject*, NiAlphaProperty*);
    void* propertyMethods[2];
    void (*SetAppCulled)(NiAVObject*, bool);
    void* updateMethods[12];
    void (*AttachChild)(NiNode*, NiAVObject*, bool);
    void* childMethods[2];
    void (*DetachChild)(NiNode*, NiAVObject*);
};
struct EffectMethods {
    void* referenceEffectMethods[61];
    void (*Refresh)(ShaderReferenceEffect*);
};
template <class Methods, class Object>
static inline const Methods& MethodsOf(Object* object) {
    return **reinterpret_cast<const Methods* const*>(object);
}

class NiAVObject : public NiObjectNET {
public:
    static void *operator new(size_t);
    NiNode* AsNode() { return MethodsOf<SceneMethods>(this).AsNode(this); }
    void SetAppCulled(bool hidden) { MethodsOf<SceneMethods>(this).SetAppCulled(this, hidden); }
    void AttachProperty(NiAlphaProperty* property) { MethodsOf<SceneMethods>(this).AttachProperty(this, property); }
    NiTransform local;
    char sceneData[0xb0];
};
class NiNode : public NiAVObject {
public:
    NiNode(unsigned);
    void AttachChild(NiAVObject* child, bool first) { MethodsOf<SceneMethods>(this).AttachChild(this, child, first); }
    void DetachChild(NiAVObject* child) { MethodsOf<SceneMethods>(this).DetachChild(this, child); }
    struct ChildArray {
        void *vtable;
        NiPointer<NiAVObject>* data;
        unsigned short capacity, size, used, growBy;
    } m_kChildren;
    unsigned DirtyState;
    float fMeshLODFadeAmount;
    bool GetChild(unsigned index, NiAVObject*& child) const {
        if (index >= m_kChildren.size)
            return false;
        child = m_kChildren.data[index];
        return true;
    }
};
static inline NiAVObject* Get3D(TESObjectREFR* ref) {
    return MethodsOf<ReferenceMethods>(ref).Get3D(ref);
}

const float initialTime = 0.0f;
class NiUpdateData {
public:
    float fTime;
    class NiCamera *pCamera;
    unsigned Flags, RenderObjects, FadeNodeDepth;
    NiUpdateData(float delta = initialTime) : fTime(delta), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};
class BSTextureSet;

template <class T> class CurveArray : public BSTArray<T, BSTArrayHeapAllocator> {
public:
    ~CurveArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class BSBezierCurve {
public:
    BSBezierCurve();
    struct Sample {
        NiPoint3 Position;
        float fApproximateDistance;
    };
    CurveArray<NiPoint3> PointsA;
    CurveArray<Sample> SamplesA;
};

void *AllocateDefaultAlignedBytes(size_t);
class NiAlphaProperty : public NiRefObject {
public:
    NiAlphaProperty();
    static void *operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    char propertyData[0x18];
    unsigned short m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

extern float NiPoint3_ZERO_z, NiPoint3_ZERO_y, NiPoint3_ZERO;
extern float real_3b808081, real_bf800000, real_41200000, real_3f800000;
class NiColor {
public:
    float r, g, b;
    NiColor(float red, float green, float blue) : r(red), g(green), b(blue) {}
};
namespace BSProceduralGeometry { namespace BendableSpline {
struct GenerationParams {
    NiPoint3 StartPos;
    NiPoint3 EndPos;
    float fThickness;
    float fSegmentLength;
    float fSegmentLengthMult, fSlack, fFlexibility, fWindSensibility;
    bool bEndDetached;
    float fNumTiles;
    NiColor Color;
    unsigned short usNumSlices;
    unsigned char ucBendAxis;
    bool bScaleTextureCoords;
    GenerationParams()
        : StartPos(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z),
          EndPos(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z),
          fThickness(real_41200000), fSegmentLength(0.0f),
          fSegmentLengthMult(1.0f), fSlack(0.0f), fFlexibility(0.0f), fWindSensibility(0.0f),
          bEndDetached(false), fNumTiles(real_3f800000), Color(0.1f, 0.1f, 0.1f), usNumSlices(4),
          ucBendAxis(255), bScaleTextureCoords(true) {}
};

} }
using BSProceduralGeometry::BendableSpline::GenerationParams;

extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR*, const NiPoint3&);
extern void TESObjectREFR_SetOrientation(TESObjectREFR*, const NiMatrix3&);
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &&);
extern void BSProceduralGeometry_BendableSpline_CreateInstance_BSBezierCurve(NiNode *, const GenerationParams &, const BSBezierCurve &, BSTextureSet *, bool, bool);
extern BSLightingShaderProperty *BSLightingShaderProperty_FindPerPixelLighting(NiNode *);
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned, bool);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *, const BSFixedString &, bool, bool);
extern ShaderReferenceEffect *ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(TESObjectREFR *, TESEffectShader *, float, TESObjectREFR *, bool, bool, NiAVObject *, bool);
extern void NiAVObject_Update(NiAVObject*, NiUpdateData&);
extern RefHandle PerkUtilities_hGrenadeTrajectory;
extern BSFixedString GrenadeTrajectoryNameC;
extern NiPointer<ShaderReferenceEffect> PerkUtilities_spGrenadeTrajectoryEffect;
extern TESEffectShader *PerkGrenadeTrajectoryShader_DO_pForm;
extern unsigned short iPerkGrenadeTrajectorySplineSliceCount_uValue_str;
extern unsigned iPerkGrenadeTrajectorySplineColor_uValue_str;
extern float fPerkGrenadeTrajectorySplineThickness_uValue_str, fPerkGrenadeTrajectorySplineSegmentLength_uValue_str, fPerkGrenadeTrajectorySplineSegmentLengthMult_uValue_str;

namespace PerkUtilities {
bool CanShowTrajectory();
bool CalculateGrenadeTrajectory(NiPoint3 &, NiPoint3 &, NiMatrix3 &, BSBezierCurve &);

// src: PC_PDB_2019 0x140ec4430
void UpdateGrenadeTrajectory() {
    NiPointer<TESObjectREFR> spgrenadeTrajectory;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(PerkUtilities_hGrenadeTrajectory, spgrenadeTrajectory);
    if (!spgrenadeTrajectory)
        return;
    if (Get3D(spgrenadeTrajectory)) {
        NiPoint3A trajectoryStartLocation, trajectoryEndLocation;
        NiMatrix3 trajectoryOrientation;
        BSBezierCurve trajectory;
        if (CanShowTrajectory() &&
            CalculateGrenadeTrajectory(trajectoryStartLocation, trajectoryEndLocation,
                                       trajectoryOrientation, trajectory)) {
            TESObjectREFR_SetLocationOnReference(spgrenadeTrajectory, trajectoryStartLocation);
            TESObjectREFR_SetOrientation(spgrenadeTrajectory, trajectoryOrientation);
            MethodsOf<ReferenceMethods>(&*spgrenadeTrajectory).UpdateTransform(spgrenadeTrajectory, true);
            NiPointer<NiNode> node = new NiNode(0);
            NiObjectNET_SetName(node, (BSFixedString &&)GrenadeTrajectoryNameC);
            GenerationParams params;
            const BSBezierCurve::Sample* samples = static_cast<const BSBezierCurve::Sample*>(trajectory.SamplesA.data);
            params.StartPos = samples[0].Position;
            params.EndPos = samples[trajectory.SamplesA.size - 1].Position;
            params.fThickness = fPerkGrenadeTrajectorySplineThickness_uValue_str;
            params.fSegmentLength = fPerkGrenadeTrajectorySplineSegmentLength_uValue_str;
            params.fSegmentLengthMult = fPerkGrenadeTrajectorySplineSegmentLengthMult_uValue_str;
            params.usNumSlices = iPerkGrenadeTrajectorySplineSliceCount_uValue_str;
            params.ucBendAxis = 1;
            params.bScaleTextureCoords = false;
            params.fWindSensibility = 0.0f;
            params.Color.r = (iPerkGrenadeTrajectorySplineColor_uValue_str & 0xffu) * real_3b808081;
            params.Color.g = ((iPerkGrenadeTrajectorySplineColor_uValue_str >> 8) & 0xff) * real_3b808081;
            params.Color.b = (static_cast<unsigned short>(iPerkGrenadeTrajectorySplineColor_uValue_str >> 16) & 0xff) * real_3b808081;
            BSProceduralGeometry_BendableSpline_CreateInstance_BSBezierCurve(node, params, trajectory, 0, true, false);
            NiAlphaProperty *alpha = new NiAlphaProperty;
            alpha->m_uFlags |= 0x200;
            (&alpha->m_ucAlphaTestRef)[0] = 0xff;
            node->AttachProperty(alpha);
            BSLightingShaderProperty *lighting = BSLightingShaderProperty_FindPerPixelLighting(node);
            if (lighting)
                BSShaderProperty_SetFlag(lighting, 9, false);
            NiPointer<NiNode> parent = Get3D(spgrenadeTrajectory)->AsNode();
            parent->SetAppCulled(false);
            NiAVObject *named = BSUtilities_GetObjectByName(parent, GrenadeTrajectoryNameC, true, true);
            parent->DetachChild(named);
            NiAVObject *child;
            for (unsigned i = 0; parent->GetChild(i, child); ++i) {
                if (child) {
                    child->local.m_Translate = params.EndPos;
                }
            }
            parent->AttachChild(node, true);
            if (!PerkUtilities_spGrenadeTrajectoryEffect) {
                if (PerkGrenadeTrajectoryShader_DO_pForm)
                    PerkUtilities_spGrenadeTrajectoryEffect = ReferenceEffect_InstantiateTransientHitEffect_TESEffectShader(spgrenadeTrajectory, PerkGrenadeTrajectoryShader_DO_pForm, real_bf800000, 0, false, false, 0, false);
            } else {
                MethodsOf<EffectMethods>(&*PerkUtilities_spGrenadeTrajectoryEffect).Refresh(PerkUtilities_spGrenadeTrajectoryEffect);
            }
            NiUpdateData updateData;
            NiAVObject_Update(parent, updateData);
        } else {
            Get3D(spgrenadeTrajectory)->SetAppCulled(true);
        }
    }
}
}
}   // namespace ns_PerkUtilities_UpdateGrenadeTrajectory
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
