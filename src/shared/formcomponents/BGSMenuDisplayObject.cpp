// Functions of shared/formcomponents/BGSMenuDisplayObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "TESForm.h"
#include "BaseFormComponent.h"

// @f4 0x1401420f0  shared/formcomponents/BGSMenuDisplayObject.cpp:29
extern void* BGSMenuDisplayObject_vftable[];

void** BGSMenuDisplayObject_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = BGSMenuDisplayObject_vftable;
	return apThis;
}

// @f4 0x140142110  shared/formcomponents/BGSMenuDisplayObject.cpp:37
namespace ns_BGSMenuDisplayObject_dtor {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const BaseFormComponent_vftable[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent_140142110(BaseFormComponent* object)
{
    object->vtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSMenuDisplayObject_dtor

// @f4 0x140142130  shared/formcomponents/BGSMenuDisplayObject.cpp:45
struct Self140142130 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSMenuDisplayObject_InitializeDataComponent(Self140142130* self)
{
    self->field08 = 0;
}

// @f4 0x140142140  shared/formcomponents/BGSMenuDisplayObject.cpp:53
// Does nothing (an empty override or callback).
void BGSMenuDisplayObject_ClearDataComponent()
{
}

// @f4 0x140142150  shared/formcomponents/BGSMenuDisplayObject.cpp:103
namespace ns_BGSMenuDisplayObject_CopyComponent {
// Copies the menu display object of another menu-display component, when the other component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


class TESBoundObject;

// src: RTTI (BGSMenuDisplayObject); its field after CommonLibF4 FormComponents.h.
class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    void BGSMenuDisplayObject_CopyComponent(BaseFormComponent* copy);

    TESBoundObject* menuDispObject;
};

void BGSMenuDisplayObject::BGSMenuDisplayObject_CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSMenuDisplayObject* object = dynamic_cast<BGSMenuDisplayObject*>(apCopyFC);
    if (object)
        menuDispObject = object->menuDispObject;
}
}   // namespace ns_BGSMenuDisplayObject_CopyComponent

// @f4 0x1401421a0  shared/formcomponents/BGSMenuDisplayObject.cpp:73
extern "C" void* TESForm_GetFile(void* self, int index);
extern "C" void TESForm_AddCompileIndex(uint32_t* index, void* file);
extern "C" void* TESForm_GetFormByNumericID(uint32_t index);

struct Cls_1401421a0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BGSMenuDisplayObject_InitComponent(Cls_1401421a0* self, void* form)
{
    uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0) {
        void* file = TESForm_GetFile(form, -1);
        TESForm_AddCompileIndex(&index, file);
        void* obj = TESForm_GetFormByNumericID(index);
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            if (reinterpret_cast<bool(*)(void*)>(vtbl[0x2e])(obj)) {
                self->unk08 = obj;
                return;
            }
        }
        self->unk08 = nullptr;
    }
}

// @f4 0x140142220  shared/formcomponents/BGSMenuDisplayObject.cpp:154
namespace ns_BGSMenuDisplayObject_GetMenuDisplayObjectForForm {
// Interface whose slot 7 reports a value.
class BGSMenuDisplayObject
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual void Function04();
    virtual void Function05();
    virtual void Function06();
    virtual uint32_t GetValue();
};

// A game form; its type byte is at 0x1a.
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
    uint8_t pad1b[0x30 - 0x1b];
    BGSMenuDisplayObject listSource;  // 0x30
    uint8_t pad38[0xe0 - 0x38];
    BGSMenuDisplayObject objectSource;  // 0xe0
};

bool TESFormUtils_IsSpellForm(TESForm* form);

// Reads the value from the form's source: the one at 0x30 for types 0x15 and 0x7b, the one at 0xe0 for other
// forms that qualify.
uint32_t BGSMenuDisplayObject_GetMenuDisplayObjectForForm(TESForm* apForm)
{
    BGSMenuDisplayObject* source = 0;
    if (apForm)
    {
        uint32_t type = apForm->formType;
        if (type == 0x15 || type == 0x7b)
        {
            source = &apForm->listSource;
        }
        else if (TESFormUtils_IsSpellForm(apForm))
        {
            source = &apForm->objectSource;
        }
    }
    if (source)
    {
        return source->GetValue();
    }
    return 0;
}
}   // namespace ns_BGSMenuDisplayObject_GetMenuDisplayObjectForForm

// @f4 0x140142280  shared/formcomponents/BGSMenuDisplayObject.cpp:168
namespace ns_BGSMenuDisplayObject_GetFormAsMenuDisplayObject {

extern "C" bool TESFormUtils_IsSpellForm(TESForm* self);

// Returns the attachment selected by the object's type.
void* BGSMenuDisplayObject_GetFormAsMenuDisplayObject(TESForm* apForm)
{
    if (apForm != NULL) {
        uint32_t type = apForm->cFormType;
        if (type == 0x15 || type == 0x7b)
            return (char*)apForm + 0x30;

        if (TESFormUtils_IsSpellForm(apForm))
            return (char*)apForm + 0xe0;
    }

    return NULL;
}
}   // namespace ns_BGSMenuDisplayObject_GetFormAsMenuDisplayObject

// @f4 0x1401422e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSMenuDisplayObject_lambda_919e7761_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMenuDisplayObject_lambda_919e7761_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSMenuDisplayObject_lambda_919e7761_operator_call

// @f4 0x140142360  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSMenuDisplayObject_lambda_3864a182_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1401423f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMenuDisplayObject_lambda_6ab2d663_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool BGSMenuDisplayObject_lambda_6ab2d663_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMenuDisplayObject_lambda_6ab2d663_operator_call

// @f4 0x140142410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMenuDisplayObject_lambda_6ab2d663_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSMenuDisplayObject_lambda_6ab2d663_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSMenuDisplayObject_lambda_6ab2d663_helper_func_cdecl

// @f4 0x140142440  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSMenuDisplayObject_lambda_17c98b57_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMenuDisplayObject_lambda_17c98b57_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSMenuDisplayObject_lambda_17c98b57_operator_call

// @f4 0x140142490  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSMenuDisplayObject_lambda_17c98b57_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1401424f0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSMenuDisplayObject_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSMenuDisplayObject_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSMenuDisplayObject_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429aadf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject

// @f4 0x1429aae00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMenuDisplayObject {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMenuDisplayObject;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMenuDisplayObject(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMenuDisplayObject);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMenuDisplayObject

// @f4 0x142b57390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSMenuDisplayObject

// @f4 0x142b573a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSMenuDisplayObject()
{
}
