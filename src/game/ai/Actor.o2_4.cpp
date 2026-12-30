// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>
#include <stdlib.h>
#include "shared/BSTArrayIterator.h"
#include "shared/BlockPool.h"
#include "shared/HashMap.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/NodeQueue.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "shared/ScatterEntry.h"
#include "fields/BGSBodyPart.h"
#include "fields/VATS.h"
#include "fields/TESFaction.h"
#include "fields/PlayerCharacter.h"
#include "types/IDLE_REPLAY_DELAY.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDismemberedLimbs.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/bhkCharacterControllerCinfo.h"
#include "types/bhkWorld.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/Calendar.h"
#include "types/TESFaction.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"

// @f4 0x140deabc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTFreeListElem {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSTFreeListElem(const void* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x198);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTFreeListElem

// @f4 0x140deac60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingRequest_64 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPathingRequest_64(const void* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPathingRequest_64

// @f4 0x140dead00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSResponse {
// BSTScatterTableBase_GetAtImpl_BSResponse: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Actor_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSResponse(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSResponse(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_Actor_3(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSResponse

// @f4 0x140dead60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor {
// BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Actor_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_Actor_4(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_IHandlerFunctor_Actor

// @f4 0x140deae00  game/ai/Actor.h:1218
namespace ns_Actor_GetCannibal {
class Actor;

bool Actor_GetCannibal(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetCannibal

// @f4 0x140deae10  shared/tesforms/objects/TESObjectWEAP.h:483
namespace ns_TESObjectWEAP_GetCantDrop {
struct InstanceData
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

// Reasoned: the flag of the given object (bit 17 at 0x110), or this object's own (bit 17 at 0x2a8).
struct TESObjectWEAP
{
    bool TESObjectWEAP_GetCantDrop(const InstanceData* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

bool TESObjectWEAP::TESObjectWEAP_GetCantDrop(const InstanceData* apData) const
{
    if (apData)
        return apData->IsSet();
    return IsSet();
}
}   // namespace ns_TESObjectWEAP_GetCantDrop

// @f4 0x140deae30  shared/formcomponents/TESForm.h:529
// src: reasoned name (a flag test: bit 29 of the uint32_t at offset 0x10; its real name is not known yet).
uint8_t TESForm_GetChildCanUse(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x10) & 0x20000000) != 0;
}

// @f4 0x140deae40  shared/tesforms/character/TESRace.h:489
namespace ns_TESRace_GetChildRace {
struct TESRace
{
    char pad00[0x1a0];
    uint32_t Data_iFlags;             // 0x1a0

    uint32_t TESRace_GetChildRace() const;
};

uint32_t TESRace::TESRace_GetChildRace() const
{
    return (Data_iFlags >> 2) & 1;
}
}   // namespace ns_TESRace_GetChildRace

// @f4 0x140deae50  game/ai/combat/CombatPathUtilities.h:276
namespace ns_CombatPathMovementMessage_GetClassType {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard;
extern const char str_CombatPathMovementMessage[];
extern uint32_t CombatPathMovementMessage_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathMovementMessage_GetClassType()
{
    if ((CombatPathMovementMessage_GetClassType_local_static_guard & 1) == 0) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathMovementMessage);
    }
    return CombatPathMovementMessage_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathMovementMessage_GetClassType

// @f4 0x140deae90  bspathfinding/MovementMessageNewPath.h:84
namespace ns_MovementMessageNewPath_GetClassType {
extern int MovementMessageNewPath_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageNewPath_GetClassType()
{
    if (MovementMessageNewPath_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessageNewPath_GetClassType_icrc;
}
}   // namespace ns_MovementMessageNewPath_GetClassType

// @f4 0x140deaed0  bspathfinding/MovementMessageNewPath.h:126
namespace ns_MovementMessagePathComplete_GetClassType {
extern int MovementMessagePathComplete_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathComplete_GetClassType()
{
    if (MovementMessagePathComplete_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessagePathComplete_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathComplete_GetClassType

// @f4 0x140deaf10  bspathfinding/MovementMessageNewPath.h:152
namespace ns_MovementMessagePathFailed_GetClassType {
extern int MovementMessagePathFailed_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessagePathFailed_GetClassType()
{
    if (MovementMessagePathFailed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessagePathFailed_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathFailed_GetClassType

// @f4 0x140deaf50  bspathfinding/MovementMessageNewPath.h:105
namespace ns_MovementMessageUpdateRequestImmediate_GetClassType {
extern int MovementMessageUpdateRequestImmediate_GetClassType_icrc;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageUpdateRequestImmediate_GetClassType()
{
    if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&MovementMessageUpdateRequestImmediate_GetClassType_icrc, "MovementMessageNewPathImmediate", BSCRC32::FORCE_CASE_NONE, 0);
    }
    return MovementMessageUpdateRequestImmediate_GetClassType_icrc;
}
}   // namespace ns_MovementMessageUpdateRequestImmediate_GetClassType

// @f4 0x140deafe0  bshavok/bhkCharacterController.h:760
namespace ns_bhkCharacterController_GetCurrentState {
struct bhkCharacterController;

struct hknpCharacterContext
{
	char data[0x18];
};

struct bhkCharacterController
{
	char pad00[0x2a0];
	hknpCharacterContext Context;
	unsigned __int64 Context_m_stateManager;
    void GetCurrentState();
};

unsigned int hknpCharacterContext_getState(void*);
void hknpCharacterStateManager_getState(unsigned __int64, unsigned int);

void bhkCharacterController::GetCurrentState()
{
	unsigned __int64 u2b82 = Context_m_stateManager;
	unsigned int k2a02 = hknpCharacterContext_getState(&Context);
	hknpCharacterStateManager_getState(u2b82, (unsigned int)k2a02);
}
}   // namespace ns_bhkCharacterController_GetCurrentState

// @f4 0x140deb060  game/ai/Actor.h:841
namespace ns_Actor_GetEditorLocation {
class BGSLocation;
struct Actor {
    char m_pad_0x0[0x2f8];
    BGSLocation* pEditorLocation;
};

BGSLocation* Actor_GetEditorLocation(const Actor* self) { return self->pEditorLocation; }
}   // namespace ns_Actor_GetEditorLocation

// @f4 0x140deb070  game/ai/AIProcess.h:832
// Returns zero.
int AIProcess_GetEmotionsDisposition() { return 0; }

// @f4 0x140deb080  game/ai/AIProcess.h:1394
namespace ns_AIProcess_GetEquippedWeapons {
uint64_t AIProcess_ForEachEquippedItem_lambda_8c842921(uint64_t, uint8_t, uint64_t);

uint32_t AIProcess_GetEquippedWeapons(uint64_t self, uint64_t arEquippedWeaponArray)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arEquippedWeaponArray;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    AIProcess_ForEachEquippedItem_lambda_8c842921(self, 0x2b, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arEquippedWeaponArray + 0x18);
    return value4;
}
}   // namespace ns_AIProcess_GetEquippedWeapons

// @f4 0x140deb0b0  game/ai/Actor.h:767
namespace ns_Actor_GetEquippedWeight {
// Tests the object's state.  src: reasoned name
extern "C" bool Actor_IsOnMount(void* self);

// Computes the fallback value.  src: reasoned name
extern "C" float Actor_CalcEquippedWeight(void* self);

// The owner.  src: reasoned name
struct Actor
{
    char pad000[0x3ac];
    float fEquippedWeight;  // 0x3ac
    float GetEquippedWeight();
};

// Returns the object's value, or a fallback.
// src: reasoned name
float Actor::GetEquippedWeight()
{
    if (Actor_IsOnMount(this))
        return 0.0f;

    if (fEquippedWeight >= 0.0f)
        return fEquippedWeight;

    return Actor_CalcEquippedWeight(this);
}
}   // namespace ns_Actor_GetEquippedWeight

// @f4 0x140deb100  game/ai/Actor.h:2389
namespace ns_Actor_GetExclusiveBranch {
class BGSDialogueBranch;
struct Actor {
    char m_pad_0x0[0x370];
    BGSDialogueBranch* pExclusiveBranch;
};

BGSDialogueBranch* Actor_GetExclusiveBranch(const Actor* self) { return self->pExclusiveBranch; }
}   // namespace ns_Actor_GetExclusiveBranch

// @f4 0x140deb110  shared/tesforms/character/BGSBodyPart.h:172
// movzx eax, byte ptr [rcx + 0x118]. // src: reasoned name

unsigned char BGSBodyPart_GetExplosionChance(void* self, void* a2)
{
    return ((fields::BGSBodyPart *)self)->Data_cExplosionChance;
}

// @f4 0x140deb120  shared/tesforms/character/BGSBodyPart.h:174
namespace ns_BGSBodyPart_GetExplosionSpecialDebris {
class TESModel;
struct BGSBodyPart {
    uint64_t NodeName;
    uint64_t TargetName;
    uint64_t HitReactionVariablePrefix;
    uint64_t RuntimeHitReactionData_ChainStart;
    uint64_t RuntimeHitReactionData_ChainEnd;
    uint64_t RuntimeHitReactionData_VariableX;
    uint64_t RuntimeHitReactionData_VariableY;
    uint64_t RuntimeHitReactionData_VariableZ;
    uint64_t PartName;
    uint64_t GoreObjectName;
    uint8_t unk50;
    void* GetExplosionSpecialDebris();
};

void* BGSBodyPart::GetExplosionSpecialDebris() {
    return &unk50;
}
}   // namespace ns_BGSBodyPart_GetExplosionSpecialDebris

// @f4 0x140deb130  shared/tesforms/character/BGSBodyPart.h:178
float BGSBodyPart_GetExplosionSpecialDebrisScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x110);
}

// @f4 0x140deb140  game/ai/ActorPackage.h:123
// src: reasoned name (a flag test: bit 6 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableAggroRadiusBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x40) != 0;
}

// @f4 0x140deb150  game/ai/ActorPackage.h:125
namespace ns_ActorPackage_GetFOEnableAvoidRadiationBehavior {
struct ActorPackage
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    bool flag : 1;
    bool GetFOEnableAvoidRadiationBehavior() const;
};
bool ActorPackage::GetFOEnableAvoidRadiationBehavior() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableAvoidRadiationBehavior

// @f4 0x140deb160  game/ai/ActorPackage.h:122
namespace ns_ActorPackage_GetFOEnableFriendlyFireComments {
class ActorPackage;
// src: reasoned name (a flag test: bit 5 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableFriendlyFireComments(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x20) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableFriendlyFireComments

// @f4 0x140deb170  game/ai/ActorPackage.h:120
// src: reasoned name (a flag test: bit 3 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableGreetCorpseBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x8) != 0;
}

// @f4 0x140deb180  game/ai/ActorPackage.h:117
namespace ns_ActorPackage_GetFOEnableHellosToPlayer {
struct ActorPackage
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    bool flag : 1;
    bool GetFOEnableHellosToPlayer() const;
};
bool ActorPackage::GetFOEnableHellosToPlayer() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableHellosToPlayer

// @f4 0x140deb190  game/ai/ActorPackage.h:124
namespace ns_ActorPackage_GetFOEnableIdleChatterBehavior {
struct ActorPackage {
    int PackageLock_OwningThread; int unk04; int unk08; int unk0c; int unk10;
    int unk14; int unk18; int unk1c; int unk20; int unk24;
    unsigned short unk28 : 7;
    unsigned short unk28_high : 1;
    bool ActorPackage_GetFOEnableIdleChatterBehavior();
};

bool ActorPackage::ActorPackage_GetFOEnableIdleChatterBehavior()
{
    return unk28_high;
}
}   // namespace ns_ActorPackage_GetFOEnableIdleChatterBehavior

// @f4 0x140deb1a0  game/ai/ActorPackage.h:127
namespace ns_ActorPackage_GetFOEnableIdleChatterOffforScene {
struct ActorPackage
{
    bool ActorPackage_GetFOEnableIdleChatterOffforScene() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 10; // 0x28
    uint16_t flag : 1;    // bit 10
};

// Returns flag bit 10.
bool ActorPackage::ActorPackage_GetFOEnableIdleChatterOffforScene() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableIdleChatterOffforScene

// @f4 0x140deb1b0  game/ai/ActorPackage.h:119
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableObserveCombatBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x4) != 0;
}

// @f4 0x140deb1c0  game/ai/ActorPackage.h:118
namespace ns_ActorPackage_GetFOEnableRandomConversations {
class ActorPackage;
// src: reasoned name (a flag test: bit 1 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableRandomConversations(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x2) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableRandomConversations

// @f4 0x140deb1d0  game/ai/ActorPackage.h:121
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableReactionToPlayerActions(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x10) != 0;
}

// @f4 0x140deb1e0  game/ai/ActorPackage.h:126
namespace ns_ActorPackage_GetFOEnableWorldInteractions {
struct ActorPackage
{
    bool ActorPackage_GetFOEnableWorldInteractions() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 9; // 0x28
    uint16_t flag : 1;    // bit 9
};

// Returns flag bit 9.
bool ActorPackage::ActorPackage_GetFOEnableWorldInteractions() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableWorldInteractions

// @f4 0x140deb1f0  bspathfinding/IMovementState.h:107
namespace ns_IMovementState_GetFaceTargetSource {
struct IMovementState;

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    void GetFaceTargetSource();
};


void IMovementState::GetFaceTargetSource()
{
    DoGetFaceTargetSource();
}
}   // namespace ns_IMovementState_GetFaceTargetSource

// @f4 0x140deb200  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSPathingRequest {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSPathingRequest

// @f4 0x140deb4c0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTFreeListElem {
// BSTScatterTableEntry<uint, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*>: one slot of the hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry {
    uint32_t key;
    void* value;
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*: the counts of a hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel::GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* apTable)
{
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTFreeListElem

// @f4 0x140deb520  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSResponse {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSResponse

// @f4 0x140deb6b0  game/misc/Calendar.h:88
namespace ns_Calendar_GetPackedDate {
class Calendar;
extern "C" int Calendar_GetYear(void* self);
extern "C" char Calendar_GetDay(void* self);
extern "C" int Calendar_GetMonth(void* self);

extern "C" int Calendar_GetPackedDate(void* self)
{
    int a = Calendar_GetYear(self);
    int b = Calendar_GetDay(self);
    int c = Calendar_GetMonth(self);
    return ((a << 4) | c) << 9 | b;
}
}   // namespace ns_Calendar_GetPackedDate

// @f4 0x140deb710  game/ai/Actor.h:1527
namespace ns_Actor_GetPowerAttackPercent {
class Actor;

bool Actor_GetPowerAttackPercent(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetPowerAttackPercent

// @f4 0x140deb720  shared/formcomponents/TESActorBaseData.h:244
// src: reasoned name (a flag test: bit 11 of the uint32_t at offset 0x8; its real name is not known yet).
uint8_t TESActorBaseData_GetProtected(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x8) & 0x800) != 0;
}

// @f4 0x140deb730  shared/tesforms/objects/TESObjectWEAP.h:464
namespace ns_TESObjectWEAP_GetReach {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float TESObjectWEAP_GetReach(char* self, char* apData)
{
    if (apData != 0) {
        float value2 = *reinterpret_cast<float*>((apData + 0xCC));
        return value2;
    }
    float value1 = *reinterpret_cast<float*>((self + 0x264));
    return value1;
}
}   // namespace ns_TESObjectWEAP_GetReach

// @f4 0x140deb750  game/ai/custompackages/FleePackage.h:54
namespace ns_FleePackage_GetRefFleeTo {
// FleePackage_GetRefFleeTo: returns the 32-bit handle at +0xF4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct FleePackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t pPackData;  // 30
    uint64_t pPackLoc;  // 38
    uint64_t pPackTarg;  // 40
    uint64_t pIdleCollection;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t packConditions;  // 60
    uint64_t pCombatStyle;  // 68
    uint64_t pOwnerQuest;  // 70
    uint64_t OnBegin_pIdle;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t OnEnd_pIdle;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t OnChange_pIdle;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t AvoidRefsA_pBuffer;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t hTeleportDoor;  // F0
    uint32_t hRefFleeTo;  // F4

    Handle FleePackage_GetRefFleeTo();
};

Handle FleePackage::FleePackage_GetRefFleeTo()
{
    return Handle(hRefFleeTo);
}
}   // namespace ns_FleePackage_GetRefFleeTo

// @f4 0x140deb760  game/ai/custompackages/AlarmPackage.h:69
struct Crime {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t breported;
    unsigned int GetReportedflag();
};

unsigned int Crime::GetReportedflag() {
    return breported;
}

// @f4 0x140deb770  game/ai/Actor.h:2832
namespace ns_Actor_GetResetAI {
struct Actor {
    char m_pad_0x0[0x2d0];
    unsigned m_uFlags;
    unsigned GetResetAI();
};

unsigned Actor::GetResetAI() { return (m_uFlags >> 17) & 1; }
}   // namespace ns_Actor_GetResetAI

// @f4 0x140deb780  game/ai/ActorState.h:93
void ActorState_DoGetMoveModeBits(void*, int);

void ActorState_GetRunning(void* apArg1)
{
    ActorState_DoGetMoveModeBits(apArg1, 0x80);
}

// @f4 0x140deb790  shared/fileio/TES.h:339
namespace ns_TES_GetSaveGridXY {
// src: REASONED copies the observed fields in order.
void CopyDword78To0And7CTo4(const uint32_t* src, uint32_t* axy) {
    axy[0] = src[30];
    axy[1] = src[31];
}
}   // namespace ns_TES_GetSaveGridXY

// @f4 0x140deb7a0  game/ai/ActorPackage.h:106
namespace ns_ActorPackage_GetServicesEnabled {
struct ActorPackage
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
    bool GetServicesEnabled() const;
};
bool ActorPackage::GetServicesEnabled() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetServicesEnabled

// @f4 0x140deb7b0  game/ai/Actor.h:759
namespace ns_Actor_GetSoundCallbackSuccess {
struct Actor {
    char m_pad_0x0[0x2d0];
    unsigned m_uFlags;
    unsigned GetSoundCallbackSuccess();
};

unsigned Actor::GetSoundCallbackSuccess() { return (m_uFlags >> 28) & 1; }
}   // namespace ns_Actor_GetSoundCallbackSuccess

// @f4 0x140deb7c0  game/ai/Actor.h:2121
namespace ns_Actor_GetSpeakingAnimArchType {
class BGSKeyword;
struct Actor {
    char m_pad_0x0[0x310];
    BGSKeyword* pSpeakingAnimArchType;
};

BGSKeyword* Actor_GetSpeakingAnimArchType(Actor* self) { return self->pSpeakingAnimArchType; }
}   // namespace ns_Actor_GetSpeakingAnimArchType

// @f4 0x140deb7d0  game/ai/ActorState.h:119
// Reasoned: 1 when the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8, else 0.
struct ActorState_GetStanceModifier_Object
{
    int32_t ActorState_GetStanceModifier() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

int32_t ActorState_GetStanceModifier_Object::ActorState_GetStanceModifier() const
{
    bool result = mode == 6 || mode == 8;
    return result;
}

// @f4 0x140deb7f0  game/ai/PlayerCharacter.h:1034
namespace ns_PlayerCharacter_GetStealWarning {
struct PlayerCharacter {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    unsigned int iNumberofStealWarnings;
    unsigned int GetStealWarning();
};

unsigned int PlayerCharacter::GetStealWarning()
{
    return iNumberofStealWarnings;
}
}   // namespace ns_PlayerCharacter_GetStealWarning

// @f4 0x140deb800  game/ai/ActorState.h:59
namespace ns_ActorState_GetTalkingToPlayer {
struct ActorState
{
    uint32_t ActorState_GetTalkingToPlayer() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 28; // 0x08
    uint32_t flag : 1;    // bit 28
};

// Returns flag bit 28.
uint32_t ActorState::ActorState_GetTalkingToPlayer() const
{
    return flag;
}
}   // namespace ns_ActorState_GetTalkingToPlayer

// @f4 0x140deb810  game/ai/ActorPackage.h:94
namespace ns_ActorPackage_GetTarget {
// ActorPackage_GetTarget: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct ActorPackage {
    uint64_t PackageLock;  // 00
    uint64_t pPackage;  // 08
    uint64_t pData;  // 10
    uint32_t hTarget;  // 18

    Handle ActorPackage_GetTarget();
};

Handle ActorPackage::ActorPackage_GetTarget()
{
    return Handle(hTarget);
}
}   // namespace ns_ActorPackage_GetTarget

// @f4 0x140deb820  game/ai/Actor.h:2227
namespace ns_Actor_GetTargetStatsObject {
struct Actor
{
    uint8_t unk00;
};

struct Owner
{
    uint8_t unk00[0x110];
    Actor member; // 0x110
};

// The owner of the member (the member lives at 0x110).
Owner* Actor_GetTargetStatsObject(Actor* member)
{
    return reinterpret_cast<Owner*>(reinterpret_cast<uint8_t*>(member) - 0x110);
}
}   // namespace ns_Actor_GetTargetStatsObject

// @f4 0x140deb830  shared/tesforms/character/TESFaction.h:346
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t TESFaction_GetTrackCrime(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x40) != 0;
}

// @f4 0x140deb840  game/ai/custompackages/TrespassPackage.h:58
namespace ns_TrespassPackage_GetTrespassOwner {
class TESForm;
struct TrespassPackage {
    uint8_t pad0[0xd0];
    TESForm* pOwner;
    TESForm* GetTrespassOwner();
};

TESForm* TrespassPackage::GetTrespassOwner()
{
    return pOwner;
}
}   // namespace ns_TrespassPackage_GetTrespassOwner

// @f4 0x140deb850  bspathfinding/BSNavmesh.inl:59
struct BSNavmeshTriangle
{
    uint8_t data[0x18];
};

// Reasoned: entry i (24-byte entries at 0x28, count at 0x38), or NULL out of range.
struct BSNavmesh
{
    BSNavmeshTriangle* BSNavmesh_GetTriangle_Safe(uint16_t index);

    uint8_t              unk00[0x28];
    BSNavmeshTriangle* Triangles_pBuffer; // 0x28
    uint64_t             unk30;
    uint32_t             Triangles_iSize;   // 0x38
};

BSNavmeshTriangle* BSNavmesh::BSNavmesh_GetTriangle_Safe(uint16_t index)
{
    if (index < Triangles_iSize)
        return &Triangles_pBuffer[index];
    return NULL;
}

// @f4 0x140deb870  bshavok/bhkCharacterController.h:901
extern uint8_t bhkCharacterController_bUseCharacterRBS_uValue_str;

uint32_t bhkCharacterController_GetUseCharRB()
{
    return bhkCharacterController_bUseCharacterRBS_uValue_str;
}

// @f4 0x140deb880  game/dialogue/DialogueResponse.h:54
struct DialogueResponse {
    uint64_t cText;
    uint64_t pAnimFaceArchType;
    uint64_t unk10;
    uint64_t strVoice;
    uint64_t pSpeakerIdle;
    uint64_t pListenIdle;
    uint64_t pVoiceSound;
    uint8_t bUseEmotion;
    unsigned int GetUseEmotion();
};

unsigned int DialogueResponse::GetUseEmotion() {
    return bUseEmotion;
}

// @f4 0x140deb890  game/ai/Actor.h:1526
namespace ns_Actor_GetUsesAttackPercents {
class Actor;

bool Actor_GetUsesAttackPercents(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetUsesAttackPercents

// @f4 0x140deb8a0  game/ai/Actor.h:1220
namespace ns_Actor_GetVampireFeed {
class Actor;

bool Actor_GetVampireFeed(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetVampireFeed

// @f4 0x140deb8b0  shared/tesforms/character/TESFaction.h:349
namespace ns_TESFaction_GetVendorFaction {
// src: reasoned name (a flag test: bit 14 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t TESFaction_GetVendorFaction(const TESFaction* object)
{
    return (object->data.iFlags & 0x4000) != 0;
}
}   // namespace ns_TESFaction_GetVendorFaction

// @f4 0x140deb8c0  shared/ai/Package.h:149
namespace ns_TESPackage_GetWaiting {
struct TESPackage
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char cFormType;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    bool flag : 1;
    bool GetWaiting() const;
};
bool TESPackage::GetWaiting() const
{
    return flag;
}
}   // namespace ns_TESPackage_GetWaiting

// @f4 0x140deb8d0  game/ai/Actor.h:1014
namespace ns_Actor_GoToPrison {
class Actor;

// src: RTTI (slot 218 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_GoToPrison(Actor* object)
{
}
}   // namespace ns_Actor_GoToPrison

// @f4 0x140deb8e0  shared/tesforms/character/TESRace.h:497
namespace ns_TESRace_GoesOverWater {
struct TESRace;

struct TESRace
{
	char pad00[0x1a0];
	unsigned int Data_iFlags;
	char pad1a4[0x34];
	unsigned int Data_uiFlags2;
    unsigned char GoesOverWater();
};

unsigned char TESRace::GoesOverWater()
{
	if (!((unsigned char)(Data_iFlags >> 7) & 1))
	{
	unsigned int v0 = Data_uiFlags2 >> 2;
	if (!((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_TESRace_GoesOverWater

// @f4 0x140deb900  bsanimation/bsresponse.h:33
// Empty stub: performs no work and returns to the caller.
void __stdcall DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled() {}

// @f4 0x140deb910  game/ai/AIProcess.h:1353
namespace ns_AIProcess_HasCachedValues {
// AIProcess_HasCachedValues: whether the pointer at +0x58 is set.
// src: reasoned (name unknown)
class CachedValues;
struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    uint64_t pHigh;  // 10
    uint64_t CurrentPackage_PackageLock;  // 18
    uint64_t CurrentPackage_pPackage;  // 20
    uint64_t CurrentPackage_pData;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    CachedValues*    pCachedValues;  // 58

    bool AIProcess_HasCachedValues();
};

bool AIProcess::AIProcess_HasCachedValues()
{
    return pCachedValues != 0;
}
}   // namespace ns_AIProcess_HasCachedValues

// @f4 0x140deb920  bshavok/bhkCharacterController.h:746
namespace ns_bhkCharacterController_HasPhysicsStepSubscriptions {
struct bhkCharacterController;

struct bhkCharacterController
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    virtual void SetCollisionFilterInfo();
    virtual void GetKeepDistanceImpl();
    virtual void InitPhysicsSystemImpl();
    virtual void GetPositionImpl();
    virtual void SetPositionImpl();
    virtual void GetPredictedPositionImpl();
    virtual void ClearPreviousStepCachedDataImpl();
    virtual void GetTransformImpl();
    virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl();
    virtual void SetLinearVelocityImpl();
    virtual void CheckPenetrationImpl();
    virtual void IntegrateStepImpl();
    virtual void FinishMoveImpl();
    virtual void CheckSupportImpl();
    virtual void SetWorldImpl();
    virtual void GetWorldImpl();
    virtual void GetBodyIdImpl();
    virtual void GetBodyImpl();
    virtual void SetShapeImpl();
    virtual void GetVDBAlpha();
    virtual void GetCurrentCollisionsImpl();
    virtual void HasPhysicsStepSubscriptionsImpl();
    void HasPhysicsStepSubscriptions();
};


void bhkCharacterController::HasPhysicsStepSubscriptions()
{
    HasPhysicsStepSubscriptionsImpl();
}
}   // namespace ns_bhkCharacterController_HasPhysicsStepSubscriptions

// @f4 0x140deb930  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140deb950  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_2

// @f4 0x140deb970  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSPathingRequest(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140deb990  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_3 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_3(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_3

// @f4 0x140deb9b0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}

// @f4 0x140deb9d0  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_IHandlerFunctor {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_IHandlerFunctor(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_IHandlerFunctor

// @f4 0x140deb9f0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTFreeListElem(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140deba00  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSResponse(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140deba10  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_IHandlerFunctor(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}

// @f4 0x140deba20  game/ai/PlayerCharacter.h:992
namespace ns_PlayerCharacter_IncNumCrimes {
// Reasoned: per-slot counters at 0xbe0.
struct PlayerCharacter
{
    void PlayerCharacter_IncNumCrimes(int32_t slot, int32_t amount);

    uint8_t unk000[0xbe0];
    int32_t counters[1]; // 0xbe0
};

void PlayerCharacter::PlayerCharacter_IncNumCrimes(int32_t aiCrimeType, int32_t aiAmount)
{
    counters[aiCrimeType] += aiAmount;
}
}   // namespace ns_PlayerCharacter_IncNumCrimes

// @f4 0x140deba30  game/ai/combat/VATS.h:190
// inc dword ptr [rcx + 0x80]. // src: reasoned name

void VATS_IncrementKillCount(void* self, void* a2)
{
    ++(((fields::VATS *)self)->iKillCount);
}

// @f4 0x140deba40  bscore/bstfreelist.h:233
namespace ns_BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init {
struct BSTFreeListElem {
    char rawElem[24];
    BSTFreeListElem* pNext;
};

struct BSTFreeList {
    void* vtable;
    volatile long uiLock;
    BSTFreeListElem* pFree;
};

// BSTFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>::Init  // src: PDB 1.10.155
void BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init(BSTFreeList* freeList, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    freeList->pFree = apElem;
    while (_InterlockedCompareExchange(&freeList->uiLock, 1, 0) != 0)
        ;
    _mm_mfence();
    unsigned int count = auiNumElem - 1;
    if (count != 0) {
        unsigned __int64 remaining = count;
        do {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }
    apElem->pNext = nullptr;
    _mm_mfence();
    _InterlockedCompareExchange(&freeList->uiLock, 0, 1);
}
}   // namespace ns_BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init

// @f4 0x140debaa0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_DefaultMessageMap)
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140debad0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_DefaultMessageMap {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DefaultMessageMap()
{
    if (!BSTSingletonSDMBase_pinstanceS_DefaultMessageMap)
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_DefaultMessageMap

// @f4 0x140debb00  bscore/BSTArray.inl:1486
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debb40  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debb80  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_InitialReserve_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x140debbc0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 16);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debc00  bscore/BSTArray.inl:1495
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    uint32_t capacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && aiInitialSize) {
        entries->size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialSetup

// @f4 0x140debe10  game/magic/MagicTarget.h:151
// MagicTarget_IsEffectTarget: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* MagicTarget_FindEffect();

bool MagicTarget_IsEffectTarget()
{
    return MagicTarget_FindEffect() != 0;
}

// @f4 0x140debf00  game/ai/ActorState.h:41
namespace ns_ActorState_IsSleeping {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_IsSleeping(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(self))[36](self);
    bool value3 = result2 == 7;
    return value3;
}
}   // namespace ns_ActorState_IsSleeping

// @f4 0x140debf50  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void BSTScatterTableBase_dtor_BSTFreeListElem(void* self);
extern "C" void* BSTFreeList_vftable_ActorMovementMessageMap;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;

extern "C" void BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
    if (obj != nullptr) {
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
        BSTScatterTableBase_dtor_BSTFreeListElem(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &BSTFreeList_vftable_ActorMovementMessageMap;
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140debfa0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_DefaultMessageMap {
extern "C" void BSTScatterTableBase_dtor_BSTFreeListElem(void* self);
extern "C" void* BSTFreeList_vftable_ActorMovementMessageMap;
extern "C" void* BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;

extern "C" void BSTSingletonSDMBase_KillSDM_DefaultMessageMap()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_DefaultMessageMap;
    if (obj != nullptr) {
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
        BSTScatterTableBase_dtor_BSTFreeListElem(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &BSTFreeList_vftable_ActorMovementMessageMap;
        BSTSingletonSDMBase_pinstanceS_DefaultMessageMap = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DefaultMessageMap

// @f4 0x140dec030  game/ai/Actor.h:2326
namespace ns_Actor_MagicTargetIsActor {
class Actor;

bool Actor_MagicTargetIsActor(const Actor*)
{
    return true;
}
}   // namespace ns_Actor_MagicTargetIsActor

// @f4 0x140dec040  bshavok/bhkCharacterController.h:308
void bhkCharacterControllerCinfo::MarkFlag(unsigned int value)
{
    uiFlags |= value;
}

// @f4 0x140dec050  game/ai/custompackages/FleePackage.h:42
namespace ns_FleePackage_ModFleeTimer {
struct FleePackage;

struct FleePackage
{
	char pad00[0xec];
	float fFleeTimer;
    void ModFleeTimer(float afArg1);
};

void FleePackage::ModFleeTimer(float aftime)
{
	fFleeTimer = aftime + fFleeTimer;
}
}   // namespace ns_FleePackage_ModFleeTimer

// @f4 0x140dec070  game/ai/custompackages/TrespassPackage.h:68
namespace ns_TrespassPackage_ModNumberActors {
struct TrespassPackage
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int iFormFlags;
    int iFormID;
    int unk18;
    int unk1c;
    int PackData_iPackFlags;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int packSched_PSData_iDuration;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int OnBegin_eType;
    int OnBegin_TopicSubtypeUnion_eMode;
    int OnBegin_TopicSubtypeUnion_eGeneralTopicSubtype;
    int unk8c;
    int unk90;
    int unk94;
    int OnEnd_eType;
    int OnEnd_TopicSubtypeUnion_eMode;
    int OnEnd_TopicSubtypeUnion_eGeneralTopicSubtype;
    int unka4;
    int unka8;
    int unkac;
    int OnChange_eType;
    int OnChange_TopicSubtypeUnion_eMode;
    int OnChange_TopicSubtypeUnion_eGeneralTopicSubtype;
    int unkbc;
    int ePROCEDURE_TYPE;
    int uiRefCount;
    int fwarningtimer;
    int iwarning;
    int unkd0;
    int unkd4;
    int iCrimeNumber;
    int iwarninglevel;
    int iNumberActors;
    void ModNumberActors(int value);
};
void TrespassPackage::ModNumberActors(int aiNumber)
{
    iNumberActors += aiNumber;
}
}   // namespace ns_TrespassPackage_ModNumberActors

// @f4 0x140dec080  bspathfinding/MovementDefines.h:163
namespace ns_Movement_MaxSpeeds_ModifyRotationSpeeds {
struct MaxSpeeds;

struct MaxSpeeds
{
    uint8_t pad0[0x40u];
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
    void ModifyRotationSpeeds(float apArg2);
};


void MaxSpeeds::ModifyRotationSpeeds(float afMultiplierC)
{
    if (afMultiplierC >= 0.0f)
    {
        float value;
        value = afMultiplierC * m44;
        (&m40)[0] = afMultiplierC * ((&m40)[0]);
        (&m44)[0] = value;
        m48 = afMultiplierC * m48;
        (&m4c)[0] = (afMultiplierC * (m4c));
        m50 = afMultiplierC * (m50);
        (&m54)[0] = afMultiplierC * (&m54)[0];
        m58 = afMultiplierC * m58;
        (&m5c)[0] = afMultiplierC * (&m5c)[0];
        m60 = afMultiplierC * m60;
        (&m64)[0] = afMultiplierC * (&m64)[0];
        (&m68)[0] = afMultiplierC * m68;
        m6c = afMultiplierC * (&m6c)[0];
    }
}
}   // namespace ns_Movement_MaxSpeeds_ModifyRotationSpeeds

// @f4 0x140dec1b0  bspathfinding/MovementDefines.h:132
namespace ns_Movement_MaxSpeeds_ModifyTranslationSpeeds {
struct MaxSpeeds;

struct MaxSpeeds
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
    void ModifyTranslationSpeeds(float apArg2);
};

void MaxSpeeds::ModifyTranslationSpeeds(float afMultiplier)
{
    if (afMultiplier >= 0.0f)
    {
        float value;
        value = afMultiplier * m4;
        (&m0)[0] = afMultiplier * ((&m0)[0]);
        (&m4)[0] = value;
        m8 = afMultiplier * m8;
        (&mc)[0] = (afMultiplier * (mc));
        m10 = afMultiplier * m10;
        m14 = afMultiplier * (&m14)[0];
        m18 = afMultiplier * m18;
        (&m1c)[0] = afMultiplier * (&m1c)[0];
        m20 = afMultiplier * m20;
        (&m24)[0] = (&m24)[0] * afMultiplier;
        m28 = afMultiplier * m28;
        (&m2c)[0] = afMultiplier * (&m2c)[0];
        m30 = afMultiplier * m30;
        (&m34)[0] = afMultiplier * (&m34)[0];
        m38 = afMultiplier * m38;
        m3c = afMultiplier * (&m3c)[0];
    }
}
}   // namespace ns_Movement_MaxSpeeds_ModifyTranslationSpeeds

// @f4 0x140dec290  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSMovementDataChangedEvent {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSMovementDataChangedEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSMovementDataChangedEvent

// @f4 0x140dec2c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSSubGraphActivationUpdate {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSSubGraphActivationUpdate*));
}
}   // namespace ns_BSTArray_MoveItems_BSSubGraphActivationUpdate

// @f4 0x140dec2f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_ActorItemEquipped {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorItemEquipped_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActorItemEquipped_Event*));
}
}   // namespace ns_BSTArray_MoveItems_ActorItemEquipped

// @f4 0x140dec320  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorKill_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActorKill_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec350  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAssaultCrime_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkAssaultCrime_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec380  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_AttachReference {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAttachReference_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkAttachReference_Event*));
}
}   // namespace ns_BSTArray_MoveItems_AttachReference

// @f4 0x140dec3b0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_DisarmedEvent {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDisarmedEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkDisarmedEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_DisarmedEvent

// @f4 0x140dec3e0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_FactionRankChange {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFactionRankChange_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkFactionRankChange_Event*));
}
}   // namespace ns_BSTArray_MoveItems_FactionRankChange

// @f4 0x140dec410  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_GrandTheftHorse {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGrandTheftHorse_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkGrandTheftHorse_Event*));
}
}   // namespace ns_BSTArray_MoveItems_GrandTheftHorse

// @f4 0x140dec440  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMurderCrime_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkMurderCrime_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec470  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_bhkCharacterMoveFinishEvent {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBhkCharacterMoveFinishEvent*));
}
}   // namespace ns_BSTArray_MoveItems_bhkCharacterMoveFinishEvent

// @f4 0x140dec4a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_bhkCharacterStateChangeEvent {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBhkCharacterStateChangeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_bhkCharacterStateChangeEvent

// @f4 0x140dec4d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_MoveItems {
class ScrapHeap;


// A scrap-heap array of 8-byte items.
struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    void BSTArray_Actor_BSScrapArrayAllocator_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// Moves count items from srcIndex to destIndex.
void Array::BSTArray_Actor_BSScrapArrayAllocator_MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8);
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_MoveItems

// @f4 0x140dec500  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x140dec530  bscore/BSTArray.inl:1478
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_MoveItems {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize10(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_MoveItems

// @f4 0x140dec570  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTFreeListElem()
{
}

// @f4 0x140dec580  bscore/bstevent.h:207
namespace ns_BSTEventSource_BGSFootstepEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BGSFootstepEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BGSFootstepEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_Notify

// @f4 0x140dec880  bscore/bstevent.h:207
namespace ns_BSTEventSource_ActorItemEquipped_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorItemEquipped_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorItemEquipped_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_Notify

// @f4 0x140decb80  bscore/bstevent.h:207
namespace ns_BSTEventSource_ActorKill_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorKill_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorKill_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorKill_Event_Notify

// @f4 0x140dece80  bscore/bstevent.h:207
namespace ns_BSTEventSource_AssaultCrime_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AssaultCrime_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AssaultCrime_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_Notify

// @f4 0x140ded180  bscore/bstevent.h:207
namespace ns_BSTEventSource_AttachReference_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AttachReference_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AttachReference_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AttachReference_Event_Notify

// @f4 0x140ded480  bscore/bstevent.h:207
namespace ns_BSTEventSource_DisarmedEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DisarmedEvent_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DisarmedEvent_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_Notify

// @f4 0x140ded780  bscore/bstevent.h:207
namespace ns_BSTEventSource_FactionRankChange_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_FactionRankChange_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_FactionRankChange_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_Notify

// @f4 0x140deda80  bscore/bstevent.h:207
namespace ns_BSTEventSource_GrandTheftHorse_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_GrandTheftHorse_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_GrandTheftHorse_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_Notify

// @f4 0x140dedd80  bscore/bstevent.h:207
namespace ns_BSTEventSource_MurderCrime_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MurderCrime_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MurderCrime_Event_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_Notify

// @f4 0x140dee080  bscore/bstevent.h:207
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify

// @f4 0x140dee380  bscore/bstevent.h:207
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_Notify

// @f4 0x140dee680  bscore/bstevent.h:207
namespace ns_BSTEventSource_PlayerCommandTypeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerCommandTypeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerCommandTypeEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_Notify

// @f4 0x140dee980  bscore/bstevent.h:207
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_bhkCharacterStateChangeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_bhkCharacterStateChangeEvent_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_Notify

// @f4 0x140deece0  game/ai/Actor.h:1016
namespace ns_Actor_PayFine {
class Actor;

// src: RTTI (slot 220 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_PayFine(Actor* object)
{
}
}   // namespace ns_Actor_PayFine

// @f4 0x140deecf0  bsanimation/BSAnimationGraphChannel.h:119
// External helper: reads a flag out of the object in the fourth argument.
void ActorWantBlockChannel_Actor_int_operator_call(void* a1, void* a2, bool a3, void* a4, int* out);

// The animation data channel layout this function needs: a pair of embedded objects, a cached
// result dword and an actor pointer.
struct Channel {
    void* unk00;
    void* unk08;
    void* unk10;
    int   result;
    void* actor;
};

int BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWantBlockChannel(Channel* self, bool b)
{
    int value;
    ActorWantBlockChannel_Actor_int_operator_call(&self->actor, &self->unk10, b, self->actor, &value);
    return self->result = value;
}

// @f4 0x140deed30  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel {
extern "C" void ActorCCNormDotUpChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorCCNormDotUpChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel

// @f4 0x140deed80  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorDirectionChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    float result;
    ActorDirectionChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionChannel

// @f4 0x140deedd0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionDegreesChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorDirectionDegreesChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionDegreesChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    float result;
    ActorDirectionDegreesChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorDirectionDegreesChannel

// @f4 0x140deee20  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorLeftWeaponSpeedChannel {
extern "C" void ActorLeftWeaponSpeedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorLeftWeaponSpeedChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorLeftWeaponSpeedChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorLeftWeaponSpeedChannel

// @f4 0x140deee70  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchChannel {
extern "C" void ActorPitchChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorPitchChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchChannel

// @f4 0x140deeec0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchDeltaChannel {
extern "C" void ActorPitchDeltaChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchDeltaChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorPitchDeltaChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorPitchDeltaChannel

// @f4 0x140deef10  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorRollChannel {
extern "C" void ActorRollChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorRollChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorRollChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorRollChannel

// @f4 0x140deef60  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorSpeedChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    float result;
    ActorSpeedChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedChannel

// @f4 0x140deefb0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedSmoothedChannel {
struct Val { float v; };
struct Smoother
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x28];         // 0x20
    void* source;           // 0x48
};

void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* sub, void* state, uint8_t flag, void* source, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedSmoothedChannel(Smoother* self, uint8_t abAllowEventQueuesC)
{
    Val r;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(self->sub, self->state, abAllowEventQueuesC, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorSpeedSmoothedChannel

// @f4 0x140def000  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTimeDeltaChannel {
extern "C" void ActorTimeDeltaChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTimeDeltaChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorTimeDeltaChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTimeDeltaChannel

// @f4 0x140def050  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorTurnDeltaChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    float result;
    ActorTurnDeltaChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaChannel

// @f4 0x140def0a0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaSmoothedChannel {
struct Val { float v; };
struct Smoother
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x20];         // 0x20
    void* source;           // 0x40
};

void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* sub, void* state, uint8_t flag, void* source, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaSmoothedChannel(Smoother* self, uint8_t abAllowEventQueuesC)
{
    Val r;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(self->sub, self->state, abAllowEventQueuesC, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorTurnDeltaSmoothedChannel

// @f4 0x140def0f0  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWeaponSpeedChannel {
extern "C" void ActorWeaponSpeedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWeaponSpeedChannel(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCNormDotUpChannel_Struct* self, uint8_t abAllowEventQueuesC)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorWeaponSpeedChannel_Actor_float_operator_call(&self->unk20, &self->unk10, abAllowEventQueuesC, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorWeaponSpeedChannel

// @f4 0x140def140  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCOnStairsChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorCCOnStairsChannel_Actor_bool_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCOnStairsChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    uint8_t result;
    ActorCCOnStairsChannel_Actor_bool_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCOnStairsChannel

// @f4 0x140def180  bsanimation/BSAnimationGraphChannel.h:119
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCSuportChannel {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorCCSuportChannel_Actor_bool_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCSuportChannel(Object* object, uint8_t abAllowEventQueuesC)
{
    uint8_t result;
    ActorCCSuportChannel_Actor_bool_operator_call(&object->unknown020, &object->unknown010, abAllowEventQueuesC, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_ActorCCSuportChannel

// @f4 0x140def1c0  game/misc/ActorUtils.h:135
namespace ns_ActorUtils_ArmorRatingVisitor_PostProcess {
class TESObjectARMO;

struct ArmorList : BSScrapArrayAllocator, BSTArrayBase {
};

namespace ActorUtils {

// Visitor over an actor's worn armor.  src: RTTI (class name)
struct ArmorRatingVisitor {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ArmorList armors;

    void PostProcess(TESObjectARMO* armor);
};

// Appends the visited armor to the collected list.
void ArmorRatingVisitor::PostProcess(TESObjectARMO* apContainerObj)
{
    ArmorList& list = armors;
    uint32_t currentCapacity = list.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list);
    uint32_t index = list.AddUninitialized(functor, currentCapacity, sizeof(TESObjectARMO*));
    if (index != 0xFFFFFFFF)
        new (static_cast<TESObjectARMO**>(list.data) + index) TESObjectARMO*(apContainerObj);
}

}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_PostProcess

// @f4 0x140def2e0  shared/ai/ActorValue.h:197
namespace ns_ActorValue_QANIMATION_MULT {
struct Ret {
    char m_pad_0x0[0x30];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QANIMATION_MULT() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x30); }
}   // namespace ns_ActorValue_QANIMATION_MULT

// @f4 0x140def4f0  shared/ai/ActorValue.h:201
namespace ns_ActorValue_QBLINDNESS {
struct Ret {
    char m_pad_0x0[0x50];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLINDNESS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x50); }
}   // namespace ns_ActorValue_QBLINDNESS

// @f4 0x140def510  shared/ai/ActorValue.h:203
namespace ns_ActorValue_QBLOODY_MESS {
struct Ret {
    char m_pad_0x0[0x60];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLOODY_MESS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x60); }
}   // namespace ns_ActorValue_QBLOODY_MESS

// @f4 0x140def720  shared/ai/ActorValue.h:213
namespace ns_ActorValue_QDEAFNESS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotB0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[22];
}
}   // namespace ns_ActorValue_QDEAFNESS

// @f4 0x140defc90  bshavok/bhkCharacterController.h:614
namespace ns_bhkCharacterController_QIsSwimming {
uint32_t hknpCharacterContext_getState(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool bhkCharacterController_QIsSwimming(char* self)
{
    uint32_t result1 = hknpCharacterContext_getState((self + 0x2A0));
    bool value2 = result1 == 5;
    return value2;
}
}   // namespace ns_bhkCharacterController_QIsSwimming

// @f4 0x140defdb0  game/ai/Actor.h:2423
// Copies the current global value into the caller's output slot and returns that slot.
extern int BSUntypedPointerHandle_21_5_hNull;

int* Actor_QLastRiddenMount(void* self, int* out) {
    *out = BSUntypedPointerHandle_21_5_hNull;
    return out;
}

// @f4 0x140defdc0  game/dialogue/MenuTopic.h:117
namespace ns_MenuTopicManager_QLastSpeaker {
// MenuTopicManager_QLastSpeaker: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct MenuTopicManager {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t hLastSpeaker;  // 18

    Handle MenuTopicManager_QLastSpeaker();
};

Handle MenuTopicManager::MenuTopicManager_QLastSpeaker()
{
    return Handle(hLastSpeaker);
}
}   // namespace ns_MenuTopicManager_QLastSpeaker

// @f4 0x140defdd0  game/ai/detection/DetectionState.h:44
namespace ns_DetectionState_QLastVisibleLocation {
struct DetectionState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t Last360LOSLocation_z;
    uint8_t unk1C;
    void* QLastVisibleLocation();
};

void* DetectionState::QLastVisibleLocation() {
    return &unk1C;
}
}   // namespace ns_DetectionState_QLastVisibleLocation

// @f4 0x140defde0  shared/misc/GlobalFunc.h:605
namespace ns_FixedStrings_QLeftWeaponSpeed {
extern char FixedStrings_strLeftWeaponSpeed;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QLeftWeaponSpeed() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QLeftWeaponSpeed() const
{
    return &FixedStrings_strLeftWeaponSpeed;
}
}   // namespace ns_FixedStrings_QLeftWeaponSpeed

// @f4 0x140defdf0  bshavok/bhkCollisionFilter.h:92
namespace ns_CFilter_QLinkedGroup {
struct CFilter
{
    uint32_t CFilter_QLinkedGroup() const;

    uint32_t unkBits : 15; // 0x00
    uint32_t flag : 1;    // bit 15
};

// Returns flag bit 15.
uint32_t CFilter::CFilter_QLinkedGroup() const
{
    return flag;
}
}   // namespace ns_CFilter_QLinkedGroup

// @f4 0x140defe00  bspathfinding/MovementMessageWarpToLocation.h:72
namespace ns_MovementMessageWarpToLocation_QLocation {
struct MovementMessageWarpToLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* QLocation();
};

void* MovementMessageWarpToLocation::QLocation() {
    return &unk10;
}
}   // namespace ns_MovementMessageWarpToLocation_QLocation

// @f4 0x140defe10  shared/misc/GlobalFunc.h:646
namespace ns_FixedStrings_QLookAtOutOfRange {
extern char FixedStrings_strLookAtOutOfRange;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QLookAtOutOfRange() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QLookAtOutOfRange() const
{
    return &FixedStrings_strLookAtOutOfRange;
}
}   // namespace ns_FixedStrings_QLookAtOutOfRange

// @f4 0x140defe20  shared/ai/ActorValue.h:235
namespace ns_ActorValue_QMOVEMENT_NOISE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot160() {
    return BSTSingletonImplicit_ActorValue_QInstance()[44];
}
}   // namespace ns_ActorValue_QMOVEMENT_NOISE_MULT

// @f4 0x140df00d0  shared/ai/ActorValue.h:258
namespace ns_ActorValue_QROTATION_SPEED_CONDITION {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot210() {
    return BSTSingletonImplicit_ActorValue_QInstance()[66];
}
}   // namespace ns_ActorValue_QROTATION_SPEED_CONDITION

// @f4 0x140df0180  shared/ai/ActorValue.h:261
namespace ns_ActorValue_QSNEAK {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot228() {
    return BSTSingletonImplicit_ActorValue_QInstance()[69];
}
}   // namespace ns_ActorValue_QSNEAK

// @f4 0x140df01a0  shared/ai/ActorValue.h:264
namespace ns_ActorValue_QSTAMINA {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot240() {
    return BSTSingletonImplicit_ActorValue_QInstance()[72];
}
}   // namespace ns_ActorValue_QSTAMINA

// @f4 0x140df01c0  shared/ai/ActorValue.h:266
namespace ns_ActorValue_QSUSPICIOUS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot250() {
    return BSTSingletonImplicit_ActorValue_QInstance()[74];
}
}   // namespace ns_ActorValue_QSUSPICIOUS

// @f4 0x140df0260  game/ai/Actor.h:1927
namespace ns_Actor_QSpeakingDone {
// Whether the actor is done speaking: bit 0x20 of its flags is clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    Integral flags;   // 00
};

// src: RTTI (Actor), niFlags after CommonLibF4 Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool QSpeakingDone() const;   // src: CommonLibF4 Actor.h (Actor slot 111; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x2C8];
    NiTFlags<uint32_t, Actor> niFlags;   // 2D0
};

bool Actor::QSpeakingDone() const
{
    return !static_cast<bool>((niFlags.flags >> 5) & 1);
}
}   // namespace ns_Actor_QSpeakingDone

// @f4 0x140df0270  game/ai/PlayerCharacter.h:1366
namespace ns_PlayerCharacter_QSpeechChallengeReward {
class PlayerCharacter;
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0xE01; its real name is not known yet).
uint8_t PlayerCharacter_QSpeechChallengeReward(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xE01) & 0x10) != 0;
}
}   // namespace ns_PlayerCharacter_QSpeechChallengeReward

// @f4 0x140df0280  shared/misc/GlobalFunc.h:626
namespace ns_FixedStrings_QStaggerMagnitude {
extern char FixedStrings_strStaggerMagnitude;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QStaggerMagnitude() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QStaggerMagnitude() const
{
    return &FixedStrings_strStaggerMagnitude;
}
}   // namespace ns_FixedStrings_QStaggerMagnitude

// @f4 0x140df0290  game/ai/Actor.h:1197
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x440; its real name is not known yet).
uint8_t Actor_QStartSceneInfoRun(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x440) & 0x40) != 0;
}

// @f4 0x140df02a0  bsanimation/BSAnimationGraphEvent.h:62
struct BSTransformDeltaEvent {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
    void* QStartTransform();
};

void* BSTransformDeltaEvent::QStartTransform() {
    return &unk40;
}

// @f4 0x140df02b0  bspathfinding/MovementMessageSetStaticPath.h:50
namespace ns_MovementMessageSetStaticPath_QStaticPath {
struct MovementMessageSetStaticPath {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t bStaticPath;
    unsigned int QStaticPath();
};

unsigned int MovementMessageSetStaticPath::QStaticPath() {
    return bStaticPath;
}
}   // namespace ns_MovementMessageSetStaticPath_QStaticPath

// @f4 0x140df02c0  shared/tesforms/character/TESFaction.h:442
float TESFaction_QStealCrimeGoldMult(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}

// @f4 0x140df02d0  bshavok/bhkWorld.h:542

extern float bhkWorld_fStepTimeS;

float bhkWorld::QStepTime()
{
    return bhkWorld_fStepTimeS;
}


// @f4 0x140df02e0  shared/tesforms/character/CreatureSounds.h:54
namespace ns_CreatureSounds_QStopLoopWhenUnconscious {
struct CreatureSounds {
    uint64_t ConsciousLoopsA_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t StopLoopWhenUnconscious;
    unsigned int QStopLoopWhenUnconscious();
};

unsigned int CreatureSounds::QStopLoopWhenUnconscious() {
    return StopLoopWhenUnconscious;
}
}   // namespace ns_CreatureSounds_QStopLoopWhenUnconscious

// @f4 0x140df02f0  shared/tesforms/character/TESTopicInfo.h:457
struct TESTopicInfo {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pParentTopic;
    uint64_t pResetGlobal;
    uint64_t pDataInfo;
    uint64_t objConditions;
    uint16_t iInfoIndex;
    uint8_t ucSubtitlePriority;
    unsigned int QSubtitlePriority();
};

unsigned int TESTopicInfo::QSubtitlePriority() {
    return ucSubtitlePriority;
}

// @f4 0x140df0300  game/dialogue/DialogueItem.h:78
struct DialogueItem {
    uint64_t lResponses_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pInfo;
    uint64_t pTopic;
    uint64_t pQuest;
    uint64_t pSpeaker;
    uint32_t CurrentResponse;
    uint16_t unk3C;
    uint8_t bSubtitle;
    unsigned int QSubtitleShown();
};

unsigned int DialogueItem::QSubtitleShown() {
    return bSubtitle;
}

// @f4 0x140df0310  bshavok/bhkCharacterController.inl:92
float bhkCharacterController_QSwimFloatHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x344);
}

// @f4 0x140df0320  shared/misc/GlobalFunc.h:647
namespace ns_FixedStrings_QSyncForwardState {
extern char FixedStrings_strSyncForwardState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncForwardState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncForwardState() const
{
    return &FixedStrings_strSyncForwardState;
}
}   // namespace ns_FixedStrings_QSyncForwardState

// @f4 0x140df0330  shared/misc/GlobalFunc.h:712
namespace ns_FixedStrings_QSyncJumpState {
extern char FixedStrings_strSyncJumpState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncJumpState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncJumpState() const
{
    return &FixedStrings_strSyncJumpState;
}
}   // namespace ns_FixedStrings_QSyncJumpState

// @f4 0x140df0340  shared/misc/GlobalFunc.h:595
namespace ns_FixedStrings_QSyncLocomotionState {
extern char FixedStrings_strSyncLocomotionState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncLocomotionState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncLocomotionState() const
{
    return &FixedStrings_strSyncLocomotionState;
}
}   // namespace ns_FixedStrings_QSyncLocomotionState

// @f4 0x140df0350  shared/misc/GlobalFunc.h:648
namespace ns_FixedStrings_QSyncSightedState {
extern char FixedStrings_strSyncSightedState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncSightedState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncSightedState() const
{
    return &FixedStrings_strSyncSightedState;
}
}   // namespace ns_FixedStrings_QSyncSightedState

// @f4 0x140df0360  shared/misc/GlobalFunc.h:649
namespace ns_FixedStrings_QSyncStrafeState {
extern char FixedStrings_strSyncStrafeState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncStrafeState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncStrafeState() const
{
    return &FixedStrings_strSyncStrafeState;
}
}   // namespace ns_FixedStrings_QSyncStrafeState

// @f4 0x140df0370  shared/misc/GlobalFunc.h:596
namespace ns_FixedStrings_QSyncTurnState {
extern char FixedStrings_strSyncTurnState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncTurnState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncTurnState() const
{
    return &FixedStrings_strSyncTurnState;
}
}   // namespace ns_FixedStrings_QSyncTurnState

// @f4 0x140df0380  bsmain/BSBoneMap.h:67
namespace ns_BSBoneMap_QTag {
extern char BSBoneMap_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSBoneMap_QTag() const;
};

const void* BGSProcedureRangeExecState::BSBoneMap_QTag() const
{
    return &BSBoneMap_TagS;
}
}   // namespace ns_BSBoneMap_QTag

// @f4 0x140df0390  shared/extradata/ExtraDataObjects.h:1989
namespace ns_ExtraCanTalkToPlayer_QTalkToPlayer {
struct ExtraCanTalkToPlayer {
    uint64_t unk00;
    uint64_t pNext;
    uint64_t unk10;
    uint8_t bTalk;
    unsigned int QTalkToPlayer();
};

unsigned int ExtraCanTalkToPlayer::QTalkToPlayer() {
    return bTalk;
}
}   // namespace ns_ExtraCanTalkToPlayer_QTalkToPlayer

// @f4 0x140df03a0  shared/pathfinding/searches/PathingRequestFlyAction.h:214
namespace ns_PathingRequestFlyAction_QTargetCollisionGroup {
struct PathingRequestFlyAction {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    unsigned char bDisableCollisionChecks;
    unsigned char pad191;
    unsigned char pad192;
    unsigned char pad193;
    unsigned int uiTargetCollisionGroup;
    unsigned int QTargetCollisionGroup();
};

unsigned int PathingRequestFlyAction::QTargetCollisionGroup()
{
    return uiTargetCollisionGroup;
}
}   // namespace ns_PathingRequestFlyAction_QTargetCollisionGroup

// @f4 0x140df03b0  game/ai/RefrInteraction.h:76
namespace ns_RefrInteraction_QTargetHandle {
// RefrInteraction_QTargetHandle: returns the 32-bit handle at +0x14 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct RefrInteraction {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t hActor;  // 10
    uint32_t hTargetRefr;  // 14

    Handle RefrInteraction_QTargetHandle();
};

Handle RefrInteraction::RefrInteraction_QTargetHandle()
{
    return Handle(hTargetRefr);
}
}   // namespace ns_RefrInteraction_QTargetHandle

// @f4 0x140df03c0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem {
extern char BSTScatterTableKernel_deadbeef_BSTFreeListElem;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem() const
{
    return &BSTScatterTableKernel_deadbeef_BSTFreeListElem;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTFreeListElem

// @f4 0x140df03d0  shared/tesforms/character/BGSBodyPart.h:215
float BGSBodyPart_QTessellationFactor(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe0);
}

// @f4 0x140df03e0  bshavok/bhkCharacterController.h:456
int bhkCharacterStateChangeEvent::QTo() const
{
    return eToState;
}

// @f4 0x140df03f0  game/ai/Actor.cpp:14550
namespace ns_CalcEquippedWeightFunctor_QTotal {
// src: reasoned name - the owner of the float this accessor returns.
class CalcEquippedWeightFunctor
{
public:
    uint64_t pOwner;
    float fTotal;
public:
    float QTotal();
};

float CalcEquippedWeightFunctor::QTotal()
{
    return fTotal;
}
}   // namespace ns_CalcEquippedWeightFunctor_QTotal

// @f4 0x140df0400  game/ai/Actor.cpp:36460
namespace ns_GetClothingValueVisitor_QTotal {
struct GetClothingValueVisitor {
    float fTotal;
    float QTotal();
};

float GetClothingValueVisitor::QTotal() {
    return fTotal;
}
}   // namespace ns_GetClothingValueVisitor_QTotal

// @f4 0x140df0410  game/ai/AIProcess.h:1292
namespace ns_AIProcess_QTrackedDamage {
class MiddleLowProcessData;
class ActorPackageData;
class TESObjectREFR;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow; void* f08; void* f10; void* f18; void* f20;
    ActorPackageData* CurrentPackage_pData; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    TESObjectREFR* GenericLocationsList_m_item; void* f80; void* f88; void* f90; void* f98;
    float fTrackedDamage;
    float QTrackedDamage();
};

// src: reasoned — float getter at offset 0xa0
float AIProcess::QTrackedDamage()
{
    return fTrackedDamage;
}
}   // namespace ns_AIProcess_QTrackedDamage

// @f4 0x140df0420  game/ai/PlayerCharacter.h:1837
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0xDFC; its real name is not known yet).
uint8_t PlayerCharacter_QTravelUseDoor(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xDFC) & 0x4) != 0;
}

// @f4 0x140df0430  shared/tesforms/character/TESFaction.h:428
namespace ns_TESFaction_QTrespassCrimeGold {
// TESFaction_QTrespassCrimeGold: returns the 16-bit value at +0x96.
// src: reasoned (name unknown)
struct TESFaction {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t strFullName;  // 28
    uint64_t unk30;  // 30
    uint64_t m_reactionList_m_item;  // 38
    uint64_t m_reactionList_m_pkNext;  // 40
    uint64_t unk48;  // 48
    uint64_t pCrimeGoldMap;  // 50
    uint64_t unk58;  // 58
    uint64_t CrimeData_pFactionJailMarker;  // 60
    uint64_t CrimeData_pFactionWaitMarker;  // 68
    uint64_t CrimeData_pFactionStolenContainer;  // 70
    uint64_t CrimeData_pFactionPlayerInventoryContainer;  // 78
    uint64_t CrimeData_pCrimeGroup;  // 80
    uint64_t CrimeData_pJailOutfit;  // 88
    uint32_t unk90;  // 90
    uint16_t CrimeData_Crimevalues_iAssaultCrimeGold;  // 94
    uint16_t CrimeData_Crimevalues_iTrespassCrimeGold;  // 96

    uint16_t TESFaction_QTrespassCrimeGold();
};

uint16_t TESFaction::TESFaction_QTrespassCrimeGold()
{
    return CrimeData_Crimevalues_iTrespassCrimeGold;
}
}   // namespace ns_TESFaction_QTrespassCrimeGold

// @f4 0x140df0440  shared/misc/GlobalFunc.h:622
namespace ns_FixedStrings_QTweenPosition {
extern char FixedStrings_strTweenPosition;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QTweenPosition() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QTweenPosition() const
{
    return &FixedStrings_strTweenPosition;
}
}   // namespace ns_FixedStrings_QTweenPosition

// @f4 0x140df0450  shared/misc/GlobalFunc.h:623
namespace ns_FixedStrings_QTweenRotation {
extern char FixedStrings_strTweenRotation;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QTweenRotation() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QTweenRotation() const
{
    return &FixedStrings_strTweenRotation;
}
}   // namespace ns_FixedStrings_QTweenRotation

// @f4 0x140df0460  shared/tesforms/character/TESRace.h:536
namespace ns_TESRace_QUseLowPriorityPushable {
struct TESRace {
    char m_pad_0x0[0x1d8];
    unsigned Data_uiFlags2;
    unsigned QUseLowPriorityPushable();
};

unsigned TESRace::QUseLowPriorityPushable() { return (Data_uiFlags2 >> 21) & 1; }
}   // namespace ns_TESRace_QUseLowPriorityPushable

// @f4 0x140df0470  shared/tesforms/character/TESRace.h:531
namespace ns_TESRace_QUseOptimalSpeeds {
struct TESRace {
    char m_pad_0x0[0x1d8];
    unsigned Data_uiFlags2;
    unsigned QUseOptimalSpeeds();
};

unsigned TESRace::QUseOptimalSpeeds() { return (Data_uiFlags2 >> 17) & 1; }
}   // namespace ns_TESRace_QUseOptimalSpeeds

// @f4 0x140df0480  shared/tesforms/character/TESRace.h:543
namespace ns_TESRace_QUseVelocityObstacles {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1D8By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[118]) & 0x1;
}
}   // namespace ns_TESRace_QUseVelocityObstacles

// @f4 0x140df0490  shared/formcomponents/TESForm.h:516
// An object with a 32-bit flag word at +0x10 (its earlier fields are not known here).
struct FlagMaskObject
{
	void* unk00;
	void* unk08;
	unsigned int m_flags;  // 10

	bool TESForm_QUsedAsMovingPlatform() const;
};

// Tests flag bit 11.
bool FlagMaskObject::TESForm_QUsedAsMovingPlatform() const
{
	return (m_flags & 0x800) > 0;
}

// @f4 0x140df04a0  shared/tesforms/character/TESRace.h:525
struct TESRace {
    char m_pad_0x0[0x1d8];
    unsigned Data_uiFlags2;
    unsigned QUsesLargeActorPathing();
};

unsigned TESRace::QUsesLargeActorPathing() { return (Data_uiFlags2 >> 11) & 1; }

// @f4 0x140df04b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSTFreeListElem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSTFreeListElem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSTFreeListElem

// @f4 0x140df04c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_bhkNPCollisionObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_bhkNPCollisionObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_bhkNPCollisionObject

// @f4 0x140df04d0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSResponse {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSResponse(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSResponse

// @f4 0x140df04e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_IHandlerFunctor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_IHandlerFunctor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_IHandlerFunctor

// @f4 0x140df04f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSTFreeListElem {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSTFreeListElem(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSTFreeListElem

// @f4 0x140df0500  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_bhkNPCollisionObject {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_bhkNPCollisionObject(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_bhkNPCollisionObject

// @f4 0x140df0510  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSResponse {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSResponse(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSResponse

// @f4 0x140df0520  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_IHandlerFunctor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_IHandlerFunctor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_IHandlerFunctor

// @f4 0x140df0530  shared/havok/BGSZoneTargetListener.h:98
struct TargetEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
    void* QVelocityAtHit();
};

void* TargetEntry::QVelocityAtHit() {
    return &unk30;
}

// @f4 0x140df0540  bshavok/bhkCharacterController.inl:98
namespace ns_bhkCharacterController_QVelocityTime {
struct bhkCharacterController {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300;
    float fVelocityTime;
    float QVelocityTime();
};

// src: reasoned - field accessor at offset 0x308
float bhkCharacterController::QVelocityTime()
{
    return fVelocityTime;
}
}   // namespace ns_bhkCharacterController_QVelocityTime

// @f4 0x140df0550  shared/misc/GlobalFunc.h:635
namespace ns_FixedStrings_QVelocityZ {
extern char FixedStrings_strVelocityZ;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QVelocityZ() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QVelocityZ() const
{
    return &FixedStrings_strVelocityZ;
}
}   // namespace ns_FixedStrings_QVelocityZ

// @f4 0x140df0560  shared/tesforms/character/TESFaction.h:357
namespace ns_TESFaction_QVendorBuysNonStolen {
// movzx eax, byte ptr [rcx + 0xb2]. // src: reasoned name

unsigned char TESFaction_QVendorBuysNonStolen(void* self, void* a2)
{
    return *(unsigned char *)&((fields::TESFaction *)self)->VendorData_VendorValues_bBuysNonStolen;
}
}   // namespace ns_TESFaction_QVendorBuysNonStolen

// @f4 0x140df0570  shared/tesforms/character/TESFaction.h:355
// movzx eax, byte ptr [rcx + 0xb0]. // src: reasoned name

unsigned char TESFaction_QVendorBuysStolen(void* self, void* a2)
{
    return *(unsigned char *)&((fields::TESFaction *)self)->VendorData_VendorValues_bBuysStolen;
}

// @f4 0x140df0580  shared/tesforms/character/TESFaction.h:369
namespace ns_TESFaction_QVendorNotBuySell {
// movzx eax, byte ptr [rcx + 0xb1]. // src: reasoned name

unsigned char TESFaction_QVendorNotBuySell(void* self, void* a2)
{
    return *(unsigned char *)&((fields::TESFaction *)self)->VendorData_VendorValues_bNotBuySell;
}
}   // namespace ns_TESFaction_QVendorNotBuySell

// @f4 0x140df0590  shared/ai/ActorValue.h:273
namespace ns_ActorValue_QWATER_WALKING {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot288() {
    return BSTSingletonImplicit_ActorValue_QInstance()[81];
}
}   // namespace ns_ActorValue_QWATER_WALKING

// @f4 0x140df05b0  shared/ai/ActorValue.h:275
namespace ns_ActorValue_QWEAP_RELOAD_SPEED_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot298() {
    return BSTSingletonImplicit_ActorValue_QInstance()[83];
}
}   // namespace ns_ActorValue_QWEAP_RELOAD_SPEED_MULT

// @f4 0x140df0630  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSMovementDataChangedEvent_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_BSMovementDataChangedEvent_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_RegisterSink

// @f4 0x140df07e0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSSubGraphActivationUpdate_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_RegisterSink

// @f4 0x140df0990  bscore/bstevent.h:131
namespace ns_BSTEventSource_ActorItemEquipped_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorItemEquipped_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_RegisterSink

// @f4 0x140df0b40  bscore/bstevent.h:131
namespace ns_BSTEventSource_ActorKill_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorKill_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorKill_Event_RegisterSink

// @f4 0x140df0cf0  bscore/bstevent.h:131
namespace ns_BSTEventSource_AssaultCrime_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AssaultCrime_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_RegisterSink

// @f4 0x140df0ea0  bscore/bstevent.h:131
namespace ns_BSTEventSource_AttachReference_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AttachReference_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AttachReference_Event_RegisterSink

// @f4 0x140df1050  bscore/bstevent.h:131
namespace ns_BSTEventSource_DisarmedEvent_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DisarmedEvent_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_RegisterSink

// @f4 0x140df1200  bscore/bstevent.h:131
namespace ns_BSTEventSource_FactionRankChange_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FactionRankChange_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_RegisterSink

// @f4 0x140df13b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_GrandTheftHorse_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_GrandTheftHorse_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_RegisterSink

// @f4 0x140df1560  bscore/bstevent.h:131
namespace ns_BSTEventSource_MurderCrime_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MurderCrime_Event_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_RegisterSink

// @f4 0x140df1710  bscore/bstevent.h:131
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink

// @f4 0x140df18c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink

// @f4 0x140df1a70  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTFreeListElem {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_Actor_3(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_BSTFreeListElem(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x198);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x10;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x198) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_Actor_3(self, *reinterpret_cast<void**>(base + 0x198), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTFreeListElem

// @f4 0x140df1b20  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSResponse {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_Actor_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSResponse();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSResponse() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_Actor_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSResponse

// @f4 0x140df1c90  bssystem/BSTSmartPointer.h:428
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release(char* apPtr)
{
    if (apPtr != 0) {
        char* value1 = *reinterpret_cast<char**>(apPtr);
        uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(apPtr))[3](apPtr);
        if (result2 == 0) {
            char* value3 = *reinterpret_cast<char**>(apPtr);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(apPtr))[0](apPtr, 1);
        }
    }
}

// @f4 0x140df1ce0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Remove {
void BSTArray_Actor_BSScrapArrayAllocator_Remove(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (aiHowMany == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), aiIndex, aiIndex + aiHowMany, base->size - aiIndex - aiHowMany, 0x8);
        base->size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Remove

// @f4 0x140df1d50  bscore/BSTArray.inl:1040
void BSTArray_TESPackage_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}

// @f4 0x140df1dc0  bscore/BSTArray.inl:1040
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x10);
    entries->size -= count;
}

// @f4 0x140df1e40  bscore/BSTArray.inl:1076
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct IDLE_REPLAY_DELAY
{
    uint64_t pIdleForm;
    uint64_t unk08;
};

struct BSTArrayIterator
{
    explicit BSTArrayIterator(IDLE_REPLAY_DELAY* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    IDLE_REPLAY_DELAY* ptr;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    IDLE_REPLAY_DELAY* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    IDLE_REPLAY_DELAY* Data()
    {
        if (flags & 0x80000000)
            return (IDLE_REPLAY_DELAY*)&heapData;
        return heapData;
    }
    BSTArrayIterator BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere);
};

void BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove(SmallArray* self, uint32_t index, uint32_t count);

BSTArrayIterator SmallArray::BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator(Data() + index);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt

// @f4 0x140df1ed0  bscore/bsthashmap.h:228
namespace ns_BSTHashMapBase_RemoveAt_BSTFreeListElem {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls {
    uint8_t unk00[0x8];
    uint8_t unk08[0x198];
    void* ptr1a0;
};

extern "C" void BSTHashMapBase_RemoveAt_BSTFreeListElem(Cls* self, uint32_t* aKey, void* b)
{
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t local40;
    BSCRC32_GenerateCRC_2(&local40, *aKey, 0);
    void* local50 = b;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(rsi, *reinterpret_cast<void**>(rsi + 0x198), local40, aKey, &local50);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BSTFreeListElem

// @f4 0x140df1f30  bscore/BSTScatterTable.h:681
namespace ns_BSTScatterTableKernel_RemoveAt_BSTFreeListElem {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_BSTFreeListElem(Arg* a, Arg* apTable, Arg* auiHashValue, Arg* aKey, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(a, apTable, auiHashValue, aKey, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BSTFreeListElem

// @f4 0x140df1f60  bscore/BSTScatterTable.h:1150
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSTFreeListElem {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl_BSTFreeListElem(void* table, const uint32_t* aKey, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x198);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTFreeListElem(table, entries, hash, aKey, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSTFreeListElem

// @f4 0x140df1fc0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSMovementDataChangedEvent {
void BSTArray_RemoveFast_BSMovementDataChangedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSMovementDataChangedEvent

// @f4 0x140df2020  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSSubGraphActivationUpdate {
void BSTArray_RemoveFast_BSSubGraphActivationUpdate(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSSubGraphActivationUpdate

// @f4 0x140df2080  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ActorItemEquipped {
void BSTArray_RemoveFast_ActorItemEquipped(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ActorItemEquipped

// @f4 0x140df20e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140df2140  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_AssaultCrime {
void BSTArray_RemoveFast_AssaultCrime(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_AssaultCrime

// @f4 0x140df21a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_AttachReference {
void BSTArray_RemoveFast_AttachReference(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_AttachReference

// @f4 0x140df2200  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_DisarmedEvent {
void BSTArray_RemoveFast_DisarmedEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_DisarmedEvent

// @f4 0x140df2260  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_FactionRankChange {
void BSTArray_RemoveFast_FactionRankChange(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_FactionRankChange

// @f4 0x140df22c0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_GrandTheftHorse {
void BSTArray_RemoveFast_GrandTheftHorse(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_GrandTheftHorse

// @f4 0x140df2320  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140df2380  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_bhkCharacterMoveFinishEvent {
void BSTArray_RemoveFast_bhkCharacterMoveFinishEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharacterMoveFinishEvent

// @f4 0x140df23e0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_bhkCharacterStateChangeEvent {
void BSTArray_RemoveFast_bhkCharacterStateChangeEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_bhkCharacterStateChangeEvent

// @f4 0x140df2440  bscore/BSTArray.inl:1121
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_BSTArrayIterator {

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>> DelayArray;
typedef BSTArrayIterator<IDLE_REPLAY_DELAY> DelayIterator;

template<>
// src: PC_PDB_2019 0x140df2440
DelayIterator DelayArray::RemoveFast(DelayIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(IDLE_REPLAY_DELAY));
    --size;
    return DelayIterator(*this, index);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_BSTArrayIterator

// @f4 0x140df2500  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}

// @f4 0x140df2560  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140df25e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSFixedString_float {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BSFixedString_float(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSFixedString_float

// @f4 0x140df2660  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_Actor {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_NiPointer_Actor(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_Actor

// @f4 0x140df26e0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BGSBodyPartDefs {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSBodyPartDefs

// @f4 0x140df2780  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140df2810  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140df2960  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl {
class Actor;

class ActorWantBlockChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl

// @f4 0x140df2970  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorCCNormDotUpChannel {
class Actor;

class ActorCCNormDotUpChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorCCNormDotUpChannel(BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorCCNormDotUpChannel

// @f4 0x140df2980  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl();
};

void ActorDirectionChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl()
{
    ActorDirectionChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl

// @f4 0x140df2990  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel();
};

void ActorDirectionDegreesChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel()
{
    ActorDirectionDegreesChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorDirectionDegreesChannel

// @f4 0x140df29a0  bsanimation/BSAnimationGraphChannel.h:126
class Actor;

class ActorLeftWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorLeftWeaponSpeedChannel(BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>* object)
{
}

// @f4 0x140df29b0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl {
class Actor;

class ActorPitchChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl

// @f4 0x140df29c0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorPitchDeltaChannel {
class Actor;

class ActorPitchDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorPitchDeltaChannel(BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorPitchDeltaChannel

// @f4 0x140df29d0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl {
class Actor;

class ActorRollChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl

// @f4 0x140df29e0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl();
};

void ActorSpeedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl()
{
    ActorSpeedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl

// @f4 0x140df29f0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x27];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel();
};

void ActorSpeedSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel()
{
    ActorSpeedSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorSpeedSmoothedChannel

// @f4 0x140df2a00  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl {
class Actor;

class ActorTimeDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl

// @f4 0x140df2a10  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl();
};

void ActorTurnDeltaChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl()
{
    ActorTurnDeltaChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl

// @f4 0x140df2a20  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorTurnDeltaSmoothedChannel

// @f4 0x140df2a30  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorWeaponSpeedChannel {
class Actor;

class ActorWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_ActorWeaponSpeedChannel(BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_ActorWeaponSpeedChannel

// @f4 0x140df2a40  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl {
class Actor;

class ActorCCOnStairsChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl

// @f4 0x140df2a50  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl {
class Actor;

class ActorCCSuportChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl

// @f4 0x140df2a60  game/ai/combat/CombatEvent.h:92
namespace ns_CombatQueuedEventT_CombatAnimationEvent_SendEvent {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void CombatEventSource_NotifyInternal_CombatAnimationEvent_Actor_2(unsigned __int64, void*);
void CombatQueuedEventT_CombatAnimationEvent_SendEvent(Obj* self, unsigned __int64 arSource) { CombatEventSource_NotifyInternal_CombatAnimationEvent_Actor_2(arSource, self->m_arr); }
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_SendEvent

// @f4 0x140df2a70  game/ai/Actor.h:1015
namespace ns_Actor_ServePrisonTime {
class Actor;

// src: RTTI (slot 219 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_ServePrisonTime(Actor* object)
{
}
}   // namespace ns_Actor_ServePrisonTime

// @f4 0x140df2a80  bshavok/bhkCharacterController.h:201
namespace ns_bhkCharacterControllerCinfo_SetAcrobatics {
struct bhkCharacterControllerCinfo {
    void* f000; void* f008; void* f010; void* f018;
    float fAcrobatics;
    void SetAcrobatics(float value);
};

// src: reasoned - field accessor at offset 0x20
void bhkCharacterControllerCinfo::SetAcrobatics(float afValue)
{
    fAcrobatics = afValue;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetAcrobatics

// @f4 0x140df2a90  bspathfinding/BSPathingRequest.h:150
namespace ns_BSPathingRequest_SetActorFloatHeight {
struct BSPathingRequest {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0;
    float ActorAttributes_fFloatHeight;
    void SetActorFloatHeight(float value);
};

// src: reasoned - field accessor at offset 0xc8
void BSPathingRequest::SetActorFloatHeight(float afFloatHeight)
{
    ActorAttributes_fFloatHeight = afFloatHeight;
}
}   // namespace ns_BSPathingRequest_SetActorFloatHeight

// @f4 0x140df2aa0  game/ai/Actor.h:728
namespace ns_Actor_SetActorGuard {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000000(uint32_t* fields, bool abGuard) {
    if (abGuard) {
        fields[180] |= 0x40000000;
    } else {
        fields[180] &= ~0x40000000;
    }
}
}   // namespace ns_Actor_SetActorGuard

// @f4 0x140df2ac0  bspathfinding/BSPathingRequest.h:147
namespace ns_BSPathingRequest_SetActorHeight {
struct BSPathingRequest {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; int f0c0;
    float ActorAttributes_fHeight;
    void SetActorHeight(float value);
};

// src: reasoned - field accessor at offset 0xc4
void BSPathingRequest::SetActorHeight(float aHeight)
{
    ActorAttributes_fHeight = aHeight;
}
}   // namespace ns_BSPathingRequest_SetActorHeight

// @f4 0x140df2ad0  game/ai/combat/HitData.h:192
// Stores the 32-bit value pointed at by src into the object's field at offset 0x40.
void HitData_SetAggressor(int* dest, const int* src)
{
    dest[16] = *src;
}

// @f4 0x140df2ae0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct SpellItem;  // SpellItem

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>
struct SpellItemPtrArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SpellItemPtrArraySmall8::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, sizeof(SpellItem*));
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x140df2b20  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSAnimationGraphChannel {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSAnimationGraphChannel(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSAnimationGraphChannel(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSAnimationGraphChannel

// @f4 0x140df2bb0  shared/tesforms/character/TESIdleForm.h:157
namespace ns_TESIdleForm_SetAnimEventName {
// The engine's interned string type; the constructor owns one reference.
// src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
};

// The object that stores an interned name at +0x50.  src: reasoned name
struct TESIdleForm {
    char pad00[0x50];
    BSFixedString AnimEventName;   // +0x50
    void SetAnimEventName(const char* text);
};

extern "C" void BSFixedString_operator_assign_2(BSFixedString* target, const BSFixedString& source);

// Interns the caller's text and stores it into the object's name slot.
// src: reasoned name
void TESIdleForm::SetAnimEventName(const char* apName)
{
    BSFixedString_operator_assign_2(&AnimEventName, BSFixedString(apName));
}
}   // namespace ns_TESIdleForm_SetAnimEventName

// @f4 0x140df2be0  shared/tesforms/character/TESIdleForm.h:162
namespace ns_TESIdleForm_SetAnimFileName {
char* BSFixedString_ctor_char(uint64_t*);
void BSFixedString_operator_assign_2(char*, char*);
void BSFixedString_dtor(uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TESIdleForm_SetAnimFileName(char* self)
{
    uint64_t out1;
    char* result1 = BSFixedString_ctor_char(&out1);
    BSFixedString_operator_assign_2((self + 0x58), result1);
    BSFixedString_dtor(&out1);
}
}   // namespace ns_TESIdleForm_SetAnimFileName

// @f4 0x140df2c30  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_Actor_3 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTFreeListElem(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Actor_3(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTFreeListElem(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_3

// @f4 0x140df2d80  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_Actor_4 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSResponse(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Actor_4(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSResponse(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_4

// @f4 0x140df2ed0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTFreeListElem_Actor_2 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem;
struct BSTScatterTableEntry;

class LocalBSTScatterTableBase;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_2(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_Actor(LocalBSTScatterTableBase* self, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem* const& value, NoOpPreviousValueFunctor& functor);
extern void BSTScatterTableBase_Rehash_BSTFreeListElem(LocalBSTScatterTableBase* self);

class LocalBSTScatterTableBase {
public:
    void BSTScatterTableBase_SetAtImpl_BSTFreeListElem(const uint32_t& aKey, RawMessageHandlerElem* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry* entries;
};

void LocalBSTScatterTableBase::BSTScatterTableBase_SetAtImpl_BSTFreeListElem(const uint32_t& aKey, RawMessageHandlerElem* const& aValue)
{
    const uint32_t hash = CalculateHash(aKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_Actor(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash_BSTFreeListElem(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTFreeListElem_Actor_2

// @f4 0x140df2f60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_Actor_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Actor_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSResponse(HashMap* map);

void BSTScatterTableBase_SetAtImpl_Actor_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Actor_2(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSResponse(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor_2

// @f4 0x140df3170  game/ai/Actor.h:1219
namespace ns_Actor_SetCannibal {
class Actor;

// src: RTTI (slot 224 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetCannibal(Actor* object)
{
}
}   // namespace ns_Actor_SetCannibal

// @f4 0x140df3180  game/ai/custompackages/FleePackage.h:57
namespace ns_FleePackage_SetCombatMode {
struct FleePackage {
    char m_pad[0xf9];
    unsigned char bCombatMode;
    void SetCombatMode(bool v);
};

void FleePackage::SetCombatMode(bool abCombatMode) { bCombatMode = abCombatMode; }
}   // namespace ns_FleePackage_SetCombatMode

// @f4 0x140df3190  game/ai/PlayerCharacter.h:1579
namespace ns_PlayerCharacter_SetCommandActorShouldRespond {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCharacter_SetCommandActorShouldRespond(char* self, bool abTalk)
{
    *((self + 0xE02)) &= 0xF7;
    uint8_t value1 = abTalk & 1;
    uint8_t value2 = value1 << 3;
    *((self + 0xE02)) |= value2;
}
}   // namespace ns_PlayerCharacter_SetCommandActorShouldRespond

// @f4 0x140df31b0  game/ai/PlayerCharacter.h:1187
// src: reasoned - float setter at 0xcd8
void PlayerCharacter_SetCommandTimer(void* self, float v)
{
    ((fields::PlayerCharacter *)self)->fCommandTimer = v;
}

// @f4 0x140df31c0  game/ai/custompackages/AlarmPackage.h:76
namespace ns_Crime_SetCrimeFaction {
class TESFaction;
struct Crime {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t pObjectStolen;
    uint64_t unk20;
    uint64_t pActorsknowofCrime_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pOwnership;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* pCrimeFaction;
    void SetCrimeFaction(TESFaction* value);
};

void Crime::SetCrimeFaction(TESFaction* apFaction) {
    pCrimeFaction = apFaction;
}
}   // namespace ns_Crime_SetCrimeFaction

// @f4 0x140df31d0  game/ai/custompackages/AlarmPackage.h:71
namespace ns_Crime_SetCrimeGoldAdded {
struct Crime
{
    int iRefCount;
    int ecrime;
    int hCrimetarget;
    int hCriminal;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int iNumberstolen;
    int unk24;
    int unk28;
    int unk2c;
    int pActorsknowofCrime_iAllocSize;
    int unk34;
    int pActorsknowofCrime_iSize;
    int unk3c;
    int unk40;
    int unk44;
    int iCrimeNumber;
    int unk4c;
    int iCrimeStamp;
    int fCrimeTimeStamp;
    int iCrimeGoldAdded;
    void SetCrimeGoldAdded(unsigned int value);
};
void Crime::SetCrimeGoldAdded(unsigned int aiAmount)
{
    iCrimeGoldAdded = aiAmount;
}
}   // namespace ns_Crime_SetCrimeGoldAdded

// @f4 0x140df31e0  game/ai/custompackages/TrespassPackage.h:61
namespace ns_TrespassPackage_SetCrimeNumber {
struct TrespassPackage {
    char m_pad[0xd8];
    int iCrimeNumber;
    void SetCrimeNumber(int v);
};

void TrespassPackage::SetCrimeNumber(int ainumb) { iCrimeNumber = ainumb; }
}   // namespace ns_TrespassPackage_SetCrimeNumber

// @f4 0x140df31f0  shared/tesforms/gameplay/TESScript.h:2464
extern __declspec(thread) uint64_t Script_pCrimeVictim;

void Script_SetCrimeVictim(uint64_t apform)
{
    Script_pCrimeVictim = apform;
}

// @f4 0x140df3210  game/ai/Actor.h:745
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x800;
    } else {
        fields[180] &= ~0x800;
    }
}

// @f4 0x140df3230  game/ai/Actor.h:2763
namespace ns_Actor_SetDelayUpdateScenegraph {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1(uint32_t* fields, bool abFlag) {
    if (abFlag) {
        fields[180] |= 0x1;
    } else {
        fields[180] &= ~0x1;
    }
}
}   // namespace ns_Actor_SetDelayUpdateScenegraph

// @f4 0x140df3250  game/ai/detection/DetectionDefs.h:85
namespace ns_DetectionLevels_SetDetectionLevels {
struct DetectionLevels {
    short sVisualLevel;
    short sSoundLevel;
    void SetDetectionLevels(short a, short b);
};

// src: reasoned — writes two 16-bit fields
void DetectionLevels::SetDetectionLevels(short aiVisualLevel, short aiSoundLevel)
{
    sVisualLevel = aiVisualLevel;
    sSoundLevel = aiSoundLevel;
}
}   // namespace ns_DetectionLevels_SetDetectionLevels

// @f4 0x140df3260  game/ai/detection/DetectionState.h:56
// A float kept as a one-member struct.
struct DetectionState_SetDetectionTime_Value
{
    float value;
};

// Reasoned: stores the value at 0x48.
struct DetectionState_SetDetectionTime_Object
{
    void DetectionState_SetDetectionTime(float value);

    uint8_t             unk00[0x48];
    DetectionState_SetDetectionTime_Value stored; // 0x48
};

void DetectionState_SetDetectionTime_Object::DetectionState_SetDetectionTime(float value)
{
    DetectionState_SetDetectionTime_Value v = { value };
    stored = v;
}

// @f4 0x140df3270  shared/ai/Package.h:165
namespace ns_TESPackage_SetDialogueWait {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt20Mask20(uint32_t* fields, bool abVal) {
    if (abVal) {
        fields[8] |= 0x20;
    } else {
        fields[8] &= ~0x20;
    }
}
}   // namespace ns_TESPackage_SetDialogueWait

// @f4 0x140df3280  game/ai/CachedValues.h:111
namespace ns_CachedValues_SetDirty {
struct CachedValues {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    int uiBooleanValues;
    unsigned int iFlags;
    void SetDirty(unsigned int mask);
};

// src: reasoned — clears the given bits in the field at 0x2c
void CachedValues::SetDirty(unsigned int aiFlag)
{
    iFlags &= ~aiFlag;
}
}   // namespace ns_CachedValues_SetDirty

// @f4 0x140df3290  game/ai/Actor.h:1186
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask1000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x1000000;
    } else {
        fields[180] &= ~0x1000000;
    }
}

// @f4 0x140df32b0  game/ai/Actor.h:1944
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask400(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x400;
    } else {
        fields[180] &= ~0x400;
    }
}

// @f4 0x140df32d0  game/ai/Actor.h:2831
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x10000;
    } else {
        fields[180] &= ~0x10000;
    }
}

// @f4 0x140df32f0  shared/extradata/ExtraDataObjects.h:226
void ExtraDismemberedLimbs::SetEaten(bool value)
{
    bEaten = value;
}

// @f4 0x140df3300  game/ai/BSSimpleScaleController.h:46
namespace ns_BSSimpleScaleController_SetEndScale {
class NiObjectNET;
class NiTimeController;
struct BSSimpleScaleController {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  NiObjectNET* m_pkTarget;
  NiTimeController* m_spNext;
  uint32_t fStartScale;
  float fEndScale;
    void SetEndScale(float value);
};

void BSSimpleScaleController::SetEndScale(float afEndScale) {
  fEndScale = afEndScale;
}
}   // namespace ns_BSSimpleScaleController_SetEndScale

// @f4 0x140df3310  game/ai/BSSimpleScaleController.h:47
// Stores value into the object's float slot at offset 0x50, its twenty-first float field.
void BSSimpleScaleController_SetEndTime(float* fields, float value)
{
    fields[20] = value;
}

// @f4 0x140df3320  game/ai/Actor.h:766
namespace ns_Actor_SetEquippedWeight {
struct Actor {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300; void* f308; void* f310; void* f318; void* f320; void* f328; void* f330; void* f338; void* f340; void* f348; void* f350; void* f358; void* f360; void* f368; void* f370; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; int f3a8;
    float fEquippedWeight;
    void SetEquippedWeight(float value);
};

// src: reasoned - field accessor at offset 0x3ac
void Actor::SetEquippedWeight(float afvalue)
{
    fEquippedWeight = afvalue;
}
}   // namespace ns_Actor_SetEquippedWeight

// @f4 0x140df3330  game/ai/PlayerCharacter.h:543
namespace ns_PlayerCharacter_SetEquippingAmmoCount {
struct PlayerCharacter {
    char m_pad[0xd88];
    int EquippingAmmoCount;
    void SetEquippingAmmoCount(int v);
};

void PlayerCharacter::SetEquippingAmmoCount(int aCount) { EquippingAmmoCount = aCount; }
}   // namespace ns_PlayerCharacter_SetEquippingAmmoCount

// @f4 0x140df3340  game/ai/Actor.h:1860
namespace ns_Actor_SetEvalSceneStopCombat {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask4000(uint32_t* fields, bool abValue) {
    if (abValue) {
        fields[272] |= 0x4000;
    } else {
        fields[272] &= ~0x4000;
    }
}
}   // namespace ns_Actor_SetEvalSceneStopCombat

// @f4 0x140df3360  game/ai/Actor.h:2390
namespace ns_Actor_SetExclusiveBranch {
class BGSDialogueBranch;
struct Actor {
    char m_pad_0x0[0x370];
    void* pExclusiveBranch;
};

void Actor_SetExclusiveBranch(Actor* self, BGSDialogueBranch* apExclusiveBranch) { self->pExclusiveBranch = apExclusiveBranch; }
}   // namespace ns_Actor_SetExclusiveBranch

// @f4 0x140df3370  game/ai/ActorPackage.h:152
namespace ns_ActorPackage_SetFOEnableAggroRadiusBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct ActorPackage {
    char unknown000[0x28];
    uint16_t iModifiedInterruptFlag;

    void ActorPackage_SetFOEnableAggroRadiusBehavior(bool on);
};

// Turns flag 0x40 on or off.
void ActorPackage::ActorPackage_SetFOEnableAggroRadiusBehavior(bool abVal)
{
    if (abVal)
        iModifiedInterruptFlag |= 0x40;
    else
        iModifiedInterruptFlag &= ~0x40;
}
}   // namespace ns_ActorPackage_SetFOEnableAggroRadiusBehavior

// @f4 0x140df3390  game/ai/ActorPackage.h:154
namespace ns_ActorPackage_SetFOEnableAvoidRadiationBehavior {
// ActorPackage_SetFOEnableAvoidRadiationBehavior: sets or clears flag 0x100 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct ActorPackage {
    uint64_t PackageLock;  // 00
    uint64_t pPackage;  // 08
    uint64_t pData;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t iModifiedInterruptFlag;  // 28

    void ActorPackage_SetFOEnableAvoidRadiationBehavior(bool a_set);
};

void ActorPackage::ActorPackage_SetFOEnableAvoidRadiationBehavior(bool abVal)
{
    if (abVal) {
        iModifiedInterruptFlag |= 0x100;
    } else {
        iModifiedInterruptFlag &= ~0x100;
    }
}
}   // namespace ns_ActorPackage_SetFOEnableAvoidRadiationBehavior

// @f4 0x140df33b0  game/ai/ActorPackage.h:151
namespace ns_ActorPackage_SetFOEnableFriendlyFireComments {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct ActorPackage {
    char unknown000[0x28];
    uint16_t iModifiedInterruptFlag;

    void ActorPackage_SetFOEnableFriendlyFireComments(bool on);
};

// Turns flag 0x20 on or off.
void ActorPackage::ActorPackage_SetFOEnableFriendlyFireComments(bool abVal)
{
    if (abVal)
        iModifiedInterruptFlag |= 0x20;
    else
        iModifiedInterruptFlag &= ~0x20;
}
}   // namespace ns_ActorPackage_SetFOEnableFriendlyFireComments

// @f4 0x140df33d0  game/ai/ActorPackage.h:149
namespace ns_ActorPackage_SetFOEnableGreetCorpseBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct ActorPackage {
    char unknown000[0x28];
    uint16_t iModifiedInterruptFlag;

    void ActorPackage_SetFOEnableGreetCorpseBehavior(bool on);
};

// Turns flag 0x8 on or off.
void ActorPackage::ActorPackage_SetFOEnableGreetCorpseBehavior(bool abVal)
{
    if (abVal)
        iModifiedInterruptFlag |= 0x8;
    else
        iModifiedInterruptFlag &= ~0x8;
}
}   // namespace ns_ActorPackage_SetFOEnableGreetCorpseBehavior

// @f4 0x140df33f0  game/ai/ActorPackage.h:146
void ActorPackage_SetFOEnableHellosToPlayer(void* alphaProperty, bool enabled)
{
    char* property = static_cast<char*>(alphaProperty);
    uint16_t& flags = *reinterpret_cast<uint16_t*>(property + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1;
}

// @f4 0x140df3410  game/ai/ActorPackage.h:148
namespace ns_ActorPackage_SetFOEnableObserveCombatBehavior {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct ActorPackage {
    char unknown000[0x28];
    uint16_t iModifiedInterruptFlag;

    void ActorPackage_SetFOEnableObserveCombatBehavior(bool on);
};

// Turns flag 0x4 on or off.
void ActorPackage::ActorPackage_SetFOEnableObserveCombatBehavior(bool abVal)
{
    if (abVal)
        iModifiedInterruptFlag |= 0x4;
    else
        iModifiedInterruptFlag &= ~0x4;
}
}   // namespace ns_ActorPackage_SetFOEnableObserveCombatBehavior

// @f4 0x140df3430  game/ai/ActorPackage.h:150
namespace ns_ActorPackage_SetFOEnableReactionToPlayerActions {
// An object with 16-bit flags at +0x28.  src: reasoned name
struct ActorPackage {
    char unknown000[0x28];
    uint16_t iModifiedInterruptFlag;

    void ActorPackage_SetFOEnableReactionToPlayerActions(bool on);
};

// Turns flag 0x10 on or off.
void ActorPackage::ActorPackage_SetFOEnableReactionToPlayerActions(bool abVal)
{
    if (abVal)
        iModifiedInterruptFlag |= 0x10;
    else
        iModifiedInterruptFlag &= ~0x10;
}
}   // namespace ns_ActorPackage_SetFOEnableReactionToPlayerActions

// @f4 0x140df3450  game/ai/ActorPackage.h:155
namespace ns_ActorPackage_SetFOEnableWorldInteractions {
class ActorPackage;
extern "C" void ActorPackage_SetFOEnableWorldInteractions(ActorPackage* rcx, bool abVal)
{
    uint16_t* target = (uint16_t*)((uint8_t*)rcx + 0x28);

    if (abVal != 0)
    {
        *target |= 0x200;
    }
    else
    {
        *target &= 0xfdff;
    }
}
}   // namespace ns_ActorPackage_SetFOEnableWorldInteractions

// @f4 0x140df3470  game/ai/Actor.h:1203
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask80(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[272] |= 0x80;
    } else {
        fields[272] &= ~0x80;
    }
}

// @f4 0x140df3490  game/ai/AIProcess.h:325
namespace ns_EquippedWeaponData_SetFireNode {
class NiAVObject;
struct EquippedWeaponData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pAmmo;
    uint64_t unk18;
    uint64_t pAimModel;
    uint64_t pMuzzleFlash;
    void* pFireNode;
    void SetFireNode(NiAVObject* value);
};

void EquippedWeaponData::SetFireNode(NiAVObject* apFireNode) {
    pFireNode = apFireNode;
}
}   // namespace ns_EquippedWeaponData_SetFireNode

// @f4 0x140df34a0  game/ai/detection/ActorKnowledge.h:83
// An object with 32-bit flags at +0x48.  src: reasoned name
struct ActorKnowledge {
    char unknown000[0x48];
    uint32_t iFlags;

    void ActorKnowledge_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void ActorKnowledge::ActorKnowledge_SetFlag(uint32_t mask, bool on)
{
    if (on)
        iFlags |= mask;
    else
        iFlags &= ~mask;
}

// @f4 0x140df34b0  game/ai/CachedValues.h:128
namespace ns_CachedValues_SetFlag {
// An object with 32-bit flags at +0x2c.  src: reasoned name
struct CachedValues {
    char unknown000[0x2c];
    uint32_t iFlags;

    void CachedValues_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void CachedValues::CachedValues_SetFlag(uint32_t aiFlag, bool abSet)
{
    if (abSet)
        iFlags |= aiFlag;
    else
        iFlags &= ~aiFlag;
}
}   // namespace ns_CachedValues_SetFlag

// @f4 0x140df34c0  bshavok/bhkCharacterController.h:314
namespace ns_bhkCharacterControllerCinfo_SetFlag {
// An object with 32-bit flags at +0x64.  src: reasoned name
struct bhkCharacterControllerCinfo {
    char unknown000[0x64];
    uint32_t uiFlags;

    void bhkCharacterControllerCinfo_SetFlag(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void bhkCharacterControllerCinfo::bhkCharacterControllerCinfo_SetFlag(uint32_t auiFlags, bool abMark)
{
    if (abMark)
        uiFlags |= auiFlags;
    else
        uiFlags &= ~auiFlags;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetFlag

// @f4 0x140df34d0  game/ai/custompackages/FleePackage.h:44
namespace ns_FleePackage_SetFleeSucceeded {
struct FleePackage {
    char m_pad[0xfa];
    unsigned char bFleeSucceeded;
    void SetFleeSucceeded(bool v);
};

void FleePackage::SetFleeSucceeded(bool abflag) { bFleeSucceeded = abflag; }
}   // namespace ns_FleePackage_SetFleeSucceeded

// @f4 0x140df34e0  bspathfinding/BSPathingActorAttributes.h:152

void BSPathingActorAttributes::SetFloatHeight(float value)
{
    fFloatHeight = value;
}

// @f4 0x140df34f0  shared/ai/Package.h:260
namespace ns_TESPackage_SetFlyProceduralCrashLand {
// TESPackage_SetFlyProceduralCrashLand: sets or clears flag 0x2000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28
    uint16_t PackData_iPackageSpecificFlags;  // 2A

    void TESPackage_SetFlyProceduralCrashLand(bool a_set);
};

void TESPackage::TESPackage_SetFlyProceduralCrashLand(bool abVal)
{
    if (abVal) {
        PackData_iPackageSpecificFlags |= 0x2000;
    } else {
        PackData_iPackageSpecificFlags &= ~0x2000;
    }
}
}   // namespace ns_TESPackage_SetFlyProceduralCrashLand

// @f4 0x140df3510  game/ai/ActorState.h:43
namespace ns_ActorState_SetFlyState {
// A flags word with a three-bit field at bit 14.  src: reasoned name
struct ActorState
{
    char pad0[8];
    unsigned int m_uiLow : 14;   // bits 0..13
    unsigned int m_uiValue : 3;  // bits 14..16
    unsigned int m_uiHigh : 15;  // bits 17..31
    bool SetFlyState(unsigned int aValue);
};

// Stores the three-bit field.  src: reasoned name
bool ActorState::SetFlyState(unsigned int aeState)
{
    m_uiValue = aeState;
    return true;
}
}   // namespace ns_ActorState_SetFlyState

// @f4 0x140df3530  game/ai/custompackages/AlarmPackage.h:79
namespace ns_Crime_SetGuardResponding {
struct Crime
{
    int iRefCount;
    int ecrime;
    int hCrimetarget;
    int hCriminal;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int iNumberstolen;
    int unk24;
    int unk28;
    int unk2c;
    int pActorsknowofCrime_iAllocSize;
    int unk34;
    int pActorsknowofCrime_iSize;
    int unk3c;
    int unk40;
    int unk44;
    int iCrimeNumber;
    unsigned char bguardrespond;
    void SetGuardResponding(bool value);
};
void Crime::SetGuardResponding(bool abflag)
{
    bguardrespond = abflag;
}
}   // namespace ns_Crime_SetGuardResponding

// @f4 0x140df3540  game/ai/Actor.h:733
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask8(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x8;
    } else {
        fields[180] &= ~0x8;
    }
}

// @f4 0x140df3560  game/ai/Actor.h:696
namespace ns_Actor_SetHeadingFixed {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask10(uint32_t* fields, bool abFlag) {
    if (abFlag) {
        fields[180] |= 0x10;
    } else {
        fields[180] &= ~0x10;
    }
}
}   // namespace ns_Actor_SetHeadingFixed

// @f4 0x140df3580  bspathfinding/BSPathingActorAttributes.h:151
namespace ns_BSPathingActorAttributes_SetHeight {
struct BSPathingActorAttributes {
    int fRadius;
    float fHeight;
    void SetHeight(float value);
};

// src: reasoned - field accessor at offset 0x4
void BSPathingActorAttributes::SetHeight(float afHeight)
{
    fHeight = afHeight;
}
}   // namespace ns_BSPathingActorAttributes_SetHeight

// @f4 0x140df3590  shared/havok/BGSZoneTargetListener.h:80
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt8Mask1(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[2] |= 0x1;
    } else {
        fields[2] &= ~0x1;
    }
}

// @f4 0x140df35a0  game/ai/combat/HitData.h:141
namespace ns_HitData_SetHitDirection {
struct HitData
{
    uint32_t ImpactData_kLocation_x;
    uint32_t ImpactData_kLocation_y;
    uint32_t ImpactData_kLocation_z;
    uint32_t unk0c;
    uint32_t ImpactData_kNormal_x;
    uint32_t ImpactData_kNormal_y;
    uint32_t ImpactData_kNormal_z;
};

struct NiPoint3
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

extern "C" void HitData_SetHitDirection(HitData* dest, const NiPoint3& arVal)
{
    dest->ImpactData_kNormal_x = arVal.x;
    dest->ImpactData_kNormal_y = arVal.y;
    dest->ImpactData_kNormal_z = arVal.z;
}
}   // namespace ns_HitData_SetHitDirection

// @f4 0x140df35c0  game/ai/combat/HitData.h:138
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

// @f4 0x140df35e0  bshavok/bhkCharacterController.h:328
namespace ns_bhkCharacterControllerCinfo_SetImmobile {
struct bhkCharacterControllerCinfo {
    char m_pad[0x98];
    unsigned char bImmobile;
    void SetImmobile(bool v);
};

void bhkCharacterControllerCinfo::SetImmobile(bool abValue) { bImmobile = abValue; }
}   // namespace ns_bhkCharacterControllerCinfo_SetImmobile

// @f4 0x140df35f0  game/ai/Actor.h:1199
namespace ns_Actor_SetInDialoguewithPlayer {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt440Mask8(uint32_t* fields, bool abFlag) {
    if (abFlag) {
        fields[272] |= 0x8;
    } else {
        fields[272] &= ~0x8;
    }
}
}   // namespace ns_Actor_SetInDialoguewithPlayer

// @f4 0x140df3610  game/ai/Actor.h:1607
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000;
    } else {
        fields[180] &= ~0x40000;
    }
}

// @f4 0x140df3630  game/ai/ActorState.h:111
namespace ns_ActorState_SetInWrongProcessLevel {
struct ActorState {
    char pad[0xc];
    uint32_t flags;
    bool SetInWrongProcessLevel(bool value);
};

bool ActorState::SetInWrongProcessLevel(bool abTF)
{
    flags &= ~0x400u;
    flags |= (uint32_t)(abTF & 1) << 10;
    return true;
}
}   // namespace ns_ActorState_SetInWrongProcessLevel

// @f4 0x140df3650  game/ai/ActorState.h:153
namespace ns_ActorState_SetInteractingState {
struct ActorState;

struct ActorState
{
	char pad00[0xc];
	unsigned int uc;
    void SetInteractingState(unsigned int auiArg1);
};

void ActorState::SetInteractingState(unsigned int aeInteracting)
{
	uc = uc & 0xfff3ffff;
	uc = uc | (((unsigned int)aeInteracting & 3) << 0x12);
}
}   // namespace ns_ActorState_SetInteractingState

// @f4 0x140df3670  game/ai/custompackages/GuardPackage.h:107
struct GuardActorPackageData
{
    int unk00;
    int unk04;
    int eState;
    int hGuardWarnedActor;
    int iWarningCount;
    int fGuardTimer;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    unsigned char bInterruptMode;
    void SetInterruptMode(bool value);
};
void GuardActorPackageData::SetInterruptMode(bool value)
{
    bInterruptMode = value;
}

// @f4 0x140df3680  game/magic/MagicTarget.h:276
namespace ns_MagicTarget_SetInvisible {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt10Mask2(uint8_t* fields, bool abInvisible) {
    if (abInvisible) {
        fields[16] |= 0x2;
    } else {
        fields[16] &= ~0x2;
    }
}
}   // namespace ns_MagicTarget_SetInvisible

// @f4 0x140df3690  game/ai/Actor.h:2402
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt43CMask2(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[271] |= 0x2;
    } else {
        fields[271] &= ~0x2;
    }
}

// @f4 0x140df36b0  bshavok/bhkCharacterController.h:287
namespace ns_bhkCharacterControllerCinfo_SetKeepScaledCharacterStep {
struct bhkCharacterControllerCinfo {
    char m_pad[0x94];
    unsigned char bKeepScaledCharacterStep;
    void SetKeepScaledCharacterStep(bool v);
};

void bhkCharacterControllerCinfo::SetKeepScaledCharacterStep(bool abKeepStepSame) { bKeepScaledCharacterStep = abKeepStepSame; }
}   // namespace ns_bhkCharacterControllerCinfo_SetKeepScaledCharacterStep

// @f4 0x140df36c0  game/ai/custompackages/FleePackage.h:63
namespace ns_FleePackage_SetKnowsTarget {
struct FleePackage {
    char m_pad[0xfb];
    unsigned char bknowstarget;
    void SetKnowsTarget(bool v);
};

void FleePackage::SetKnowsTarget(bool abflag) { bknowstarget = abflag; }
}   // namespace ns_FleePackage_SetKnowsTarget

// @f4 0x140df36d0  game/ai/Actor.h:2422
// Does nothing (an empty override or callback).
void Actor_SetLastRiddenMount()
{
}

// @f4 0x140df36e0  bshavok/bhkCharacterController.inl:159
namespace ns_bhkCharacterController_SetLinearVelocity {
extern "C" float fBS2HkScaleSC_Actor;

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct bhkCharacterController {
    void** vtable;
};

extern "C" void bhkCharacterController_SetLinearVelocity(bhkCharacterController* self, Vec4* arLinVel)
{
    float s = fBS2HkScaleSC_Actor;
    Vec4 hkp;
    hkp.x = s * arLinVel->x;
    hkp.y = s * arLinVel->y;
    hkp.z = s * arLinVel->z;
    hkp.w = 0.0f;
    void** vt = self->vtable;
    typedef void (*Fn)(bhkCharacterController*, Vec4*);
    Fn fn = reinterpret_cast<Fn>(vt[0x1d0 / 8]);
    fn(self, &hkp);
}
}   // namespace ns_bhkCharacterController_SetLinearVelocity

// @f4 0x140df38a0  bshavok/bhkCharacterController.h:190
namespace ns_bhkCharacterControllerCinfo_SetOrientation {
class bhkCharacterControllerCinfo;
struct NiQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

extern "C" void bhkCharacterControllerCinfo_SetOrientation(bhkCharacterControllerCinfo* self, const NiQuaternion& arOrientation)
{
    NiQuaternion orientation;
    orientation.m_fW = arOrientation.m_fX;
    orientation.m_fX = arOrientation.m_fY;
    orientation.m_fY = arOrientation.m_fZ;
    orientation.m_fZ = arOrientation.m_fW;
    void** vtable = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, NiQuaternion*)>(vtable[2])(self, &orientation);
}
}   // namespace ns_bhkCharacterControllerCinfo_SetOrientation

// @f4 0x140df3950  bshavok/bhkCharacterController.h:182
namespace ns_bhkCharacterControllerCinfo_SetPosition {
extern __m128 vBS2HkScaleSC_Actor;

// Reasoned: passes the scaled vector to the virtual at 0x08.
class bhkCharacterControllerCinfo
{
public:
    virtual void Unk000();
    virtual void Set(const __m128* value); // 0x08

    void bhkCharacterControllerCinfo_SetPosition(const __m128* value);
};

void bhkCharacterControllerCinfo::bhkCharacterControllerCinfo_SetPosition(const __m128* arPos)
{
    __m128 scaled = _mm_mul_ps(*arPos, vBS2HkScaleSC_Actor);
    Set(&scaled);
}
}   // namespace ns_bhkCharacterControllerCinfo_SetPosition

// @f4 0x140df3c00  game/ai/Actor.h:1928
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask20(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x20;
    } else {
        fields[180] &= ~0x20;
    }
}

// @f4 0x140df3c20  game/ai/ActorState.h:86
namespace ns_ActorState_SetSprinting {
void ActorState_DoClearMoveModeBits(char*, uint32_t);
void ActorState_DoSetMoveModeBits(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_SetSprinting(char* self, bool abTF)
{
    if (abTF != 0) {
        ActorState_DoSetMoveModeBits(self, 0x100);
        return true;
    }
    ActorState_DoClearMoveModeBits(self, 0x100);
    return true;
}
}   // namespace ns_ActorState_SetSprinting

// @f4 0x140df3d30  game/ai/ActorState.h:89
namespace ns_ActorState_SetSwimming {
void ActorState_DoClearMoveModeBits(char*, uint32_t);
void ActorState_DoSetMoveModeBits(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_SetSwimming(char* self, bool abTF)
{
    if (abTF != 0) {
        ActorState_DoSetMoveModeBits(self, 0x400);
        return true;
    }
    ActorState_DoClearMoveModeBits(self, 0x400);
    return true;
}
}   // namespace ns_ActorState_SetSwimming

// @f4 0x140df3f60  game/ai/Actor.h:1221
namespace ns_Actor_SetVampireFeed {
class Actor;

// src: RTTI (slot 226 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_SetVampireFeed(Actor* object)
{
}
}   // namespace ns_Actor_SetVampireFeed

// @f4 0x140df3f70  game/ai/Actor.h:1940
namespace ns_Actor_SetVoiceFileDone {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask100(uint32_t* fields, bool abFlags) {
    if (abFlags) {
        fields[180] |= 0x100;
    } else {
        fields[180] &= ~0x100;
    }
}
}   // namespace ns_Actor_SetVoiceFileDone

// @f4 0x140df3f90  game/ai/Actor.h:756
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask200000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x200000;
    } else {
        fields[180] &= ~0x200000;
    }
}

// @f4 0x140df3fb0  bshavok/bhkCharacterController.h:273

void bhkCharacterControllerCinfo::SetWorld(bhkWorld* value) {
    pWorld = value;
}

// @f4 0x140df3fc0  bspathfinding/BSPathfind.h:154
namespace ns_FindTriangleForLocationFilterCheckDeltaZ_Setup {
// An object holding a pair of floats at +0x8/+0xC (its first field is not known here).
struct FindTriangleForLocationFilterCheckDeltaZ
{
	void* unk00;
	float fMaxDistAbove;   // 08
	float fMaxDistBelow;  // 0C

	void FindTriangleForLocationFilterCheckDeltaZ_Setup(float a_first, float a_second);
};

// Sets both floats of the pair.
void FindTriangleForLocationFilterCheckDeltaZ::FindTriangleForLocationFilterCheckDeltaZ_Setup(float afMaxDistAbove, float afMaxDistBelow)
{
	fMaxDistAbove = afMaxDistAbove;
	fMaxDistBelow = afMaxDistBelow;
}
}   // namespace ns_FindTriangleForLocationFilterCheckDeltaZ_Setup

// @f4 0x140df3fd0  bspathfinding/IMovementState.h:109
namespace ns_IMovementState_ShouldDecelerateToStop {
struct IMovementState;

struct IMovementState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    void ShouldDecelerateToStop();
};


void IMovementState::ShouldDecelerateToStop()
{
    DoShouldDecelerateToStop();
}
}   // namespace ns_IMovementState_ShouldDecelerateToStop

// @f4 0x140df3fe0  game/ai/Actor.h:2679
namespace ns_Actor_ShouldDoCharacterUpdate {
class Actor;

bool Actor_ShouldDoCharacterUpdate(const Actor*)
{
    return true;
}
}   // namespace ns_Actor_ShouldDoCharacterUpdate

// @f4 0x140df3ff0  game/ai/PlayerCharacter.h:1022
// Reasoned: the top bit of the flag byte at 0xe01.
struct PlayerCharacter_ShouldFollowerSupressIdleChatter_Object
{
    uint8_t PlayerCharacter_ShouldFollowerSupressIdleChatter() const;

    uint8_t unk000[0xe01];
    uint8_t unkLow : 7; // 0xe01
    uint8_t top : 1;    // bit 7
};

uint8_t PlayerCharacter_ShouldFollowerSupressIdleChatter_Object::PlayerCharacter_ShouldFollowerSupressIdleChatter() const
{
    return top;
}

// @f4 0x140df4000  game/ai/Actor.h:1004
void Actor_IsEquipReady();

void Actor_ShouldHandleEquipNow(void)
{
    Actor_IsEquipReady();
    return;
}

// @f4 0x140df4010  game/misc/ActorUtils.h:134
namespace ns_ActorUtils_ArmorRatingVisitor_ShouldProcess {
class TESBoundObject;
struct ArmorRatingVisitor {
    uint8_t unk00[0x28];
    void** FoundArmorA_pBuffer;
    uint8_t unk30[0x8];
    uint32_t FoundArmorA_iSize;
};

extern "C" bool ActorUtils_ArmorRatingVisitor_ShouldProcess(ArmorRatingVisitor* self, TESBoundObject* apContainerObj)
{
    uint32_t count = self->FoundArmorA_iSize;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            if (*(void**)((uint8_t*)self->FoundArmorA_pBuffer + offset) == apContainerObj) {
                idx = i;
            }
            ++i;
            offset += 8;
        } while (i < count);
    }
    return idx == 0xFFFFFFFF;
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_ShouldProcess

// @f4 0x140df4090  gamebryo/corelibs/nimain/NiPoint3.h:581
extern unsigned* NiPoint3_ms_pSqrtTable;
static float ReciprocalLength(float f){unsigned* bits=reinterpret_cast<unsigned*>(&f);float reciprocal;if(*bits==0)reciprocal=0;else{short exponent=(short)((*bits>>23)-0x7f);*bits&=0x7fffff;if(exponent&1)*bits|=0x800000;exponent>>=1;*bits=NiPoint3_ms_pSqrtTable[*bits>>16]|((exponent+0x7f)<<23);reciprocal=1.0f/f;}return reciprocal;}
void NiPoint3_UnitizeVector(float* v){float reciprocal=ReciprocalLength(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);v[0]*=reciprocal;v[1]*=reciprocal;v[2]*=reciprocal;}

// @f4 0x140df4140  game/misc/Calendar.h:92

// src: reasoned — masks a value to its low 9 bits
unsigned int Calendar::UnpackDay(unsigned int value)
{
    return value & 0x1ff;
}


// @f4 0x140df4150  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSMovementDataChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSMovementDataChangedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSMovementDataChangedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_UnregisterSink

// @f4 0x140df42f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSSubGraphActivationUpdate(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSSubGraphActivationUpdate(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink

// @f4 0x140df4490  bscore/bstevent.h:166
namespace ns_BSTEventSource_ActorItemEquipped_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ActorItemEquipped(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_ActorItemEquipped(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_UnregisterSink

// @f4 0x140df4630  bscore/bstevent.h:166
namespace ns_BSTEventSource_ActorKill_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorKill_Event_UnregisterSink

// @f4 0x140df47d0  bscore/bstevent.h:166
namespace ns_BSTEventSource_AssaultCrime_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_AssaultCrime(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_AssaultCrime(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_UnregisterSink

// @f4 0x140df4970  bscore/bstevent.h:166
namespace ns_BSTEventSource_AttachReference_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_AttachReference(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_AttachReference(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AttachReference_Event_UnregisterSink

// @f4 0x140df4b10  bscore/bstevent.h:166
namespace ns_BSTEventSource_DisarmedEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DisarmedEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_DisarmedEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_UnregisterSink

// @f4 0x140df4cb0  bscore/bstevent.h:166
namespace ns_BSTEventSource_FactionRankChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FactionRankChange(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_FactionRankChange(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_UnregisterSink

// @f4 0x140df4e50  bscore/bstevent.h:166
namespace ns_BSTEventSource_GrandTheftHorse_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_GrandTheftHorse(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_GrandTheftHorse(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_UnregisterSink

// @f4 0x140df4ff0  bscore/bstevent.h:166
namespace ns_BSTEventSource_MurderCrime_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_UnregisterSink

// @f4 0x140df5190  bscore/bstevent.h:166
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_bhkCharacterMoveFinishEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_bhkCharacterMoveFinishEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink

// @f4 0x140df5330  bscore/bstevent.h:166
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_bhkCharacterStateChangeEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_bhkCharacterStateChangeEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink

// @f4 0x140df54f0  game/ai/Actor.cpp:1430
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void AddUnique_TESPackage_BSScrapArrayAllocator(void* object, void** value);

int AddPackagesToListFunc_VisitPackage(Container* object, void* value)
{
    if (value != nullptr)
    {
        AddUnique_TESPackage_BSScrapArrayAllocator(object->unknown008, &value);
    }
    return 1;
}

// @f4 0x140df5520  game/ai/Actor.cpp:2967
namespace ns_QualifyAsCurrentPackage_VisitPackage {
class TESPackage;
extern "C" bool TESPackage_QualifyAsCurrentPackage(void* self, void* arg);

struct QualifyAsCurrentPackage {
    uint64_t unk00;
    void* pActor;
    void* pResult;
};

extern "C" int32_t QualifyAsCurrentPackage_VisitPackage(QualifyAsCurrentPackage* self, TESPackage* apPack)
{
    if (apPack != nullptr && TESPackage_QualifyAsCurrentPackage(apPack, self->pActor)) {
        self->pResult = apPack;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_QualifyAsCurrentPackage_VisitPackage

// @f4 0x140df57f0  bscore/BSTObjectArena.h:555
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x140df5bf0  bsanimation/bstobjectdictionary.h:79
namespace ns_BSTObjectDictionary_getObjectDefinition_BSResponse {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry
{
public:
    bool BSTObjectDictionary_getObjectDefinition_BSResponse(const uint64_t* key, void* value);
    bool ResponseDefinitionMissPolicy_OnMiss(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool BSTScatterTableKernel_GetAt_Actor_3(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void BSTScatterTableBase_SetAtImpl_Actor_2(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise ResponseDefinitionMissPolicy_OnMiss decides whether to insert.
bool Registry::BSTObjectDictionary_getObjectDefinition_BSResponse(const uint64_t* arObjectID, void* arReturnedObject)
{
    bool result = true;
    BSAutoLock guard(&lock);
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, *arObjectID, 0);
    Map& table = map;
    if (!table.BSTScatterTableKernel_GetAt_Actor_3(table.entries, hash, arObjectID, arReturnedObject))
    {
        if (ResponseDefinitionMissPolicy_OnMiss(arObjectID, arReturnedObject))
            table.BSTScatterTableBase_SetAtImpl_Actor_2(arObjectID, arReturnedObject);
        else
            result = false;
    }
    return result;
}
}   // namespace ns_BSTObjectDictionary_getObjectDefinition_BSResponse

// @f4 0x140df5ce0  bsanimation/bsresponse.h:56
namespace ns_BSResponse_handleEvent {
uint64_t BSResponse_handleEventHelper(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResponse_handleEvent(uint64_t self, uint64_t arEventType, uint64_t arHandlingObject, uint64_t arParameter)
{
    uint8_t bhandled;
    bhandled = 0;
    const uint64_t callResult1 = BSResponse_handleEventHelper(self, arEventType, arHandlingObject, arParameter, reinterpret_cast<uintptr_t>(&bhandled));
    return callResult1;
}
}   // namespace ns_BSResponse_handleEvent

// @f4 0x140df5e20  Havok/common/base/math/quaternion/hkQuaternionf.inl:120
void hkQuaternionf_mul(__m128* a, const __m128* b)
{
    __m128 va = *a;
    __m128 vb = *b;
    __m128 cross = _mm_shuffle_ps(
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        0xc9);
    __m128 aw = _mm_shuffle_ps(va, va, 0xff);
    __m128 bw = _mm_shuffle_ps(vb, vb, 0xff);
    __m128 r = _mm_add_ps(_mm_add_ps(cross, _mm_mul_ps(aw, vb)), _mm_mul_ps(bw, va));
    __m128 d = _mm_mul_ps(vb, va);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d, d, 0x55), _mm_shuffle_ps(d, d, 0)),
                            _mm_shuffle_ps(d, d, 0xaa));
    __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), sum);
    *a = _mm_shuffle_ps(r, _mm_unpackhi_ps(r, w), 0xc4);
}

// @f4 0x142aa4bb0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor

// @f4 0x142aa4be0  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_Actor

// @f4 0x142aa4bf0  bscore/bstsingleton.h:138
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa4c40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_Actor

// @f4 0x142aa4c50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_Actor

// @f4 0x142aa4c60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_Actor

// @f4 0x142aa4c70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_Actor

// @f4 0x142aa4c80  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_Actor

// @f4 0x142aa4c90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_Actor

// @f4 0x142aa4ca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_Actor

// @f4 0x142aa4cb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_Actor

// @f4 0x142aa4cc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor

// @f4 0x142aa4d40  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor {
void atexit_BSAttachTechniques_AttachTechniqueM_Actor();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_Actor()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_Actor);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_Actor

// @f4 0x142aa4d50  game/ai/Actor.cpp:1106
// src: PC_PDB_2019 0x142aa4d50
// AttachReference::`dynamic initializer for 'BGSAttachReferenceEventSource''

extern volatile unsigned long long AttachReference_BGSAttachReferenceEventSource;
extern volatile unsigned int AttachReference_BGSAttachReferenceEventSource_mLock_uiLockCount;
extern char AttachReference_BGSAttachReferenceEventSource_pSinksA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pSinksA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_pBuffer[];
extern char AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_iSize[];
extern char AttachReference_BGSAttachReferenceEventSource_cNotifying[];
extern void atexit_AttachReference_BGSAttachReferenceEventSource();

extern "C" {
    void BSTArrayHeapAllocator_ctor(void*);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void BSTArrayBase_ctor(void*);   // BSTArrayBase::BSTArrayBase
}

// src: PC_PDB_2019 0x142aa4d50
namespace AttachReference {
void dynamic_initializer_for_BGSAttachReferenceEventSource() {
    AttachReference_BGSAttachReferenceEventSource_mLock_uiLockCount = 0;
    unsigned long long guard = AttachReference_BGSAttachReferenceEventSource;
    (void)guard;
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pSinksA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pSinksA_iSize);
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingRegistersA_iSize);
    BSTArrayHeapAllocator_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_pBuffer);
    BSTArrayBase_ctor(AttachReference_BGSAttachReferenceEventSource_pPendingUnregistersA_iSize);
    *AttachReference_BGSAttachReferenceEventSource_cNotifying = 0;
    atexit(atexit_AttachReference_BGSAttachReferenceEventSource);
}
}

// @f4 0x142aa4dd0  game/ai/Actor.cpp:415
extern int ChangeProcessLock_uiLockCount;

void init_ChangeProcessLock()
{
    ChangeProcessLock_uiLockCount = 0;
}

// @f4 0x142aa4de0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_Actor {
extern float DEG_1_Actor;
extern float real_41700000;
extern float DEG_15_Actor;

void init_DEG_15_Actor()
{
	DEG_15_Actor = real_41700000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_15_Actor

// @f4 0x142aa4e00  bscore/bscoremath.h:56
namespace ns_init_DEG_180_Actor {
extern float DEG_1_Actor;
extern float real_43340000;
extern float DEG_180_Actor;

void init_DEG_180_Actor()
{
	DEG_180_Actor = real_43340000 * DEG_1_Actor;
}
}   // namespace ns_init_DEG_180_Actor

// @f4 0x142aa4e20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_Actor {
extern float DEG_TO_RAD_Actor;
extern float DEG_1_Actor;

void init_DEG_1_Actor()
{
    DEG_1_Actor = DEG_TO_RAD_Actor;
}
}   // namespace ns_init_DEG_1_Actor
