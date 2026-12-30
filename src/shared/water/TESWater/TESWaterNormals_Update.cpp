#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"
#include "shared/BSTAtomicValue.h"

class TESWaterForm;
class NiTexture;
class BSWaterShaderMaterial;
struct NiColorA;

// Callers test the low 32 bits of the result before requesting the name.
extern int TESWaterForm_GetNoiseTextureNameLength(TESWaterForm *self, unsigned int auiWhich);
extern char const *TESWaterForm_GetNoiseTextureName(TESWaterForm *self, unsigned int auiWhich);

extern "C" float sinf(float);
extern "C" float cosf(float);
extern "C" float fmodf(float, float);

class NiTexture : public NiRefObject {};

static __forceinline void AssignTexture(NiPointer<NiTexture>& slot, NiTexture* texture) {
  NiTexture* previous = slot.m_pObject;
  if (previous != texture) {
    if (texture) texture->IncRefCount();
    slot.m_pObject = texture;
    if (previous) previous->DecRefCount();
  }
}

static __forceinline void AssignDefault(NiPointer<NiTexture>& slot, const NiPointer<NiTexture>& incoming) {
  NiTexture* previous = slot.m_pObject;
  NiTexture* texture = incoming.m_pObject;
  if (previous != texture) {
    if (texture) texture->IncRefCount();
    slot.m_pObject = texture;
    if (previous) previous->DecRefCount();
  }
}


struct TextureEntry {
  unsigned file, ext, dir;
  BSTAtomicValue<volatile unsigned> ctrl;
  void *stream;
  TextureEntry *next;
  NiTexture *data;
};

struct TextureHandle {
  TextureEntry *entry;
  bool IsReady() const {
    unsigned s = entry->ctrl.value & 0x70000000;
    return s == 0x30000000 || s == 0x40000000;
  }
  NiTexture *Get() const { return entry->data; }
};

// The output parameter receives the address of the selected texture handle.
extern int BSTextureDB_Request_char(char const *apNameText, TextureHandle &aResult,
                         bool abAllowSearch, bool abIsCubeMap,
                         unsigned int auiLoadLevel, unsigned int auiPriority,
                         bool abReplicateCubeMap, bool abIsSRGB,
                         bool aAllowDegrade);

extern NiPointer<NiTexture> BSGraphics_gState_pDefaultTextureNormalMap_m_pObject;
extern float BSShaderManager_St_fTimerValues_1;
static const float degreesToRadians = 0.017453292519943295f;

struct NiColorA {
  float r, g, b, a;
  NiColorA(float fR, float fG, float fB, float fA) : r(fR), g(fG), b(fB), a(fA) {}
};
class TESWaterForm {
public:
  char baseAndUpdateFlags[0x34];
  NiColorA fTexScroll0, fTexScroll1, fTexScroll2;
  char texturesAndSettings[0xb0 - 0x64];
  struct WaterShaderData {
    char settingsBeforeWind[0x80];
    float NoiseWindDirectionA[3];
    float NoiseWindSpeedA[3];
  } Data;
  char remainingWaterData[0x200 - 0x148];
  bool bResetNoiseTextures;
};

class BSWaterShaderMaterial {
public:
  char settingsAndReflectionMap[0x40];
  NiPointer<NiTexture> spNormalMap01, spNormalMap02, spNormalMap03;
  NiPointer<NiTexture>& NormalMap(unsigned i) {
    return i == 0 ? spNormalMap01 : i == 1 ? spNormalMap02 : spNormalMap03;
  }
  char colorsAndShaderParameters[0x108 - 0x58];
  NiColorA kNormalsScroll1;
  NiColorA kNormalsScroll2;
};

class TESWaterNormals : public NiRefObject {
public:
  unsigned char ucFlags;
  TESWaterForm *pWaterType;
  float fNoiseScale;
  BSWaterShaderMaterial *spWaterMaterial;
  TextureHandle hNormalMap01;
  TextureHandle hNormalMap02;
  TextureHandle hNormalMap03;
  void Update();
  __forceinline void SetTex(TextureHandle &h, unsigned i) {
    NiTexture *t = 0;
    if (h.entry && h.IsReady())
      t = h.Get();
    if (t)
      AssignTexture(spWaterMaterial->NormalMap(i), t);
    else if (!spWaterMaterial->NormalMap(i).m_pObject) {
      if (i == 0)
        AssignDefault(spWaterMaterial->NormalMap(i), BSGraphics_gState_pDefaultTextureNormalMap_m_pObject);
      else
        AssignTexture(spWaterMaterial->NormalMap(i), BSGraphics_gState_pDefaultTextureNormalMap_m_pObject.m_pObject);
    }
  }
};

static __forceinline void Wrap(float &x) {
  if (x > 1.0f)
    x = fmodf(x, 1.0f);
  else if (x < 0.0f)
    x = fmodf(x, 1.0f) + 1.0f;
}

static __forceinline void Scroll(float &u, float &v, float angle,
                                 const float &amp, float dt) {
  const float t = angle * degreesToRadians;
  u += sinf(t) * (dt * amp);
  v += cosf(t) * (dt * amp);
}

// src: PC_PDB_2019 0x1407dc720
void TESWaterNormals::Update() {
  TESWaterForm *w = pWaterType;
  if (!w)
    return;
  if (w->bResetNoiseTextures) {
    if (TESWaterForm_GetNoiseTextureNameLength(w, 0))
      BSTextureDB_Request_char(TESWaterForm_GetNoiseTextureName(w, 0), hNormalMap01, false, false, 0, 0,
                    false, false, true);
    if (TESWaterForm_GetNoiseTextureNameLength(w, 1))
      BSTextureDB_Request_char(TESWaterForm_GetNoiseTextureName(w, 1), hNormalMap02, false, false, 0, 0,
                    false, false, true);
    if (TESWaterForm_GetNoiseTextureNameLength(w, 2))
      BSTextureDB_Request_char(TESWaterForm_GetNoiseTextureName(w, 2), hNormalMap03, false, false, 0, 0,
                    false, false, true);
    w->bResetNoiseTextures = false;
  }
  SetTex(hNormalMap01, 0);
  SetTex(hNormalMap02, 1);
  SetTex(hNormalMap03, 2);
  float windDirection0 = w->Data.NoiseWindDirectionA[0];
  float dt = BSShaderManager_St_fTimerValues_1;
  float windDirection1 = w->Data.NoiseWindDirectionA[1];
  float windDirection2 = w->Data.NoiseWindDirectionA[2];
  float radians = windDirection0 * degreesToRadians;
  float firstOffset = w->fTexScroll0.r += sinf(radians) * (dt * w->Data.NoiseWindSpeedA[0]);
  w->fTexScroll0.g += cosf(radians) * (dt * w->Data.NoiseWindSpeedA[0]);
  Scroll(w->fTexScroll1.r, w->fTexScroll1.g, windDirection1, w->Data.NoiseWindSpeedA[1], dt);
  Scroll(w->fTexScroll2.r, w->fTexScroll2.g, windDirection2, w->Data.NoiseWindSpeedA[2], dt);

  if (firstOffset > 1.0f) w->fTexScroll0.r = fmodf(firstOffset, 1.0f);
  else if (firstOffset < 0.0f) w->fTexScroll0.r = fmodf(firstOffset, 1.0f) + 1.0f;
  Wrap(w->fTexScroll0.g);
  Wrap(w->fTexScroll1.r);
  Wrap(w->fTexScroll1.g);
  Wrap(w->fTexScroll2.r);
  Wrap(w->fTexScroll2.g);
  spWaterMaterial->kNormalsScroll1 = NiColorA(w->fTexScroll0.r, w->fTexScroll0.g, w->fTexScroll1.r, w->fTexScroll1.g);
  spWaterMaterial->kNormalsScroll2 = NiColorA(w->fTexScroll2.r, w->fTexScroll2.g, spWaterMaterial->kNormalsScroll2.b, spWaterMaterial->kNormalsScroll2.a);
}

