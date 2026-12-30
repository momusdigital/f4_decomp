#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "hknpCollisionTypes.h"

class Inventory3DManager;
class NiNode;
class NiCamera;

class NiColor {
public:
  NiColor(float aR, float aG, float aB) : r(aR), g(aG), b(aB) {}
  float r, g, b;
};

class NiBound {
public:
  NiPoint3 center;
  float radius;
};

class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned Flags, RenderObjects, FadeNodeDepth;
  NiUpdateData() : fTime(0.0f), pCamera(0), Flags(0), RenderObjects(0), FadeNodeDepth(0) {}
};

class NiAVObject : public NiRefObject {
public:
  virtual void GetRTTI();
  virtual void Unknown03();
  virtual NiNode *IsNode();
  void Update(NiUpdateData &arData);
  char pad10[0x30 - 0x10];
  NiTransform m_kLocal;
};

class TESBoundObject : public TESForm {};
class BGSTransform;
class BGSPreviewTransform {
public:
  void *vptr;
  BGSTransform *pTransform;
};
class BGSTransform : public TESForm {
public:
  void ApplyTo3D(NiAVObject *ap3D);
  struct TransformData {
    NiPoint3 Position;
    NiPoint3 Rotation;
    float fScale;
    float MinZoom;
    float MaxZoom;
  } Data;
  const TransformData *GetData() const { return &Data; }
};

static inline bool IsTemporary(const TESForm *f) { return (f->iFormFlags >> 14) & 1; }

namespace Interface3D {
class Renderer {
public:
  static Renderer *GetByName(const BSFixedString &astrName);
  void Offscreen_Set3D(NiAVObject *ap3D);
  void Offscreen_AddLight(NiPoint3 aTranslation, NiColor aDiffuse, NiColor aSpecular,
                          float afDimmerVal);
  char pad00[0x1b0];
  NiCamera *camera;
};

}
using Interface3D::Renderer;

extern bool RemoveScabbard(NiNode *apNode);
// The motion call passes the preset as a 32-bit integer.
extern bool bhkWorld_SetMotion(NiAVObject *apObject, int aeType, bool abRecurse, bool abForce,
                          bool abAllowActivate);
extern void Main_ForceUpgradeTextures(NiAVObject *apRoot, bool aUndo, bool aWait);
namespace nsInventory3DManager {
void CalcWorldBound(NiAVObject *apObject, NiBound &arBound);
}

struct LoadedInventoryModel {
  TESForm *pItemBase;
  TESBoundObject *pModelObj;
  NiPointer<NiAVObject> spModel;
  char pad18[0x90 - 0x18];
  unsigned __int64 hash;
  char pad98[0xa0 - 0x98];
};

// Both array calls take the address of the allocator at the start of the array.
extern void BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Remove(void *self, unsigned int aiIndex, unsigned int aiHowMany);
// Add receives the address of a by-value NiPointer. The caller acquires the reference
// before the only pointer store, and Add releases the transferred reference.
extern unsigned int BSTArray_Add_LoadedInventoryModel(void *self, TESForm *itemBase, TESBoundObject *model,
                                  NiAVObject **object, float radius, unsigned __int64 hash,
                                  NiCamera *camera);
// The empty array path passes null to the transform update, so the model is a pointer here.
extern void Inventory3DManager_UpdateModelTransform(Inventory3DManager *self, LoadedInventoryModel *apModel, float radius);

extern NiMatrix3 NiMatrix3_IDENTITY;

extern Setting fInventoryMenuLightX, fInventoryMenuLightY, fInventoryMenuLightZ, fInventoryLightDiffuseColorR, fInventoryLightDiffuseColorG,
    fInventoryLightDiffuseColorB, fInventoryLightRadius, fInventoryLightDimmerValue;
extern Setting fInventoryMenuLight2X, fInventoryMenuLight2Y, fInventoryMenuLight2Z, fInventoryLight2DiffuseColorR, fInventoryLight2DiffuseColorG,
    fInventoryLight2DiffuseColorB, fInventoryLight2Radius, fInventoryLight2DimmerValue;
extern Setting fInventoryMenuLight3X, fInventoryMenuLight3Y, fInventoryMenuLight3Z, fInventoryLight3DiffuseColorR, fInventoryLight3DiffuseColorG,
    fInventoryLight3DiffuseColorB, fInventoryLight3Radius, fInventoryLight3DimmerValue;

class Inventory3DManager {
protected:
  void UnloadModel(LoadedInventoryModel &aLoadedModel);
  void AddLoadedModel(TESForm *apItemBase, TESBoundObject *apModelObj,
                      NiPointer<NiAVObject> spItemModel, unsigned __int64 aHash);

public:
  void CenterOnBoundCenter();
  void RotateModel(const NiPoint2 &arXY);

  char pad00[0x10];
  bool bUseBoundForScale : 1;
  bool bStartedZoomThisFrame : 1;
  bool bUseStoredModelPosition : 1;
  bool bRotating : 1;
  bool bModelPositionInScreenCoords : 1;
  bool bCenterOnBoundCenter : 1;
  NiPoint3 ModelPosition;
  float ModelScale;
  char pad24[0x30 - 0x24];
  typedef BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> ModelArray;
  ModelArray LoadedModelsA;
  NiPoint3 InitialPosition;
  NiPoint3 StoredPostion;
  NiMatrix3 InitialRotation;
  NiMatrix3 StoredRotation;
  BSFixedString str3DRendererName;
  char padc8[0x120 - 0xc8];
  float fStoredXRotation;
  char pad124[0x12c - 0x124];
  float MinZoomModifier;
  float MaxZoomModifier;
  char pad134[0x13c - 0x134];
  bool AddedLightsToScene;
};

// src: PC_PDB_2019 0x14128c8d0
void Inventory3DManager::AddLoadedModel(TESForm *apItemBase, TESBoundObject *apModelObj,
                                        NiPointer<NiAVObject> spItemModel, unsigned __int64 aHash) {
  if (!spItemModel)
    return;
  if (apItemBase->cFormType == 0x2b)
    RemoveScabbard(spItemModel->IsNode());

  NiUpdateData updateData;
  spItemModel->Update(updateData);
  BGSPreviewTransform *pPreview = apModelObj->GetPreviewTransform();
  BGSTransform *pTransform = pPreview ? pPreview->pTransform : 0;
  LoadedInventoryModel *pLast = 0;
  // Both zoom limits check the transform and its data address independently.
  MinZoomModifier = (pTransform && pTransform->GetData()) ? pTransform->Data.MinZoom : -1.0f;
  MaxZoomModifier = (pTransform && pTransform->GetData()) ? pTransform->Data.MaxZoom : 1.0f;
  if (pTransform && !bUseStoredModelPosition) {
    pTransform->ApplyTo3D(spItemModel);
    float s = ModelScale;
    spItemModel->m_kLocal.m_fScale = s < 0.0f ? -s : s;
    spItemModel->Update(updateData);
    const NiTransform &local = spItemModel->m_kLocal;
    InitialPosition = local.m_Translate;
    InitialRotation = local.m_Rotate;
  } else {
    spItemModel->Update(updateData);
    spItemModel->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
  }
  bhkWorld_SetMotion(spItemModel, hknpMotionPropertiesId::PRESET_KEYFRAMED, true, false, true);
  if (LoadedModelsA.size == 7) {
    UnloadModel(*static_cast<LoadedInventoryModel *>(LoadedModelsA.data));
    BSTArray_LoadedInventoryModel_BSTArrayHeapAllocator_Remove(&LoadedModelsA, 0, 1);
  }

  ModelArray &models = LoadedModelsA;
  const unsigned notFound = ~0u;
  unsigned index = notFound;
  for (unsigned i = 0; i < models.size && index == notFound; ++i) {
    LoadedInventoryModel &model = static_cast<LoadedInventoryModel *>(models.data)[i];
    bool bMatch;
    // Special previews use the item hash to distinguish instances of the same model.
    if (apModelObj->cFormType != 0x2b && apModelObj->cFormType != 0x1d &&
        (apModelObj->cFormType != 0x24 || !IsTemporary(apModelObj)) &&
        apModelObj->cFormType != 0x2c)
      bMatch = model.pModelObj == apModelObj;
    else
      bMatch = model.hash == aHash;
    if (bMatch)
      index = i;
  }

  NiBound bound;
  bound.center = NiPoint3::ZERO;
  bound.radius = 0.0f;
  nsInventory3DManager::CalcWorldBound(spItemModel, bound);
  Renderer *pRenderer = Renderer::GetByName(str3DRendererName);
  NiCamera *pCamera = pRenderer->camera;
  float fRadius;

  if (index == notFound) {
    NiAVObject *pModel = spItemModel;
    if (pModel)
      pModel->IncRefCount();
    NiAVObject *retained = pModel;
    fRadius = bound.radius;
    BSTArray_Add_LoadedInventoryModel(&models, apItemBase, apModelObj, &retained, fRadius, aHash, pCamera);
  } else {
    fRadius = bound.radius;
  }

  CenterOnBoundCenter();
  if (fStoredXRotation != 0.0f) {
    NiPoint2 kRot(fStoredXRotation, 0.0f);
    RotateModel(kRot);
  }
  fStoredXRotation = 0.0f;
  if (models.size)
    pLast = &static_cast<LoadedInventoryModel *>(models.data)[models.size - 1];
  Inventory3DManager_UpdateModelTransform(this, pLast, fRadius);
  Main_ForceUpgradeTextures(spItemModel, false, false);
  pRenderer->Offscreen_Set3D(spItemModel);

  if (!AddedLightsToScene) {
    // The red component of each specular color carries the light radius.
    {
      const NiPoint3 position =
          NiPoint3(fInventoryMenuLightX.Float(), fInventoryMenuLightY.Float(), fInventoryMenuLightZ.Float());
      pRenderer->Offscreen_AddLight(
          position, NiColor(fInventoryLightDiffuseColorR.Float(), fInventoryLightDiffuseColorG.Float(), fInventoryLightDiffuseColorB.Float()),
          NiColor(fInventoryLightRadius.Float(), 0.0f, 0.0f), fInventoryLightDimmerValue.Float());
    }
    {
      const NiPoint3 position =
          NiPoint3(fInventoryMenuLight2X.Float(), fInventoryMenuLight2Y.Float(), fInventoryMenuLight2Z.Float());
      pRenderer->Offscreen_AddLight(
          position, NiColor(fInventoryLight2DiffuseColorR.Float(), fInventoryLight2DiffuseColorG.Float(), fInventoryLight2DiffuseColorB.Float()),
          NiColor(fInventoryLight2Radius.Float(), 0.0f, 0.0f), fInventoryLight2DimmerValue.Float());
    }
    {
      const NiPoint3 position =
          NiPoint3(fInventoryMenuLight3X.Float(), fInventoryMenuLight3Y.Float(), fInventoryMenuLight3Z.Float());
      pRenderer->Offscreen_AddLight(
          position, NiColor(fInventoryLight3DiffuseColorR.Float(), fInventoryLight3DiffuseColorG.Float(), fInventoryLight3DiffuseColorB.Float()),
          NiColor(fInventoryLight3Radius.Float(), 0.0f, 0.0f), fInventoryLight3DimmerValue.Float());
    }
    AddedLightsToScene = true;
  }
}
