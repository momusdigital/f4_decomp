// Functions of shared/distantterrain/BGSTerrainVisibilityData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1407cb3a0  shared/distantterrain/BGSTerrainVisibilityData.cpp:76
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
class BSBitFieldHeapAllocator {
public:
    unsigned* allocation;
    void Allocate(unsigned words);
    BSBitFieldHeapAllocator() : allocation(0) {}
};
template<class Allocator> class BSBitField : public Allocator {
    union { unsigned* heap; unsigned local; };
    unsigned words;
public:
    static void* operator new(size_t bytes) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(bytes, 0, false);
    }
    explicit BSBitField(unsigned bits) : heap(0), words((bits + 31) / 32) {
        if (words > 1) {
            Allocate(words);
            heap = allocation;
        }
    }
    void BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(unsigned flags);
    unsigned* Data() { return words > 1 ? heap : &local; }
};
class TESFile {
public:
    char fileState[0x2b8];
    unsigned chunkSize;
    bool GetChunkData(void*, unsigned);
};
class BGSTerrainVisibilityData {
    BSBitField<BSBitFieldHeapAllocator>* field;
public:
    void Load(TESFile*);
};
void BGSTerrainVisibilityData::Load(TESFile* apFile) {
    if (apFile) {
        unsigned bytes = apFile->chunkSize;
        if (bytes) {
            if (field) field->BSBitField_BSBitFieldHeapAllocator_scalar_deleting_dtor(1);
            field = new BSBitField<BSBitFieldHeapAllocator>(bytes * 8);
            apFile->GetChunkData(field->Data(), bytes / 4 * 4);
        }
    }
}
