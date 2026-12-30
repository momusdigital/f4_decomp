// Functions of bsshader/ImageSpaceEffectVatsTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include "Setting.h"
#include "BSTArray.h"
#include "shared/ImageSpaceEffectParam.h"
#include "MemoryManager.h"
#include "enums/BSGraphics.h"

// @f4 0x142833b20  bsshader/ImageSpaceEffectVatsTarget.cpp:48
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

  void SetAt(unsigned index, const T &value) {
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
  char textureAndOutputState[88];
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

class NiTexture {
public:
  virtual ~NiTexture();
  virtual void DeleteThis();
  long referenceCount;
  void IncRefCount() { _InterlockedIncrement(&referenceCount); }
  void DecRefCount() {
    unsigned remaining = _InterlockedDecrement(&referenceCount);
    if (remaining == 0)
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value = 0) : ptr(value) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  NiPointer &operator=(const NiPointer &other) {
    T *next = other.ptr;
    T *old = ptr;
    if (old == next)
      return *this;
    if (next)
      next->IncRefCount();
    ptr = next;
    if (!old)
      return *this;
    old->DecRefCount();
    return *this;
  }
};
struct ImageSpaceTexture {
  bool bForceAniso;
  NiPointer<NiTexture> pTexture;
  int iRenderTarget, iDepthBuffer, iStencilBuffer;
  int iFilterMode, iClampMode;
  bool AcquiredTarget;
  ImageSpaceTexture()
      : bForceAniso(false), iRenderTarget(-1), iDepthBuffer(-1),
        iStencilBuffer(-1), iFilterMode(0), iClampMode(0),
        AcquiredTarget(false) {}
  static void *operator new(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
class ImageSpaceEffectVatsTarget : public ImageSpaceEffect {
public:
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *);
  NiPointer<NiTexture> spEffectsTexture, spVScanTexture;
};
extern bool ImageSpaceEffectVatsTarget_UseOverrideColor;
extern void NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(void *, unsigned);
extern void ImageSpaceEffect_SetTexture(ImageSpaceEffect *, int, ImageSpaceTexture *, int);
extern void ImageSpaceTexture_SetTextureRenderTarget(ImageSpaceTexture *, int);
extern void ImageSpaceTexture_SetClampMode(ImageSpaceTexture *, int);
extern void BSShaderManager_GetTexture(const char *, bool, NiPointer<NiTexture> &, bool,
                          bool, bool);
extern void ImageSpaceTexture_SetTexture(ImageSpaceTexture *, NiTexture *);
extern void ImageSpaceEffect_SetEffectInputs_4(ImageSpaceEffect *, int, int, int, int, int, int, int,
                          int, int);
extern void ImageSpaceEffect_SetEffect(ImageSpaceEffect *, int, ImageSpaceEffect *,
                          ImageSpaceEffectParam *, int);

// src: PC_PDB_2019 0x142833b20
void ImageSpaceEffectVatsTarget::Setup(ImageSpaceManager *apManager,
                                       ImageSpaceEffectParam *) {
  ImageSpaceEffectVatsTarget_UseOverrideColor = false;
  SetEffectCount(1);
  NiTArray_ImageSpaceTexture_NiTMallocInterface_ImageSpaceTexture_SetSize(&pTextures, 5);
  ImageSpaceEffect_SetTexture(this, 2, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ImageSpaceTexture *ptex = pTextures.data[2];
  ImageSpaceTexture_SetTextureRenderTarget(ptex, 15);
  ImageSpaceTexture_SetClampMode(ptex, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);
  ImageSpaceEffect_SetTexture(this, 3, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ptex = pTextures.data[3];
  NiPointer<NiTexture> texture;
  BSShaderManager_GetTexture("Textures\\VatsFX\\VatsFX.dds", true, texture, false, false,
                false);
  spEffectsTexture = texture;
  ImageSpaceTexture_SetTexture(ptex, spEffectsTexture.ptr);
  ImageSpaceTexture_SetClampMode(ptex, BSGraphics::TEXTURE_ADDRESS_MODE_WRAP_S_WRAP_T);
  ImageSpaceEffect_SetTexture(this, 4, new ImageSpaceTexture, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ptex = pTextures.data[4];
  BSShaderManager_GetTexture("Textures\\AnimObjects\\Pipboy\\PipboyVScan.dds", true, texture,
                false, false, false);
  spVScanTexture = texture;
  ImageSpaceTexture_SetTexture(ptex, spVScanTexture.ptr);
  ImageSpaceTexture_SetClampMode(ptex, BSGraphics::TEXTURE_ADDRESS_MODE_CLAMP_S_CLAMP_T);

  ImageSpaceShaderParam *param = new ImageSpaceShaderParam;
  ImageSpaceShader *shader =
      static_cast<ImageSpaceShader *>(apManager->pEffectList.data[162]);
  shader->bIsActive = true;
  ImageSpaceShaderParam_ResizeConstantGroup(param, shader->vertexConstants - 1, shader->pixelConstants);
  pEffectParamList.SetAt(0, param);
  ImageSpaceEffect_SetEffectInputs_4(this, 0, 1, 2, 3, 4, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST, BSGraphics::TEXTURE_FILTER_MODE_NEAREST);
  ImageSpaceEffect_SetEffect(this, 0, shader, param, 0);
}

// @f4 0x142c09430
// src: PC_PDB_2019 0x142b4bcf0: fVatsEffectScanlineFrequency. One definition, two functions: its dynamic initializer 0x142b4bcf0 and its atexit
// destructor 0x142c09430.
SettingT<INISettingCollection> fVatsEffectScanlineFrequency("fVatsEffectScanlineFrequency:VATS", 180.0f);
