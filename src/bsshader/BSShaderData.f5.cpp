// Functions of bsshader/BSShaderData in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "NiAVObject.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/NiExtraDataContainer.h"
#include "types/BSShaderMaterial.h"

// @f4 0x1427bd9e0  bsshader/BSShaderData.cpp:322
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSShaderData_AddShaderProperty {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class NiRTTI;
class NiNode;
class NiSwitchNode;
class NiTimeController;
class BSGeometry;
class NiObject : public NiRefObject {
public:
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
};

inline bool operator==(const NiPoint2 &l, const NiPoint2 &r) {
  return l.x == r.x && l.y == r.y;
}

class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  NiTimeController *m_spControllers;
  NiExtraDataContainer *pExtra;
};

class NiProperty : public NiObjectNET {};

class NiShadeProperty : public NiProperty {};

class BSShaderProperty : public NiShadeProperty {
public:
  void SetTexCoordOffset(const NiPoint2 &);
  void SetTexCoordScale(const NiPoint2 &);
  void SetMaterial(BSShaderMaterial *, bool);
  float fAlpha;
  int iLastRenderPassState;
  char passLists[40];
  BSShaderMaterial *pMaterial;
  char renderState[16];
};

class BSLightingShaderProperty : public BSShaderProperty {
public:
  void LoadTextureSet(const char *);
  void MakeValidForRendering(BSGeometry *);
};

class BSGrassShaderProperty : public BSLightingShaderProperty {
public:
  char lightingState[120];
  void SetTextureFile(const BSFixedString &);
  BSFixedString TextureFilename;
};

class BSSkyShaderProperty : public BSShaderProperty {
public:
  char skyState[40];
  void SetTextureFile(const BSFixedString &);
  BSFixedString TextureFilename;
  char blendAndLayer[8];
  int SkyObjectType;
};


class NiGeometry : public NiAVObject {
public:
  // Each slot holds one pointer. The assignment below updates both reference counts.
  NiProperty *spProperties[2];
};

class BSGeometry : public NiAVObject {
public:
  void AttachProperty(NiShadeProperty *);
};
struct BSShaderTextureSet {
  struct Interface {
    void *inherited[41];
    const char *(*GetTextureFilename)(BSShaderTextureSet *, unsigned);
  } *functions;
};

class BSEffectShaderProperty : public BSShaderProperty {};

class BSWaterShaderProperty : public BSShaderProperty {};

class BSShaderData : public BSIntrusiveRefCounted {
public:
  BSShaderProperty *GetShaderProperty();
  void SetupShaderFlags(BSShaderProperty *, NiAVObject *, bool, bool);
  void SetupDataLightingShader(BSLightingShaderProperty *);
  void SetupTexturesLightingShader(BSLightingShaderProperty *);
  void SetupEffectShaderProperty(BSEffectShaderProperty *);
  void SetupWaterShaderFlags(BSWaterShaderProperty *);
  char lightingState[108];
  BSFixedString materialPath;
  char shaderSettings[268];
  int iSkyTYpe;
  char textureParams[36];
  NiPoint2 UVoffset, UVScale;
  char textureData[20];
  // Only the pointer inside the texture handle is read.
  BSShaderTextureSet *spTextureSet;
  void AddShaderProperty(NiAVObject *apTarget, bool abLoadTextures);
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI, BSGrassShaderProperty_ms_RTTI, BSEffectShaderProperty_ms_RTTI, BSSkyShaderProperty_ms_RTTI, BSWaterShaderProperty_ms_RTTI;
extern const NiPoint2 NiPoint2_ZERO;
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &&);

inline void BSGrassShaderProperty::SetTextureFile(const BSFixedString &aFilename) {
  TextureFilename = aFilename;
}

inline void BSSkyShaderProperty::SetTextureFile(const BSFixedString &aFilename) {
  TextureFilename = aFilename;
}

inline void BSShaderProperty::SetTexCoordOffset(const NiPoint2 &aOffset) {
  if (pMaterial->kTexCoordOffset[0] == NiPoint2_ZERO && pMaterial->kTexCoordOffset[1] == NiPoint2_ZERO &&
      !(aOffset == NiPoint2_ZERO))
    iLastRenderPassState = 0x7fffffff;
  pMaterial->kTexCoordOffset[0] = aOffset;
  pMaterial->kTexCoordOffset[1] = aOffset;
}

inline void BSShaderProperty::SetTexCoordScale(const NiPoint2 &aScale) {
  pMaterial->kTexCoordScale[0] = aScale;
  pMaterial->kTexCoordScale[1] = aScale;
}

inline bool NiIsExactKindOf(const NiRTTI *type, const NiObject *object) {
  return object && object->GetRTTI() == type;
}

// src: PC_PDB_2019 0x1427bd9e0
void BSShaderData::AddShaderProperty(NiAVObject *apTarget, bool abLoadTextures) {
  BSShaderProperty *prop = GetShaderProperty();
  if (!prop)
    return;
  prop->SetMaterial(prop->pMaterial, true);
  SetupShaderFlags(prop, apTarget, true, false);
  if (materialPath.QLength())
    NiObjectNET_SetName(prop, static_cast<BSFixedString &&>(materialPath));

  BSLightingShaderProperty *lighting =
      (prop->GetRTTI() == &BSLightingShaderProperty_ms_RTTI || prop->GetRTTI() == &BSGrassShaderProperty_ms_RTTI)
          ? static_cast<BSLightingShaderProperty *>(prop)
          : 0;
  if (lighting) {
    SetupDataLightingShader(lighting);
    SetupTexturesLightingShader(lighting);
    if (abLoadTextures)
      lighting->LoadTextureSet(0);
  }

  BSEffectShaderProperty *effect =
      prop->GetRTTI() == &BSEffectShaderProperty_ms_RTTI ? static_cast<BSEffectShaderProperty *>(prop) : 0;
  if (effect)
    SetupEffectShaderProperty(effect);

  BSGrassShaderProperty *grass =
      NiIsExactKindOf(&BSGrassShaderProperty_ms_RTTI, prop) ? static_cast<BSGrassShaderProperty *>(prop) : 0;
  if (grass && spTextureSet) {
    grass->SetTextureFile(BSFixedString(spTextureSet->functions->GetTextureFilename(spTextureSet, 0)));
  }

  BSSkyShaderProperty *sky =
      prop->GetRTTI() == &BSSkyShaderProperty_ms_RTTI ? static_cast<BSSkyShaderProperty *>(prop) : 0;
  if (sky) {
    if (spTextureSet) {
      sky->SetTextureFile(BSFixedString(spTextureSet->functions->GetTextureFilename(spTextureSet, 0)));
    }
    sky->SkyObjectType = iSkyTYpe;
  }

  BSWaterShaderProperty *water =
      prop->GetRTTI() == &BSWaterShaderProperty_ms_RTTI ? static_cast<BSWaterShaderProperty *>(prop) : 0;
  if (water)
    SetupWaterShaderFlags(water);

  prop->SetTexCoordOffset(UVoffset);
  prop->SetTexCoordScale(UVScale);

  if (apTarget->IsGeometry())
    static_cast<BSGeometry *>(apTarget)->AttachProperty(prop);
  else {
    NiProperty *&slot = static_cast<NiGeometry *>(apTarget)->spProperties[1];
    if (slot != prop) {
      NiProperty *old = slot;
      prop->IncRefCount();
      slot = prop;
      if (old)
        old->DecRefCount();
    }
  }

  if (lighting && abLoadTextures && apTarget->IsGeometry())
    lighting->MakeValidForRendering(static_cast<BSGeometry *>(apTarget));
}
}   // namespace ns_BSShaderData_AddShaderProperty
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
