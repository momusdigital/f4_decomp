// Functions of game/interface/PipboyPlayerInfoData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSTEventSource.h"
#include <windows.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PipboyDataGroup.h"
#include "shared/ReadWriteLock.h"
#include "shared/RegisteredObject.h"
#include "BSTEventSink.h"
#include "TESForm.h"
#include "types/PerkPointIncreaseEvent.h"
#include "TESObjectREFR.h"
#include "types/PipboyThrottleManager.h"
#include "shared/PipboyValue.h"
#include "types/TESObject.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x140c3ada0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPlayerInfoData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPlayerInfoData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_3917b636_operator_call

// @f4 0x140c3adf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoData_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyPlayerInfoData_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_4b841932_operator_call

// @f4 0x140c3ae40  game/interface/PipboyPlayerInfoData.cpp:76
namespace ns_PipboyPlayerInfoData_ctor {

struct ActorValueEvents { struct ActorValueChangedEvent; };
struct BGSInventoryListEvent { struct Event; };
struct ActorEquipManagerEvent { struct Event; };
struct LevelIncrease { struct Event; };
struct PerkPointIncreaseEvent;
struct PerkValueEvents { struct PerkEntryUpdatedEvent; };
struct HourPassed { struct Event; };
struct SPECIALMenuEvent { struct NameChangedEvent; };
struct PlayerUpdateEvent;
struct BGSInventoryItemEvent { struct Event; };
struct PlayerActiveEffectChanged { struct Event; };
struct PlayerCharacterQuestEvent { struct Event; };
struct PlayerDifficultySettingChanged { struct Event; };

// src: RTTI (PipboyPlayerInfoData and its event sink vtables)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
public:
    PipboyPlayerInfoData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyPlayerInfoData();
    PipboyObject* playerInfoObject;
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyDataGroupArg_PipboyDataGroup_ctor* arThrottleManager, PipboyObject* arPlayerInfoObject)
    : PipboyDataGroup(arThrottleManager, arPlayerInfoObject), playerInfoObject(arPlayerInfoObject)
{
}
}   // namespace ns_PipboyPlayerInfoData_ctor

// @f4 0x140c3bb40  game/interface/PipboyPlayerInfoData.cpp:83
namespace ns_PipboyPlayerInfoData_DoClearData {
// PipboyPlayerInfoData_DoClearData: passes the call on to the object held at +0x100.
// src: reasoned (name unknown)
struct PipboyObject {
    uint64_t unk00;  // 00

    void PipboyObject_Clear();
};

struct PipboyPlayerInfoData {
    uint64_t unk00;  // 00
    uint64_t mLock;  // 08
    uint64_t pSinksA_pBuffer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t pPendingRegistersA_pBuffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t pPendingUnregistersA_pBuffer;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t PipboyDataMutex_CriticalSection_DebugInfo;  // 60
    uint64_t unk68;  // 68
    uint64_t PipboyDataMutex_CriticalSection_OwningThread;  // 70
    uint64_t PipboyDataMutex_CriticalSection_LockSemaphore;  // 78
    uint64_t PipboyDataMutex_CriticalSection_SpinCount;  // 80
    uint64_t rThrottleManager;  // 88
    uint64_t rRootValue;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    PipboyObject* inner;  // 100

    void PipboyPlayerInfoData_DoClearData();
};

void PipboyPlayerInfoData::PipboyPlayerInfoData_DoClearData()
{
    inner->PipboyObject_Clear();
}
}   // namespace ns_PipboyPlayerInfoData_DoClearData

// @f4 0x140c3bb60  game/interface/PipboyPlayerInfoData.cpp:91
namespace ns_PipboyPlayerInfoData_DoClearSink {
class PipboyThrottleManager;
class PipboyObject;
class TESObjectREFR;

enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;


// src: PC_PDB_2019 (BSTEventSource<T>::UnregisterSink)
template <class Event>
class BSTEventSource
{
public:
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorEquipManagerEvent
{
    struct Event;
}
namespace LevelIncrease
{
    struct Event;
}
struct PerkPointIncreaseEvent;
namespace PerkValueEvents
{
    struct PerkEntryUpdatedEvent;
}
namespace HourPassed
{
    struct Event;
}
namespace SPECIALMenuEvent
{
    struct NameChangedEvent;
}
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent
{
    struct Event;
}
namespace PlayerActiveEffectChanged
{
    struct Event;
}
namespace PlayerCharacterQuestEvent
{
    struct Event;
}
namespace PlayerDifficultySettingChanged
{
    struct Event;
}

// src: PC_PDB_2019 (class name)
class TESObjectREFR
{
public:
    // src: PC_PDB_2019 (TESObjectREFR::UnregisterInventoryEventSink)
    void UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event>* sink);

    uint64_t unk00;
    uint64_t SourceFiles_pArray;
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
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueChangedEventSource; // 60  src: RTTI (base class)
};

// The player reference: its perk entry event source and a second reference that also reports inventory changes.
// src: reasoned name
struct PlayerReference : public TESObjectREFR
{
    uint64_t unk0x68;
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
    BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent> perkEntryUpdatedEventSource; // 220  src: reasoned name
    uint64_t unk0x228;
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
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    TESObjectREFR* inventoryRef; // D80  src: reasoned name
};

// src: reasoned name
struct EquipManager
{
    uint64_t unk00;
    BSTEventSource<ActorEquipManagerEvent::Event> equipEventSource; // 08  src: reasoned name
};

// src: reasoned name
struct PerkPointEventSourceHolder
{
    uint64_t unk00;
    uint64_t unk08;
    BSTEventSource<PerkPointIncreaseEvent> perkPointIncreaseEventSource; // 10  src: reasoned name
};

// src: reasoned name
struct PlayerUpdateEventSourceHolder
{
    uint64_t unk00;
    uint64_t unk08;
    BSTEventSource<PlayerUpdateEvent> playerUpdateEventSource; // 10  src: reasoned name
};

extern PlayerReference* pPlayer_2;
extern EquipManager* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;
extern PerkPointEventSourceHolder* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
extern PlayerUpdateEventSourceHolder* BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent;

void PlayerCharacterQuestEvent_UnregisterSink(BSTEventSink<PlayerCharacterQuestEvent::Event>* sink);
void SPECIALMenuEvent_UnregisterSink(BSTEventSink<SPECIALMenuEvent::NameChangedEvent>* sink);
void LevelIncrease_UnregisterSink(BSTEventSink<LevelIncrease::Event>* sink);
void HourPassed_UnregisterSink(BSTEventSink<HourPassed::Event>* sink);
void BGSInventoryItemEvent_UnregisterSink(BSTEventSink<BGSInventoryItemEvent::Event>* sink);
void PlayerActiveEffectChanged_UnregisterSink(BSTEventSink<PlayerActiveEffectChanged::Event>* sink);
void PlayerDifficultySettingChanged_UnregisterSink(BSTEventSink<PlayerDifficultySettingChanged::Event>* sink);


// src: PC_PDB_2019 (class name)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event>
{
public:
    // src: PC_PDB_2019 0x140c3bb60
    virtual void DoClearSink();
};

// Unregisters the data group from every event source it listens to.
// src: PC_PDB_2019 0x140c3bb60
void PipboyPlayerInfoData::DoClearSink()
{
    if (pPlayer_2)
    {
        pPlayer_2->actorValueChangedEventSource.UnregisterSink(this);
        pPlayer_2->perkEntryUpdatedEventSource.UnregisterSink(this);
        pPlayer_2->UnregisterInventoryEventSink(this);
        if (pPlayer_2->inventoryRef)
        {
            pPlayer_2->inventoryRef->UnregisterInventoryEventSink(this);
        }
    }
    PlayerCharacterQuestEvent_UnregisterSink(this);
    SPECIALMenuEvent_UnregisterSink(this);
    BSTSingletonSDMBase_pinstanceS_ActorEquipManager->equipEventSource.UnregisterSink(this);
    BSTEventSink<PerkPointIncreaseEvent>* perkPointSink = this;
    if (BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent)
    {
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent->perkPointIncreaseEventSource.UnregisterSink(perkPointSink);
    }
    LevelIncrease_UnregisterSink(this);
    HourPassed_UnregisterSink(this);
    BSTEventSink<PlayerUpdateEvent>* playerUpdateSink = this;
    if (BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent)
    {
        BSTSingletonSDMBase_pinstanceS_PlayerUpdateEvent->playerUpdateEventSource.UnregisterSink(playerUpdateSink);
    }
    BGSInventoryItemEvent_UnregisterSink(this);
    PlayerActiveEffectChanged_UnregisterSink(this);
    PlayerDifficultySettingChanged_UnregisterSink(this);
}
}   // namespace ns_PipboyPlayerInfoData_DoClearSink

// @f4 0x140c3bd00  game/interface/PipboyPlayerInfoData.cpp:117
namespace ns_PipboyPlayerInfoData_QDataObject {
struct PipboyPlayerInfoData {
    char m_pad_0x0[0x100];
    void* rPlayerInfoObject;
    void* QDataObject();
};

void* PipboyPlayerInfoData::QDataObject() { return rPlayerInfoObject; }
}   // namespace ns_PipboyPlayerInfoData_QDataObject

// @f4 0x140c3bd10  game/interface/PipboyPlayerInfoData.cpp:352
namespace ns_PipboyPlayerInfoData_ProcessEvent_LevelIncrease {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown_MemberMap MemberMap;
};


namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {

// Sent when the player levels up.  src: PC_PDB_2019 (LevelIncrease::Event)
struct Event {
    uint32_t uiNewLevel;
};

}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class PlayerUpdateEvent;
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}
namespace PlayerCharacterQuestEvent {
struct Event;
}
namespace PlayerDifficultySettingChanged {
struct Event;
}


// The player info data's level key.
extern const BSFixedString PipboyPlayerInfoData_LevelKeySC;

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const LevelIncrease::Event& rEvent, BSTEventSource<LevelIncrease::Event>*);

private:
    PipboyObject& rPlayerInfoObject;
};

// Stores the player's new level in the player info data.
// src: PC_PDB_2019 0x140c3bd10
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const LevelIncrease::Event& rEvent, BSTEventSource<LevelIncrease::Event>*)
{
    LockDataGroup();
    *rPlayerInfoObject.GetPrimitiveMember<uint32_t>(PipboyPlayerInfoData_LevelKeySC) = rEvent.uiNewLevel;
    UnlockDataGroup();
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_LevelIncrease

// @f4 0x140c3bde0  game/interface/PipboyPlayerInfoData.cpp:363
namespace ns_PipboyPlayerInfoData_ProcessEvent_PerkPointIncreaseEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};


// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// A value of the Pipboy data model; the virtual function names are not known.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void OnValueChanged();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// A primitive value of the Pipboy data model.  src: PC_PDB_2019 PipboyPrimitiveValue
template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    PipboyPrimitiveValue& operator=(T aValue)
    {
        if (Value != aValue) {
            Value = aValue;
            OnValueChanged();
        }
        return *this;
    }

    T Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    // src: f4decomp_symbols.json (PipboyObject::GetPrimitiveMember)
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<PipboyPrimitiveValue<T>*>(value);
    }

    Unknown_MemberMap MemberMap;
};


namespace ActorValueEvents {
struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorEquipManagerEvent {
struct Event;
}
namespace LevelIncrease {
struct Event;
}
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}
namespace HourPassed {
struct Event;
}
namespace SPECIALMenuEvent {
struct NameChangedEvent;
}
class PlayerUpdateEvent;
namespace BGSInventoryItemEvent {
struct Event;
}
namespace PlayerActiveEffectChanged {
struct Event;
}
namespace PlayerCharacterQuestEvent {
struct Event;
}
namespace PlayerDifficultySettingChanged {
struct Event;
}


// PipboyPlayerInfoData::PerkPointsKeySC.
extern const BSFixedString PipboyPlayerInfoData_PerkPointsKeySC;

// The pip-boy's player info data.  src: PC_PDB_2019 (PipboyPlayerInfoData)
class PipboyPlayerInfoData : public PipboyDataGroup,
                             public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>,
                             public BSTEventSink<BGSInventoryListEvent::Event>,
                             public BSTEventSink<ActorEquipManagerEvent::Event>,
                             public BSTEventSink<LevelIncrease::Event>,
                             public BSTEventSink<PerkPointIncreaseEvent>,
                             public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                             public BSTEventSink<HourPassed::Event>,
                             public BSTEventSink<SPECIALMenuEvent::NameChangedEvent>,
                             public BSTEventSink<PlayerUpdateEvent>,
                             public BSTEventSink<BGSInventoryItemEvent::Event>,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>,
                             public BSTEventSink<PlayerCharacterQuestEvent::Event>,
                             public BSTEventSink<PlayerDifficultySettingChanged::Event> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const PerkPointIncreaseEvent& arEvent, BSTEventSource<PerkPointIncreaseEvent>*);

private:
    PipboyObject& rPlayerInfoObject;
};

// Stores the player's new perk point count in the player info data.
// src: PC_PDB_2019 0x140c3bde0
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const PerkPointIncreaseEvent& arEvent, BSTEventSource<PerkPointIncreaseEvent>*)
{
    LockDataGroup();
    *rPlayerInfoObject.GetPrimitiveMember<uint32_t>(PipboyPlayerInfoData_PerkPointsKeySC) = arEvent._PerkCount;
    UnlockDataGroup();
    return BSEventNotify_Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_PerkPointIncreaseEvent

// @f4 0x140c3c130  game/interface/PipboyPlayerInfoData.cpp:255
namespace ns_PipboyPlayerInfoData_ProcessEvent_BGSInventoryListEvent {
template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
protected:
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& rhs) const { return this->handle == rhs.handle; }
};

typedef BSPointerHandle<class TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class PlayerCharacter : public TESObjectREFR {
    unsigned char playerState[0xd80];

public:
    TESObjectREFR* linkedInventory;
};

extern "C" PlayerCharacter* pPlayer_2;
extern "C" ObjectRefHandle hPlayer_2;

class TESObject {
    unsigned char formState[0x1a];

public:
    enum FormType : unsigned char { kArmor = 0x1d, kWeapon = 0x2b };
    FormType formType;
};

class TESContainer {
public:
    static bool IsGold(const TESObject* object);
};

namespace BGSInventoryListEvent {
struct Event {
    enum Type : unsigned short {
        kInventoryChangeA = 0,
        kInventoryChangeB = 1,
        kInventoryChangeC = 2,
        kObjectChange = 3,
        kWeightChange = 5
    };
    Type type;
    ObjectRefHandle owner;
    TESObject* object;
};
}

enum BSEventNotifyControl { kContinue, kStop };


template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*);
};

namespace ActorValueEvents { struct ActorValueChangedEvent; }


class PipboyPlayerInfoData : public PipboyDataGroup,
    public BSTEventSink<ActorValueEvents::ActorValueChangedEvent>, public BSTEventSink<BGSInventoryListEvent::Event> {
protected:
    BSEventNotifyControl ProcessEvent(const BGSInventoryListEvent::Event& event,
        BSTEventSource<BGSInventoryListEvent::Event>* source) override;

private:
    void UpdateCarryWeightData();
    void UpdateGoldData();
    void FillWeaponData();
    void FillArmorData();
};

// src: PC_PDB_2019 0x140c3c130
BSEventNotifyControl PipboyPlayerInfoData::ProcessEvent(const BGSInventoryListEvent::Event& arEvent,
    BSTEventSource<BGSInventoryListEvent::Event>*)
{
    typedef BGSInventoryListEvent::Event Event;
    if (arEvent.owner == hPlayer_2) {
        if (arEvent.type >= Event::kObjectChange) {
            if (arEvent.type == Event::kObjectChange) {
                UpdateCarryWeightData();
                if (TESContainer::IsGold(arEvent.object))
                    UpdateGoldData();
                else if (arEvent.object->formType == TESObject::kWeapon)
                    FillWeaponData();
                else if (arEvent.object->formType == TESObject::kArmor)
                    FillArmorData();
            } else if (arEvent.type == Event::kWeightChange) {
                UpdateCarryWeightData();
            }
        } else {
            if (TESContainer::IsGold(arEvent.object))
                UpdateGoldData();
            UpdateCarryWeightData();
        }
    } else if (pPlayer_2->linkedInventory && arEvent.owner == pPlayer_2->linkedInventory->GetHandle() &&
        arEvent.type == Event::kObjectChange) {
        UpdateCarryWeightData();
    }
    return kContinue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_BGSInventoryListEvent

// @f4 0x140c3c260  game/interface/PipboyPlayerInfoData.cpp:331
namespace ns_PipboyPlayerInfoData_ProcessEvent_ActorEquipManagerEvent {
uint64_t PipboyPlayerInfoData_FillArmorData(uint64_t, uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyPlayerInfoData_FillWeaponData(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

uint32_t PipboyPlayerInfoData_ProcessEvent_ActorEquipManagerEvent(uint64_t self, uint64_t arEvent)
{
    uint32_t result;
    const uint64_t value41 = pPlayer_2;
    const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arEvent + 0x10);
    if (!(value111 != value41)) {
        const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arEvent + 0x8);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value171);
        const uint8_t value241 = *reinterpret_cast<const uint8_t*>(value211 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value241)) != 0x2b)) {
            PipboyPlayerInfoData_FillWeaponData((self + 0xffffffffffffff58ULL), value211);
        } else {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value241)) != 0x1d)) {
                PipboyPlayerInfoData_FillArmorData(self - 0xa8, value211);
                PipboyPlayerInfoData_UpdateCarryWeightData(self - 0xa8);
            }
        }
    }
    result = 0;
    return result;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_ActorEquipManagerEvent

// @f4 0x140c3c2d0  game/interface/PipboyPlayerInfoData.cpp:402
namespace ns_PipboyPlayerInfoData_ProcessEvent_PerkValueEvents {
uint64_t PipboyDataGroup_LockDataGroup(uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyPlayerInfoData_FillArmorData(uint64_t);
uint64_t PipboyPlayerInfoData_FillWeaponData(uint64_t);
uint64_t PipboyDataGroup_UnlockDataGroup(uint64_t);

extern uint32_t hPlayer_2;

uint32_t PipboyPlayerInfoData_ProcessEvent_PerkValueEvents(uint64_t self, uint64_t arEvent)
{
    const uint32_t value41 = hPlayer_2;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arEvent);
    if (!(value101 != value41)) {
        PipboyDataGroup_LockDataGroup(self - 0xc0);
        PipboyPlayerInfoData_UpdateCarryWeightData(self - 0xc0);
        PipboyPlayerInfoData_FillArmorData(self - 0xc0);
        PipboyPlayerInfoData_FillWeaponData(self - 0xc0);
        PipboyDataGroup_UnlockDataGroup(self - 0xc0);
    }
    return Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_PerkValueEvents

// @f4 0x140c3c580  game/interface/PipboyPlayerInfoData.cpp:611
namespace ns_PipboyPlayerInfoData_ProcessEvent_SPECIALMenuEvent {
// addr: 0x140c3c580
// src: PC_PDB_2019 0x140c3c580
// src: public symbol name, PC_PDB_2019 0x140c3c580

// PipboyPlayerInfoData::ProcessEvent

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiHash, uint64_t auiKey, uint32_t auiSeed) throw();
}

// BSFixedStringCS
class LocalBSFixedStringCS
{
public:
    const char* pData;
    LocalBSFixedStringCS* BSFixedStringCS_ctor_char(const char* apString) throw();                 // constructor
    void BSFixedStringCS_dtor() throw();                                                            // destructor
    LocalBSFixedStringCS* BSFixedStringCS_operator_assign(const LocalBSFixedStringCS& arRhs) throw(); // assignment
};

// TESObjectREFR
struct LocalTESObjectREFR
{
    const char* TESObjectREFR_GetBaseFullName() const throw();  // GetBaseFullName
};

struct PipboyValue
{
    virtual void v0();
    virtual void ClearDirtyToGame();
    virtual void Serialize();
    virtual void SerializeChanges();
    virtual void GetType();
    virtual void SetDirty() throw();  // +0x28
    char pad08[0x18 - 0x08];
    LocalBSFixedStringCS kValue;           // +0x18

    void SetString(const LocalBSFixedStringCS& arValue) throw()
    {
        if (kValue.pData != arValue.pData)
        {
            kValue.BSFixedStringCS_operator_assign(arValue);
            SetDirty();
        }
    }
};

// PipboyObject member map entry
struct Key
{
    uint64_t uiData;
    bool operator==(const Key& arRhs) const throw() { return uiData == arRhs.uiData; }
};

struct Entry
{
    Key kKey;
    PipboyValue* pValue;
    Entry* pNext;
};

struct LocalPipboyObject
{
    char pad00[0x24];
    uint32_t uiCapacity;              // +0x24
    char pad28[0x8];
    Entry* pSentinel;       // +0x30
    char pad38[0x8];
    Entry* pEntries;        // +0x40

    Entry* Find(const Key& arKey) throw()
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey.uiData, 0);
        Entry* pResult = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == arKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }
};

// PipboyPlayerInfoData, seen through its event sink base
struct PipboyPlayerInfoData
{
    char pad00[0x30];
    LocalPipboyObject* pPlayerInfoObject;  // +0x30

    int PipboyPlayerInfoData_ProcessEvent_SPECIALMenuEvent(const void* apEvent, void* apSource);
};

extern Key PipboyPlayerInfoData_PlayerNameKeySC;
extern LocalTESObjectREFR* pPlayer_2;

int PipboyPlayerInfoData::PipboyPlayerInfoData_ProcessEvent_SPECIALMenuEvent(const void* apEvent, void* apSource)
{
    LocalPipboyObject* pObject = pPlayerInfoObject;
    LocalTESObjectREFR* pPlayer = pPlayer_2;
    PipboyValue* pValue = 0;
    Entry* pEntry = pObject->Find(PipboyPlayerInfoData_PlayerNameKeySC);
    if (pEntry)
        pValue = pEntry->pValue;
    LocalBSFixedStringCS kStorage;
    LocalBSFixedStringCS& kName = *kStorage.BSFixedStringCS_ctor_char(pPlayer->TESObjectREFR_GetBaseFullName());
    pValue->SetString(kName);
    kName.BSFixedStringCS_dtor();
    return Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_SPECIALMenuEvent

// @f4 0x140c3c660  game/interface/PipboyPlayerInfoData.cpp:620
namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerUpdateEvent {
void PipboyDataGroup_LockDataGroup(char*);
void PipboyDataGroup_UnlockDataGroup(char*);
void PipboyPlayerInfoData_UpdateHPGain(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t PipboyPlayerInfoData_ProcessEvent_PlayerUpdateEvent(char* self)
{
    PipboyDataGroup_LockDataGroup((self - 0xD8));
    PipboyPlayerInfoData_UpdateHPGain((self - 0xD8));
    PipboyDataGroup_UnlockDataGroup((self - 0xD8));
    return Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerUpdateEvent

// @f4 0x140c3c6a0  game/interface/PipboyPlayerInfoData.cpp:302
namespace ns_PipboyPlayerInfoData_ProcessEvent_BGSInventoryItemEvent {
class PipboyPlayerInfoData;
class PipboyFormList;


// src: reasoned layout from this function: the inventory entry BGSInventoryInterface_RequestInventoryItem finds (its form first)
struct BGSInventoryItem {
    TESObject* pObject;   // 00
};

// src: reasoned layout from this function: the event (the owner's form ID, then the item's key)
struct Event {
    uint32_t hOwner;    // 00
    uint8_t key[4];      // 04
};

extern uint32_t hPlayer_2;              // the player's form ID
extern PipboyFormList* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;       // the list the entry is looked up in
BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(PipboyFormList* list, const void* key);    // finds the entry
bool TESContainer_IsGold(TESObject* form);                                 // whether the form is a special item
void PipboyPlayerInfoData_UpdateGoldData(PipboyPlayerInfoData* data);                           // updates for a special item
void PipboyPlayerInfoData_FillWeaponData(PipboyPlayerInfoData* data);                           // updates for type 0x2B
void PipboyPlayerInfoData_FillArmorData(PipboyPlayerInfoData* data);                           // updates for type 0x1D
void PipboyPlayerInfoData_UpdateCarryWeightData(PipboyPlayerInfoData* data);                           // the common update

// src: RTTI (slot 1 of PipboyPlayerInfoData's vtable for its event sink at +0xE0); the function's name is not known.
// For the player's events, runs the update for the entry's kind, then the common update. Continues the chain (0).
uint32_t PipboyPlayerInfoData_ProcessEvent_BGSInventoryItemEvent(void* sink, const Event* arEvent)
{
    if (arEvent->hOwner == hPlayer_2) {
        BGSInventoryItem* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEvent->key);
        if (entry) {
            if (TESContainer_IsGold(entry->pObject)) {
                PipboyPlayerInfoData_UpdateGoldData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
            } else {
                uint8_t type = entry->pObject->cFormType;
                if (type == 0x2b) {
                    PipboyPlayerInfoData_FillWeaponData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
                } else if (type == 0x1d) {
                    PipboyPlayerInfoData_FillArmorData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
                }
            }
        }
        PipboyPlayerInfoData_UpdateCarryWeightData(reinterpret_cast<PipboyPlayerInfoData*>(reinterpret_cast<char*>(sink) - 0xe0));
    }
    return Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_BGSInventoryItemEvent

// @f4 0x140c3c7f0  game/interface/PipboyPlayerInfoData.cpp:631
namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerCharacterQuestEvent {
uint64_t PipboyDataGroup_LockDataGroup(uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyDataGroup_UnlockDataGroup(uint64_t);

uint32_t PipboyPlayerInfoData_ProcessEvent_PlayerCharacterQuestEvent(uint64_t self)
{
    PipboyDataGroup_LockDataGroup(self - 0xf0);
    PipboyPlayerInfoData_UpdateCarryWeightData(self - 0xf0);
    PipboyDataGroup_UnlockDataGroup(self - 0xf0);
    return Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerCharacterQuestEvent

// @f4 0x140c3c830  game/interface/PipboyPlayerInfoData.cpp:433
namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerDifficultySettingChanged {
uint64_t PipboyDataGroup_LockDataGroup(uint64_t);
uint64_t PipboyPlayerInfoData_UpdateCarryWeightData(uint64_t);
uint64_t PipboyDataGroup_UnlockDataGroup(uint64_t);

uint32_t PipboyPlayerInfoData_ProcessEvent_PlayerDifficultySettingChanged(uint64_t self)
{
    PipboyDataGroup_LockDataGroup(self - 0xf8);
    PipboyPlayerInfoData_UpdateCarryWeightData(self - 0xf8);
    PipboyDataGroup_UnlockDataGroup(self - 0xf8);
    return Continue;
}
}   // namespace ns_PipboyPlayerInfoData_ProcessEvent_PlayerDifficultySettingChanged

// @f4 0x140c3d450  game/interface/PipboyPlayerInfoData.cpp:586
namespace ns_PipboyPlayerInfoData_UpdateGoldData {
namespace BSCRC32 { void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed); }

struct BSFixedString {
    const char* data;
    bool operator==(const BSFixedString& o) const { return data == o.data; }
};
extern BSFixedString PipboyPlayerInfoData_GoldKeySC;

extern TESObjectREFR* pPlayer_2;

struct PipboyValue {
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame(); virtual void Serialize(); virtual void SerializeChanges(); virtual void GetType();
    virtual void SetDirty();
    char pad[0x10];
    unsigned int value;
};

struct Entry { BSFixedString key; PipboyValue* value; Entry* next; };

struct Map {
    char pad0[0xc];
    unsigned int capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    __forceinline Entry* Find(const BSFixedString& key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, (unsigned __int64)key.data, 0);
        Entry* pResult = 0;
        if (entries) {
            Entry* e = &entries[crc & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { pResult = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return pResult;
    }
};

struct PipboyObject { char pad[0x18]; Map members; };

class PipboyPlayerInfoData {
public:
    void PipboyDataGroup_LockDataGroup();
    void PipboyDataGroup_UnlockDataGroup();
    void UpdateGoldData();
    char pad[0x100];
    PipboyObject& rPlayerInfoObject;
};

// src: PC_PDB_2019 0x140c3d450
void PipboyPlayerInfoData::UpdateGoldData()
{
    PipboyDataGroup_LockDataGroup();
    TESObjectREFR* player = pPlayer_2;
    PipboyValue* v = 0;
    Entry* e = rPlayerInfoObject.members.Find(PipboyPlayerInfoData_GoldKeySC);
    if (e) v = e->value;
    const unsigned int gold = player->GetGoldAmount();
    if (v->value != gold) {
        v->value = gold;
        v->SetDirty();
    }
    PipboyDataGroup_UnlockDataGroup();
}
}   // namespace ns_PipboyPlayerInfoData_UpdateGoldData

// @f4 0x140c3d600  game/interface/PipboyPlayerInfoData.cpp:461
namespace ns_PipboyPlayerInfoData_lambda_f660576b_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (BSScrapArray: 0x20 bytes)
template <class T>
class BSScrapArray
{
public:
    char cData[0x20];
};


class TESObjectARMO : public TESForm
{
};

enum
{
    FORM_TYPE_ARMO = 0x1d,
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    class Stack;

    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESForm* pObject;
    Stack* pStackData;
};

namespace PipboyInventoryUtils
{
    unsigned int GetNumSlotMatches(const TESObjectARMO* apArmor);
    bool MatchesSlot(const TESObjectARMO* apArmor, unsigned int auiSlot);
    void FillResistTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack,
        BSScrapArray<BSTTuple<unsigned int, float> >& arResists, float afScale);
}

// The lambda in PipboyPlayerInfoData.cpp that adds each equipped armor's resistances to the per-slot lists, shared among the slots it covers.
class lambda_f660576b5ebea5e87e1331fefea895a5
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const;

    BSScrapArray<BSTTuple<unsigned int, float> >* pSlotResists;   // nine lists, one per slot
};

// src: PC_PDB_2019 0x140c3d600
BSContainer::ForEachResult lambda_f660576b5ebea5e87e1331fefea895a5::operator()(const BGSInventoryItem& arItem) const
{
    if (arItem.pObject->cFormType == FORM_TYPE_ARMO)
    {
        const unsigned int uiStackID = arItem.GetEquippedStackID();
        const TESObjectARMO* pArmor = static_cast<const TESObjectARMO*>(arItem.pObject);
        const unsigned int uiMatches = PipboyInventoryUtils::GetNumSlotMatches(pArmor);
        for (unsigned int uiSlot = 0; uiMatches && uiSlot < 9; ++uiSlot)
        {
            if (PipboyInventoryUtils::MatchesSlot(static_cast<const TESObjectARMO*>(arItem.pObject), uiSlot))
                PipboyInventoryUtils::FillResistTypeInfo(arItem, arItem.GetStackAt(uiStackID), pSlotResists[uiSlot],
                    1.0f / uiMatches);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_f660576b_operator_call

// @f4 0x140c3d890  game/interface/PipboyPlayerInfoData.cpp:531
namespace ns_PipboyPlayerInfoData_lambda_5cbc311f_operator_call {
struct Handle {
    void* entry;
};

int BGSInventoryItem_GetEquippedStackID(void* h);
void* BGSInventoryItem_GetStackAt(void* h, int x);
int PipboyInventoryData_GetItemIconID(void* e, void* y);
void PipboyInventoryUtils_FillDamageTypeInfo(void* h, void* y, void* arr);

int PipboyPlayerInfoData_lambda_5cbc311f_operator_call(void** a, void* arItem)
{
    Handle* hb = (Handle*)arItem;
    int x = BGSInventoryItem_GetEquippedStackID(arItem);
    void* y = BGSInventoryItem_GetStackAt(arItem, x);
    int r = PipboyInventoryData_GetItemIconID(hb->entry, y);
    __annotation(L"");
    unsigned char kind = ((const unsigned char*)hb->entry)[0x1a];
    unsigned char isPlus = (kind == 0x2b);
    unsigned char* pIsPlus = &isPlus;
    unsigned int rangeVal = (unsigned int)(r - 0x1e);
    if (rangeVal > 0xa && *pIsPlus)
    {
        PipboyInventoryUtils_FillDamageTypeInfo(arItem, y, *a);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_5cbc311f_operator_call

// @f4 0x140c3d920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPlayerInfoData_lambda_5e6b698f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPlayerInfoData_lambda_5e6b698f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_5e6b698f_operator_call

// @f4 0x140c3d9a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PipboyPlayerInfoData_lambda_0ff3f178_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PipboyPlayerInfoData_lambda_0ff3f178_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_0ff3f178_operator_call

// @f4 0x140c3da30  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PipboyPlayerInfoData_lambda_03146513_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140c3da50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoData_lambda_03146513_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PipboyPlayerInfoData_lambda_03146513_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_03146513_helper_func_cdecl

// @f4 0x140c3daa0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoData_lambda_ff2012ea_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PipboyPlayerInfoData_lambda_ff2012ea_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_ff2012ea_operator_call

// @f4 0x140c3daf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PipboyPlayerInfoData_lambda_ff2012ea_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PipboyPlayerInfoData_lambda_ff2012ea_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PipboyPlayerInfoData_lambda_ff2012ea_helper_func_cdecl

// @f4 0x140c3db60  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_PipboyPlayerInfoData_lambda_091428da_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int PipboyPlayerInfoData_lambda_f660576b_operator_call(void*, void*);
int PipboyPlayerInfoData_lambda_091428da_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return PipboyPlayerInfoData_lambda_f660576b_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_091428da_operator_call

// @f4 0x140c3dc20  shared/tesforms/world/TESObjectREFR.h:1072
namespace ns_PipboyPlayerInfoData_lambda_b416b61a_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int PipboyPlayerInfoData_lambda_5cbc311f_operator_call(void*, void*);
int PipboyPlayerInfoData_lambda_b416b61a_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return PipboyPlayerInfoData_lambda_5cbc311f_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyPlayerInfoData_lambda_b416b61a_operator_call

// @f4 0x140c3dc70  bscore/BSTArray.inl:641
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Add_int_float {
struct Entry
{
    Entry(uint32_t i, float v) : id(i), value(v) {}

    uint32_t id;
    float value;
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    Entry* data;      // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

uint32_t BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Add_int_float(ScrapArray* array, uint32_t aP0, float aP1)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, array->capacity, sizeof(Entry));
    if (index != 0xffffffff)
    {
        new (&array->data[index]) Entry(aP0, aP1);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Add_int_float

// @f4 0x140c3dd50  game/interface/PipboyArray.h:125
namespace ns_PipboyArray_CreateElement_PipboyArray {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 PipboyArray_ctor(unsigned __int64, unsigned __int64);
void PipboyArray_AddElement(unsigned __int64, unsigned __int64);

unsigned __int64 PipboyArray_CreateElement_PipboyArray(unsigned __int64 auiArg0)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x80, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = PipboyArray_ctor(r1, auiArg0);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	PipboyArray_AddElement(auiArg0, v0);
	return v0;
}
}   // namespace ns_PipboyArray_CreateElement_PipboyArray

// @f4 0x140c3ddc0  game/interface/PipboyObject.h:163
namespace ns_PipboyObject_CreateMember_char {
struct Arg2;
struct Result1;

struct Arg2
{
	unsigned char u0;
};

struct Result1
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PipboyPrimitiveValue_char_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PipboyValue_ctor(Result1*, unsigned __int64);
void PipboyObject_AddMember(unsigned __int64, unsigned __int64, Result1*);

Result1* PipboyObject_CreateMember_char(unsigned __int64 auiArg0, unsigned __int64 arName, Arg2* aValue)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	Result1* v1;
	if (r1)
	{
	unsigned char v0 = aValue->u0;
	PipboyValue_ctor(r1, auiArg0);
	r1->u18 = (unsigned char)v0;
	r1->pVtable = PipboyPrimitiveValue_char_vftable;
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	PipboyObject_AddMember(auiArg0, arName, v1);
	return v1;
}
}   // namespace ns_PipboyObject_CreateMember_char

// @f4 0x140c3de60  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_PerkPointIncreaseEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140c3deb0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_PerkPointIncreaseEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_PerkPointIncreaseEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_PerkPointIncreaseEvent

// @f4 0x140c3df00  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_091428da {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int PipboyPlayerInfoData_lambda_f660576b_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return PipboyPlayerInfoData_lambda_f660576b_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_091428da(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_091428da

// @f4 0x140c3df90  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_091428da {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_091428da(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_091428da(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_091428da on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_091428da(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_091428da(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_091428da

// @f4 0x140c3dfe0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESForm
{
public:
    unsigned char pad00[0x1a];
    unsigned char formType;
};

class BGSInventoryItem
{
public:
    class Stack;

    bool IsEquipped(unsigned int auiStackIndex) const;
    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiStackID) const;

    TESForm* pObject;
    void* pStackData;
};

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ICON_AMMO_FIRST = 30,
        ICON_AMMO_LAST = 40
    };

    static ITEM_ICON_ID GetItemIconID(TESForm* apForm, const BGSInventoryItem::Stack* apStack);
};

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arDamageTypes);
}

typedef BSScrapArray<BSTTuple<unsigned int, float> > DamageTypeArray;

// The lambda in PipboyPlayerInfoData: adds the damage types of each equipped weapon (not ammo) to the list.
struct CollectEquippedWeaponDamageFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.IsEquipped(0))
        {
            DamageTypeArray*& rpArray = rpDamageTypes;
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            PipboyInventoryData::ITEM_ICON_ID eIcon = PipboyInventoryData::GetItemIconID(arItem.pObject, pStack);
            bool bIsWeapon = arItem.pObject->formType == 0x2b;
            if ((eIcon < PipboyInventoryData::ICON_AMMO_FIRST || eIcon > PipboyInventoryData::ICON_AMMO_LAST) && bIsWeapon)
                PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, *rpArray);
        }
        return BSContainer::kContinue;
    }

    DamageTypeArray*& rpDamageTypes;
};

// src: PC_PDB_2019 0x140c3dfe0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<CollectEquippedWeaponDamageFunctor>(const CollectEquippedWeaponDamageFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a

// @f4 0x140c3e0a0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_b416b61a {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b416b61a(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_b416b61a(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b416b61a(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b416b61a

// @f4 0x140c3e0f0  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_bb1b755a {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int PipboyPlayerInfoData_lambda_bb1b755a_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_bb1b755a(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!PipboyPlayerInfoData_lambda_bb1b755a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!PipboyPlayerInfoData_lambda_bb1b755a_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_bb1b755a

// @f4 0x140c3e220  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f660576b {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t PipboyPlayerInfoData_lambda_f660576b_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (PipboyPlayerInfoData_lambda_f660576b_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_f660576b

// @f4 0x140c3e2d0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_29995e81 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int PipboyPlayerInfoData_lambda_bb1b755a_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_29995e81(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* item : owner->lists[aeType]) {
        if (item) {
            int kind = *arFunc->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (PipboyPlayerInfoData_lambda_bb1b755a_operator_call(arFunc->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_29995e81

// @f4 0x140c3e360  game/interface/PipboyObject.h:102
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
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
    uint8_t pad0[0x20];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}

// @f4 0x140c3e3f0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_PerkPointIncreaseEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
void* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_PerkPointIncreaseEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_PerkPointIncreaseEvent

// @f4 0x140c3e420  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_PerkPointIncreaseEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;
void* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_PerkPointIncreaseEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_PerkPointIncreaseEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_PerkPointIncreaseEvent

// @f4 0x140c3e450  bscore/bstarrayalg.h:305
namespace ns_IsInArray_PerkPointIncreaseEvent_ArrayEqualFunctor {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent>*, BSTEventSink<PerkPointIncreaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkPointIncreaseEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkPointIncreaseEvent* a, const BSTEventSinkPerkPointIncreaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& arArray, BSTEventSinkPerkPointIncreaseEvent*& arValue, BSTEventSinkPerkPointIncreaseEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkPerkPointIncreaseEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_PerkPointIncreaseEvent_ArrayEqualFunctor

// @f4 0x140c3e4b0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_PerkPointIncreaseEvent {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& arArray, BSTEventSinkPerkPointIncreaseEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkPointIncreaseEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_PerkPointIncreaseEvent

// @f4 0x140c3e560  bscompanion/BSBinarySerializer.h:46
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to BSByteBuffer_Write with mode 1, then answers 1).
uint32_t BSBinarySerializer_Serialize_char(void** holder, void* argument)
{
    BSByteBuffer_Write(*holder, argument, 1);
    return 1;
}

// @f4 0x140c3e5a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140c3e600  bscore/bstevent.h:126
namespace ns_BSTEventSource_PerkPointIncreaseEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C3E600 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C3E600();
};

// Starts unlocked with empty lists.
LockedLists140C3E600::LockedLists140C3E600() : flag(false)
{
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_ctor

// @f4 0x140c3e790  game/interface/PipboyPrimitiveValue.h:72
namespace ns_PipboyPrimitiveValue_char_ctor {
void PipboyValue_ctor(char*, void*);
extern char PipboyPrimitiveValue_char_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_char_ctor(char* self, uint8_t aValue, void* apParent)
{
    PipboyValue_ctor(self, apParent);
    *((self + 0x18)) = aValue;
    *reinterpret_cast<char**>(self) = PipboyPrimitiveValue_char_vftable;
    return self;
}
}   // namespace ns_PipboyPrimitiveValue_char_ctor

// @f4 0x140c3e7d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkPointIncreaseEventPtrArray::BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140c3e810
namespace ns_BSTEventSource_PerkPointIncreaseEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_PerkPointIncreaseEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_dtor

// @f4 0x140c3e8e0
namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_dtor {
void BSTEventSource_PerkPointIncreaseEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;

void BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_PerkPointIncreaseEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_dtor

// @f4 0x140c3e920  game/interface/PipboyPrimitiveValue.h:87
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PipboyPrimitiveValue_char_operator_assign(char* self, uint8_t aValue)
{
    uint8_t value1 = *((self + 0x18));
    if (value1 != aValue) {
        char* value2 = *reinterpret_cast<char**>(self);
        *((self + 0x18)) = aValue;
        (*reinterpret_cast<void (***)(char*)>(self))[5](self);
    }
    return self;
}

// @f4 0x140c3e95c
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0x90];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e95c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor

// @f4 0x140c3e968
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_2 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0x98];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e968
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_2

// @f4 0x140c3e974
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_3 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xa0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e974
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_3

// @f4 0x140c3e980
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_4 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xa8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e980
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_4

// @f4 0x140c3e98c
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_5 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xb0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e98c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_5

// @f4 0x140c3e998
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_6 {
// src: RTTI PipboyPlayerInfoData base classes in virtual table order
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }

class PipboyObject : public PipboyValue {};
struct PipboyValueChangedEvent;

// src: reasoned layout of the data group and the six sinks preceding HourPassed.
// Only the sink whose destructor adjusts the object pointer needs a separate base.
class PlayerInfoPrefix
{
public:
    virtual ~PlayerInfoPrefix();

    BSTEventSource<PipboyValueChangedEvent> valueChanges;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSSpinLock lock;
    BSTArray<PipboyValue*, BSTArrayHeapAllocator> changedValues;

    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValueSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    BSTEventSink<ActorEquipManagerEvent::Event> equipSink;
    BSTEventSink<LevelIncrease::Event> levelSink;
    BSTEventSink<PerkPointIncreaseEvent> perkPointSink;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntrySink;
};

// src: PC_PDB_2019 0x140c3e998
// RTTI and the deleting destructor identify the HourPassed base adjustment.
class PipboyPlayerInfoData : public PlayerInfoPrefix, public BSTEventSink<HourPassed::Event>
{
public:
    PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object);
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object)
{
    throttleManager = &manager;
    root = &object;
}
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_6

// @f4 0x140c3e9a4
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_7 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xc0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9a4
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_7

// @f4 0x140c3e9b0
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_8 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xc8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9b0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_8

// @f4 0x140c3e9bc
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_9 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xd0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9bc
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_9

// @f4 0x140c3e9c8
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_10 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xd8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9c8
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_10

// @f4 0x140c3e9d4
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_11 {
// src: RTTI for the event sinks in PipboyPlayerInfoData
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct PipboyValueChangedEvent;
class PipboyThrottleManager;
class PipboyValue;

// src: reasoned layout of the primary group and preceding sink subobjects
class PipboyPlayerInfoPrefix
{
public:
    virtual ~PipboyPlayerInfoPrefix();

    CRITICAL_SECTION lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValue;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryList;
    BSTEventSink<ActorEquipManagerEvent::Event> equipment;
    BSTEventSink<LevelIncrease::Event> level;
    BSTEventSink<PerkPointIncreaseEvent> perkPoints;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntry;
    BSTEventSink<HourPassed::Event> hour;
    BSTEventSink<SPECIALMenuEvent::NameChangedEvent> name;
    BSTEventSink<PlayerUpdateEvent> playerUpdate;
    BSTEventSink<BGSInventoryItemEvent::Event> inventoryItem;
};

// src: RTTI, PC_PDB_2019 0x140c3e9d4 (singleton attribution unverified)
class PipboyPlayerInfoData : public PipboyPlayerInfoPrefix,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>
{
public:
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::~PipboyPlayerInfoData()
{
}
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_11

// @f4 0x140c3e9e0
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_12 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xe8];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9e0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_12

// @f4 0x140c3e9ec
namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_13 {
struct PipboyPlayerInfoDataPrimaryBase {
    virtual ~PipboyPlayerInfoDataPrimaryBase();
    char pad[0xf0];
};

struct PipboyPlayerInfoDataSecondaryBase {
    virtual ~PipboyPlayerInfoDataSecondaryBase();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase, public PipboyPlayerInfoDataSecondaryBase {
public:
    // src: RTTI 0x140c3e9ec
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<PipboyPlayerInfoData>();
}   // namespace ns_PipboyPlayerInfoData_vector_deleting_dtor_13

// @f4 0x140c3ea00
namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_PerkPointIncreaseEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSTEventSource_PerkPointIncreaseEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_scalar_deleting_dtor

// @f4 0x140c3ea70
namespace ns_PipboyPrimitiveValue_char_scalar_deleting_dtor {
extern const void* const PipboyPrimitiveValue_char_vftable[];
void PipboyValue_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = PipboyPrimitiveValue_char_vftable;
    PipboyValue_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PipboyPrimitiveValue_char_scalar_deleting_dtor

// @f4 0x140c3ead0
namespace ns_PipboyPlayerInfoData_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class PipboyPlayerInfoData;

void PipboyPlayerInfoData_dtor(PipboyPlayerInfoData* object);  // PipboyPlayerInfoData's destructor

// src: RTTI (slot 0 of PipboyPlayerInfoData's vtable, .?AVPipboyPlayerInfoData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoData* object, unsigned int flags)
{
    PipboyPlayerInfoData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_PipboyPlayerInfoData_scalar_deleting_dtor

// @f4 0x140c3eb30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Add

// @f4 0x140c3eb90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_PerkPointIncreaseEvent {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkPointIncreaseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PerkPointIncreaseEvent

// @f4 0x140c3ebd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkPointIncreaseEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140c3ec20  game/interface/PipboyPrimitiveValue.h:232
namespace ns_PipboyPrimitiveValue_char_GetType {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<char> {
public:
    virtual bool GetType() const;
};

bool PipboyPrimitiveValue<char>::GetType() const
{
    return true;
}
}   // namespace ns_PipboyPrimitiveValue_char_GetType

// @f4 0x140c3ec30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_PerkPointIncreaseEvent {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global) {
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_PerkPointIncreaseEvent

// @f4 0x140c3ec60  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_PerkPointIncreaseEvent {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global) {
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_PerkPointIncreaseEvent

// @f4 0x140c3ec90  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_PerkPointIncreaseEvent {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkPointIncreaseEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace ns_BSTArray_MoveItems_PerkPointIncreaseEvent

// @f4 0x140c3ecc0  game/interface/PipboyPrimitiveValue.h:102
void PipboyValue_SetDirty();

void PipboyPrimitiveValue_char_OnValueChanged(void)
{
    PipboyValue_SetDirty();
    return;
}

// @f4 0x140c3ecd0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PerkPointIncreaseEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >* BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global) {
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_PerkPointIncreaseEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_PerkPointIncreaseEvent_ProcessEvent

// @f4 0x140c3ed60  bscore/bstevent.h:131
namespace ns_BSTEventSource_PerkPointIncreaseEvent_RegisterSink {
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
void BSTEventSource_PerkPointIncreaseEvent_RegisterSink(EventSinkLists* source, void* pSink)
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
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_RegisterSink

// @f4 0x140c3ef10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PerkPointIncreaseEvent {
void BSTArray_RemoveFast_PerkPointIncreaseEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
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
}   // namespace ns_BSTArray_RemoveFast_PerkPointIncreaseEvent

// @f4 0x140c3ef90  game/interface/PipboyPrimitiveValue.h:119
namespace ns_PipboyPrimitiveValue_char_Serialize {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x18];
	signed char u18;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 Json_Value_ctor_int(void*, unsigned int);
void Json_Value_operator_assign(unsigned __int64, unsigned __int64);

void PipboyPrimitiveValue_char_Serialize(Object* apThis, unsigned __int64 arJson)
{
	Localm38 kLocalm38;
	unsigned __int64 u182 = Json_Value_ctor_int(&kLocalm38, apThis->u18);
	Json_Value_operator_assign(arJson, u182);
}
}   // namespace ns_PipboyPrimitiveValue_char_Serialize

// @f4 0x140c3efc0  game/interface/PipboyPrimitiveValue.h:167
namespace ns_PipboyPrimitiveValue_char_SerializeChanges {
void PipboyValue_SerializeChanges(char*);
void BSByteBuffer_Write(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyPrimitiveValue_char_SerializeChanges(char* self, char* arSerializer)
{
    PipboyValue_SerializeChanges(self);
    char* value2 = *reinterpret_cast<char**>(arSerializer);
    BSByteBuffer_Write(value2, (self + 0x18), 1);
}
}   // namespace ns_PipboyPrimitiveValue_char_SerializeChanges

// @f4 0x140c3f000  bscore/bstevent.h:166
namespace ns_BSTEventSource_PerkPointIncreaseEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PerkPointIncreaseEvent(void* array, uint32_t index, uint32_t count);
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
            BSTArray_RemoveFast_PerkPointIncreaseEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_PerkPointIncreaseEvent_UnregisterSink

// @f4 0x142a924f0  game/interface/PipboyPlayerInfoData.cpp:51
namespace ns_init_PipboyPlayerInfoData_ActionPointKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_ActionPointKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_ActionPointKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrAPFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_ActionPointKeySC, "CurrAP");
    atexit_atonexit(atexit_PipboyPlayerInfoData_ActionPointKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_ActionPointKeySC

// @f4 0x142a92520  game/interface/PipboyPlayerInfoData.cpp:65
namespace ns_init_PipboyPlayerInfoData_CurrentHPGainKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_CurrentHPGainKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPlayerInfoData_CurrentHPGainKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPlayerInfoData_CurrentHPGainKeySC()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_CurrentHPGainKeySC, "CurrentHPGain");
    atexit_atonexit(atexit_PipboyPlayerInfoData_CurrentHPGainKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_CurrentHPGainKeySC

// @f4 0x142a92550  game/interface/PipboyPlayerInfoData.cpp:45
namespace ns_init_PipboyPlayerInfoData_CurrentHealthKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_CurrentHealthKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_CurrentHealthKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrHPFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_CurrentHealthKeySC, "CurrHP");
    atexit_atonexit(atexit_PipboyPlayerInfoData_CurrentHealthKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_CurrentHealthKeySC

// @f4 0x142a92580  game/interface/PipboyPlayerInfoData.cpp:57
namespace ns_init_PipboyPlayerInfoData_DateDayKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_DateDayKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_DateDayKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDateDayFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_DateDayKeySC, "DateDay");
    atexit_atonexit(atexit_PipboyPlayerInfoData_DateDayKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_DateDayKeySC

// @f4 0x142a925b0  game/interface/PipboyPlayerInfoData.cpp:56
namespace ns_init_PipboyPlayerInfoData_DateMonthKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_DateMonthKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_DateMonthKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDateMonthFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_DateMonthKeySC, "DateMonth");
    atexit_atonexit(atexit_PipboyPlayerInfoData_DateMonthKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_DateMonthKeySC

// @f4 0x142a925e0  game/interface/PipboyPlayerInfoData.cpp:58
namespace ns_init_PipboyPlayerInfoData_DateYearKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_DateYearKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_DateYearKeySC();

// src: The initializer's string literal supplies the name.
void InitializeDateYearFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_DateYearKeySC, "DateYear");
    atexit_atonexit(atexit_PipboyPlayerInfoData_DateYearKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_DateYearKeySC

// @f4 0x142a92610  game/interface/PipboyPlayerInfoData.cpp:54
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_ExperiencePercentKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_ExperiencePercentKeySC();

// src: The initializer's string literal supplies the name.
void InitializeXPProgressPctFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_ExperiencePercentKeySC, "XPProgressPct");
    atexit_atonexit(atexit_PipboyPlayerInfoData_ExperiencePercentKeySC);
}

// @f4 0x142a92640  game/interface/PipboyPlayerInfoData.cpp:49
namespace ns_init_PipboyPlayerInfoData_GoldKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_GoldKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_GoldKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCapsFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_GoldKeySC, "Caps");
    atexit_atonexit(atexit_PipboyPlayerInfoData_GoldKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_GoldKeySC

// @f4 0x142a92700  game/interface/PipboyPlayerInfoData.cpp:47
namespace ns_init_PipboyPlayerInfoData_InventoryEncumbranceKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_InventoryEncumbranceKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_InventoryEncumbranceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeCurrWeightFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_InventoryEncumbranceKeySC, "CurrWeight");
    atexit_atonexit(atexit_PipboyPlayerInfoData_InventoryEncumbranceKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_InventoryEncumbranceKeySC

// @f4 0x142a92730  game/interface/PipboyPlayerInfoData.cpp:53
namespace ns_init_PipboyPlayerInfoData_LevelKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_LevelKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_LevelKeySC();

// src: The initializer's string literal supplies the name.
void InitializeXPLevelFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_LevelKeySC, "XPLevel");
    atexit_atonexit(atexit_PipboyPlayerInfoData_LevelKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_LevelKeySC

// @f4 0x142a92760  game/interface/PipboyPlayerInfoData.cpp:52
namespace ns_init_PipboyPlayerInfoData_MaxActionPointKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_MaxActionPointKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_MaxActionPointKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxAPFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_MaxActionPointKeySC, "MaxAP");
    atexit_atonexit(atexit_PipboyPlayerInfoData_MaxActionPointKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_MaxActionPointKeySC

// @f4 0x142a92790  game/interface/PipboyPlayerInfoData.cpp:46
namespace ns_init_PipboyPlayerInfoData_MaxHealthKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_MaxHealthKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_MaxHealthKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxHPFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_MaxHealthKeySC, "MaxHP");
    atexit_atonexit(atexit_PipboyPlayerInfoData_MaxHealthKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_MaxHealthKeySC

// @f4 0x142a927c0  game/interface/PipboyPlayerInfoData.cpp:48
namespace ns_init_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC();

// src: The initializer's string literal supplies the name.
void InitializeMaxWeightFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC, "MaxWeight");
    atexit_atonexit(atexit_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC

// @f4 0x142a92820  game/interface/PipboyPlayerInfoData.cpp:50
namespace ns_init_PipboyPlayerInfoData_PerkPointsKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_PerkPointsKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_PerkPointsKeySC();

// src: The initializer's string literal supplies the name.
void InitializePerkPointsFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_PerkPointsKeySC, "PerkPoints");
    atexit_atonexit(atexit_PipboyPlayerInfoData_PerkPointsKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_PerkPointsKeySC

// @f4 0x142a92850  game/interface/PipboyPlayerInfoData.cpp:55
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_PlayerNameKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_PlayerNameKeySC();

// src: The initializer's string literal supplies the name.
void InitializePlayerNameFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_PlayerNameKeySC, "PlayerName");
    atexit_atonexit(atexit_PipboyPlayerInfoData_PlayerNameKeySC);
}

// @f4 0x142a92880  game/interface/PipboyPlayerInfoData.cpp:62
namespace ns_init_PipboyPlayerInfoData_SlotResistKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_SlotResistKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_SlotResistKeySC();

// src: The initializer's string literal supplies the name.
void InitializeSlotResistsFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_SlotResistKeySC, "SlotResists");
    atexit_atonexit(atexit_PipboyPlayerInfoData_SlotResistKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_SlotResistKeySC

// @f4 0x142a928b0  game/interface/PipboyPlayerInfoData.cpp:59
namespace ns_init_PipboyPlayerInfoData_TimeHourKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TimeHourKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_TimeHourKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTimeHourFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_TimeHourKeySC, "TimeHour");
    atexit_atonexit(atexit_PipboyPlayerInfoData_TimeHourKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_TimeHourKeySC

// @f4 0x142a928e0  game/interface/PipboyPlayerInfoData.cpp:60
namespace ns_init_PipboyPlayerInfoData_TotalDamageKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TotalDamageKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_TotalDamageKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTotalDamagesFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_TotalDamageKeySC, "TotalDamages");
    atexit_atonexit(atexit_PipboyPlayerInfoData_TotalDamageKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_TotalDamageKeySC

// @f4 0x142a92910  game/interface/PipboyPlayerInfoData.cpp:61
namespace ns_init_PipboyPlayerInfoData_TotalResistKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TotalResistKeySC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PipboyPlayerInfoData_TotalResistKeySC();

// src: The initializer's string literal supplies the name.
void InitializeTotalResistsFixedString()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_TotalResistKeySC, "TotalResists");
    atexit_atonexit(atexit_PipboyPlayerInfoData_TotalResistKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_TotalResistKeySC

// @f4 0x142a92940  game/interface/PipboyPlayerInfoData.cpp:63
namespace ns_init_PipboyPlayerInfoData_TypeKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_TypeKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPlayerInfoData_TypeKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPlayerInfoData_TypeKeySC()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_TypeKeySC, "type");
    atexit_atonexit(atexit_PipboyPlayerInfoData_TypeKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_TypeKeySC

// @f4 0x142a92970  game/interface/PipboyPlayerInfoData.cpp:64
namespace ns_init_PipboyPlayerInfoData_ValueKeySC {
class BSFixedString;

extern BSFixedString PipboyPlayerInfoData_ValueKeySC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_PipboyPlayerInfoData_ValueKeySC();
extern int atexit_atonexit(void (*cleanup)());

void init_PipboyPlayerInfoData_ValueKeySC()
{
    BSFixedString_ctor_char(&PipboyPlayerInfoData_ValueKeySC, "value");
    atexit_atonexit(atexit_PipboyPlayerInfoData_ValueKeySC);
}
}   // namespace ns_init_PipboyPlayerInfoData_ValueKeySC

// @f4 0x142a929a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PipboyPlayerInfoData {
extern float DEG_1_PipboyPlayerInfoData;
extern float real_41700000;
extern float DEG_15_PipboyPlayerInfoData;

void init_DEG_15_PipboyPlayerInfoData()
{
	DEG_15_PipboyPlayerInfoData = real_41700000 * DEG_1_PipboyPlayerInfoData;
}
}   // namespace ns_init_DEG_15_PipboyPlayerInfoData

// @f4 0x142a929c0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PipboyPlayerInfoData;
extern float DEG_1_PipboyPlayerInfoData;

void init_DEG_1_PipboyPlayerInfoData()
{
    DEG_1_PipboyPlayerInfoData = DEG_TO_RAD_PipboyPlayerInfoData;
}

// @f4 0x142a929e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PipboyPlayerInfoData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PipboyPlayerInfoData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PipboyPlayerInfoData, 0);
}

// @f4 0x142a929f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPlayerInfoData {
extern float fHk2BSScaleSC_PipboyPlayerInfoData;
extern float fBS2HkScaleSC_PipboyPlayerInfoData;

float init_bhkConvert_fBS2HkScaleSC_PipboyPlayerInfoData()
{
    fBS2HkScaleSC_PipboyPlayerInfoData = 1.0f / fHk2BSScaleSC_PipboyPlayerInfoData;
    return 1.0f / fHk2BSScaleSC_PipboyPlayerInfoData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PipboyPlayerInfoData

// @f4 0x142a92a10  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPlayerInfoData {
extern float DEG_15_PipboyPlayerInfoData;
extern float fMaxAngleToConsiderForwardC_PipboyPlayerInfoData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPlayerInfoData()
{
    fMaxAngleToConsiderForwardC_PipboyPlayerInfoData = DEG_15_PipboyPlayerInfoData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PipboyPlayerInfoData

// @f4 0x142a92a30  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPlayerInfoData {
extern float DEG_1_PipboyPlayerInfoData;
extern float fSmallAngleS_PipboyPlayerInfoData;

void init_Movement_Constants_fSmallAngleS_PipboyPlayerInfoData()
{
    fSmallAngleS_PipboyPlayerInfoData = DEG_1_PipboyPlayerInfoData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PipboyPlayerInfoData

// @f4 0x142a92a50  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPlayerInfoData {
extern float DEG_1_PipboyPlayerInfoData;
extern float fSmallAngleSpeedS_PipboyPlayerInfoData;

void init_Movement_Constants_fSmallAngleSpeedS_PipboyPlayerInfoData()
{
    fSmallAngleSpeedS_PipboyPlayerInfoData = DEG_1_PipboyPlayerInfoData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PipboyPlayerInfoData

// @f4 0x142a92a70  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPlayerInfoData {
extern float fBS2HkScaleSC_PipboyPlayerInfoData;
extern float vBS2HkScaleSC_PipboyPlayerInfoData;
extern float vBS2HkScaleSC_m128_f32_1_PipboyPlayerInfoData;
extern float vBS2HkScaleSC_m128_f32_2_PipboyPlayerInfoData;

void init_bhkConvert_vBS2HkScaleSC_PipboyPlayerInfoData()
{
	vBS2HkScaleSC_PipboyPlayerInfoData = fBS2HkScaleSC_PipboyPlayerInfoData;
	vBS2HkScaleSC_m128_f32_1_PipboyPlayerInfoData = fBS2HkScaleSC_PipboyPlayerInfoData;
	vBS2HkScaleSC_m128_f32_2_PipboyPlayerInfoData = fBS2HkScaleSC_PipboyPlayerInfoData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PipboyPlayerInfoData

// @f4 0x142a92aa0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyPlayerInfoData {
extern float fHk2BSScaleSC_PipboyPlayerInfoData;
extern float vHk2BSScaleSC_PipboyPlayerInfoData;
extern float vHk2BSScaleSC_m128_f32_1_PipboyPlayerInfoData;
extern float vHk2BSScaleSC_m128_f32_2_PipboyPlayerInfoData;

void init_bhkConvert_vHk2BSScaleSC_PipboyPlayerInfoData()
{
	vHk2BSScaleSC_PipboyPlayerInfoData = fHk2BSScaleSC_PipboyPlayerInfoData;
	vHk2BSScaleSC_m128_f32_1_PipboyPlayerInfoData = fHk2BSScaleSC_PipboyPlayerInfoData;
	vHk2BSScaleSC_m128_f32_2_PipboyPlayerInfoData = fHk2BSScaleSC_PipboyPlayerInfoData;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PipboyPlayerInfoData

// @f4 0x142bd3da0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_ActionPointKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_ActionPointKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_ActionPointKeySC); }

// @f4 0x142bd3db0
namespace ns_atexit_PipboyPlayerInfoData_CurrentHPGainKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_CurrentHPGainKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_CurrentHPGainKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_CurrentHPGainKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_CurrentHPGainKeySC

// @f4 0x142bd3dc0
namespace ns_atexit_PipboyPlayerInfoData_CurrentHealthKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_CurrentHealthKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_CurrentHealthKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_CurrentHealthKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_CurrentHealthKeySC

// @f4 0x142bd3dd0
namespace ns_atexit_PipboyPlayerInfoData_DateDayKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_DateDayKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_DateDayKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_DateDayKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_DateDayKeySC

// @f4 0x142bd3de0
namespace ns_atexit_PipboyPlayerInfoData_DateMonthKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_DateMonthKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_DateMonthKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_DateMonthKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_DateMonthKeySC

// @f4 0x142bd3df0
namespace ns_atexit_PipboyPlayerInfoData_DateYearKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_DateYearKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_DateYearKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_DateYearKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_DateYearKeySC

// @f4 0x142bd3e00
namespace ns_atexit_PipboyPlayerInfoData_ExperiencePercentKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_ExperiencePercentKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_ExperiencePercentKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_ExperiencePercentKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_ExperiencePercentKeySC

// @f4 0x142bd3e10
namespace ns_atexit_PipboyPlayerInfoData_GoldKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_GoldKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_GoldKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_GoldKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_GoldKeySC

// @f4 0x142bd3e20
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bd3e80
namespace ns_atexit_PipboyPlayerInfoData_InventoryEncumbranceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_InventoryEncumbranceKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_InventoryEncumbranceKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_InventoryEncumbranceKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_InventoryEncumbranceKeySC

// @f4 0x142bd3e90
namespace ns_atexit_PipboyPlayerInfoData_LevelKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_LevelKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_LevelKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_LevelKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_LevelKeySC

// @f4 0x142bd3ea0
namespace ns_atexit_PipboyPlayerInfoData_MaxActionPointKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_MaxActionPointKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_MaxActionPointKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_MaxActionPointKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_MaxActionPointKeySC

// @f4 0x142bd3eb0
namespace ns_atexit_PipboyPlayerInfoData_MaxHealthKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_MaxHealthKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_MaxHealthKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_MaxHealthKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_MaxHealthKeySC

// @f4 0x142bd3ec0
namespace ns_atexit_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_MaxInventoryEncumbranceKeySC

// @f4 0x142bd3f00
namespace ns_atexit_PipboyPlayerInfoData_PerkPointsKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_PerkPointsKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_PerkPointsKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_PerkPointsKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_PerkPointsKeySC

// @f4 0x142bd3f10
namespace ns_atexit_PipboyPlayerInfoData_PlayerNameKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_PlayerNameKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_PlayerNameKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_PlayerNameKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_PlayerNameKeySC

// @f4 0x142bd3f20
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_SlotResistKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_SlotResistKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_SlotResistKeySC); }

// @f4 0x142bd3f30
namespace ns_atexit_PipboyPlayerInfoData_TimeHourKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TimeHourKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_TimeHourKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TimeHourKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_TimeHourKeySC

// @f4 0x142bd3f40
namespace ns_atexit_PipboyPlayerInfoData_TotalDamageKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TotalDamageKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_TotalDamageKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TotalDamageKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_TotalDamageKeySC

// @f4 0x142bd3f50
namespace ns_atexit_PipboyPlayerInfoData_TotalResistKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TotalResistKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_TotalResistKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TotalResistKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_TotalResistKeySC

// @f4 0x142bd3f60
namespace ns_atexit_PipboyPlayerInfoData_TypeKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_TypeKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_TypeKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_TypeKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_TypeKeySC

// @f4 0x142bd3f70
namespace ns_atexit_PipboyPlayerInfoData_ValueKeySC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PipboyPlayerInfoData_ValueKeySC;
void BSFixedString_dtor(void *object);

void atexit_PipboyPlayerInfoData_ValueKeySC() { BSFixedString_dtor(&PipboyPlayerInfoData_ValueKeySC); }
}   // namespace ns_atexit_PipboyPlayerInfoData_ValueKeySC
