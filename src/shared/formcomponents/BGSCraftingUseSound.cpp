// Functions of shared/formcomponents/BGSCraftingUseSound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include <typeinfo>
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x140049920  shared/formcomponents/BGSCraftingUseSound.cpp:27
namespace ns_BGSCraftingUseSound_ctor {
class BGSCraftingUseSound {
public:
    virtual ~BGSCraftingUseSound() {}
    uint64_t pCraftingUseSound;
    BGSCraftingUseSound();
};

BGSCraftingUseSound::BGSCraftingUseSound() : pCraftingUseSound(0) {}

BGSCraftingUseSound* BGSCraftingUseSound_ctor(BGSCraftingUseSound* self)
{
    self->BGSCraftingUseSound::BGSCraftingUseSound();
    return self;
}
}   // namespace ns_BGSCraftingUseSound_ctor

// @f4 0x140049940  shared/formcomponents/BGSCraftingUseSound.cpp:33
namespace ns_BGSCraftingUseSound_dtor {
// Object whose vtable is installed here (src: RTTI BaseFormComponent).
struct BaseFormComponent {
    const void* const* vtable;
};

// vtable of BaseFormComponent (src: RTTI .?AVBaseFormComponent@@)
extern const void* const BaseFormComponent_vftable[];

// src: RTTI (constructor of BaseFormComponent with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructBaseFormComponent(BaseFormComponent* object)
{
    object->vtable = BaseFormComponent_vftable;
}
}   // namespace ns_BGSCraftingUseSound_dtor

// @f4 0x140049960  shared/formcomponents/BGSCraftingUseSound.cpp:39
void BGSCraftingUseSound_InitializeDataComponent(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}

// @f4 0x140049970  shared/formcomponents/BGSCraftingUseSound.cpp:45
// Does nothing (an empty override or callback).
void BGSCraftingUseSound_ClearDataComponent()
{
}

// @f4 0x140049980  shared/formcomponents/BGSCraftingUseSound.cpp:52
namespace ns_BGSCraftingUseSound_CopyComponent {
struct BSTArrayBase {
    uint32_t size;
    uint64_t unk08;
};

void BGSCraftingUseSound_CopyComponent(BSTArrayBase* dest, BSTArrayBase* apCopyFC)
{
    if (apCopyFC != 0)
        dest->unk08 = apCopyFC->unk08;
}
}   // namespace ns_BGSCraftingUseSound_CopyComponent

// @f4 0x1400499a0  shared/formcomponents/BGSCraftingUseSound.cpp:61
class TESFile;



TESForm* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);

class BGSCraftingUseSound_Base
{
public:
    virtual ~BGSCraftingUseSound_Base();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};

class BGSCraftingUseSound : public BGSCraftingUseSound_Base
{
public:
    void InitComponent(TESForm* owner);

    union
    {
        uint32_t soundId;
        TESForm* sound;
    };
};

void BGSCraftingUseSound::InitComponent(TESForm* owner)
{
    uint32_t id = soundId;
    if (id && owner)
    {
        TESForm::AddCompileIndex(id, owner->GetFile(-1));
        sound = BGSAudio_GetSoundDescriptor_uint(id);
    }
}

// @f4 0x1400499f0  shared/formcomponents/BGSCraftingUseSound.cpp:74
extern "C" void* TESForm_GetFormComponent_2(void* a, uint32_t tag);
void* BGSCraftingUseSound_GetCraftingUseSound(void* a)
{
    void* p = TESForm_GetFormComponent_2(a, 0x53554343);
    if (p) return *(void**)((char*)p + 8);
    return nullptr;
}

// @f4 0x140049a40  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSSoundDescriptorForm_BGSAudio_SoundResolver {
struct FileList;
struct PluginFile;
struct FormData;

union SavedFormReference
{
    uint32_t formId;
    FormData* data;
};

PluginFile* TESForm_GetFile(const FileList* files, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formId, const PluginFile* file);
FormData* BGSAudio_GetSoundDescriptor_uint(uint32_t formId);

bool TESForm_InitItemTT_BGSSoundDescriptorForm_BGSAudio_SoundResolver(SavedFormReference* apData, uint32_t& auiID, const FileList* apOwner)
{
    auiID = apData->formId;
    if (auiID && apOwner)
    {
        const PluginFile* file = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&auiID, file);
        apData->data = BGSAudio_GetSoundDescriptor_uint(auiID);
        return apData->data != 0;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSSoundDescriptorForm_BGSAudio_SoundResolver

// @f4 0x140049ab0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSCraftingUseSound_scalar_deleting_dtor {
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

BaseFormComponent* BGSCraftingUseSound_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_BGSCraftingUseSound_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
