// Functions of shared/tesforms/character/BGSEquipIndex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BGSLoadGameBuffer.h"

// @f4 0x1402abb20  shared/tesforms/character/BGSEquipIndex.cpp:27
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct BGSSaveGameBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BGSEquipIndex_SaveGame(uint32_t* value, BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    uint32_t val = *value;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t size = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    apSaveGameBuffer->iBufferPosition = newSize;
}

// @f4 0x1402abb70  shared/tesforms/character/BGSEquipIndex.cpp:34
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* destination, uint32_t byteCount, uint32_t elementSize);

// src: save-game callers pass a four-byte field to the buffer's LoadDataEndian routine.
void LoadFourByteField(uint32_t& field, BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &field, sizeof(field), sizeof(field));
}
