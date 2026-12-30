// Functions of shared/formcomponents/TESAIForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/Member18_Object.h"
#include "BaseFormComponent.h"
#include "Setting.h"
#include "types/MemoryManager.h"
#include "types/PackageList.h"
#include "types/TESPackage.h"

// @f4 0x14014c810  bsmain/Setting.h:704
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESAIForm_lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14014c830  bsmain/Setting.h:704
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

int TESAIForm_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14014c890  bsmain/Setting.h:728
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
int TESAIForm_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}

// @f4 0x14014c8d0  shared/formcomponents/TESAIForm.cpp:50
namespace ns_TESAIForm_ctor {
// The sub-object initialiser.  src: reasoned name
extern "C" void PackageList_ctor(void* aSub);

// The AI form.  src: RTTI (??_7TESAIForm@@6B@)
class TESAIForm
{
public:
    TESAIForm();
    virtual void Slot00();

    volatile unsigned int m_u8;     // 0x08
    unsigned int m_u0c;    // 0x0c
    unsigned short m_w10;  // 0x10
    char pad012[0x06];     // 0x12
    char m_sub18[0x08];    // 0x18
};

// Initialises the AI form.
// src: reasoned name
TESAIForm::TESAIForm()
{
    PackageList_ctor(&m_sub18);
    m_u8 = (m_u8 & 0xffe06010) | 0x6010;
    m_u0c = 0;
    m_w10 = 0;
}
}   // namespace ns_TESAIForm_ctor

// @f4 0x14014c920  shared/formcomponents/TESAIForm.cpp:60
namespace ns_TESAIForm_dtor {
struct TESAIForm;

struct TESAIForm
{
	void** pVtable;
	char pad08[0x10];
	Member18_Object k18;
};

extern void* TESAIForm_vftable[];
extern void* BaseFormComponent_vftable[];
void PackageList_FreePackageList(void*);
void PackageList_dtor(void*);

void TESAIForm_dtor(TESAIForm* apThis)
{
	apThis->pVtable = TESAIForm_vftable;
	PackageList_FreePackageList(&apThis->k18);
	PackageList_dtor(&apThis->k18);
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_TESAIForm_dtor

// @f4 0x14014c970  shared/formcomponents/TESAIForm.cpp:68
namespace ns_TESAIForm_InitializeDataComponent {
// Gives a new AI form component its default AI data: confidence 4 and morality 3, everything else zero.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the AI data after CommonLibF4 FormComponents.h.
struct AIDATA_GAME
{
    uint32_t aggression : 2;
    uint32_t confidence : 3;
    uint32_t energy : 8;
    uint32_t morality : 2;
    uint32_t unused : 3;
    uint32_t assistance : 2;
    uint32_t useAggroRadius : 1;
    uint16_t aggroRadius[3];
    uint32_t noSlowApproach : 1;
};

// src: RTTI (TESAIForm)
class TESAIForm
{
public:
    virtual ~TESAIForm();
    void InitializeDataComponent();   // InitializeDataComponent (src: CommonLibF4 FormComponents.h)

    AIDATA_GAME aiData;
};

void TESAIForm::InitializeDataComponent()
{
    aiData.aggression = 0;
    aiData.confidence = 4;
    aiData.energy = 0;
    aiData.morality = 3;
    aiData.unused = 0;
    aiData.assistance = 0;
    aiData.useAggroRadius = 0;
    aiData.aggroRadius[0] = 0;
    aiData.aggroRadius[1] = 0;
    aiData.aggroRadius[2] = 0;
}
}   // namespace ns_TESAIForm_InitializeDataComponent

// @f4 0x14014c990  shared/formcomponents/TESAIForm.cpp:85
namespace ns_TESAIForm_ClearDataComponent {
struct TESAIForm;

struct TESAIForm
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void PackageList_FreePackageList(void*);

void TESAIForm_ClearDataComponent(TESAIForm* apArg1)
{
    PackageList_FreePackageList(&apArg1->m18);
}
}   // namespace ns_TESAIForm_ClearDataComponent

// @f4 0x14014c9a0  shared/formcomponents/TESAIForm.cpp:333
namespace ns_TESAIForm_CopyComponent {
// Copies the AI data and the package list of another AI component.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.



// src: CommonLibF4 FormComponents.h (AIDATA_GAME is 0x10 bytes of bit-fields and values)
struct AIDATA_GAME
{
    unsigned char unknown000[0x10];
};

// src: CommonLibF4 FormComponents.h (PackageList, a list of packages)
class PackageList
{
public:
    void PackageList_Copy(const PackageList& other);   // copies another list

    unsigned char unknown000[0x10];
};

// src: RTTI (TESAIForm), members after CommonLibF4 FormComponents.h
class TESAIForm : public BaseFormComponent
{
public:
    void InitializeDataComponent();
    void ClearDataComponent();
    void CopyComponent(BaseFormComponent* copy);   // src: CommonLibF4 FormComponents.h (BaseFormComponent slot 06; vtable from the f4decomp symbol map)

    AIDATA_GAME aiData;      // 08
    PackageList aiPackList;  // 18
};

void TESAIForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    TESAIForm* other = dynamic_cast<TESAIForm*>(apCopyFC);
    if (other)
    {
        memcpy_s(&aiData, sizeof(aiData), &other->aiData, sizeof(aiData));
        aiPackList.PackageList_Copy(other->aiPackList);
    }
}
}   // namespace ns_TESAIForm_CopyComponent

// @f4 0x14014ca10  shared/formcomponents/TESAIForm.cpp:424
namespace ns_TESAIForm_InitComponent {
// Clears the AI form's package list unless the global switch at bFixAIPackagesOnLoad_uValue_str is set.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern bool bFixAIPackagesOnLoad_uValue_str;

// src: CommonLibF4 FormComponents.h (PackageList, a list of packages)
class PackageList
{
public:
    void InitItem();

    unsigned char unknown000[0x10];
};


// src: RTTI (TESAIForm), members after CommonLibF4 FormComponents.h
class TESAIForm : public BaseFormComponent
{
public:
    void InitComponent();   // BaseFormComponent slot 04 of the symbol map's TESAIForm vtable

    unsigned char unknown008[0x10];   // aiData (AIDATA_GAME)
    PackageList aiPackList;           // 18
};

void TESAIForm::InitComponent()
{
    if (!bFixAIPackagesOnLoad_uValue_str)
        aiPackList.InitItem();
}
}   // namespace ns_TESAIForm_InitComponent

// @f4 0x14014ca30  shared/formcomponents/TESAIForm.cpp:345
extern "C" {
    extern void* imp_memcpy_s;
}

typedef size_t (*memcpy_s_t)(void* dest, size_t destSize, const void* src, size_t count);

extern "C" void TESAIForm_CopyAIData(void* rcx, void* rdx, void* r8, uint32_t r9d)
{
    void* dest = (void*)((uintptr_t)rcx + 8);
    void* src = (void*)((uintptr_t)rdx + 8);
    uint32_t count = 0x10;
    uint32_t destSize = 0x10;

    memcpy_s_t memcpy_s = (memcpy_s_t)imp_memcpy_s;
    memcpy_s(dest, destSize, src, count);
}

// @f4 0x14014ca50  shared/formcomponents/TESAIForm.cpp:351
namespace ns_TESAIForm_CopyAIPackageList {
// src: reasoned name

void* PackageList_Copy(void*, void*);

void* TESAIForm_CopyAIPackageList(char* rcx, char* apAIForm)
{
    return PackageList_Copy(rcx + 24, apAIForm + 24);
}
}   // namespace ns_TESAIForm_CopyAIPackageList

// @f4 0x14014ca70  shared/formcomponents/TESAIForm.cpp:95
unsigned TESAIForm_GetAggression(unsigned* values) {
    return values[2] & 3u;
}

// @f4 0x14014ca80  shared/formcomponents/TESAIForm.cpp:106
class DispatchInterface_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

void TESAIForm_SetAggression(uint64_t self, uint64_t acAggression, uint64_t abAddChange)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) & 0xfffffffcu);
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) | (static_cast<uint32_t>(static_cast<uint8_t>(acAggression)) & 3));
    if (static_cast<uint8_t>(abAddChange) == 0) {
        return;
    }
    if ((self + 0xffffffffffffff08ULL) == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_23*>((self + 0xffffffffffffff08ULL))->Invoke(8);
    return;
}

// @f4 0x14014cab0  shared/formcomponents/TESAIForm.cpp:121
namespace ns_TESAIForm_GetAssistance {
// An object with packed flags at +0x8.  src: reasoned name
struct TESAIForm {
    char unknown000[0x8];
    uint32_t bits;

    uint32_t TESAIForm_GetAssistance() const;
};

// The 2-bit field at bit 18.
uint32_t TESAIForm::TESAIForm_GetAssistance() const
{
    return (bits >> 18) & 3;
}
}   // namespace ns_TESAIForm_GetAssistance

// @f4 0x14014cac0  shared/formcomponents/TESAIForm.cpp:132
namespace ns_TESAIForm_SetAssistance {
class TESForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};

uint64_t TESAIForm_SetAssistance(uint64_t self, uint64_t acAssistance)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) & 0xfff3ffffu);
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) | ((static_cast<uint32_t>(static_cast<uint8_t>(acAssistance)) & 3) << 0x12));
    if ((self + 0xffffffffffffff08ULL) == 0) {
        return static_cast<uint64_t>(((static_cast<uint32_t>(static_cast<uint8_t>(acAssistance)) & 3) << 0x12));
    }
    return reinterpret_cast<TESForm*>((self + 0xffffffffffffff08ULL))->AddChange(8);
}
}   // namespace ns_TESAIForm_SetAssistance

// @f4 0x14014caf0  shared/formcomponents/TESAIForm.cpp:199
extern "C" {
    extern void* pConfidenceLevelsA[];
}

float TESAIForm_GetConfidenceLevel(void* rcx) {
    struct Target {
        uint64_t unk00;
        float val;
    };
    struct Input {
        uint8_t unk00[8];
        uint32_t val08;
    };
    Input* input = (Input*)rcx;
    uint32_t val = input->val08;
    void* ptr = pConfidenceLevelsA[(val >> 2) & 7];
    Target* target = (Target*)ptr;
    return target->val;
}

// @f4 0x14014cb20  shared/formcomponents/TESAIForm.cpp:206
namespace ns_TESAIForm_GetConfidenceLevel_uchar {
// The confidence setting's value for a level below 5 (the settings at pConfidenceLevelsA); 0 for any other level.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (Setting), members and getters after CommonLibF4 Settings.h
class Setting
{
public:
    virtual ~Setting();

    float GetFloat() const { return _value.f; }
    uint32_t GetUInt() const { return _value.u; }

    SETTING_VALUE _value;   // 08
    const char* _key;       // 10
};

extern Setting* pConfidenceLevelsA[5];


// src: RTTI (TESAIForm; BaseFormComponent first)
class TESAIForm : public BaseFormComponent
{
public:
    static float GetConfidenceLevel(uint8_t level);
};

float TESAIForm::GetConfidenceLevel(uint8_t acConfidence)
{
    if (acConfidence >= 5)
        return 0.0f;
    return pConfidenceLevelsA[acConfidence]->GetFloat();
}
}   // namespace ns_TESAIForm_GetConfidenceLevel_uchar

// @f4 0x14014cb50  shared/formcomponents/TESAIForm.cpp:216
namespace ns_TESAIForm_GetConfidenceLevel_float {
extern const float real_40800000;  // maximum
extern const float real_3f800000;  // 1.0

struct CurveKey
{
	uint64_t unk00;  // 00
	float    value;  // 08
};

extern CurveKey* pConfidenceLevelsA[];

inline float FloorValue(float a_value)
{
	float truncated = static_cast<float>(static_cast<int32_t>(a_value));
	return a_value - truncated >= 0.0f ? truncated : truncated - real_3f800000;
}

inline float CeilValue(float a_value)
{
	float result = static_cast<float>(static_cast<int32_t>(a_value));
	if (!(result - a_value >= 0.0f))
		result += real_3f800000;
	return result;
}

float TESAIForm_GetConfidenceLevel_float(float afConfidence)
{
	if (afConfidence > real_40800000)
		afConfidence = real_40800000;
	else if (!(afConfidence >= 0.0f))
		afConfidence = 0.0f;
	uint32_t low = static_cast<uint32_t>(FloorValue(afConfidence));
	uint32_t high = static_cast<uint32_t>(CeilValue(afConfidence));
	float lowValue = pConfidenceLevelsA[low]->value;
	float highValue = pConfidenceLevelsA[high]->value;
	return lowValue + (highValue - lowValue) * (afConfidence - static_cast<float>(low));
}
}   // namespace ns_TESAIForm_GetConfidenceLevel_float

// @f4 0x14014cbf0  shared/formcomponents/TESAIForm.cpp:193
namespace ns_TESAIForm_GetConfidence {
// An object with packed flags at +0x8.  src: reasoned name
struct TESAIForm {
    char unknown000[0x8];
    uint32_t bits;

    uint32_t TESAIForm_GetConfidence() const;
};

// The 3-bit field at bit 2.
uint32_t TESAIForm::TESAIForm_GetConfidence() const
{
    return (bits >> 2) & 7;
}
}   // namespace ns_TESAIForm_GetConfidence

// @f4 0x14014cc00  shared/formcomponents/TESAIForm.cpp:236
// The object whose flag word is updated.  src: reasoned name
struct Flagged {
    char pad00[0x08];
    uint32_t flags;  // +0x08
};

// The base object reached by backing up 0xF8 bytes.  src: reasoned name
struct Base {
    void** vtbl;  // +0x00
};

typedef void (*BaseSlot13)(Base*, int);

// Sets the mode bits and forwards to the base object when requested.
// src: reasoned name
void TESAIForm_SetConfidence(Flagged* self, uint8_t mode, bool apply)
{
    self->flags = (self->flags & 0xFFFFFFE3u) |
                  ((static_cast<uint32_t>(mode) & 7u) << 2);

    if (apply)
    {
        Base* base = reinterpret_cast<Base*>(reinterpret_cast<char*>(self) - 0xF8);
        if (base != NULL)
        {
            void** vtbl = base->vtbl;
            BaseSlot13 call = reinterpret_cast<BaseSlot13>(vtbl[13]);
            call(base, 8);
        }
    }
}

// @f4 0x14014cc40  shared/formcomponents/TESAIForm.cpp:253
unsigned TESAIForm_GetEnergy(unsigned* values) {
    return values[2] >> 5;
}

// @f4 0x14014cc50  shared/formcomponents/TESAIForm.cpp:264
namespace ns_TESAIForm_SetEnergy {
// Only the slot this file needs is named; the earlier ones keep the layout.
class TESForm {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t changeFlags);  // 13
};

// The AI settings of an actor base.  src: RTTI (TESAIForm); bit widths from the setters next to this one
struct AIDATA {
    uint32_t aggression : 2;
    uint32_t confidence : 3;
    uint32_t energyLevel : 8;
};


// src: RTTI
class TESAIForm : public BaseFormComponent {
public:
    void SetEnergyLevel(uint8_t energyLevel, bool markChanged);

    AIDATA aiData;  // 08
};

// The earlier part of TESActorBase (TESForm and the components before TESAIForm), as one block.
class TESActorBaseHead : public TESForm {
public:
    char m_pad08[0xf0];
};

// src: RTTI; TESAIForm sits at +0xF8.
class TESActorBase : public TESActorBaseHead, public TESAIForm {
public:
    enum ChangeFlags {
        CHANGE_ACTOR_BASE_AIDATA = 1 << 3
    };
};

// src: reasoned name (third AIDATA field after aggression and confidence; the actor base default writes 50)
void TESAIForm::SetEnergyLevel(uint8_t acEnergy, bool abAddChange)
{
    aiData.energyLevel = acEnergy;
    if (abAddChange) {
        TESActorBase* actorBase = static_cast<TESActorBase*>(this);
        if (actorBase)
            actorBase->AddChange(TESActorBase::CHANGE_ACTOR_BASE_AIDATA);
    }
}
}   // namespace ns_TESAIForm_SetEnergy

// @f4 0x14014cc90  shared/formcomponents/TESAIForm.cpp:278
class ModeOwner
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Refresh(int32_t mode);

    uint32_t flags;
};

void TESAIForm_SetMorality(ModeOwner* owner, uint8_t mode, bool notify)
{
    if (mode >= 4)
        return;

    owner->flags &= 0xFFFF9FFF;
    owner->flags |= (uint32_t)(mode & 3) << 13;

    if (notify)
    {
        ModeOwner* self = (ModeOwner*)((uint8_t*)owner - 0xF8);
        if (self != 0)
            self->Refresh(8);
    }
}

// @f4 0x14014ccd0  shared/formcomponents/TESAIForm.cpp:298
namespace ns_TESAIForm_SetAIData {
// src: PC_PDB_2019 0x14014ccd0

struct TESForm {
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetChanged(uint32_t flags);
};

struct AIDATA {
    uint8_t cAggression;
    uint8_t cConfidence;
    uint8_t cEnergy;
    uint8_t cMorality;
    uint8_t cUnused;
    uint8_t cAssistance;
    uint8_t bAggroRadius;
    uint8_t unk07;
    uint32_t radii[3];
    uint8_t bNoSlowApproach;
};

struct TESAIForm {
    uint8_t unk00[8];
    uint32_t aggro : 2;
    uint32_t confidence : 3;
    uint32_t energy : 8;
    uint32_t responsibility : 2;
    uint32_t unkBit15 : 3;
    uint32_t mood : 2;
    uint32_t aggroRadiusBehavior : 1;
    uint32_t unkBit21 : 11;
    uint16_t radii[3];
    uint8_t unk12[2];
    uint32_t noSlowApproach : 1;

    void SetAIData(AIDATA* data);
};

void TESAIForm::SetAIData(AIDATA* pAIData) {
    if (!pAIData) {
        return;
    }
    TESForm* form = (TESForm*)((uintptr_t)this - 0xF8);
    aggro = pAIData->cAggression;
    if (form) {
        form->SetChanged(8);
    }
    mood = pAIData->cAssistance;
    if (form) {
        form->SetChanged(8);
    }
    confidence = pAIData->cConfidence;
    if (form) {
        form->SetChanged(8);
    }
    energy = pAIData->cEnergy;
    if (form) {
        form->SetChanged(8);
    }
    if (pAIData->cMorality < 4) {
        responsibility = pAIData->cMorality;
        if (form) {
            form->SetChanged(8);
        }
    }
    aggroRadiusBehavior = pAIData->bAggroRadius;
    if (form) {
        form->SetChanged(8);
    }
    noSlowApproach = pAIData->bNoSlowApproach;
    for (int i = 0; i < 3; ++i) {
        uint32_t r = pAIData->radii[i];
        radii[i] = (uint16_t)(r < 0xFFFF ? r : 0xFFFF);
        if (form) {
            form->SetChanged(8);
        }
    }
    if (confidence >= 5) {
        confidence = 0;
    }
}
}   // namespace ns_TESAIForm_SetAIData

// @f4 0x14014ce70  shared/formcomponents/TESAIForm.cpp:141
namespace ns_TESAIForm_HasAnAggroRadius {
struct TESAIForm
{
    uint32_t TESAIForm_HasAnAggroRadius() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 20; // 0x08
    uint32_t flag : 1;    // bit 20
};

// Returns flag bit 20.
uint32_t TESAIForm::TESAIForm_HasAnAggroRadius() const
{
    return flag;
}
}   // namespace ns_TESAIForm_HasAnAggroRadius

// @f4 0x14014ce80  shared/formcomponents/TESAIForm.cpp:147
namespace ns_TESAIForm_SetHasAggroRadius {
class TESForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};

uint64_t TESAIForm_SetHasAggroRadius(uint64_t self, uint64_t abAggro)
{
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) & 0xffefffffu);
    *reinterpret_cast<uint32_t*>(self + 0x8) = (*reinterpret_cast<const uint32_t*>(self + 0x8) | ((static_cast<uint32_t>(static_cast<uint8_t>(abAggro)) & 1) << 0x14));
    if ((self + 0xffffffffffffff08ULL) == 0) {
        return static_cast<uint64_t>(((static_cast<uint32_t>(static_cast<uint8_t>(abAggro)) & 1) << 0x14));
    }
    return reinterpret_cast<TESForm*>((self + 0xffffffffffffff08ULL))->AddChange(8);
}
}   // namespace ns_TESAIForm_SetHasAggroRadius

// @f4 0x14014ceb0  shared/formcomponents/TESAIForm.cpp:157
unsigned TESAIForm_GetNoSlowApproachAggroRadius(unsigned* values) {
    return values[5] & 1u;
}

// @f4 0x14014cec0  shared/formcomponents/TESAIForm.cpp:163
namespace ns_TESAIForm_SetNoSlowApproachAggroRadius {
struct TESAIForm;

struct TESAIForm
{
	char pad00[0x14];
	unsigned int u14;
    void SetNoSlowApproachAggroRadius(bool auiArg1);
};

void TESAIForm::SetNoSlowApproachAggroRadius(bool abSlow)
{
	u14 = u14 & 0xfffffffe;
	u14 = u14 | ((unsigned char)abSlow & 1);
}
}   // namespace ns_TESAIForm_SetNoSlowApproachAggroRadius

// @f4 0x14014cee0  shared/formcomponents/TESAIForm.cpp:170
uint16_t TESAIForm_GetAggroRadius(const void* table, uint32_t index)
{
    const char* data = static_cast<const char*>(table);
    const uint16_t* entries = reinterpret_cast<const uint16_t*>(data + 12);
    return entries[index];
}

// @f4 0x14014cef0  shared/formcomponents/TESAIForm.cpp:178
extern "C" void TESAIForm_SetAggroRadius(void* self, uint32_t index, uint32_t value)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint16_t clamped = 0xFFFFU;
    if (value < 0xFFFFU)
        clamped = static_cast<uint16_t>(value);
    *reinterpret_cast<uint16_t*>(base + (static_cast<uint64_t>(index) * 2) + 0xC) = clamped;
    if (self != nullptr) {
        uint8_t* obj = base - 0xF8;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            typedef void (*Func)(void*, uint32_t);
            Func fn = reinterpret_cast<Func>(vtable[0xD]);
            fn(obj, 8);
        }
    }
}

// @f4 0x14014cf30  shared/formcomponents/TESAIForm.cpp:435
namespace ns_TESAIForm_HasPackage {
struct TESAIForm;

struct TESAIForm
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void HasPackage();
};

void PackageList_HasPackage(void*);

void TESAIForm::HasPackage()
{
    PackageList_HasPackage(&m18);
}
}   // namespace ns_TESAIForm_HasPackage

// @f4 0x14014cf40  shared/formcomponents/TESAIForm.cpp:445
class EntryList;

extern void PackageList_AddPackage(EntryList* entries, void* item);

void TESAIForm_AddPackage(void* record, void* item)
{
    char* data = static_cast<char*>(record);
    EntryList* entries = reinterpret_cast<EntryList*>(data + 0x18);
    PackageList_AddPackage(entries, item);
}

// @f4 0x14014cf50  shared/formcomponents/TESAIForm.cpp:456
namespace ns_TESAIForm_MovePackage {
struct TESAIForm;

struct TESAIForm
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void MovePackage();
};

void PackageList_MovePackage(void*);

void TESAIForm::MovePackage()
{
    PackageList_MovePackage(&m18);
}
}   // namespace ns_TESAIForm_MovePackage

// @f4 0x14014cf60  shared/formcomponents/TESAIForm.cpp:472
struct TESAIForm;

struct TESAIForm
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void InsertPackageAt();
};

void PackageList_InsertPackageAt(void*);

void TESAIForm::InsertPackageAt()
{
    PackageList_InsertPackageAt(&m18);
}

// @f4 0x14014cf70  shared/formcomponents/TESAIForm.cpp:483
namespace ns_TESAIForm_DeletePackage {
struct TESAIForm;

struct TESAIForm
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    void DeletePackage();
};

void PackageList_RemovePackage(void*);

void TESAIForm::DeletePackage()
{
    PackageList_RemovePackage(&m18);
}
}   // namespace ns_TESAIForm_DeletePackage

// @f4 0x14014cf80  shared/formcomponents/TESAIForm.cpp:1110
// The record that holds the part at 0xf8 (virtual 0x68).
class TESAIForm_AddFormChange_Outer
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Run();
};

struct TESAIForm_AddFormChange_Inner;

// Reasoned: runs the record a part belongs to (both may be NULL).
void TESAIForm_AddFormChange(TESAIForm_AddFormChange_Inner* part)
{
    if (part)
    {
        TESAIForm_AddFormChange_Outer* outer = reinterpret_cast<TESAIForm_AddFormChange_Outer*>(reinterpret_cast<char*>(part) - 0xf8);
        if (outer)
            outer->Run();
    }
}

// @f4 0x14014cfa0  shared/formcomponents/TESAIForm.cpp:1123
namespace ns_TESAIForm_SaveGame {
// addr: 0x14014cfa0
// src: reasoned layout, PC_PDB_2019 0x14014cfa0

struct AIDATA_GAME
{
    unsigned int aggression : 2;
    unsigned int confidence : 3;
    unsigned int energyLevel : 8;
    unsigned int morality : 2;
    unsigned int mood : 3;
    unsigned int assistance : 2;
    unsigned int aggroRadiusBehavior : 1;
    unsigned short aggroRadius[3];
    unsigned int noSlowApproach : 1;
};

struct AIDATA_SAVE
{
    unsigned char aggression;
    unsigned char confidence;
    unsigned char energyLevel;
    unsigned char morality;
    unsigned char mood;
    unsigned char assistance;
    unsigned char aggroRadiusBehavior;
    unsigned int aggroRadius[3];
    bool noSlowApproach;
};

class TESPackage;
struct PackageList
{
    TESPackage* head;
    void* next;
};

struct SaveBufferLayout
{
    unsigned char pad[0x18];
    unsigned char flags[8];
};

class BGSSaveGameBuffer : public SaveBufferLayout
{
public:

    bool GetFlag(unsigned int auiBit) const
    {
        return ((*(const unsigned int*)(flags + (auiBit >> 3))) >> (auiBit & 7)) & 1;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);
};

struct TESAIFormLayout
{
    void* vtbl;
    AIDATA_GAME AIData;
    PackageList AIPackList;
};

class TESAIForm : public TESAIFormLayout
{
public:

    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

void TESAIForm::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    if (apSaveGameBuffer->GetFlag(27))
    {
        AIDATA_SAVE data;
        data.aggression = AIData.aggression;
        data.confidence = AIData.confidence;
        data.energyLevel = AIData.energyLevel;
        data.morality = AIData.morality;
        data.mood = AIData.mood;
        data.assistance = AIData.assistance;
        data.aggroRadiusBehavior = AIData.aggroRadiusBehavior;
        data.aggroRadius[0] = AIData.aggroRadius[0];
        data.aggroRadius[1] = AIData.aggroRadius[1];
        data.aggroRadius[2] = AIData.aggroRadius[2];
        data.noSlowApproach = AIData.noSlowApproach;
        apSaveGameBuffer->SaveDataEndian(&data, sizeof(data), 1, 0);
    }
}
}   // namespace ns_TESAIForm_SaveGame

// @f4 0x14014d060  shared/formcomponents/TESAIForm.cpp:1145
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

void BGSLoadGameBuffer_LoadDataEndian(Flaggable* source, Scratch* out, uint32_t kind, int32_t flags);
void TESAIForm_SetAIData(void* target, Scratch* data);

void TESAIForm_LoadGame(void* target, Flaggable* source)
{
    bool enabled = (source->unk40 >> 3) & 1;
    if (enabled)
    {
        Scratch scratch;
        BGSLoadGameBuffer_LoadDataEndian(source, &scratch, 0x18, 1);
        TESAIForm_SetAIData(target, &scratch);
    }
}

// @f4 0x14014d0d0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESAIForm_lambda_537554c4_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x14014d160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESAIForm_lambda_62660755_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESAIForm_lambda_62660755_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESAIForm_lambda_62660755_operator_call

// @f4 0x14014d180  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESAIForm_lambda_62660755_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14014d1b0
namespace ns_TESAIForm_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const TESAIForm_vftable[];
extern const void* const BaseFormComponent_vftable[];

void PackageList_FreePackageList(PackageList* packages);
void PackageList_dtor(PackageList* packages);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);


struct TESAIForm
{
    const void* dispatch;
    uint64_t behaviorSettings;
    uint64_t combatSettings;
    PackageList packages;

    TESAIForm* TESAIForm_scalar_deleting_dtor(uint32_t deleteFlags);
};

TESAIForm* TESAIForm::TESAIForm_scalar_deleting_dtor(uint32_t deleteFlags)
{
    dispatch = TESAIForm_vftable;
    PackageList_FreePackageList(&packages);
    PackageList_dtor(&packages);
    dispatch = BaseFormComponent_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_TESAIForm_scalar_deleting_dtor

// @f4 0x1429ab7b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAIForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESAIForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESAIForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESAIForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESAIForm

// @f4 0x1429ab7c0  shared/formcomponents/TESAIForm.cpp:30


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFixAIPackagesOnLoad;   // INISetting "bFixAIPackagesOnLoad:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFixAIPackagesOnLoad();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixAIPackagesOnLoad:General": registers it with the INISettingCollection.
// src: STRING "bFixAIPackagesOnLoad:General" (the key of the setting at bFixAIPackagesOnLoad)
void InitINISetting_bFixAIPackagesOnLoad_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFixAIPackagesOnLoad);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFixAIPackagesOnLoad);
}

// @f4 0x142b57890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAIForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESAIForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESAIForm

// @f4 0x142b578a0
namespace ns_atexit_bFixAIPackagesOnLoad {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFixAIPackagesOnLoad:General".
extern SettingT<INISettingCollection> bFixAIPackagesOnLoad;

// Exit-time destructor of the INI setting "bFixAIPackagesOnLoad:General".  src: STRING "bFixAIPackagesOnLoad:General" (the setting's key)
void DestroyINISetting_bFixAIPackagesOnLoad_General()
{
    bFixAIPackagesOnLoad.~SettingT();
}
}   // namespace ns_atexit_bFixAIPackagesOnLoad
