// src: PC_PDB_2019 0x140e46100
#include "f4_common.h"
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSFaceGenAnimationData.h"
#include "BSPointerHandle.h"
#include "BSSimpleList.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "IAnimationGraphManagerHolder.h"
#include "TESObjectREFR.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"
#include "types/MiddleHighProcessData.h"
#include "types/MiddleLowProcessData.h"
#include "types/ObjectstoAcquire.h"
#include "types/LipSynchAnim.h"

class TESBoundObject;


// The resource database traits of the lip-synch animations (private stand-ins for the BSResource templates).
namespace LipSynchAnimDB
{
    struct DBTraits {};
}


namespace NonMorphFaceManagement
{
    struct InstanceData
    {
        void* pInstance;   // 0x0
    };

    void RequestInstanceHandle(InstanceData& arData, unsigned int aiCount, const BSFixedString* apNames, IAnimationGraphManagerHolder& arHolder);
    void SpeakSound(InstanceData& arData, const LipResourceHandle& arhAnim, BSSoundHandle ahSound);
}

struct HighProcessData
{
    NonMorphFaceManagement::InstanceData faceData;   // 0x0
};

class TESRace
{
public:
    uint64_t unk000;   // 0x0
    uint64_t SourceFiles_pArray;   // 0x8
    uint64_t unk010;   // 0x10
    uint64_t unk018;   // 0x18
    uint64_t unk020;   // 0x20
    uint64_t strFullName_StringData_pData;   // 0x28
    uint64_t unk030;   // 0x30
    uint64_t unk038;   // 0x38
    uint64_t unk040;   // 0x40
    uint64_t unk048;   // 0x48
    uint64_t pSpellData;   // 0x50
    uint64_t unk058;   // 0x58
    uint64_t pFormSkin;   // 0x60
    uint64_t unk068;   // 0x68
    uint64_t unk070;   // 0x70
    uint64_t unk078;   // 0x78
    uint64_t unk080;   // 0x80
    uint64_t pKeywordsA;   // 0x88
    uint64_t unk090;   // 0x90
    uint64_t unk098;   // 0x98
    uint64_t spAttackDataMap_m_pObject;   // 0xa0
    uint64_t unk0A8;   // 0xa8
    uint64_t pProperties;   // 0xb0
    uint64_t unk0B8;   // 0xb8
    uint64_t unk0C0;   // 0xc0
    uint64_t unk0C8;   // 0xc8
    uint64_t unk0D0;   // 0xd0
    uint64_t unk0D8;   // 0xd8
    uint64_t unk0E0;   // 0xe0
    uint64_t unk0E8;   // 0xe8
    uint64_t unk0F0;   // 0xf0
    uint64_t unk0F8;   // 0xf8
    uint64_t unk100;   // 0x100
    uint64_t unk108;   // 0x108
    uint64_t unk110;   // 0x110
    uint64_t unk118;   // 0x118
    uint64_t unk120;   // 0x120
    uint64_t unk128;   // 0x128
    uint64_t unk130;   // 0x130
    uint64_t unk138;   // 0x138
    uint64_t unk140;   // 0x140
    uint64_t unk148;   // 0x148
    uint64_t unk150;   // 0x150
    uint64_t unk158;   // 0x158
    uint64_t unk160;   // 0x160
    uint64_t unk168;   // 0x168
    uint64_t unk170;   // 0x170
    uint64_t unk178;   // 0x178
    uint64_t Data_fHeight;   // 0x180
    uint64_t unk188;   // 0x188
    uint64_t unk190;   // 0x190
    uint64_t unk198;   // 0x198
    unsigned int iFlags;   // 0x1a0: bit 1 is set for races with a face generator
    unsigned int Data_fAccelerate;   // 0x1a4
    uint64_t unk1A8;   // 0x1a8
    uint64_t unk1B0;   // 0x1b0
    uint64_t unk1B8;   // 0x1b8
    uint64_t unk1C0;   // 0x1c0
    uint64_t unk1C8;   // 0x1c8
    uint64_t unk1D0;   // 0x1d0
    uint64_t unk1D8;   // 0x1d8
    uint64_t unk1E0;   // 0x1e0
    uint64_t unk1E8;   // 0x1e8
    uint64_t unk1F0;   // 0x1f0
    uint64_t unk1F8;   // 0x1f8
    uint64_t unk200;   // 0x200
    uint64_t Data_pOnCrippleExplosion;   // 0x208
    uint64_t Data_pOnCrippleGenericDebris;   // 0x210
    uint64_t Data_pOnCrippleImpactDataSet;   // 0x218
    uint64_t unk220;   // 0x220
    uint64_t Data_pDismemberExplosion;   // 0x228
    uint64_t Data_pDismemberGenericDebris;   // 0x230
    uint64_t Data_pDismemberImpactDataSet;   // 0x238
    uint64_t unk240;   // 0x240
    uint64_t Data_pExplosion;   // 0x248
    uint64_t Data_pExplosionGenericDebris;   // 0x250
    uint64_t Data_pExplosionImpactDataSet;   // 0x258
    uint64_t unk260;   // 0x260
    uint64_t Data_pSubsegmentExplosion;   // 0x268
    uint64_t unk270;   // 0x270
    uint64_t unk278;   // 0x278
    uint64_t unk280;   // 0x280
    uint64_t unk288;   // 0x288
    uint64_t unk290;   // 0x290
    uint64_t unk298;   // 0x298
    uint64_t unk2A0;   // 0x2a0
    uint64_t unk2A8;   // 0x2a8
    uint64_t unk2B0;   // 0x2b0
    uint64_t unk2B8;   // 0x2b8
    uint64_t unk2C0;   // 0x2c0
    uint64_t unk2C8;   // 0x2c8
    uint64_t unk2D0;   // 0x2d0
    uint64_t unk2D8;   // 0x2d8
    uint64_t unk2E0;   // 0x2e0
    uint64_t unk2E8;   // 0x2e8
    uint64_t unk2F0;   // 0x2f0
    uint64_t unk2F8;   // 0x2f8
    uint64_t unk300;   // 0x300
    uint64_t unk308;   // 0x308
    uint64_t unk310;   // 0x310
    uint64_t unk318;   // 0x318
    uint64_t unk320;   // 0x320
    uint64_t unk328;   // 0x328
    uint64_t unk330;   // 0x330
    uint64_t unk338;   // 0x338
    uint64_t unk340;   // 0x340
    uint64_t unk348;   // 0x348
    uint64_t unk350;   // 0x350
    uint64_t unk358;   // 0x358
    uint64_t unk360;   // 0x360
    uint64_t unk368;   // 0x368
    uint64_t unk370;   // 0x370
    uint64_t pBodyPartData;   // 0x378
    uint64_t SoundTagComponent;   // 0x380
    uint64_t unk388;   // 0x388
    uint64_t AttachParents_pArray;   // 0x390
    uint64_t unk398;   // 0x398
    uint64_t cFormEditorID_pData;   // 0x3a0
    uint64_t pBloodImpactMaterial;   // 0x3a8
    uint64_t pDismemberBlood;   // 0x3b0
    uint64_t pMeatCapTextureSet;   // 0x3b8
    uint64_t pMeatCollarTextureSet;   // 0x3c0
    uint64_t pCorpseOpenSound;   // 0x3c8
    uint64_t pCorpseCloseSound;   // 0x3d0
    uint64_t unk3D8;   // 0x3d8
    uint64_t unk3E0;   // 0x3e0
    uint64_t unk3E8;   // 0x3e8
    uint64_t unk3F0;   // 0x3f0
    uint64_t unk3F8;   // 0x3f8
    uint64_t unk400;   // 0x400
    uint64_t unk408;   // 0x408
    uint64_t unk410;   // 0x410
    uint64_t unk418;   // 0x418
    uint64_t unk420;   // 0x420
    uint64_t unk428;   // 0x428
    uint64_t unk430;   // 0x430
    uint64_t unk438;   // 0x438
    uint64_t unk440;   // 0x440
    uint64_t unk448;   // 0x448
    uint64_t unk450;   // 0x450
    uint64_t unk458;   // 0x458
    uint64_t unk460;   // 0x460
    uint64_t unk468;   // 0x468
    uint64_t unk470;   // 0x470
    uint64_t unk478;   // 0x478
    uint64_t unk480;   // 0x480
    uint64_t unk488;   // 0x488
    uint64_t unk490;   // 0x490
    uint64_t unk498;   // 0x498
    uint64_t unk4A0;   // 0x4a0
    uint64_t unk4A8;   // 0x4a8
    uint64_t unk4B0;   // 0x4b0
    uint64_t unk4B8;   // 0x4b8
    uint64_t unk4C0;   // 0x4c0
    uint64_t unk4C8;   // 0x4c8
    uint64_t unk4D0;   // 0x4d0
    uint64_t unk4D8;   // 0x4d8
    uint64_t unk4E0;   // 0x4e0
    uint64_t unk4E8;   // 0x4e8
    uint64_t unk4F0;   // 0x4f0
    uint64_t unk4F8;   // 0x4f8
    uint64_t unk500;   // 0x500
    uint64_t unk508;   // 0x508
    uint64_t unk510;   // 0x510
    uint64_t unk518;   // 0x518
    uint64_t unk520;   // 0x520
    uint64_t unk528;   // 0x528
    uint64_t unk530;   // 0x530
    uint64_t unk538;   // 0x538
    uint64_t unk540;   // 0x540
    uint64_t unk548;   // 0x548
    uint64_t unk550;   // 0x550
    uint64_t unk558;   // 0x558
    uint64_t unk560;   // 0x560
    uint64_t unk568;   // 0x568
    uint64_t unk570;   // 0x570
    uint64_t unk578;   // 0x578
    uint64_t unk580;   // 0x580
    uint64_t unk588;   // 0x588
    uint64_t unk590;   // 0x590
    uint64_t unk598;   // 0x598
    uint64_t unk5A0;   // 0x5a0
    uint64_t unk5A8;   // 0x5a8
    uint64_t unk5B0;   // 0x5b0
    uint64_t unk5B8;   // 0x5b8
    uint64_t unk5C0;   // 0x5c0
    uint64_t unk5C8;   // 0x5c8
    uint64_t unk5D0;   // 0x5d0
    uint64_t EquipSlotArray_pBuffer;   // 0x5d8
    uint64_t unk5E0;   // 0x5e0
    uint64_t unk5E8;   // 0x5e8
    uint64_t unk5F0;   // 0x5f0
    uint64_t pUnarmedWeapon;   // 0x5f8
    uint64_t pMorphRace;   // 0x600
    uint64_t pArmorParentRace;   // 0x608
    uint64_t pDialogueQuest;   // 0x610
    uint64_t SpeedOverrideA_pBuffer;   // 0x618
    uint64_t unk620;   // 0x620
    uint64_t unk628;   // 0x628
    const BSFixedString* pLipSynchNames;   // 0x630: the names NonMorphFaceManagement::RequestInstanceHandle copies
    uint64_t unk638;   // 0x638
    unsigned int iLipSynchNameCount;   // 0x640: 0 when the race has no names of its own
    bool HasFaceGen() const { return ((iFlags >> 1) & 1) != 0; }   // race flag bit 1
};

// The count of lip-synch names a race with a face generator gets when it declares none of its own.
static const unsigned int kDefaultLipSynchNameCount = 0x2b;

namespace
{
    // Asks for the face instance handle of a race with lip-synch names when the high process has none yet.
    void GetNonMorphFaceManagementHandleIfNecessary(HighProcessData& arHighProcess, Actor& arActor)
    {
        if (arHighProcess.faceData.pInstance)
            return;
        TESRace* pRace = arActor.pRace;
        unsigned int uiCount = pRace->iLipSynchNameCount;
        if (pRace->iLipSynchNameCount == 0)
        {
            if (pRace->HasFaceGen())
                uiCount += kDefaultLipSynchNameCount;
        }
        // Only the race's own names are requested; the default count alone does not start an instance.
        if (uiCount && arActor.pRace->iLipSynchNameCount)
            NonMorphFaceManagement::RequestInstanceHandle(arHighProcess.faceData, uiCount, pRace->pLipSynchNames, arActor);
    }
}

// AIProcess (0xe8): the process data of an actor, at the offsets of the shared layout; the two methods below are
// declared here because the process methods are not part of the shared data members.
class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6

    BSFaceGenAnimationData* GetFaceAnimationData(Actor& arActor);
    void SetFacesLipSynchResourceAndSoundHandle(Actor& arActor, LipResourceHandle& arhAnim, BSSoundHandle ahSound);
};

void AIProcess::SetFacesLipSynchResourceAndSoundHandle(Actor& arActor, LipResourceHandle& arhAnim, BSSoundHandle ahSound)
{
    BSFaceGenAnimationData* pFaceAnimationData = GetFaceAnimationData(arActor);
    if (pFaceAnimationData)
    {
        pFaceAnimationData->hCurrentSound = ahSound;
        pFaceAnimationData->SetLipSynchAnimResource(arhAnim);
        return;
    }

    if (pHigh)
    {
        GetNonMorphFaceManagementHandleIfNecessary(*pHigh, arActor);
        if (pHigh->faceData.pInstance)
            NonMorphFaceManagement::SpeakSound(pHigh->faceData, arhAnim, ahSound);
    }
}
