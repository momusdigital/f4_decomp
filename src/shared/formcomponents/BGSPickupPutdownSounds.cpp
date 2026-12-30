// Functions of shared/formcomponents/BGSPickupPutdownSounds in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <stddef.h>
#include "BaseFormComponent.h"
#include "TESForm.h"

// @f4 0x140146df0  shared/formcomponents/BGSPickupPutdownSounds.cpp:30
namespace ns_BGSPickupPutdownSounds_ctor {
// Reference: saved FNV four-word reset constructor; target named vtable and16-byte zeroed payload independently verified.
// src: original RTTI ??_7BGSPickupPutdownSounds@@6B@. Explicit ABI storage view.
extern const unsigned char BGSPickupPutdownSounds_vftable[];
struct Fields {void* first;void* second;};
struct BGSPickupPutdownSounds {const void* vtable;Fields fields;BGSPickupPutdownSounds* BGSPickupPutdownSounds_ctor();};
BGSPickupPutdownSounds* BGSPickupPutdownSounds::BGSPickupPutdownSounds_ctor(){vtable=BGSPickupPutdownSounds_vftable;memset(&fields,0,sizeof(fields));return this;}
}   // namespace ns_BGSPickupPutdownSounds_ctor

// @f4 0x140146e10  shared/formcomponents/BGSPickupPutdownSounds.cpp:36
namespace ns_BGSPickupPutdownSounds_dtor {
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
}   // namespace ns_BGSPickupPutdownSounds_dtor

// @f4 0x140146e30  shared/formcomponents/BGSPickupPutdownSounds.cpp:44
namespace ns_BGSPickupPutdownSounds_InitializeDataComponent {
class BGSSoundDescriptorForm;
struct BGSPickupPutdownSounds
{
    void BGSPickupPutdownSounds_InitializeDataComponent();

    uint8_t unk00[0x8];
    BGSSoundDescriptorForm* pPickupSound; // 0x08
    BGSSoundDescriptorForm* pPutdownSound; // 0x10
};

// Clears both pointers.
void BGSPickupPutdownSounds::BGSPickupPutdownSounds_InitializeDataComponent()
{
    pPickupSound = NULL;
    pPutdownSound = NULL;
}
}   // namespace ns_BGSPickupPutdownSounds_InitializeDataComponent

// @f4 0x140146e50  shared/formcomponents/BGSPickupPutdownSounds.cpp:53
// Does nothing (an empty override or callback).
void BGSPickupPutdownSounds_ClearDataComponent()
{
}

// @f4 0x140146e60  shared/formcomponents/BGSPickupPutdownSounds.cpp:75
namespace ns_BGSPickupPutdownSounds_CopyComponent {

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
};

struct SoundFields
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
};

void BGSPickupPutdownSounds_CopyComponent(SoundFields* object, BaseFormComponent* apCopyFC)
{
    BGSPickupPutdownSounds* sounds = dynamic_cast<BGSPickupPutdownSounds*>(apCopyFC);
    if (sounds)
    {
        object->unknown008 = sounds->pPickupSound;
        object->unknown010 = sounds->pPutdownSound;
    }
}
}   // namespace ns_BGSPickupPutdownSounds_CopyComponent

// @f4 0x140146eb0  shared/formcomponents/BGSPickupPutdownSounds.cpp:106
class TESFile;


TESForm* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);

// A reference to a form: its id as read from a file, replaced by the form itself once resolved.
union FormReference {
    uint32_t formID;
    TESForm* form;
};

// Turns the id read from the owner's file into the form it names.
inline void Resolve(FormReference& reference, TESForm* owner)
{
    uint32_t formID = reference.formID;
    if (formID && owner) {
        TESForm::AddCompileIndex(formID, owner->GetFile(-1));
        reference.form = BGSAudio_GetSoundDescriptor_uint(formID);
    }
}

// A form component that refers to two other forms.
struct FormPairComponent {
    void BGSPickupPutdownSounds_InitComponent(TESForm* owner);

    uint64_t unk00;
    FormReference first;
    FormReference second;
};

// Resolves both references after the owner was loaded.
void FormPairComponent::BGSPickupPutdownSounds_InitComponent(TESForm* owner)
{
    Resolve(first, owner);
    Resolve(second, owner);
}

// @f4 0x140146f40  shared/formcomponents/BGSPickupPutdownSounds.cpp:123
namespace ns_BGSPickupPutdownSounds_GetPickupSound {
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern "C" void* BGSPickupPutdownSounds_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;


extern "C" void* BGSPickupPutdownSounds_GetPickupSound(TESForm* apForm, bool abReturnDefaultIfNone)
{
    void* rbx = nullptr;
    int flags = 0;
    void* cast = RTDynamicCast(apForm, nullptr, &TESForm_RTTI_Type_Descriptor, &BGSPickupPutdownSounds_RTTI_Type_Descriptor, flags);
    if (cast != nullptr) {
        rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(cast) + 8);
        if (rbx != nullptr) {
            return rbx;
        }
    }
    if (abReturnDefaultIfNone == 0 || apForm == nullptr) {
        return rbx;
    }
    uint8_t t = apForm->cFormType;
    switch (t) {
    case 0x1d:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()) + 0x538);
    case 0x1e:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()) + 0x548);
    case 0x21:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()) + 0x558);
    case 0x2b:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()) + 0x528);
    default:
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()) + 0x518);
    }
}
}   // namespace ns_BGSPickupPutdownSounds_GetPickupSound

// @f4 0x140147050  shared/formcomponents/BGSPickupPutdownSounds.cpp:162
namespace ns_BGSPickupPutdownSounds_GetPutdownSound {
struct TESForm
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t  cFormType;
};

struct Object2
{
    uint64_t unk00;
    uint64_t unk08;
    void*    pickupSound;
};

struct GameSettings
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    void*    unk520;
    void*    unk528;
    void*    unk530;
    void*    unk538;
    void*    unk540;
    void*    unk548;
    void*    unk550;
    void*    unk558;
    void*    unk560;
};

extern "C" void* __cdecl __RTDynamicCast(void* inptr, long vfdelta, void* srctype, void* targettype, int isreference);

extern uint8_t BGSPickupPutdownSounds_RTTI_Type_Descriptor;
extern uint8_t TESForm_RTTI_Type_Descriptor;

GameSettings* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* BGSPickupPutdownSounds_GetPutdownSound(TESForm* apForm, bool abReturnDefaultIfNone)
{
    void* result = 0;
    Object2* sounds = (Object2*)__RTDynamicCast(
        apForm, 0, &TESForm_RTTI_Type_Descriptor, &BGSPickupPutdownSounds_RTTI_Type_Descriptor, 0);
    if (sounds != 0)
    {
        result = sounds->pickupSound;
        if (result != 0)
            return result;
    }

    if (!abReturnDefaultIfNone || apForm == 0)
        return result;

    GameSettings* settings;
    switch (apForm->cFormType)
    {
    case 0x1d:
        settings = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        return settings->unk540;
    case 0x1e:
        settings = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        return settings->unk550;
    case 0x21:
        settings = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        return settings->unk560;
    case 0x2b:
        settings = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        return settings->unk530;
    default:
        settings = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
        return settings->unk520;
    }
}
}   // namespace ns_BGSPickupPutdownSounds_GetPutdownSound

// @f4 0x140147160
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSPickupPutdownSounds_scalar_deleting_dtor {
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

BaseFormComponent* BGSPickupPutdownSounds_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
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
}   // namespace ns_BGSPickupPutdownSounds_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
