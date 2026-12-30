// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/FixedString.h"

// @f4 0x142ad5010  game/script/BGSGameScriptUtils.cpp:599
namespace ns_init_GameScript_sOnStoryPickLockEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryPickLockEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryPickLockEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryPickLockEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryPickLockEventNameC, "OnStoryPickLock");
    atexit_atonexit(atexit_GameScript_sOnStoryPickLockEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryPickLockEventNameC

// @f4 0x142ad5040  game/script/BGSGameScriptUtils.cpp:624
namespace ns_init_GameScript_sOnStoryPickPocketEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryPickPocketEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryPickPocketEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryPickPocketEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryPickPocketEventNameC, "OnStoryPickpocket");
    atexit_atonexit(atexit_GameScript_sOnStoryPickPocketEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryPickPocketEventNameC

// @f4 0x142ad5070  game/script/BGSGameScriptUtils.cpp:609
class BSFixedString;
extern BSFixedString sOnStoryPlayerGetsFavorEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryPlayerGetsFavorEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryPlayerGetsFavorEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryPlayerGetsFavorEventNameC, "OnStoryPlayerGetsFavor");
    atexit_atonexit(atexit_GameScript_sOnStoryPlayerGetsFavorEventNameC);
}

// @f4 0x142ad50a0  game/script/BGSGameScriptUtils.cpp:605
namespace ns_init_GameScript_sOnStoryRelationshipChangeEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryRelationshipChangeEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryRelationshipChangeEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryRelationshipChangeEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryRelationshipChangeEventNameC, "OnStoryRelationshipChange");
    atexit_atonexit(atexit_GameScript_sOnStoryRelationshipChangeEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryRelationshipChangeEventNameC

// @f4 0x142ad50d0  game/script/BGSGameScriptUtils.cpp:597
class BSFixedString;
extern BSFixedString sOnStoryRemoveFromPlayerEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryRemoveFromPlayerEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryRemoveFromPlayerEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryRemoveFromPlayerEventNameC, "OnStoryRemoveFromPlayer");
    atexit_atonexit(atexit_GameScript_sOnStoryRemoveFromPlayerEventNameC);
}

// @f4 0x142ad5100  game/script/BGSGameScriptUtils.cpp:592
namespace ns_init_GameScript_sOnStoryScriptEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryScriptEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryScriptEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryScriptEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryScriptEventNameC, "OnStoryScript");
    atexit_atonexit(atexit_GameScript_sOnStoryScriptEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryScriptEventNameC

// @f4 0x142ad5130  game/script/BGSGameScriptUtils.cpp:612

extern FixedString sOnStoryServedTimeEventNameC;
FixedString* BSFixedString_ctor_char(FixedString* target, const char* text);
void atexit_GameScript_sOnStoryServedTimeEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryServedTimeEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryServedTimeEventNameC, "OnStoryServedTime");
    atexit_atonexit(atexit_GameScript_sOnStoryServedTimeEventNameC);
}

// @f4 0x142ad5160  game/script/BGSGameScriptUtils.cpp:614
namespace ns_init_GameScript_sOnStoryTrespassEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryTrespassEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sOnStoryTrespassEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sOnStoryTrespassEventNameC()
{
    BSFixedString_ctor_char(&sOnStoryTrespassEventNameC, "OnStoryTrespass");
    atexit_atonexit(atexit_GameScript_sOnStoryTrespassEventNameC);
}
}   // namespace ns_init_GameScript_sOnStoryTrespassEventNameC

// @f4 0x142ad5190  bsscript/bsscriptconstants.h:45
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptUtils;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptUtils, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils);
}

// @f4 0x142ad51c0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptUtils;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptUtils, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils

// @f4 0x142ad51f0  game/script/BGSGameScriptUtils.cpp:600
class BSFixedString;
extern BSFixedString sStoryInfectionEventNameC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_sStoryInfectionEventNameC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_sStoryInfectionEventNameC()
{
    BSFixedString_ctor_char(&sStoryInfectionEventNameC, "OnStoryInfection");
    atexit_atonexit(atexit_GameScript_sStoryInfectionEventNameC);
}

// @f4 0x142ad5220  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptUtils {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptUtils[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptUtils();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptUtils()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptUtils, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptUtils);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptUtils

// @f4 0x142ad5250  game/script/BGSGameScriptUtils.h:49
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptUtils;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptUtils();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptUtils()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptUtils, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptUtils);
}

// @f4 0x142ad52e0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSGameScriptUtils;
extern float vBS2HkScaleSC_BGSGameScriptUtils;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptUtils;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptUtils;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptUtils()
{
	vBS2HkScaleSC_BGSGameScriptUtils = fBS2HkScaleSC_BGSGameScriptUtils;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptUtils = fBS2HkScaleSC_BGSGameScriptUtils;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptUtils = fBS2HkScaleSC_BGSGameScriptUtils;
}

// @f4 0x142ad5310  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSGameScriptUtils;
extern float vHk2BSScaleSC_BGSGameScriptUtils;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptUtils;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptUtils;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptUtils()
{
	vHk2BSScaleSC_BGSGameScriptUtils = fHk2BSScaleSC_BGSGameScriptUtils;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptUtils = fHk2BSScaleSC_BGSGameScriptUtils;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptUtils = fHk2BSScaleSC_BGSGameScriptUtils;
}

// @f4 0x142bf7b30
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptUtils()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}

// @f4 0x142bf7bc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptUtils;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptUtils() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptUtils); }

// @f4 0x142bf7bd0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptUtils;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptUtils); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptUtils

// @f4 0x142bf7be0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNoneObjNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sNoneObjNameC() { BSFixedString_dtor(&sNoneObjNameC); }

// @f4 0x142bf7bf0
namespace ns_atexit_GameScript_sOnStoryActivateActorEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryActivateActorEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryActivateActorEventNameC() { BSFixedString_dtor(&sOnStoryActivateActorEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryActivateActorEventNameC

// @f4 0x142bf7c00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryActorAttachEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryActorAttachEventNameC() { BSFixedString_dtor(&sOnStoryActorAttachEventNameC); }

// @f4 0x142bf7c10
namespace ns_atexit_GameScript_sOnStoryAddToPlayerEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryAddToPlayerEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryAddToPlayerEventNameC() { BSFixedString_dtor(&sOnStoryAddToPlayerEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryAddToPlayerEventNameC

// @f4 0x142bf7c20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryArrestEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryArrestEventNameC() { BSFixedString_dtor(&sOnStoryArrestEventNameC); }

// @f4 0x142bf7c30
namespace ns_atexit_GameScript_sOnStoryAssaultActorEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryAssaultActorEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryAssaultActorEventNameC() { BSFixedString_dtor(&sOnStoryAssaultActorEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryAssaultActorEventNameC

// @f4 0x142bf7c40
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryAttractionObjectEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryAttractionObjectEventNameC() { BSFixedString_dtor(&sOnStoryAttractionObjectEventNameC); }

// @f4 0x142bf7c50
namespace ns_atexit_GameScript_sOnStoryBribeNPCEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryBribeNPCEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryBribeNPCEventNameC() { BSFixedString_dtor(&sOnStoryBribeNPCEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryBribeNPCEventNameC

// @f4 0x142bf7c60
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCastMagicEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryCastMagicEventNameC() { BSFixedString_dtor(&sOnStoryCastMagicEventNameC); }

// @f4 0x142bf7c70
namespace ns_atexit_GameScript_sOnStoryChangeLocationEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryChangeLocationEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryChangeLocationEventNameC() { BSFixedString_dtor(&sOnStoryChangeLocationEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryChangeLocationEventNameC

// @f4 0x142bf7c80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryClearLocationEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryClearLocationEventNameC() { BSFixedString_dtor(&sOnStoryClearLocationEventNameC); }

// @f4 0x142bf7c90
namespace ns_atexit_GameScript_sOnStoryCraftItemEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCraftItemEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryCraftItemEventNameC() { BSFixedString_dtor(&sOnStoryCraftItemEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryCraftItemEventNameC

// @f4 0x142bf7ca0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCrimeGoldEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryCrimeGoldEventNameC() { BSFixedString_dtor(&sOnStoryCrimeGoldEventNameC); }

// @f4 0x142bf7cb0
namespace ns_atexit_GameScript_sOnStoryCureEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryCureEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryCureEventNameC() { BSFixedString_dtor(&sOnStoryCureEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryCureEventNameC

// @f4 0x142bf7cc0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryDialogueEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryDialogueEventNameC() { BSFixedString_dtor(&sOnStoryDialogueEventNameC); }

// @f4 0x142bf7cd0
namespace ns_atexit_GameScript_sOnStoryDiscoverDeadBodyEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryDiscoverDeadBodyEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryDiscoverDeadBodyEventNameC() { BSFixedString_dtor(&sOnStoryDiscoverDeadBodyEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryDiscoverDeadBodyEventNameC

// @f4 0x142bf7ce0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryEscapeJailEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryEscapeJailEventNameC() { BSFixedString_dtor(&sOnStoryEscapeJailEventNameC); }

// @f4 0x142bf7cf0
namespace ns_atexit_GameScript_sOnStoryFlatterNPCEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryFlatterNPCEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryFlatterNPCEventNameC() { BSFixedString_dtor(&sOnStoryFlatterNPCEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryFlatterNPCEventNameC

// @f4 0x142bf7d00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryHackTerminalEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryHackTerminalEventNameC() { BSFixedString_dtor(&sOnStoryHackTerminalEventNameC); }

// @f4 0x142bf7d10
namespace ns_atexit_GameScript_sOnStoryHelloEventNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryHelloEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryHelloEventNameC() { BSFixedString_dtor(&sOnStoryHelloEventNameC); }
}   // namespace ns_atexit_GameScript_sOnStoryHelloEventNameC

// @f4 0x142bf7d20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnStoryIncreaseLevelEventNameC;
void BSFixedString_dtor(void *object);

void atexit_GameScript_sOnStoryIncreaseLevelEventNameC() { BSFixedString_dtor(&sOnStoryIncreaseLevelEventNameC); }

// @f4 0x142bf7d30
namespace ns_atexit_GameScript_sOnStoryIntimidateNPCEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryIntimidateNPCEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnStoryIntimidateNPCEventNameC destroys the static string. The paired initializer constructs the "OnStoryIntimidateNPC" fixed string.
void DestroyOnStoryIntimidateNPCString()
{
    BSFixedString_dtor(&sOnStoryIntimidateNPCEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryIntimidateNPCEventNameC

// @f4 0x142bf7d40
class BSFixedString;
extern BSFixedString sOnStoryIronSightsEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_sOnStoryIronSightsEventNameC destroys the static string. The paired initializer constructs the "OnStoryIronSights" fixed string.
void DestroyOnStoryIronSightsString()
{
    BSFixedString_dtor(&sOnStoryIronSightsEventNameC);
}

// @f4 0x142bf7d50
namespace ns_atexit_GameScript_sOnStoryJailEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryJailEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryJail" identifies the static released by atexit_GameScript_sOnStoryJailEventNameC.
void DestroyOnStoryJailString()
{
    BSFixedString_dtor(&sOnStoryJailEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryJailEventNameC

// @f4 0x142bf7d60
class BSFixedString;
extern BSFixedString sOnStoryKillActorEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryKillActor" identifies the static released by atexit_GameScript_sOnStoryKillActorEventNameC.
void DestroyOnStoryKillActorString()
{
    BSFixedString_dtor(&sOnStoryKillActorEventNameC);
}

// @f4 0x142bf7d70
namespace ns_atexit_GameScript_sOnStoryLocationLoadedEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryLocationLoadedEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryLocationLoaded" identifies the static released by atexit_GameScript_sOnStoryLocationLoadedEventNameC.
void DestroyOnStoryLocationLoadedString()
{
    BSFixedString_dtor(&sOnStoryLocationLoadedEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryLocationLoadedEventNameC

// @f4 0x142bf7d80
class BSFixedString;
extern BSFixedString sOnStoryMineExplosionEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryMineExplosion" identifies the static released by atexit_GameScript_sOnStoryMineExplosionEventNameC.
void DestroyOnStoryMineExplosionString()
{
    BSFixedString_dtor(&sOnStoryMineExplosionEventNameC);
}

// @f4 0x142bf7d90
namespace ns_atexit_GameScript_sOnStoryNewVoicePowerEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryNewVoicePowerEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryNewVoicePower" identifies the static released by atexit_GameScript_sOnStoryNewVoicePowerEventNameC.
void DestroyOnStoryNewVoicePowerString()
{
    BSFixedString_dtor(&sOnStoryNewVoicePowerEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryNewVoicePowerEventNameC

// @f4 0x142bf7da0
class BSFixedString;
extern BSFixedString sOnStoryPayFineEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPayFine" identifies the static released by atexit_GameScript_sOnStoryPayFineEventNameC.
void DestroyOnStoryPayFineString()
{
    BSFixedString_dtor(&sOnStoryPayFineEventNameC);
}

// @f4 0x142bf7db0
namespace ns_atexit_GameScript_sOnStoryPickLockEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryPickLockEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPickLock" identifies the static released by atexit_GameScript_sOnStoryPickLockEventNameC.
void DestroyOnStoryPickLockString()
{
    BSFixedString_dtor(&sOnStoryPickLockEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryPickLockEventNameC

// @f4 0x142bf7dc0
class BSFixedString;
extern BSFixedString sOnStoryPickPocketEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPickpocket" identifies the static released by atexit_GameScript_sOnStoryPickPocketEventNameC.
void DestroyOnStoryPickpocketString()
{
    BSFixedString_dtor(&sOnStoryPickPocketEventNameC);
}

// @f4 0x142bf7dd0
namespace ns_atexit_GameScript_sOnStoryPlayerGetsFavorEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryPlayerGetsFavorEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryPlayerGetsFavor" identifies the static released by atexit_GameScript_sOnStoryPlayerGetsFavorEventNameC.
void DestroyOnStoryPlayerGetsFavorString()
{
    BSFixedString_dtor(&sOnStoryPlayerGetsFavorEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryPlayerGetsFavorEventNameC

// @f4 0x142bf7de0
class BSFixedString;
extern BSFixedString sOnStoryRelationshipChangeEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryRelationshipChange" identifies the static released by atexit_GameScript_sOnStoryRelationshipChangeEventNameC.
void DestroyOnStoryRelationshipChangeString()
{
    BSFixedString_dtor(&sOnStoryRelationshipChangeEventNameC);
}

// @f4 0x142bf7df0
namespace ns_atexit_GameScript_sOnStoryRemoveFromPlayerEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryRemoveFromPlayerEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryRemoveFromPlayer" identifies the static released by atexit_GameScript_sOnStoryRemoveFromPlayerEventNameC.
void DestroyOnStoryRemoveFromPlayerString()
{
    BSFixedString_dtor(&sOnStoryRemoveFromPlayerEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryRemoveFromPlayerEventNameC

// @f4 0x142bf7e00
class BSFixedString;
extern BSFixedString sOnStoryScriptEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryScript" identifies the static released by atexit_GameScript_sOnStoryScriptEventNameC.
void DestroyOnStoryScriptString()
{
    BSFixedString_dtor(&sOnStoryScriptEventNameC);
}

// @f4 0x142bf7e10
namespace ns_atexit_GameScript_sOnStoryServedTimeEventNameC {
class BSFixedString;
extern BSFixedString sOnStoryServedTimeEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryServedTime" identifies the static released by atexit_GameScript_sOnStoryServedTimeEventNameC.
void DestroyOnStoryServedTimeString()
{
    BSFixedString_dtor(&sOnStoryServedTimeEventNameC);
}
}   // namespace ns_atexit_GameScript_sOnStoryServedTimeEventNameC

// @f4 0x142bf7e20
class BSFixedString;
extern BSFixedString sOnStoryTrespassEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryTrespass" identifies the static released by atexit_GameScript_sOnStoryTrespassEventNameC.
void DestroyOnStoryTrespassString()
{
    BSFixedString_dtor(&sOnStoryTrespassEventNameC);
}

// @f4 0x142bf7e30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptUtils;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptUtils);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptUtils

// @f4 0x142bf7e40
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptUtils;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptUtils()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptUtils);
}

// @f4 0x142bf7e50
namespace ns_atexit_GameScript_sStoryInfectionEventNameC {
class BSFixedString;
extern BSFixedString sStoryInfectionEventNameC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "OnStoryInfection" identifies the static released by atexit_GameScript_sStoryInfectionEventNameC.
void DestroyOnStoryInfectionString()
{
    BSFixedString_dtor(&sStoryInfectionEventNameC);
}
}   // namespace ns_atexit_GameScript_sStoryInfectionEventNameC

// @f4 0x142bf7e60
extern char sUngroupedPropertyGroupNameC_BGSGameScriptUtils;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptUtils()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptUtils);
}

// @f4 0x142bf7e70
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptUtils {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptUtils;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptUtils.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptUtils()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptUtils);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptUtils
