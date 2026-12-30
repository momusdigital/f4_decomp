// Functions of shared/formcomponents/TESBipedModelForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "shared/ManagedObject.h"
#include "shared/VtableObject.h"
#include "BSFixedString.h"
#include "SEX.h"
#include "types/TESIcon.h"
#include "types/BGSMessageIcon.h"
#include "types/BGSModelMaterialSwap.h"

// @f4 0x14014d3d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESBipedModelForm_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESBipedModelForm_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESBipedModelForm_lambda_3917b636_operator_call

// @f4 0x14014d420  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESBipedModelForm_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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

// @f4 0x14014d470  shared/formcomponents/TESBipedModelForm.cpp:43
namespace ns_TESBipedModelForm_ctor {
extern "C" void BGSModelMaterialSwap_ctor(void* self);
extern "C" void TESIcon_ctor(void* self);
extern "C" void BGSMessageIcon_ctor(void* self);
extern "C" void TESModel_ctor(void* self);
extern "C" void* TESBipedModelForm_vftable;
extern "C" void* TESModelRDT_vftable;

struct TESBipedModelForm {
    void* vtbl00;
    uint8_t unk08[0x40];
    uint8_t unk48[0x40];
    uint8_t unk88[0x10];
    uint8_t unk98[0x10];
    uint8_t unka8[0x30];
    void* vtbl_d8;
};

extern "C" TESBipedModelForm* TESBipedModelForm_ctor(TESBipedModelForm* self)
{
    self->vtbl00 = &TESBipedModelForm_vftable;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    int esi = 1;
    do {
        BGSModelMaterialSwap_ctor(rbx);
        rbx += 0x40;
        --esi;
    } while (esi >= 0);

    rbx = reinterpret_cast<uint8_t*>(self) + 0x88;
    esi = 1;
    do {
        TESIcon_ctor(rbx);
        rbx += 0x10;
        --esi;
    } while (esi >= 0);

    rbx = reinterpret_cast<uint8_t*>(self) + 0xa8;
    int edi = 1;
    do {
        BGSMessageIcon_ctor(rbx);
        rbx += 0x18;
        --edi;
    } while (edi >= 0);

    TESModel_ctor(reinterpret_cast<uint8_t*>(self) + 0xd8);
    self->vtbl_d8 = &TESModelRDT_vftable;

    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 8);
    reinterpret_cast<BGSModelMaterialSwap*>(reinterpret_cast<uint8_t*>(self) + 8)->InitializeDataComponent();

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x48);
    reinterpret_cast<BGSModelMaterialSwap*>(reinterpret_cast<uint8_t*>(self) + 0x48)->InitializeDataComponent();

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x88);
    reinterpret_cast<BGSModelMaterialSwap*>(reinterpret_cast<uint8_t*>(self) + 0x88)->InitializeDataComponent();

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x98);
    reinterpret_cast<BGSModelMaterialSwap*>(reinterpret_cast<uint8_t*>(self) + 0x98)->InitializeDataComponent();

    vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    reinterpret_cast<BGSModelMaterialSwap*>(reinterpret_cast<uint8_t*>(self) + 0xd8)->InitializeDataComponent();

    return self;
}
}   // namespace ns_TESBipedModelForm_ctor

// @f4 0x14014d660  shared/formcomponents/TESBipedModelForm.cpp:60
namespace ns_TESBipedModelForm_InitializeDataComponent {
// Sets a biped model component's data to its defaults: both world models, both inventory icons and the constraint
// template set theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.


class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};



class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void TESBipedModelForm_InitializeDataComponent();

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::TESBipedModelForm_InitializeDataComponent()
{
    worldModel[0].InitializeDataComponent();
    worldModel[1].InitializeDataComponent();
    inventoryIcon[0].InitializeDataComponent();
    inventoryIcon[1].InitializeDataComponent();
    constraintTemplate.InitializeDataComponent();
}
}   // namespace ns_TESBipedModelForm_InitializeDataComponent

// @f4 0x14014d6c0  shared/formcomponents/TESBipedModelForm.cpp:86
namespace ns_TESBipedModelForm_ClearDataComponent {
// Clears a biped model component's data: both world models, both inventory icons and the constraint template clear
// theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.


class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};



class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void TESBipedModelForm_ClearDataComponent();

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::TESBipedModelForm_ClearDataComponent()
{
    worldModel[0].ClearDataComponent();
    worldModel[1].ClearDataComponent();
    inventoryIcon[0].ClearDataComponent();
    inventoryIcon[1].ClearDataComponent();
    constraintTemplate.ClearDataComponent();
}
}   // namespace ns_TESBipedModelForm_ClearDataComponent

// @f4 0x14014d720  shared/formcomponents/TESBipedModelForm.cpp:120
namespace ns_TESBipedModelForm_InitComponent {
class TESBipedModelForm;
class TESForm;
extern "C" void TESBipedModelForm_InitComponent(TESBipedModelForm* self, TESForm* apOwner)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void** vtable1 = *reinterpret_cast<void***>(p + 8);
    typedef void (*Func1)(void*, void*);
    Func1 f1 = reinterpret_cast<Func1>(vtable1[4]);
    f1(p + 8, apOwner);
    void** vtable2 = *reinterpret_cast<void***>(p + 0x48);
    typedef void (*Func2)(void*, void*);
    Func2 f2 = reinterpret_cast<Func2>(vtable2[4]);
    f2(p + 0x48, apOwner);
}
}   // namespace ns_TESBipedModelForm_InitComponent

// @f4 0x14014d760  shared/formcomponents/TESBipedModelForm.cpp:129
namespace ns_TESBipedModelForm_CopyComponent {
// Clears a biped model component's data: both world models, both inventory icons and the constraint template clear
// theirs.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; members after CommonLibF4 FormComponents.h.


class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    unsigned char unknown008[0x38];
};



class TESModelRDT : public BaseFormComponent
{
};

// src: RTTI (TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent
{
public:
    void TESBipedModelForm_CopyComponent(BaseFormComponent* source);

    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT constraintTemplate;
};

void TESBipedModelForm::TESBipedModelForm_CopyComponent(BaseFormComponent* apCopyFC)
{
    TESBipedModelForm* other = dynamic_cast<TESBipedModelForm*>(apCopyFC);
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
}   // namespace ns_TESBipedModelForm_CopyComponent

// @f4 0x14014d840  shared/formcomponents/TESBipedModelForm.cpp:190
namespace ns_TESBipedModelForm_GetFormAsBipedModel {
struct ArmorFormView14014d840 {
    void* vtable;
    char unk08[0x12];
    uint8_t formType;
    char unk1b[0xad];
    char armorComponent[8];
};

// src: reasoned name (checks form type 0x1D, ARMO, and returns its component at 0xC8)
void* GetArmorComponentFromForm(ArmorFormView14014d840* apForm) {
    if (apForm && apForm->formType == 0x1d)
        return apForm->armorComponent;
    return 0;
}
}   // namespace ns_TESBipedModelForm_GetFormAsBipedModel

// @f4 0x14014d860  shared/formcomponents/TESBipedModelForm.cpp:239
namespace ns_TESBipedModelForm_GetIcon_TESForm {
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESBipedModelForm_RTTI_Type_Descriptor[];
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
const char* BSFixedString_QString(const char*);
unsigned int BSFixedString_QLength(const char*);
__int64 TESObjectREFR_GetOwnerAsNPC(__int64);
int TESActorBase_GetSex(__int64);

struct TESForm;
struct TESObjectREFR;

// TESBipedModelForm::GetIcon  // src: PC_PDB_2019 0x14014d860
const char* TESBipedModelForm_GetIcon(TESForm* apObj, TESObjectREFR* apRef)
{
    const char* icon = (const char*)RTDynamicCast(
        (__int64)apObj, 0, (__int64)TESForm_RTTI_Type_Descriptor, (__int64)TESBipedModelForm_RTTI_Type_Descriptor, 0);
    if (icon != nullptr)
    {
        if (apRef == nullptr)
            return BSFixedString_QString(icon + 144);
        __int64 owner = TESObjectREFR_GetOwnerAsNPC((__int64)apRef);
        int sex;
        if (owner != 0)
            sex = TESActorBase_GetSex(owner);
        else
            sex = 0;
        if (BSFixedString_QLength(icon + 16 * ((__int64)sex + 9)) == 0 && sex == 1)
            sex = 0;
        return BSFixedString_QString(icon + 16 * ((__int64)sex + 9));
    }
    return icon;
}
}   // namespace ns_TESBipedModelForm_GetIcon_TESForm

// @f4 0x14014d930  shared/formcomponents/TESBipedModelForm.cpp:266
namespace ns_TESBipedModelForm_GetMessageIcon_TESForm {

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

TESNPC* TESObjectREFR_GetOwnerAsNPC(TESObjectREFR* ref);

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
        TESNPC* owner = TESObjectREFR_GetOwnerAsNPC(apRef);
        int sex = owner ? owner->GetSex() : SEX_MALE;
        if (!biped->icons[sex].path.QLength() && sex == SEX_FEMALE)
            sex = SEX_MALE;
        return biped->icons[sex].path.QString();
    }
    return 0;
}
}   // namespace ns_TESBipedModelForm_GetMessageIcon_TESForm

// @f4 0x14014da10  shared/formcomponents/TESBipedModelForm.cpp:217
extern "C" void* RTDynamicCast(void* obj, void* type, void* srcType, void* targetType, int flags);
extern "C" void* TESObjectREFR_GetOwnerAsNPC(void* self);
extern "C" int TESActorBase_GetSex(void* self);
extern "C" int BSFixedString_QLength(void* self);
extern "C" void* TESBipedModelForm_RTTI_Type_Descriptor;
extern "C" void* TESForm_RTTI_Type_Descriptor;

extern "C" void* TESBipedModelForm_GetWorldModel(void* self, void* apRef)
{
    void* rdi = RTDynamicCast(self, nullptr, &TESForm_RTTI_Type_Descriptor, &TESBipedModelForm_RTTI_Type_Descriptor, 0);
    if (rdi == nullptr) {
        return nullptr;
    }
    int ebx;
    if (apRef == nullptr) {
        void* rcx = reinterpret_cast<uint8_t*>(rdi) + 8;
        void** vtbl = *reinterpret_cast<void***>(rcx);
        return reinterpret_cast<void*(*)(void*)>(vtbl[7])(rcx);
    }
    void* rax = TESObjectREFR_GetOwnerAsNPC(apRef);
    if (rax != nullptr) {
        ebx = TESActorBase_GetSex(rax);
    } else {
        ebx = 0;
    }
    void* rcx = reinterpret_cast<uint8_t*>(rdi) + 0x10 + (static_cast<int64_t>(ebx) << 6);
    if (BSFixedString_QLength(rcx) == 0) {
        if (ebx == 1) {
            ebx = 0;
        }
    }
    rcx = reinterpret_cast<uint8_t*>(rdi) + 8 + (static_cast<int64_t>(ebx) << 6);
    void** vtbl = *reinterpret_cast<void***>(rcx);
    return reinterpret_cast<void*(*)(void*)>(vtbl[7])(rcx);
}

// @f4 0x14014dad0  shared/formcomponents/TESBipedModelForm.cpp:294
namespace ns_TESBipedModelForm_GetWorldTESModel_TESForm {
struct BSFixedString
{
    const void* data;

    uint32_t BSFixedString_QLength() const;
};

// One 0x40-byte model entry: the model path at +0x08.
class BGSMaterialSwap;
struct BGSModelMaterialSwap
{
    const void* const* vtable;
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    void* unk28;
    BGSMaterialSwap* pSwapForm;
    void* unk38;
};

class TESBipedModelForm
{
public:
    virtual ~TESBipedModelForm();

    BGSModelMaterialSwap models[2];
};

class TESNPC
{
public:
    int TESActorBase_GetSex() const;
};

class TESObjectREFR
{
public:
    TESNPC* TESObjectREFR_GetOwnerAsNPC() const;
};

// Picks the form's biped model for the reference's sex, falling back to the first model when the second has no path.
BGSModelMaterialSwap* TESBipedModelForm_GetWorldTESModel_TESForm(TESForm* apObj, TESObjectREFR* apRef)
{
    TESBipedModelForm* biped = dynamic_cast<TESBipedModelForm*>(apObj);
    if (!biped)
        return 0;
    if (!apRef)
        return &biped->models[0];
    TESNPC* npc = apRef->TESObjectREFR_GetOwnerAsNPC();
    int sex = npc ? npc->TESActorBase_GetSex() : 0;
    if (biped->models[sex].cModel.BSFixedString_QLength() == 0 && sex == 1)
        sex = 0;
    return &biped->models[sex];
}
}   // namespace ns_TESBipedModelForm_GetWorldTESModel_TESForm

// @f4 0x14014db90  shared/formcomponents/TESBipedModelForm.cpp:316
namespace ns_TESBipedModelForm_GetWorldTESModel_SEX {
class TESBipedModelForm;
extern "C" int32_t BSFixedString_QLength(void* self);

extern "C" void* TESBipedModelForm_GetWorldTESModel_SEX(TESBipedModelForm* self, int32_t aeSex)
{
    int32_t idx = aeSex;
    int32_t ok = BSFixedString_QLength(reinterpret_cast<uint8_t*>(self) + 0x10 + (static_cast<int64_t>(idx) << 6));
    if (ok == 0 && idx == 1) {
        idx = 0;
    }
    return reinterpret_cast<uint8_t*>(self) + 8 + (static_cast<int64_t>(idx) << 6);
}
}   // namespace ns_TESBipedModelForm_GetWorldTESModel_SEX

// @f4 0x14014dbe0  shared/formcomponents/TESBipedModelForm.cpp:342
namespace ns_TESBipedModelForm_GetIcon_SEX {
struct LocalizedEntry // src: reasoned
{
    void* unk00;
    void* unk08;
};

int32_t BSFixedString_QLength( const LocalizedEntry* entry );
const char* BSFixedString_QString( const LocalizedEntry* entry );

struct TESBipedModelForm // src: reasoned
{
    uint64_t unk00[18];
    LocalizedEntry entries[4];

    const char* TESBipedModelForm_GetIcon_SEX( int32_t index ) const;
};

const char* TESBipedModelForm::TESBipedModelForm_GetIcon_SEX( int32_t aeSex ) const
{
    if ( BSFixedString_QLength( &entries[aeSex] ) == 0 && aeSex == SEX_FEMALE )
    {
        aeSex = SEX_MALE;
    }
    return BSFixedString_QString( &entries[aeSex] );
}
}   // namespace ns_TESBipedModelForm_GetIcon_SEX

// @f4 0x14014dc30  shared/formcomponents/TESBipedModelForm.cpp:360
extern uint32_t BSFixedString_QLength(const void *string);
extern const char *BSFixedString_QString(const void *string);
inline const void *PreferredTextSlot(const void *object, int32_t index) {
  return static_cast<const uint8_t *>(object) +
         (static_cast<int64_t>(index) * 3 + 23) * 8;
}
// src: reasoned — selects the preferred text slot with a fallback for an empty
// alternate.
const char *GetPreferredSlotText(const void *object, int32_t index) {
  if (!BSFixedString_QLength(PreferredTextSlot(object, index)) && index == 1)
    index = 0;
  return BSFixedString_QString(PreferredTextSlot(object, index));
}

// @f4 0x14014dc90  shared/formcomponents/TESBipedModelForm.cpp:329
namespace ns_TESBipedModelForm_GetWorldModel_SEX {
// src: RTTI (class key TESModel)
class TESModel {
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Copy(TESModel* source);
    virtual const char* GetName();

    BSFixedString name;  // +0x08
    uint64_t pTexturesA;      // +0x10
    uint64_t pMaterialsA;      // +0x18
    uint64_t pAddonsA;      // +0x20
    uint32_t unk28;      // +0x28
    uint8_t cFlags;       // +0x2c
    uint8_t pad2d[3];
};

// src: RTTI (class key BGSModelMaterialSwap)
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
public:
    BGSMaterialSwap* materialSwap;       // +0x30
    float materialSwapScale;  // +0x38
};


// src: RTTI (class key TESBipedModelForm)
class TESBipedModelForm : public BaseFormComponent {
public:
    const char* GetModelName(int index);

    BGSModelMaterialSwap models[2];  // +0x08
};

// src: reasoned name (length of an engine string)
int BSFixedString_QLength(const BSFixedString* value);

// Name of the male or female model; an empty female model falls back to the
// male one.
const char* TESBipedModelForm::GetModelName(int aeSex)
{
    if (!BSFixedString_QLength(&models[aeSex].name)) {
        if (aeSex == SEX_FEMALE) {
            aeSex = SEX_MALE;
        }
    }
    return models[aeSex].GetName();
}
}   // namespace ns_TESBipedModelForm_GetWorldModel_SEX

// @f4 0x14014dd10  shared/formcomponents/TESBipedModelForm.cpp:385
namespace ns_TESBipedModelForm_CalcFemaleFilename {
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

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern const char str_M[];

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
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(oldString, false);
        }
    }

    if (apMaleFilename && *apMaleFilename) {
        char filename[260];
        strcpy_s(filename, sizeof(filename), apMaleFilename);
        char* marker = strstr(filename, str_M);
        if (marker) {
            marker[1] = 'F';
            aOutFemaleFilename.Set(filename, 0);
        }
    }
}
}   // namespace ns_TESBipedModelForm_CalcFemaleFilename

// @f4 0x14014de40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESBipedModelForm_lambda_8879e43f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESBipedModelForm_lambda_8879e43f_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESBipedModelForm_lambda_8879e43f_operator_call

// @f4 0x14014dec0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESBipedModelForm_lambda_c1a51818_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14014df50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESBipedModelForm_lambda_eb766a53_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESBipedModelForm_lambda_eb766a53_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESBipedModelForm_lambda_eb766a53_operator_call

// @f4 0x14014df70  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESBipedModelForm_lambda_eb766a53_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14014dfc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESBipedModelForm_lambda_d640b726_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESBipedModelForm_lambda_d640b726_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESBipedModelForm_lambda_d640b726_operator_call

// @f4 0x14014e010  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESBipedModelForm_lambda_d640b726_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14014e070
namespace ns_TESModelRDT_ctor {
extern char TESModelRDT_vftable;

void TESModel_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESModelRDT_ctor(VtableObject* object)
{
    TESModel_ctor(object);
    object->vtable = &TESModelRDT_vftable;
    return object;
}
}   // namespace ns_TESModelRDT_ctor

// @f4 0x14014e0b0
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESBipedModelForm_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESBipedModelForm_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESBipedModelForm_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14014e110
namespace ns_TESModelRDT_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESModel_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESModelRDT_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESModel_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESModelRDT_scalar_deleting_dtor

// @f4 0x14014e170  shared/formcomponents/TESModel.h:98
class TESModelRDT;
class BGSModelMaterialSwap;

// src: RTTI and CommonLibF4, TESModel::GetAsModelMaterialSwap, slot 9.
extern "C" BGSModelMaterialSwap* TESModel_GetAsModelMaterialSwap(TESModelRDT*)
{
    return nullptr;
}

// @f4 0x14014e180  shared/formcomponents/BGSMessageIcon.h:50
namespace ns_BGSMessageIcon_GetMessageIconTextureNameLength {
struct BGSMessageIcon;

struct BGSMessageIcon
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void GetMessageIconTextureNameLength();
};

int BSFixedString_QLength(void*);

void BGSMessageIcon::GetMessageIconTextureNameLength()
{
    BSFixedString_QLength(&m10);
}
}   // namespace ns_BGSMessageIcon_GetMessageIconTextureNameLength

// @f4 0x14014e190  shared/formcomponents/TESTexture.h:45
namespace ns_TESTexture_GetTextureNameLength_TESBipedModelForm {
struct TESTexture;

struct TESTexture
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    void GetTextureNameLength();
};

int BSFixedString_QLength(void*);

void TESTexture::GetTextureNameLength()
{
    BSFixedString_QLength(&m8);
}
}   // namespace ns_TESTexture_GetTextureNameLength_TESBipedModelForm

// @f4 0x1429abac0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TESBipedModelForm {
extern float DEG_1_TESBipedModelForm;
extern float DEG_15_TESBipedModelForm;

// Derives one global setting from another at startup.
void init_DEG_15_TESBipedModelForm()
{
    DEG_15_TESBipedModelForm = DEG_1_TESBipedModelForm * 15.0f;
}
}   // namespace ns_init_DEG_15_TESBipedModelForm

// @f4 0x1429abae0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TESBipedModelForm;
extern float DEG_1_TESBipedModelForm;

void init_DEG_1_TESBipedModelForm()
{
    DEG_1_TESBipedModelForm = DEG_TO_RAD_TESBipedModelForm;
}

// @f4 0x1429abb00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESBipedModelForm[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESBipedModelForm()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESBipedModelForm, 0);
}

// @f4 0x1429abb10  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_TESBipedModelForm;
extern float fBS2HkScaleSC_TESBipedModelForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESBipedModelForm()
{
    fBS2HkScaleSC_TESBipedModelForm = 1.0f / fHk2BSScaleSC_TESBipedModelForm;
}

// @f4 0x1429abb30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESBipedModelForm {
extern float DEG_15_TESBipedModelForm;
extern float fMaxAngleToConsiderForwardC_TESBipedModelForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESBipedModelForm()
{
    fMaxAngleToConsiderForwardC_TESBipedModelForm = DEG_15_TESBipedModelForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESBipedModelForm

// @f4 0x1429abb50  bspathfinding/MovementDefines.h:205
extern float DEG_1_TESBipedModelForm;
extern float fSmallAngleS_TESBipedModelForm;

void init_Movement_Constants_fSmallAngleS_TESBipedModelForm()
{
    fSmallAngleS_TESBipedModelForm = DEG_1_TESBipedModelForm;
}

// @f4 0x1429abb70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESBipedModelForm {
extern float DEG_1_TESBipedModelForm;
extern float fSmallAngleSpeedS_TESBipedModelForm;

void init_Movement_Constants_fSmallAngleSpeedS_TESBipedModelForm()
{
    fSmallAngleSpeedS_TESBipedModelForm = DEG_1_TESBipedModelForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESBipedModelForm

// @f4 0x1429abb90  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_TESBipedModelForm;
extern "C" float vBS2HkScaleSC_TESBipedModelForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESBipedModelForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESBipedModelForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESBipedModelForm()
{
    float v = fBS2HkScaleSC_TESBipedModelForm;
    vBS2HkScaleSC_TESBipedModelForm = v;
    vBS2HkScaleSC_m128_f32_1_TESBipedModelForm = v;
    vBS2HkScaleSC_m128_f32_2_TESBipedModelForm = v;
}

// @f4 0x1429abbc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESBipedModelForm {
extern "C" float fHk2BSScaleSC_TESBipedModelForm;
extern "C" float vHk2BSScaleSC_TESBipedModelForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESBipedModelForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESBipedModelForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESBipedModelForm()
{
    float v = fHk2BSScaleSC_TESBipedModelForm;
    vHk2BSScaleSC_TESBipedModelForm = v;
    vHk2BSScaleSC_m128_f32_1_TESBipedModelForm = v;
    vHk2BSScaleSC_m128_f32_2_TESBipedModelForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESBipedModelForm

// @f4 0x142b57a20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESBipedModelForm {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESBipedModelForm
