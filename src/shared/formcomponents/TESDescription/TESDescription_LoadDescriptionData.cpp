#include "f4_common.h"

class BGSLocalizedStringDL;
class TESDescription;
class TESFile;
class BGSLocalizedStringDL {
public:
    void LoadChunk(::TESFile &);
};
class TESDescription {
public:
    static void LoadDescriptionData(::TESDescription * apDesc, ::TESFile * apFile);
};
class TESFile {
public:
    unsigned int GetOffsetChunk();
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14014fc20
void TESDescription::LoadDescriptionData(::TESDescription * apDesc, ::TESFile * apFile)
{
    uint8_t * a1 = (uint8_t *)apDesc;
    uint8_t * a2 = (uint8_t *)apFile;
    int v2;

    MemoryContextScope ctx0(0x62);
    if ((a1 != (uint8_t *)0x0) && (a2 != (uint8_t *)0x0)) {
        ((::BGSLocalizedStringDL *)((uint8_t *)(a1 + 0x10)))->LoadChunk(*(::TESFile *)(a2));
        *(uint32_t *)(a1 + 8) = *(uint32_t *)(a2 + 0x2c0);
        v2 = ((int)(((::TESFile *)(a2))->GetOffsetChunk()));
        *(int *)(a1 + 0xc) = v2;
    }
    return;
}
