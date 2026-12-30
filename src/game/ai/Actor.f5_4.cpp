// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <float.h>
#include <DirectXMath.h>
#include "BSPointerHandle.h"
#include "stddef.h"
#include "types/LOADED_REF_DATA.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"

// @f4 0x140dc85a0  game/ai/Actor.cpp:16715
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NavMeshMovement_Move {
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_Actor
#define HKMASKALIGN_SPECIAL_MEMBERS

enum MOVE_RESULTS
{
    MOVE_RESULT_MOVED = 0,
    MOVE_RESULT_NOT_MOVED = 1,
    MOVE_RESULT_MOVED_DEFERRED = 2
};

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0
};

class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HKNP_CHARACTER_ON_GROUND = 0,
        HKNP_CHARACTER_JUMPING = 1,
        HKNP_CHARACTER_IN_AIR = 2,
        HKNP_CHARACTER_CLIMBING = 3,
        HKNP_CHARACTER_FLYING = 4,
        HKNP_CHARACTER_SWIMMING = 5
    };
};

class hknpCharacterContext
{
public:
    hknpCharacterState::hknpCharacterStateType getState() const;

    uint64_t unk000;
    uint32_t m_memSizeAndRefCount;
    uint64_t unk010;
    uint64_t m_stateManager;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
};

class NiCamera;
class BSFadeNode;
class TESObjectCELL;
class TES;
class Actor;
class hknpBSWorld;
class bhkCharacterController;

template<int V0, int V1> class BSUntypedPointerHandle;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void NiAVObjectSlot001();
    virtual void NiAVObjectSlot002();
    virtual void NiAVObjectSlot003();
    virtual void NiAVObjectSlot004();
    virtual void NiAVObjectSlot005();
    virtual BSFadeNode* IsFadeNode();

    // Q14: one flag bit by number
    bool GetFlagBit(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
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
    NiPoint3 kWorldTranslate;   // 0xa0
    uint32_t m_kWorld_m_fScale;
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
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t uiFlags;   // 0x108
};

class NiCamera : public NiAVObject
{
};

class BSFadeNode : public NiAVObject
{
public:
    bool ShouldUpdate(NiCamera* apCamera, float afDistanceRatio);
};


class TESRace
{
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pSpellData;
    uint64_t unk058;
    uint64_t pFormSkin;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t pKeywordsA;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unk0a8;
    uint64_t pProperties;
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
    uint64_t Data_fHeight;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    unsigned int uiDataFlags;   // 0x1a0

    // Q14: one data flag bit by number
    bool GetFlagBit(unsigned int uiBit) const { return (uiDataFlags & (1 << uiBit)) != 0; }
};

class TESObjectCELL
{
public:
    bool GetWaterHeight(const NiPoint3& arPos, float& arWaterHeight, BSPointerHandle<class TESObjectREFR, BSUntypedPointerHandle<21, 5> >* apWaterRef);
};

class TES
{
public:
    float GetWaterHeight(const NiPoint3& arPos);
};

extern TES* tes;

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void TESObjectREFRSlot001();
    virtual void TESObjectREFRSlot002();
    virtual void TESObjectREFRSlot003();
    virtual void TESObjectREFRSlot004();
    virtual void TESObjectREFRSlot005();
    virtual void TESObjectREFRSlot006();
    virtual void TESObjectREFRSlot007();
    virtual void TESObjectREFRSlot008();
    virtual void TESObjectREFRSlot009();
    virtual void TESObjectREFRSlot010();
    virtual void TESObjectREFRSlot011();
    virtual void TESObjectREFRSlot012();
    virtual void TESObjectREFRSlot013();
    virtual void TESObjectREFRSlot014();
    virtual void TESObjectREFRSlot015();
    virtual void TESObjectREFRSlot016();
    virtual void TESObjectREFRSlot017();
    virtual void TESObjectREFRSlot018();
    virtual void TESObjectREFRSlot019();
    virtual void TESObjectREFRSlot020();
    virtual void TESObjectREFRSlot021();
    virtual void TESObjectREFRSlot022();
    virtual void TESObjectREFRSlot023();
    virtual void TESObjectREFRSlot024();
    virtual void TESObjectREFRSlot025();
    virtual void TESObjectREFRSlot026();
    virtual void TESObjectREFRSlot027();
    virtual void TESObjectREFRSlot028();
    virtual void TESObjectREFRSlot029();
    virtual void TESObjectREFRSlot030();
    virtual void TESObjectREFRSlot031();
    virtual void TESObjectREFRSlot032();
    virtual void TESObjectREFRSlot033();
    virtual void TESObjectREFRSlot034();
    virtual void TESObjectREFRSlot035();
    virtual void TESObjectREFRSlot036();
    virtual void TESObjectREFRSlot037();
    virtual void TESObjectREFRSlot038();
    virtual void TESObjectREFRSlot039();
    virtual void TESObjectREFRSlot040();
    virtual void TESObjectREFRSlot041();
    virtual void TESObjectREFRSlot042();
    virtual void TESObjectREFRSlot043();
    virtual void TESObjectREFRSlot044();
    virtual void TESObjectREFRSlot045();
    virtual void TESObjectREFRSlot046();
    virtual void TESObjectREFRSlot047();
    virtual void TESObjectREFRSlot048();
    virtual void TESObjectREFRSlot049();
    virtual void TESObjectREFRSlot050();
    virtual void TESObjectREFRSlot051();
    virtual void TESObjectREFRSlot052();
    virtual void TESObjectREFRSlot053();
    virtual void TESObjectREFRSlot054();
    virtual void TESObjectREFRSlot055();
    virtual void TESObjectREFRSlot056();
    virtual void TESObjectREFRSlot057();
    virtual void TESObjectREFRSlot058();
    virtual void TESObjectREFRSlot059();
    virtual void TESObjectREFRSlot060();
    virtual void TESObjectREFRSlot061();
    virtual void TESObjectREFRSlot062();
    virtual void TESObjectREFRSlot063();
    virtual void TESObjectREFRSlot064();
    virtual void TESObjectREFRSlot065();
    virtual void TESObjectREFRSlot066();
    virtual void TESObjectREFRSlot067();
    virtual void TESObjectREFRSlot068();
    virtual void TESObjectREFRSlot069();
    virtual void TESObjectREFRSlot070();
    virtual void TESObjectREFRSlot071();
    virtual void TESObjectREFRSlot072();
    virtual void TESObjectREFRSlot073();
    virtual void TESObjectREFRSlot074();
    virtual void TESObjectREFRSlot075();
    virtual void TESObjectREFRSlot076();
    virtual void TESObjectREFRSlot077();
    virtual void TESObjectREFRSlot078();
    virtual void TESObjectREFRSlot079();
    virtual void TESObjectREFRSlot080();
    virtual void TESObjectREFRSlot081();
    virtual void TESObjectREFRSlot082();
    virtual void TESObjectREFRSlot083();
    virtual void TESObjectREFRSlot084();
    virtual void TESObjectREFRSlot085();
    virtual void TESObjectREFRSlot086();
    virtual void TESObjectREFRSlot087();
    virtual void TESObjectREFRSlot088();
    virtual void TESObjectREFRSlot089();
    virtual void TESObjectREFRSlot090();
    virtual void TESObjectREFRSlot091();
    virtual void TESObjectREFRSlot092();
    virtual void TESObjectREFRSlot093();
    virtual void TESObjectREFRSlot094();
    virtual void TESObjectREFRSlot095();
    virtual void TESObjectREFRSlot096();
    virtual void TESObjectREFRSlot097();
    virtual void TESObjectREFRSlot098();
    virtual void TESObjectREFRSlot099();
    virtual void TESObjectREFRSlot100();
    virtual void TESObjectREFRSlot101();
    virtual void TESObjectREFRSlot102();
    virtual void TESObjectREFRSlot103();
    virtual void TESObjectREFRSlot104();
    virtual void TESObjectREFRSlot105();
    virtual void TESObjectREFRSlot106();
    virtual void TESObjectREFRSlot107();
    virtual void TESObjectREFRSlot108();
    virtual void TESObjectREFRSlot109();
    virtual void TESObjectREFRSlot110();
    virtual void TESObjectREFRSlot111();
    virtual void TESObjectREFRSlot112();
    virtual void TESObjectREFRSlot113();
    virtual void TESObjectREFRSlot114();
    virtual void TESObjectREFRSlot115();
    virtual void TESObjectREFRSlot116();
    virtual void TESObjectREFRSlot117();
    virtual void TESObjectREFRSlot118();
    virtual void TESObjectREFRSlot119();
    virtual void TESObjectREFRSlot120();
    virtual void TESObjectREFRSlot121();
    virtual void TESObjectREFRSlot122();
    virtual void TESObjectREFRSlot123();
    virtual void TESObjectREFRSlot124();
    virtual void TESObjectREFRSlot125();
    virtual void TESObjectREFRSlot126();
    virtual void TESObjectREFRSlot127();
    virtual void TESObjectREFRSlot128();
    virtual void TESObjectREFRSlot129();
    virtual void TESObjectREFRSlot130();
    virtual void TESObjectREFRSlot131();
    virtual void TESObjectREFRSlot132();
    virtual void TESObjectREFRSlot133();
    virtual void TESObjectREFRSlot134();
    virtual void TESObjectREFRSlot135();
    virtual void TESObjectREFRSlot136();
    virtual void TESObjectREFRSlot137();
    virtual void TESObjectREFRSlot138();
    virtual void TESObjectREFRSlot139();
    virtual NiAVObject* Get3D() const;
    virtual void TESObjectREFRSlot141();
    virtual void TESObjectREFRSlot142();
    virtual void TESObjectREFRSlot143();
    virtual void TESObjectREFRSlot144();
    virtual void TESObjectREFRSlot145();
    virtual void TESObjectREFRSlot146();
    virtual void TESObjectREFRSlot147();
    virtual void TESObjectREFRSlot148();
    virtual void TESObjectREFRSlot149();
    virtual void TESObjectREFRSlot150();
    virtual void TESObjectREFRSlot151();
    virtual void TESObjectREFRSlot152();
    virtual void TESObjectREFRSlot153();
    virtual void TESObjectREFRSlot154();
    virtual void TESObjectREFRSlot155();
    virtual void TESObjectREFRSlot156();
    virtual void TESObjectREFRSlot157();
    virtual void TESObjectREFRSlot158();
    virtual void TESObjectREFRSlot159();
    virtual void TESObjectREFRSlot160();
    virtual void TESObjectREFRSlot161();
    virtual void TESObjectREFRSlot162();
    virtual void TESObjectREFRSlot163();
    virtual void TESObjectREFRSlot164();
    virtual void TESObjectREFRSlot165();
    virtual void TESObjectREFRSlot166();
    virtual void TESObjectREFRSlot167();
    virtual void TESObjectREFRSlot168();
    virtual void TESObjectREFRSlot169();
    virtual void TESObjectREFRSlot170();
    virtual void TESObjectREFRSlot171();
    virtual void TESObjectREFRSlot172();
    virtual void TESObjectREFRSlot173();
    virtual void TESObjectREFRSlot174();
    virtual void TESObjectREFRSlot175();
    virtual void TESObjectREFRSlot176();
    virtual void TESObjectREFRSlot177();
    virtual void TESObjectREFRSlot178();
    virtual void TESObjectREFRSlot179();
    virtual void TESObjectREFRSlot180();
    virtual void TESObjectREFRSlot181();
    virtual void TESObjectREFRSlot182();
    virtual void TESObjectREFRSlot183();
    virtual void TESObjectREFRSlot184();
    virtual void TESObjectREFRSlot185();
    virtual void TESObjectREFRSlot186();
    virtual void TESObjectREFRSlot187();
    virtual void TESObjectREFRSlot188();
    virtual void TESObjectREFRSlot189();
    virtual void TESObjectREFRSlot190();
    virtual void TESObjectREFRSlot191();
    virtual void TESObjectREFRSlot192();
    virtual void TESObjectREFRSlot193();
    virtual void TESObjectREFRSlot194();
    virtual void TESObjectREFRSlot195();
    virtual void TESObjectREFRSlot196();
    virtual void TESObjectREFRSlot197();
    virtual void TESObjectREFRSlot198();
    virtual float GetHeading() const;

    float GetRelevantWaterHeight() const;

    // Clang reserves the whole first 16-byte slot for the vfptr.
    uint64_t SourceFiles_pArray;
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
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

struct MovementInterfaceName;

class IMovementQueryState
{
public:
    virtual ~IMovementQueryState();
    virtual void IMovementQueryStateSlot001();
    virtual void IMovementQueryStateSlot002();
    virtual void IMovementQueryStateSlot003();
    virtual void IMovementQueryStateSlot004();
    virtual void IMovementQueryStateSlot005();
    virtual void IMovementQueryStateSlot006();
    virtual void IMovementQueryStateSlot007();
    virtual void IMovementQueryStateSlot008();
    virtual void IMovementQueryStateSlot009();
    virtual void IMovementQueryStateSlot010();
    virtual void IMovementQueryStateSlot011();
    virtual void IMovementQueryStateSlot012();
    virtual void IMovementQueryStateSlot013();
    virtual void IMovementQueryStateSlot014();
    virtual uint8_t GetCurrentLocation(float afTime, NiPoint3& arLocation) const;
};

class MovementControllerNPC
{
public:
    virtual ~MovementControllerNPC();
    virtual void MovementControllerNPCSlot001();
    virtual void MovementControllerNPCSlot002();
    virtual IMovementQueryState* QueryMovementInterface(const MovementInterfaceName& arName);
};

template<> class BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>
{
public:
    MovementControllerNPC* operator->() const { return pPtr; }
    MovementControllerNPC* pPtr;
};

class AIProcess
{
public:
    bhkCharacterController* GetCharController();
};

class Actor : public TESObjectREFR
{
public:
    unsigned char GetTraversalFlags() const;
    bool IsOnMovingObject(bool abCheckParent) const;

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
    AIProcess* pCurrentProcess;   // 0x300
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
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
    int64_t unk398;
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
    TESRace* pRace;   // 0x418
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

class CFilter
{
public:
    unsigned int uiFilter;

    // Q14: one filter bit by number
    bool GetFlagBit(unsigned int uiBit) const { return (uiFilter >> uiBit) & 1; }
};

class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arController);
};

class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void bhkNPCollisionObjectSlot001();
    virtual void bhkNPCollisionObjectSlot002();
    virtual void bhkNPCollisionObjectSlot003();
    virtual void bhkNPCollisionObjectSlot004();
    virtual void bhkNPCollisionObjectSlot005();
    virtual void bhkNPCollisionObjectSlot006();
    virtual void bhkNPCollisionObjectSlot007();
    virtual void bhkNPCollisionObjectSlot008();
    virtual void bhkNPCollisionObjectSlot009();
    virtual void bhkNPCollisionObjectSlot010();
    virtual void bhkNPCollisionObjectSlot011();
    virtual void bhkNPCollisionObjectSlot012();
    virtual void bhkNPCollisionObjectSlot013();
    virtual void bhkNPCollisionObjectSlot014();
    virtual void bhkNPCollisionObjectSlot015();
    virtual void bhkNPCollisionObjectSlot016();
    virtual void bhkNPCollisionObjectSlot017();
    virtual void bhkNPCollisionObjectSlot018();
    virtual void bhkNPCollisionObjectSlot019();
    virtual void bhkNPCollisionObjectSlot020();
    virtual void bhkNPCollisionObjectSlot021();
    virtual void bhkNPCollisionObjectSlot022();
    virtual void bhkNPCollisionObjectSlot023();
    virtual void bhkNPCollisionObjectSlot024();
    virtual void bhkNPCollisionObjectSlot025();
    virtual void bhkNPCollisionObjectSlot026();
    virtual void bhkNPCollisionObjectSlot027();
    virtual void bhkNPCollisionObjectSlot028();
    virtual void bhkNPCollisionObjectSlot029();
    virtual void bhkNPCollisionObjectSlot030();
    virtual void bhkNPCollisionObjectSlot031();
    virtual void bhkNPCollisionObjectSlot032();
    virtual void bhkNPCollisionObjectSlot033();
    virtual void bhkNPCollisionObjectSlot034();
    virtual void bhkNPCollisionObjectSlot035();
    virtual void bhkNPCollisionObjectSlot036();
    virtual void bhkNPCollisionObjectSlot037();
    virtual void bhkNPCollisionObjectSlot038();
    virtual void bhkNPCollisionObjectSlot039();
    virtual void bhkNPCollisionObjectSlot040();
    virtual void bhkNPCollisionObjectSlot041();
    virtual void bhkNPCollisionObjectSlot042();
    virtual void bhkNPCollisionObjectSlot043();
    virtual void bhkNPCollisionObjectSlot044();
    virtual void bhkNPCollisionObjectSlot045();
    virtual void bhkNPCollisionObjectSlot046();
    virtual void bhkNPCollisionObjectSlot047();
    virtual void SetCollisionFilterInfo(CFilter aFilter);
    virtual void bhkNPCollisionObjectSlot049();
    virtual void bhkNPCollisionObjectSlot050();
    virtual void bhkNPCollisionObjectSlot051();
    virtual void bhkNPCollisionObjectSlot052();
    virtual void bhkNPCollisionObjectSlot053();
    virtual void bhkNPCollisionObjectSlot054();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
    virtual void bhkNPCollisionObjectSlot056();
    virtual void bhkNPCollisionObjectSlot057();
    virtual void bhkNPCollisionObjectSlot058();
    virtual void bhkNPCollisionObjectSlot059();
    virtual void bhkNPCollisionObjectSlot060();
    virtual void bhkNPCollisionObjectSlot061();
    virtual void bhkNPCollisionObjectSlot062();
    virtual void bhkNPCollisionObjectSlot063();
    virtual bhkWorld* GetbhkWorld() const;

    CFilter GetCollisionFilterInfo() const;
};

// Q14: a point scaled into the first three lanes of a Havok vector, the fourth lane zero
inline void SetScaledVector(hkVector4f& arVector, const NiPoint3& arPoint, float afScale)
{
    arVector(0) = arPoint.x * afScale;
    arVector(1) = arPoint.y * afScale;
    arVector(2) = arPoint.z * afScale;
    arVector(3) = 0.0f;
}

// Q14: the same, the lanes written in the order the velocity update writes them
inline void SetScaledVelocity(hkVector4f& arVector, const NiPoint3& arPoint, float afScale)
{
    arVector(3) = 0.0f;
    arVector(0) = arPoint.x * afScale;
    arVector(2) = arPoint.z * afScale;
    arVector(1) = arPoint.y * afScale;
}

class bhkCharacterController : public bhkNPCollisionObject
{
public:
    void SetPosition(const hkVector4f& arPosition, bool abForceWarp, bool abUpdateRB);
    void SetPosition(const NiPoint3& arPosition);
    void SetTrueState(hknpCharacterState::hknpCharacterStateType aeState);
    bool IsRBController() const;
    void ApplyRotation(const hkQuaternionf& arRotation, bool abForce);

    // Q14: one flag bit by number
    bool GetFlagBit(unsigned int uiBit) const { return ((uiFlags >> uiBit) & 1) != 0; }

    uint64_t unk008;
    uint64_t m_pkSceneObject;
    uint64_t unk018;
    uint64_t spSystem_m_pObject;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t pSinksA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pPendingUnregistersA_pBuffer;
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
    hkVector4f kVelocityHK;   // 0x160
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
    hkVector4f kSupportNormal;   // 0x1e0
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t CollisionBound_m_kName_pData;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t BumperCollisionBound_m_kName_pData;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    NiPoint3 kVelocity;   // 0x250
    uint32_t RemainderDeltaWS_x;
    uint64_t unk260;
    uint64_t pOrientationCtrl;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    hknpCharacterContext context;   // 0x2a0
    unsigned int uiFlags;   // 0x300
    int iWantState;   // 0x304
    uint64_t unk308;
    uint32_t fRotModTime;
    float fMaxSlope;   // 0x314
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint32_t fGravity;
    float fRoll;   // 0x334
    float fPitch;   // 0x338
};

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    NiPoint3 GetNormal(unsigned short ausTriangle) const;
    bool ComputeTriangleZForLocation(unsigned short ausTriangle, const NiPoint3& arLocation, float& arZ) const;

    // Q14: the intrusive reference release
    void DecRefCount()
    {
        if (_InterlockedDecrement(&lRefCount) == 0)
            delete this;
    }

    long lRefCount;   // 0x8
};

template<> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSNavmesh* pNavmesh = pPtr;
        if (pNavmesh && _InterlockedDecrement(&pNavmesh->lRefCount) == 0)
            delete pNavmesh;
    }
    BSNavmesh* operator->() const { return pPtr; }
    operator BSNavmesh*() const { return pPtr; }
    BSNavmesh* pPtr;
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char aucTraversalFlags, float afMinZ, float afMaxZ);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, unsigned short, const NiPoint3&);

    unsigned char ucTraversalFlags;
    float fMinZ;
    float fMaxZ;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool HasNavMeshData() const;
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arNavmesh, unsigned short& arTriangle) const;

    NiPoint3 Location;   // 0x0
    uint32_t unk00c;
    const BSNavmeshInfo* pNavMesh;   // 0x10
    const void* pNavMeshes;   // 0x18
    BSPathingCell* spCell;   // 0x20
    unsigned short usTriangle;   // 0x28
    unsigned char uiFlags;   // 0x2a
    unsigned char uiClientData;   // 0x2b
    uint32_t unk02c;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;   // the Pathing singleton instance
extern const MovementInterfaceName IMovementQueryPathFollowing_TypeString;
extern const hkVector4f bhkCharacterController_UpVecSC;
extern const bool NavMeshMovement_bUseNavMeshForMovement_uValue_str;
extern const float NavMeshMovement_fVisibleNavmeshMoveDist_uValue_str;
extern const float NavMeshMovement_fNotVisibleNavmeshMoveDist_uValue_str;
extern const float bhkCharacterController_fCalculatePitchTimeOut;
extern const float bhkCharacterController_fMaxSlopeDefaultS;
extern const float DEG_TO_RAD_Actor;   // DEG_TO_RAD
extern const float fBS2HkScaleSC_Actor;   // fBS2HkScaleSC
extern unsigned int S46_Actor;
extern float fvisibleNavMeshMoveDistSqr;
extern float fnotVisibleNavMeshMoveDistSqr;
extern unsigned int bhkWorld_uiNumPhysicsStepsS;
extern float bhkWorld_fStepTimeS;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

NiCamera* Main_WorldRootCamera();   // the world camera
// Q14: the restrict qualifiers are the callee's own, from its decorated name in the debug info (PEIAVNiPoint3)
void AdjustPosition(NiPoint3* __restrict apPos, float afHeading, NiPoint3* __restrict apDelta, float afPitch);   // AdjustPosition
void UnsubscribeControllerFromWorld(bhkCharacterController& arCon);   // UnsubscribeControllerFromWorld
hknpBSWorld* bhkNPCollisionObject_GetWorld(bhkNPCollisionObject* apCollisionObject);   // bhkNPCollisionObject::AccessWorld
void* hknpBSWorld_markForWrite(void*);
void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);

// Q14: the world write-lock scope, the engine's inline locker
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

// Q14: a point copied into the first three lanes of a 16-byte aligned vector (the shared NiPoint3A declares no
// alignment, so its temporaries would be read unaligned)
inline DirectX::XMVECTOR ToVector(const NiPoint3& arPoint)
{
    DirectX::XMVECTOR kVector;
    kVector.m128_f32[0] = arPoint.x;
    kVector.m128_f32[1] = arPoint.y;
    kVector.m128_f32[2] = arPoint.z;
    return kVector;
}

// Q14: the squared length of the first three lanes of a vector
inline float SqrLength3(DirectX::FXMVECTOR aVector)
{
    return aVector.m128_f32[0] * aVector.m128_f32[0] + aVector.m128_f32[1] * aVector.m128_f32[1] + aVector.m128_f32[2] * aVector.m128_f32[2];
}

// Q14: the first three lanes of a vector as a point
inline NiPoint3 ToPoint(DirectX::FXMVECTOR aVector)
{
    NiPoint3 kPoint;
    kPoint.x = aVector.m128_f32[0];
    kPoint.y = aVector.m128_f32[1];
    kPoint.z = aVector.m128_f32[2];
    return kPoint;
}

// Q14: one bit of a flag word by number
inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

// Q14: a value limited to a range
inline float NiClamp(float afValue, float afLow, float afHigh)
{
    if (afValue > afHigh)
        afValue = afHigh;
    else if (afValue < afLow)
        afValue = afLow;
    return afValue;
}

namespace NavMeshMovement
{
    MOVE_RESULTS Move(Actor& arActor, const NiPoint3& arPos, const NiPoint3& arDeltaMove, SIT_SLEEP_STATE aeSitState);
}

// src: PC_PDB_2019 0x140dc85a0
MOVE_RESULTS NavMeshMovement::Move(Actor& arActor, const NiPoint3& arPos, const NiPoint3& arDeltaMove, SIT_SLEEP_STATE aeSitState)
{
    static_assert(offsetof(TESObjectREFR, pParentCell) == 0xb8, "cell");
    static_assert(offsetof(TESObjectREFR, data) == 0xc0, "reference data");
    static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "AI process");
    static_assert(offsetof(Actor, spMovementController) == 0x318, "movement");
    static_assert(offsetof(bhkCharacterController, uiFlags) == 0x300, "flags");
    MOVE_RESULTS eResult = MOVE_RESULT_NOT_MOVED;
    bhkCharacterController* pController = arActor.pCurrentProcess ? arActor.pCurrentProcess->GetCharController() : 0;
    NiAVObject* p3D = arActor.Get3D();
    BSFadeNode* pFadeNode = (p3D && p3D->GetFlagBit(14)) ? p3D->IsFadeNode() : 0;

    // Q14: cached squared distance thresholds and their init guard (local static symbols not in shared map)
    if (!(S46_Actor & 1))
    {
        S46_Actor |= 1;
        fvisibleNavMeshMoveDistSqr = NavMeshMovement_fVisibleNavmeshMoveDist_uValue_str * NavMeshMovement_fVisibleNavmeshMoveDist_uValue_str;
    }
    if (!(S46_Actor & 2))
    {
        S46_Actor |= 2;
        fnotVisibleNavMeshMoveDistSqr = NavMeshMovement_fNotVisibleNavmeshMoveDist_uValue_str * NavMeshMovement_fNotVisibleNavmeshMoveDist_uValue_str;
    }

    float fDistSqr = SqrLength3(DirectX::XMVectorSubtract(arActor.data.Location, ToVector(Main_WorldRootCamera()->kWorldTranslate)));
    bool bVisible = (!pFadeNode || pFadeNode->ShouldUpdate(Main_WorldRootCamera(), 0.8f)) && pController && !pController->GetFlagBit(18);

    bhkWorld* pWorld = pController ? pController->GetbhkWorld() : 0;
    bool bKeepOnNavmesh = pController && pController->GetFlagBit(17);

    if (NavMeshMovement_bUseNavMeshForMovement_uValue_str && pController && pWorld)
    {
        if (pController->context.getState() == hknpCharacterState::HKNP_CHARACTER_ON_GROUND && !arActor.IsOnMovingObject(false))
        {
            if (bKeepOnNavmesh || (bVisible && fDistSqr > fvisibleNavMeshMoveDistSqr) || (!bVisible && fDistSqr > fnotVisibleNavMeshMoveDistSqr))
            {
                NiPoint3 tmpLoc = arPos;
                NiPoint3 tmpMove = arDeltaMove;
                AdjustPosition(&tmpLoc, arActor.GetHeading(), &tmpMove, 0.0f);

                float fheightNavMesh = -FLT_MAX;
                BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
                unsigned short ustriangle = 0xffff;
                LOADED_REF_DATA* pLoadedData = arActor.pLoadedData;
                BSPathingLocation pathingLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(&arActor);
                FindTriangleForLocationTraversableFilter triFilter(arActor.GetTraversalFlags(), 0.0f, 64.0f);
                if (pathingLoc.ResolveNavMeshInfo(triFilter) && pathingLoc.HasNavMeshData())
                {
                    pathingLoc.GetNavMeshAndTriangle(spmesh, ustriangle);
                    if (spmesh)
                        spmesh->ComputeTriangleZForLocation(ustriangle, tmpLoc, fheightNavMesh);
                }
                else if (bKeepOnNavmesh)
                {
                    IMovementQueryState* pState = arActor.spMovementController->QueryMovementInterface(IMovementQueryPathFollowing_TypeString);
                    NiPoint3A pathLocation;
                    if (pState && pState->GetCurrentLocation(0.0f, pathLocation))
                        fheightNavMesh = pathLocation.z;
                }

                if (fheightNavMesh > -FLT_MAX)
                {
                    if (pController->context.getState() == hknpCharacterState::HKNP_CHARACTER_SWIMMING)
                    {
                        if (pLoadedData->fRelevantWaterHeight == -FLT_MAX)
                        {
                            if (arActor.pParentCell)
                                arActor.pParentCell->GetWaterHeight(arActor.data.Location, pLoadedData->fRelevantWaterHeight, 0);
                            else
                                pLoadedData->fRelevantWaterHeight = tes->GetWaterHeight(arActor.data.Location);
                        }
                        float fWaterHeight = arActor.GetRelevantWaterHeight();
                        if (fWaterHeight == -FLT_MAX)
                        {
                            if (arActor.pRace->GetFlagBit(7)) pController->iWantState = 2; else pController->iWantState = 0;
                            tmpLoc.z = fheightNavMesh;
                        }
                        else if (tmpLoc.z > fWaterHeight)
                        {
                            tmpLoc.z = fWaterHeight;
                        }
                        else if (tmpLoc.z < fheightNavMesh && fheightNavMesh < fWaterHeight)
                        {
                            tmpLoc.z = fheightNavMesh;
                        }
                    }
                    else if (aeSitState == SIT_SLEEP_STATE_NORMAL)
                    {
                        tmpLoc.z = fheightNavMesh;
                    }

                    // Q14: declared at outer scope for local normal load ordering
                    hkVector4f rotDir;
                    WorldWriteLocker kLocker(bhkNPCollisionObject_GetWorld(pController));
                    eResult = MOVE_RESULT_MOVED_DEFERRED;
                    if ((pController->uiFlags & 0x46000001) && ustriangle != 0xffff && !bKeepOnNavmesh)
                    {
                        NiPoint3 navmeshNorm = spmesh->GetNormal(ustriangle);
                        hkVector4f navmeshNormHK;
                        navmeshNormHK(0) = navmeshNorm.x;
                        navmeshNormHK(1) = navmeshNorm.y;
                        navmeshNormHK(2) = navmeshNorm.z;
                        navmeshNormHK(3) = 0.0f;
                        pController->kSupportNormal = navmeshNormHK;
                        pController->fMaxSlope = bhkCharacterController_fCalculatePitchTimeOut;
                        hkTransformf transf;
                        pController->GetTransformImpl(transf);
                        float fMaxAngle = DEG_TO_RAD_Actor * bhkCharacterController_fMaxSlopeDefaultS;
                        rotDir.setRotatedInverseDir(transf.getRotation(), navmeshNormHK);
                        unsigned int uiFlags = pController->uiFlags;
                        if (IsBitSet(uiFlags, 26))
                        {
                            float fAngle = NiClamp(rotDir.getComponent(0).getReal() * -1.0f, -fMaxAngle, fMaxAngle);
                            pController->fPitch = pController->fPitch + (fAngle - pController->fPitch) * 0.3f;
                        }
                        if (IsBitSet(uiFlags, 25))
                        {
                            float fAngle = NiClamp(rotDir.getComponent(1).getReal(), -fMaxAngle, fMaxAngle);
                            pController->fRoll = pController->fRoll + (fAngle - pController->fRoll) * 0.3f;
                        }
                        hkQuaternionf hkrot;
                        hkrot.setAxisAngle(bhkCharacterController_UpVecSC, -arActor.data.Angle.z);
                        pController->ApplyRotation(hkrot, true);
                    }

                    DirectX::XMVECTOR kMoveDelta = ToVector(tmpLoc - arPos);
                    NiPoint3 kVelocity = bhkWorld_uiNumPhysicsStepsS ? ToPoint(DirectX::XMVectorMultiply(DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate((float)bhkWorld_uiNumPhysicsStepsS * bhkWorld_fStepTimeS)), kMoveDelta)) : NiPoint3::ZERO;

                    if (pController->IsRBController())
                    {
                        hkVector4f hkloc;
                        SetScaledVector(hkloc, tmpLoc, fBS2HkScaleSC_Actor);
                        pController->SetPosition(hkloc, true, false);
                    }
                    else
                    {
                        pController->SetPosition(tmpLoc);
                        eResult = MOVE_RESULT_MOVED;
                    }
                    if (pController->context.getState() == hknpCharacterState::HKNP_CHARACTER_IN_AIR)
                        pController->SetTrueState(hknpCharacterState::HKNP_CHARACTER_ON_GROUND);

                    SetScaledVelocity(pController->kVelocityHK, kVelocity, fBS2HkScaleSC_Actor);
                    pController->kVelocity = kVelocity;

                    CFilter colFilter = pController->GetCollisionFilterInfo();
                    bool bSkip = (colFilter.uiFilter & 0x7f) == 30 ? colFilter.GetFlagBit(15) : false;
                    if (!bSkip)
                    {
                        if ((colFilter.uiFilter & 0x7f) == 30)
                            colFilter.uiFilter |= 0x8000;
                        pController->SetCollisionFilterInfo(colFilter);
                    }

                    if (eResult == MOVE_RESULT_MOVED_DEFERRED)
                    {
                        pController->uiFlags |= 0x400000;
                        UnsubscribeControllerFromWorld(*pController);
                        pWorld->RegisterCharacterForNextUpdate(*pController);
                    }
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_NavMeshMovement_Move
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
