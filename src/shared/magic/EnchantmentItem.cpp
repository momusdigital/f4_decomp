// Functions of shared/magic/EnchantmentItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <stddef.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "Setting.h"
#include <new>
#include "TESForm.h"
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/EffectItemData.h"
#include "types/BGSListForm.h"
#include "types/BGSMaterialSwap.h"
#include "types/EffectSetting.h"

// @f4 0x140073520  shared/magic/EnchantmentItem.cpp:51
namespace ns_EnchantmentItem_dtor {
struct EnchantmentItem
{
	void** pVtable;
	char pad08[0x60];
	void** pVtable68;
	char pad70[0x8];
	void** pVtable78;
	void** pVtable80;
};
extern void* EnchantmentItem_vftable_TESBoundObject[];
extern void* EnchantmentItem_vftable_TESFullName[];
extern void* EnchantmentItem_vftable_BaseFormComponent[];
extern void* EnchantmentItem_vftable_IKeywordFormBase[];
void MagicItem_RemoveAllEffects(EnchantmentItem* apThis);
void MagicItem_dtor(EnchantmentItem* apThis);

void EnchantmentItem_dtor(EnchantmentItem* apThis)
{
	apThis->pVtable = EnchantmentItem_vftable_TESBoundObject;
	apThis->pVtable68 = EnchantmentItem_vftable_TESFullName;
	apThis->pVtable78 = EnchantmentItem_vftable_BaseFormComponent;
	apThis->pVtable80 = EnchantmentItem_vftable_IKeywordFormBase;
	MagicItem_RemoveAllEffects(apThis);
	MagicItem_dtor(apThis);
}
}   // namespace ns_EnchantmentItem_dtor

// @f4 0x140073570  shared/magic/EnchantmentItem.cpp:57
void MagicItem_InitializeData(void*);

struct S3570 {
    char pad[0xd0];
    int d0;
    int d4;
    int d8;
    int dc;
    int e0;
    int e4;
    int e8;
    char pad2[0xf0 - 0xec];
    uint64_t f0, f8;
};

void EnchantmentItem_InitializeData(S3570* self)
{
    self->d0 = -1;
    self->dc = -1;
    self->e4 = 6;
    self->d8 = 3;
    self->e0 = 5;
    self->d4 = 0;
    self->e8 = 0;
    self->f0 = 0;
    self->f8 = 0;
    MagicItem_InitializeData(self);
}

// @f4 0x1400735d0  shared/magic/EnchantmentItem.cpp:89
namespace ns_EnchantmentItem_ClearData {
class EnchantmentItem;
extern "C" void MagicItem_RemoveAllEffects(void* self);
// src: PC_PDB_2019 0x1400735d0
void EnchantmentItem_ClearData(EnchantmentItem* self) { MagicItem_RemoveAllEffects(self); }
}   // namespace ns_EnchantmentItem_ClearData

// @f4 0x1400735e0  shared/magic/EnchantmentItem.cpp:68
namespace ns_EnchantmentItem_InitItemImpl {
class TESForm{public:virtual ~TESForm();unsigned f8,fc,flags,f14;bool IsDeleted()const{return (flags>>3)&1;}void* GetFile(int);};
class EnchantmentItem:public TESForm{};void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);
class Object:public TESForm{public:char unknown18[0xd8];EnchantmentItem* enchantment;BGSListForm* list;void MagicItem_InitItemImpl();void EnchantmentItem_InitItemImpl();};
void Object::EnchantmentItem_InitItemImpl(){if(IsDeleted())return;MagicItem_InitItemImpl();EnchantmentItem* e=enchantment;unsigned uiID=(unsigned)(size_t)e;if(uiID){TESForm_AddCompileIndex(uiID,GetFile(-1));e=dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(uiID));}enchantment=e;BGSListForm* l=list;uiID=(unsigned)(size_t)l;if(uiID){TESForm_AddCompileIndex(uiID,GetFile(-1));l=dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(uiID));}list=l;}
}   // namespace ns_EnchantmentItem_InitItemImpl

// @f4 0x1400736c0  shared/magic/EnchantmentItem.cpp:130
namespace ns_EnchantmentItem_IsValidEnchantForObject {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x1a - 0x08];
    uint8_t formType;  // 1a
    uint8_t unk1b[0x20 - 0x1b];
};

class TESObject : public TESForm
{
public:
    uint8_t unk20[0x2cf - 0x20];
    uint8_t unk2cf;  // 2cf
};

class MagicItem;

struct MagicItemVtbl
{
    void* unk000[0x338 / 8];
    int (*vf338)(const MagicItem* item);
    void* unk340;
    int (*vf348)(const MagicItem* item);
    void* unk350;
    int (*vf358)(const MagicItem* item);
};

class MagicItem
{
public:
    MagicItemVtbl* vtbl;
};

bool HasUnitMagicItemModes(const MagicItem* item);

// Tests whether the magic item can be used with the given form, by the form's type.
// src: reasoned name unknown; kept as the placeholder.
bool EnchantmentItem_IsValidEnchantForObject(const MagicItem* item, TESForm* apOwner)
{
    TESObject* object = dynamic_cast<TESObject*>(apOwner);
    bool result = false;
    if (object)
    {
        int type = object->formType;
        switch (type)
        {
        case 0x1d:
            result = item->vtbl->vf348(item) == 0 && item->vtbl->vf358(item) == 0;
            break;
        case 0x2b:
            if (object->unk2cf == 8)
                result = item->vtbl->vf338(item) == 0xc;
            else
                result = HasUnitMagicItemModes(item);
            break;
        case 0x2c:
        case 0x2d:
            result = HasUnitMagicItemModes(item);
            break;
        case 0x5a:
            result = true;
            break;
        }
    }
    return result;
}
}   // namespace ns_EnchantmentItem_IsValidEnchantForObject

// @f4 0x140073780  shared/magic/EnchantmentItem.cpp:174
namespace ns_EnchantmentItem_CanAddEffect {
// EffectArchetypes::ArchetypeID // src: PDB 1.10.155
typedef int ArchetypeID;

// EffectSetting::EffectSettingData (minimal, offsets from disassembly) // src: PDB 1.10.155
struct EffectSettingData
{
    unsigned int iFlags;          // offset 0x00
    float fBaseCost;              // offset 0x04
    void* pAssociatedForm;        // offset 0x08
    void* pAssociatedSkill;       // offset 0x10
    void* pResistVariable;        // offset 0x18
    int16_t iNumCounterEffects;   // offset 0x20
    int16_t pad22;                // offset 0x22
    void* pLight;                 // offset 0x28
    float fTaperWeight;           // offset 0x30
    void* pEffectShader;          // offset 0x38
    void* pEnchantEffect;         // offset 0x40
    int iMinimumSkill;            // offset 0x48
    int iSpellmakingArea;         // offset 0x4C
    float fSpellmakingChargeTime; // offset 0x50
    float fTaperCurve;            // offset 0x54
    float fTaperDuration;         // offset 0x58
    float fSecondaryAVWeight;     // offset 0x5C
    ArchetypeID eArchetype;       // offset 0x60
    void* pPrimaryAV;             // offset 0x68
    void* pProjectileBase;        // offset 0x70 -- but disassembly shows [rdx+0x70] = iFlags
};

// EffectSetting (minimal, offsets from disassembly) // src: PDB 1.10.155
// [rdx+0x70] = iFlags, [rdx+0xd0] = eArchetype
// EffectSetting inherits TESForm, TESFullName, BGSMenuDisplayObject, BGSKeywordForm
// then has pFilterValidationFunction (8), pFilterValidationItem (8), then data
struct EffectSetting
{
    char _pad0[0x70];             // base classes + function pointers
    EffectSettingData data;       // starts at 0x70 (iFlags at 0x70, eArchetype at 0xD0)
};

// BSTArray<EffectItem*, BSTArrayHeapAllocator> layout:
// BSTArrayHeapAllocator: void* data (8) + uint32_t capacity (4) + 4 padding = 16 bytes
// BSTArrayBase: uint32_t size (4)
// Total: 20 bytes, but aligned to 8 = 24 bytes
// EnchantmentItem inherits MagicItem which inherits TESBoundObject, TESFullName, BGSKeywordForm
// listOfEffects is the first field of MagicItem after base classes
// [rcx+0xa8] = listOfEffects.size
struct EnchantmentItem
{
    char _pad0[0x98];             // base classes up to listOfEffects start
    BSTArrayHeapAllocator listOfEffects_alloc;  // offset 0x98: data (8) + capacity (4) + pad (4) = 16
    BSTArrayBase listOfEffects_base;            // offset 0xa8: size (4)
};

// Callees from pack.json
int __fastcall EffectArchetypes_GetAssociatedFormType(int a1); // EffectArchetypes::GetAssociatedFormType // src: PDB 1.10.155
bool __fastcall MagicItem_HasEffect_EffectFlag(EnchantmentItem* a1, int a2); // MagicItem::HasEffect // src: PDB 1.10.155

// EnchantmentItem::CanAddEffect // src: PDB 1.10.155
bool __fastcall EnchantmentItem_CanAddEffect(EnchantmentItem* a_this, EffectSetting* apEffect)
{
    if (a_this->listOfEffects_base.size != 0)
    {
        if ((unsigned int)EffectArchetypes_GetAssociatedFormType(apEffect->data.eArchetype) != 0)
        {
            if (((unsigned char)((unsigned int)apEffect->data.iFlags >> 0x12)) & 1)
            {
                return MagicItem_HasEffect_EffectFlag(a_this, ::EffectSetting::USE_ASSOCIATED_WEAPON) == 0;
            }
        }
    }
    return true;
}
}   // namespace ns_EnchantmentItem_CanAddEffect

// @f4 0x1400737f0  shared/magic/EnchantmentItem.cpp:199
namespace ns_EnchantmentItem_EnchantmentItemFilterValidationFunction {
// The flag word at +0x70: the 0x40000 bit is bit 18.
struct EffectSettingData
{
    uint32_t unkBits : 18;   // bits 00-11
    uint32_t flag40000 : 1;  // bit 12
    uint32_t unkRest : 13;   // bits 13-1F
};

// The object the check reads its flags and its id from.
struct EffectSetting
{
    uint64_t unk000; // 000
    uint64_t SourceFiles; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t strFullName; // 028
    uint64_t unk030; // 030
    uint64_t pMenuDispObject; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t pKeywordsA; // 050
    uint64_t unk058; // 058
    uint64_t pFilterValidationFunction; // 060
    uint64_t pFilterValidationItem; // 068
    EffectSettingData data; // 070
    uint32_t data_fBaseCost; // 074
    uint64_t data_pAssociatedForm; // 078
    uint64_t data_pAssociatedSkill; // 080
    uint64_t data_pResistVariable; // 088
    uint64_t unk090; // 090
    uint64_t data_pLight; // 098
    uint64_t unk0A0; // 0A0
    uint64_t data_pEffectShader; // 0A8
    uint64_t data_pEnchantEffect; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint32_t data_eArchetype; // 0D0
};

// The other object: only its dword at 0xA8 matters here.
struct UnkFlagQuery
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint32_t unk0A8; // 0A8
};

int32_t EffectArchetypes_GetAssociatedFormType(uint32_t id);
bool MagicItem_HasEffect_EffectFlag(UnkFlagQuery* target, uint32_t flags);

// Whether the owner's id is live and carries the 0x40000 bit, and the target does
// not itself answer for that flag.
bool EnchantmentItem_EnchantmentItemFilterValidationFunction(EffectSetting* apCheckEffect, UnkFlagQuery* apValidationItem)
{
    bool result = true;
    if (apValidationItem->unk0A8 != 0 && EffectArchetypes_GetAssociatedFormType(apCheckEffect->data_eArchetype) && static_cast<bool>(apCheckEffect->data.flag40000))
        result = !MagicItem_HasEffect_EffectFlag(apValidationItem, ::EffectSetting::USE_ASSOCIATED_WEAPON);
    return result;
}
}   // namespace ns_EnchantmentItem_EnchantmentItemFilterValidationFunction

// @f4 0x140073860  shared/magic/EnchantmentItem.cpp:218
// An object whose dword at 0xD8 is handed to the follow-up call.
struct UnkHeldValueOwner
{
    uint64_t unk000; // 000
    uint64_t unk008; // 008
    uint64_t unk010; // 010
    uint64_t unk018; // 018
    uint64_t unk020; // 020
    uint64_t unk028; // 028
    uint64_t unk030; // 030
    uint64_t unk038; // 038
    uint64_t unk040; // 040
    uint64_t unk048; // 048
    uint64_t unk050; // 050
    uint64_t unk058; // 058
    uint64_t unk060; // 060
    uint64_t unk068; // 068
    uint64_t unk070; // 070
    uint64_t unk078; // 078
    uint64_t unk080; // 080
    uint64_t unk088; // 088
    uint64_t unk090; // 090
    uint64_t unk098; // 098
    uint64_t unk0A0; // 0A0
    uint64_t unk0A8; // 0A8
    uint64_t unk0B0; // 0B0
    uint64_t unk0B8; // 0B8
    uint64_t unk0C0; // 0C0
    uint64_t unk0C8; // 0C8
    uint64_t unk0D0; // 0D0

    uint32_t unkD8; // 0D8
};

void MagicItem_SetCastingType(UnkHeldValueOwner* owner, uint32_t value);

// Stores the value and lets the follow-up call refresh what depends on it.
void EnchantmentItem_SetCastingType(UnkHeldValueOwner* owner, uint32_t value)
{
    owner->unkD8 = value;
    MagicItem_SetCastingType(owner, value);
}

// @f4 0x140073880  shared/magic/EnchantmentItem.cpp:226
namespace ns_EnchantmentItem_SetDelivery {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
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
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual void ReservedSlot103() = 0;
    virtual void ReservedSlot104() = 0;
    virtual void ReservedSlot105() = 0;
    virtual void SetDelivery(int32_t value);
    virtual void ReservedSlot107() = 0;
    virtual bool CanUpdateValue() const = 0;
};
extern void MagicItem_SetDelivery(EnchantmentItem* item, int32_t value);

// src: RTTI for EnchantmentItem, virtual slot 106; updates the stored value when permitted.
void EnchantmentItem::SetDelivery(int32_t aeDelivery)
{
    if (CanUpdateValue()) {
        *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(this) + 0xe0) = aeDelivery;
        MagicItem_SetDelivery(this, aeDelivery);
    }
}
}   // namespace ns_EnchantmentItem_SetDelivery

// @f4 0x1400738c0  shared/magic/EnchantmentItem.cpp:317
extern "C" {
    void* BSTSingletonImplicit_ActorValue_QInstance();
}

void* EnchantmentItem_GetAssociatedSkill()
{
    void* p = BSTSingletonImplicit_ActorValue_QInstance();
    return *(void**)((char*)p + 0xb8);
}

// @f4 0x1400738e0  shared/magic/EnchantmentItem.cpp:237
namespace ns_EnchantmentItem_GetChargeTime {
// MagicItem::Data // src: PDB 1.10.155
struct MagicItemData
{
    int iCostOverride;              // 0x00
    unsigned int iFlags;            // 0x04
};

// EnchantmentItem::Data : MagicItem::Data // src: PDB 1.10.155
struct Data : MagicItemData
{
    int eCastingType;               // 0x08
    int iChargeOverride;            // 0x0C
    int eDelivery;                  // 0x10
    int eSpellType;                 // 0x14
    float fChargeTime;              // 0x18
    void* pBaseEnchantment;         // 0x20
    void* pWornRestrictions;        // 0x28
};

// The effect flags dword; its top byte holds one flag per bit. // src: reasoned
struct EffectSettingFlags
{
    unsigned char ucLow;                  // 0x00
    unsigned char ucMid;                  // 0x01
    unsigned char ucHigh;                 // 0x02
    unsigned char ucNoChargeTime : 1;     // 0x03: bit 0x01000000 of the flags
    unsigned char : 7;
};

// EffectSetting::EffectSettingData // src: PDB 1.10.155
struct EffectSettingData
{
    EffectSettingFlags flags;               // 0x00
    float fBaseCost;                        // 0x04
    void* pAssociatedForm;                  // 0x08
    void* pAssociatedSkill;                 // 0x10
    void* pResistVariable;                  // 0x18
    __int16 iNumCounterEffects;             // 0x20
    char pad22[6];                          // 0x22
    void* pLight;                           // 0x28
    float fTaperWeight;                     // 0x30
    void* pEffectShader;                    // 0x38
    void* pEnchantEffect;                   // 0x40
    int iMinimumSkill;                      // 0x48
    int iSpellmakingArea;                   // 0x4C
    float fSpellmakingChargeTime;           // 0x50
};

// EffectSetting: TESForm and its components, two filter pointers, then the data // src: PDB 1.10.155
struct EffectSetting
{
    char _pad0[0x70];
    EffectSettingData data;                 // 0x70
};


// EffectItem // src: PDB 1.10.155
struct EffectItem
{
    EffectItemData data;                    // 0x00
    char pad0c[4];                          // 0x0C
    EffectSetting* pEffectSetting;          // 0x10
};

// EnchantmentItem : MagicItem : TESBoundObject, TESFullName, BGSKeywordForm // src: RTTI
struct EnchantmentItem
{
    virtual void pad_0() {}   virtual void pad_1() {}   virtual void pad_2() {}   virtual void pad_3() {}
    virtual void pad_4() {}   virtual void pad_5() {}   virtual void pad_6() {}   virtual void pad_7() {}
    virtual void pad_8() {}   virtual void pad_9() {}   virtual void pad_10() {}  virtual void pad_11() {}
    virtual void pad_12() {}  virtual void pad_13() {}  virtual void pad_14() {}  virtual void pad_15() {}
    virtual void pad_16() {}  virtual void pad_17() {}  virtual void pad_18() {}  virtual void pad_19() {}
    virtual void pad_20() {}  virtual void pad_21() {}  virtual void pad_22() {}  virtual void pad_23() {}
    virtual void pad_24() {}  virtual void pad_25() {}  virtual void pad_26() {}  virtual void pad_27() {}
    virtual void pad_28() {}  virtual void pad_29() {}  virtual void pad_30() {}  virtual void pad_31() {}
    virtual void pad_32() {}  virtual void pad_33() {}  virtual void pad_34() {}  virtual void pad_35() {}
    virtual void pad_36() {}  virtual void pad_37() {}  virtual void pad_38() {}  virtual void pad_39() {}
    virtual void pad_40() {}  virtual void pad_41() {}  virtual void pad_42() {}  virtual void pad_43() {}
    virtual void pad_44() {}  virtual void pad_45() {}  virtual void pad_46() {}  virtual void pad_47() {}
    virtual void pad_48() {}  virtual void pad_49() {}  virtual void pad_50() {}  virtual void pad_51() {}
    virtual void pad_52() {}  virtual void pad_53() {}  virtual void pad_54() {}  virtual void pad_55() {}
    virtual void pad_56() {}  virtual void pad_57() {}  virtual void pad_58() {}  virtual void pad_59() {}
    virtual void pad_60() {}  virtual void pad_61() {}  virtual void pad_62() {}  virtual void pad_63() {}
    virtual void pad_64() {}  virtual void pad_65() {}  virtual void pad_66() {}  virtual void pad_67() {}
    virtual void pad_68() {}  virtual void pad_69() {}  virtual void pad_70() {}  virtual void pad_71() {}
    virtual void pad_72() {}  virtual void pad_73() {}  virtual void pad_74() {}  virtual void pad_75() {}
    virtual bool IsAutoCalc() { return false; }
    virtual void pad_77() {}  virtual void pad_78() {}  virtual void pad_79() {}  virtual void pad_80() {}
    virtual void pad_81() {}  virtual void pad_82() {}  virtual void pad_83() {}  virtual void pad_84() {}
    virtual void pad_85() {}  virtual void pad_86() {}  virtual void pad_87() {}  virtual void pad_88() {}
    virtual void pad_89() {}  virtual void pad_90() {}  virtual void pad_91() {}  virtual void pad_92() {}
    virtual void pad_93() {}  virtual void pad_94() {}  virtual void pad_95() {}  virtual void pad_96() {}
    virtual void pad_97() {}  virtual void pad_98() {}  virtual void pad_99() {}  virtual void pad_100() {}
    virtual void pad_101() {} virtual void pad_102() {}
    virtual int GetSpellType() { return 0; }

    char _pad0[0x90];                             // base classes up to listOfEffects
    BSTArrayHeapAllocator listOfEffects_alloc;    // 0x98
    BSTArrayBase listOfEffects_base;              // 0xA8: element count
    char _pad1[0x24];                             // 0xAC
    Data data;                     // 0xD0
};

// EnchantmentItem::GetChargeTime // src: PDB 1.10.155
float __fastcall EnchantmentItem_GetChargeTime(EnchantmentItem* a_this)
{
    const int kStaffEnchantment = 12;

    float fMaxChargeTime = 0.0f;

    if (a_this->GetSpellType() == kStaffEnchantment)
    {
        float fChargeTime = a_this->data.fChargeTime;
        if (a_this->IsAutoCalc())
        {
            for (unsigned int i = 0; i < a_this->listOfEffects_base.size; ++i)
            {
                EffectSetting* pEffectSetting =
                    ((EffectItem**)a_this->listOfEffects_alloc.data)[i]->pEffectSetting;
                if (!pEffectSetting->data.flags.ucNoChargeTime
                    && pEffectSetting->data.fSpellmakingChargeTime > fMaxChargeTime)
                {
                    fMaxChargeTime = pEffectSetting->data.fSpellmakingChargeTime;
                }
            }
            return fMaxChargeTime;
        }
        return fChargeTime;
    }
    return fMaxChargeTime;
}
}   // namespace ns_EnchantmentItem_GetChargeTime

// @f4 0x140073a60  shared/magic/EnchantmentItem.cpp:118
struct Flags_73a60 { char pad[4]; uint8_t flag : 1; uint8_t rest : 7; };
struct S_73a60 { void* vt; char pad[0xd4]; uint32_t f_dc; };
extern "C" void MagicItem_GetCost(void*, uint32_t);
extern "C" float MagicFormulas_GetEnchantmentCharge();
int32_t EnchantmentItem_GetCharge(S_73a60* self)
{
    void** vt = (void**)self->vt;
    void* r = ((void*(*)(void*))vt[0x400/8])(self);
    if (((Flags_73a60*)r)->flag)
        return self->f_dc;
    MagicItem_GetCost(self, 0);
    return (int)MagicFormulas_GetEnchantmentCharge();
}

// @f4 0x140073ab0  shared/magic/EnchantmentItem.cpp:265
namespace ns_EnchantmentItem_ModEnchantments {
class TESBoundObject;

// src: modding community (form header layout and form type)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    enum FormType {
        kEnchantment = 0x18
    };

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class EnchantmentItem;

// src: PC_PDB_2019 (array specialization used for instance enchantments)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator() : entry(nullptr) {}
        explicit iterator(T* element) : entry(element) {}

        T& operator*() const { return *entry; }
        void operator++() { ++entry; }
        bool operator==(iterator right) const { return entry == right.entry; }
        uint32_t IndexFrom(T* first) const { return static_cast<uint32_t>(entry - first); }

    private:
        T* entry;
    };
};


// src: PC_PDB_2019 (class and base); enchantment methods named for their effects
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual void GetKeywordData();
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void GetBlockBashData();
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual BSTArray<EnchantmentItem*>* GetEnchantments();
    virtual void ClearEnchantments();
    virtual void CreateEnchantments();
};

namespace BGSMod {
namespace Property {

// src: PC_PDB_2019 (layout); operation names follow their effects on enchantments
class Mod {
public:
    union DATATYPE {
        TESForm* form;
        uint64_t raw;
    };

    enum Operation {
        kSet,
        kRemove,
        kAdd
    };

    DATATYPE Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    short sStep;
};

} // namespace Property
} // namespace BGSMod

// src: PC_PDB_2019 0x1400078e0
enum MEM_CONTEXT {
    kEnchantmentMemoryContext = 87
};

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    void Restore() const { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x140073ab0
class EnchantmentItem {
public:
    static void ModEnchantments(TBO_InstanceData& arData, const BGSMod::Property::Mod& arMod,
                                const TESBoundObject* apObj, unsigned char acRank);
};

void EnchantmentItem::ModEnchantments(TBO_InstanceData& arData, const BGSMod::Property::Mod& arMod,
                                      const TESBoundObject*, unsigned char)
{
    using BGSMod::Property::Mod;

    TESForm* form = arMod.Data.form;
    if (!form || form->formType != TESForm::kEnchantment)
        return;

    EnchantmentItem* enchantment = reinterpret_cast<EnchantmentItem*>(form);
    const AutoMemContext memoryContext(kEnchantmentMemoryContext);
    BSTArray<EnchantmentItem*>* enchantments = arData.GetEnchantments();
    if (!enchantments) {
        if (arMod.eOp == Mod::kRemove)
            goto restoreMemoryContext;

        arData.CreateEnchantments();
        enchantments = arData.GetEnchantments();
        if (!enchantments)
            goto restoreMemoryContext;
    }

    typedef BSTArray<EnchantmentItem*>::iterator Iterator;

    switch (static_cast<Mod::Operation>(arMod.eOp)) {
    case Mod::kSet:
        if (enchantments->data)
            enchantments->size = 0;
        // Fall through to append the replacement.
    case Mod::kAdd: {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(enchantments);
        const uint32_t index =
            enchantments->AddUninitialized(allocator, enchantments->capacity, sizeof(EnchantmentItem*));
        if (index != UINT32_MAX) {
            EnchantmentItem** entry = static_cast<EnchantmentItem**>(enchantments->data) + index;
            if (entry)
                new (entry) EnchantmentItem*(enchantment);
        }
        break;
    }
    case Mod::kRemove: {
        Iterator entry;
        if (enchantments->size)
            entry = Iterator(static_cast<EnchantmentItem**>(enchantments->data));

        for (;;) {
            Iterator end;
            if (!enchantments->size)
                end = Iterator();
            else
                end = Iterator(static_cast<EnchantmentItem**>(enchantments->data) + enchantments->size);

            if (entry == end)
                break;

            if (*entry == enchantment) {
                const uint32_t index = entry.IndexFrom(static_cast<EnchantmentItem**>(enchantments->data));
                if (enchantments->size == 1) {
                    if (enchantments->data)
                        enchantments->size = 0;
                } else {
                    enchantments->MoveItems(enchantments->data, index, index + 1, enchantments->size - index - 1, sizeof(EnchantmentItem*));
                    --enchantments->size;
                }
                if (!enchantments->size)
                    entry = Iterator();
                else
                    entry = Iterator(static_cast<EnchantmentItem**>(enchantments->data) + index);
            } else {
                ++entry;
            }
        }
        break;
    }
    }

    if (!enchantments->size)
        arData.ClearEnchantments();

restoreMemoryContext:
    memoryContext.Restore();
}
}   // namespace ns_EnchantmentItem_ModEnchantments

// @f4 0x140073ca0  shared/magic/EnchantmentItem.cpp:310
namespace ns_EnchantmentItem_InitFromChunk {
void TESFile_GetChunkDataStructStream_EnchantmentItem_Data(void*, void*);

struct SCA0 { char pad[0xd0]; int v; };

void FUN_140073CA0(SCA0* self, void* apFile)
{
    TESFile_GetChunkDataStructStream_EnchantmentItem_Data(apFile, &self->v);
}
}   // namespace ns_EnchantmentItem_InitFromChunk

// @f4 0x140073cc0  shared/magic/EnchantmentItem.cpp:97
// Private stand-in (Q5 debt): a tagged record with a scattered field block.
struct TaggedRecord {
    char pad0000[0x1A];
    unsigned char tag;           // 0x1A
    char pad001B[0xB5];
    unsigned int fD0;            // 0xD0
    unsigned int fD4;            // 0xD4
    unsigned int fD8;            // 0xD8
    unsigned int fDC;            // 0xDC
    unsigned int fE0;            // 0xE0
    unsigned int fE4;            // 0xE4
    unsigned int fE8;            // 0xE8
    unsigned int pad0EC;
    unsigned long long fF0;      // 0xF0
    unsigned long long fF8;      // 0xF8
};

// Copies the record block when the tags agree; a missing source is tolerated.
void EnchantmentItem_CopyMagicItemData(TaggedRecord* dst, const TaggedRecord* src)
{
    if (src == NULL) {
        return;
    }
    if (src->tag == dst->tag) {
        dst->fD0 = src->fD0;
        dst->fD4 = src->fD4;
        dst->fE4 = src->fE4;
        dst->fD8 = src->fD8;
        dst->fDC = src->fDC;
        dst->fE0 = src->fE0;
        dst->fE8 = src->fE8;
        dst->fF0 = src->fF0;
        dst->fF8 = src->fF8;
    }
}

// @f4 0x140073d50  shared/magic/EnchantmentItem.cpp:324
namespace ns_EnchantmentItem_Data_LoadFrom {
struct Data {
    int cost;
    unsigned iFlags;
    unsigned castType;
    int amount;
    unsigned targetType;
    unsigned enchantType;
    float chargeTime;
    unsigned __int64 baseEnchantment;
    unsigned __int64 wornRestrictions;
};

struct ScrapStreamer {
    const unsigned char* BufferA;
    const unsigned char* end;
    const unsigned char* pLoc;

    template<class T> void Read(T& field) {
        unsigned char* bytes = reinterpret_cast<unsigned char*>(&field);
        for (unsigned i = 0; i < sizeof(T); ++i) {
            bytes[i] = *pLoc;
            ++pLoc;
        }
    }
};

void EnchantmentItem_Data_LoadFrom(Data* data, ScrapStreamer* arStreamer)
{
    int icostOverride = 0;
    unsigned uiflags = 0;
    unsigned baseEnchantment = 0;
    unsigned uiwornRestrictions = 0;
    arStreamer->Read(icostOverride);
    arStreamer->Read(uiflags);
    arStreamer->Read(data->castType);
    arStreamer->Read(data->amount);
    arStreamer->Read(data->targetType);
    arStreamer->Read(data->enchantType);
    arStreamer->Read(data->chargeTime);
    arStreamer->Read(baseEnchantment);
    arStreamer->Read(uiwornRestrictions);
    data->baseEnchantment = baseEnchantment;
    data->wornRestrictions = uiwornRestrictions;
    data->cost = icostOverride;
    data->iFlags = uiflags;
}
}   // namespace ns_EnchantmentItem_Data_LoadFrom

// @f4 0x140073fb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EnchantmentItem_lambda_363ac66c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EnchantmentItem_lambda_363ac66c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EnchantmentItem_lambda_363ac66c_operator_call

// @f4 0x140074030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EnchantmentItem_lambda_4fc2fb53_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EnchantmentItem_lambda_4fc2fb53_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EnchantmentItem_lambda_4fc2fb53_operator_call

// @f4 0x1400740c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnchantmentItem_lambda_dee671a6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool EnchantmentItem_lambda_dee671a6_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EnchantmentItem_lambda_dee671a6_operator_call

// @f4 0x1400740e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnchantmentItem_lambda_dee671a6_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EnchantmentItem_lambda_dee671a6_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EnchantmentItem_lambda_dee671a6_helper_func_cdecl

// @f4 0x140074110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnchantmentItem_lambda_50ad5b6c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EnchantmentItem_lambda_50ad5b6c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EnchantmentItem_lambda_50ad5b6c_operator_call

// @f4 0x140074160  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EnchantmentItem_lambda_50ad5b6c_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1400742e0  shared/fileio/TESFile.h:638
namespace ns_TESFile_GetChunkDataStructStream_EnchantmentItem_Data {
struct Key
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    void* data;         // 0x10
    uint16_t id;        // 0x18
};

Key* BSStreamer_ScrapAllocator_Allocate(Key* self) throw();
void BSStreamer_ScrapAllocator_Free(Key* self) throw();

struct TESFile
{
    char pad00[0x2b0];
    uint16_t id;        // 0x2b0
    uint16_t pad2b2[3];
    uint32_t count;     // 0x2b8

    bool TESFile_GetChunkData_uint(void* ptr, uint32_t count) throw();
    bool TESFile_GetChunkDataStructStream_EnchantmentItem_Data(void* out);
};

void EnchantmentItem_Data_LoadFrom(void* out, Key* key) throw();

bool TESFile::TESFile_GetChunkDataStructStream_EnchantmentItem_Data(void* aStruct)
{
    Key buffer;
    buffer.count = count;
    BSStreamer_ScrapAllocator_Allocate(&buffer);
    buffer.data = buffer.ptr;
    buffer.id = id;
    bool ok = TESFile_GetChunkData_uint(buffer.ptr, buffer.count);
    if (ok)
        EnchantmentItem_Data_LoadFrom(aStruct, &buffer);
    BSStreamer_ScrapAllocator_Free(&buffer);
    return ok;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_EnchantmentItem_Data

// @f4 0x1400743c0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSListForm_DEFINED")
namespace ns_TESForm_InitItemTT_BGSListForm_TESForm_DefaultFormIDResolver_BGSListForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSListForm_DEFINED
#define F4_FORM_REFERENCE_BGSListForm_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSListForm_TESForm_DefaultFormIDResolver_BGSListForm(FormReference<BGSListForm>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSListForm*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSListForm_TESForm_DefaultFormIDResolver_BGSListForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSListForm_DEFINED")

// @f4 0x140074440  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")
namespace ns_TESForm_InitItemTT_EnchantmentItem {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_EnchantmentItem_DEFINED
#define F4_FORM_REFERENCE_EnchantmentItem_DEFINED
class EnchantmentItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_EnchantmentItem(FormReference<EnchantmentItem>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<EnchantmentItem*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_EnchantmentItem
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_EnchantmentItem_DEFINED")

// @f4 0x1400744c0  bscore/bstarrayalg.h:428
namespace ns_RemoveAllEqual_EnchantmentItem {
// addr: 0x1402d7870
// src: public symbol RemoveAllEqual for an array of BGSMaterialSwap pointers, PC_PDB_2019 0x1402d7870


// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct MaterialSwapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct MaterialSwapIterator
{
    BGSMaterialSwap** ptr;
};

struct ArrayEqualFunctor
{
    uint8_t unk00;
};

uint32_t RemoveAllEqual_EnchantmentItem(MaterialSwapArray& arArray, BGSMaterialSwap* const& arValue, const ArrayEqualFunctor& arFunctor)
{
    uint32_t uiOldSize = arArray.size;
    MaterialSwapIterator it;
    it.ptr = 0;
    if (arArray.size)
        it.ptr = (BGSMaterialSwap**)arArray.data;
    while (it.ptr != (arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + arArray.size)) {
        if (*it.ptr == arValue) {
            uint32_t uiIndex = (uint32_t)(it.ptr - (BGSMaterialSwap**)arArray.data);
            if (arArray.size == 1) {
                if (arArray.data)
                    arArray.size = 0;
            } else {
                uint32_t uiCount = arArray.size - uiIndex - 1;
                arArray.MoveItems(arArray.data, uiIndex, uiIndex + 1, uiCount, sizeof(BGSMaterialSwap*));
                --arArray.size;
            }
            it.ptr = arArray.size == 0 ? 0 : (BGSMaterialSwap**)arArray.data + uiIndex;
        } else {
            ++it.ptr;
        }
    }
    return uiOldSize - arArray.size;
}
}   // namespace ns_RemoveAllEqual_EnchantmentItem

// @f4 0x1400745e0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_EnchantmentItem_24_ctor {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; registers the named form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(24, this);
}
}   // namespace ns_ConcreteFormFactory_EnchantmentItem_24_ctor

// @f4 0x140074610  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_ctor {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EnchantmentItem object factory specialization.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EnchantmentItem, 24>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_ctor

// @f4 0x1400746b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_EnchantmentItem_24_dtor {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<EnchantmentItem, 24>; unregisters the form factory.
template <>
ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(24);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_EnchantmentItem_24_dtor

// @f4 0x1400746e0
namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_dtor {
class EnchantmentItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the EnchantmentItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EnchantmentItem, 24, 16, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_dtor

// @f4 0x1400747b0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSListForm_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSListForm; looks up a form and checks the requested type.
BGSListForm* LookupListForm(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSListForm_operator_call

// @f4 0x1400747e0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_EnchantmentItem_operator_call {
class EnchantmentItem : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and EnchantmentItem; looks up a form and checks the requested type.
EnchantmentItem* LookupEnchantmentItem(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<EnchantmentItem*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_EnchantmentItem_operator_call

// @f4 0x140074840
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_EnchantmentItem_24_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EnchantmentItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<EnchantmentItem, 24>* ConcreteFormFactory_EnchantmentItem_24_scalar_deleting_dtor(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_EnchantmentItem_24_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400748b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EnchantmentItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<EnchantmentItem, 24>* ConcreteObjectFormFactory_EnchantmentItem_24_16_2_scalar_deleting_dtor(ConcreteFormFactory<EnchantmentItem, 24>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EnchantmentItem, 24>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140074920
namespace ns_EnchantmentItem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// EnchantmentItem (src: RTTI)
struct EnchantmentItem {
    const void* const* vtable;
    char unknown08[0x60];
    const void* const* vtableTESFullName;
    char unknown70[0x08];
    const void* const* vtableBGSKeywordForm;
    const void* const* vtableIKeywordFormBase;
};

// src: RTTI vtable ??_7EnchantmentItem@@6B@
extern const void* const EnchantmentItem_vftable_TESBoundObject[];
// src: RTTI vtable ??_7EnchantmentItem@@6BTESFullName@@@
extern const void* const EnchantmentItem_vftable_TESFullName[];
// src: RTTI vtable ??_7EnchantmentItem@@6BBGSKeywordForm@@@
extern const void* const EnchantmentItem_vftable_BaseFormComponent[];
// src: RTTI vtable ??_7EnchantmentItem@@6BIKeywordFormBase@@@
extern const void* const EnchantmentItem_vftable_IKeywordFormBase[];
void MagicItem_RemoveAllEffects(void* object);
void MagicItem_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the EnchantmentItem vtable)
EnchantmentItem* EnchantmentItem_ScalarDeletingDestructor(EnchantmentItem* object, uint32_t flags)
{
    object->vtable = EnchantmentItem_vftable_TESBoundObject;
    object->vtableTESFullName = EnchantmentItem_vftable_TESFullName;
    object->vtableBGSKeywordForm = EnchantmentItem_vftable_BaseFormComponent;
    object->vtableIKeywordFormBase = EnchantmentItem_vftable_IKeywordFormBase;
    MagicItem_RemoveAllEffects(object);
    MagicItem_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_EnchantmentItem_scalar_deleting_dtor

// @f4 0x1400749b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Add {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Add(EnchantmentItem* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t EnchantmentItemPtrArray::BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Add(EnchantmentItem* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(EnchantmentItem*));
    if (index != (uint32_t)-1) {
        new (&static_cast<EnchantmentItem**>(data)[index]) EnchantmentItem*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Add

// @f4 0x140074a10  bscore/BSTArray.inl:731
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_AddUninitialized {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EnchantmentItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(EnchantmentItem*));
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140074a50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Clear {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EnchantmentItemPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Clear

// @f4 0x140074a80  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_EnchantmentItem_24_Create {
class MemoryManager;
class EnchantmentItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EnchantmentItem* EnchantmentItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)> {
public:
    virtual EnchantmentItem* Create();
};

// src: RTTI identifies the form factory specialization.
EnchantmentItem* ConcreteFormFactory<EnchantmentItem, static_cast<ENUM_FORM_ID>(24)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x100;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return EnchantmentItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_EnchantmentItem_24_Create

// @f4 0x140074ae0  shared/magic/EnchantmentItem.h:106
namespace ns_EnchantmentItem_GetCastingType {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t GetCastingType() const;
    uint32_t GetDelivery() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reads the corresponding stored parameter.
uint32_t EnchantmentItem::GetCastingType() const
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xd8);
}
}   // namespace ns_EnchantmentItem_GetCastingType

// @f4 0x140074af0  shared/magic/EnchantmentItem.h:159
namespace ns_EnchantmentItem_GetChunkID {
class EnchantmentItem;

unsigned int EnchantmentItem_GetChunkID(const EnchantmentItem*)
{
    return ENIT_ID;
}
}   // namespace ns_EnchantmentItem_GetChunkID

// @f4 0x140074b00  shared/magic/EnchantmentItem.h:163
namespace ns_EnchantmentItem_GetData {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    void* GetEmbeddedData();
};

// src: RTTI for EnchantmentItem; reasoned accessor name for its embedded data.
void* EnchantmentItem::GetEmbeddedData()
{
    return reinterpret_cast<uint8_t*>(this) + 0xd0;
}
}   // namespace ns_EnchantmentItem_GetData

// @f4 0x140074b10  shared/magic/EnchantmentItem.h:164
namespace ns_EnchantmentItem_GetData_2 {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t GetCastingType() const;
    uint32_t GetDelivery() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reasoned const accessor for its embedded data.
const void* EnchantmentItem::GetEmbeddedData() const
{
    return reinterpret_cast<const uint8_t*>(this) + 0xd0;
}
}   // namespace ns_EnchantmentItem_GetData_2

// @f4 0x140074b20  shared/magic/EnchantmentItem.h:168
namespace ns_EnchantmentItem_GetDataSize {
class EnchantmentItem;

unsigned int EnchantmentItem_GetDataSize(const EnchantmentItem*)
{
    return 0x30u;
}
}   // namespace ns_EnchantmentItem_GetDataSize

// @f4 0x140074b30  shared/magic/EnchantmentItem.h:115
namespace ns_EnchantmentItem_GetDelivery {
class EnchantmentItem {
public:
    virtual ~EnchantmentItem();
    uint32_t GetCastingType() const;
    uint32_t GetDelivery() const;
    const void* GetEmbeddedData() const;
};

// src: RTTI for EnchantmentItem; reads the corresponding stored parameter.
uint32_t EnchantmentItem::GetDelivery() const
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xe0);
}
}   // namespace ns_EnchantmentItem_GetDelivery

// @f4 0x140074b40  shared/tesforms/objects/BGSMod_Property.h:239
struct LeadingPointer
{
    void* pointer;    // 0x00
};

// Returns the pointer held in the object's first field.
void* BGSMod_Property_Mod_GetForm(LeadingPointer* object)
{
    return object->pointer;
}

// @f4 0x140074b50  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_EnchantmentItem_24_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEnchantmentItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x18);
}
}   // namespace ns_ConcreteFormFactory_EnchantmentItem_24_GetFormID

// @f4 0x140074b60  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_EnchantmentItem_24_GetFormName {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *GetFormName();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::GetFormName()
{
    return form;
}
}   // namespace ns_ConcreteFormFactory_EnchantmentItem_24_GetFormName

// @f4 0x140074b70  bscore/BSTArray.inl:865
struct PointerIterator {
    void** position;
};

// src: reasoned name; counts pointer elements between two iterators.
int64_t DistanceBetweenPointerIterators(const PointerIterator* first, const PointerIterator* last)
{
    return last->position - first->position;
}

// @f4 0x140074b80  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEnchantmentItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_GetObjectCategory

// @f4 0x140074b90  shared/formcomponents/TESForm.h:233
struct HolderE
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_EnchantmentItem_24_16_2_GetObjectName(HolderE* self)
{
    return self->unk08;
}

// @f4 0x140074ba0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EnchantmentItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEnchantmentItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x10);
}
}   // namespace ns_ConcreteObjectFormFactory_EnchantmentItem_24_16_2_GetObjectType

// @f4 0x140074bb0  shared/magic/EnchantmentItem.h:102
namespace ns_EnchantmentItem_GetSpellType {
class EnchantmentItem
{
public:
    enum class SpellType : int32_t;
    SpellType GetSpellType() const;

private:
    struct Data
    {
        int32_t costOverride;
        uint32_t flags;
        int32_t castingType;
        int32_t chargeOverride;
        int32_t delivery;
        SpellType spellType;
    };
};

EnchantmentItem::SpellType EnchantmentItem::GetSpellType() const
{
    const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
    const Data* data = reinterpret_cast<const Data*>(record + 0xD0);
    return data->spellType;
}
}   // namespace ns_EnchantmentItem_GetSpellType

// @f4 0x140074bc0  shared/magic/EnchantmentItem.h:202
struct C {
    int f0;
    int f4;
    int f8;
    int fc;
    int f10;
    int f14;
    int f18;
    __int64 f20;
    __int64 f28;
};

void EnchantmentItem_Data_Initialize(C* self) {
    self->f0 = -1;
    self->fc = -1;
    self->f14 = 6;
    self->f8 = 3;
    self->f10 = 5;
    self->f4 = 0;
    self->f18 = 0;
    self->f20 = 0;
    self->f28 = 0;
}

// @f4 0x140074c00  shared/magic/EffectSetting.h:666
namespace ns_EffectSetting_IsAssociatedFormUsed {
class EffectSetting;
extern uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t archetype);

// src: reasoned name; tests whether the effect archetype has a classified category.
bool HasArchetypeCategory(const EffectSetting* setting)
{
    uint32_t archetype = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xd0);
    return EffectArchetypes_GetAssociatedFormType(archetype) != 0;
}
}   // namespace ns_EffectSetting_IsAssociatedFormUsed

// @f4 0x140074c30  shared/magic/MagicItem.h:325
// Always false (a trivial override).
bool MagicItem_IsMedicine()
{
    return false;
}

// @f4 0x140074c40  shared/magic/MagicItem.h:315
namespace ns_MagicItem_IsPoison {
// MagicItem_IsPoison: 24 bytes.
// Read it with `python3 f4check.py --disasm 0x140074c40` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// The object is an EnchantmentItem (src: RTTI); only its vtable pointer is modelled,
// the shared headers do not define the class yet.
struct EnchantmentItem;

struct EnchantmentItemVTable
{
    int (*entries[104])(EnchantmentItem*);
};

struct EnchantmentItem
{
    EnchantmentItemVTable* vtable;
};

bool MagicItem_IsPoison(EnchantmentItem* item)
{
    return item->vtable->entries[103](item) == 5;
}
}   // namespace ns_MagicItem_IsPoison

// @f4 0x140074c60  shared/magic/EnchantmentItem.h:74
namespace ns_EnchantmentItem_IsValidEnchantmentForWeapon {
class MagicItem {
public:
    virtual ~MagicItem();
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
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual uint32_t GetSpellType() const = 0;
    virtual void ReservedSlot104() = 0;
    virtual uint32_t GetPrimaryMode() const = 0;
    virtual void ReservedSlot106() = 0;
    virtual uint32_t GetSecondaryMode() const = 0;
};

// src: reasoned name; requires both virtual mode queries to have the requested value.
bool HasUnitMagicItemModes(const MagicItem* item)
{
    if (item->GetPrimaryMode() == 1 && item->GetSecondaryMode() == 1)
        return true;
    return false;
}
}   // namespace ns_EnchantmentItem_IsValidEnchantmentForWeapon

// @f4 0x140074ca0  shared/magic/EnchantmentItem.h:76
namespace ns_EnchantmentItem_IsValidEnchantmentForWorn {
class MagicItem {
public:
    virtual ~MagicItem();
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
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual void ReservedSlot32() = 0;
    virtual void ReservedSlot33() = 0;
    virtual void ReservedSlot34() = 0;
    virtual void ReservedSlot35() = 0;
    virtual void ReservedSlot36() = 0;
    virtual void ReservedSlot37() = 0;
    virtual void ReservedSlot38() = 0;
    virtual void ReservedSlot39() = 0;
    virtual void ReservedSlot40() = 0;
    virtual void ReservedSlot41() = 0;
    virtual void ReservedSlot42() = 0;
    virtual void ReservedSlot43() = 0;
    virtual void ReservedSlot44() = 0;
    virtual void ReservedSlot45() = 0;
    virtual void ReservedSlot46() = 0;
    virtual void ReservedSlot47() = 0;
    virtual void ReservedSlot48() = 0;
    virtual void ReservedSlot49() = 0;
    virtual void ReservedSlot50() = 0;
    virtual void ReservedSlot51() = 0;
    virtual void ReservedSlot52() = 0;
    virtual void ReservedSlot53() = 0;
    virtual void ReservedSlot54() = 0;
    virtual void ReservedSlot55() = 0;
    virtual void ReservedSlot56() = 0;
    virtual void ReservedSlot57() = 0;
    virtual void ReservedSlot58() = 0;
    virtual void ReservedSlot59() = 0;
    virtual void ReservedSlot60() = 0;
    virtual void ReservedSlot61() = 0;
    virtual void ReservedSlot62() = 0;
    virtual void ReservedSlot63() = 0;
    virtual void ReservedSlot64() = 0;
    virtual void ReservedSlot65() = 0;
    virtual void ReservedSlot66() = 0;
    virtual void ReservedSlot67() = 0;
    virtual void ReservedSlot68() = 0;
    virtual void ReservedSlot69() = 0;
    virtual void ReservedSlot70() = 0;
    virtual void ReservedSlot71() = 0;
    virtual void ReservedSlot72() = 0;
    virtual void ReservedSlot73() = 0;
    virtual void ReservedSlot74() = 0;
    virtual void ReservedSlot75() = 0;
    virtual void ReservedSlot76() = 0;
    virtual void ReservedSlot77() = 0;
    virtual void ReservedSlot78() = 0;
    virtual void ReservedSlot79() = 0;
    virtual void ReservedSlot80() = 0;
    virtual void ReservedSlot81() = 0;
    virtual void ReservedSlot82() = 0;
    virtual void ReservedSlot83() = 0;
    virtual void ReservedSlot84() = 0;
    virtual void ReservedSlot85() = 0;
    virtual void ReservedSlot86() = 0;
    virtual void ReservedSlot87() = 0;
    virtual void ReservedSlot88() = 0;
    virtual void ReservedSlot89() = 0;
    virtual void ReservedSlot90() = 0;
    virtual void ReservedSlot91() = 0;
    virtual void ReservedSlot92() = 0;
    virtual void ReservedSlot93() = 0;
    virtual void ReservedSlot94() = 0;
    virtual void ReservedSlot95() = 0;
    virtual void ReservedSlot96() = 0;
    virtual void ReservedSlot97() = 0;
    virtual void ReservedSlot98() = 0;
    virtual void ReservedSlot99() = 0;
    virtual void ReservedSlot100() = 0;
    virtual void ReservedSlot101() = 0;
    virtual void ReservedSlot102() = 0;
    virtual uint32_t GetSpellType() const = 0;
    virtual void ReservedSlot104() = 0;
    virtual uint32_t GetPrimaryMode() const = 0;
    virtual void ReservedSlot106() = 0;
    virtual uint32_t GetSecondaryMode() const = 0;
};

// src: reasoned name; requires both virtual mode queries to have the requested value.
bool HasZeroMagicItemModes(const MagicItem* item)
{
    if (item->GetPrimaryMode() == 0 && item->GetSecondaryMode() == 0)
        return true;
    return false;
}
}   // namespace ns_EnchantmentItem_IsValidEnchantmentForWorn

// @f4 0x140074ce0  shared/magic/MagicItem.h:452
// Does nothing (an empty override or callback).
void MagicItem_LoadMagicItemChunk()
{
}

// @f4 0x140074cf0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_MoveItems {
struct EnchantmentItem;  // EnchantmentItem

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EnchantmentItemPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(EnchantmentItem*));
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_MoveItems

// @f4 0x140074d90  shared/ai/ActorValue.h:214
namespace ns_ActorValue_QENCHANTING {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QENCHANTING() { void* p = BSTSingletonImplicit_ActorValue_QInstance(); return *(void**)((char*)p + 0xb8); }
}   // namespace ns_ActorValue_QENCHANTING

// @f4 0x140074e10  bscore/BSTArray.inl:1040
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x140074e70  bscore/BSTArray.inl:1076
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator Erase(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::Erase(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1429a4180  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem

// @f4 0x1429a4190  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnchantmentItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnchantmentItem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnchantmentItem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnchantmentItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnchantmentItem

// @f4 0x1429a41a0  shared/magic/EnchantmentItem.cpp:37
namespace ns_init_sEnchantmentFactory {
extern void* sEnchantmentFactory;
extern void* ConcreteObjectFormFactory_EnchantmentItem_24_16_2_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEnchantmentFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEnchantmentFactory()
{
	IFormFactory_RegisterFormFactory(0x18, &sEnchantmentFactory);
	sEnchantmentFactory = ConcreteObjectFormFactory_EnchantmentItem_24_16_2_vftable;
	atexit_atonexit(atexit_sEnchantmentFactory);
}
}   // namespace ns_init_sEnchantmentFactory

// @f4 0x142b53110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnchantmentItem

// @f4 0x142b53120
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnchantmentItem()
{
}
