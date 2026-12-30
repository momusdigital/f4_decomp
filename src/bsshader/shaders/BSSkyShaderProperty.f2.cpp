// Functions of bsshader/shaders/BSSkyShaderProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/BSGeometry.h"
#include "types/BSSkyShader.h"
#include "types/BSLight.h"

// @f4 0x14287c400  bsshader/shaders/BSSkyShaderProperty.cpp:175
struct BSShaderAccumulator;
struct BSSkyShaderProperty;
struct NiTexture;

struct BSRenderPass {
  char passData[0x4c];
  unsigned char group;
};

extern BSSkyShader *BSSkyShader_pInstance;
extern NiTexture *BSGraphics_gState_pDefaultTexEffectMap_m_pObject;

struct RenderPassArray {
  BSRenderPass *head;
  void Clear();
  BSRenderPass *Add(BSSkyShader *, BSSkyShaderProperty *,
                              BSGeometry *, unsigned technique,
                              unsigned char lightCount = 0, BSLight *first = 0,
                              BSLight *second = 0, BSLight *third = 0,
                              BSLight *fourth = 0);
};

struct BSSkyShaderProperty {
  char shadeProperty[0x28];
  float alpha;
  int lastRenderPassState;
  unsigned __int64 flags;
  RenderPassArray renderPasses;
  char materialState[0x40];
  NiTexture *baseTexture;
  NiTexture *blendTexture;
  char skyState[0x10];
  float blend;
  unsigned short textureFlags;
  bool useDefaultTexture;
  unsigned char textureIndex;
  int skyObject;
  RenderPassArray *GetRenderPasses(BSGeometry *, unsigned,
                                   BSShaderAccumulator *);
};

// src: Sky shader property vtable and shader property render-pass interface.
RenderPassArray *BSSkyShaderProperty::GetRenderPasses(BSGeometry *apGeom,
                                                      unsigned auiRenderMode,
                                                      BSShaderAccumulator *) {
  RenderPassArray *result = 0;
  if (lastRenderPassState == 0x7fffffff) {
    renderPasses.Clear();
    BSRenderPass *pass;
    switch (skyObject) {
    case 1:
      pass = renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 8);
      pass->group = 23;
      break;
    case 3:
      if (blend > 0.0f) {
        useDefaultTexture = baseTexture == BSGraphics_gState_pDefaultTexEffectMap_m_pObject;
        if (!useDefaultTexture && blendTexture != BSGraphics_gState_pDefaultTexEffectMap_m_pObject)
          pass = renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 6);
        else
          pass = renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 7);
      } else {
        pass = renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 5);
      }
      pass->group = 19;
      break;
    case 5:
      renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 3);
      break;
    case 7:
      renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 2);
      break;
    default: {
      const bool usesSharedTechnique = skyObject == 2 || skyObject == 4;
      if (usesSharedTechnique) {
        renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 1);
      } else {
        renderPasses.Add(BSSkyShader_pInstance, this, apGeom, 4);
      }
      break;
    }
    }
    lastRenderPassState = 1;
  }
  if (auiRenderMode < 13 || auiRenderMode > 17)
    result = &renderPasses;
  return result;
}
