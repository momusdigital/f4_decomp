// Functions of bsshader/shaders/BSDFTiledLighting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>

// @f4 0x14286dc90  bsshader/shaders/BSDFTiledLighting.cpp:74
class BSIStream;
extern SettingT<INIPrefSettingCollection> bComputeShaderDeferredTiledLighting;

namespace SettingHandlerMap {
void SettingUpdated(const Setting &);
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
class MemoryManager {
protected:
  static void UpdateInitState(char *, unsigned *);

public:
  void *Allocate(unsigned __int64, unsigned, bool);
  static MemoryManager *GetSingleton() {
    if (MemoryManager_Instance_uiinitFence != 2)
      UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
  }
};

class BSComputeShader {
public:
  BSComputeShader(const char *);
  unsigned int LoadTechniquesFromStream(BSIStream *);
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
                                           bool, const void *, bool, bool);
};
} // namespace BSGraphics

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern unsigned int BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern unsigned int BSDFTiledLighting_uiThreads;
extern unsigned int BSDFTiledLighting_uiThreads_1;
extern unsigned int BSDFTiledLighting_uiBuffer;
extern BSComputeShader *BSDFTiledLighting_pDFTLCS;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBLightData;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBLightData_1;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBLightIndices;
extern BSGraphics::StructuredBuffer *BSDFTiledLighting_pSBDepthBound;
extern void *BSDFTiledLighting_uiNumLights;
extern char BSDFTiledLighting_pLightDataList[60000];

namespace BSDFTiledLighting {
void InitSDM(BSIStream *apStream);
}

// src: PC_PDB_2019 0x14286dc90
void BSDFTiledLighting::InitSDM(BSIStream *apStream) {
  unsigned int uiWidth = (unsigned int)(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
  unsigned int uiHeight = (unsigned int)(BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
  if (bComputeShaderDeferredTiledLighting.uValue.b) {
    bComputeShaderDeferredTiledLighting.uValue.b = true;
    SettingHandlerMap::SettingUpdated(bComputeShaderDeferredTiledLighting);
    BSDFTiledLighting_uiThreads = (uiWidth + 7) >> 3;
    BSDFTiledLighting_uiThreads_1 = (uiHeight + 7) >> 3;
  }
  BSDFTiledLighting_pDFTLCS = new BSComputeShader("DFTiledLighting");
  BSDFTiledLighting_pDFTLCS->LoadTechniquesFromStream(apStream);
  if (bComputeShaderDeferredTiledLighting.uValue.b) {
    unsigned int uiTileCount = BSDFTiledLighting_uiThreads * BSDFTiledLighting_uiThreads_1;
    BSDFTiledLighting_pSBLightData = BSGraphics_gRenderer.CreateStructuredBuffer(0x30, 625, false, false, 0, false, true);
    BSDFTiledLighting_pSBLightData_1 = BSGraphics_gRenderer.CreateStructuredBuffer(0x30, 625, false, false, 0, false, true);
    BSDFTiledLighting_pSBLightIndices = BSGraphics_gRenderer.CreateStructuredBuffer(0x200, uiTileCount, true, false, 0, false, false);
    BSDFTiledLighting_pSBDepthBound = BSGraphics_gRenderer.CreateStructuredBuffer(8, uiTileCount, true, false, 0, false, false);
    BSDFTiledLighting_uiNumLights = 0;
    memset(BSDFTiledLighting_pLightDataList, 0, sizeof(BSDFTiledLighting_pLightDataList));
    BSDFTiledLighting_uiBuffer = 0;
  }
}
