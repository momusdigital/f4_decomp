// src/f4staging/f4blk_140140000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x14014d060
namespace f4m_14014d060 {
// Stand-in for the object whose flag word at offset 0x40 is inspected: bit 3 of that word
// decides whether the scratch record is built and handed on.
struct Flaggable
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
};

// Stand-in for the 0x20-byte scratch record the first call fills and the second consumes.
struct Scratch
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
};

void FUN_140d06e20(Flaggable* source, Scratch* out, uint32_t kind, int32_t flags);
void FUN_14014ccd0(void* target, Scratch* data);

void FUN_14014d060(void* target, Flaggable* source)
{
    bool enabled = (source->unk40 >> 3) & 1;
    if (enabled)
    {
        Scratch scratch;
        FUN_140d06e20(source, &scratch, 0x18, 1);
        FUN_14014ccd0(target, &scratch);
    }
}
}   // namespace f4m_14014d060

// @f4 0x14014d0d0
namespace f4m_14014d0d0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014d0d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014d0d0

// @f4 0x14014d160
namespace f4m_14014d160 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14014d160(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014d160

// @f4 0x14014d180
namespace f4m_14014d180 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14014d180(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014d180

// @f4 0x14014d1b0
namespace f4m_14014d1b0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142c58bb8[];
extern const void* const DAT_142c4bf38[];

struct PackageList;
void FUN_140725950(PackageList* packages);
void FUN_1407253c0(PackageList* packages);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct PackageList
{
    void* tail;
    void* head;
};

struct TESAIForm
{
    const void* dispatch;
    uint64_t behaviorSettings;
    uint64_t combatSettings;
    PackageList packages;

    TESAIForm* FUN_14014d1b0(uint32_t deleteFlags);
};

TESAIForm* TESAIForm::FUN_14014d1b0(uint32_t deleteFlags)
{
    dispatch = DAT_142c58bb8;
    FUN_140725950(&packages);
    FUN_1407253c0(&packages);
    dispatch = DAT_142c4bf38;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14014d1b0

// @f4 0x14014d290
namespace f4m_14014d290 {
struct Self14014d290 {
    void* f000;
    unsigned short value;
};

// src: reasoned - clears the word at 0x8
void FUN_14014d290(Self14014d290* self)
{
    self->value = 0;
}
}   // namespace f4m_14014d290

// @f4 0x14014d2a0
namespace f4m_14014d2a0 {
// Does nothing (an empty override or callback).
void FUN_14014d2a0()
{
}
}   // namespace f4m_14014d2a0

// @f4 0x14014d2b0
namespace f4m_14014d2b0 {
// Copies the attack damage value of another attack damage component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class TESForm;

// src: CommonLibF4 FormComponents.h (BaseFormComponent slots 00-06)
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent() = 0;                                    // 02
    virtual void ClearDataComponent() = 0;                                         // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESAttackDamageForm); its field is named by its offset
class TESAttackDamageForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    uint16_t unknown008;   // 08
};

void TESAttackDamageForm::CopyComponent(BaseFormComponent* copy)
{
    TESAttackDamageForm* other = dynamic_cast<TESAttackDamageForm*>(copy);
    if (other)
        unknown008 = other->unknown008;
}
}   // namespace f4m_14014d2b0

// @f4 0x14014d2f0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace f4m_14014d2f0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* FUN_14014d2f0(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_14014d2f0
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x14014d3d0
namespace f4m_14014d3d0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014d3d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014d3d0

// @f4 0x14014d420
namespace f4m_14014d420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014d420(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14014d420

// @f4 0x14014d470
namespace f4m_14014d470 {
extern "C" void FUN_140052c50(void* self);
extern "C" void FUN_14015aed0(void* self);
extern "C" void FUN_140142540(void* self);
extern "C" void FUN_14015fd20(void* self);
extern "C" void* DAT_142c58e58;
extern "C" void* DAT_142c58df8;

struct Cls_14014d470 {
    void* vtbl00;
    uint8_t unk08[0x40];
    uint8_t unk48[0x40];
    uint8_t unk88[0x10];
    uint8_t unk98[0x10];
    uint8_t unka8[0x30];
    void* vtbl_d8;
};

extern "C" Cls_14014d470* FUN_14014d470(Cls_14014d470* self)
{
    self->vtbl00 = &DAT_142c58e58;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    int esi = 1;
    do {
        FUN_140052c50(rbx);
        rbx += 0x40;
        --esi;
    } while (esi >= 0);

    rbx = reinterpret_cast<uint8_t*>(self) + 0x88;
    esi = 1;
    do {
        FUN_14015aed0(rbx);
        rbx += 0x10;
        --esi;
    } while (esi >= 0);

    rbx = reinterpret_cast<uint8_t*>(self) + 0xa8;
    int edi = 1;
    do {
        FUN_140142540(rbx);
        rbx += 0x18;
        --edi;
    } while (edi >= 0);

    FUN_14015fd20(reinterpret_cast<uint8_t*>(self) + 0xd8);
    self->vtbl_d8 = &DAT_142c58df8;

    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 8);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 8);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x48);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x48);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x88);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x88);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x98);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0x98);

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(reinterpret_cast<uint8_t*>(self) + 0xd8);

    return self;
}
}   // namespace f4m_14014d470

// @f4 0x14014d660
namespace f4m_14014d660 {
// Sets a biped model component's data to its defaults: both world models, both inventory icons and the constraint
// template set theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x10];
};

class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void FUN_14014d660();

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::FUN_14014d660()
{
    worldModel[0].InitializeDataComponent();
    worldModel[1].InitializeDataComponent();
    inventoryIcon[0].InitializeDataComponent();
    inventoryIcon[1].InitializeDataComponent();
    constraintTemplate.InitializeDataComponent();
}
}   // namespace f4m_14014d660

// @f4 0x14014d6c0
namespace f4m_14014d6c0 {
// Clears a biped model component's data: both world models, both inventory icons and the constraint template clear
// theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x10];
};

class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void FUN_14014d6c0();

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::FUN_14014d6c0()
{
    worldModel[0].ClearDataComponent();
    worldModel[1].ClearDataComponent();
    inventoryIcon[0].ClearDataComponent();
    inventoryIcon[1].ClearDataComponent();
    constraintTemplate.ClearDataComponent();
}
}   // namespace f4m_14014d6c0

// @f4 0x14014d720
namespace f4m_14014d720 {
extern "C" void FUN_14014d720(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable1 = *reinterpret_cast<void***>(p + 8);
    typedef void (*Func1)(void*, void*);
    Func1 f1 = reinterpret_cast<Func1>(vtable1[4]);
    f1(p + 8, arg);
    void** vtable2 = *reinterpret_cast<void***>(p + 0x48);
    typedef void (*Func2)(void*, void*);
    Func2 f2 = reinterpret_cast<Func2>(vtable2[4]);
    f2(p + 0x48, arg);
}
}   // namespace f4m_14014d720

// @f4 0x14014d760
namespace f4m_14014d760 {
// Clears a biped model component's data: both world models, both inventory icons and the constraint template clear
// theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads in its order: Visual C++ gives
// overloads their slots in reverse).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy);                   // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);   // 05
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};

class TESIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x8];
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    unsigned char unknown008[0x10];
};

class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void FUN_14014d760(BaseFormComponent* source);

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::FUN_14014d760(BaseFormComponent* source)
{
    TESBipedModelForm* other = dynamic_cast<TESBipedModelForm*>(source);
    if (other) {
        worldModel[0].CopyComponent(&other->worldModel[0]);
        worldModel[1].CopyComponent(&other->worldModel[1]);
        inventoryIcon[0].CopyComponent(&other->inventoryIcon[0]);
        messageIcon[0].CopyComponent(&other->messageIcon[0]);
        inventoryIcon[1].CopyComponent(&other->inventoryIcon[1]);
        messageIcon[1].CopyComponent(&other->messageIcon[1]);
        constraintTemplate.CopyComponent(&other->constraintTemplate);
    }
}
}   // namespace f4m_14014d760

// @f4 0x14014d840
namespace f4m_14014d840 {
struct ArmorFormView14014d840 {
    void* vtable;
    char unk08[0x12];
    uint8_t formType;
    char unk1b[0xad];
    char armorComponent[8];
};

// src: reasoned name (checks form type 0x1D, ARMO, and returns its component at 0xC8)
void* GetArmorComponentFromForm(ArmorFormView14014d840* form) {
    if (form && form->formType == 0x1d)
        return form->armorComponent;
    return 0;
}
}   // namespace f4m_14014d840

// @f4 0x14014d860
namespace f4m_14014d860 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436d4320[];
__int64 FUN_142936c62(__int64, int, __int64, __int64, int);
const char* FUN_141b41fe0(const char*);
unsigned int FUN_141b42170(const char*);
__int64 FUN_14047ed60(__int64);
int FUN_1405a2560(__int64);

struct TESForm;
struct TESObjectREFR;

// TESBipedModelForm::GetIcon  // src: PC_PDB_2019 0x14014d860
const char* TESBipedModelForm_GetIcon(TESForm* apObj, TESObjectREFR* apRef)
{
    const char* icon = (const char*)FUN_142936c62(
        (__int64)apObj, 0, (__int64)DAT_1436cb140, (__int64)DAT_1436d4320, 0);
    if (icon != nullptr)
    {
        if (apRef == nullptr)
            return FUN_141b41fe0(icon + 144);
        __int64 owner = FUN_14047ed60((__int64)apRef);
        int sex;
        if (owner != 0)
            sex = FUN_1405a2560(owner);
        else
            sex = 0;
        if (FUN_141b42170(icon + 16 * ((__int64)sex + 9)) == 0 && sex == 1)
            sex = 0;
        return FUN_141b41fe0(icon + 16 * ((__int64)sex + 9));
    }
    return icon;
}
}   // namespace f4m_14014d860

// @f4 0x14014d930
namespace f4m_14014d930 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

struct SexIcon
{
    BSFixedString path;
    char pad08[16];
};

class TESNPC
{
public:
    SEX GetSex();
};

TESNPC* FUN_14047ed60(TESObjectREFR* ref);

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();
    char pad08[0xb8 - 8];
    SexIcon icons[2];
    static const char* GetMessageIcon(TESForm* apObj, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14014d930
const char* TESBipedModelForm::GetMessageIcon(TESForm* apObj, TESObjectREFR* apRef)
{
    TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(apObj);
    if (biped)
    {
        if (!apRef)
            return biped->icons[0].path.QString();
        TESNPC* owner = FUN_14047ed60(apRef);
        int sex = owner ? owner->GetSex() : SEX_MALE;
        if (!biped->icons[sex].path.QLength() && sex == SEX_FEMALE)
            sex = SEX_MALE;
        return biped->icons[sex].path.QString();
    }
    return 0;
}
}   // namespace f4m_14014d930

// @f4 0x14014da10
namespace f4m_14014da10 {
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* FUN_14047ed60(void* self);
extern "C" int FUN_1405a2560(void* self);
extern "C" int FUN_141b42170(void* self);
extern "C" void* DAT_1436d4320;
extern "C" void* DAT_1436cb140;

extern "C" void* FUN_14014da10(void* self, void* a2)
{
    void* rdi = FUN_142936c62(self, nullptr, &DAT_1436cb140, &DAT_1436d4320, 0);
    if (rdi == nullptr) {
        return nullptr;
    }
    int ebx;
    if (a2 == nullptr) {
        void* rcx = reinterpret_cast<uint8_t*>(rdi) + 8;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        return reinterpret_cast<void*(*)(void*)>(vtbl[7])(rcx);
    }
    void* rax = FUN_14047ed60(a2);
    if (rax != nullptr) {
        ebx = FUN_1405a2560(rax);
    } else {
        ebx = 0;
    }
    void* rcx = reinterpret_cast<uint8_t*>(rdi) + 0x10 + (static_cast<int64_t>(ebx) << 6);
    if (FUN_141b42170(rcx) == 0) {
        if (ebx == 1) {
            ebx = 0;
        }
    }
    rcx = reinterpret_cast<uint8_t*>(rdi) + 8 + (static_cast<int64_t>(ebx) << 6);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<void*(*)(void*)>(vtbl[7])(rcx);
}
}   // namespace f4m_14014da10

// @f4 0x14014dad0
namespace f4m_14014dad0 {
struct BSFixedString
{
    const void* data;

    uint32_t FUN_141b42170() const;
};

// One 0x40-byte model entry: the model path at +0x08.
struct BipedModel
{
    const void* const* vtable;
    BSFixedString model;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();

    BipedModel models[2];
};

class TESNPC
{
public:
    int FUN_1405a2560() const;
};

class TESObjectREFR
{
public:
    TESNPC* FUN_14047ed60() const;
};

// Picks the form's biped model for the reference's sex, falling back to the first model when the second has no path.
BipedModel* FUN_14014dad0(TESForm* form, TESObjectREFR* ref)
{
    TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(form);
    if (!biped)
        return 0;
    if (!ref)
        return &biped->models[0];
    TESNPC* npc = ref->FUN_14047ed60();
    int sex = npc ? npc->FUN_1405a2560() : 0;
    if (biped->models[sex].model.FUN_141b42170() == 0 && sex == 1)
        sex = 0;
    return &biped->models[sex];
}
}   // namespace f4m_14014dad0

// @f4 0x14014db90
namespace f4m_14014db90 {
extern "C" int32_t FUN_141b42170(void* self);

extern "C" void* FUN_14014db90(void* self, int32_t index)
{
    int32_t idx = index;
    int32_t ok = FUN_141b42170(reinterpret_cast<uint8_t*>(self) + 0x10 + (static_cast<int64_t>(idx) << 6));
    if (ok == 0 && idx == 1) {
        idx = 0;
    }
    return reinterpret_cast<uint8_t*>(self) + 8 + (static_cast<int64_t>(idx) << 6);
}
}   // namespace f4m_14014db90

// @f4 0x14014dbe0
namespace f4m_14014dbe0 {
struct LocalizedEntry // src: reasoned
{
    void* unk00;
    void* unk08;
};

int32_t FUN_141b42170( const LocalizedEntry* entry );
const char* FUN_141b41fe0( const LocalizedEntry* entry );

struct EntryTable // src: reasoned
{
    uint64_t unk00[18];
    LocalizedEntry entries[4];

    const char* FUN_14014dbe0( int32_t index ) const;
};

const char* EntryTable::FUN_14014dbe0( int32_t index ) const
{
    if ( FUN_141b42170( &entries[index] ) == 0 && index == 1 )
    {
        index = 0;
    }
    return FUN_141b41fe0( &entries[index] );
}
}   // namespace f4m_14014dbe0

// @f4 0x14014dc30
namespace f4m_14014dc30 {
extern uint32_t FUN_141b42170(const void *string);
extern const char *FUN_141b41fe0(const void *string);
inline const void *PreferredTextSlot(const void *object, int32_t index) {
  return static_cast<const uint8_t *>(object) +
         (static_cast<int64_t>(index) * 3 + 23) * 8;
}
// src: reasoned — selects the preferred text slot with a fallback for an empty
// alternate.
const char *GetPreferredSlotText(const void *object, int32_t index) {
  if (!FUN_141b42170(PreferredTextSlot(object, index)) && index == 1)
    index = 0;
  return FUN_141b41fe0(PreferredTextSlot(object, index));
}
}   // namespace f4m_14014dc30

// @f4 0x14014dc90
namespace f4m_14014dc90 {
// src: RTTI (class key TESModel)
class TESModel {
public:
    virtual ~TESModel();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Copy(TESModel* source);
    virtual const char* GetName();

    BSFixedString name;  // +0x08
    uint64_t unk10;      // +0x10
    uint64_t unk18;      // +0x18
    uint64_t unk20;      // +0x20
    uint32_t unk28;      // +0x28
    uint8_t unk2c;       // +0x2c
    uint8_t pad2d[3];
};

// src: RTTI (class key BGSModelMaterialSwap)
class BGSModelMaterialSwap : public TESModel {
public:
    void* materialSwap;       // +0x30
    float materialSwapScale;  // +0x38
};

// src: RTTI (base class of the form components)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
};

// src: RTTI (class key TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent {
public:
    const char* GetModelName(int index);

    BGSModelMaterialSwap models[2];  // +0x08
};

// src: reasoned name (length of an engine string)
int FUN_141b42170(const BSFixedString* value);

// Name of the male or female model; an empty female model falls back to the
// male one.
const char* TESBipedModelForm::GetModelName(int index)
{
    if (!FUN_141b42170(&models[index].name)) {
        if (index == 1) {
            index = 0;
        }
    }
    return models[index].GetName();
}
}   // namespace f4m_14014dc90

// @f4 0x14014dd10
namespace f4m_14014dd10 {
// src: PC_PDB_2019 0x14014dd10
// TESBipedModelForm::CalcFemaleFilename

class TESBipedModelForm;

template <class T, int N>
class DynamicMemoryManagementPol {
    friend class TESBipedModelForm;

protected:
    size_t Allocate(size_t aCount, char*& apBuffer);

public:
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T, int N, template <class, int> class Policy>
class BSStringT : public DynamicMemoryManagementPol<T, N> {
public:
    bool Set(const char* apSource, size_t aLength);
};

class MemoryManager {
    friend class TESBipedModelForm;

protected:
    static void UpdateInitState(char* apManager, uint32_t* apFence);

public:
    void Deallocate(void* apBlock, bool aThreadSafe);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern const char DAT_142c58e90[];

class TESBipedModelForm {
public:
    static void CalcFemaleFilename(const char* apMaleFilename,
                                   BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFemaleFilename);
};

// src: PC_PDB_2019 0x14014dd10
void TESBipedModelForm::CalcFemaleFilename(
    const char* apMaleFilename,
    BSStringT<char, -1, DynamicMemoryManagementPol>& aOutFemaleFilename)
{
    char* const oldString = aOutFemaleFilename.pString;
    size_t capacity = 1;

    if (capacity > aOutFemaleFilename.sMaxLen) {
        size_t allocated = aOutFemaleFilename.Allocate(capacity, aOutFemaleFilename.pString);
        aOutFemaleFilename.sMaxLen = static_cast<uint16_t>(allocated <= 0xffffu ? allocated : uint64_t(0xffffu));
        if (aOutFemaleFilename.sMaxLen < capacity)
            capacity = aOutFemaleFilename.sMaxLen;
    }

    if (aOutFemaleFilename.pString) {
        if (capacity) {
            aOutFemaleFilename.pString[0] = '\0';
            aOutFemaleFilename.sLen = 0;
        } else {
            aOutFemaleFilename.pString = 0;
            aOutFemaleFilename.sLen = 0;
            aOutFemaleFilename.sMaxLen = 0;
        }

        if (oldString != aOutFemaleFilename.pString && oldString) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(oldString, false);
        }
    }

    if (apMaleFilename && *apMaleFilename) {
        char filename[260];
        strcpy_s(filename, sizeof(filename), apMaleFilename);
        char* marker = strstr(filename, DAT_142c58e90);
        if (marker) {
            marker[1] = 'F';
            aOutFemaleFilename.Set(filename, 0);
        }
    }
}
}   // namespace f4m_14014dd10

// @f4 0x14014de40
namespace f4m_14014de40 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014de40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014de40

// @f4 0x14014dec0
namespace f4m_14014dec0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14014dec0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14014dec0

// @f4 0x14014df50
namespace f4m_14014df50 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool FUN_14014df50(void* context, void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014df50

// @f4 0x14014df70
namespace f4m_14014df70 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14014df70(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14014df70

// @f4 0x14014dfc0
namespace f4m_14014dfc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14014dfc0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14014dfc0
