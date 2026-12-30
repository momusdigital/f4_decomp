// Functions of game/interface/menus/ScopeMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "types/InputEvent.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "TESForm.h"
#include "types/BGSLocation.h"
#include "AIProcess.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/TESPackage.h"
#include "types/CombatController.h"
#include "types/TESFaction.h"
#include "types/BGSDialogueBranch.h"
#include "types/CastPowerItem.h"
#include "types/TESRace.h"
#include "types/Perks.h"
#include "types/BipedAnim.h"

// @f4 0x140bb77b0  game/interface/menus/ScopeMenu.cpp:376
namespace ns_ScopeMenu_HandleEvent {
class BSFixedString;

extern unsigned int UserEvents_QSteady_local_static_guard;      // guard of SteadyStr
extern BSFixedString UserEvents_QSteady_SteadyStr;     // SteadyStr
extern void atexit_UserEvents_QSteady_SteadyStr();            // destructor of SteadyStr

// Interned string handle; its constructor is the game's.
class BSFixedString
{
public:
    BSFixedString(const char* a_cstr);

    const void* pData;              // 0x00
};

// The base of every input event.
class IDEvent
{
public:
    virtual void Slot0();
    virtual void HasIDCode();
    virtual const BSFixedString* GetUserEvent() const;

    unsigned int device;            // 0x08
    unsigned int _DeviceID;             // 0x0C
    void* unk10;                    // 0x10
    InputEvent* pNext;                    // 0x18
    unsigned int uiTimeCode;             // 0x20
    unsigned int eHandled;             // 0x24
    void* strUserEvent_pData;                    // 0x28
    unsigned int id;                // 0x30
    unsigned int unk34;             // 0x34
};

// One button of a device: its value and how long it has been held.
class ButtonEvent : public IDEvent
{
public:
    float fValue;                   // 0x38
    float fHeldDownSecs;            // 0x3C
};

// The kinds of dialogue line an actor can speak.
enum DIALOGUE_SUBTYPE {};

// A living form; the player is one.
class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class MovementControllerNPC;
class Actor
{
public:
    virtual void Slot000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot032();
    virtual void Slot033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Slot04C();
    virtual void Slot04D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue(bool abX);
    void HeavyBreath(DIALOGUE_SUBTYPE a_type, bool abX);

    TESFileArray* SourceFiles_pArray;                 // 0x008
    void* unk010;                 // 0x010
    void* unk018;                 // 0x018
    void* unk020;                 // 0x020
    void* unk028;                 // 0x028
    void* unk030;                 // 0x030
    void* unk038;                 // 0x038
    void* unk040;                 // 0x040
    void* unk048;                 // 0x048
    void* unk050;                 // 0x050
    void* unk058;                 // 0x058
    void* unk060;                 // 0x060
    void* unk068;                 // 0x068
    void* unk070;                 // 0x070
    void* unk078;                 // 0x078
    void* unk080;                 // 0x080
    void* unk088;                 // 0x088
    void* unk090;                 // 0x090
    void* unk098;                 // 0x098
    void* unk0A0;                 // 0x0A0
    void* unk0A8;                 // 0x0A8
    void* unk0B0;                 // 0x0B0
    TESObjectCELL* pParentCell;                 // 0x0B8
    void* unk0C0;                 // 0x0C0
    void* unk0C8;                 // 0x0C8
    void* unk0D0;                 // 0x0D0
    void* unk0D8;                 // 0x0D8
    TESBoundObject* data_pObjectReference;                 // 0x0E0
    void* unk0E8;                 // 0x0E8
    LOADED_REF_DATA* pLoadedData;                 // 0x0F0
    BGSInventoryList* pInventoryList;                 // 0x0F8
    ExtraDataList* spExtraList_pPtr;                 // 0x100
    void* unk108;                 // 0x108
    void* unk110;                 // 0x110
    void* pPostUpdateDispelList;                 // 0x118
    void* unk120;                 // 0x120
    void* unk128;                 // 0x128
    void* unk130;                 // 0x130
    void* unk138;                 // 0x138
    void* unk140;                 // 0x140
    void* unk148;                 // 0x148
    void* unk150;                 // 0x150
    void* unk158;                 // 0x158
    void* unk160;                 // 0x160
    void* unk168;                 // 0x168
    void* unk170;                 // 0x170
    void* pSinksA_pBuffer;                 // 0x178
    void* unk180;                 // 0x180
    void* unk188;                 // 0x188
    void* unk190;                 // 0x190
    void* unk198;                 // 0x198
    void* unk1A0;                 // 0x1A0
    void* pPendingUnregistersA_pBuffer;                 // 0x1A8
    void* unk1B0;                 // 0x1B0
    void* unk1B8;                 // 0x1B8
    void* unk1C0;                 // 0x1C0
    void* unk1C8;                 // 0x1C8
    void* unk1D0;                 // 0x1D0
    void* unk1D8;                 // 0x1D8
    void* unk1E0;                 // 0x1E0
    void* unk1E8;                 // 0x1E8
    void* unk1F0;                 // 0x1F0
    void* unk1F8;                 // 0x1F8
    void* unk200;                 // 0x200
    void* unk208;                 // 0x208
    void* unk210;                 // 0x210
    void* unk218;                 // 0x218
    void* unk220;                 // 0x220
    void* unk228;                 // 0x228
    void* unk230;                 // 0x230
    void* unk238;                 // 0x238
    void* unk240;                 // 0x240
    void* unk248;                 // 0x248
    void* unk250;                 // 0x250
    void* unk258;                 // 0x258
    void* unk260;                 // 0x260
    void* unk268;                 // 0x268
    void* unk270;                 // 0x270
    void* unk278;                 // 0x278
    void* unk280;                 // 0x280
    void* unk288;                 // 0x288
    void* unk290;                 // 0x290
    void* pPendingRegistersA_pBuffer;                 // 0x298
    void* unk2A0;                 // 0x2A0
    void* unk2A8;                 // 0x2A8
    void* unk2B0;                 // 0x2B0
    void* unk2B8;                 // 0x2B8
    void* unk2C0;                 // 0x2C0
    void* unk2C8;                 // 0x2C8
    void* unk2D0;                 // 0x2D0
    void* unk2D8;                 // 0x2D8
    void* unk2E0;                 // 0x2E0
    void* unk2E8;                 // 0x2E8
    TESForm* pEditorLocForm;                 // 0x2F0
    BGSLocation* pEditorLocation;                 // 0x2F8
    AIProcess* pCurrentProcess;                 // 0x300
    ActorMover* pActorMover;                 // 0x308
    BGSKeyword* pSpeakingAnimArchType;                 // 0x310
    MovementControllerNPC* spMovementController_pPtr;                 // 0x318
    TESPackage* pInitialPackage;                 // 0x320
    CombatController* pCombatController;                 // 0x328
    TESFaction* pVendorFaction;                 // 0x330
    void* AVStorage_BaseValuesA_pBuffer;                 // 0x338
    void* unk340;                 // 0x340
    void* unk348;                 // 0x348
    void* AVStorage_ModifiersA_pBuffer;                 // 0x350
    void* unk358;                 // 0x358
    void* unk360;                 // 0x360
    void* unk368;                 // 0x368
    BGSDialogueBranch* pExclusiveBranch;                 // 0x370
    void* unk378;                 // 0x378
    void* unk380;                 // 0x380
    void* unk388;                 // 0x388
    void* unk390;                 // 0x390
    void* unk398;                 // 0x398
    void* unk3A0;                 // 0x3A0
    void* unk3A8;                 // 0x3A8
    void* unk3B0;                 // 0x3B0
    void* unk3B8;                 // 0x3B8
    void* unk3C0;                 // 0x3C0
    void* unk3C8;                 // 0x3C8
    void* unk3D0;                 // 0x3D0
    void* unk3D8;                 // 0x3D8
    void* unk3E0;                 // 0x3E0
    void* unk3E8;                 // 0x3E8
    void* unk3F0;                 // 0x3F0
    void* unk3F8;                 // 0x3F8
    void* unk400;                 // 0x400
    CastPowerItem* pCastPowerItems;                 // 0x408
    TESForm* pSelectedPower;                 // 0x410
    TESRace* pRace;                 // 0x418
    Perks* pPerks;                 // 0x420
    BipedAnim* spBiped_pPtr;                 // 0x428
    void* unk430;                 // 0x430
    void* unk438;                 // 0x438
    void* unk440;                 // 0x440
    void* unk448;                 // 0x448
    void* unk450;                 // 0x450
    void* unk458;                 // 0x458
    void* unk460;                 // 0x460
    void* unk468;                 // 0x468
    void* unk470;                 // 0x470
    void* unk478;                 // 0x478
    void* unk480;                 // 0x480
    void* unk488;                 // 0x488
    void* unk490;                 // 0x490
    void* unk498;                 // 0x498
    void* unk4A0;                 // 0x4A0
    void* unk4A8;                 // 0x4A8
    void* unk4B0;                 // 0x4B0
    void* unk4B8;                 // 0x4B8
    void* unk4C0;                 // 0x4C0
    void* unk4C8;                 // 0x4C8
    void* unk4D0;                 // 0x4D0
    void* unk4D8;                 // 0x4D8
    void* unk4E0;                 // 0x4E0
    void* unk4E8;                 // 0x4E8
    void* unk4F0;                 // 0x4F0
    void* unk4F8;                 // 0x4F8
    void* unk500;                 // 0x500
    void* unk508;                 // 0x508
    void* unk510;                 // 0x510
    void* unk518;                 // 0x518
    void* unk520;                 // 0x520
    void* unk528;                 // 0x528
    void* unk530;                 // 0x530
    void* unk538;                 // 0x538
    void* unk540;                 // 0x540
    void* unk548;                 // 0x548
    void* unk550;                 // 0x550
    void* unk558;                 // 0x558
    void* unk560;                 // 0x560
    void* unk568;                 // 0x568
    void* unk570;                 // 0x570
    void* unk578;                 // 0x578
    void* unk580;                 // 0x580
    void* unk588;                 // 0x588
    void* unk590;                 // 0x590
    void* unk598;                 // 0x598
    void* unk5A0;                 // 0x5A0
    void* unk5A8;                 // 0x5A8
    void* unk5B0;                 // 0x5B0
    void* unk5B8;                 // 0x5B8
    void* unk5C0;                 // 0x5C0
    void* unk5C8;                 // 0x5C8
    void* unk5D0;                 // 0x5D0
    void* unk5D8;                 // 0x5D8
    void* unk5E0;                 // 0x5E0
    void* unk5E8;                 // 0x5E8
    void* unk5F0;                 // 0x5F0
    void* unk5F8;                 // 0x5F8
    void* unk600;                 // 0x600
    void* unk608;                 // 0x608
    void* unk610;                 // 0x610
    void* unk618;                 // 0x618
    void* unk620;                 // 0x620
    void* unk628;                 // 0x628
    void* unk630;                 // 0x630
    void* unk638;                 // 0x638
    void* unk640;                 // 0x640
    void* unk648;                 // 0x648
    void* unk650;                 // 0x650
    void* unk658;                 // 0x658
    void* unk660;                 // 0x660
    void* unk668;                 // 0x668
    void* unk670;                 // 0x670
    void* unk678;                 // 0x678
    void* unk680;                 // 0x680
    void* unk688;                 // 0x688
    void* unk690;                 // 0x690
    void* unk698;                 // 0x698
    void* unk6A0;                 // 0x6A0
    void* unk6A8;                 // 0x6A8
    void* unk6B0;                 // 0x6B0
    void* unk6B8;                 // 0x6B8
    void* unk6C0;                 // 0x6C0
    void* unk6C8;                 // 0x6C8
    void* unk6D0;                 // 0x6D0
    void* unk6D8;                 // 0x6D8
    void* unk6E0;                 // 0x6E0
    void* unk6E8;                 // 0x6E8
    void* unk6F0;                 // 0x6F0
    void* unk6F8;                 // 0x6F8
    void* unk700;                 // 0x700
    void* unk708;                 // 0x708
    void* unk710;                 // 0x710
    void* unk718;                 // 0x718
    void* unk720;                 // 0x720
    void* unk728;                 // 0x728
    void* unk730;                 // 0x730
    void* unk738;                 // 0x738
    void* unk740;                 // 0x740
    void* unk748;                 // 0x748
    void* unk750;                 // 0x750
    void* unk758;                 // 0x758
    void* unk760;                 // 0x760
    void* unk768;                 // 0x768
    void* unk770;                 // 0x770
    void* unk778;                 // 0x778
    void* unk780;                 // 0x780
    void* unk788;                 // 0x788
    void* unk790;                 // 0x790
    void* unk798;                 // 0x798
    void* unk7A0;                 // 0x7A0
    void* unk7A8;                 // 0x7A8
    void* unk7B0;                 // 0x7B0
    void* unk7B8;                 // 0x7B8
    void* unk7C0;                 // 0x7C0
    void* unk7C8;                 // 0x7C8
    void* unk7D0;                 // 0x7D0
    void* unk7D8;                 // 0x7D8
    void* unk7E0;                 // 0x7E0
    void* unk7E8;                 // 0x7E8
    void* unk7F0;                 // 0x7F0
    void* unk7F8;                 // 0x7F8
    void* unk800;                 // 0x800
    void* unk808;                 // 0x808
    void* unk810;                 // 0x810
    void* unk818;                 // 0x818
    void* unk820;                 // 0x820
    void* unk828;                 // 0x828
    void* unk830;                 // 0x830
    void* unk838;                 // 0x838
    void* unk840;                 // 0x840
    void* unk848;                 // 0x848
    void* unk850;                 // 0x850
    void* unk858;                 // 0x858
    void* unk860;                 // 0x860
    void* unk868;                 // 0x868
    void* unk870;                 // 0x870
    void* unk878;                 // 0x878
    void* unk880;                 // 0x880
    void* unk888;                 // 0x888
    void* unk890;                 // 0x890
    void* unk898;                 // 0x898
    void* unk8A0;                 // 0x8A0
    void* unk8A8;                 // 0x8A8
    void* unk8B0;                 // 0x8B0
    void* unk8B8;                 // 0x8B8
    void* unk8C0;                 // 0x8C0
    void* unk8C8;                 // 0x8C8
    void* unk8D0;                 // 0x8D0
    void* unk8D8;                 // 0x8D8
    void* unk8E0;                 // 0x8E0
    void* unk8E8;                 // 0x8E8
    void* unk8F0;                 // 0x8F0
    void* unk8F8;                 // 0x8F8
    void* unk900;                 // 0x900
    void* unk908;                 // 0x908
    void* unk910;                 // 0x910
    void* unk918;                 // 0x918
    void* unk920;                 // 0x920
    void* unk928;                 // 0x928
    void* unk930;                 // 0x930
    void* unk938;                 // 0x938
    void* unk940;                 // 0x940
    void* unk948;                 // 0x948
    void* unk950;                 // 0x950
    void* unk958;                 // 0x958
    void* unk960;                 // 0x960
    void* unk968;                 // 0x968
    void* unk970;                 // 0x970
    void* unk978;                 // 0x978
    void* unk980;                 // 0x980
    void* unk988;                 // 0x988
    void* unk990;                 // 0x990
    void* unk998;                 // 0x998
    void* unk9A0;                 // 0x9A0
    void* unk9A8;                 // 0x9A8
    void* unk9B0;                 // 0x9B0
    void* unk9B8;                 // 0x9B8
    void* unk9C0;                 // 0x9C0
    void* unk9C8;                 // 0x9C8
    void* unk9D0;                 // 0x9D0
    void* unk9D8;                 // 0x9D8
    void* unk9E0;                 // 0x9E0
    void* unk9E8;                 // 0x9E8
    void* unk9F0;                 // 0x9F0
    void* unk9F8;                 // 0x9F8
    void* unkA00;                 // 0xA00
    void* unkA08;                 // 0xA08
    void* unkA10;                 // 0xA10
    void* unkA18;                 // 0xA18
    void* unkA20;                 // 0xA20
    void* unkA28;                 // 0xA28
    void* unkA30;                 // 0xA30
    void* unkA38;                 // 0xA38
    void* unkA40;                 // 0xA40
    void* unkA48;                 // 0xA48
    void* unkA50;                 // 0xA50
    void* unkA58;                 // 0xA58
    void* unkA60;                 // 0xA60
    void* unkA68;                 // 0xA68
    void* unkA70;                 // 0xA70
    void* unkA78;                 // 0xA78
    void* unkA80;                 // 0xA80
    void* unkA88;                 // 0xA88
    void* unkA90;                 // 0xA90
    void* unkA98;                 // 0xA98
    void* unkAA0;                 // 0xAA0
    void* unkAA8;                 // 0xAA8
    void* unkAB0;                 // 0xAB0
    void* unkAB8;                 // 0xAB8
    void* unkAC0;                 // 0xAC0
    void* unkAC8;                 // 0xAC8
    void* unkAD0;                 // 0xAD0
    void* unkAD8;                 // 0xAD8
    void* unkAE0;                 // 0xAE0
    void* unkAE8;                 // 0xAE8
    void* unkAF0;                 // 0xAF0
    void* unkAF8;                 // 0xAF8
    void* unkB00;                 // 0xB00
    void* unkB08;                 // 0xB08
    void* unkB10;                 // 0xB10
    void* unkB18;                 // 0xB18
    void* unkB20;                 // 0xB20
    void* unkB28;                 // 0xB28
    void* unkB30;                 // 0xB30
    void* unkB38;                 // 0xB38
    void* unkB40;                 // 0xB40
    void* unkB48;                 // 0xB48
    void* unkB50;                 // 0xB50
    void* unkB58;                 // 0xB58
    void* unkB60;                 // 0xB60
    void* unkB68;                 // 0xB68
    void* unkB70;                 // 0xB70
    void* unkB78;                 // 0xB78
    void* unkB80;                 // 0xB80
    void* unkB88;                 // 0xB88
    void* unkB90;                 // 0xB90
    void* unkB98;                 // 0xB98
    void* unkBA0;                 // 0xBA0
    void* unkBA8;                 // 0xBA8
    void* unkBB0;                 // 0xBB0
    void* unkBB8;                 // 0xBB8
    void* unkBC0;                 // 0xBC0
    void* unkBC8;                 // 0xBC8
    void* unkBD0;                 // 0xBD0
    void* unkBD8;                 // 0xBD8
    void* unkBE0;                 // 0xBE0
    void* unkBE8;                 // 0xBE8
    void* unkBF0;                 // 0xBF0
    void* unkBF8;                 // 0xBF8
    void* unkC00;                 // 0xC00
    void* unkC08;                 // 0xC08
    void* unkC10;                 // 0xC10
    void* unkC18;                 // 0xC18
    void* unkC20;                 // 0xC20
    void* unkC28;                 // 0xC28
    void* unkC30;                 // 0xC30
    void* unkC38;                 // 0xC38
    void* unkC40;                 // 0xC40
    void* unkC48;                 // 0xC48
    void* unkC50;                 // 0xC50
    void* unkC58;                 // 0xC58
    void* unkC60;                 // 0xC60
    void* unkC68;                 // 0xC68
    void* unkC70;                 // 0xC70
    void* unkC78;                 // 0xC78
    void* unkC80;                 // 0xC80
    void* unkC88;                 // 0xC88
    void* unkC90;                 // 0xC90
    void* unkC98;                 // 0xC98
    void* unkCA0;                 // 0xCA0
    void* unkCA8;                 // 0xCA8
    void* unkCB0;                 // 0xCB0
    void* unkCB8;                 // 0xCB8
    void* unkCC0;                 // 0xCC0
    void* unkCC8;                 // 0xCC8
    void* unkCD0;                 // 0xCD0
    void* unkCD8;                 // 0xCD8
    void* unkCE0;                 // 0xCE0
    void* unkCE8;                 // 0xCE8
    void* unkCF0;                 // 0xCF0
    void* unkCF8;                 // 0xCF8
    void* unkD00;                 // 0xD00
    void* unkD08;                 // 0xD08
    void* unkD10;                 // 0xD10
    void* unkD18;                 // 0xD18
    void* unkD20;                 // 0xD20
    void* unkD28;                 // 0xD28
    void* unkD30;                 // 0xD30
    void* unkD38;                 // 0xD38
    void* unkD40;                 // 0xD40
    void* unkD48;                 // 0xD48
    void* unkD50;                 // 0xD50
    void* unkD58;                 // 0xD58
    void* unkD60;                 // 0xD60
    void* unkD68;                 // 0xD68
    void* unkD70;                 // 0xD70
    void* unkD78;                 // 0xD78
    void* unkD80;                 // 0xD80
    void* unkD88;                 // 0xD88
    void* unkD90;                 // 0xD90
    void* unkD98;                 // 0xD98
    void* unkDA0;                 // 0xDA0
    void* unkDA8;                 // 0xDA8
    void* unkDB0;                 // 0xDB0
    void* unkDB8;                 // 0xDB8
    void* unkDC0;                 // 0xDC0
    void* unkDC8;                 // 0xDC8
    void* unkDD0;                 // 0xDD0
    void* unkDD8;                 // 0xDD8
    void* unkDE0;                 // 0xDE0
    void* unkDE8;                 // 0xDE8
    void* unkDF0;                 // 0xDF0
    void* unkDF8;                 // 0xDF8
    unsigned char unkE00;           // 0xE00
    unsigned char unkE01;           // 0xE01
};

// The player's form.
class PlayerCharacter : public Actor
{
};

// Reference-count policy of BSTSmartPointer: the object carries the count itself.
class BSTSmartPointerIntrusiveRefCount {};

// A smart pointer whose pointee holds the reference count.
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const
    {
        return pData;
    }

    T* pData;                       // 0x00
};

extern BSTSmartPointer<PlayerCharacter, BSTSmartPointerIntrusiveRefCount> pPlayer_2;   // the player

// The base of every game menu.
class GameMenuBase
{
public:
    virtual void Slot000();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
};

// The menu of a weapon's scope.
class ScopeMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 0x140bb77b0
void ScopeMenu::HandleEvent(const ButtonEvent* apEvent)
{
    // Q14: initialisation of the local static SteadyStr, written out.
    unsigned int flags = UserEvents_QSteady_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        UserEvents_QSteady_local_static_guard = flags;
        new (&UserEvents_QSteady_SteadyStr) BSFixedString("Steady");
        atexit(atexit_UserEvents_QSteady_SteadyStr);
    }

    if (apEvent->GetUserEvent()->pData == UserEvents_QSteady_SteadyStr.pData)
    {
        pPlayer_2->StopCurrentDialogue(false);
        if (apEvent->fValue == 0.0f || apEvent->fHeldDownSecs != 0.0f)
        {
            if (pPlayer_2->unkE01 & 8)
            {
                pPlayer_2->HeavyBreath(static_cast<DIALOGUE_SUBTYPE>(0x6b), false);
            }
        }
        else
        {
            pPlayer_2->HeavyBreath(static_cast<DIALOGUE_SUBTYPE>(0x6a), false);
        }
        int iSteady = (apEvent->fValue != 0.0f && apEvent->fHeldDownSecs == 0.0f) ? 1 : 0;
        pPlayer_2->unkE01 = (pPlayer_2->unkE01 & ~8) | ((iSteady << 3) & 8);
        const_cast<ButtonEvent*>(apEvent)->eHandled = 2;
    }
}
}   // namespace ns_ScopeMenu_HandleEvent
