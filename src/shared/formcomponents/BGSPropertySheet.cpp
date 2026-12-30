// Functions of shared/formcomponents/BGSPropertySheet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "types/BGSPropertySheet.h"

// @f4 0x140054d30  shared/formcomponents/BGSPropertySheet.cpp:31
namespace ns_BGSPropertySheet_dtor {
extern char BaseFormComponent_vftable;
extern char BGSPropertySheet_vftable;
extern void BGSTypedFormValuePair_Clear(void*);

struct BGSPropertySheet { void* vptr; char pad[8]; };

void BGSPropertySheet_dtor(BGSPropertySheet* self)
{
    void* v = &BGSPropertySheet_vftable;
    self->vptr = v;
    ((void**)((char*)self + 8))[-1] = v;
    BGSTypedFormValuePair_Clear((char*)self + 8);
    self->vptr = &BaseFormComponent_vftable;
}
}   // namespace ns_BGSPropertySheet_dtor

// @f4 0x140054d70  shared/formcomponents/BGSPropertySheet.cpp:39
float BGSTypedFormValuePair_GetFormValueFloat(void* p);

float BGSPropertySheet_GetPropertyValue(char* self) {
    void* p = *(void**)(self + 8);
    if (p)
        return BGSTypedFormValuePair_GetFormValueFloat(p);
    return 0.0f;
}

// @f4 0x140054d90  shared/formcomponents/BGSPropertySheet.cpp:51
namespace ns_BGSPropertySheet_SetPropertyValue {
struct BGSPropertySheet;

struct BGSPropertySheet
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void SetPropertyValue();
};

void BGSTypedFormValuePair_SetFormValueFloat(void*);

void BGSPropertySheet::SetPropertyValue()
{
    BGSTypedFormValuePair_SetFormValueFloat(&m8);
}
}   // namespace ns_BGSPropertySheet_SetPropertyValue

// @f4 0x140054da0  shared/formcomponents/BGSPropertySheet.cpp:57
// Does nothing (an empty override or callback).
void BGSPropertySheet_InitializeDataComponent()
{
}

// @f4 0x140054db0  shared/formcomponents/BGSPropertySheet.cpp:62
namespace ns_BGSPropertySheet_ClearDataComponent {
struct BGSPropertySheet;

struct BGSPropertySheet
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSTypedFormValuePair_Clear(void*);

void BGSPropertySheet_ClearDataComponent(BGSPropertySheet* apArg1)
{
    BGSTypedFormValuePair_Clear(&apArg1->m8);
}
}   // namespace ns_BGSPropertySheet_ClearDataComponent

// @f4 0x140054dc0  shared/formcomponents/BGSPropertySheet.cpp:69
struct V { char pad[8]; int (*fn)(void*); };
struct Obj { V* vt; void* f8; };

extern "C" void BGSTypedFormValuePair_Copy(void*, void*);

void BGSPropertySheet_CopyComponent_TESForm(Obj* a, Obj* b)
{
    if (!b)
        return;
    int x = b->vt->fn(b);
    int y = a->vt->fn(a);
    if (x == y)
        BGSTypedFormValuePair_Copy((char*)a + 8, b->f8);
}

// @f4 0x140054e20  shared/formcomponents/BGSPropertySheet.cpp:87
struct Arg { char pad[0x2b0]; uint16_t f2b0; };
extern "C" void BGSTypedFormValuePair_Load(void*);
extern "C" void BGSTypedFormValuePair_ChangeIntToFloat(void*);

void BGSPropertySheet_Load(void* self, Arg* arg)
{
    if (!self || !arg)
        return;
    char* p = (char*)self + 8;
    BGSTypedFormValuePair_Load(p);
    if (arg->f2b0 < 0x5e)
        BGSTypedFormValuePair_ChangeIntToFloat(p);
}

// @f4 0x140054e70  shared/formcomponents/BGSPropertySheet.cpp:101
namespace ns_BGSPropertySheet_InitComponent {
struct BGSPropertySheet;

struct BGSPropertySheet
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSTypedFormValuePair_InitItem(void*);

void BGSPropertySheet_InitComponent(BGSPropertySheet* apArg1)
{
    BGSTypedFormValuePair_InitItem(&apArg1->m8);
}
}   // namespace ns_BGSPropertySheet_InitComponent

// @f4 0x140054e80  bsmain/BSQueuedResourceCollection.h:216
// A 32-bit value wrapper.
struct Value {
    uint32_t value;

    Value& BGSPropertySheet_lambda_87bab08d_ctor(const Value& other);
};

// Copies the value from another wrapper and returns this one.
Value& Value::BGSPropertySheet_lambda_87bab08d_ctor(const Value& other)
{
    value = other.value;
    return *this;
}

// @f4 0x140054e90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSPropertySheet_lambda_87bab08d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSPropertySheet_lambda_87bab08d_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSPropertySheet_lambda_87bab08d_operator_call

// @f4 0x140054f20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSPropertySheet_lambda_4ec7a831_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140054f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSPropertySheet_lambda_4ec7a831_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSPropertySheet_lambda_4ec7a831_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSPropertySheet_lambda_4ec7a831_helper_func_cdecl

// @f4 0x140054f70

extern "C" void BGSTypedFormValuePair_Clear(void*);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

BGSPropertySheet* BGSPropertySheet_scalar_deleting_dtor(BGSPropertySheet* self, uint32_t flags)
{
    self->BGSPropertySheet::BGSPropertySheet();
    BGSTypedFormValuePair_Clear((char*)self + 8);
    self->BaseFormComponent::BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}

// @f4 0x140054fe0  shared/formcomponents/BGSPropertySheet.h:51
// Does nothing (an empty override or callback).
void BGSPropertySheet_CopyComponent()
{
}

// @f4 0x140054ff0  shared/formcomponents/BGSPropertySheet.h:44


unsigned int BGSPropertySheet::GetFormComponentType() const
{
    return 0x53525043u;
}

