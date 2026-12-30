#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_PlayerCharacter
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "types/NiNode.h"

// src: PC_PDB_2019 0x140eaea50 (function name, parameters and locals)

class TESObjectCELL;
class bhkCharacterController;
class hknpBSWorld;


// stand-in for the reference: its virtual slots by offset, the parent cell at its offset
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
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
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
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
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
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
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void* unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool abNotEssential) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual void unknown630();
    virtual bool unknown638();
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
    virtual bool unknown690();
    virtual void unknown698();
    virtual void unknown6A0();
    virtual void unknown6A8();
    virtual void unknown6B0();
    virtual void unknown6B8();
    virtual void unknown6C0();
    virtual void unknown6C8();
    virtual void unknown6D0();
    virtual void unknown6D8();
    virtual void unknown6E0();
    virtual void unknown6E8();
    virtual void unknown6F0();
    virtual void unknown6F8();
    virtual void unknown700();
    virtual void unknown708();
    virtual void unknown710();
    virtual void unknown718();
    virtual void unknown720();
    virtual void unknown728();
    virtual void unknown730();
    virtual void unknown738(NiPoint3& arOrigin, NiPoint3& arDirection, bool abTelekinesis);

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

// stand-in for the projectile: its flags word at its offset
class Projectile : public TESObjectREFR
{
public:
    uint64_t unk0x110;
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
    uint64_t spCollisionObject_m_pObject;
    uint64_t spDroppedRefr_m_pObject;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t spLight_m_pObject;
    uint64_t spActorCause_m_pObject;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t pExplosion;
    uint64_t pSpell;
    uint64_t unk1d0;
    uint64_t pAVEffect;
    uint64_t spProjectileDBFiles_m_pObject;
    uint64_t hMuzzleFlashDBHandle_pEntry;
    uint64_t spMuzzleFlashArt_m_pObject;
    uint64_t pParticles;
    uint64_t unk200;
    uint64_t spTargetLimbObj_m_pObject;
    uint64_t pClonePoolKey;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t WeaponSource_pObject;
    uint64_t WeaponSource_spInstanceData_pPtr;
    uint64_t pAmmoSource;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t uiProjectileFlags;  // 260

    // Q14: one flag bit of the projectile flags, by bit number
    bool QFlag(unsigned int auiBit) const { return ((uiProjectileFlags >> auiBit) & 1) != 0; }
};

// stand-in for the collision filter word
class CFilter
{
public:
    CFilter() {}
    CFilter(unsigned int auiFilter) : uiFilter(auiFilter) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned int GetLayer() const { return uiFilter & 0x7f; }

    unsigned int uiFilter;
};

class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;
    CFilter GetCollisionFilter() const;
    void ForceUpdateCachedMovementType();

    uint64_t unk0x110;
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
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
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
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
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
};

struct hknpBodyId
{
    hknpBodyId() {}
    unsigned int m_serialAndIndex;
};

struct hknpCollisionFlags
{
    hknpCollisionFlags(unsigned int auiFlags) : m_storage(auiFlags) {}
    unsigned int m_storage;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
};

class hknpBody
{
public:
    hkTransform m_transform;  // 00
    unsigned int m_flags;  // 40
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;  // 48
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_DELAYED = 0,
        REBUILD_NOW = 1
    };
    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode rebuildCachesMode);
};

class hknpBSWorld : public hknpWorld
{
};

class hknpAction : public hkReferencedObject
{
public:
    uint64_t m_userData;
    uint64_t unk18;
};

class hknpActionManager
{
public:
    hkResult addAction(hknpAction* action);
};

class hknpBSMouseSpringAction : public hknpAction
{
public:
    struct Cinfo
    {
        Cinfo() : m_flags(0x8000000) {}

        hkTransform m_grabTransform;  // 00
        hkTransform m_bodyTransform;  // 40
        hkVector4 m_aabbCenter;  // 80
        hknpBodyId m_bodyId;  // 90
        float m_maxForce;  // 94
        float m_elasticity;  // 98
        float m_damping;  // 9c
        float m_objectDamping;  // a0
        unsigned int m_flags;  // a4
    };

    hknpBSMouseSpringAction(const Cinfo& arCinfo);

    uint64_t unk0x20;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
};

class bhkNPCollisionObject : public NiRefObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    __declspec(noalias) __declspec(restrict) const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
    float GetMass() const;
    float GetMassFromSystemData() const;
    CFilter GetCollisionFilterInfo() const;
    bool GetCenterOfMassInWorld(hkVector4& arCenterOfMass) const;
    bool IsCompoundBody() const;

    NiAVObject* pSceneObject;  // 10
};

class bhkCharacterController
{
public:
    float GetRadius() const;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

class bhkPickData
{
public:
    bhkPickData(CFilter aFilter, const NiPoint3& arFrom, const NiPoint3& arDirection, float afLength);
    ~bhkPickData();
    float GetHitFraction(const hknpRayCastQueryResult& arResult) const;

    uint64_t npCastQuery_m_filter_m_storage;
    uint64_t unk08;
    uint64_t npCastQuery_m_filterData_m_userData_m_storage;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpRayCastQueryResult kResult;  // 60
    uint64_t spCastWorld_m_pntr;
    uint64_t CustomCollideLayers;
    uint64_t pnpCollector;
    uint64_t unkd8;
};

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpBSWorld* spWorldNP;  // 60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    unsigned int iFlags;  // 18
};

class TESCamera
{
public:
    bool GetCameraRoot(NiPointer<NiNode>& arspRoot);
};

class PlayerCamera : public TESCamera
{
};

namespace bhkUtilFunctions
{
    NiAVObject* FindRootCollisionObject(NiAVObject* apFuzzyObject, NiAVObject* apRoot);
    void CalculateTotalCenterOfMass(NiAVObject* apRoot, hkVector4& arCenterOfMass, float& arfMassTotal);
}

namespace TESHavokUtilities
{
    float GetSceneGraphMass(NiAVObject* apObject);
}

namespace TESObjectREFR_Events
{
    void SendGrabReleaseEvent(const NiPointer<TESObjectREFR>& arspObject, bool abGrabbed);
}

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspObject);
};

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    template <class TItem>
    uint32_t Add(TItem aItem);
};

struct PickRefStateChangedEvent
{
    PickRefStateChangedEvent(bool abFirst, bool abSecond) : bFirst(abFirst), bSecond(abSecond) {}

    bool bFirst;
    bool bSecond;
};

class BSTGlobalEventStandIn
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

class PickRefEventSourceStandIn
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// Q14: stand-in for the heaviest-body lambda the scene graph walk takes (its two captures by reference, the body
// slot and the heaviest mass), passed by reference to the out-of-line walk
struct HeaviestBodyFunctor
{
    HeaviestBodyFunctor(bhkNPCollisionObject** appbody, float* apfheaviestMass) : ppbody(appbody), pfheaviestMass(apfheaviestMass) {}

    bhkNPCollisionObject** ppbody;
    float* pfheaviestMass;
};
void BSVisit_TraverseScenegraphNPCollision_lambda_505fc073(NiAVObject* apObject, const HeaviestBodyFunctor& arFunctor);
PickRefEventSourceStandIn* BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(void* apBuffer, void* apSourceList);
void BSTEventSource_PickRefStateChangedEvent_Notify(void* apSource, const PickRefStateChangedEvent& arEvent);
hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* apCollisionObject);
hknpActionManager* hknpBSWorld_getActionManager(hknpBSWorld* apWorld);
void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

enum PLAYER_ACTION
{
    PLAYER_ACTION_GRAB = 4
};

class PlayerCharacter : public Actor
{
public:
    enum GrabbingType
    {
        GRAB_NONE = 0,
        GRAB_TELEKINESIS = 1,
        GRAB_ZKEY = 2
    };

    bool CreateMouseSpring(TESObjectREFR* apObject, GrabbingType aeGrabType, float afHoldDistance, NiAVObject* apFuzzyAVObject, const NiPoint3& arPickContactPoint);
    void DestroyMouseSprings();
    void AddPlayerAction(PLAYER_ACTION aeAction, TESObjectREFR* apObject);

    uint64_t unk0x490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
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
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t pSinksA_pBuffer;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk5f8;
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
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6e8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6f8;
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
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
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
    uint64_t unk8a8;
    uint64_t pCachedWorldspace;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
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
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9d0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unka30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    BSTArray<hkRefPtr<hknpBSMouseSpringAction>, BSTArrayHeapAllocator> GrabSpringA;  // b38
    NiPoint3 GrabUserRotation;  // b50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;  // b5c
    float fGrabObjectWeight;  // b60
    float fGrabDistance;  // b64
    uint64_t unk0xb68;
    uint64_t sp1stPersonBipedAnim_pPtr;
    uint64_t sp1stPerson3D_m_pObject;
    uint64_t p1stPersonTorso;
    uint64_t p1stPersonEye;
    uint64_t unkb90;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t pPlayerMarkerPath;
    uint64_t unkbd0;
    uint64_t pDefaultClass;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint64_t unkc18;
    uint64_t pLastKnownGoodLocation;
    uint64_t sp1stPersonLight_m_pObject;
    uint64_t sp3rdPersonLight_m_pObject;
    uint64_t spPipboyLight_m_pObject;
    uint64_t spNiPipboyLight_m_pObject;
    uint64_t unkc48;
    uint64_t unkc50;
    uint64_t unkc58;
    uint64_t unkc60;
    uint64_t unkc68;
    uint64_t spTargeted3D_m_pObject;
    uint64_t pCombatGroup;
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t LastOneHandItemArray_pBuffer;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t pCurrentLocation;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    GrabbingType eGrabType;  // ce8
    unsigned int hAssumedIdentity_iBits;
};

struct GlobalFlags
{
    uint64_t unk0x0;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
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
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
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
    uint32_t uiFlags;  // 360

    // Q14: one flag bit, by bit number
    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern __declspec(thread) uint32_t etMemContextS;
extern bool bAllowHavokGrabTheLiving_uValue_str;
extern GlobalFlags* pSaveLoadGame;
extern const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle<21, 5>::hNull
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PickRefEventSourceStandIn* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern BSTGlobalEventStandIn* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent[];
extern const float fHk2BSScaleSC_PlayerCharacter;  // fHk2BSScaleSC
// Q14: the engine-to-Havok scale as a unit-local float with a dynamic initialiser: in the game it is zero on disk
// (uninitialised data) and the same address is used by the sibling 0x140eae070 of this unit; as an extern the
// compiler keeps its load behind the store of the grab distance (6 rows in the contact-point branch)
static float fBS2HkScaleSC_PlayerCharacter = 1.0f / fHk2BSScaleSC_PlayerCharacter;  // fBS2HkScaleSC
extern const __m128 vHk2BSScaleSC_PlayerCharacter;  // vHk2BSScaleSC
extern const __m128 vBS2HkScaleSC_PlayerCharacter;  // vBS2HkScaleSC
extern float fMagicTelekinesisComplexSpringElasticity_uValue_str;  // fMagicTelekinesisComplexSpringElasticity
extern float fMagicTelekinesisComplexSpringDamping_uValue_str;  // the complex spring damping setting value
extern float fMagicTelekinesisComplexObjectDamping_uValue_str;  // the complex object damping setting value
extern float fMagicTelekinesisObjectDamping_uValue_str;  // the object damping setting value
extern float fMagicTelekinesisComplexMaxForce_uValue_str;  // fMagicTelekinesisComplexMaxForce
extern float fMagicTelekinesisSpringElasticity_uValue_str;  // fMagicTelekinesisSpringElasticity
extern float fMagicTelekinesisSpringDamping_uValue_str;  // fMagicTelekinesisSpringDamping
extern float fMagicTelekinesisMaxForce_uValue_str;  // fMagicTelekinesisMaxForce
extern float fZKeySpringElasticity_uValue_str;  // fZKeySpringElasticity
extern float fZKeySpringDamping_uValue_str;  // fZKeySpringDamping
extern float fZKeyMaxForce_uValue_str;  // fZKeyMaxForce
extern float fZKeyObjectDamping_uValue_str;  // fZKeyObjectDamping

// Q14: a 16-byte aligned point for the up vector temporary; it stands in for the 16-byte alignment the shared
// NiPoint3A header does not declare (the game stores the product to a 16-byte aligned stack slot and reloads it with
// an aligned 16-byte move before masking)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; }
};

// Q14: the rotation times a point into the aligned stand-in type: the body of the shared inline NiMatrix3 product
// (kept copy 0x14000a490) with the aligned result type, so the product is built in place in the aligned slot
inline AlignedPoint3A MulAligned(const NiMatrix3& m, const NiPoint3& pt)
{
    AlignedPoint3A kResult;
    kResult.x = m.m_pEntry[0].v.x * pt.x + m.m_pEntry[1].v.x * pt.y + m.m_pEntry[2].v.x * pt.z;
    kResult.y = m.m_pEntry[0].v.y * pt.x + m.m_pEntry[1].v.y * pt.y + m.m_pEntry[2].v.y * pt.z;
    kResult.z = m.m_pEntry[0].v.z * pt.x + m.m_pEntry[1].v.z * pt.y + m.m_pEntry[2].v.z * pt.z;
    return kResult;
}

// Q14: the thread's memory context, set for a scope
struct ScopedMemoryContext
{
    ScopedMemoryContext(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

// Q14: the world write-lock scope, written out as the engine's inline locker
class WorldWriteLocker
{
public:
    WorldWriteLocker(hknpBSWorld* apWorld)
    {
        pWorld = apWorld;
        iMode = 1;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                hknpBSWorld_markForWrite(pWorld);
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~WorldWriteLocker()
    {
        if (pWorld)
        {
            if (iMode == 0)
                hknpBSWorld_unmarkForRead(pWorld);
            else
                hknpBSWorld_unmarkForWrite(pWorld);
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// Q14: our helper, the point conversion to Havok units (each component times the Havok scale, w zero)
inline void NI2HK(const NiPoint3& arNiP, hkVector4& arhkV)
{
    arhkV.m_quad.m128_f32[0] = arNiP.x * fBS2HkScaleSC_PlayerCharacter;
    arhkV.m_quad.m128_f32[1] = arNiP.y * fBS2HkScaleSC_PlayerCharacter;
    arhkV.m_quad.m128_f32[2] = arNiP.z * fBS2HkScaleSC_PlayerCharacter;
    arhkV.m_quad.m128_f32[3] = 0.0f;
}

// Q14: our helper, the vector conversion to game units, component by component
inline void HK2NI(const hkVector4& arhkV, NiPoint3& arNiP)
{
    arNiP.x = arhkV.getComponent(0).getReal() * fHk2BSScaleSC_PlayerCharacter;
    arNiP.y = arhkV.getComponent(1).getReal() * fHk2BSScaleSC_PlayerCharacter;
    arNiP.z = arhkV.getComponent(2).getReal() * fHk2BSScaleSC_PlayerCharacter;
}

// Q14: the engine's inline NiTransform::Invert (kept copy 0x14000ae10, inline in the game), written with its SSE steps;
// a stand-in body of ours, not a verified second body
inline void NiTransform::Invert(NiTransform& arDest) const
{
    using namespace DirectX;
    __m128 r0 = _mm_load_ps(m_Rotate.m_pEntry[0].m_pt);
    __m128 r1 = _mm_load_ps(m_Rotate.m_pEntry[1].m_pt);
    __m128 r2 = _mm_load_ps(m_Rotate.m_pEntry[2].m_pt);
    __m128 r3 = g_XMIdentityR3;
    __m128 kT0 = _mm_shuffle_ps(r0, r1, 0x44);
    __m128 kT2 = _mm_shuffle_ps(r0, r1, 0xEE);
    __m128 kT1 = _mm_shuffle_ps(r2, r3, 0x44);
    __m128 kTS = _mm_load_ps(&m_Translate.x);
    __m128 kT3 = _mm_shuffle_ps(r2, r3, 0xEE);
    r0 = _mm_shuffle_ps(kT0, kT1, 0x88);
    r1 = _mm_shuffle_ps(kT0, kT1, 0xDD);
    r2 = _mm_shuffle_ps(kT2, kT3, 0x88);
    __m128 kInvScale = XMVectorReciprocal(XMVectorSplatW(kTS));
    __m128 kNeg = XMVectorNegate(kTS);
    arDest.m_fScale = 1.0f;
    __m128 kT = _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatX(kNeg), r0), _mm_mul_ps(XMVectorSplatY(kNeg), r1)), _mm_mul_ps(XMVectorSplatZ(kNeg), r2));
    kT = _mm_mul_ps(kT, kInvScale);
    kT = _mm_shuffle_ps(kT, kT, 0x27); kT = _mm_move_ss(kT, kInvScale); kT = _mm_shuffle_ps(kT, kT, 0x27);
    _mm_store_ps(arDest.m_Rotate.m_pEntry[0].m_pt, r0); _mm_store_ps(arDest.m_Rotate.m_pEntry[1].m_pt, r1); _mm_store_ps(arDest.m_Rotate.m_pEntry[2].m_pt, r2); _mm_store_ps(&arDest.m_Translate.x, kT);
}

// Q14: our helper, a Havok transform as a scene graph transform (the rotation masked, the translation in game units, scale one)
inline void HK2NI(const hkTransform& arhkT, NiTransform& arNiT)
{
    const hkRotation& r = arhkT.getRotation();
    _mm_store_ps(arNiT.m_Rotate.m_pEntry[0].m_pt, DirectX::XMVectorAndInt(_mm_load_ps(&r.getColumn<0>().m_quad.m128_f32[0]), DirectX::g_XMMask3));
    _mm_store_ps(arNiT.m_Rotate.m_pEntry[1].m_pt, DirectX::XMVectorAndInt(_mm_load_ps(&r.getColumn<1>().m_quad.m128_f32[0]), DirectX::g_XMMask3));
    _mm_store_ps(arNiT.m_Rotate.m_pEntry[2].m_pt, DirectX::XMVectorAndInt(_mm_load_ps(&r.getColumn<2>().m_quad.m128_f32[0]), DirectX::g_XMMask3));
    _mm_store_ps(&arNiT.m_Translate.x, DirectX::XMVectorOrInt(DirectX::XMVectorAndInt(_mm_load_ps(&arNiT.m_Translate.x), DirectX::g_XMMaskW), _mm_mul_ps(arhkT.getTranslation().m_quad, vHk2BSScaleSC_PlayerCharacter)));
    arNiT.m_fScale = 1.0f;
}

// Q14: our helper, a scene graph transform as a Havok transform (the rotation masked, the translation in Havok units, w one)
inline void NI2HK(const NiTransform& arNiT, hkTransform& arhkT)
{
    arhkT.getRotation().getColumn(0).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(&arNiT.m_Rotate.m_pEntry[0].m_pt[0]), DirectX::g_XMMask3);
    arhkT.getRotation().getColumn(1).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(&arNiT.m_Rotate.m_pEntry[1].m_pt[0]), DirectX::g_XMMask3);
    arhkT.getRotation().getColumn(2).m_quad = DirectX::XMVectorAndInt(_mm_load_ps(&arNiT.m_Rotate.m_pEntry[2].m_pt[0]), DirectX::g_XMMask3);
    arhkT.getTranslation().m_quad = DirectX::XMVectorOrInt(_mm_mul_ps(_mm_load_ps(&arNiT.m_Translate.x), vBS2HkScaleSC_PlayerCharacter), DirectX::g_XMIdentityR3);
}

// Q14: our helper, the grabbed-object handle: the null handle for an object without a handle reference count
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
inline RefHandle MakeRefHandle(TESObjectREFR* apObject)
{
    if ((apObject->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}
// Q14: the global event source of the pick-reference state event, created on first use
inline PickRefEventSourceStandIn* GetPickRefEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent = BSTGlobalEvent_EventSource_PickRefStateChangedEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unk10);
    return BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
}

// src: PC_PDB_2019 0x140eaea50
bool PlayerCharacter::CreateMouseSpring(TESObjectREFR* apObject, GrabbingType aeGrabType, float afHoldDistance, NiAVObject* apFuzzyAVObject, const NiPoint3& arPickContactPoint)
{
    ScopedMemoryContext kMemoryContext(0x34);
    bool bresult = false;
    if (apObject && apObject->pParentCell)
    {
        Actor* pactor = apObject->cFormType == 0x41 ? static_cast<Actor*>(apObject) : 0;
        if (pactor)
        {
            if (!bAllowHavokGrabTheLiving_uValue_str && !apObject->IsDead(true))
                return false;
        }
        else if (apObject->unknown5B0() && apObject->unknown638() && apObject->unknown690() && !static_cast<Projectile*>(apObject)->QFlag(9))
        {
            return false;
        }

        NiAVObject* proot = bhkUtilFunctions::FindRootCollisionObject(apFuzzyAVObject, apObject->Get3D());
        bhkNPCollisionObject* pbody = 0;
        float fheaviestMass = 1.175494351e-38f;
        BSVisit_TraverseScenegraphNPCollision_lambda_505fc073(proot, HeaviestBodyFunctor(&pbody, &fheaviestMass));
        if (pbody)
        {
            BSXFlags* pflags = BSXFlags::Find(proot);
            // Q14: the ragdoll flag read into a local
            unsigned int uiragdollFlag = pflags ? (pflags->iFlags & 8) : 0;
            const bool bragdoll = uiragdollFlag || pactor;
            if (GrabSpringA.size == 0)
            {
                hGrabbedObject = MakeRefHandle(apObject);
                {
                    NiPointer<TESObjectREFR> spgrabbed;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGrabbedObject, spgrabbed);
                    TESObjectREFR_Events::SendGrabReleaseEvent(spgrabbed, true);
                }
                fGrabDistance = afHoldDistance;
                eGrabType = aeGrabType;
            }

            float fmassTotal = 0.0f;
            hkVector4 hkvCenterOfMass;
            if (bragdoll && pactor)
            {
                bhkUtilFunctions::CalculateTotalCenterOfMass(proot, hkvCenterOfMass, fmassTotal);
            }
            else
            {
                pbody->GetCenterOfMassInWorld(hkvCenterOfMass);
                fmassTotal = TESHavokUtilities::GetSceneGraphMass(proot);
            }

            NiPoint3 point;
            NiPoint3 dir;
            unknown738(point, dir, eGrabType == GRAB_TELEKINESIS);
            hknpBSMouseSpringAction::Cinfo springCinfo;
            bool bpicked = false;
            bhkWorld* pworld = apObject->pParentCell->GetHavokWorld();
            hknpBSWorld* pworldNP = pworld->spWorldNP;
            bhkNPCollisionObject* pcollisionObject = 0;
            if (eGrabType == GRAB_TELEKINESIS && !pSaveLoadGame->QFlag(1))
            {
                if (!apFuzzyAVObject)
                {
                    bhkPickData pd(CFilter((GetCollisionFilter().GetSystemGroup() << 16) | 0x28), point, dir, fGrabDistance);
                    if (pworld->PickObject(pd))
                    {
                        hknpBodyId hitBodyId;
                        hitBodyId.m_serialAndIndex = pd.kResult.m_hitBodyInfo.m_bodyId;
                        bhkNPCollisionObject* phit = bhkNPCollisionObject::Getbhk(pworldNP, hitBodyId);
                        NiPointer<TESObjectREFR> sphitRef = TESObjectREFR::FindReferenceFor3D(phit ? phit->pSceneObject : 0);
                        if (pbody && sphitRef == apObject)
                        {
                            if (!bragdoll)
                                phit->GetCenterOfMassInWorld(hkvCenterOfMass);
                            pcollisionObject = phit;
                            bpicked = true;
                            springCinfo.m_bodyId = pcollisionObject->GetBodyId();
                            fGrabDistance = pd.GetHitFraction(pd.kResult) * fGrabDistance;
                            {
                                NiPoint3 kScaled(dir.x * fGrabDistance, dir.y * fGrabDistance, dir.z * fGrabDistance);
                                NI2HK(point + kScaled, springCinfo.m_bodyTransform.getTranslation());
                            }
                        }
                    }
                }
                else
                {
                    NiPoint3 kPt = arPickContactPoint;
                    fGrabDistance = (kPt - point).Length();
                    NI2HK(kPt, springCinfo.m_bodyTransform.getTranslation());
                    pcollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(apFuzzyAVObject);
                    if (pcollisionObject)
                    {
                        springCinfo.m_bodyId = pcollisionObject->GetBodyId();
                        bpicked = true;
                    }
                }
            }

            if (!bpicked)
            {
                hkVector4& pivot = springCinfo.m_bodyTransform.getTranslation();
                pivot = hkvCenterOfMass;
                if (bragdoll)
                {
                    // Q14: aligned stand-in type (see AlignedPoint3A)
                    AlignedPoint3A up = MulAligned(proot->m_kWorld.m_Rotate, NiPoint3::UNIT_Z);
                    hkVector4 hkup;
                    hkup.m_quad = DirectX::XMVectorAndInt(_mm_load_ps(&up.x), DirectX::g_XMMask3);
                    pivot.add(hkup);
                }
                if (!pSaveLoadGame->QFlag(1))
                {
                    NiPoint3 kpivot;
                    HK2NI(pivot, kpivot);
                    fGrabDistance = (kpivot - point).Length();
                }
                pcollisionObject = pbody;
                springCinfo.m_bodyId = pcollisionObject->GetBodyId();
            }

            if (eGrabType == GRAB_TELEKINESIS)
                AddPlayerAction(PLAYER_ACTION_GRAB, apObject);
            if (!bhkNPCollisionObject_GetWorld(pcollisionObject) || (pcollisionObject->GetBody()->m_flags & 5))
            {
                DestroyMouseSprings();
                return false;
            }

            bhkCharacterController* pcontroller = GetCharController();
            if (pcontroller)
            {
                float fminDistance = pcontroller->GetRadius() * fHk2BSScaleSC_PlayerCharacter + 5.0f;
                if (fminDistance > fGrabDistance)
                    fGrabDistance = fminDistance;
            }

            // Q14: the four spring settings of each grab-key branch stored in the game's store order
            if (eGrabType == GRAB_ZKEY)
            {
                if (bragdoll)
                {
                    springCinfo.m_damping = fMagicTelekinesisComplexSpringDamping_uValue_str;
                    springCinfo.m_elasticity = fMagicTelekinesisComplexSpringElasticity_uValue_str;
                    springCinfo.m_objectDamping = fMagicTelekinesisComplexObjectDamping_uValue_str;
                    springCinfo.m_maxForce = fMagicTelekinesisComplexMaxForce_uValue_str;
                }
                else
                {
                    springCinfo.m_damping = fMagicTelekinesisSpringDamping_uValue_str;
                    springCinfo.m_elasticity = fMagicTelekinesisSpringElasticity_uValue_str;
                    springCinfo.m_objectDamping = fMagicTelekinesisObjectDamping_uValue_str;
                    springCinfo.m_maxForce = fMagicTelekinesisMaxForce_uValue_str;
                }
            }
            else
            {
                float fforceScale = 1.0f;
                float felasticityScale = 1.0f;
                if (pactor)
                {
                    float fmass = !pcollisionObject->IsCompoundBody() ? pcollisionObject->GetMass() : pcollisionObject->GetMassFromSystemData();
                    if (fmass > 0.0f && fmassTotal > 0.0f)
                    {
                        fforceScale = fmassTotal / fmass * (6.0f / fmassTotal);
                        felasticityScale = fforceScale;
                    }
                }
                else if (pcollisionObject->GetCollisionFilterInfo().GetLayer() == 0xe)
                {
                    felasticityScale = 0.1f;
                    fforceScale = 0.5f;
                }
                springCinfo.m_elasticity = felasticityScale * fZKeySpringElasticity_uValue_str;
                springCinfo.m_damping = fZKeySpringDamping_uValue_str;
                springCinfo.m_maxForce = fforceScale * fZKeyMaxForce_uValue_str;
                springCinfo.m_objectDamping = fZKeyObjectDamping_uValue_str;
            }

            hkAabb aabb;
            pcollisionObject->GetBody()->m_shape->calcAabb(hkTransform::getIdentity(), aabb);
            aabb.getCenter(springCinfo.m_aabbCenter);
            springCinfo.m_bodyTransform.getRotation() = pcollisionObject->GetBody()->m_transform.getRotation();
            {
                NiPointer<NiNode> spcameraRoot;
                if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraRoot(spcameraRoot))
                {
                    const NiTransform& camWorld = spcameraRoot->m_kWorld;
                    {
                        NiTransform cameraTransfInv;
                        camWorld.Invert(cameraTransfInv);
                        // Q14: the object transform declared in its own block after the inverse is taken
                        {
                            NiTransform objTransf;
                            objTransf.m_fScale = 1.0f;
                            const hknpBody* __restrict pColBody = pcollisionObject->GetBody();
                            HK2NI(pColBody->m_transform, objTransf);
                            NiTransform grabOffsetNI = cameraTransfInv * objTransf;
                            NI2HK(grabOffsetNI, springCinfo.m_grabTransform);
                        }
                    }
                }
                else
                {
                    springCinfo.m_grabTransform.setIdentity();
                }
            }

            hknpBSMouseSpringAction* paction = new hknpBSMouseSpringAction(springCinfo);
            {
                WorldWriteLocker kLocker(pworldNP);
                hknpBSWorld_getActionManager(pworldNP)->addAction(paction);
                pworldNP->enableBodyFlags(springCinfo.m_bodyId, 0x8000000, hknpWorld::REBUILD_NOW);
            }
            fGrabObjectWeight = fmassTotal;
            GrabUserRotation = NiPoint3::ZERO;
            GrabSpringA.Add(paction);
            paction->removeReference();
            bresult = true;
            ForceUpdateCachedMovementType();
        }
    }

    BSTEventSource_PickRefStateChangedEvent_Notify(&GetPickRefEventSource()->unk10, PickRefStateChangedEvent(true, true));
    return bresult;
}
