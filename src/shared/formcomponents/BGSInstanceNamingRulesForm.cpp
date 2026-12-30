// Functions of shared/formcomponents/BGSInstanceNamingRulesForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>
#include "types/BGSInstanceNamingRules.h"

// @f4 0x140049fc0  shared/formcomponents/BGSInstanceNamingRulesForm.cpp:27
namespace ns_BGSInstanceNamingRulesForm_ctor {
extern "C" char BGSInstanceNamingRulesForm_vftable[];
extern "C" void (*BGSInstanceNamingRulesForm_ctor_data)(void* self);
struct BGSInstanceNamingRulesForm { void* vtbl; };
BGSInstanceNamingRulesForm* BGSInstanceNamingRulesForm_ctor(BGSInstanceNamingRulesForm* self) {
    self->vtbl = BGSInstanceNamingRulesForm_vftable;
    BGSInstanceNamingRulesForm_ctor_data(self);
    return self;
}
}   // namespace ns_BGSInstanceNamingRulesForm_ctor

// @f4 0x140049ff0  shared/formcomponents/BGSInstanceNamingRulesForm.cpp:34
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void BGSInstanceNamingRulesForm_InitializeDataComponent(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s3();
    return;
}

// @f4 0x14004a000  shared/formcomponents/BGSInstanceNamingRulesForm.cpp:42
void BGSInstanceNamingRulesForm_ClearDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x14004a010  shared/formcomponents/BGSInstanceNamingRulesForm.cpp:49
namespace ns_BGSInstanceNamingRulesForm_InitComponent {
struct FormFile;
struct PluginFile;
class TESFileArray;

struct BGSInstanceNamingRulesForm
{
    void* vtable;
    union
    {
        uintptr_t unresolvedForm;
        uint32_t formId;
        BGSInstanceNamingRules* pInstanceNamingRules;
    };
};

PluginFile* TESForm_GetFile(FormFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* plugin);
BGSInstanceNamingRules* TESForm_GetFormByNumericID(uint32_t formId);

void BGSInstanceNamingRulesForm_InitComponent(BGSInstanceNamingRulesForm* link, FormFile* apForm)
{
    if (link->unresolvedForm && apForm)
    {
        uint32_t formId = link->formId;
        TESForm_AddCompileIndex(&formId, TESForm_GetFile(apForm, -1));
        BGSInstanceNamingRules* form = TESForm_GetFormByNumericID(formId);
        if (form && form->cFormType == 0x93)
            link->pInstanceNamingRules = form;
        else
            link->pInstanceNamingRules = 0;
    }
}
}   // namespace ns_BGSInstanceNamingRulesForm_InitComponent

// @f4 0x14004a080  shared/formcomponents/BGSInstanceNamingRulesForm.cpp:75
namespace ns_BGSInstanceNamingRulesForm_CopyComponent {
class BaseFormComponent;
extern "C" char BaseFormComponent_RTTI_Type_Descriptor[];
extern "C" char BGSInstanceNamingRulesForm_RTTI_Type_Descriptor[];
struct BGSInstanceNamingRulesForm { void* f0; void* f8; };
void BGSInstanceNamingRulesForm_CopyComponent(BGSInstanceNamingRulesForm* self, BaseFormComponent* apCopyFC) {
    void* r = __RTDynamicCast(apCopyFC, 0, BaseFormComponent_RTTI_Type_Descriptor, BGSInstanceNamingRulesForm_RTTI_Type_Descriptor, 0);
    if (r) self->f8 = *(void**)((char*)r + 8);
}
}   // namespace ns_BGSInstanceNamingRulesForm_CopyComponent

// @f4 0x14004a0d0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSInstanceNamingRulesForm_scalar_deleting_dtor {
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

BaseFormComponent* BGSInstanceNamingRulesForm_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_BGSInstanceNamingRulesForm_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x14004a120  shared/formcomponents/BGSInstanceNamingRulesForm.h:31
class BGSInstanceNamingRulesForm;

unsigned int BGSInstanceNamingRulesForm_GetFormComponentType(const BGSInstanceNamingRulesForm*)
{
    return 0x524e4943u;
}
