// Functions of shared/formcomponents/TESDescription in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "types/TESDescription.h"

// @f4 0x14014fa60  shared/formcomponents/TESDescription.cpp:129
extern __declspec(thread) int32_t etMemContextS;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    int32_t saved;
};



// src: PC_PDB_2019 0x14014fa60
void TESDescription::CopyComponent(BaseFormComponent* apCopyFC) {
    MemoryContextScope scope(0x62);
    TESDescription* pCopy = dynamic_cast<TESDescription*>(apCopyFC);
    if (pCopy) {
        DescriptionText = pCopy->DescriptionText;
        uiFileOffset = pCopy->uiFileOffset;
        uiChunkOffset = pCopy->uiChunkOffset;
    }
}
