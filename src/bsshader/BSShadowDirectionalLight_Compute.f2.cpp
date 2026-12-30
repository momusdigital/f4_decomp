// Functions of bsshader/BSShadowDirectionalLight_Compute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x14286d950  bsshader/BSShadowDirectionalLight_Compute.cpp:47
class BSIStream;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *) throw();

public:
  void *Allocate(unsigned __int64, unsigned, bool) throw();
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};

class BSComputeShader {
public:
  BSComputeShader(const char *) throw();
  unsigned int LoadTechniquesFromStream(BSIStream *) throw();
  static void *operator new(unsigned __int64 size) {
    return MemoryManager::GetSingleton()->Allocate(size, 0, false);
  }
  static void operator delete(void *) {}
  char data[0x50];
};

namespace BSGraphics {
class StructuredBuffer;
class Renderer {
public:
  StructuredBuffer *CreateStructuredBuffer(unsigned int, unsigned int, bool,
                                           bool, const void *, bool, bool) throw();
};
} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern BSGraphics::StructuredBuffer *BSShadowDirectionalLight_Compute_pSBPartition;
extern BSGraphics::StructuredBuffer *BSShadowDirectionalLight_Compute_pSBBound;
extern BSComputeShader *BSShadowDirectionalLight_Compute_pSDSMCS;
extern unsigned int BSShadowDirectionalLight_Compute_uitechniquebase;

namespace BSShadowDirectionalLight_Compute {
void InitSDM(BSIStream *apStream);
}

// src: PC_PDB_2019 0x14286d950
void BSShadowDirectionalLight_Compute::InitSDM(BSIStream *apStream) {
  BSShadowDirectionalLight_Compute_pSBPartition = BSGraphics_gRenderer.CreateStructuredBuffer(0x20, 2, true, true, 0, false, false);
  BSShadowDirectionalLight_Compute_pSBBound = BSGraphics_gRenderer.CreateStructuredBuffer(0x20, 2, true, true, 0, false, false);
  BSShadowDirectionalLight_Compute_pSDSMCS = new BSComputeShader("SDSM");
  BSShadowDirectionalLight_Compute_pSDSMCS->LoadTechniquesFromStream(apStream);
  unsigned int uiWidth = (unsigned int)(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
  unsigned int uiHeight = (unsigned int)(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
  float fAspect = (float)uiWidth / (float)uiHeight;
  if (fabsf(fAspect - 1.7777778f) <= 0.0001f && (uiWidth + 63) / 64 == uiWidth / 64 &&
      uiHeight / 36 == (uiHeight + 35) / 36)
    BSShadowDirectionalLight_Compute_uitechniquebase = 3;
  else if (fabsf(fAspect - 1.6f) <= 0.0001f && (uiWidth + 63) / 64 == uiWidth / 64 &&
           uiHeight / 40 == (uiHeight + 39) / 40)
    BSShadowDirectionalLight_Compute_uitechniquebase = 7;
}
