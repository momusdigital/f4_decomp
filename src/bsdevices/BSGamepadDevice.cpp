// Functions of bsdevices/BSGamepadDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "MemoryManager.h"
#include "shared/FixedString.h"
#include "types/ThumbstickDirectionHandler.h"

// @f4 0x141b2e1e0  bsdevices/BSGamepadDevice.cpp:261
namespace ns_ThumbstickDirectionHandler_ResetRepeat {
struct Record
{
    unsigned int current;
    unsigned int initial;
    unsigned __int64 field08;
    unsigned int first;
    unsigned int second;
};

// src: reasoned - restores the initial value and clears the final pair of fields.
void ResetRecordValues(Record* record)
{
    record->current = record->initial;
    record->first = 0;
    record->second = 0;
}
}   // namespace ns_ThumbstickDirectionHandler_ResetRepeat

// @f4 0x141b2e330  bsdevices/BSGamepadDevice.cpp:149
namespace ns_BSGamepadDevice_SetDirectionRepeatRates {
struct BSGamepadDevice
{
    unsigned char prefix[0x74];
    float LTDirectionHandler_fLongRepeatRate;
    float LTDirectionHandler_fShortRepeatRate;
    unsigned char secondaryState[0x14];
    float RTDirectionHandler_fLongRepeatRate;
    float RTDirectionHandler_fShortRepeatRate;

    void BSGamepadDevice_SetDirectionRepeatRates(float lower, float upper, bool primary);
};

void BSGamepadDevice::BSGamepadDevice_SetDirectionRepeatRates(float afRepeatShort, float afRepeatLong, bool abLeft)
{
    if (abLeft)
    {
        LTDirectionHandler_fShortRepeatRate = afRepeatShort;
        LTDirectionHandler_fLongRepeatRate = afRepeatLong;
    }
    else
    {
        RTDirectionHandler_fShortRepeatRate = afRepeatShort;
        RTDirectionHandler_fLongRepeatRate = afRepeatLong;
    }
}
}   // namespace ns_BSGamepadDevice_SetDirectionRepeatRates

// @f4 0x141b2e360  bsdevices/BSGamepadDevice.cpp:158
// src: PC_PDB_2019 0x141b2e360
extern volatile float fThumbstickRepeatShort_uValue_str;
extern volatile float fThumbstickRepeatLong_uValue_str;
struct BSGamepadDevice {
    uint8_t pad0[0x70];
    float f70, f74, f78;
    uint8_t pad7c[0x10];
    float f8c, f90, f94;
    void RestoreDirectionRepeatRates(bool b);
};

void BSGamepadDevice::RestoreDirectionRepeatRates(bool b)
{
    float* p = &this->f70;
    if (!b) p = &this->f8c;
    float y = fThumbstickRepeatLong_uValue_str;
    float x = fThumbstickRepeatShort_uValue_str;
    p[2] = x;
    p[1] = y;
}

// @f4 0x141b2e390  bsdevices/BSGamepadDevice.cpp:86
namespace ns_BSGamepadDevice_NormalizeThumbstickValue {
struct GamepadDevice;

// src: reasoned name (converts the raw thumbstick axes to normalized floats)
void NormalizeThumbstick(GamepadDevice* device, int aiXHardware, int aiYHardware, float* arfXOut, float* arfYOut)
{
    float axis = aiXHardware * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *arfXOut = axis;
    axis = aiYHardware * (1.0f / 32767.0f);
    if (axis > 1.0f)
        axis = 1.0f;
    else if (!(axis >= -1.0f))
        axis = -1.0f;
    *arfYOut = axis;
}
}   // namespace ns_BSGamepadDevice_NormalizeThumbstickValue

// @f4 0x141b2e5a0  bsdevices/BSGamepadDevice.cpp:58
// Maps value from the range [inMin, inMax] onto [outMin, outMax] linearly.  src: reasoned name
float RemapRange(float outMin, float outMax, float inMin, float inMax, float value)
{
    return (value - inMin) / (inMax - inMin) * (outMax - outMin) + outMin;
}

// @f4 0x141b2e5d0  bsdevices/BSGamepadDevice.cpp:65
namespace ns_BSGamepadDevice_FLerp01 {
extern float real_3f800000;

float BSGamepadDevice_FLerp01(float y1, float y2, float value)
{
    float ratio = (value - y1) / (y2 - y1);
    if (ratio > 0.0f)
    {
        if (ratio >= real_3f800000)
            return real_3f800000;
    }
    else
    {
        ratio = 0.0f;
    }
    return ratio;
}
}   // namespace ns_BSGamepadDevice_FLerp01

// @f4 0x141b2e600  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSInputDevice_InputButton {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSInputDevice_InputButton(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSInputDevice_InputButton

// @f4 0x141b2e6c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_uint {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedStringCS_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedStringCS_uint(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedStringCS_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedStringCS_uint

// @f4 0x141b2e9f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSInputDevice {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSInputDevice(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSInputDevice(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSInputDevice(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSInputDevice

// @f4 0x141b2eab0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_uint {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);


struct ScatterEntry
{
    FixedString key;
    void* value;
    ScatterEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint(ScatterEntry* entry, void** value);
void BSFixedStringCS_dtor(FixedString* key);

inline void ReleaseStorage(void* storage)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
}

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_BSFixedStringCS_uint();
};

void ScatterTable::BSTScatterTableBase_dtor_BSFixedStringCS_uint()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint(entry, &entry->value);
                entry->next = 0;
                BSFixedStringCS_dtor(&entry->key);
            }
        }
        ReleaseStorage(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeSlotHint = 0;
        return;
    }
    capacity = 0;
    freeCount = 0;
    freeSlotHint = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedStringCS_uint

// @f4 0x141b2ebf0
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual void Initialize();
    uint8_t unknown008[0x10];
    uint8_t unknown018;
    uint8_t unknown019[0x2f];
    uint8_t unknown048;
};

void BSInputDevice_ClearButtonMap(void* object);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* object);
void BSTScatterTableBase_dtor_BSInputDevice(void* object);

void BSGamepadDevice_dtor(BSInputDevice* object)
{
    object->BSInputDevice::BSInputDevice();
    BSInputDevice_ClearButtonMap(object);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&object->unknown048);
    BSTScatterTableBase_dtor_BSInputDevice(&object->unknown018);
}

// @f4 0x141b2ec20  bsdevices/BSInputDevice.h:45
namespace ns_BSInputDevice_dtor {
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSInputDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace ns_BSInputDevice_dtor

// @f4 0x141b2ec70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSInputDevice {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSInputDevice(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSInputDevice

// @f4 0x141b2ecc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSGamepadDevice {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSGamepadDevice(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSGamepadDevice

// @f4 0x141b2ed20
namespace ns_BSGamepadDevice_scalar_deleting_dtor {
extern const unsigned char BSInputDevice_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct BSGamepadDevice;  // src: PDB 1.10.155

void BSInputDevice_ClearButtonMap(BSGamepadDevice* self);  // BSInputDevice::ClearButtonMap  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* table);            // ~BSTScatterTableBase<BSFixedStringCS,unsigned int>  // src: PDB 1.10.155
void BSTScatterTableBase_dtor_BSInputDevice(void* table);            // ~BSTScatterTableBase<unsigned int,InputButton*>  // src: PDB 1.10.155
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);  // MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* fence);            // MemoryManager::UpdateInitState  // src: PDB 1.10.155

// Opaque storage for one of the scatter tables embedded in the device. // src: PDB 1.10.155
struct BSTScatterTableStorage
{
    char data[0x30];
};

// BSGamepadDevice from the PDB class layout. // src: PDB 1.10.155
struct BSGamepadDevice
{
    const unsigned char* vftable;         // +0x00
    char pad08[0x10];                     // +0x08
    BSTScatterTableStorage deviceButtons;     // +0x18
    BSTScatterTableStorage buttonNameIDMap;   // +0x48
};

// BSGamepadDevice::`scalar deleting destructor' (virtual slot 4)  // src: PDB 1.10.155
BSGamepadDevice* BSGamepadDevice_scalar_deleting_dtor(BSGamepadDevice* self, int flags)
{
    self->vftable = BSInputDevice_vftable;

    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->buttonNameIDMap);
    BSTScatterTableBase_dtor_BSInputDevice(&self->deviceButtons);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSGamepadDevice_scalar_deleting_dtor

// @f4 0x141b2eda0
namespace ns_BSInputDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct BSInputDevice {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

BSInputDevice* BSInputDevice_scalar_deleting_dtor(BSInputDevice* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSInputDevice_scalar_deleting_dtor

// @f4 0x141b2ee20  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSInputDevice(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x141b2ee60  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedStringCS_uint

// @f4 0x141b2eec0  bsdevices/BSGamepadDevice.h:121
namespace ns_BSGamepadDevice_DoEnableListeningMode {
class BSGamepadDevice;

void BSGamepadDevice_DoEnableListeningMode(BSGamepadDevice*)
{
}
}   // namespace ns_BSGamepadDevice_DoEnableListeningMode

// @f4 0x141b2eed0  bsdevices/BSGamepadDevice.h:69
namespace ns_BSGamepadDevice_IsConnected {
// src: reasoned layout from this function
struct BSGamepadDevice {
    char unk00[0xc];
    int _DeviceID;            // 0c
    char unk10[0x9c];
    bool bConnected;      // ac
};

// src: reasoned; true when enabled with a valid id. Name unknown.
bool BSGamepadDevice_IsConnected(const BSGamepadDevice* object)
{
    return object->bConnected && object->_DeviceID != -1;
}
}   // namespace ns_BSGamepadDevice_IsConnected

// @f4 0x141b2eef0  bsdevices/BSInputDevice.h:42
namespace ns_BSInputDevice_IsConnected {
class BSInputDevice;

bool BSInputDevice_IsConnected(const BSInputDevice*)
{
    return true;
}
}   // namespace ns_BSInputDevice_IsConnected

// @f4 0x141b2ef00  bsdevices/BSGamepadDevice.h:83
namespace ns_BSGamepadDevice_IsRemoteController {
class BSGamepadDevice;

bool BSGamepadDevice_IsRemoteController(const BSGamepadDevice*)
{
    return false;
}
}   // namespace ns_BSGamepadDevice_IsRemoteController

// @f4 0x141b2ef10  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSInputDevice {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSInputDevice()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSInputDevice

// @f4 0x141b2ef20  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedStringCS_uint

// @f4 0x141b2ef30  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_BSInputDevice(void* value)
{
    return value;
}

// @f4 0x141b2ef40  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x141b2ef50  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSInputDevice {
void* BSTScatterTableEntry_QKey_BSInputDevice(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSInputDevice

// @f4 0x141b2ef60  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BSFixedStringCS_uint {
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSFixedStringCS_uint(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSFixedStringCS_uint

// @f4 0x141b2ef70  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSInputDevice {
extern char BSTScatterTableKernel_deadbeef_BSInputDevice;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSInputDevice() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSInputDevice() const
{
    return &BSTScatterTableKernel_deadbeef_BSInputDevice;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSInputDevice

// @f4 0x141b2ef80  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedStringCS {
extern char BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSFixedStringCS() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSFixedStringCS() const
{
    return &BSTScatterTableKernel_deadbeef_BSFixedStringCS_uint;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSFixedStringCS

// @f4 0x141b2ef90  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSInputDevice {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSInputDevice(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSInputDevice

// @f4 0x141b2efa0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedStringCS_unsigned_int_QValue

// @f4 0x141b2efb0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSInputDevice {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSInputDevice(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSInputDevice

// @f4 0x141b2efc0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSFixedStringCS_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSFixedStringCS_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSFixedStringCS_uint

// @f4 0x141b2efd0  bsdevices/BSGamepadDevice.h:80
namespace ns_BSGamepadDevice_ResetDeviceLight {
class BSGamepadDevice;

void BSGamepadDevice_ResetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace ns_BSGamepadDevice_ResetDeviceLight

// @f4 0x141b2efe0  bsdevices/BSGamepadDevice.h:79
namespace ns_BSGamepadDevice_SetDeviceLight {
class BSGamepadDevice;

void BSGamepadDevice_SetDeviceLight(BSGamepadDevice*)
{
}
}   // namespace ns_BSGamepadDevice_SetDeviceLight

// @f4 0x141b2eff0  bsdevices/BSGamepadDevice.h:35

// src: reasoned; stores the two values (the first at +8, the second at +4). Name unknown.
void ThumbstickDirectionHandler::SetRepeatRates(float first, float second)
{
    fShortRepeatRate = first;
    fLongRepeatRate = second;
}
