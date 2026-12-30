// Functions of shared/tesforms/gameplay/BGSSoundDescriptor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>
#include "shared/BSISoundDescriptor.h"

// @f4 0x1404be970  shared/tesforms/gameplay/BGSSoundDescriptor.cpp:18
// The destructor of BSISoundDescriptor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


BSISoundDescriptor::~BSISoundDescriptor()
{
}

// @f4 0x1404be990  shared/tesforms/gameplay/BGSSoundDescriptor.cpp:24
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSSoundCategory_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void BGSSoundDescriptor_InitItem(uint64_t self, uint64_t apOwner)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    outputValue1 = value61;
    if (!(value61 == 0)) {
        if (!(apOwner == 0)) {
            const uint64_t callResult341 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(apOwner) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult341);
            const uint32_t value521 = outputValue1;
            const uint64_t callResult561 = TESForm_GetFormByNumericID(value521);
            const uint64_t callResult881 = RTDynamicCast(callResult561, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSSoundCategory_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(self + 0x8) = callResult881;
        }
    }
}

// @f4 0x1404bea00  shared/tesforms/gameplay/BGSSoundDescriptor.cpp:43
struct RecordReader;
uint32_t TESFile_GetTESChunk(RecordReader* reader);
bool TESFile_GetChunkData_uint(RecordReader* reader, void* destination, uint32_t bytes);

struct BGSSoundDescriptor
{
    void* dispatch;
    uint64_t pCategory;
    uint32_t state;

    void BGSSoundDescriptor_Load(RecordReader* reader);
};

void BGSSoundDescriptor::BGSSoundDescriptor_Load(RecordReader* reader)
{
    if (reader)
    {
        const uint32_t tag = TESFile_GetTESChunk(reader);
        uint32_t savedManagerId;
        if (tag == 'MANG')
        {
            savedManagerId = 0;
            TESFile_GetChunkData_uint(reader, &savedManagerId, sizeof(savedManagerId));
            pCategory = savedManagerId;
        }
        else if (tag == 'MANS')
        {
            TESFile_GetChunkData_uint(reader, &state, sizeof(state));
        }
    }
}

// @f4 0x1404bea80  shared/tesforms/gameplay/BGSSoundDescriptor.cpp:64
class BGSSoundDescriptor;

bool BGSSoundDescriptor_DoHasChildForm(const BGSSoundDescriptor*)
{
    return false;
}
