// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <float.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include <type_traits>
#include <emmintrin.h>
#include <new>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/RefCounted.h"
#include "shared/TwoPointers.h"
#include "NiAVObject.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingSolution.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "shared/IMovementPlayerControlsFilter.h"
#include "shared/BGSEquipIndex.h"
#include "fields/CombatManager.h"
#include "types/BGSActorCellEvent.h"
#include "types/DialoguePackage.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/MenuModeChangeEvent.h"
#include "enums/ACTOR_COMBAT_STATE.h"
#include "enums/BSContainer.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/GUN_STATE.h"
#include "types/ActionInput.h"

// @f4 0x140efaff0  bsmain/BSModelDB.h:365
TwoPointers* PlayerCharacter_Combat_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140efb010  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool PlayerCharacter_Combat_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::PlayerCharacter_Combat_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140efb050  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:74
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_PlayerCharacter_Combat(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}

// @f4 0x140efb070  bsmain/BSQueuedResourceCollection.h:216
struct Pair { int value; };

Pair* PlayerCharacter_Combat_lambda_3917b636_ctor(Pair* self, Pair* other)
{
    self->value = other->value;
    return self;
}

// @f4 0x140efb080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_Combat_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PlayerCharacter_Combat_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_3917b636_operator_call

// @f4 0x140efb0d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_Combat_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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

// @f4 0x140efbc20  game/ai/PlayerCharacter_Combat.cpp:201
// Forwards to the attached component at offset 0xC78, when there is one.

struct Component
{
	void CombatGroup_RemoveTarget_Actor();

	uint64_t unk00;  // 00
};

struct Owner
{
	void PlayerCharacter_RemoveActorFromPlayercombatList();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	uint64_t unk548;  // 548
	uint64_t unk550;  // 550
	uint64_t unk558;  // 558
	uint64_t unk560;  // 560
	uint64_t unk568;  // 568
	uint64_t unk570;  // 570
	uint64_t unk578;  // 578
	uint64_t unk580;  // 580
	uint64_t unk588;  // 588
	uint64_t unk590;  // 590
	uint64_t unk598;  // 598
	uint64_t unk5A0;  // 5A0
	uint64_t unk5A8;  // 5A8
	uint64_t unk5B0;  // 5B0
	uint64_t unk5B8;  // 5B8
	uint64_t unk5C0;  // 5C0
	uint64_t unk5C8;  // 5C8
	uint64_t unk5D0;  // 5D0
	uint64_t unk5D8;  // 5D8
	uint64_t unk5E0;  // 5E0
	uint64_t unk5E8;  // 5E8
	uint64_t unk5F0;  // 5F0
	uint64_t unk5F8;  // 5F8
	uint64_t unk600;  // 600
	uint64_t unk608;  // 608
	uint64_t unk610;  // 610
	uint64_t unk618;  // 618
	uint64_t unk620;  // 620
	uint64_t unk628;  // 628
	uint64_t unk630;  // 630
	uint64_t unk638;  // 638
	uint64_t unk640;  // 640
	uint64_t unk648;  // 648
	uint64_t unk650;  // 650
	uint64_t unk658;  // 658
	uint64_t unk660;  // 660
	uint64_t unk668;  // 668
	uint64_t unk670;  // 670
	uint64_t unk678;  // 678
	uint64_t unk680;  // 680
	uint64_t unk688;  // 688
	uint64_t unk690;  // 690
	uint64_t unk698;  // 698
	uint64_t unk6A0;  // 6A0
	uint64_t unk6A8;  // 6A8
	uint64_t unk6B0;  // 6B0
	uint64_t unk6B8;  // 6B8
	uint64_t unk6C0;  // 6C0
	uint64_t unk6C8;  // 6C8
	uint64_t unk6D0;  // 6D0
	uint64_t unk6D8;  // 6D8
	uint64_t unk6E0;  // 6E0
	uint64_t unk6E8;  // 6E8
	uint64_t unk6F0;  // 6F0
	uint64_t unk6F8;  // 6F8
	uint64_t unk700;  // 700
	uint64_t unk708;  // 708
	uint64_t unk710;  // 710
	uint64_t unk718;  // 718
	uint64_t unk720;  // 720
	uint64_t unk728;  // 728
	uint64_t unk730;  // 730
	uint64_t unk738;  // 738
	uint64_t unk740;  // 740
	uint64_t unk748;  // 748
	uint64_t unk750;  // 750
	uint64_t unk758;  // 758
	uint64_t unk760;  // 760
	uint64_t unk768;  // 768
	uint64_t unk770;  // 770
	uint64_t unk778;  // 778
	uint64_t unk780;  // 780
	uint64_t unk788;  // 788
	uint64_t unk790;  // 790
	uint64_t unk798;  // 798
	uint64_t unk7A0;  // 7A0
	uint64_t unk7A8;  // 7A8
	uint64_t unk7B0;  // 7B0
	uint64_t unk7B8;  // 7B8
	uint64_t unk7C0;  // 7C0
	uint64_t unk7C8;  // 7C8
	uint64_t unk7D0;  // 7D0
	uint64_t unk7D8;  // 7D8
	uint64_t unk7E0;  // 7E0
	uint64_t unk7E8;  // 7E8
	uint64_t unk7F0;  // 7F0
	uint64_t unk7F8;  // 7F8
	uint64_t unk800;  // 800
	uint64_t unk808;  // 808
	uint64_t unk810;  // 810
	uint64_t unk818;  // 818
	uint64_t unk820;  // 820
	uint64_t unk828;  // 828
	uint64_t unk830;  // 830
	uint64_t unk838;  // 838
	uint64_t unk840;  // 840
	uint64_t unk848;  // 848
	uint64_t unk850;  // 850
	uint64_t unk858;  // 858
	uint64_t unk860;  // 860
	uint64_t unk868;  // 868
	uint64_t unk870;  // 870
	uint64_t unk878;  // 878
	uint64_t unk880;  // 880
	uint64_t unk888;  // 888
	uint64_t unk890;  // 890
	uint64_t unk898;  // 898
	uint64_t unk8A0;  // 8A0
	uint64_t unk8A8;  // 8A8
	uint64_t unk8B0;  // 8B0
	uint64_t unk8B8;  // 8B8
	uint64_t unk8C0;  // 8C0
	uint64_t unk8C8;  // 8C8
	uint64_t unk8D0;  // 8D0
	uint64_t unk8D8;  // 8D8
	uint64_t unk8E0;  // 8E0
	uint64_t unk8E8;  // 8E8
	uint64_t unk8F0;  // 8F0
	uint64_t unk8F8;  // 8F8
	uint64_t unk900;  // 900
	uint64_t unk908;  // 908
	uint64_t unk910;  // 910
	uint64_t unk918;  // 918
	uint64_t unk920;  // 920
	uint64_t unk928;  // 928
	uint64_t unk930;  // 930
	uint64_t unk938;  // 938
	uint64_t unk940;  // 940
	uint64_t unk948;  // 948
	uint64_t unk950;  // 950
	uint64_t unk958;  // 958
	uint64_t unk960;  // 960
	uint64_t unk968;  // 968
	uint64_t unk970;  // 970
	uint64_t unk978;  // 978
	uint64_t unk980;  // 980
	uint64_t unk988;  // 988
	uint64_t unk990;  // 990
	uint64_t unk998;  // 998
	uint64_t unk9A0;  // 9A0
	uint64_t unk9A8;  // 9A8
	uint64_t unk9B0;  // 9B0
	uint64_t unk9B8;  // 9B8
	uint64_t unk9C0;  // 9C0
	uint64_t unk9C8;  // 9C8
	uint64_t unk9D0;  // 9D0
	uint64_t unk9D8;  // 9D8
	uint64_t unk9E0;  // 9E0
	uint64_t unk9E8;  // 9E8
	uint64_t unk9F0;  // 9F0
	uint64_t unk9F8;  // 9F8
	uint64_t unkA00;  // A00
	uint64_t unkA08;  // A08
	uint64_t unkA10;  // A10
	uint64_t unkA18;  // A18
	uint64_t unkA20;  // A20
	uint64_t unkA28;  // A28
	uint64_t unkA30;  // A30
	uint64_t unkA38;  // A38
	uint64_t unkA40;  // A40
	uint64_t unkA48;  // A48
	uint64_t unkA50;  // A50
	uint64_t unkA58;  // A58
	uint64_t unkA60;  // A60
	uint64_t unkA68;  // A68
	uint64_t unkA70;  // A70
	uint64_t unkA78;  // A78
	uint64_t unkA80;  // A80
	uint64_t unkA88;  // A88
	uint64_t unkA90;  // A90
	uint64_t unkA98;  // A98
	uint64_t unkAA0;  // AA0
	uint64_t unkAA8;  // AA8
	uint64_t unkAB0;  // AB0
	uint64_t unkAB8;  // AB8
	uint64_t unkAC0;  // AC0
	uint64_t unkAC8;  // AC8
	uint64_t unkAD0;  // AD0
	uint64_t unkAD8;  // AD8
	uint64_t unkAE0;  // AE0
	uint64_t unkAE8;  // AE8
	uint64_t unkAF0;  // AF0
	uint64_t unkAF8;  // AF8
	uint64_t unkB00;  // B00
	uint64_t unkB08;  // B08
	uint64_t unkB10;  // B10
	uint64_t unkB18;  // B18
	uint64_t unkB20;  // B20
	uint64_t unkB28;  // B28
	uint64_t unkB30;  // B30
	uint64_t unkB38;  // B38
	uint64_t unkB40;  // B40
	uint64_t unkB48;  // B48
	uint64_t unkB50;  // B50
	uint64_t unkB58;  // B58
	uint64_t unkB60;  // B60
	uint64_t unkB68;  // B68
	uint64_t unkB70;  // B70
	uint64_t unkB78;  // B78
	uint64_t unkB80;  // B80
	uint64_t unkB88;  // B88
	uint64_t unkB90;  // B90
	uint64_t unkB98;  // B98
	uint64_t unkBA0;  // BA0
	uint64_t unkBA8;  // BA8
	uint64_t unkBB0;  // BB0
	uint64_t unkBB8;  // BB8
	uint64_t unkBC0;  // BC0
	uint64_t unkBC8;  // BC8
	uint64_t unkBD0;  // BD0
	uint64_t unkBD8;  // BD8
	uint64_t unkBE0;  // BE0
	uint64_t unkBE8;  // BE8
	uint64_t unkBF0;  // BF0
	uint64_t unkBF8;  // BF8
	uint64_t unkC00;  // C00
	uint64_t unkC08;  // C08
	uint64_t unkC10;  // C10
	uint64_t unkC18;  // C18
	uint64_t unkC20;  // C20
	uint64_t unkC28;  // C28
	uint64_t unkC30;  // C30
	uint64_t unkC38;  // C38
	uint64_t unkC40;  // C40
	uint64_t unkC48;  // C48
	uint64_t unkC50;  // C50
	uint64_t unkC58;  // C58
	uint64_t unkC60;  // C60
	uint64_t unkC68;  // C68
	uint64_t unkC70;  // C70
	Component* component;  // C78
};

void Owner::PlayerCharacter_RemoveActorFromPlayercombatList()
{
	if (component)
		component->CombatGroup_RemoveTarget_Actor();
}

// @f4 0x140efbc40  game/ai/PlayerCharacter_Combat.cpp:209
namespace ns_PlayerCharacter_AddActorToPlayerCombatList {
class Actor;
extern "C" void* CombatManager_CreateCombatGroup(void* self);
extern "C" void CombatGroup_AddMember(void* self, void* obj);
extern "C" void CombatGroup_AddTarget(void* self, void* arg);
extern "C" void Actor_NotifyCombatStateChanged(void* self, int flag);
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatManager;

class CombatGroup;
struct PlayerCharacter {
    uint8_t unk00[0xc78];
    void* pCombatGroup;
};

extern "C" void PlayerCharacter_AddActorToPlayerCombatList(PlayerCharacter* self, Actor* apActor)
{
    bool created = (self->pCombatGroup == nullptr);
    if (created) {
        void* obj = CombatManager_CreateCombatGroup(BSTSingletonSDMBase_pinstanceS_CombatManager);
        self->pCombatGroup = obj;
        CombatGroup_AddMember(obj, self);
    }
    CombatGroup_AddTarget(self->pCombatGroup, apActor);
    if (created) {
        Actor_NotifyCombatStateChanged(self, ACTOR_COMBAT_STATE_COMBAT);
    }
}
}   // namespace ns_PlayerCharacter_AddActorToPlayerCombatList

// @f4 0x140efbcc0  game/ai/PlayerCharacter_Combat.cpp:274
namespace ns_PlayerCharacter_UpdatePlayerCombat {
class ActorValueInfo;
class ActorValue {
public:
  char pad[0xd8];
  ActorValueInfo *pInfo;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class AIProcess {
public:
  void SetRegenDelay(const ActorValueInfo &arInfo, float afValue);
  void SetNumberGuardsArresting(bool abValue);
};
class Actor;
class CombatGroup {
public:
  char pad[0x18];
  unsigned uiTargetCount;
  void RemoveMember(Actor *apActor);
};
template <int INDEX_BITS, int AGE_BITS> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
  Untyped kHandle;
  BSPointerHandle(const BSPointerHandle &arHandle) : kHandle(arHandle.kHandle) {}
};
enum ACTOR_COMBAT_STATE { ACTOR_COMBAT_STATE_NONE };
class CombatPositionMap {
public:
  enum POSITION { POSITION_0, POSITION_1, POSITION_2 };
  void UnreservePosition(BSPointerHandle<Actor> ahActor, POSITION aePosition);
  void ReservePosition(Actor *apActor, const NiPoint3 &arLocation, POSITION aePosition);
};
class PlayerEvaluateCombatFunctor {
public:
  PlayerEvaluateCombatFunctor() : uiCount(0), uiCombatCount(0) {}
  unsigned uiCount;
  unsigned uiCombatCount;
};
class CombatManager {
public:
  template <class T> void ForEachCombatGroupMember(T &arFunctor) const;
};
struct PickRefStateChangedEvent {
  bool bA;
  bool bB;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};
struct PickRefEventSource {
  char pad[0x10];
  BSTEventSource<PickRefStateChangedEvent> kSource;
};
extern PickRefEventSource *BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void *apStorage, void *apArg);
extern PickRefEventSource *BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern char *BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
inline PickRefEventSource *GetPickRefEventSource() {
  if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
    BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
  return BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
}
extern CombatManager *BSTSingletonSDMBase_pinstanceS_CombatManager;
extern CombatPositionMap *BSTSingletonSDMBase_pinstanceS_CombatPositionMap;
extern BSPointerHandle<Actor> hPlayer_2;
class Actor {
public:
  char pad0[0xd0];
  NiPoint3 location;
  char pad1[0x300 - 0xdc];
  AIProcess *currentProcess;
  void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState);
  float GetDamagedActorValueRegenDelay(const ActorValueInfo &arInfo) const;
  void ResetRegenDelay(const ActorValueInfo &arInfo,
                       const ActorValueInfo &arDamagedInfo) {
    currentProcess->SetRegenDelay(
        arInfo, GetDamagedActorValueRegenDelay(arDamagedInfo));
  }
};
class PlayerCharacter : public Actor {
public:
  char pad2[0xc78 - 0x308];
  CombatGroup *pCombatGroup;
  char pad3[0xcb4 - 0xc80];
  float fCombatTimer;
  char pad4[0xcc4 - 0xcb8];
  unsigned uiNumberOfCombatTargets;
  char pad5[0xdff - 0xcc8];
  unsigned char bInCombat : 1;
  unsigned char bPositionReserved : 1;
  void UpdatePlayerCombat(float afDelta);
  bool EvaluateCombat() {
    PlayerEvaluateCombatFunctor functor;
    BSTSingletonSDMBase_pinstanceS_CombatManager->ForEachCombatGroupMember(functor);
    uiNumberOfCombatTargets = functor.uiCount;
    return functor.uiCombatCount != 0;
  }
};
// src: PC_PDB_2019 0x140efbcc0
void PlayerCharacter::UpdatePlayerCombat(float afDelta) {
  if (pCombatGroup && !pCombatGroup->uiTargetCount) {
    pCombatGroup->RemoveMember(this);
    pCombatGroup = 0;
    NotifyCombatStateChanged(ACTOR_COMBAT_STATE_NONE);
  }
  if (pCombatGroup)
    fCombatTimer += afDelta;
  else
    fCombatTimer = 0;
  if (EvaluateCombat() || (pCombatGroup && pCombatGroup->uiTargetCount)) {
    if (!bPositionReserved) {
      PickRefStateChangedEvent functor = {true, true};
      GetPickRefEventSource()->kSource.Notify(functor);
    }
    BSTSingletonSDMBase_pinstanceS_CombatPositionMap->ReservePosition(this, location, CombatPositionMap::POSITION_0);
    bPositionReserved = true;
  } else {
    if (bPositionReserved && currentProcess) {
      BSTSingletonSDMBase_pinstanceS_CombatPositionMap->UnreservePosition(hPlayer_2, CombatPositionMap::POSITION_2);
      ResetRegenDelay(*BSTSingletonImplicit_ActorValue_QInstance().pInfo, *BSTSingletonImplicit_ActorValue_QInstance().pInfo);
    }
    bPositionReserved = false;
    if (currentProcess)
      currentProcess->SetNumberGuardsArresting(false);
  }
}
}   // namespace ns_PlayerCharacter_UpdatePlayerCombat

// @f4 0x140efbe80  game/ai/PlayerCharacter_Combat.cpp:321
namespace ns_PlayerCharacter_StopPlayerCombat {
class PlayerCharacter;
extern "C" void CombatGroup_RemoveMember_Actor(void* a, void* b);
extern "C" void Actor_NotifyCombatStateChanged(void* self, int flag);

extern "C" void PlayerCharacter_StopPlayerCombat(PlayerCharacter* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0xC78);
    if (ptr != nullptr) {
        CombatGroup_RemoveMember_Actor(ptr, self);
        *reinterpret_cast<void**>(p + 0xC78) = nullptr;
        Actor_NotifyCombatStateChanged(self, ACTOR_COMBAT_STATE_NONE);
    }
}
}   // namespace ns_PlayerCharacter_StopPlayerCombat

// @f4 0x140efbff0  game/ai/PlayerCharacter_Combat.cpp:404
namespace ns_PlayerCharacter_CheckValidTarget {
class PlayerCharacter;

// src: RTTI (slot 244 of PlayerCharacter's vtable); the function's name is not known. It returns true.
bool PlayerCharacter_CheckValidTarget(PlayerCharacter* object)
{
    return true;
}
}   // namespace ns_PlayerCharacter_CheckValidTarget

// @f4 0x140efc000  game/ai/PlayerCharacter_Combat.cpp:466
namespace ns_PlayerCharacter_CanUseCover {
struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x470];
    bool (__fastcall *Is3rdPersonVisible)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc000
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0x12c];           // 0x008
    unsigned int weaponStateBits;  // 0x134
};

struct TESObjectWEAP
{
    char pad[0x2cf];
    char eType;  // src: PDB 1.10.155
};

struct TBO_InstanceData  // src: PDB 1.10.155
{
    virtual ~TBO_InstanceData();
    volatile long refCount;  // BSIntrusiveRefCounted
};

struct BGSObjectInstanceT_TESObjectWEAP
{
    TESObjectWEAP* pObject;           // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

extern unsigned BGSEquipIndex_DEFAULT;

void Actor_GetCurrentWeapon(PlayerCharacter*, BGSObjectInstanceT_TESObjectWEAP*, int);  // Actor::GetCurrentWeapon

// PlayerCharacter::CanUseCover  // src: PC_PDB_2019 0x140efc000
extern "C" bool PlayerCharacter_CanUseCover(PlayerCharacter* player)
{
    BGSObjectInstanceT_TESObjectWEAP weapon;
    Actor_GetCurrentWeapon(player, &weapon, BGSEquipIndex_DEFAULT);

    bool canUse = !player->vtbl->Is3rdPersonVisible(player)
        && weapon.pObject != nullptr
        && (weapon.pObject->eType == 7 || weapon.pObject->eType == 9)
        && (((int)(player->weaponStateBits >> 1)) & 7) >= 3;

    TBO_InstanceData* instanceData = weapon.pInstanceData;
    if (instanceData != nullptr && _InterlockedDecrement(&instanceData->refCount) == 0)
        delete instanceData;

    return canUse;
}
}   // namespace ns_PlayerCharacter_CanUseCover

// @f4 0x140efc080  game/ai/PlayerCharacter_Combat.cpp:474
namespace ns_PlayerCharacter_UpdateCover {
extern float fPlayerCoverUpdateGunBlockedTime_uValue_str;
extern float fPlayerCoverPeekTime_uValue_str;

struct PlayerCoverData  // src: PDB 1.10.155
{
    enum PEEK_STATE
    {
        PEEK_UP = 0,
        PEEK_DOWN
    };

    NiPoint3 CoverLocation;  // 0x00
    NiPoint3 PeekLocation;   // 0x0C
    float fPeekTimer;        // 0x18
    float fUpdateTimer;      // 0x1C
    float fBlockedTimer;     // 0x20
    int ePeekState;          // 0x24
    bool bGunBlocked;        // 0x28
};

struct PlayerCharacter;

struct PlayerCharacterVtbl
{
    char pad[0x638];
    float (__fastcall *GetHeading)(PlayerCharacter*);
};

struct PlayerCharacter  // src: PC_PDB_2019 0x140efc080
{
    PlayerCharacterVtbl* vtbl;  // 0x000
    char pad1[0xc8];            // 0x008
    NiPoint3 Location;          // 0x0d0
    char pad2[0x5bc];           // 0x0dc
    PlayerCoverData CoverData;  // 0x698
};

extern "C" {
bool PlayerCharacter_CanUseCover(PlayerCharacter*);
void PlayerCharacter_UpdateGunBlocked(PlayerCharacter*, float);
void Actor_ChangeGunState(PlayerCharacter*, int);
void BSUtilities_RotateVector(NiPoint3*, float, unsigned int);
void Actor_Move(PlayerCharacter*, float, const NiPoint3*, bool);
}

// PlayerCharacter::UpdateCover  // src: PC_PDB_2019 0x140efc080
extern "C" void PlayerCharacter_UpdateCover(PlayerCharacter* player, float afDelta)
{
    if (PlayerCharacter_CanUseCover(player))
    {
        float updateTimer = afDelta + player->CoverData.fUpdateTimer;
        player->CoverData.fUpdateTimer = updateTimer;
        if (updateTimer >= fPlayerCoverUpdateGunBlockedTime_uValue_str)
        {
            PlayerCharacter_UpdateGunBlocked(player, updateTimer);
            player->CoverData.fUpdateTimer = 0.0f;
        }

        float peekTimer = player->CoverData.fPeekTimer;
        if (peekTimer >= 0.0f)
        {
            if (peekTimer >= fPlayerCoverPeekTime_uValue_str)
            {
                player->CoverData.fPeekTimer = -FLT_MAX;
                return;
            }

            bool peekUp = player->CoverData.ePeekState == PlayerCoverData::PEEK_UP;
            float newTimer = peekTimer + afDelta;
            player->CoverData.fPeekTimer = newTimer;
            NiPoint3* source = &player->CoverData.PeekLocation;
            if (peekUp)
                source = &player->CoverData.CoverLocation;

            float ratio = newTimer / fPlayerCoverPeekTime_uValue_str;
            if (ratio >= 1.0f)
                ratio = 1.0f;
            __m128 scale = _mm_set1_ps(ratio);

            __declspec(align(16)) NiPoint3 vec;
            vec.x = source->x - player->Location.x;
            vec.y = source->y - player->Location.y;
            vec.z = source->z - player->Location.z;
            __m128 v = _mm_mul_ps(_mm_load_ps(&vec.x), scale);
            _mm_store_ss(&vec.x, v);
            _mm_store_ss(&vec.y, _mm_shuffle_ps(v, v, 0x55));
            _mm_store_ss(&vec.z, _mm_shuffle_ps(v, v, 0xAA));

            float heading = player->vtbl->GetHeading(player);
            BSUtilities_RotateVector(&vec, heading, 2);
            Actor_Move(player, afDelta, &vec, false);
        }
    }
    else
    {
        if (player->CoverData.bGunBlocked)
        {
            Actor_ChangeGunState(player, GUN_STATE_NONE);
            player->CoverData.bGunBlocked = false;
        }
        else
        {
            player->CoverData.fPeekTimer = -FLT_MAX;
        }
    }
}
}   // namespace ns_PlayerCharacter_UpdateCover

// @f4 0x140efcc20  game/ai/PlayerCharacter_Combat.cpp:634
namespace ns_PlayerCharacter_EnterIronSights {
class TBO_InstanceData
{
public:
    virtual void* Destroy(uint32_t flags);

    long uiRefCount;
};

class BGSKeywordForm
{
public:
    virtual void Slot00();
    virtual bool HasKeyword(void* keyword, TBO_InstanceData* instance);
};

struct ActorData
{
    uint8_t unk000[0x158];
    BGSKeywordForm keywords;
};

struct LookupResult
{
    ActorData* actor;
    TBO_InstanceData* instance;

    void Release()
    {
        TBO_InstanceData* current = instance;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
            current->Destroy(1);
    }
};

struct ActorManager
{
    LookupResult Actor_GetCurrentWeapon(uint32_t handle);
};

struct SoundGroup
{
    uint8_t unk00[0x20];
    void* sound;
};

struct TaskQueue;

extern ActorManager* pPlayer_2;
extern uint32_t BGSEquipIndex_DEFAULT;
extern TaskQueue* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* PlayerCoverSoundWeaponAKeyword_pForm;
extern SoundGroup PlayerCoverSoundWeaponAIn;
extern SoundGroup PlayerCoverSoundWeaponDefaultIn;

void PlayerControls_DoAction(TaskQueue* queue, uint32_t id, uint32_t priority);
void UIUtils_PlayMenuSound_BGSSoundDescriptorForm(void* sound, bool play);

struct PlayerCharacter
{
    uint8_t unk000[0x6b0];
    uint32_t CoverData_fPeekTimer;
    uint8_t unk6B4[8];
    uint32_t CoverData_ePeekState;
    bool CoverData_bGunBlocked;

    bool PlayerCharacter_CanUseCover();
    bool PlayerCharacter_CanEnterIronSights();
    void PlayerCharacter_EnterIronSights();
};

void PlayerCharacter::PlayerCharacter_EnterIronSights()
{
    if (!PlayerCharacter_CanUseCover())
        return;
    if (CoverData_ePeekState == 0 && (!PlayerCharacter_CanEnterIronSights() || !CoverData_bGunBlocked))
        return;
    if (CoverData_ePeekState == 1)
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_SNEAK, ActionInput::AP_TRY);
    else
        CoverData_fPeekTimer = 0;
    LookupResult result = pPlayer_2->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    if (result.actor)
    {
        SoundGroup* group = !result.actor->keywords.HasKeyword(PlayerCoverSoundWeaponAKeyword_pForm, result.instance) ? &PlayerCoverSoundWeaponDefaultIn : &PlayerCoverSoundWeaponAIn;
        UIUtils_PlayMenuSound_BGSSoundDescriptorForm(group->sound, true);
    }
    result.Release();
}
}   // namespace ns_PlayerCharacter_EnterIronSights

// @f4 0x140efcd10  game/ai/PlayerCharacter_Combat.cpp:650
namespace ns_PlayerCharacter_ExitIronSights {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

enum ACTOR_STANCE { kCrouchedStance = 1 };
enum ACTOR_STANCE_MODIFIER { kUnmodifiedStance = 0 };

class ActorStance {
public:
    ActorStance(ACTOR_STANCE stance, ACTOR_STANCE_MODIFIER modifier, bool graphStance)
        : stance(static_cast<uint8_t>(stance)), modifier(static_cast<uint8_t>(modifier)), graphStance(graphStance)
    {}

private:
    uint8_t stance;
    uint8_t modifier;
    bool graphStance;
};

enum DEFAULT_OBJECT { kActionSneak = 0x30 };
class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

extern "C" PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern "C" const float fPlayerCoverPeekMaxMovementDistance_uValue_str;
extern "C" const float fPlayerCoverGunBlockedDistance_uValue_str;
extern "C" const float real_3f800000;
extern "C" void GetLineOfFireData(float distance, NiPoint3& origin, NiPoint3& ray);
extern "C" float CalculatePickHitFraction(const NiPoint3& origin, const NiPoint3& ray, bool useWeapon);

class Actor {
public:
    float GetStanceEyeLevel(const ActorStance& stance) const;

protected:
    enum { kStanceMask = 0x3800, kSneaking = 0x800 };
    bool IsSneaking() const { return (movementState & kStanceMask) == kSneaking; }

    unsigned char beforePosition[0xd0];
    NiPoint3A position;
    unsigned char beforeMovementState[0x134 - 0xe0];
    unsigned int movementState;
};

class PlayerCharacter : public Actor {
public:
    void ExitIronSights();
    bool CanUseCover() const;
    void UpdateGunBlocked(float amount);

private:
    enum CoverState { kNoCover, kCoverCrouch };
    unsigned char beforePlayerFields[0x6a4 - 0x140];
    NiPoint3 coverPosition;
    float coverOffset;
    unsigned char beforeCoverState[8];
    CoverState coverState;
};

// src: PC_PDB_2019 0x140efcd10
void PlayerCharacter::ExitIronSights()
{
    if (!CanUseCover() || coverState == kNoCover)
        return;
    {
        const float coverX = coverPosition.x;
        const float coverY = coverPosition.y;
        const __m128 playerPosition = _mm_load_ps(&position.x);
        NiPoint3A vector(coverX, coverY, coverPosition.z);
        const __m128 delta = _mm_sub_ps(playerPosition, _mm_load_ps(&vector.x));
        const float radiusSquared = fPlayerCoverPeekMaxMovementDistance_uValue_str * fPlayerCoverPeekMaxMovementDistance_uValue_str;
        const float deltaX = _mm_cvtss_f32(delta);
        const float deltaY = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
        const float distanceSquared = deltaY * deltaY + deltaX * deltaX;
        if (!(distanceSquared >= radiusSquared)) {
            if (coverState != kCoverCrouch)
                coverOffset = 0.0f;
            else if (!IsSneaking())
                BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kActionSneak, ActionInput::kTry);
        } else if (coverState == kCoverCrouch && !IsSneaking()) {
            NiPoint3 location;
            GetLineOfFireData(fPlayerCoverGunBlockedDistance_uValue_str, location, vector);
            const ActorStance crouch(kCrouchedStance, kUnmodifiedStance, false);
            const float eyeHeight = GetStanceEyeLevel(crouch);
            const NiPoint3 crouchedOrigin = { location.x, location.y, eyeHeight + position.z };
            if (!(CalculatePickHitFraction(crouchedOrigin, vector, true) >= real_3f800000))
                BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kActionSneak, ActionInput::kTry);
        }
    }
    coverState = kNoCover;
    return UpdateGunBlocked(0.0f);
}
}   // namespace ns_PlayerCharacter_ExitIronSights

// @f4 0x140efd190  game/ai/PlayerCharacter_Combat.cpp:193
namespace ns_PlayerCharacter_GetNumberActorsInCombat {
struct PlayerCharacter {
    char m_pad_0x0[0xc78];
    char* pCombatGroup;
    int GetNumberActorsInCombat();
};

int PlayerCharacter::GetNumberActorsInCombat() { return pCombatGroup ? *(int*)(pCombatGroup + 0x18) : 0; }
}   // namespace ns_PlayerCharacter_GetNumberActorsInCombat

// @f4 0x140efe5b0  game/ai/PlayerCharacter_Combat.cpp:1071
namespace ns_PlayerCharacter_GetAutoAimActor {
class Actor;
class TESObjectREFR;


// src: reasoned names for virtual methods preceding the scene object query
template <size_t Count, class Base>
class ReferenceVirtualSlots : public ReferenceVirtualSlots<Count - 1, Base> {
    virtual void UnmappedMethod(ReferenceVirtualSlots<Count, Base>*);
};

template <class Base>
class ReferenceVirtualSlots<0, Base> : public Base {};

class BaseFormVirtuals {
protected:
    virtual ~BaseFormVirtuals();
};


// src: RTTI
class TESObjectREFR : public ReferenceVirtualSlots<66, TESForm>, public BSHandleRefObject {
public:
    virtual NiAVObject* Get3D() const; // src: modding community

private:
    std::aligned_storage<0xe0, 8>::type referenceData; // src: reference state following the handle base
};

// src: RTTI
class Actor : public TESObjectREFR {
    std::aligned_storage<0x380, 8>::type actorData; // src: Actor extent in PlayerCharacter base layout
};

// src: PC_PDB_2019 0x140efe5b0
template <class T>
class NiPointer {
    friend class PlayerCharacter;

public:
    NiPointer() : m_pObject(nullptr) {}

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = m_pObject;
        if (previous != other.m_pObject) {
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x140023870
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
    Handle handle;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

// src: PC_PDB_2019 0x140efe5b0
class PlayerAutoAimActorEvent {
public:
    BSPointerHandle<Actor> actor; // src: actor handle stored in the event payload
};

template <class Event>
class BSTValueEventSource {
public:
    virtual ~BSTValueEventSource();

    Event value; // src: current event payload

private:
    BSSpinLock valueLock; // src: modding community
};

// src: PC_PDB_2019 0x140efe5b0
class AlchemyItem;
class BGSActorDeathEvent;
class BGSNote;
class OtherEventEnabledEvent;
class PickRefUpdateEvent;
class PositionPlayerEvent;
class TESClass;
class TESFaction;
class TESHitEvent;
class TESObjectCELL;
class TESQuestStageItem;
class TESWorldSpace;
class TeleportPath;
class UserEventEnabledEvent;
namespace PerkValueEvents {
struct PerkEntryUpdatedEvent;
}




// src: PC_PDB_2019 0x140efe5b0
struct __declspec(align(16)) NiPoint3A {
    float x;
    float y;
    float z;
};
struct HeapArrayLayout : BSTArrayHeapAllocator, BSTArrayBase {};
typedef std::aligned_storage<48, 8>::type HashMapLayout;
typedef std::aligned_storage<24, 8>::type PlayerCommandEventSourceLayout;
typedef std::aligned_storage<96, 8>::type PlayerTargetLocationLayout;
typedef std::aligned_storage<8, 4>::type BSSoundHandle;

// src: PC_PDB_2019 0x140efe5b0
class PlayerCharacter
    : public Actor
    , public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<MenuModeChangeEvent>
    , public BSTEventSink<UserEventEnabledEvent>
    , public BSTEventSink<OtherEventEnabledEvent>
    , public BSTEventSink<TESHitEvent>
    , public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>
    , public IMovementPlayerControlsFilter
    , public BSTEventSource<BGSActorCellEvent>
    , public BSTEventSource<BGSActorDeathEvent>
    , public BSTEventSource<PositionPlayerEvent>
    , public BSTEventSource<PickRefUpdateEvent>
{
public:
    void GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const;

private:
    BSSpinLock ActorToDisplayOnHUDLock;
    BSSpinLock QuestTargetLock;
    HashMapLayout CrimeGoldMap;
    HashMapLayout StolenItemValueMap;
    std::aligned_storage<44, 4>::type CoverData;
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;
    HashMapLayout FactionOwnerFriendsMap;
    NiPoint3A LastKnownGoodPosition;
    NiPoint3A LastKnownGoodNavmeshPosition;
    NiPoint3 BulletAutoAim;
    NiPoint3 CachedVelocity;
    HeapArrayLayout CurrentMapMarkers;
    HeapArrayLayout VelocityArray;
    HeapArrayLayout RunesCast;
    HeapArrayLayout pAnimationImageSpaceModifierA;
    HeapArrayLayout pAnimationImageSpaceInstanceA;
    HeapArrayLayout PlayerLights;
    BSSimpleList<TESQuestStageItem *> listQuestLog;
    HeapArrayLayout listObjectives;
    HashMapLayout QuestTargets;
    HashMapLayout CurrentSayOnceInfosMap;
    HashMapLayout CurrentSpeechRepeatMap;
    BSSimpleList<BSPointerHandle<TESObjectREFR>> DroppedRefList;
    std::aligned_storage<32, 8>::type RandomDoorSpaceMap;
    TESWorldSpace* pCachedWorldspace;
    NiPoint3 ExteriorPosition;
    std::aligned_storage<32, 8>::type PipboyAnimSubGraph;
    PlayerTargetLocationLayout kQueuedTargetLoc;
    PlayerTargetLocationLayout QueuedFlightLoc;
    NiPoint3A FlightGridCenter;
    BSPathingSolution* pFlightMountPathingSolution;
    const TESObjectCELL* pFlightMountPreloadCell;
    BSSoundHandle MagicFailureSound;
    HeapArrayLayout RumorTopicInfoList;
    unsigned int TestChallangeInfoID;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    int iNumberofStealWarnings;
    float fStealWarningTimer;
    int iNumberofPickpocketWarnings;
    float fPickPocketWarningTimer;
    uint32_t WarnToLeaveTimeStamp;
    uint32_t UsingTeleportDoorTimeStamp;
    std::aligned_storage<8, 8>::type spIronsightsDOFInstance;
    TESFaction* pCurrentPrisonFaction;
    unsigned int iJailSentence;
    std::aligned_storage<8, 8>::type spAutoAimDebugSphere;
    BGSNote* pCurrHolotape;
    BSSoundHandle soundHand;
    int iVampireFeedDetection;
    unsigned int uiMapMarkerIterator;
    BSPointerHandle<TESObjectREFR> hForceActivateRef;
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;
    unsigned int uiDialogueCameraLastSceneID;
    std::aligned_storage<180, 4>::type PlayerActionObjectsA;
    unsigned int eMostRecentAction;
    BSPointerHandle<Actor> hActorDoingPlayerCommand;
    PlayerCommandEventSourceLayout PlayerCurrentCommandType;
    HeapArrayLayout GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR> hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    unsigned int uiSecondsToSleepPerUpdate;
    unsigned int uiSleepSeconds;
    std::aligned_storage<8, 8>::type sp1stPersonBipedAnim;
    std::aligned_storage<8, 8>::type sp1stPerson3D;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    float fEyeHeight;
    float fGreetTimer;
    float fEncumberedTimer;
    float fPowerAttackTimer;
    float fAutoReloadTimer;
    float fPivotToFaceCamera;
    int ihourstosleep;
    int iAmountStolenSold;
    unsigned int uiValueStolen;
    BSPointerHandle<Actor> hLastRiddenMount;
    BSPointerHandle<Actor> hLightTarget;
    float fSortActorDistanceTimer;
    float fSitHeadingDelta;
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;
    TeleportPath* pPlayerMarkerPath;
    unsigned int uiSkillTrainingsThisLevel;
    TESClass* pDefaultClass;
    unsigned int pCrimeCounts[7];
    AlchemyItem* pPendingPoison;
    unsigned __int64 iLastPlayingTimeUpdate;
    unsigned __int64 iTotalPlayingTime;
    unsigned int iCharacterSeed;
    TESForm* pLastKnownGoodLocation;
    std::aligned_storage<8, 8>::type sp1stPersonLight;
    std::aligned_storage<8, 8>::type sp3rdPersonLight;
    std::aligned_storage<8, 8>::type spPipboyLight;
    std::aligned_storage<8, 8>::type spNiPipboyLight;
    float fDropAngleMod;
    float fLastDropAngleMod;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;
};

// src: PC_PDB_2019 0x140efe5b0
void PlayerCharacter::GetAutoAimActor(NiPointer<Actor>& arAutoAimActor) const
{
    static_assert(sizeof(Actor) == 1168, "Actor layout");
    static_assert(offsetof(PlayerCharacter, hAutoAimActor) == 3152, "Player auto-aim event layout");

    NiPointer<Actor> spautoAim;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hAutoAimActor.value.actor, spautoAim);
    Actor* autoAimActor = spautoAim;
    if (autoAimActor && autoAimActor->Get3D()) {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous != autoAimActor) {
            autoAimActor->IncRefCount();
            autoAimActor = spautoAim.m_pObject;
            arAutoAimActor.m_pObject = autoAimActor;
            if (previous) {
                previous->DecRefCount();
                autoAimActor = spautoAim.m_pObject;
            }
        }
    } else {
        Actor* previous = arAutoAimActor.m_pObject;
        if (previous) {
            arAutoAimActor.m_pObject = nullptr;
            previous->DecRefCount();
            autoAimActor = spautoAim.m_pObject;
        }
    }
    if (autoAimActor)
        autoAimActor->DecRefCount();
}
}   // namespace ns_PlayerCharacter_GetAutoAimActor

// @f4 0x140eff6c0  game/ai/PlayerCharacter_Combat.cpp:1435
namespace ns_PlayerCharacter_GetAutoAimDistance {
extern __m128 DirectX_g_XMInfinity;

struct PlayerCharacter
{
    uint8_t unknown000[0xd0];
    float data_Location_x;
    float data_Location_y;
    float data_Location_z;
    uint8_t unknown0dc[0x644];
    float BulletAutoAim_x;
    float BulletAutoAim_y;
    float BulletAutoAim_z;
    float GetAutoAimDistance();
};

float PlayerCharacter::GetAutoAimDistance()
{
    __m128 values;
    float dx = BulletAutoAim_x - data_Location_x;
    float dy = BulletAutoAim_y - data_Location_y;
    values.m128_f32[0] = dx;
    float dz = BulletAutoAim_z - data_Location_z;
    values.m128_f32[1] = dy;
    values.m128_f32[2] = dz;

    __m128 squared = _mm_mul_ps(values, values);
    __m128 paired = _mm_shuffle_ps(squared, squared, 0x66);
    squared = _mm_add_ss(squared, paired);
    paired = _mm_shuffle_ps(paired, paired, 0x55);
    squared = _mm_add_ss(squared, paired);

    __m128 mask = DirectX_g_XMInfinity;
    squared = _mm_shuffle_ps(squared, squared, 0);
    squared = _mm_sqrt_ps(squared);
    mask = _mm_cmpneq_ps(mask, squared);
    mask = _mm_and_ps(mask, squared);
    return _mm_cvtss_f32(mask);
}
}   // namespace ns_PlayerCharacter_GetAutoAimDistance

// @f4 0x140eff8c0  game/ai/PlayerCharacter_Combat.cpp:1121
namespace ns_PlayerCharacter_StopIronSightsImageSpace {
extern "C" void ImageSpaceModifierInstance_Stop(void* self);


struct PlayerCharacter {
    uint8_t unk00[0xA20];
    RefCounted* spIronsightsDOFInstance;
};

extern "C" void PlayerCharacter_StopIronSightsImageSpace(PlayerCharacter* self)
{
    RefCounted* p = self->spIronsightsDOFInstance;
    if (p != nullptr) {
        ImageSpaceModifierInstance_Stop(p);
        p = self->spIronsightsDOFInstance;
        if (p != nullptr) {
            self->spIronsightsDOFInstance = nullptr;
            if (_InterlockedDecrement(&p->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(RefCounted*)>(vt[1])(p);
            }
        }
    }
}
}   // namespace ns_PlayerCharacter_StopIronSightsImageSpace

// @f4 0x140eff910  game/ai/PlayerCharacter_Combat.cpp:1903
class LocalPC {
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
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void* GetSlot(uint8_t which);
};

struct Opt { int v; };

void Actor_AttachArrow(LocalPC* self, void* p, Opt o);

void PlayerCharacter_AttachArrow(LocalPC* self, void* unused, Opt value)
{
    Actor_AttachArrow(self, self->GetSlot(0), value);
    Actor_AttachArrow(self, self->GetSlot(1), value);
}

// @f4 0x140eff970  game/ai/PlayerCharacter_Combat.cpp:1911
namespace ns_PlayerCharacter_DetachArrow {
struct BipedAnim;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
struct BSTSmartPointer
{
    T* ptr;
};


struct PlayerCharacterVTable;

struct PlayerCharacter
{
    PlayerCharacterVTable* vtable;
    virtual void DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex);
};

struct PlayerCharacterVTable
{
    uint8_t pad00[0x508];
    void* (*unk508)(PlayerCharacter* self, bool flag);
};

void Actor_DetachArrow(PlayerCharacter* self, void* anim, BGSEquipIndex aEquipIndex);

// src: PC_PDB_2019 0x140eff970
void PlayerCharacter::DetachArrow(BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> const& __formal, BGSEquipIndex aEquipIndex)
{
    PlayerCharacterVTable* vtable = *(PlayerCharacterVTable**)this;
    void* anim = vtable->unk508(this, false);
    Actor_DetachArrow(this, anim, aEquipIndex);
    vtable = *(PlayerCharacterVTable**)this;
    anim = vtable->unk508(this, true);
    Actor_DetachArrow(this, anim, aEquipIndex);
}
}   // namespace ns_PlayerCharacter_DetachArrow

// @f4 0x140eff9d0  game/ai/PlayerCharacter_Combat.cpp:1918
namespace ns_PlayerCharacter_ClearLastOneHandItems {
struct PlayerCharacter;
struct Object2;
struct Object3;
struct Object4;
struct NiRefObject;
struct TBO_InstanceData;

struct PlayerCharacter
{
    uint8_t pad0[0xc98];
    unsigned char mc98; // +0xc98
    void ClearLastOneHandItems();
};

struct Object2
{
    Object3* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object4
{
    TBO_InstanceData* m0; // +0x0
    uint8_t pad8[0x10];
    NiRefObject* m18; // +0x18
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};

struct TBO_InstanceData
{
    virtual void vf0(int);
    int uiRefCount; // +0x8
};


void BSTArrayHeapAllocator_Deallocate(Object2*);

void PlayerCharacter::ClearLastOneHandItems()
{
    Object2* sub = (Object2*)&mc98;
    Object4* value12 = (Object4*)sub->m0;
    if (sub->m0 != 0)
    {
        Object4* value10 = (Object4*)sub->m0;
        if (sub->m10 != 0)
        {
            void* value2 = &sub->m0->m8;
            int value3 = sub->m10;
            Object4* cur = (Object4*)value2;
            unsigned __int64 cur2 = (unsigned int)value3;
            do
            {
                if (cur->m18 != 0)
                {
                    NiRefObject* value6 = cur->m18;
                    long count0 = _InterlockedDecrement((long*)&cur->m18->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value6->DeleteThis();
                    }
                }
                if (cur->m0 != 0)
                {
                    TBO_InstanceData* value8 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value8->vf0(1);
                    }
                }
                cur = (Object4*)((uint8_t*)cur + 0x28);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value10 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value12 = value10;
    }
}
}   // namespace ns_PlayerCharacter_ClearLastOneHandItems

// @f4 0x140effa60  game/ai/PlayerCharacter_Combat.cpp:1925
extern "C" {
    extern void BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(void* rcx);
}

struct PlayerCharacter_AddLastOneHandItem_Target
{
    uint8_t unk00[0x30];
    uint32_t type;
};

extern "C" void PlayerCharacter_AddLastOneHandItem(void* rcx, void* rdx)
{
    PlayerCharacter_AddLastOneHandItem_Target* rax = *(PlayerCharacter_AddLastOneHandItem_Target**)((uint8_t*)rdx + 0x10);
    if (rax->type < 2)
    {
        void* next_rcx = (reinterpret_cast<uint8_t*>(rcx) + 0xC98);
        BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(next_rcx);
    }
}

// @f4 0x140effa80  game/ai/PlayerCharacter_Combat.cpp:1934
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAtC98Stride28(const uint64_t* const* fields, uint32_t index) {
    return fields[403] + static_cast<size_t>(index) * 5;
}

// @f4 0x140effaa0  game/ai/AIProcess.h:1380
void* PlayerCharacter_Combat_lambda_b8c8fbad_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x140effab0  game/ai/AIProcess.h:1380
namespace ns_PlayerCharacter_Combat_lambda_b8c8fbad_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerCharacter_Combat_lambda_b8c8fbad_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_b8c8fbad_operator_call

// @f4 0x140effae0  game/ai/AIProcess.h:1395
namespace ns_PlayerCharacter_Combat_lambda_f9dcde78_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerCharacter_Combat_lambda_f9dcde78_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_f9dcde78_operator_call

// @f4 0x140effca0  game/ai/PlayerCharacter_Combat.cpp:387
namespace ns_PlayerCharacter_Combat_lambda_33a1f69a_operator_call {
struct Object {
    uint32_t id;
};

struct Object2 {
    void* handle;
    struct Inner* inner;
    void* owner;
};

struct Inner {
    float value;
};

class Arr : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Functor {
    Functor(void* v, void* a) : vt(v), allocator(a) {}
    void* vt;
    void* allocator;
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char ShouldDisplayHUDMarker(void* a, void* b, float c);

unsigned int PlayerCharacter_Combat_lambda_33a1f69a_operator_call(Object2* a, Object* ahActor)
{
    uint32_t tmp = ahActor->id;
    if (ShouldDisplayHUDMarker(&tmp, a->handle, a->inner->value)) {
        Arr* arr = (Arr*)((uint8_t*)a->owner + 0xc80);
        uint32_t index = arr->AddUninitialized(*(BSTArrayBase::IAllocatorFunctor*)&Functor(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, arr), arr->capacity, 4);
        if (index != (uint32_t)-1) {
            uint32_t* slot = (uint32_t*)arr->data + index;
            if (slot) {
                *slot = ahActor->id;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_33a1f69a_operator_call

// @f4 0x140effd30  game/ai/PlayerCharacter_Combat.cpp:417
namespace ns_GetLineOfFireData {
struct VATSData {
    char unknown00[0x40];
    int32_t eMode;
};

struct VATS {
    VATSData* pData;
};

struct PlayerCharacter;
typedef float (*GetEyeLevelFn)(PlayerCharacter*);

struct PlayerCharacter {
    void** vtable;
    char unknown08[0xd0 - 8];
    NiPoint3 location;  // +0xd0

    float GetEyeLevel() { return ((GetEyeLevelFn)vtable[0x6e8 / 8])(this); }
};

struct NiCamera;

struct WorldRoot {
    char unknown00[0x140];
    NiCamera* spCamera;
};

extern "C" VATS BSTSingletonSDMBase_pinstanceS_VATS;
extern "C" WorldRoot* Main_spWorldRoot;
extern "C" PlayerCharacter* pPlayer_2;

extern "C" void Actor_GetAimVector(PlayerCharacter* pActor, NiPoint3& arAimVector);
extern "C" void NiCamera_ViewPointToRay(NiCamera* pCamera, float fX, float fY, NiPoint3& arOrigin, NiPoint3& arDirection);

// GetLineOfFireData
void GetLineOfFireData(float afDistance, NiPoint3& arLocation, NiPoint3& arVector)
{
    if (BSTSingletonSDMBase_pinstanceS_VATS.pData->eMode != 0) {
        Actor_GetAimVector(pPlayer_2, arVector);
        arLocation = pPlayer_2->location;
        arLocation.z = pPlayer_2->GetEyeLevel() + arLocation.z;
    } else {
        NiCamera_ViewPointToRay(Main_spWorldRoot->spCamera, 0.0f, 0.0f, arLocation, arVector);
        PlayerCharacter* pPlayer = pPlayer_2;
        arLocation.z = pPlayer->GetEyeLevel() + pPlayer->location.z;
    }
    arVector.x = afDistance * arVector.x;
    arVector.y = afDistance * arVector.y;
    arVector.z = afDistance * arVector.z;
}
}   // namespace ns_GetLineOfFireData

// @f4 0x140effe20  game/ai/PlayerCharacter_Combat.cpp:440
namespace ns_CalculatePickHitFraction {
class BGSProjectile;
class TESAmmo;
class TESFile;
class Actor;
template <class T> class BGSObjectInstanceT;

// src: PC_PDB_2019 0x140effe20
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3 operator+(const NiPoint3& rhs) const
    {
        NiPoint3 sum = {x + rhs.x, y + rhs.y, z + rhs.z};
        return sum;
    }
};

// src: reasoned from form layout and the actor form ID
enum ENUM_FORM_ID : uint8_t {
    kActorReference = 0x41
};

class TESForm {
public:
    void** virtualFunctions;
    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    ENUM_FORM_ID formType;
};

// src: PC_PDB_2019 0x14040f520
class TESObjectREFR : public TESForm {
};

// src: reasoned from intrusive reference release
class TBO_InstanceData {
public:
    __declspec(nothrow) virtual ~TBO_InstanceData() throw();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14034c870
class TESObjectWEAP : public TESForm {
public:
    struct InstanceData : public TBO_InstanceData {
        std::aligned_storage<0x58, 8>::type weaponAttributes;
        TESAmmo* ammo;
    };

    std::aligned_storage<0x178, 8>::type weaponFormComponents;
    InstanceData weaponData;

    __declspec(nothrow) BGSProjectile* GetProjectile(const TESAmmo* ammo, const InstanceData* instanceData) const throw();

    __declspec(nothrow) BGSProjectile* GetProjectile(const InstanceData* instanceData) const
    {
        return GetProjectile(instanceData ? instanceData->ammo : weaponData.ammo, instanceData);
    }
};

// src: PC_PDB_2019 0x1402f7b50
class BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstance(TESForm* form, TBO_InstanceData* instanceData) throw();
    __declspec(nothrow) BGSObjectInstance(const BGSObjectInstance& other) throw();

    __declspec(nothrow) ~BGSObjectInstance() throw()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0) {
            delete data;
        }
    }

    TESForm* object;
    TBO_InstanceData* instanceData;

protected:
    BGSObjectInstance() {}
};

// src: PC_PDB_2019 0x140dffd00
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    __declspec(nothrow) BGSObjectInstanceT(T* form, TBO_InstanceData* instanceData)
        throw() : BGSObjectInstance(form, instanceData)
    {
    }

    BGSObjectInstanceT(const Actor* actor, BGSEquipIndex equipIndex);

    T* GetObject() const { return static_cast<T*>(object); }
};


class Actor : public TESObjectREFR {
public:
    __declspec(nothrow) bool GetHostileToActor(Actor* actor) throw();

    // src: PC_PDB_2019 0x14040f520
    __declspec(nothrow) bool IsDead(bool checkDying) const throw()
    {
        typedef bool (*IsDeadFunction)(const Actor*, bool);
        const unsigned int isDeadSlot = 192;
        return reinterpret_cast<IsDeadFunction>(virtualFunctions[isDeadSlot])(this, checkDying);
    }
};

// src: PC_PDB_2019 0x1410b0dc0 and 0x1410b16a0
class CombatUtilities {
public:
    static __declspec(nothrow) bool CalculateProjectileLOS(Actor* actor, BGSProjectile* projectile, float maxDistance,
                                       const NiPoint3& start, const NiPoint3& end, NiPoint3* hitLocation,
                                       TESObjectREFR** hitRef, float* hitFraction) throw();
    static __declspec(nothrow) bool CalculateMovementLOS(Actor& actor, const NiPoint3& start, const NiPoint3& end,
                                     NiPoint3* hitLocation, TESObjectREFR** hitRef, float* hitFraction) throw();
};

// src: PC_PDB_2019 0x140dffd00
__declspec(nothrow) void Actor_GetCurrentWeapon(const Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon,
                                    BGSEquipIndex equipIndex);

template <>
__declspec(nothrow) inline BGSObjectInstanceT<TESObjectWEAP>::BGSObjectInstanceT(
    const Actor* actor, BGSEquipIndex equipIndex)
{
    Actor_GetCurrentWeapon(actor, this, equipIndex);
}

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern Actor* pPlayer_2;

namespace {

// src: PC_PDB_2019 0x140effe20
float CalculatePickHitFraction(const NiPoint3& arLocation, const NiPoint3& arVector, bool abProjectileLOS) throw()
{
    typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
    WeaponInstance weapon =
        abProjectileLOS ? WeaponInstance(pPlayer_2, BGSEquipIndex_DEFAULT)
                        : WeaponInstance(nullptr, nullptr);
    BGSProjectile* projectile =
        weapon.GetObject() ? weapon.GetObject()->GetProjectile(
                                 static_cast<const TESObjectWEAP::InstanceData*>(weapon.instanceData))
                           : nullptr;

    TESObjectREFR* phitRef = nullptr;
    float result = 1.0f;
    float fhitFraction = result;
    bool clearLOS;
    if (abProjectileLOS) {
        clearLOS = CombatUtilities::CalculateProjectileLOS(pPlayer_2, projectile, FLT_MAX,
                                                           arLocation, arLocation + arVector,
                                                           nullptr, &phitRef, &fhitFraction);
    } else {
        clearLOS = CombatUtilities::CalculateMovementLOS(*pPlayer_2, arLocation,
                                                         arLocation + arVector, nullptr, &phitRef,
                                                         &fhitFraction);
    }

    Actor* hitActor = nullptr;
    if (phitRef && phitRef->formType == kActorReference) {
        hitActor = static_cast<Actor*>(phitRef);
    }
    if (clearLOS || !hitActor || (!hitActor->IsDead(false) && !hitActor->GetHostileToActor(pPlayer_2))) {
        result = fhitFraction;
    }
    return result;
}

}
}   // namespace ns_CalculatePickHitFraction

// @f4 0x140f00060  game/ai/PlayerCharacter_Combat.cpp:458
extern "C" {
    float CalculatePickHitFraction(void* param_rcx, void* param_rdx, uint8_t param_r8);
    extern float real_3f800000;
}

extern "C" bool CheckLineOfFire(void* arLocation, void* arVector)
{
    float result = CalculatePickHitFraction(arLocation, arVector, 1);
    return (result >= real_3f800000) != 0;
}

// @f4 0x140f00090  game/ai/PlayerCharacter_Combat.cpp:518
extern "C" void Actor_GetCurrentWeapon(void* a, void** out, uint32_t c);
extern "C" void UIUtils_PlayMenuSound_BGSSoundDescriptorForm(void* a, uint8_t b);
extern "C" uint32_t BGSEquipIndex_DEFAULT;
extern "C" void* pPlayer_2;
extern "C" void* PlayerCoverSoundWeaponAKeyword_pForm;
extern "C" uint8_t PlayerCoverSoundWeaponAIn;
extern "C" uint8_t PlayerCoverSoundWeaponAOut;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultIn;
extern "C" uint8_t PlayerCoverSoundWeaponDefaultOut;

extern "C" void PlayCoverSound(uint8_t flag)
{
    void* out[2];
    Actor_GetCurrentWeapon(pPlayer_2, out, BGSEquipIndex_DEFAULT);
    void* ptr = out[0];
    if (ptr != nullptr) {
        void* r8 = out[1];
        void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(ptr) + 0x158);
        bool r = reinterpret_cast<bool(*)(void*, void*, void*)>(vtbl[1])(reinterpret_cast<uint8_t*>(ptr) + 0x158, PlayerCoverSoundWeaponAKeyword_pForm, r8);
        uint8_t* rax;
        uint8_t* rcx;
        if (r) {
            rax = &PlayerCoverSoundWeaponAIn;
            rcx = &PlayerCoverSoundWeaponAOut;
        } else {
            rax = &PlayerCoverSoundWeaponDefaultIn;
            rcx = &PlayerCoverSoundWeaponDefaultOut;
        }
        if (flag != 0) {
            rcx = rax;
        }
        void* target = *reinterpret_cast<void**>(rcx + 0x20);
        UIUtils_PlayMenuSound_BGSSoundDescriptorForm(target, 1);
    }
    RefCounted* rc = static_cast<RefCounted*>(out[1]);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc, 1);
        }
    }
}

// @f4 0x140f00140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_Combat_lambda_14007028_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool PlayerCharacter_Combat_lambda_14007028_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_14007028_operator_call

// @f4 0x140f001c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCharacter_Combat_lambda_81eb0dc5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCharacter_Combat_lambda_81eb0dc5_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_81eb0dc5_operator_call

// @f4 0x140f00250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_Combat_lambda_1eb3a4ea_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayerCharacter_Combat_lambda_1eb3a4ea_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_1eb3a4ea_operator_call

// @f4 0x140f00270  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool PlayerCharacter_Combat_lambda_1eb3a4ea_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140f002c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_Combat_lambda_cefb49e7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_Combat_lambda_cefb49e7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerCharacter_Combat_lambda_cefb49e7_operator_call

// @f4 0x140f00310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCharacter_Combat_lambda_cefb49e7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCharacter_Combat_lambda_cefb49e7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PlayerCharacter_Combat_lambda_cefb49e7_helper_func_cdecl

// @f4 0x140f003f0  game/ai/AIProcess.h:1441
namespace ns_PlayerCharacter_Combat_lambda_356736ee_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PlayerCharacter_Combat_lambda_356736ee_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_356736ee_operator_call

// @f4 0x140f00430  game/ai/AIProcess.h:1453
namespace ns_PlayerCharacter_Combat_lambda_8db5473b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PlayerCharacter_Combat_lambda_8db5473b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCharacter_Combat_lambda_8db5473b_operator_call

// @f4 0x140f004c0  game/ai/AIProcess.h:1441
namespace ns_PlayerCharacter_Combat_lambda_a7ff9e04_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t PlayerCharacter_Combat_lambda_a7ff9e04_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_PlayerCharacter_Combat_lambda_a7ff9e04_operator_call

// @f4 0x140f00560  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_33a1f69a {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Actor;

// An untyped handle.  src: PC_PDB_2019 BSUntypedPointerHandle<21,5>
class Unknown_UntypedHandle {
public:
    Unknown_UntypedHandle(const Unknown_UntypedHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >
class Unknown_Handle : public Unknown_UntypedHandle {
};

// ShouldDisplayHUDMarker (anonymous namespace).  src: PC_PDB_2019 0x140effb60
bool ShouldDisplayHUDMarker(Unknown_Handle ahActor, const NiPoint3& arPlayerPos, float aCompassDistSquare);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Handle* item) : item(item) {}
    Unknown_Handle*& Get() { return item; }
    Unknown_Handle& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Handle* item;
};

// A BSTArray<BSPointerHandle<Actor> > on the heap allocator.  src: PC_PDB_2019 0x140f00560
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Handle* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Handle*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Handle* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Handle*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    void Add(const Unknown_Handle& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Handle));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Handle*>(data) + index) Unknown_Handle(item);
        }
    }

    struct Lambda;
    // Visits every handle with the HUD marker lambda.  src: PC_PDB_2019 0x140f00560
    BSContainer::ForEachResult BSTArray_ForEach_lambda_33a1f69a(const Lambda& functor);
};

// The player.  src: PC_PDB_2019 PlayerCharacter (ActorsToDisplayOnTheHUDArray at 0xc80)
class TESFileArray;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class TESForm;
class BGSLocation;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;
class TESQuestStageItem;
class TESWorldSpace;
class DoorTeleportData;
class TESObjectREFR;
class BSPathingSolution;
class DialoguePackage;
class ImageSpaceModifierInstanceDOF;
class NiAVObject;
class BGSNote;
class NiNode;
class TeleportPath;
class TESClass;
class AlchemyItem;
class BSLight;
class NiLight;
class CombatGroup;
class PlayerCharacter {
public:
    void* vtable;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unka0;
    void* unka8;
    void* unkb0;
    TESObjectCELL* pParentCell;
    void* unkc0;
    void* unkc8;
    void* unkd0;
    void* unkd8;
    TESBoundObject* data_pObjectReference;
    void* unke8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList_pPtr;
    void* unk108;
    void* unk110;
    void* pPostUpdateDispelList;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* pPendingRegistersA_pBuffer;
    void* unk198;
    void* unk1a0;
    void* unk1a8;
    void* unk1b0;
    void* unk1b8;
    void* unk1c0;
    void* unk1c8;
    void* unk1d0;
    void* unk1d8;
    void* unk1e0;
    void* unk1e8;
    void* unk1f0;
    void* unk1f8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* pSinksA_pBuffer;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2a0;
    void* unk2a8;
    void* unk2b0;
    void* unk2b8;
    void* unk2c0;
    void* unk2c8;
    void* unk2d0;
    void* unk2d8;
    void* unk2e0;
    void* unk2e8;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController_pPtr;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    void* AVStorage_BaseValuesA_pBuffer;
    void* unk340;
    void* unk348;
    void* AVStorage_ModifiersA_pBuffer;
    void* unk358;
    void* unk360;
    void* unk368;
    BGSDialogueBranch* pExclusiveBranch;
    void* unk378;
    void* unk380;
    void* unk388;
    void* unk390;
    void* unk398;
    void* unk3a0;
    void* unk3a8;
    void* unk3b0;
    void* unk3b8;
    void* unk3c0;
    void* unk3c8;
    void* unk3d0;
    void* unk3d8;
    void* unk3e0;
    void* unk3e8;
    void* unk3f0;
    void* unk3f8;
    void* unk400;
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BipedAnim* spBiped_pPtr;
    void* unk430;
    void* unk438;
    void* unk440;
    void* unk448;
    void* unk450;
    void* unk458;
    void* unk460;
    void* unk468;
    void* unk470;
    void* unk478;
    void* unk480;
    void* unk488;
    void* unk490;
    void* unk498;
    void* unk4a0;
    void* unk4a8;
    void* unk4b0;
    void* unk4b8;
    void* unk4c0;
    void* unk4c8;
    void* unk4d0;
    void* unk4d8;
    void* unk4e0;
    void* unk4e8;
    void* unk4f0;
    void* unk4f8;
    void* unk500;
    void* unk508;
    void* unk510;
    void* unk518;
    void* unk520;
    void* unk528;
    void* unk530;
    void* unk538;
    void* unk540;
    void* unk548;
    void* unk550;
    void* unk558;
    void* unk560;
    void* unk568;
    void* unk570;
    void* unk578;
    void* unk580;
    void* unk588;
    void* unk590;
    void* unk598;
    void* unk5a0;
    void* unk5a8;
    void* pPendingUnregistersA_pBuffer;
    void* unk5b8;
    void* unk5c0;
    void* unk5c8;
    void* unk5d0;
    void* unk5d8;
    void* unk5e0;
    void* unk5e8;
    void* unk5f0;
    void* unk5f8;
    void* unk600;
    void* unk608;
    void* unk610;
    void* unk618;
    void* unk620;
    void* unk628;
    void* unk630;
    void* unk638;
    void* unk640;
    void* unk648;
    void* CrimeGoldMap_pTerminator;
    void* unk658;
    void* CrimeGoldMap_pTable;
    void* unk668;
    void* unk670;
    void* unk678;
    void* StolenItemValueMap_pTerminator;
    void* unk688;
    void* StolenItemValueMap_pTable;
    void* unk698;
    void* unk6a0;
    void* unk6a8;
    void* unk6b0;
    void* unk6b8;
    void* unk6c0;
    void* unk6c8;
    void* unk6d0;
    void* unk6d8;
    void* FactionOwnerFriendsMap_pTerminator;
    void* unk6e8;
    void* FactionOwnerFriendsMap_pTable;
    void* unk6f8;
    void* unk700;
    void* unk708;
    void* unk710;
    void* unk718;
    void* unk720;
    void* unk728;
    void* unk730;
    void* CurrentMapMarkers_pBuffer;
    void* unk740;
    void* unk748;
    void* VelocityArray_pBuffer;
    void* unk758;
    void* unk760;
    void* RunesCast_pBuffer;
    void* unk770;
    void* unk778;
    void* pAnimationImageSpaceModifierA_pBuffer;
    void* unk788;
    void* unk790;
    void* pAnimationImageSpaceInstanceA_pBuffer;
    void* unk7a0;
    void* unk7a8;
    void* PlayerLights_pBuffer;
    void* unk7b8;
    void* unk7c0;
    TESQuestStageItem* listQuestLog_m_item;
    void* listQuestLog_m_pkNext;
    void* listObjectives_pBuffer;
    void* unk7e0;
    void* unk7e8;
    void* unk7f0;
    void* unk7f8;
    void* unk800;
    void* QuestTargets_pTerminator;
    void* unk810;
    void* QuestTargets_pTable;
    void* unk820;
    void* unk828;
    void* unk830;
    void* CurrentSayOnceInfosMap_pTerminator;
    void* unk840;
    void* CurrentSayOnceInfosMap_pTable;
    void* unk850;
    void* unk858;
    void* unk860;
    void* CurrentSpeechRepeatMap_pTerminator;
    void* unk870;
    void* CurrentSpeechRepeatMap_pTable;
    void* unk880;
    void* DroppedRefList_m_pkNext;
    void* unk890;
    void* unk898;
    void* RandomDoorSpaceMap_m_ppkHashTable;
    void* unk8a8;
    TESWorldSpace* pCachedWorldspace;
    void* unk8b8;
    void* unk8c0;
    void* unk8c8;
    void* unk8d0;
    void* unk8d8;
    void* unk8e0;
    TESWorldSpace* kQueuedTargetLoc_pWorld;
    TESObjectCELL* kQueuedTargetLoc_pInterior;
    DoorTeleportData* kQueuedTargetLoc_pTransitionTel;
    void* unk900;
    void* unk908;
    void* unk910;
    TESObjectREFR* kQueuedTargetLoc_pWalkThroughDoor;
    void* kQueuedTargetLoc_pfnArrivalFunc;
    void* kQueuedTargetLoc_iArrivalFuncData;
    void* unk930;
    void* unk938;
    void* unk940;
    TESWorldSpace* QueuedFlightLoc_pWorld;
    TESObjectCELL* QueuedFlightLoc_pInterior;
    DoorTeleportData* QueuedFlightLoc_pTransitionTel;
    void* unk960;
    void* unk968;
    void* unk970;
    TESObjectREFR* QueuedFlightLoc_pWalkThroughDoor;
    void* QueuedFlightLoc_pfnArrivalFunc;
    void* QueuedFlightLoc_iArrivalFuncData;
    void* unk990;
    void* unk998;
    void* unk9a0;
    void* unk9a8;
    void* unk9b0;
    void* unk9b8;
    BSPathingSolution* pFlightMountPathingSolution;
    TESObjectCELL* pFlightMountPreloadCell;
    void* unk9d0;
    void* RumorTopicInfoList_pBuffer;
    void* unk9e0;
    void* unk9e8;
    void* unk9f0;
    DialoguePackage* pClosestConversation;
    DialoguePackage* pAIConversationRunning;
    void* unka08;
    void* unka10;
    void* unka18;
    ImageSpaceModifierInstanceDOF* spIronsightsDOFInstance_m_pObject;
    TESFaction* pCurrentPrisonFaction;
    void* unka30;
    NiAVObject* spAutoAimDebugSphere_m_pObject;
    BGSNote* pCurrHolotape;
    void* unka48;
    void* unka50;
    void* unka58;
    void* unka60;
    void* unka68;
    void* unka70;
    void* unka78;
    void* unka80;
    void* unka88;
    void* unka90;
    void* unka98;
    void* unkaa0;
    void* unkaa8;
    void* unkab0;
    void* unkab8;
    void* unkac0;
    void* unkac8;
    void* unkad0;
    void* unkad8;
    void* unkae0;
    void* unkae8;
    void* unkaf0;
    void* unkaf8;
    void* unkb00;
    void* unkb08;
    void* unkb10;
    void* unkb18;
    void* unkb20;
    void* unkb28;
    void* unkb30;
    void* GrabSpringA_pBuffer;
    void* unkb40;
    void* unkb48;
    void* unkb50;
    void* unkb58;
    void* unkb60;
    void* unkb68;
    BipedAnim* sp1stPersonBipedAnim_pPtr;
    NiNode* sp1stPerson3D_m_pObject;
    NiAVObject* p1stPersonTorso;
    NiAVObject* p1stPersonEye;
    void* unkb90;
    void* unkb98;
    void* unkba0;
    void* unkba8;
    void* unkbb0;
    void* unkbb8;
    void* unkbc0;
    TeleportPath* pPlayerMarkerPath;
    void* unkbd0;
    TESClass* pDefaultClass;
    void* unkbe0;
    void* unkbe8;
    void* unkbf0;
    void* unkbf8;
    AlchemyItem* pPendingPoison;
    void* iLastPlayingTimeUpdate;
    void* iTotalPlayingTime;
    void* unkc18;
    TESForm* pLastKnownGoodLocation;
    BSLight* sp1stPersonLight_m_pObject;
    BSLight* sp3rdPersonLight_m_pObject;
    BSLight* spPipboyLight_m_pObject;
    NiLight* spNiPipboyLight_m_pObject;
    void* unkc48;
    void* unkc50;
    void* unkc58;
    void* unkc60;
    void* unkc68;
    NiAVObject* spTargeted3D_m_pObject;
    CombatGroup* pCombatGroup;
    Unknown_Array ActorsToDisplayOnTheHUDArray;
};

// The lambda's captures: the player position, the compass distance and the player.
struct Unknown_Array::Lambda {
    const NiPoint3* pPlayerPos;
    const float* pCompassDistSquare;
    PlayerCharacter* pPlayer;

    BSContainer::ForEachResult operator()(Unknown_Handle hActor) const
    {
        const float& fDist = *pCompassDistSquare;
        if (ShouldDisplayHUDMarker(hActor, *pPlayerPos, fDist)) {
            pPlayer->ActorsToDisplayOnTheHUDArray.Add(hActor);
        }
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult Unknown_Array::BSTArray_ForEach_lambda_33a1f69a(const Lambda& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (Unknown_Handle& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_33a1f69a

// @f4 0x140f00650  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_5cd76efe(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x140f006d0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_0d2081ef_lambda_968d5fc9

// @f4 0x140f007a0  game/ai/combat/CombatManager.h:136
namespace ns_CombatManager_ForEachCombatGroupMember_PlayerEvaluateCombatFunctor {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

struct PairHolder
{
    __int64 found;
    __int64 copy;
};

extern void* pPlayer_2;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void PlayerEvaluateCombatFunctor_operator_call_Actor(void*, void*);
bool CombatGroup_IsTarget(void*, void*);

static inline int64_t GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &holder.found);
    int64_t spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

static inline bool AcceptGroup(__int64 a1, __int64 group)
{
    if (!CombatGroup_IsTarget((void*)group, pPlayer_2)) {
        return false;
    }
    *(int*)(a1 + 4) += *(int*)(group + 0x30);
    return *(uint32_t*)(group + 0x98) <= 0;
}

void CombatManager_ForEachCombatGroupMember_PlayerEvaluateCombatFunctor(__int64 self, __int64 arFunctor)
{
    uint32_t i = 0;
    if (0 < ((fields::CombatManager *)self)->CombatGroups_m_usSize) {
        do {
            __int64* arr = *(__int64* *)&((fields::CombatManager *)self)->CombatGroups_m_pBase;
            __int64 group = arr[i];
            if (group != 0) {
                if (AcceptGroup(arFunctor, group)) {
                    uint32_t j = 0;
                    if (*(uint32_t*)(group + 0x30) > j) {
                        do {
                            __int64 members = *(__int64*)(group + 0x20);
                            uint32_t handle = *(uint32_t*)(members + (__int64)j * 0x18);
                            int64_t spmember = GetSmartPointer(handle);
                            if (spmember != 0) {
                                PlayerEvaluateCombatFunctor_operator_call_Actor((void*)arFunctor, (void*)spmember);
                                __int64 ref = spmember + 0x20;
                                long n = _InterlockedDecrement((long*)(ref + 8));
                                if ((n & 0x3ff) == 0) {
                                    ((NiRefObject*)ref)->s1();
                                }
                            }
                            j++;
                        } while (j < *(uint32_t*)(group + 0x30));
                    }
                }
            }
            i++;
        } while (i < ((fields::CombatManager *)self)->CombatGroups_m_usSize);
    }
}
}   // namespace ns_CombatManager_ForEachCombatGroupMember_PlayerEvaluateCombatFunctor

// @f4 0x140f008b0  game/ai/ProcessLists.h:413
struct ProcessLists
{
    uint8_t unknown000[0x40];
    uint32_t* HighActorHandleArray_pBuffer;
    uint8_t unknown048[0x8];
    uint32_t HighActorHandleArray_iSize;
    void ForHighProcessArray(void* destination);
};

bool PlayerMagnetismUtil_ActorTargetFinder_operator_call(void* destination, uint32_t* element, uint32_t* items);

void ProcessLists::ForHighProcessArray(void* destination)
{
    bool keepGoing = true;
    for (uint32_t index = 0; index < HighActorHandleArray_iSize && keepGoing; ++index)
        keepGoing = PlayerMagnetismUtil_ActorTargetFinder_operator_call(destination, &HighActorHandleArray_pBuffer[index], HighActorHandleArray_pBuffer);
}

// @f4 0x140f00b10
namespace ns_PlayerMagnetismUtil_ActorTargetFinder_dtor {
struct NiRefObject {
    virtual ~NiRefObject();
    virtual void Destroy();
    volatile long refCount;
};
struct Actor {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject r;
};
struct ActorTargetFinder {
    Actor* spActorTarget;
    Actor* spAutoAimActor;
};
static inline void DecRef(Actor* s) {
    if (s) {
        NiRefObject* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void PlayerMagnetismUtil_ActorTargetFinder_dtor(ActorTargetFinder* p) {
    DecRef(p->spAutoAimActor);
    DecRef(p->spActorTarget);
}
}   // namespace ns_PlayerMagnetismUtil_ActorTargetFinder_dtor

// @f4 0x140f00b70  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_ImageSpaceModifierInstanceDOF_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140f013a0  game/ai/PlayerCharacter_Combat.cpp:234
namespace ns_PlayerEvaluateCombatFunctor_operator_call_CombatGroup {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x64];
	unsigned int u98;
};

struct Object
{
	char pad00[0x4];
	unsigned int u4;
};

extern unsigned __int64 pPlayer_2;
unsigned char CombatGroup_IsTarget(Arg1*, unsigned __int64);

unsigned char PlayerEvaluateCombatFunctor_operator_call_CombatGroup(Object* apThis, Arg1* apCombatGroup)
{
	unsigned char target = CombatGroup_IsTarget(apCombatGroup, pPlayer_2);
	if ((unsigned char)target)
	{
	unsigned int u302 = apCombatGroup->u30;
	apThis->u4 = apThis->u4 + u302;
	return apCombatGroup->u98 <= 0;
	}
	return 0;
}
}   // namespace ns_PlayerEvaluateCombatFunctor_operator_call_CombatGroup

// @f4 0x140f01400  bscore/BSTArray.inl:584
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern "C" void BGSObjectInstance_ctor(void* a1, const void* a2);

struct Functor {
    void* vftable;
    void* m_o8;
    Functor(void* a) : vftable(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), m_o8(a) {}
    ~Functor() { vftable = &BSTArrayBase_IAllocatorFunctor_vftable; }
};

struct EquippedItemData {
    uint64_t m_o0;
    long m_uiRefCount;
};

struct EquippedItem {
    uint64_t Item_pObject;
    uint64_t Item_spInstanceData;
    uint64_t pEquipSlot;
    uint32_t EquipIndex;
    uint32_t m_o1c;
    EquippedItemData* spData;
};

struct Obj {
    EquippedItem* m_o0;
    uint32_t m_o8;

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(const EquippedItem* src);
};

uint32_t Obj::BSTArray_EquippedItem_BSTArrayHeapAllocator_Add(const EquippedItem* aValue) {
    uint32_t idx;
    {
        Functor f(this);
        idx = BSTArrayBase_AddUninitialized(reinterpret_cast<char*>(this) + 0x10, &f, m_o8, 0x28);
    }
    if (idx != 0xFFFFFFFF) {
        EquippedItem* dst = reinterpret_cast<EquippedItem*>(reinterpret_cast<char*>(m_o0) + static_cast<uint64_t>(idx) * 0x28);
        if (dst) {
            BGSObjectInstance_ctor(dst, aValue);
            dst->pEquipSlot = aValue->pEquipSlot;
            dst->EquipIndex = aValue->EquipIndex;
            dst->spData = aValue->spData;
            EquippedItemData* p = aValue->spData;
            if (p) {
                _InterlockedIncrement(&p->m_uiRefCount);
            }
            dst->spData = p;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_Add

// @f4 0x140f014b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_AddUninitialized {
struct EquippedItem;  // EquippedItem

// BSTArray<EquippedItem, BSTArrayHeapAllocator>
struct EquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142aabd40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter_Combat

// @f4 0x142aabd70  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter_Combat()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aabd80  bscore/BSTScatterTable.h:163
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

// @f4 0x142aabdd0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter_Combat);
}

// @f4 0x142aabde0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter_Combat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter_Combat

// @f4 0x142aabdf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat

// @f4 0x142aabe00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat

// @f4 0x142aabe10  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter_Combat);
}

// @f4 0x142aabe20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCharacter_Combat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCharacter_Combat();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCharacter_Combat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCharacter_Combat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCharacter_Combat

// @f4 0x142aabe30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float real_41700000;
extern float DEG_15_PlayerCharacter_Combat;

void init_DEG_15_PlayerCharacter_Combat()
{
	DEG_15_PlayerCharacter_Combat = real_41700000 * DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_15_PlayerCharacter_Combat

// @f4 0x142aabe50  bscore/bscoremath.h:56
namespace ns_init_DEG_180_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float real_43340000;
extern float DEG_180_PlayerCharacter_Combat;

void init_DEG_180_PlayerCharacter_Combat()
{
	DEG_180_PlayerCharacter_Combat = real_43340000 * DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_180_PlayerCharacter_Combat

// @f4 0x142aabe70  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PlayerCharacter_Combat;
extern float DEG_1_PlayerCharacter_Combat;

void init_DEG_1_PlayerCharacter_Combat()
{
    DEG_1_PlayerCharacter_Combat = DEG_TO_RAD_PlayerCharacter_Combat;
}

// @f4 0x142aabe90  bscore/bscoremath.h:58
namespace ns_init_DEG_360_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float real_43b40000;
extern float DEG_360_PlayerCharacter_Combat;

void init_DEG_360_PlayerCharacter_Combat()
{
	DEG_360_PlayerCharacter_Combat = real_43b40000 * DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_DEG_360_PlayerCharacter_Combat

// @f4 0x142aabeb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PlayerCharacter_Combat[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter_Combat()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PlayerCharacter_Combat, 0);
}

// @f4 0x142aabf80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter_Combat {
extern float fHk2BSScaleSC_PlayerCharacter_Combat;
extern float fBS2HkScaleSC_PlayerCharacter_Combat;

float init_bhkConvert_fBS2HkScaleSC_PlayerCharacter_Combat()
{
    fBS2HkScaleSC_PlayerCharacter_Combat = 1.0f / fHk2BSScaleSC_PlayerCharacter_Combat;
    return 1.0f / fHk2BSScaleSC_PlayerCharacter_Combat;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter_Combat

// @f4 0x142aacda0  bspathfinding/MovementDefines.h:247
extern float DEG_15_PlayerCharacter_Combat;
extern float fMaxAngleToConsiderForwardC_PlayerCharacter_Combat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter_Combat()
{
    fMaxAngleToConsiderForwardC_PlayerCharacter_Combat = DEG_15_PlayerCharacter_Combat;
}

// @f4 0x142aacdc0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat {
extern float DEG_15_PlayerCharacter_Combat;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat = DEG_15_PlayerCharacter_Combat;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter_Combat

// @f4 0x142aace50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float fSmallAngleS_PlayerCharacter_Combat;

void init_Movement_Constants_fSmallAngleS_PlayerCharacter_Combat()
{
    fSmallAngleS_PlayerCharacter_Combat = DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter_Combat

// @f4 0x142aace70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter_Combat {
extern float DEG_1_PlayerCharacter_Combat;
extern float fSmallAngleSpeedS_PlayerCharacter_Combat;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter_Combat()
{
    fSmallAngleSpeedS_PlayerCharacter_Combat = DEG_1_PlayerCharacter_Combat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter_Combat

// @f4 0x142aacf00  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_PlayerCharacter_Combat;
extern float vBS2HkScaleSC_PlayerCharacter_Combat;
extern float vBS2HkScaleSC_m128_f32_1_PlayerCharacter_Combat;
extern float vBS2HkScaleSC_m128_f32_2_PlayerCharacter_Combat;

void init_bhkConvert_vBS2HkScaleSC_PlayerCharacter_Combat()
{
	vBS2HkScaleSC_PlayerCharacter_Combat = fBS2HkScaleSC_PlayerCharacter_Combat;
	vBS2HkScaleSC_m128_f32_1_PlayerCharacter_Combat = fBS2HkScaleSC_PlayerCharacter_Combat;
	vBS2HkScaleSC_m128_f32_2_PlayerCharacter_Combat = fBS2HkScaleSC_PlayerCharacter_Combat;
}

// @f4 0x142aacf30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter_Combat {
extern float fHk2BSScaleSC_PlayerCharacter_Combat;
extern float vHk2BSScaleSC_PlayerCharacter_Combat;
extern float vHk2BSScaleSC_m128_f32_1_PlayerCharacter_Combat;
extern float vHk2BSScaleSC_m128_f32_2_PlayerCharacter_Combat;

void init_bhkConvert_vHk2BSScaleSC_PlayerCharacter_Combat()
{
	vHk2BSScaleSC_PlayerCharacter_Combat = fHk2BSScaleSC_PlayerCharacter_Combat;
	vHk2BSScaleSC_m128_f32_1_PlayerCharacter_Combat = fHk2BSScaleSC_PlayerCharacter_Combat;
	vHk2BSScaleSC_m128_f32_2_PlayerCharacter_Combat = fHk2BSScaleSC_PlayerCharacter_Combat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter_Combat

// @f4 0x142be3a40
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

// @f4 0x142be3aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter_Combat

// @f4 0x142be3ab0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter_Combat()
{
}

// @f4 0x142be3ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter_Combat

// @f4 0x142be3ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter_Combat

// @f4 0x142be3ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter_Combat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter_Combat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter_Combat

// @f4 0x142be3af0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCharacter_Combat()
{
}
