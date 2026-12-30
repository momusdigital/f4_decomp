#include "f4_common.h"

namespace {

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float AITimer_fTimer;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct LocalMemoryManager {
};

struct LocalResult {
    uint32_t unk00;
    float unk04;
    float unk08;
    float unk0c;
    unsigned int unk10;
    unsigned int unk14;


    LocalResult() : unk10(0xff7fffff) {
        unk14 = 0;
        unk00 = 0;
        unk04 = NiPoint3_ZERO;
        unk08 = NiPoint3_ZERO_y;
        (&unk0c)[0] = NiPoint3_ZERO_z;
        unk10 = 0xff7fffff;
        unk14 = BSUntypedPointerHandle_21_5_hNull;
    }
};

struct Holder {
    uint8_t unk00[0x4b8];
    LocalResult* result;
};

struct Self {
    uint8_t unk00[0x10];
    Holder* holder;
};

struct Arg3 {
    float unk00;
    float unk04;
    float unk08;
};

struct Extra {
    uint8_t unk00[0x28];
    uint32_t unk28;
};


extern "C" void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(unsigned int* value, void* ref);
extern "C" void* MemoryManager_Allocate(void* manager, unsigned __int64 size, unsigned int alignment, bool inPlace);

}  // namespace

inline void* operator new(size_t, void* where) { return where; }
inline void operator delete(void*, void*) {}


// src: PC_PDB_2019 0x140e37ec0
void AIProcess_SetActorsDetectionEvent(Self* self, void* unused, Arg3* arLocation, int aiSoundLevel, Extra* apRef)
{
    Holder* holder = self->holder;
    if (holder == 0)
        return;

    LocalResult* result = holder->result;
    if (result == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
        result = mem ? new (mem) LocalResult() : 0;
    }

    result->unk00 = aiSoundLevel;
    result->unk04 = arLocation->unk00;
    result->unk08 = arLocation->unk04;
    result->unk0c = arLocation->unk08;

    unsigned int value;
    *(float*)&value = AITimer_fTimer;
    result->unk10 = value;

    if (apRef != 0 && (apRef->unk28 & 0x3ff) == 0)
        result->unk14 = BSUntypedPointerHandle_21_5_hNull;
    else
    {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle((unsigned int*)&value, apRef);
        result->unk14 = value;
    }

    self->holder->result = result;
}
