// Functions of bsshader/ImageSpaceEffectBlurCS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stddef.h>
#include "shared/ImageSpaceEffectParam.h"
#include "enums/BSGraphics.h"

// @f4 0x1428d3240  bsshader/ImageSpaceEffectBlurCS.cpp:70
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);

class ImageSpaceShaderParam : public ImageSpaceEffectParam {
public:
  char constantGroupState[0x90];
  ImageSpaceShaderParam();
  static void *operator new(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(n, 0, false);
  }
};
void ImageSpaceShaderParam_ResizeConstantGroup(ImageSpaceShaderParam *, int, int);
template <class T> struct EffectArray {
  void *vtable;
  T *data;
  unsigned short capacity, size, used, growBy;

  void SetAt(unsigned short index, const T &value) {
    if (index >= size) {
      size = static_cast<unsigned short>(index + 1);
      if (value)
        ++used;
    } else if (value) {
      if (!data[index])
        ++used;
    } else if (data[index]) {
      --used;
    }
    data[index] = value;
  }
};

struct ImageSpaceTexture;
class ImageSpaceManager;
class ImageSpaceEffect {
public:
  void SetEffectCount(unsigned);
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
  bool bIsActive, bParamsChanged;
  EffectArray<ImageSpaceEffect *> pEffectList;
  EffectArray<ImageSpaceEffectParam *> pEffectParamList;
  EffectArray<ImageSpaceTexture *> pTextures;
  char textureAndOutputState[80];
  bool useCompute;
  char outputState[7];
};
struct ShaderBase {
  virtual void Bind();
  char shaderState[0x110];
};
struct ImageSpaceShader : ShaderBase, ImageSpaceEffect {
  char constantGroupState[0x1f0 - 0x118 - 176];
  int vertexConstants;
  char pixelGroupState[0x14];
  int pixelConstants;
};
class ImageSpaceManager {
public:
  int ScissorRect[4];
  EffectArray<ImageSpaceEffect *> pEffectList;
};

class ImageSpaceEffectBlurCS : public ImageSpaceEffect {
  int iRadius;
  bool bBrightPass, bHDRPass;
  int iBlurWidth, iBlurHeight;

public:
  virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
};
extern void ImageSpaceShaderParam_SetBlurClearMode(ImageSpaceShaderParam *);
extern void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void *, unsigned);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);
extern void ImageSpaceEffect_SetEffectInputs(ImageSpaceEffect *, int, int, int);
extern void ImageSpaceEffect_SetEffectInputs_2(ImageSpaceEffect *, int, int, int, int, int);
// src: PC_PDB_2019 0x1428d3240
void ImageSpaceEffectBlurCS::Setup(ImageSpaceManager *apManager,
                                   ImageSpaceEffectParam *) {
  SetEffectCount(2);
  if (bBrightPass)
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pTextures, 4);
  else
    NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pTextures, 3);
  unsigned vertical = 138, horizontal = 121;
  if (iBlurHeight == 180)
    vertical = 138;
  else if (iBlurHeight == 270)
    vertical = 139;
  else if (iBlurHeight == 1024)
    vertical = 140;
  if (iBlurWidth == 320)
    horizontal = 121;
  else if (iBlurWidth == 480)
    horizontal = 122;
  else if (iBlurWidth == 1024)
    horizontal = 123;
  ImageSpaceShaderParam *p = new ImageSpaceShaderParam;
  ImageSpaceShader *s =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[vertical]);
  s->useCompute = true;
  ImageSpaceShaderParam_ResizeConstantGroup(p, s->vertexConstants - 1, s->pixelConstants);
  ImageSpaceShaderParam_SetBlurClearMode(p);
  pEffectParamList.SetAt(0, p);
  if (bBrightPass)
    ImageSpaceEffect_SetEffectInputs_2(this, 0, 1, 3, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  else
    ImageSpaceEffect_SetEffectInputs(this, 0, 1, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ImageSpaceEffect_SetEffect(this, 0, s, p, 2);
  p = new ImageSpaceShaderParam;
  s = static_cast<ImageSpaceShader *>(apManager->pEffectList.data[horizontal]);
  s->useCompute = true;
  ImageSpaceShaderParam_ResizeConstantGroup(p, s->vertexConstants - 1, s->pixelConstants);
  ImageSpaceShaderParam_SetBlurClearMode(p);
  pEffectParamList.SetAt(1, p);
  ImageSpaceEffect_SetEffectInputs(this, 1, 2, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ImageSpaceEffect_SetEffect(this, 1, s, p, 0);
}
