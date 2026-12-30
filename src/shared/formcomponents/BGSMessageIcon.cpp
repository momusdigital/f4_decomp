// Functions of shared/formcomponents/BGSMessageIcon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "types/TESIcon.h"

// @f4 0x140142540  shared/formcomponents/BGSMessageIcon.cpp:24
namespace ns_BGSMessageIcon_ctor {
extern "C" void* BGSMessageIcon_vftable;
extern "C" void TESIcon_ctor(void* self);

struct BGSMessageIcon {
    void* vtable;
    void* unk08;
};

extern "C" BGSMessageIcon* BGSMessageIcon_ctor(BGSMessageIcon* self)
{
    self->vtable = &BGSMessageIcon_vftable;
    TESIcon_ctor(&self->unk08);
    void** obj = static_cast<void**>(self->unk08);
    void (*fn)(void*) = reinterpret_cast<void (*)(void*)>(obj[2]);
    fn(&self->unk08);
    return self;
}
}   // namespace ns_BGSMessageIcon_ctor

// @f4 0x140142580  shared/formcomponents/BGSMessageIcon.cpp:31
namespace ns_BGSMessageIcon_dtor {

struct BGSMessageIcon {
    const void* dispatch;
    TESIcon icon;
};

extern const void* const BGSMessageIcon_vftable[];
extern const void* const BaseFormComponent_vftable[];
void TESTexture_dtor(TESIcon* icon);

// RTTI: BGSMessageIcon and BaseFormComponent.
extern "C" void BGSMessageIcon_dtor(BGSMessageIcon* component)
{
    component->dispatch = BGSMessageIcon_vftable;
    component->icon.ClearDataComponent();
    TESTexture_dtor(&component->icon);
    component->dispatch = BaseFormComponent_vftable;
}
}   // namespace ns_BGSMessageIcon_dtor

// @f4 0x1401425d0  shared/formcomponents/BGSMessageIcon.cpp:39
namespace ns_BGSMessageIcon_InitializeDataComponent {
// Sets a message icon component's data to its defaults: its icon sets its own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.



// src: RTTI (BGSMessageIcon)
class BGSMessageIcon : public BaseFormComponent
{
public:
    void BGSMessageIcon_InitializeDataComponent();

    TESIcon icon;
};

void BGSMessageIcon::BGSMessageIcon_InitializeDataComponent()
{
    icon.InitializeDataComponent();
}
}   // namespace ns_BGSMessageIcon_InitializeDataComponent

// @f4 0x1401425f0  shared/formcomponents/BGSMessageIcon.cpp:52
namespace ns_BGSMessageIcon_ClearDataComponent {
// Clears a message icon component's data: its icon clears its own.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.



// src: RTTI (BGSMessageIcon)
class BGSMessageIcon : public BaseFormComponent
{
public:
    void BGSMessageIcon_ClearDataComponent();

    TESIcon icon;
};

void BGSMessageIcon::BGSMessageIcon_ClearDataComponent()
{
    icon.ClearDataComponent();
}
}   // namespace ns_BGSMessageIcon_ClearDataComponent

// @f4 0x140142610  shared/formcomponents/BGSMessageIcon.cpp:67
namespace ns_BGSMessageIcon_LoadMessageIcon {
struct BGSMessageIcon;

struct BGSMessageIcon
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TESTexture_LoadTextureChunk(void*);

void BGSMessageIcon_LoadMessageIcon(BGSMessageIcon* apIcon)
{
    TESTexture_LoadTextureChunk(&apIcon->m8);
}
}   // namespace ns_BGSMessageIcon_LoadMessageIcon

// @f4 0x140142620  shared/formcomponents/BGSMessageIcon.cpp:74
namespace ns_BGSMessageIcon_CopyComponent {
struct Object;
struct BGSMessageIcon;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct BGSMessageIcon
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern __declspec(thread) int etMemContextS;
extern unsigned char BaseFormComponent_RTTI_Type_Descriptor[];
extern unsigned char BGSMessageIcon_RTTI_Type_Descriptor[];
void* BSFixedString_operator_shl(void*, void*);
void* BSFixedString_QString(void*);
Object* RTDynamicCast(void*, int, void*, void*, int);

void BGSMessageIcon_CopyComponent(BGSMessageIcon* apArg1, BaseFormComponent* apCopyFC)
{
    Object* result = (Object*)(RTDynamicCast(apCopyFC, 0, BaseFormComponent_RTTI_Type_Descriptor, BGSMessageIcon_RTTI_Type_Descriptor, 0));
    if (result != 0)
    {
        void* result2 = BSFixedString_QString(&result->m10);
        int value3 = etMemContextS;
        etMemContextS = 0x62;
        BSFixedString_operator_shl(&apArg1->m10, result2);
        etMemContextS = value3;
    }
}
}   // namespace ns_BGSMessageIcon_CopyComponent

// @f4 0x140142710  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMessageIcon_lambda_4e7ab1e1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMessageIcon_lambda_4e7ab1e1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMessageIcon_lambda_4e7ab1e1_operator_call

// @f4 0x140142790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMessageIcon_lambda_78b26265_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMessageIcon_lambda_78b26265_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMessageIcon_lambda_78b26265_operator_call

// @f4 0x140142820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMessageIcon_lambda_4555c93c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSMessageIcon_lambda_4555c93c_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMessageIcon_lambda_4555c93c_operator_call

// @f4 0x140142840  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSMessageIcon_lambda_4555c93c_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140142870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMessageIcon_lambda_ae903c19_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMessageIcon_lambda_ae903c19_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMessageIcon_lambda_ae903c19_operator_call

// @f4 0x1401428c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMessageIcon_lambda_ae903c19_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMessageIcon_lambda_ae903c19_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSMessageIcon_lambda_ae903c19_helper_func_cdecl

// @f4 0x140142920
namespace ns_BGSMessageIcon_scalar_deleting_dtor {
// The class vtables and the memory manager's one-time-init state.
// src: RTTI (??_7BGSMessageIcon@@6B@, ??_7BaseFormComponent@@6B@)
extern "C" uint8_t BGSMessageIcon_vftable[];
extern "C" uint8_t BaseFormComponent_vftable[];

// src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];

// Releases the embedded texture and brings the memory manager up.
// src: reasoned name
extern "C" void TESTexture_dtor(void* texture) throw();
extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();

// The texture record embedded at offset 8; its fourth virtual (slot 3) is the
// release hook the destructor runs first.  src: reasoned name
struct TESIcon
{
    virtual void T0();
    virtual void T1();
    virtual void T2();
    virtual void Unload();
};

// A message icon: a vtable slot followed by the embedded texture.
// src: reasoned name
struct BGSMessageIcon
{
    void* m_pVtable;        // 0x00
    TESIcon Icon;   // 0x08
};

// src: reasoned name — destroys the message icon and frees it when requested.
void* BGSMessageIcon_scalar_deleting_dtor(BGSMessageIcon* self, unsigned int flags)
{
    self->m_pVtable = BGSMessageIcon_vftable;
    self->Icon.Unload();
    TESTexture_dtor(&self->Icon);
    self->m_pVtable = BaseFormComponent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_BGSMessageIcon_scalar_deleting_dtor

// @f4 0x1429aae10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon

// @f4 0x1429aae20  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMessageIcon;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMessageIcon(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMessageIcon);
}

// @f4 0x142b573b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMessageIcon

// @f4 0x142b573c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMessageIcon {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMessageIcon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMessageIcon
