// Functions of shared/misc/PowerArmor_Shared in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/ManagedObject.h"
#include "shared/TESObjectWEAP.h"
#include "types/TESRace.h"
#include "types/TESCombatStyle.h"
#include "types/BGSSoundCategorySnapshot.h"
#include "types/BGSPerk.h"

// @f4 0x1401e2830  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmor_Shared_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool PowerArmor_Shared_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_PowerArmor_Shared_lambda_3917b636_operator_call

// @f4 0x1401e2880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_Shared_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmor_Shared_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PowerArmor_Shared_lambda_4b841932_operator_call

// @f4 0x1401e28f0  bsmain/Setting.h:704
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

int PowerArmor_Shared_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x1401e2950  bsmain/Setting.h:728
// PowerArmor_Shared_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t PowerArmor_Shared_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::PowerArmor_Shared_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1401e2990  shared/misc/PowerArmor_Shared.cpp:78
extern char* PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC_pForm;

char* PowerArmor_GetLinkedFurnitureKeyword()
{
	char* pObject = PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e29b0  shared/misc/PowerArmor_Shared.cpp:84
extern char* PowerArmor_BatteryKeywordDO_SC_pForm;

char* PowerArmor_GetBatteryKeyword()
{
	char* pObject = PowerArmor_BatteryKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e29d0  shared/misc/PowerArmor_Shared.cpp:90
extern char* PowerArmor_FurnitureKeywordDO_SC_pForm;

char* PowerArmor_GetFurnitureKeyword()
{
	char* pObject = PowerArmor_FurnitureKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e29f0  shared/misc/PowerArmor_Shared.cpp:96
extern char* PowerArmor_PipboyLightOverrideKeywordDO_SC_pForm;

char* PowerArmor_GetPipboyLightOverrideKeyword()
{
	char* pObject = PowerArmor_PipboyLightOverrideKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e2a10  shared/misc/PowerArmor_Shared.cpp:102
extern char* PowerArmor_ArmorKeywordDO_SC_pForm;

char* PowerArmor_GetArmorKeyword()
{
	char* pObject = PowerArmor_ArmorKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e2a30  shared/misc/PowerArmor_Shared.cpp:108
extern char* PowerArmor_FrameKeywordDO_SC_pForm;

char* PowerArmor_GetFrameKeyword()
{
	char* pObject = PowerArmor_FrameKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e2a50  shared/misc/PowerArmor_Shared.cpp:114
extern char* PowerArmor_PreventCoreStealingKeywordDO_SC_pForm;

char* PowerArmor_GetPreventCoreStealingKeyword()
{
	char* pObject = PowerArmor_PreventCoreStealingKeywordDO_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e2a70  shared/misc/PowerArmor_Shared.cpp:120
extern char* PowerArmor_PreventArmorDamage_SC_pForm;

char* PowerArmor_GetPreventArmorDamageKeyword()
{
	char* pObject = PowerArmor_PreventArmorDamage_SC_pForm;
	if (pObject && pObject[0x1a] == 4)
		return pObject;
	return 0;
}

// @f4 0x1401e2a90  shared/misc/PowerArmor_Shared.cpp:126
struct Object {
    uint8_t unk00[0x1a];
    uint8_t type;
};

extern Object* PowerArmor_PreventExitTriggerKeywordDO_SC_pForm;

// Returns the global object when it is of type 4, otherwise nothing.
Object* PowerArmor_GetPreventExitTriggerKeyword()
{
    Object* object = PowerArmor_PreventExitTriggerKeywordDO_SC_pForm;
    if (object && object->type == 4)
        return object;
    return nullptr;
}

// @f4 0x1401e2ab0  shared/misc/PowerArmor_Shared.cpp:132
extern char* PowerArmor_CoreEjectCountdownStartSoundDO_SC_pForm;

char* PowerArmor_GetCoreEjectCountdownStartSound()
{
	char* pForm = PowerArmor_CoreEjectCountdownStartSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2ad0  shared/misc/PowerArmor_Shared.cpp:138
extern char* PowerArmor_CoreEjectCountdownSoundDO_SC_pForm;

char* PowerArmor_GetCoreEjectCountdownSound()
{
	char* pForm = PowerArmor_CoreEjectCountdownSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2af0  shared/misc/PowerArmor_Shared.cpp:144
extern char* PowerArmor_CoreEjectSoundDO_SC_pForm;

char* PowerArmor_GetCoreEjectSound()
{
	char* pForm = PowerArmor_CoreEjectSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2b10  shared/misc/PowerArmor_Shared.cpp:150
extern char* PowerArmor_PowerDownSoundDO_SC_pForm;

char* PowerArmor_GetPowerDownSoundSound()
{
	char* pForm = PowerArmor_PowerDownSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2b30  shared/misc/PowerArmor_Shared.cpp:156
extern char* PowerArmor_BatteryCritcalSoundDO_SC_pForm;

char* PowerArmor_GetBatteryCriticalSound()
{
	char* pForm = PowerArmor_BatteryCritcalSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2b50  shared/misc/PowerArmor_Shared.cpp:162
extern char* PowerArmor_BatteryRechargeSoundDO_SC_pForm;

char* PowerArmor_GetBatteryRechargeSound()
{
	char* pForm = PowerArmor_BatteryRechargeSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2b70  shared/misc/PowerArmor_Shared.cpp:168
extern char* PowerArmor_BatteryDrainSoundDO_SC_pForm;

char* PowerArmor_GetBatteryDrainSound()
{
	char* pForm = PowerArmor_BatteryDrainSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2b90  shared/misc/PowerArmor_Shared.cpp:174
extern char* PowerArmor_BatteryMaximumSoundDO_SC_pForm;

char* PowerArmor_GetBatteryMaximumSound()
{
	char* pForm = PowerArmor_BatteryMaximumSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2bb0  shared/misc/PowerArmor_Shared.cpp:180
extern char* PowerArmor_BatteryDepletedSoundDO_SC_pForm;

char* PowerArmor_GetBatteryDepletedSound()
{
	char* pForm = PowerArmor_BatteryDepletedSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2bd0  shared/misc/PowerArmor_Shared.cpp:186
extern char* PowerArmor_InteriorHumSoundDO_SC_pForm;

char* PowerArmor_GetInteriorHumSound()
{
	char* pForm = PowerArmor_InteriorHumSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2bf0  shared/misc/PowerArmor_Shared.cpp:192
extern char* PowerArmor_BatteryAutoLoadSoundDO_SC_pForm;

char* PowerArmor_GetBatteryAutoLoadSound()
{
	char* pForm = PowerArmor_BatteryAutoLoadSoundDO_SC_pForm;
	if (pForm && static_cast<unsigned char>(pForm[0x1a]) == 0x84)
		return pForm;
	return 0;
}

// @f4 0x1401e2c10  shared/misc/PowerArmor_Shared.cpp:198
namespace ns_PowerArmor_GetPowerArmorRace {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 17)

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_PowerArmorRaceDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESRace, else null.  src: modding community (Buffout 4 PDB)
TESRace* GetPowerArmorRace()
{
    TESForm* form = PowerArmor_PowerArmorRaceDO_SC_pForm;
    if (form && form->formType == 17) {
        return reinterpret_cast<TESRace*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetPowerArmorRace

// @f4 0x1401e2c30  shared/misc/PowerArmor_Shared.cpp:204
namespace ns_PowerArmor_GetPipboyLightOverride {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 34)
class TESObjectLIGH;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_PipboyLightOverrideDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESObjectLIGH, else null.  src: modding community (Buffout 4 PDB)
TESObjectLIGH* GetPipboyLightOverride()
{
    TESForm* form = PowerArmor_PipboyLightOverrideDO_SC_pForm;
    if (form && form->formType == 34) {
        return reinterpret_cast<TESObjectLIGH*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetPipboyLightOverride

// @f4 0x1401e2c50  shared/misc/PowerArmor_Shared.cpp:210
namespace ns_PowerArmor_GetDefaultFrame {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 29)
class TESObjectARMO;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_DefaultFrameDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESObjectARMO, else null.  src: modding community (Buffout 4 PDB)
TESObjectARMO* GetDefaultFrame()
{
    TESForm* form = PowerArmor_DefaultFrameDO_SC_pForm;
    if (form && form->formType == 29) {
        return reinterpret_cast<TESObjectARMO*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetDefaultFrame

// @f4 0x1401e2c70  shared/misc/PowerArmor_Shared.cpp:216
namespace ns_PowerArmor_GetDefaultFrameFurniture {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 42)
class TESFurniture;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_DefaultFrameFurnitureDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESFurniture, else null.  src: modding community (Buffout 4 PDB)
TESFurniture* GetDefaultFrameFurniture()
{
    TESForm* form = PowerArmor_DefaultFrameFurnitureDO_SC_pForm;
    if (form && form->formType == 42) {
        return reinterpret_cast<TESFurniture*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetDefaultFrameFurniture

// @f4 0x1401e2c90  shared/misc/PowerArmor_Shared.cpp:222
namespace ns_PowerArmor_GetBatteryDamageRateValue {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 98)
class ActorValueInfo;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_BatteryDamageRateValueDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a ActorValueInfo, else null.  src: modding community (Buffout 4 PDB)
ActorValueInfo* GetBatteryDamageRateValue()
{
    TESForm* form = PowerArmor_BatteryDamageRateValueDO_SC_pForm;
    if (form && form->formType == 98) {
        return reinterpret_cast<ActorValueInfo*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetBatteryDamageRateValue

// @f4 0x1401e2cb0  shared/misc/PowerArmor_Shared.cpp:228
namespace ns_PowerArmor_GetCombatStyle {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 83)

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_CombatStyleDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESCombatStyle, else null.  src: modding community (Buffout 4 PDB)
TESCombatStyle* GetCombatStyle()
{
    TESForm* form = PowerArmor_CombatStyleDO_SC_pForm;
    if (form && form->formType == 83) {
        return reinterpret_cast<TESCombatStyle*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetCombatStyle

// @f4 0x1401e2cd0  shared/misc/PowerArmor_Shared.cpp:234
namespace ns_PowerArmor_GetDefaultBatteryObject {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 44)
class TESAmmo;

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_DefaultBatteryObject_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESAmmo, else null.  src: modding community (Buffout 4 PDB)
TESAmmo* GetDefaultBatteryObject()
{
    TESForm* form = PowerArmor_DefaultBatteryObject_SC_pForm;
    if (form && form->formType == 44) {
        return reinterpret_cast<TESAmmo*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetDefaultBatteryObject

// @f4 0x1401e2cf0  shared/misc/PowerArmor_Shared.cpp:240
namespace ns_PowerArmor_GetInteriorSoundCategorySnapshot {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 152)

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_InteriorSoundCategorySnapshot_pForm;

namespace PowerArmor {

// The default object's form when it is a BGSSoundCategorySnapshot, else null.  src: modding community (Buffout 4 PDB)
BGSSoundCategorySnapshot* GetInteriorSoundCategorySnapshot()
{
    TESForm* form = PowerArmor_InteriorSoundCategorySnapshot_pForm;
    if (form && form->formType == 152) {
        return reinterpret_cast<BGSSoundCategorySnapshot*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetInteriorSoundCategorySnapshot

// @f4 0x1401e2d10  shared/misc/PowerArmor_Shared.cpp:246
namespace ns_PowerArmor_GetFusionCoreLaunchPerk {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 95)

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_FusionCoreLaunchPerkDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a BGSPerk, else null.  src: modding community (Buffout 4 PDB)
BGSPerk* GetFusionCoreLaunchPerk()
{
    TESForm* form = PowerArmor_FusionCoreLaunchPerkDO_SC_pForm;
    if (form && form->formType == 95) {
        return reinterpret_cast<BGSPerk*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetFusionCoreLaunchPerk

// @f4 0x1401e2d30  shared/misc/PowerArmor_Shared.cpp:252
namespace ns_PowerArmor_GetFusionCoreLaunchWeapon {
// src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1A];
    uint8_t formType;
};

// src: RTTI (class key) (form type 43)

// The default object's form.  src: reasoned (a default object's form pointer)
extern TESForm* PowerArmor_FusionCoreLaunchWeaponDO_SC_pForm;

namespace PowerArmor {

// The default object's form when it is a TESObjectWEAP, else null.  src: modding community (Buffout 4 PDB)
TESObjectWEAP* GetFusionCoreLaunchWeapon()
{
    TESForm* form = PowerArmor_FusionCoreLaunchWeaponDO_SC_pForm;
    if (form && form->formType == 43) {
        return reinterpret_cast<TESObjectWEAP*>(form);
    }
    return 0;
}
}
}   // namespace ns_PowerArmor_GetFusionCoreLaunchWeapon

// @f4 0x1401e2d50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* PowerArmor_Shared_lambda_892eecda_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1401e2d60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmor_Shared_lambda_892eecda_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool PowerArmor_Shared_lambda_892eecda_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_PowerArmor_Shared_lambda_892eecda_operator_call

// @f4 0x1401e2de0  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool PowerArmor_Shared_lambda_3d655005_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1401e2e70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_Shared_lambda_3c715dfc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmor_Shared_lambda_3c715dfc_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PowerArmor_Shared_lambda_3c715dfc_operator_call

// @f4 0x1401e2ec0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_Shared_lambda_3c715dfc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmor_Shared_lambda_3c715dfc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PowerArmor_Shared_lambda_3c715dfc_helper_func_cdecl

// @f4 0x1401e2f40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_Shared_lambda_a6a07223_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool PowerArmor_Shared_lambda_a6a07223_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmor_Shared_lambda_a6a07223_operator_call

// @f4 0x1401e2f60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmor_Shared_lambda_a6a07223_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PowerArmor_Shared_lambda_a6a07223_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmor_Shared_lambda_a6a07223_helper_func_cdecl

// @f4 0x1429b2ee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared

// @f4 0x1429b2ef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared

// @f4 0x1429b2f00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared

// @f4 0x1429b2f10  shared/misc/PowerArmor_Shared.cpp:34
extern unsigned char PowerArmor_ArmorKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_ArmorKeywordDO_SC();

void init_PowerArmor_ArmorKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_ArmorKeywordDO_SC, "PowerArmorArmorKeyword_DO", 4, "Keyword found on armor made to be worn over the power armor frame");
    atexit_atonexit(atexit_PowerArmor_ArmorKeywordDO_SC);
}

// @f4 0x1429b2f50  shared/misc/PowerArmor_Shared.cpp:50
namespace ns_init_PowerArmor_BatteryAutoLoadSoundDO_SC {
extern unsigned char PowerArmor_BatteryAutoLoadSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryAutoLoadSoundDO_SC();

void init_PowerArmor_BatteryAutoLoadSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryAutoLoadSoundDO_SC, "PowerArmorBatteryAutoLoadSound_DO", 0x84, "Sound that plays when a fusion core is automatically inserted after one is completely drained while the user is in power armor");
    atexit_atonexit(atexit_PowerArmor_BatteryAutoLoadSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryAutoLoadSoundDO_SC

// @f4 0x1429b2f90  shared/misc/PowerArmor_Shared.cpp:44
namespace ns_init_PowerArmor_BatteryCritcalSoundDO_SC {
extern unsigned char PowerArmor_BatteryCritcalSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryCritcalSoundDO_SC();

void init_PowerArmor_BatteryCritcalSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryCritcalSoundDO_SC, "PowerArmorBatteryCriticalSound_DO", 0x84, "Sound played when the battery health becomes critically low");
    atexit_atonexit(atexit_PowerArmor_BatteryCritcalSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryCritcalSoundDO_SC

// @f4 0x1429b2fd0  shared/misc/PowerArmor_Shared.cpp:58
namespace ns_init_PowerArmor_BatteryDamageRateValueDO_SC {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void BGSDefaultObject_ctor(void* object, const char* name, uint8_t count, void* data);
int atexit_atonexit(void* destructor);

extern unsigned char PowerArmor_BatteryDamageRateValueDO_SC[];
extern unsigned char str_Rate_at_which_the_power_armor_battery_ta[];
extern unsigned char atexit_PowerArmor_BatteryDamageRateValueDO_SC[];

void init_PowerArmor_BatteryDamageRateValueDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDamageRateValueDO_SC, "PowerArmorBatteryDamageRateValue_DO", 0x62, str_Rate_at_which_the_power_armor_battery_ta);
    atexit_atonexit(atexit_PowerArmor_BatteryDamageRateValueDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryDamageRateValueDO_SC

// @f4 0x1429b3010  shared/misc/PowerArmor_Shared.cpp:48
namespace ns_init_PowerArmor_BatteryDepletedSoundDO_SC {
extern unsigned char PowerArmor_BatteryDepletedSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryDepletedSoundDO_SC();

void init_PowerArmor_BatteryDepletedSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDepletedSoundDO_SC, "PowerArmorBatteryLevelDepleted_DO", 0x84, "Sound played when the battery charge is completely depleted");
    atexit_atonexit(atexit_PowerArmor_BatteryDepletedSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryDepletedSoundDO_SC

// @f4 0x1429b3050  shared/misc/PowerArmor_Shared.cpp:46
namespace ns_init_PowerArmor_BatteryDrainSoundDO_SC {
extern unsigned char PowerArmor_BatteryDrainSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryDrainSoundDO_SC();

void init_PowerArmor_BatteryDrainSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryDrainSoundDO_SC, "PowerArmorBatteryDrainSound_DO", 0x84, "Sound played when the battery charge begins to drain");
    atexit_atonexit(atexit_PowerArmor_BatteryDrainSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryDrainSoundDO_SC

// @f4 0x1429b3090  shared/misc/PowerArmor_Shared.cpp:31
namespace ns_init_PowerArmor_BatteryKeywordDO_SC {
extern unsigned char PowerArmor_BatteryKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryKeywordDO_SC();

void init_PowerArmor_BatteryKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryKeywordDO_SC, "PowerArmorBatteryKeyword_DO", 4, "Keyword used to identify power armor battery misc objects");
    atexit_atonexit(atexit_PowerArmor_BatteryKeywordDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryKeywordDO_SC

// @f4 0x1429b30d0  shared/misc/PowerArmor_Shared.cpp:47
namespace ns_init_PowerArmor_BatteryMaximumSoundDO_SC {
extern unsigned char PowerArmor_BatteryMaximumSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryMaximumSoundDO_SC();

void init_PowerArmor_BatteryMaximumSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryMaximumSoundDO_SC, "PowerArmorBatteryLevelMaximumSound_DO", 0x84, "Sound played when the battery charge reaches its maximum");
    atexit_atonexit(atexit_PowerArmor_BatteryMaximumSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_BatteryMaximumSoundDO_SC

// @f4 0x1429b3110  shared/misc/PowerArmor_Shared.cpp:45
extern unsigned char PowerArmor_BatteryRechargeSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_BatteryRechargeSoundDO_SC();

void init_PowerArmor_BatteryRechargeSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_BatteryRechargeSoundDO_SC, "PowerArmorBatteryRechargeSound_DO", 0x84, "Sound played when the battery charge begins to recharge");
    atexit_atonexit(atexit_PowerArmor_BatteryRechargeSoundDO_SC);
}

// @f4 0x1429b3150  shared/misc/PowerArmor_Shared.cpp:63
namespace ns_init_PowerArmor_CombatStyleDO_SC {
extern unsigned char PowerArmor_CombatStyleDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_CombatStyleDO_SC();

void init_PowerArmor_CombatStyleDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CombatStyleDO_SC, "PowerArmorCombatStyle_DO", 0x53, "Combat style used by all actors while they are inside power armor");
    atexit_atonexit(atexit_PowerArmor_CombatStyleDO_SC);
}
}   // namespace ns_init_PowerArmor_CombatStyleDO_SC

// @f4 0x1429b3190  shared/misc/PowerArmor_Shared.cpp:41
namespace ns_init_PowerArmor_CoreEjectCountdownSoundDO_SC {
extern unsigned char PowerArmor_CoreEjectCountdownSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_CoreEjectCountdownSoundDO_SC();

void init_PowerArmor_CoreEjectCountdownSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectCountdownSoundDO_SC, "PowerArmorCoreCountdownSound_DO", 0x84, "Sound played with each passing second of the core ejection sequence countdown");
    atexit_atonexit(atexit_PowerArmor_CoreEjectCountdownSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_CoreEjectCountdownSoundDO_SC

// @f4 0x1429b31d0  shared/misc/PowerArmor_Shared.cpp:40
namespace ns_init_PowerArmor_CoreEjectCountdownStartSoundDO_SC {
extern unsigned char PowerArmor_CoreEjectCountdownStartSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_CoreEjectCountdownStartSoundDO_SC();

void init_PowerArmor_CoreEjectCountdownStartSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectCountdownStartSoundDO_SC, "PowerArmorCoreEjectCountdownStartSound_DO", 0x84, "Sound played when battery health has reached zero and the core ejection sequence has started");
    atexit_atonexit(atexit_PowerArmor_CoreEjectCountdownStartSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_CoreEjectCountdownStartSoundDO_SC

// @f4 0x1429b3210  shared/misc/PowerArmor_Shared.cpp:42
namespace ns_init_PowerArmor_CoreEjectSoundDO_SC {
extern unsigned char PowerArmor_CoreEjectSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_CoreEjectSoundDO_SC();

void init_PowerArmor_CoreEjectSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_CoreEjectSoundDO_SC, "PowerArmorCoreEjectSound_DO", 0x84, "Sound played when fusion core is actually ejected");
    atexit_atonexit(atexit_PowerArmor_CoreEjectSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_CoreEjectSoundDO_SC

// @f4 0x1429b3250  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PowerArmor_Shared {
extern float DEG_1_PowerArmor_Shared;
extern float real_41700000;
extern float DEG_15_PowerArmor_Shared;

void init_DEG_15_PowerArmor_Shared()
{
	DEG_15_PowerArmor_Shared = real_41700000 * DEG_1_PowerArmor_Shared;
}
}   // namespace ns_init_DEG_15_PowerArmor_Shared

// @f4 0x1429b3270  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PowerArmor_Shared {
extern float DEG_TO_RAD_PowerArmor_Shared;
extern float DEG_1_PowerArmor_Shared;

void init_DEG_1_PowerArmor_Shared()
{
    DEG_1_PowerArmor_Shared = DEG_TO_RAD_PowerArmor_Shared;
}
}   // namespace ns_init_DEG_1_PowerArmor_Shared

// @f4 0x1429b3290  shared/misc/PowerArmor_Shared.cpp:65
namespace ns_init_PowerArmor_DefaultBatteryObject_SC {
extern unsigned char PowerArmor_DefaultBatteryObject_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_DefaultBatteryObject_SC();

void init_PowerArmor_DefaultBatteryObject_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultBatteryObject_SC, "PowerArmorDefaultBatteryObject_DO", 0x2c, "Default power armor battery object");
    atexit_atonexit(atexit_PowerArmor_DefaultBatteryObject_SC);
}
}   // namespace ns_init_PowerArmor_DefaultBatteryObject_SC

// @f4 0x1429b32d0  shared/misc/PowerArmor_Shared.cpp:54
extern unsigned char PowerArmor_DefaultFrameDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_DefaultFrameDO_SC();

void init_PowerArmor_DefaultFrameDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultFrameDO_SC, "PowerArmorDefaultFrameArmor_DO", 0x1d, "Default power armor frame armor object");
    atexit_atonexit(atexit_PowerArmor_DefaultFrameDO_SC);
}

// @f4 0x1429b3310  shared/misc/PowerArmor_Shared.cpp:56
namespace ns_init_PowerArmor_DefaultFrameFurnitureDO_SC {
extern unsigned char PowerArmor_DefaultFrameFurnitureDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_DefaultFrameFurnitureDO_SC();

void init_PowerArmor_DefaultFrameFurnitureDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_DefaultFrameFurnitureDO_SC, "PowerArmorDefaultFrameFurniture_DO", 0x2a, "default empty frame furniture");
    atexit_atonexit(atexit_PowerArmor_DefaultFrameFurnitureDO_SC);
}
}   // namespace ns_init_PowerArmor_DefaultFrameFurnitureDO_SC

// @f4 0x1429b3350  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PowerArmor_Shared[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PowerArmor_Shared()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PowerArmor_Shared, 0);
}

// @f4 0x1429b3360  shared/misc/PowerArmor_Shared.cpp:35
namespace ns_init_PowerArmor_FrameKeywordDO_SC {
extern unsigned char PowerArmor_FrameKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_FrameKeywordDO_SC();

void init_PowerArmor_FrameKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FrameKeywordDO_SC, "PowerArmorFrameKeyword_DO", 4, "Keyword necessary on base power armor frame armor objects");
    atexit_atonexit(atexit_PowerArmor_FrameKeywordDO_SC);
}
}   // namespace ns_init_PowerArmor_FrameKeywordDO_SC

// @f4 0x1429b33a0  shared/misc/PowerArmor_Shared.cpp:32
namespace ns_init_PowerArmor_FurnitureKeywordDO_SC {
extern unsigned char PowerArmor_FurnitureKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_FurnitureKeywordDO_SC();

void init_PowerArmor_FurnitureKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FurnitureKeywordDO_SC, "PowerArmorKeyword_DO", 4, "Keyword present on furniture that when activated causes a special race swap to occur on the activator");
    atexit_atonexit(atexit_PowerArmor_FurnitureKeywordDO_SC);
}
}   // namespace ns_init_PowerArmor_FurnitureKeywordDO_SC

// @f4 0x1429b33e0  shared/misc/PowerArmor_Shared.cpp:69
namespace ns_init_PowerArmor_FusionCoreLaunchPerkDO_SC {
extern unsigned char PowerArmor_FusionCoreLaunchPerkDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_FusionCoreLaunchPerkDO_SC();

void init_PowerArmor_FusionCoreLaunchPerkDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FusionCoreLaunchPerkDO_SC, "PowerArmorFusionCoreLaunchPerk_DO", 0x5f, "Perk that allows the player to fire the fusion core out the back of his power armor like a weapon");
    atexit_atonexit(atexit_PowerArmor_FusionCoreLaunchPerkDO_SC);
}
}   // namespace ns_init_PowerArmor_FusionCoreLaunchPerkDO_SC

// @f4 0x1429b3420  shared/misc/PowerArmor_Shared.cpp:71
namespace ns_init_PowerArmor_FusionCoreLaunchWeaponDO_SC {
extern unsigned char PowerArmor_FusionCoreLaunchWeaponDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_FusionCoreLaunchWeaponDO_SC();

void init_PowerArmor_FusionCoreLaunchWeaponDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_FusionCoreLaunchWeaponDO_SC, "PowerArmorFusionCoreLaunchWeapon_DO", 0x2b, "Weapon used to fire the fusion core out of the back of the power armor");
    atexit_atonexit(atexit_PowerArmor_FusionCoreLaunchWeaponDO_SC);
}
}   // namespace ns_init_PowerArmor_FusionCoreLaunchWeaponDO_SC

// @f4 0x1429b3460  shared/misc/PowerArmor_Shared.cpp:49
namespace ns_init_PowerArmor_InteriorHumSoundDO_SC {
extern unsigned char PowerArmor_InteriorHumSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_InteriorHumSoundDO_SC();

void init_PowerArmor_InteriorHumSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_InteriorHumSoundDO_SC, "PowerArmorInteriorHumSound_DO", 0x84, "Looping sound played while in 1st person in power armor");
    atexit_atonexit(atexit_PowerArmor_InteriorHumSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_InteriorHumSoundDO_SC

// @f4 0x1429b34a0  shared/misc/PowerArmor_Shared.cpp:67
extern unsigned char PowerArmor_InteriorSoundCategorySnapshot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_InteriorSoundCategorySnapshot();

void init_PowerArmor_InteriorSoundCategorySnapshot()
{
    BGSDefaultObject_ctor(PowerArmor_InteriorSoundCategorySnapshot, "PowerArmorInteriorSoundCategorySnapshot_DO", 0x98, "Sound category snapshot applied when in 1st person in power armor");
    atexit_atonexit(atexit_PowerArmor_InteriorSoundCategorySnapshot);
}

// @f4 0x1429b34e0  shared/misc/PowerArmor_Shared.cpp:61
namespace ns_init_PowerArmor_PipboyLightOverrideDO_SC {
extern unsigned char PowerArmor_PipboyLightOverrideDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PipboyLightOverrideDO_SC();

void init_PowerArmor_PipboyLightOverrideDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PipboyLightOverrideDO_SC, "PipboyLightOverride_DO", 0x22, "Light used instead of the pipboy light if the PipboyLightOverrideKeyword is present. Used for power armor helmet light");
    atexit_atonexit(atexit_PowerArmor_PipboyLightOverrideDO_SC);
}
}   // namespace ns_init_PowerArmor_PipboyLightOverrideDO_SC

// @f4 0x1429b3520  shared/misc/PowerArmor_Shared.cpp:33
namespace ns_init_PowerArmor_PipboyLightOverrideKeywordDO_SC {
extern unsigned char PowerArmor_PipboyLightOverrideKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PipboyLightOverrideKeywordDO_SC();

void init_PowerArmor_PipboyLightOverrideKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PipboyLightOverrideKeywordDO_SC, "PipboyLightOverrideKeyword_DO", 4, "Keyword that if present on an actor specifies the actor uses the pipboy override light");
    atexit_atonexit(atexit_PowerArmor_PipboyLightOverrideKeywordDO_SC);
}
}   // namespace ns_init_PowerArmor_PipboyLightOverrideKeywordDO_SC

// @f4 0x1429b3560  shared/misc/PowerArmor_Shared.cpp:30
namespace ns_init_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC {
extern unsigned char PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC();

void init_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC, "PowerArmorLinkedFurnitureKeyword_DO", 4, "Keyword that marks the link from an actor to the power armor furniture they are using or will use");
    atexit_atonexit(atexit_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC);
}
}   // namespace ns_init_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC

// @f4 0x1429b35a0  shared/misc/PowerArmor_Shared.cpp:52
namespace ns_init_PowerArmor_PowerArmorRaceDO_SC {
extern unsigned char PowerArmor_PowerArmorRaceDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PowerArmorRaceDO_SC();

void init_PowerArmor_PowerArmorRaceDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerArmorRaceDO_SC, "PowerArmorRace_DO", 0x11, "Race used for visuals for actors when they are in power armor");
    atexit_atonexit(atexit_PowerArmor_PowerArmorRaceDO_SC);
}
}   // namespace ns_init_PowerArmor_PowerArmorRaceDO_SC

// @f4 0x1429b35e0  shared/misc/PowerArmor_Shared.cpp:43
namespace ns_init_PowerArmor_PowerDownSoundDO_SC {
extern unsigned char PowerArmor_PowerDownSoundDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PowerDownSoundDO_SC();

void init_PowerArmor_PowerDownSoundDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PowerDownSoundDO_SC, "PowerArmorPowerDownSound_DO", 0x84, "Sound played after the core has ejected as the armor begins to grind to a halt");
    atexit_atonexit(atexit_PowerArmor_PowerDownSoundDO_SC);
}
}   // namespace ns_init_PowerArmor_PowerDownSoundDO_SC

// @f4 0x1429b3620  shared/misc/PowerArmor_Shared.cpp:37
namespace ns_init_PowerArmor_PreventArmorDamage_SC {
extern unsigned char PowerArmor_PreventArmorDamage_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PreventArmorDamage_SC();

void init_PowerArmor_PreventArmorDamage_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventArmorDamage_SC, "PowerArmorPreventArmorDamageKeyword_DO", 4, "If this keyword is present on an actor, power armor they wear will never take damage");
    atexit_atonexit(atexit_PowerArmor_PreventArmorDamage_SC);
}
}   // namespace ns_init_PowerArmor_PreventArmorDamage_SC

// @f4 0x1429b3660  shared/misc/PowerArmor_Shared.cpp:36
namespace ns_init_PowerArmor_PreventCoreStealingKeywordDO_SC {
extern unsigned char PowerArmor_PreventCoreStealingKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PreventCoreStealingKeywordDO_SC();

void init_PowerArmor_PreventCoreStealingKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventCoreStealingKeywordDO_SC, "PowerArmorPreventCoreStealingKeyword_DO", 4, "If this keyword is present on an actor's armor the player will be unable to steal their fusion core");
    atexit_atonexit(atexit_PowerArmor_PreventCoreStealingKeywordDO_SC);
}
}   // namespace ns_init_PowerArmor_PreventCoreStealingKeywordDO_SC

// @f4 0x1429b36a0  shared/misc/PowerArmor_Shared.cpp:38
extern unsigned char PowerArmor_PreventExitTriggerKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_PowerArmor_PreventExitTriggerKeywordDO_SC();

void init_PowerArmor_PreventExitTriggerKeywordDO_SC()
{
    BGSDefaultObject_ctor(PowerArmor_PreventExitTriggerKeywordDO_SC, "PowerArmorPreventExitTriggerKeyword_DO", 4, "If this keyword is present on a trigger, nobody will be able to exit power armor inside the trigger");
    atexit_atonexit(atexit_PowerArmor_PreventExitTriggerKeywordDO_SC);
}

// @f4 0x1429b36e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmor_Shared {
extern float DEG_15_PowerArmor_Shared;
extern float fMaxAngleToConsiderForwardC_PowerArmor_Shared;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmor_Shared()
{
    fMaxAngleToConsiderForwardC_PowerArmor_Shared = DEG_15_PowerArmor_Shared;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmor_Shared

// @f4 0x1429b3700  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PowerArmor_Shared {
extern float DEG_1_PowerArmor_Shared;
extern float fSmallAngleS_PowerArmor_Shared;

void init_Movement_Constants_fSmallAngleS_PowerArmor_Shared()
{
    fSmallAngleS_PowerArmor_Shared = DEG_1_PowerArmor_Shared;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PowerArmor_Shared

// @f4 0x1429b3720  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PowerArmor_Shared {
extern float DEG_1_PowerArmor_Shared;
extern float fSmallAngleSpeedS_PowerArmor_Shared;

void init_Movement_Constants_fSmallAngleSpeedS_PowerArmor_Shared()
{
    fSmallAngleSpeedS_PowerArmor_Shared = DEG_1_PowerArmor_Shared;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PowerArmor_Shared

// @f4 0x142b5b010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PowerArmor_Shared

// @f4 0x142b5b020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PowerArmor_Shared

// @f4 0x142b5b030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PowerArmor_Shared

// @f4 0x142b5b040
namespace ns_atexit_PowerArmor_ArmorKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_ArmorKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_ArmorKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_ArmorKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_ArmorKeywordDO_SC

// @f4 0x142b5b050
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryAutoLoadSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryAutoLoadSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryAutoLoadSoundDO_SC); }

// @f4 0x142b5b060
namespace ns_atexit_PowerArmor_BatteryCritcalSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryCritcalSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryCritcalSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryCritcalSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryCritcalSoundDO_SC

// @f4 0x142b5b070
namespace ns_atexit_PowerArmor_BatteryDamageRateValueDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDamageRateValueDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryDamageRateValueDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDamageRateValueDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryDamageRateValueDO_SC

// @f4 0x142b5b080
namespace ns_atexit_PowerArmor_BatteryDepletedSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDepletedSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryDepletedSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDepletedSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryDepletedSoundDO_SC

// @f4 0x142b5b090
namespace ns_atexit_PowerArmor_BatteryDrainSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryDrainSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryDrainSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryDrainSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryDrainSoundDO_SC

// @f4 0x142b5b0a0
namespace ns_atexit_PowerArmor_BatteryKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryKeywordDO_SC

// @f4 0x142b5b0b0
namespace ns_atexit_PowerArmor_BatteryMaximumSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryMaximumSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryMaximumSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryMaximumSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryMaximumSoundDO_SC

// @f4 0x142b5b0c0
namespace ns_atexit_PowerArmor_BatteryRechargeSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_BatteryRechargeSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_BatteryRechargeSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_BatteryRechargeSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_BatteryRechargeSoundDO_SC

// @f4 0x142b5b0d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CombatStyleDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_CombatStyleDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CombatStyleDO_SC); }

// @f4 0x142b5b0e0
namespace ns_atexit_PowerArmor_CoreEjectCountdownSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectCountdownSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_CoreEjectCountdownSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectCountdownSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_CoreEjectCountdownSoundDO_SC

// @f4 0x142b5b0f0
namespace ns_atexit_PowerArmor_CoreEjectCountdownStartSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectCountdownStartSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_CoreEjectCountdownStartSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectCountdownStartSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_CoreEjectCountdownStartSoundDO_SC

// @f4 0x142b5b100
namespace ns_atexit_PowerArmor_CoreEjectSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_CoreEjectSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_CoreEjectSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_CoreEjectSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_CoreEjectSoundDO_SC

// @f4 0x142b5b110
namespace ns_atexit_PowerArmor_DefaultBatteryObject_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultBatteryObject_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_DefaultBatteryObject_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultBatteryObject_SC); }
}   // namespace ns_atexit_PowerArmor_DefaultBatteryObject_SC

// @f4 0x142b5b120
namespace ns_atexit_PowerArmor_DefaultFrameDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultFrameDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_DefaultFrameDO_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultFrameDO_SC); }
}   // namespace ns_atexit_PowerArmor_DefaultFrameDO_SC

// @f4 0x142b5b130
namespace ns_atexit_PowerArmor_DefaultFrameFurnitureDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_DefaultFrameFurnitureDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_DefaultFrameFurnitureDO_SC() { BGSDefaultObject_dtor(&PowerArmor_DefaultFrameFurnitureDO_SC); }
}   // namespace ns_atexit_PowerArmor_DefaultFrameFurnitureDO_SC

// @f4 0x142b5b140
namespace ns_atexit_PowerArmor_FrameKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FrameKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_FrameKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FrameKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_FrameKeywordDO_SC

// @f4 0x142b5b150
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FurnitureKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_FurnitureKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FurnitureKeywordDO_SC); }

// @f4 0x142b5b160
namespace ns_atexit_PowerArmor_FusionCoreLaunchPerkDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FusionCoreLaunchPerkDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_FusionCoreLaunchPerkDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FusionCoreLaunchPerkDO_SC); }
}   // namespace ns_atexit_PowerArmor_FusionCoreLaunchPerkDO_SC

// @f4 0x142b5b170
namespace ns_atexit_PowerArmor_FusionCoreLaunchWeaponDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_FusionCoreLaunchWeaponDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_FusionCoreLaunchWeaponDO_SC() { BGSDefaultObject_dtor(&PowerArmor_FusionCoreLaunchWeaponDO_SC); }
}   // namespace ns_atexit_PowerArmor_FusionCoreLaunchWeaponDO_SC

// @f4 0x142b5b180
namespace ns_atexit_PowerArmor_InteriorHumSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_InteriorHumSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_InteriorHumSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_InteriorHumSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_InteriorHumSoundDO_SC

// @f4 0x142b5b190
namespace ns_atexit_PowerArmor_InteriorSoundCategorySnapshot {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_InteriorSoundCategorySnapshot;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_InteriorSoundCategorySnapshot() { BGSDefaultObject_dtor(&PowerArmor_InteriorSoundCategorySnapshot); }
}   // namespace ns_atexit_PowerArmor_InteriorSoundCategorySnapshot

// @f4 0x142b5b1a0
namespace ns_atexit_PowerArmor_PipboyLightOverrideDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PipboyLightOverrideDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PipboyLightOverrideDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PipboyLightOverrideDO_SC); }
}   // namespace ns_atexit_PowerArmor_PipboyLightOverrideDO_SC

// @f4 0x142b5b1b0
namespace ns_atexit_PowerArmor_PipboyLightOverrideKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PipboyLightOverrideKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PipboyLightOverrideKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PipboyLightOverrideKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_PipboyLightOverrideKeywordDO_SC

// @f4 0x142b5b1c0
namespace ns_atexit_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_PowerArmorLinkedFurnitureKeywordDO_SC

// @f4 0x142b5b1d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerArmorRaceDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PowerArmorRaceDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerArmorRaceDO_SC); }

// @f4 0x142b5b1e0
namespace ns_atexit_PowerArmor_PowerDownSoundDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PowerDownSoundDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PowerDownSoundDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PowerDownSoundDO_SC); }
}   // namespace ns_atexit_PowerArmor_PowerDownSoundDO_SC

// @f4 0x142b5b1f0
namespace ns_atexit_PowerArmor_PreventArmorDamage_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventArmorDamage_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PreventArmorDamage_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventArmorDamage_SC); }
}   // namespace ns_atexit_PowerArmor_PreventArmorDamage_SC

// @f4 0x142b5b200
namespace ns_atexit_PowerArmor_PreventCoreStealingKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventCoreStealingKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PreventCoreStealingKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventCoreStealingKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_PreventCoreStealingKeywordDO_SC

// @f4 0x142b5b210
namespace ns_atexit_PowerArmor_PreventExitTriggerKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmor_PreventExitTriggerKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_PowerArmor_PreventExitTriggerKeywordDO_SC() { BGSDefaultObject_dtor(&PowerArmor_PreventExitTriggerKeywordDO_SC); }
}   // namespace ns_atexit_PowerArmor_PreventExitTriggerKeywordDO_SC

// @f4 0x142b5b220
struct Setting
{
    const void* vtable;
};

struct SettingCollection
{
    virtual ~SettingCollection();
    virtual void Add(Setting* setting);
    virtual void Remove(Setting* setting);
};

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

extern const unsigned char SettingT_GameSettingCollection_vftable[];  // the setting type's vtable
extern Setting PowerArmor_fWorkbenchMaxPowerArmorDistance;
extern SettingCollection* SettingT_GameSettingCollection_pCollection;

// The destructor of a static setting object, written out as the function the compiler generates; its first line is
// the vtable reset the compiler performs. It then removes the setting from its collection and runs the base destructor.
void atexit_PowerArmor_fWorkbenchMaxPowerArmorDistance()
{
    PowerArmor_fWorkbenchMaxPowerArmorDistance.vtable = SettingT_GameSettingCollection_vftable;
    SettingT_GameSettingCollection_InitCollection();
    SettingT_GameSettingCollection_pCollection->Remove(&PowerArmor_fWorkbenchMaxPowerArmorDistance);
    Setting_dtor(&PowerArmor_fWorkbenchMaxPowerArmorDistance);
}
