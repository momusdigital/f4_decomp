#include "f4_common.h"

class BGSModelMaterialSwap;
class TESFile;
class BGSModelMaterialSwap {
public:
    static void LoadColorRemappingIndexChunk(::BGSModelMaterialSwap * apModel, ::TESFile * apFile);
};
class TESFile {
public:
    bool GetChunkData(void *, unsigned int);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140052e10
void BGSModelMaterialSwap::LoadColorRemappingIndexChunk(::BGSModelMaterialSwap * apModel, ::TESFile * apFile)
{
    uint8_t * a1 = (uint8_t *)apModel;
    uint8_t * a2 = (uint8_t *)apFile;
    MemoryContextScope ctx0(0x62);
    if ((a2 != (uint8_t *)0x0) && (a1 != (uint8_t *)0x0)) {
        ((::TESFile *)(a2))->GetChunkData((void *)(a1 + 0x38), 4);
    }
    return;
}
