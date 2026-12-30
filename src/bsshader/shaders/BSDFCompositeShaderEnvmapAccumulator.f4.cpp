// Functions of bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14289c640  bsshader/shaders/BSDFCompositeShaderEnvmapAccumulator.cpp:54
class MemoryManager;

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);  // MemoryManager::UpdateInitState
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);  // MemoryManager::Allocate

struct HeapArray {
  static void *operator new[](size_t aSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), aSize, 0, false);
  }
};

struct EnvmapSlot : HeapArray {
  void *pFirst;
  unsigned int a, b;
  EnvmapSlot() : pFirst(0), a(0), b(0) {}
};
struct EnvmapCounter : HeapArray {
  unsigned int uiValue;
  EnvmapCounter() : uiValue(0) {}
};
struct EnvmapValue : HeapArray {
  unsigned int uiValue;
};

extern unsigned int BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
extern EnvmapSlot *BSDFCompositeShaderEnvmapAccumulator_sliceInfo;
extern EnvmapCounter *BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo;
extern EnvmapValue *BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd;

namespace BSDFCompositeShaderEnvmapAccumulator {
// src: PC_PDB_2019 0x14289c640
void Init() {
  unsigned int uiCount = BSDFCompositeShaderEnvmapAccumulator_iMaxNumberOfCubemapsPerFrame_uValue_str;
  BSDFCompositeShaderEnvmapAccumulator_sliceInfo = new EnvmapSlot[uiCount];
  BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo = new EnvmapCounter[uiCount];
  BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd = new EnvmapValue[uiCount];
  for (unsigned int i = 0; i < uiCount; ++i) {
    BSDFCompositeShaderEnvmapAccumulator_claimedSliceInfo[i].uiValue = 0;
    BSDFCompositeShaderEnvmapAccumulator_textureIdxToAdd[i].uiValue = 0;
  }
}
}  // namespace BSDFCompositeShaderEnvmapAccumulator
