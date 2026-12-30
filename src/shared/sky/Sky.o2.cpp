// Functions of shared/sky/Sky in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <string.h>
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/OwnerStandIn.h"

// @f4 0x14064bd30  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool Sky_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x14064bd80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_Sky_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool Sky_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_Sky_lambda_4b841932_operator_call

// @f4 0x14064bdf0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int Sky_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x14064be50  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int Sky_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x14064bec0  shared/sky/Sky.cpp:206
extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct Cls {
    uint8_t unk00[0x1c];
    uint32_t field1c;
};

extern "C" bool SkySound_HandleCheckTime(Cls* self, uint32_t delta)
{
    unsigned long long tick = GetTickCount64();
    uint32_t r9d = self->field1c;
    uint32_t r8d = r9d & 0x7FFFFFFFU;
    if ((uint32_t)tick > r8d) {
        uint32_t eax = (uint32_t)tick + delta;
        eax ^= r9d;
        eax &= 0x7FFFFFFFU;
        eax ^= r9d;
        self->field1c = eax;
        return true;
    }
    return false;
}

// @f4 0x14064d240  shared/sky/Sky.cpp:551
// One 0xE4-byte block.  src: reasoned name
struct BlockE4
{
    char pad0[0xE4];
};

// One 0x20-byte block.  src: reasoned name
struct Block20
{
    char pad0[0x20];
};

// The table the 0x48-byte block is reset from.  src: reasoned name
struct Block48
{
    char pad0[0x48];
};

// A four-float value.  src: reasoned name
struct Vector4
{
    float m_fValue[4];
};

// The object being initialised.  src: reasoned name
struct InitObject
{
    char pad0[0x38];
    float m_fField38;        // +0x38
    char pad3C[0xA8 - 0x3C];
    BlockE4 m_srcA8;         // +0xA8
    BlockE4 m_dst18C;        // +0x18C
    Block48 m_block270;      // +0x270
    Vector4 m_v2B8;          // +0x2B8
    void* m_p2C8;            // +0x2C8
    Block20 m_dst2D0;        // +0x2D0
    int m_i2F0;              // +0x2F0
    int m_i2F4;              // +0x2F4
    int m_i2F8;              // +0x2F8
    int m_i2FC;              // +0x2FC
    char pad300[0x328 - 0x300];
    Block20 m_src328;        // +0x328
    int m_i348;              // +0x348
    int m_i34C;              // +0x34C
    int m_i350;              // +0x350
    int m_i354;              // +0x354
    char pad358[0x394 - 0x358];
    unsigned int m_ui394;    // +0x394
};

// The global data handler.  src: reasoned name
extern "C" void* tes_2;

// The 16-byte default vector.  src: data in the executable
extern "C" __m128 BSShaderManager_St_AmbientSpecular_r;

// Returns the player/actor holder from the handler.  src: reasoned name
extern "C" void* TES_GetCurrentCell(void* aHandler);

// Returns the value behind a holder.  src: reasoned name
extern "C" void* TESObjectCELL_GetImageSpace(void* aHolder);

// Resets the 0x48-byte block.  src: reasoned name
extern "C" void BSShaderManager_GetDirectionalAmbientColors(void* aBlock, bool aReset);

// Initialises the object from its template.
// src: reasoned name
void Sky_StartSkyBlend(InitObject* self)
{
    memcpy_s(&self->m_dst18C, sizeof(self->m_dst18C), &self->m_srcA8, sizeof(self->m_srcA8));

    void* value = TES_GetCurrentCell(tes_2);
    if (value != NULL)
        value = TESObjectCELL_GetImageSpace(TES_GetCurrentCell(tes_2));
    self->m_p2C8 = value;

    BSShaderManager_GetDirectionalAmbientColors(&self->m_block270, true);

    self->m_v2B8 = *(const Vector4*)&BSShaderManager_St_AmbientSpecular_r;

    memcpy_s(&self->m_dst2D0, sizeof(self->m_dst2D0), &self->m_src328, sizeof(self->m_src328));

    self->m_i2F0 = self->m_i348;
    self->m_i2F4 = self->m_i34C;
    self->m_i2F8 = self->m_i350;
    self->m_i2FC = self->m_i354;
    self->m_fField38 = 1.0e-5f;
    self->m_ui394 |= 0x800000;
}

// @f4 0x14064d540  shared/sky/Sky.cpp:3416
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt394Mask10(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[229] |= 0x10;
    } else {
        fields[229] &= ~0x10;
    }
}
