// Functions of game/magic/TelekinesisEffect in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TelekinesisEffect
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "NiAVObject.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hkRefCountedProperties.h"

// @f4 0x140c89ba0  game/magic/TelekinesisEffect.cpp:271
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
// TelekinesisEffect::CreateSpring: grabs the effect's target with the player's mouse spring. When the effect hits
// several objects, a small sphere query around the target collects the bodies next to it, and up to three of them
// are grabbed as well, at the same distance from the player's eye as the target.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TelekinesisEffect
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS

class ExtraDataList;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    OBJ_REFR data;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* pExtraList;
    uint64_t unk108;
};

class ExtraDataList
{
public:
    void NotifyGuardsAboutActivation(TESObjectREFR* apActivatedRef, TESObjectREFR* apActivator, bool abOwnerAlarm);
};

class Actor : public TESObjectREFR
{
public:
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4a0();
    virtual void unknown4a8();
    virtual void unknown4b0();
    virtual void unknown4b8();
    virtual void unknown4c0();
    virtual void unknown4c8();
    virtual void unknown4d0();
    virtual void unknown4d8();
    virtual void unknown4e0();
    virtual void unknown4e8();
    virtual void unknown4f0();
    virtual void unknown4f8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void unknown5b8();
    virtual void unknown5c0();
    virtual void unknown5c8();
    virtual void unknown5d0();
    virtual void unknown5d8();
    virtual void unknown5e0();
    virtual void unknown5e8();
    virtual void unknown5f0();
    virtual void unknown5f8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual void unknown638();
    virtual void unknown640();
    virtual void unknown648();
    virtual void unknown650();
    virtual void unknown658();
    virtual void unknown660();
    virtual void unknown668();
    virtual void unknown670();
    virtual void unknown678();
    virtual void unknown680();
    virtual void unknown688();
    virtual void unknown690();
    virtual void unknown698();
    virtual void unknown6a0();
    virtual void unknown6a8();
    virtual void unknown6b0();
    virtual void unknown6b8();
    virtual void unknown6c0();
    virtual void unknown6c8();
    virtual void unknown6d0();
    virtual void unknown6d8();
    virtual void unknown6e0();
    virtual void unknown6e8();
    virtual void unknown6f0();
    virtual void unknown6f8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void GetEyeVector(NiPoint3& arOrigin, NiPoint3& arDirection, bool abIncludeCameraOffset) const;
};

class hknpBSMouseSpringAction;
hkVector4f* hknpBSMouseSpringAction_getWorldPosition(hknpBSMouseSpringAction* apAction);

class PlayerCharacter : public Actor
{
public:
    enum GrabbingType
    {
        GRABBING_NONE,
        GRABBING_DEFAULT,
        GRABBING_TELEKINESIS
    };
    bool CreateMouseSpring(TESObjectREFR* apRef, GrabbingType aeType, float afDistance, NiAVObject* apNode,
                           const NiPoint3& arOffset);
    void DestroyMouseSprings();
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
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
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t pPendingUnregistersA_pBuffer;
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
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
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
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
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
    uint64_t pSinksA_pBuffer;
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
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6E8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8A8;
    uint64_t pCachedWorldspace;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t kQueuedTargetLoc_pWorld;
    uint64_t kQueuedTargetLoc_pInterior;
    uint64_t kQueuedTargetLoc_pTransitionTel;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;
    uint64_t kQueuedTargetLoc_iArrivalFuncData;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t QueuedFlightLoc_pWorld;
    uint64_t QueuedFlightLoc_pInterior;
    uint64_t QueuedFlightLoc_pTransitionTel;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t QueuedFlightLoc_pWalkThroughDoor;
    uint64_t QueuedFlightLoc_pfnArrivalFunc;
    uint64_t QueuedFlightLoc_iArrivalFuncData;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9D0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unkA30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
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
    BSTArray<hknpBSMouseSpringAction*, BSTArrayHeapAllocator> MouseSprings;
    uint64_t unkB50;
    uint64_t unkB58;
    uint32_t fGrabObjectWeight;
    float fGrabDistance;
};

extern NiPointer<PlayerCharacter> pPlayer;


// Q14: begin set as zero-then-assign, end as a conditional with the empty case first (block order)
template <class T>
BSTArrayIterator<T> begin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : arArray.data);
}

template <class T>
BSTArrayIterator<T> end(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(!arArray.size ? 0 : arArray.data + arArray.size);
}


template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


// Q14: the handle manager's lookups, defined in this unit as in the game's header
template <>
class BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
{
public:
    static bool GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<TESObjectREFR>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

template <>
class BSPointerHandleManagerInterface<Actor, HandleManager>
{
public:
    static bool GetSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<Actor>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<Actor*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

namespace MagicUtilities
{
    bool IsValidTelekinesisRef(TESObjectREFR* apRef);
}

class hknpWorld;
class hknpBSWorld;

hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* apCollisionObject);

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

// Havok physics query types (hknp, Havok 2014.1)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        void init()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hknpCollisionResult() {}

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_hitResultLo;
    hkUint32 m_hitResultHi;
};

extern const hkQuadFloat32 g_vectorfConstants_34_m128_f32_0;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern const float real_3e800000;
extern const float fHk2BSScaleSC_TelekinesisEffect;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& arHit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    hknpAllHitsCollector() { m_earlyOutHitFraction.m_real = g_vectorfConstants_34_m128_f32_0; }
    ~hknpAllHitsCollector() { reset(); }
    virtual void reset()
    {
        m_hits.clear();
        m_earlyOutHitFraction.m_real = g_vectorfConstants_34_m128_f32_0;
    }
    virtual void addHit(const hknpCollisionResult& arHit);
    virtual bool hasHit() const;
    virtual int getNumHits() const { return m_hits.getSize(); }
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class hknpCollisionFilter;
class hknpShape;

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& arShape, hkReal afMaxDistance)
        : m_shape(&arShape), m_maxDistance(afMaxDistance), m_shapeKeyMask(0)
    {
    }
    const hknpShape* m_shape;
    hkReal m_maxDistance;
    hkUint64 m_shapeKeyMask;
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkUint8 aType, hkReal afConvexRadius) : m_convexRadius(afConvexRadius), m_properties(0)
    {
        m_flags = 0x111;
        m_numShapeKeyBits = 0;
        m_dispatchType = aType;
        m_userData = 0;
    }
    virtual ~hknpShape() {}

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkReal afRadius) : hknpShape(1, afRadius)
    {
        m_verticesSize = 4;
        m_verticesOffset = 0x10;
    }
    hkVector4f* getVertices() { return reinterpret_cast<hkVector4f*>(reinterpret_cast<hkUint8*>(&m_verticesSize) + m_verticesOffset); }
    hkUint64 m_unk28;
    hkUint16 m_verticesSize;
    hkUint16 m_verticesOffset;
};

class hknpSphereShape : public hknpConvexShape
{
public:
    hknpSphereShape(const hkVector4f& arCenter, hkReal afRadius) : hknpConvexShape(afRadius)
    {
        for (int i = 0; i < 4; ++i)
        {
            m_vertices[i] = arCenter;
            m_vertices[i].m_quad.m128_i32[3] = 0x3f000000;
        }
    }
    virtual ~hknpSphereShape() {}
    __declspec(align(16)) hkVector4f m_vertices[4];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint32 m_value;
};

class hknpModifierManager
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk220;
    uint64_t unk228;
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
    uint64_t m_neighborWeldingModifier;
    uint64_t m_motionWeldingModifier;
    uint64_t m_triangleWeldingModifier;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint32_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    hknpCollisionFilter* m_collisionFilter;
};

class hknpWorld : public hkReferencedObject
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& arQuery, const hkTransformf& arQueryTransform,
                          hknpCollisionQueryCollector* apCollector) const;
    struct ReadAccessScope
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccessScope(hknpThreadSafetyCheck& arCheck) : m_check(arCheck) { m_check.acquireReadAccess(); }
        ~ReadAccessScope() { m_check.releaseReadAccess(); }
    };
    hknpCollisionFilter* getCollisionFilter()
    {
        ReadAccessScope scope(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }
    uint64_t m_bodyManager_m_world;
    uint64_t m_bodyManager_m_motionManager;
    uint64_t m_bodyManager_m_bodies_m_data;
    uint64_t unk028;
    int64_t unk030;
    uint64_t m_bodyManager_m_previousAabbs_m_data;
    uint64_t unk040;
    uint64_t m_bodyManager_m_bodyNames_m_data;
    uint64_t unk050;
    uint64_t m_bodyManager_m_propertyMap_m_elem;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t m_bodyManager_m_activeBodyIds_m_data;
    uint64_t unk080;
    uint64_t m_bodyManager_m_bodyIdToCellIndexMap_m_data;
    uint64_t unk090;
    uint64_t m_bodyManager_m_scheduledBodyChanges_m_data;
    uint64_t unk0A0;
    uint64_t m_bodyManager_m_scheduledBodyChangeIndices_m_data;
    uint64_t unk0B0;
    uint64_t m_bodyManager_m_bodiesToAddAsActive_m_data;
    uint64_t unk0C0;
    uint64_t m_bodyManager_m_bodiesToAddAsInactive_m_data;
    uint64_t unk0D0;
    uint64_t m_motionManager_m_bodyManager;
    uint64_t m_motionManager_m_motions_m_data;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t m_motionManager_m_activeMotionGrid_m_data;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t m_constraintManager_m_world;
    uint64_t m_constraintManager_m_constraintBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    hknpModifierManager* m_modifierManager;
    uint64_t m_persistentStreamAllocator_m_pntr;
    uint64_t m_stepLocalStreamAllocator;
    uint64_t m_simulation;
    uint64_t m_spaceSplitter;
    uint64_t m_broadPhase;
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
    uint64_t m_collisionCacheManager;
    uint64_t m_collisionDispatcher;
    uint64_t m_collisionQueryDispatcher;
    uint64_t unk208;
    uint64_t m_lastFrameContactData_m_allocator;
    uint64_t unk218;
    uint64_t m_lastFrameContactData_m_blockStreamPpu;
    uint64_t unk228;
    uint64_t m_lastFrameContactData_m_blocks_m_data;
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
    uint64_t m_contactSolver;
    uint64_t m_constraintAtomSolver;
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
    uint64_t m_solverVelocities_m_data;
    uint64_t unk480;
    uint64_t m_solverSumVelocities_m_data;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t m_deactivationManager;
    uint64_t unk4A8;
    uint64_t m_signals_m_worldDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_worldShifted_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyAdded_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyRemoved_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_motionDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_staticBodyMoved_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodySwitchStaticDynamic_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyAttached_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyDetached_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyShapeChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_bodyChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintBufferFull_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintBufferChanged_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintCreated_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintDestroyed_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintEnabled_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_constraintDisabled_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_immediateConstraintAdded_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_preCollide_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_postCollide_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_preSolve_m_slots_m_ptrAndInt;
    uint64_t m_signals_m_postSolve_m_slots_m_ptrAndInt;
    uint64_t m_commandDispatcher;
    uint64_t m_traceDispatcher_m_pntr;
    uint64_t m_userData;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t m_defaultModifierSet_m_pntr;
    uint64_t m_materialLibrary_m_pntr;
    uint64_t m_motionPropertiesLibrary_m_pntr;
    uint64_t m_qualityLibrary_m_pntr;
    uint64_t m_dirtyMaterials_m_storage_m_words_m_data;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t m_dirtyQualities_m_storage_m_words_m_data;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t m_shapeManager_m_mutableShapeInfos_m_data;
    uint64_t unk618;
    uint64_t m_shapeManager_m_freeMutableShapeInfos_m_data;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t m_shapeTagCodec_m_pntr;
    uint64_t m_nullShapeTagCodec;
    uint64_t m_eventDispatcher_m_pntr;
    uint64_t m_internalPhysicsCommandDispatcher_m_pntr;
    uint64_t unk658;
    uint64_t m_postCollideTask;
    uint64_t m_postSolveTask;
    uint64_t unk670;
    uint64_t m_simulationContext;
    uint64_t m_actionManager;
    uint64_t unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    // Q14: the caster looked up from its handle (a copy of the handle is passed to the lookup)
    NiPointer<Actor> GetCasterActor() const;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t HitEffectController_pEffect;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    uint32_t unk3C;
    uint64_t spSourceNode_m_pObject;
    uint64_t pSpell;
    uint64_t pEffect;
    uint64_t pTarget;
    uint64_t pSource;
    uint64_t pHitEffects;
    uint64_t pDisplacementSpell;
    uint64_t unk078;
    uint32_t fMagnitude;
    uint32_t uiFlags;
    uint64_t unk088;
    uint64_t unk090;
};

extern __declspec(thread) uint32_t etMemContextS;

// Q14: a Havok position converted to game units, each component stored through its address
inline void HavokToNiPoint(const hkVector4f& arPosition, NiPoint3& arPoint)
{
    arPoint.x = arPosition.getComponent(0).getReal() * fHk2BSScaleSC_TelekinesisEffect;
    arPoint.y = arPosition.getComponent(1).getReal() * fHk2BSScaleSC_TelekinesisEffect;
    arPoint.z = arPosition.getComponent(2).getReal() * fHk2BSScaleSC_TelekinesisEffect;
}

// Q14: the thread's memory context switched for the scope of the function
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

class TelekinesisEffect : public ActiveEffect
{
public:
    enum State
    {
        STATE_NONE
    };
protected:
    bool CreateSpring();
public:
    float fMoveVelocity;
    float fThrowVelocity;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    State eState;
    bool bThrow;
    bool bFirstUpdate;
};

inline NiPointer<Actor> ActiveEffect::GetCasterActor() const
{
    NiPointer<Actor> spCaster;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCasterCopy;
    hCasterCopy = hCaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCasterCopy, spCaster);
    return spCaster;
}

// src: PC_PDB_2019 0x140c89ba0
bool TelekinesisEffect::CreateSpring()
{
    MemoryContextScope context(0x5c);
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTargetRef, spref);
    if ((GetCasterActor() && MagicUtilities::IsValidTelekinesisRef(spref)))
    {
        NiAVObject* p3D = spref->Get3D();
        bhkNPCollisionObject* pCollisionObject = p3D ? bhkUtilFunctions::FindFirstCollisionObject(p3D) : 0;
        hknpBSWorld* pWorld = pCollisionObject ? bhkNPCollisionObject_GetWorld(pCollisionObject) : 0;

        hknpAllHitsCollector collector;
        hknpCollisionResult* pInit = collector.m_hits.begin();
        for (int iHitInit = 9; iHitInit >= 0; --iHitInit, ++pInit)
        {
            pInit->m_hitResultLo = 0;
            pInit->m_position.setZero();
            pInit->m_normal.setZero();
            pInit->m_fraction = 3.40282e+38f;
            pInit->m_hitResultHi = 0;
            pInit->m_queryBodyInfo.m_bodyId.m_serialAndIndex = 0x7fffffff;
            pInit->m_queryBodyInfo.m_shapeKey = 0xffffffff;
            pInit->m_queryBodyInfo.m_shapeMaterialId = 0xffff;
            pInit->m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
            pInit->m_queryBodyInfo.m_shapeUserData = 0;
            pInit->m_hitBodyInfo.m_bodyId.m_serialAndIndex = 0x7fffffff;
            pInit->m_hitBodyInfo.m_shapeKey = 0xffffffff;
            pInit->m_hitBodyInfo.m_shapeMaterialId = 0xffff;
            pInit->m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
            pInit->m_hitBodyInfo.m_shapeUserData = 0;
        }
        collector.reset();
        if (((unsigned char)(uiFlags >> 12) & 1) && pWorld)
        {
            __declspec(align(16)) hkUint8 shapeBuffer[256];
            hknpSphereShape* pSphere = new (shapeBuffer) hknpSphereShape(g_vectorfConstants_2_m128_f32_0, real_3e800000);
            pSphere->setMemorySizeAndFlags(0);
            hknpClosestPointsQuery query(*pSphere, 0.0f);
            query.m_filterData.m_collisionFilterInfo = 0x6002d;
            query.m_filter = pWorld->getCollisionFilter();
            hkTransformf queryTransf;
            if (pCollisionObject->GetTransform(queryTransf))
                pWorld->getClosestPoints(query, queryTransf, &collector);
        }

        pPlayer->DestroyMouseSprings();
        if (pPlayer->CreateMouseSpring(spref, PlayerCharacter::GRABBING_TELEKINESIS, 0.0f, 0, NiPoint3::ZERO))
        {
            NiPoint3A location;
            spref->AddChange(4);
            spref->pExtraList->NotifyGuardsAboutActivation(spref, pPlayer, true);
            NiPoint3 origin;
            NiPoint3A dir;
            pPlayer->GetEyeVector(origin, dir, true);

            BSTArray<hknpBSMouseSpringAction*, BSTArrayHeapAllocator>& rSprings = pPlayer->MouseSprings;
            hknpBSMouseSpringAction** ppBegin = !rSprings.size ? 0 : static_cast<hknpBSMouseSpringAction**>(rSprings.data);
            hknpBSMouseSpringAction** ppEnd;
            if (!rSprings.size)
                ppEnd = 0;
            else
                ppEnd = static_cast<hknpBSMouseSpringAction**>(rSprings.data) + rSprings.size;
            if (ppBegin != ppEnd)
            {
                hknpBSMouseSpringAction* pSpring = *ppBegin;
                const hkVector4f& position = *hknpBSMouseSpringAction_getWorldPosition(pSpring);
                HavokToNiPoint(position, location);
            }
            float fDistance = dir * (location - origin);
            pPlayer->fGrabDistance = fDistance;
            dir *= fDistance;

            if (((unsigned char)(uiFlags >> 12) & 1) && pWorld)
            {
                int iGrabbed = 1;
                int i = 0;
                if (collector.getNumHits() > 0)
                {
                    hkLong iOff = 0;
                    do
                    {
                        if (iGrabbed >= 4)
                            break;
                        const hknpCollisionResult* pHit = reinterpret_cast<const hknpCollisionResult*>(reinterpret_cast<const hkUint8*>(collector.getHits()) + iOff);
                        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld, pHit->m_hitBodyInfo.m_bodyId);
                        if (pRef != spref && MagicUtilities::IsValidTelekinesisRef(pRef)
                            && pPlayer->CreateMouseSpring(pRef, PlayerCharacter::GRABBING_TELEKINESIS, fDistance, 0, NiPoint3::ZERO))
                        {
                            pRef->AddChange(4);
                            pRef->pExtraList->NotifyGuardsAboutActivation(pRef, pPlayer, true);
                            ++iGrabbed;
                        }
                        ++i;
                        iOff += sizeof(hknpCollisionResult);
                    } while (i < collector.getNumHits());
                }
            }
            bResult = true;
        }
    }
    return bResult;
}
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
