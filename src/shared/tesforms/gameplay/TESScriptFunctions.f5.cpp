// Functions of shared/tesforms/gameplay/TESScriptFunctions in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <math.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSHandleRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <string.h>
#include "BSUntypedPointerHandle_21_5.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiAVObject.h"
#include <new.h>
#include "shared/BSPathingLockData.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "BSPointerHandle.h"
#include "types/BGSAction.h"
#include "types/BSNavmeshInfo.h"
#include "Actor.h"
#include "types/BSPathingCell.h"
#include "types/INSTANCE_FILTER.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ExtraDataList.h"
#include "types/TBO_InstanceData.h"

// @f4 0x1404f1270  shared/tesforms/gameplay/TESScriptFunctions.cpp:1948
namespace ns_Script_DamageActorValueFunction {
extern __declspec(thread) bool Script_m_bSystemOutput;

class Actor;
class ActorValueInfo;
class BGSBodyPart;
class BGSBodyPartData;
class HitData;

namespace BSStringPool {
    class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

enum STAGGER_MAGNITUDE {
    STAGGER_NONE = 0,
    STAGGER_SMALL = 1,
    STAGGER_MEDIUM = 2,
    STAGGER_LARGE = 3,
    STAGGER_EXTRA_LARGE = 4
};

class ConsoleLog {
public:
    void PrintLine(const char* apFmt, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern BGSAction* ActionLegsCritical_pForm;

class ActorValueInfo : public TESForm {
public:
    bool IsNonScriptModifiable() const { return (uiAVFlags >> 3) & 1; }
    bool IsAllowPositiveDamage() const { return (uiAVFlags >> 26) & 1; }

    uint64_t unk_020;
    uint64_t strFullName_StringData_pData;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    uint64_t unk_058;
    uint64_t pModifiedCallback__Impl;
    uint64_t cFormEditorID_pString;
    uint64_t unk_070;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t unk_088;
    uint64_t unk_090;
    uint64_t unk_098;
    uint64_t unk_0a0;
    uint64_t unk_0a8;
    uint64_t unk_0b0;
    uint64_t unk_0b8;
    uint64_t unk_0c0;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    uint64_t unk_0d8;
    uint64_t unk_0e0;
    uint64_t unk_0e8;
    uint64_t unk_0f0;
    uint64_t unk_0f8;
    uint64_t unk_100;
    uint64_t pDerivationFunction__Impl;
    uint64_t unk_110;
    uint64_t unk_118;
    uint64_t unk_120;
    uint64_t unk_128;
    uint64_t unk_130;
    uint64_t unk_138;
    uint64_t unk_140;
    uint64_t unk_148;
    uint64_t unk_150;
    uint64_t unk_158;
    uint64_t strAbbreviation_StringData_pData;
    uint32_t iOldActorValue;
    uint32_t uiAVFlags;
    uint32_t eAVType;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModValue(uint32_t aeMod, const ActorValueInfo& arInfo, float afDelta);
};


class BSTEventSinkBase0 {
public:
    virtual ~BSTEventSinkBase0();
};
class BSTEventSinkBase1 {
public:
    virtual ~BSTEventSinkBase1();
};
class BSTEventSinkBase2 {
public:
    virtual ~BSTEventSinkBase2();
};
class IAnimationGraphManagerHolderBase {
public:
    virtual ~IAnimationGraphManagerHolderBase();
};
class IKeywordFormBaseBase {
public:
    virtual ~IKeywordFormBaseBase();
};

class BGSInventoryList;
class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSinkBase0
    , public BSTEventSinkBase1
    , public BSTEventSinkBase2
    , public IAnimationGraphManagerHolderBase
    , public IKeywordFormBaseBase
    , public ActorValueOwner
{
public:
    uint64_t ActorValueEventSource[11];
    TESObjectCELL* pParentCell;
    uint64_t objRefrData[6];
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class BGSBodyPart {
public:
    uint64_t NodeName_pData;
    uint64_t TargetName_pData;
    uint64_t HitReactionVariablePrefix_pData;
    uint64_t RuntimeHitReactionData_ChainStart_pData;
    uint64_t RuntimeHitReactionData_ChainEnd_pData;
    uint64_t RuntimeHitReactionData_VariableX_pData;
    uint64_t RuntimeHitReactionData_VariableY_pData;
    uint64_t RuntimeHitReactionData_VariableZ_pData;
    uint64_t PartName_StringData_pData;
    uint64_t GoreObjectName_pData;
    uint64_t unk_050;
    uint64_t ExplosionSpecialDebris_cModel_pData;
    uint64_t ExplosionSpecialDebris_pTexturesA;
    uint64_t ExplosionSpecialDebris_pMaterialsA;
    uint64_t ExplosionSpecialDebris_pAddonsA;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t Data_pExplosionGenericDebris;
    uint64_t Data_pExplosion;
    uint64_t unk_098;
    uint64_t Data_pDismemberGenericDebris;
    uint64_t Data_pDismemberExplosion;
    uint64_t unk_0b0;
    uint64_t Data_pOnCrippleGenericDebris;
    uint64_t Data_pOnCrippleExplosion;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    uint64_t unk_0d8;
    uint64_t unk_0e0;
    uint64_t Data_pDismemberImpactDataSet;
    uint64_t Data_pExplosionImpactDataSet;
    uint64_t Data_pOnCrippleImpactDataSet;
    ActorValueInfo* pActorValue;
    uint64_t Data_pArtObject;
    uint32_t Data_fExplosionSpecialDebrisScale;
    uint8_t cFlags;
};

class BGSBodyPartData : public TESForm {
public:
    template <class Functor>
    void ForEachBodyPart(Functor aFunctor) {
        for (int i = 0; i < 26; ++i) {
            if (pParts[i]) {
                aFunctor(pParts[i]);
            }
        }
    }

    uint64_t unk_020;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk_048;
    uint64_t unk_050;
    BGSBodyPart* pParts[26];
};

class Actor : public TESObjectREFR {
public:
    virtual void ActorVFunc_4a();
    virtual void ActorVFunc_4b();
    virtual void ActorVFunc_4c();
    virtual void ActorVFunc_4d();
    virtual void ActorVFunc_4e();
    virtual void ActorVFunc_4f();
    virtual void ActorVFunc_50();
    virtual void ActorVFunc_51();
    virtual void ActorVFunc_52();
    virtual void ActorVFunc_53();
    virtual void ActorVFunc_54();
    virtual void ActorVFunc_55();
    virtual void ActorVFunc_56();
    virtual void ActorVFunc_57();
    virtual void ActorVFunc_58();
    virtual void ActorVFunc_59();
    virtual void ActorVFunc_5a();
    virtual void ActorVFunc_5b();
    virtual void ActorVFunc_5c();
    virtual void ActorVFunc_5d();
    virtual void ActorVFunc_5e();
    virtual void ActorVFunc_5f();
    virtual void ActorVFunc_60();
    virtual void ActorVFunc_61();
    virtual void ActorVFunc_62();
    virtual void ActorVFunc_63();
    virtual void ActorVFunc_64();
    virtual void ActorVFunc_65();
    virtual void ActorVFunc_66();
    virtual void ActorVFunc_67();
    virtual void ActorVFunc_68();
    virtual void ActorVFunc_69();
    virtual void ActorVFunc_6a();
    virtual void ActorVFunc_6b();
    virtual void ActorVFunc_6c();
    virtual void ActorVFunc_6d();
    virtual void ActorVFunc_6e();
    virtual void ActorVFunc_6f();
    virtual void ActorVFunc_70();
    virtual void ActorVFunc_71();
    virtual void ActorVFunc_72();
    virtual void ActorVFunc_73();
    virtual void ActorVFunc_74();
    virtual void ActorVFunc_75();
    virtual void ActorVFunc_76();
    virtual void ActorVFunc_77();
    virtual void ActorVFunc_78();
    virtual void ActorVFunc_79();
    virtual void ActorVFunc_7a();
    virtual void ActorVFunc_7b();
    virtual void ActorVFunc_7c();
    virtual void ActorVFunc_7d();
    virtual bool IsInPowerArmor() const;
    virtual void ActorVFunc_7f();
    virtual void ActorVFunc_80();
    virtual void ActorVFunc_81();
    virtual void ActorVFunc_82();
    virtual void ActorVFunc_83();
    virtual void ActorVFunc_84();
    virtual void ActorVFunc_85();
    virtual void ActorVFunc_86();
    virtual void ActorVFunc_87();
    virtual void ActorVFunc_88();
    virtual void ActorVFunc_89();
    virtual void ActorVFunc_8a();
    virtual void ActorVFunc_8b();
    virtual void ActorVFunc_8c();
    virtual void ActorVFunc_8d();
    virtual void ActorVFunc_8e();
    virtual void ActorVFunc_8f();
    virtual void ActorVFunc_90();
    virtual void ActorVFunc_91();
    virtual void ActorVFunc_92();
    virtual void ActorVFunc_93();
    virtual void ActorVFunc_94();
    virtual void ActorVFunc_95();
    virtual void ActorVFunc_96();
    virtual void ActorVFunc_97();
    virtual void ActorVFunc_98();
    virtual void ActorVFunc_99();
    virtual void ActorVFunc_9a();
    virtual void ActorVFunc_9b();
    virtual void ActorVFunc_9c();
    virtual void ActorVFunc_9d();
    virtual void ActorVFunc_9e();
    virtual void ActorVFunc_9f();
    virtual void ActorVFunc_a0();
    virtual void ActorVFunc_a1();
    virtual void ActorVFunc_a2();
    virtual void ActorVFunc_a3();
    virtual void ActorVFunc_a4();
    virtual void ActorVFunc_a5();
    virtual void ActorVFunc_a6();
    virtual void ActorVFunc_a7();
    virtual void ActorVFunc_a8();
    virtual void ActorVFunc_a9();
    virtual void ActorVFunc_aa();
    virtual void ActorVFunc_ab();
    virtual void ActorVFunc_ac();
    virtual void ActorVFunc_ad();
    virtual void ActorVFunc_ae();
    virtual void ActorVFunc_af();
    virtual void ActorVFunc_b0();
    virtual void ActorVFunc_b1();
    virtual void ActorVFunc_b2();
    virtual void ActorVFunc_b3();
    virtual void ActorVFunc_b4();
    virtual void ActorVFunc_b5();
    virtual void ActorVFunc_b6();
    virtual void ActorVFunc_b7();
    virtual void ActorVFunc_b8();
    virtual void ActorVFunc_b9();
    virtual void ActorVFunc_ba();
    virtual void ActorVFunc_bb();
    virtual void ActorVFunc_bc();
    virtual void ActorVFunc_bd();
    virtual void ActorVFunc_be();
    virtual void ActorVFunc_bf();
    virtual void ActorVFunc_c0();
    virtual void ActorVFunc_c1();
    virtual void ActorVFunc_c2();
    virtual void ActorVFunc_c3();
    virtual void ActorVFunc_c4();
    virtual void ActorVFunc_c5();
    virtual void ActorVFunc_c6();
    virtual void ActorVFunc_c7();
    virtual void ActorVFunc_c8();
    virtual void ActorVFunc_c9();
    virtual void ActorVFunc_ca();
    virtual void ActorVFunc_cb();
    virtual void ActorVFunc_cc();
    virtual void ActorVFunc_cd();
    virtual void ActorVFunc_ce();
    virtual void ActorVFunc_cf();
    virtual void ActorVFunc_d0();
    virtual void ActorVFunc_d1();
    virtual void ActorVFunc_d2();
    virtual void ActorVFunc_d3();
    virtual void ActorVFunc_d4();
    virtual void ActorVFunc_d5();
    virtual void ActorVFunc_d6();
    virtual void ActorVFunc_d7();
    virtual void ActorVFunc_d8();
    virtual void ActorVFunc_d9();
    virtual void ActorVFunc_da();
    virtual void ActorVFunc_db();
    virtual void ActorVFunc_dc();
    virtual void ActorVFunc_dd();
    virtual void ActorVFunc_de();
    virtual void ActorVFunc_df();
    virtual void ActorVFunc_e0();
    virtual void ActorVFunc_e1();
    virtual void ActorVFunc_e2();
    virtual void ActorVFunc_e3();
    virtual void ActorVFunc_e4();
    virtual void ActorVFunc_e5();
    virtual void ActorVFunc_e6();
    virtual void ActorVFunc_e7();
    virtual void ActorVFunc_e8();
    virtual void ActorVFunc_e9();
    virtual void ActorVFunc_ea();
    virtual void ActorVFunc_eb();
    virtual void ActorVFunc_ec();
    virtual void ActorVFunc_ed();
    virtual void ActorVFunc_ee();
    virtual void ActorVFunc_ef();
    virtual void ActorVFunc_f0();
    virtual void ActorVFunc_f1();
    virtual void ActorVFunc_f2();
    virtual void ActorVFunc_f3();
    virtual void ActorVFunc_f4();
    virtual void ActorVFunc_f5();
    virtual void ActorVFunc_f6();
    virtual void ActorVFunc_f7();
    virtual void ActorVFunc_f8();
    virtual void ActorVFunc_f9();
    virtual void ActorVFunc_fa();
    virtual void ActorVFunc_fb();
    virtual void ActorVFunc_fc();
    virtual void ActorVFunc_fd();
    virtual void ActorVFunc_fe();
    virtual void ActorVFunc_ff();
    virtual void ActorVFunc_100();
    virtual void ActorVFunc_101();
    virtual void ActorVFunc_102();
    virtual void ActorVFunc_103();
    virtual void ActorVFunc_104();
    virtual void ActorVFunc_105();
    virtual void ActorVFunc_106();
    virtual void ActorVFunc_107();
    virtual void ActorVFunc_108();
    virtual void ActorVFunc_109();
    virtual void ActorVFunc_10a();
    virtual void ActorVFunc_10b();
    virtual void ActorVFunc_10c();
    virtual void ActorVFunc_10d();
    virtual void ActorVFunc_10e();
    virtual void ActorVFunc_10f();
    virtual void DamageHealth(uint32_t auiMode, float afDelta);

    BGSBodyPartData* GetBodyPartData() const;
    bool CanMove() const;
    bool IsKnockedDown() const;
    void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHitData);
    void OnCrippleLimb(BGSBodyPart* apPart);
};


class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    uint64_t pABSORB_CHANCE;
    uint64_t pACTION_POINTS;
    uint64_t pAGGRESSION;
    uint64_t pAGILITY;
    uint64_t pAIM_STABILITY;
    uint64_t pALCHEMY;
    uint64_t pANIMATION_MULT;
    uint64_t pARMOR_PERKS;
    uint64_t pASSISTANCE;
    uint64_t pATTACK_DAMAGE_MULT;
    uint64_t pBLINDNESS;
    uint64_t pBLOCK;
    uint64_t pBLOODY_MESS;
    uint64_t pBOW_SPEED_BONUS;
    uint64_t pBOW_STAGGER_BONUS;
    uint64_t pBRAIN_CONDITION;
    uint64_t pCARRY_WEIGHT;
    uint64_t pCHARISMA;
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;
    uint64_t pCONFIDENCE;
    uint64_t pCRITICAL_CHANCE;
    uint64_t pDAMAGE_RESISTANCE;
    uint64_t pDEAFNESS;
    uint64_t pENCHANTING;
    uint64_t pENDURANCE;
    uint64_t pENDURANCE_CONDITION;
    uint64_t pEXPERIENCE;
    ActorValueInfo* pHealth;
    uint64_t pHEAL_RATE_MULT;
    uint64_t pIDLE_CHATTER_TIME_MIN;
    uint64_t pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIgnoreCrippledLimbs;
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    uint64_t unk_000;
    uint64_t SourceFiles_pArray;
    uint64_t unk_010;
    uint64_t unk_018;
    uint64_t unk_020;
    uint64_t unk_028;
    uint64_t unk_030;
    uint64_t unk_038;
    uint64_t unk_040;
    uint64_t unk_048;
    uint64_t unk_050;
    uint64_t unk_058;
    uint64_t unk_060;
    uint64_t unk_068;
    uint64_t unk_070;
    uint64_t unk_078;
    uint64_t unk_080;
    uint64_t unk_088;
    uint64_t unk_090;
    uint64_t unk_098;
    uint64_t unk_0a0;
    uint64_t unk_0a8;
    uint64_t unk_0b0;
    uint64_t unk_0b8;
    uint64_t unk_0c0;
    uint64_t unk_0c8;
    uint64_t unk_0d0;
    uint64_t unk_0d8;
    uint64_t unk_0e0;
    uint64_t unk_0e8;
    uint64_t unk_0f0;
    uint64_t unk_0f8;
    uint64_t unk_100;
    uint64_t unk_108;
    uint64_t unk_110;
    uint64_t unk_118;
    uint64_t unk_120;
    uint64_t unk_128;
    uint64_t unk_130;
    uint64_t unk_138;
    uint64_t unk_140;
    uint64_t unk_148;
    uint64_t unk_150;
    uint64_t unk_158;
    uint64_t unk_160;
    uint64_t unk_168;
    uint64_t unk_170;
    uint64_t unk_178;
    uint64_t unk_180;
    uint64_t unk_188;
    uint64_t unk_190;
    uint64_t unk_198;
    uint64_t unk_1a0;
    uint64_t unk_1a8;
    uint64_t unk_1b0;
    uint64_t unk_1b8;
    uint64_t unk_1c0;
    uint64_t unk_1c8;
    uint64_t unk_1d0;
    uint64_t unk_1d8;
    uint64_t unk_1e0;
    uint64_t unk_1e8;
    uint64_t unk_1f0;
    uint64_t unk_1f8;
    uint64_t unk_200;
    uint64_t unk_208;
    uint64_t unk_210;
    uint64_t unk_218;
    uint64_t unk_220;
    uint64_t unk_228;
    uint64_t unk_230;
    uint64_t unk_238;
    uint64_t unk_240;
    uint64_t unk_248;
    uint64_t unk_250;
    uint64_t unk_258;
    uint64_t unk_260;
    uint64_t unk_268;
    uint64_t unk_270;
    uint64_t unk_278;
    uint64_t unk_280;
    uint64_t unk_288;
    uint64_t unk_290;
    uint64_t unk_298;
    uint64_t unk_2a0;
    uint64_t unk_2a8;
    uint64_t unk_2b0;
    uint64_t unk_2b8;
    uint64_t unk_2c0;
    uint64_t unk_2c8;
    uint64_t unk_2d0;
    uint64_t unk_2d8;
    uint64_t unk_2e0;
    uint64_t unk_2e8;
    uint64_t unk_2f0;
    uint64_t unk_2f8;
    uint64_t unk_300;
    uint64_t unk_308;
    uint64_t unk_310;
    uint64_t unk_318;
    uint64_t unk_320;
    uint64_t unk_328;
    uint64_t unk_330;
    uint64_t unk_338;
    uint64_t unk_340;
    uint64_t unk_348;
    uint64_t unk_350;
    uint64_t unk_358;
    uint64_t unk_360;
    uint64_t unk_368;
    uint64_t unk_370;
    uint64_t unk_378;
    uint64_t unk_380;
    uint64_t unk_388;
    uint64_t unk_390;
    uint64_t unk_398;
    uint64_t unk_3a0;
    uint64_t unk_3a8;
    uint64_t unk_3b0;
    uint64_t unk_3b8;
    uint64_t unk_3c0;
    uint64_t unk_3c8;
    uint64_t unk_3d0;
    uint64_t unk_3d8;
    uint64_t unk_3e0;
    uint64_t unk_3e8;
    uint64_t unk_3f0;
    uint64_t unk_3f8;
    uint64_t unk_400;
    uint64_t unk_408;
    uint64_t unk_410;
    uint64_t unk_418;
    uint64_t unk_420;
    uint64_t unk_428;
    uint64_t unk_430;
    uint64_t unk_438;
    uint64_t unk_440;
    uint64_t unk_448;
    uint64_t unk_450;
    uint64_t unk_458;
    uint64_t unk_460;
    uint64_t unk_468;
    uint64_t unk_470;
    uint64_t unk_478;
    uint64_t unk_480;
    uint64_t unk_488;
    uint64_t unk_490;
    uint64_t unk_498;
    uint64_t unk_4a0;
    uint64_t unk_4a8;
    uint64_t unk_4b0;
    uint64_t unk_4b8;
    uint64_t unk_4c0;
    uint64_t unk_4c8;
    uint64_t unk_4d0;
    BGSAction* pStaggerAction;
};

class ActionInput {
public:
    enum ACTIONPRIORITY {
        PRIORITY_0 = 0,
        PRIORITY_1 = 1,
        PRIORITY_2 = 2
    };

    struct Data {
        Data() : usDataLow(0), usDataHigh(0) {}
        uint16_t usDataLow;
        uint16_t usDataHigh;
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData);

    uint64_t spRef_m_pObject;
    uint64_t spTargetRef_m_pObject;
    uint64_t pAction;
    uint64_t unk20;
};

class ActionOutput {
public:
    ActionOutput() : iResult(0) {}
    BSFixedString cEvent;
    BSFixedString cTargetEvent;
    uint32_t iResult;
};

class TESIdleForm;
class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData, int)
        : ActionInput(aePriority, apRef, apAction, apTarget, aData)
        , pUnk40(0)
        , pUnk48(0)
        , uiUnk50(0)
        , uiUnk58(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual bool DoIt();

    TESIdleForm* pUnk40;
    TESIdleForm* pUnk48;
    uint32_t uiUnk50;
    uint32_t uiUnk54;
    uint32_t uiUnk58;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTarget, Data aData, int aTag)
        : BGSActionData(aePriority, apRef, apAction, apTarget, aData, aTag)
    {
    }
    virtual bool DoIt();
};

class Script : public TESForm {
public:
    static bool ParseParameters(
        const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams,
        unsigned int& auiOffset,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        ...);

    static bool DamageActorValueFunction(
        const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams,
        TESObjectREFR* apRefObject,
        TESObjectREFR* apContainer,
        Script* apScript,
        ScriptLocals* apScriptLocals,
        float& afReturnValue,
        unsigned int& auiOffset);
};

struct CrippleLimbFunctor {
    Actor* pActor;
    ActorValueInfo* pInfo;

    CrippleLimbFunctor(Actor* apActor, ActorValueInfo* apInfo)
        : pActor(apActor)
        , pInfo(apInfo)
    {
    }

    void operator()(BGSBodyPart* apPart) const {
        if (apPart->pActorValue == pInfo && (apPart->cFlags & 0x20)) {
            pActor->OnCrippleLimb(apPart);
        }
    }
};

// src: PC_PDB_2019 0x1404f1270
bool Script::DamageActorValueFunction(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float& afReturnValue,
    unsigned int& auiOffset)
{
    ActorValueInfo* pinfo = 0;
    float fvalue = 0.0f;

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pinfo, &fvalue)) {
        return false;
    }

    Actor* pActor = dynamic_cast<Actor*>(apRefObject);
    if (apRefObject && pinfo) {
        if (!pinfo->IsNonScriptModifiable()) {
            if (pActor && pinfo == ActorValue::QInstance().pHealth && pActor->IsInPowerArmor()) {
                pActor->DamageHealth(0, -fvalue);
                return true;
            }
            float fMod = fvalue;
            if (!pinfo->IsAllowPositiveDamage()) {
                fMod = -fabsf(fMod);
            }

            float fPrev = apRefObject->GetValue(*pinfo);
            apRefObject->ModValue(2, *pinfo, fMod);

            if (pinfo->eAVType != 5 || fPrev <= 0.0f || apRefObject->GetValue(*pinfo) > 0.0f || !pActor) {
                return true;
            }
            ActorValueInfo* pIgnoreAV = ActorValue::QInstance().pIgnoreCrippledLimbs;
            if (pActor->GetValue(*pIgnoreAV) != 0.0f) {
                return true;
            }
            if (pActor->IsKnockedDown()) {
                TESActionData action(ActionInput::PRIORITY_2, apRefObject, ActionLegsCritical_pForm, 0, ActionInput::Data(), 0);
                action.DoIt();
            } else if (pActor->CanMove()) {
                pActor->Stagger(STAGGER_EXTRA_LARGE, BGSDefaultObjectManager::QInstance().pStaggerAction, 0);
            }

            BGSBodyPartData* pBodyPartData = pActor->GetBodyPartData();
            pBodyPartData->ForEachBodyPart(CrippleLimbFunctor(pActor, pinfo));
        } else if (Script_m_bSystemOutput) {
            ConsoleLog* pConsole = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
            pConsole->PrintLine("Actor Value '%s' cannot be modified in scripts or the console.", pinfo->GetFormEditorID());
        }
    }

    return true;
}
}   // namespace ns_Script_DamageActorValueFunction

// @f4 0x1404f56d0  shared/tesforms/gameplay/TESScriptFunctions.cpp:4209
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Script_CalcLowPathToPointFunction {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

template<class T0, class T1> class BSPointerHandle : public T1
{
public:
    BSPointerHandle(const BSPointerHandle& other) : T1(other) {}
    ~BSPointerHandle() {}
};

class TESObjectCELL;
class TESWorldSpace;
class DoorTeleportData;
struct REFR_LOCK;
class BSPathingLocation;
class PathingLockData;
struct BSScrapNavmeshInfoPath;
class TeleportPath;
class BSPathingDoor;

struct FindTriangleForLocationFilter;

template<> class BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingDoor* pPtr;
};

// Q14: stand-in for the engine's array wrapper used by TeleportPath (buffer accessor and inline destructor).
template<class T, class Allocator> class PathArray : public BSTArray<T, Allocator>
{
public:
    ~PathArray()
    {
        if (this->data != NULL)
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    T* QBuffer() { return (T*)this->data; }
    const T* QBuffer() const { return this->data; }
    T& operator[](unsigned int uiIndex) { return QBuffer()[uiIndex]; }
    const T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
};

template<> class BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray();
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* QBuffer() { return (BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>*)this->data; }
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& operator[](unsigned int uiIndex) { return QBuffer()[uiIndex]; }
};

DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);
REFR_LOCK* TESObjectREFR_GetLock(const TESObjectREFR*);
bool TESObjectREFR_GetMinUseDoor(const TESObjectREFR*);
static_assert(offsetof(TESForm, iFormID) == 0x14, "form id");
static_assert(offsetof(TESObjectREFR, data) + offsetof(OBJ_REFR, Location) == 0xD0, "reference position");
static_assert(sizeof(((NiPoint3*)nullptr)->x) == 4 && offsetof(NiPoint3, y) == 4 && offsetof(NiPoint3, z) == 8, "coordinate layout");

class TESWorldSpace : public TESForm
{
};

class TESObjectCELL : public TESForm
{
};


class DoorTeleportData
{
public:
    uint64_t pTransitionCell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > linkedDoor;
};

struct REFR_LOCK
{
    uint64_t unk00;
    uint64_t pKey;
    unsigned char uiFlags;
};

const NiPoint3& TESObjectREFR_GetLinkedDoorTeleportPosition(TESObjectREFR* pDoorRef);
TESForm* TESForm_GetFormByNumericID(unsigned int uiFormID);


template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template<class T, class TManager> class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& result)
    {
        const unsigned int bits = handle.iBits;
        if (bits) {
            const unsigned int index = bits & 0x1fffff;
            const unsigned int age = bits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            BSHandleRefObject* object = entry.spPointer;
            result = static_cast<T*>(object);
            if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age
                || (result->m_uiRefCount >> 11) != index)
                result = nullptr;
        } else {
            result = nullptr;
        }
        return result != nullptr;
    }
};

// The game's free wrapper (name ours): the pointer is read before MemoryManager::Instance() runs.
// proven body, kept copy 0x140043380
inline void FreeMemory(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

// The PDB's policy template DynamicMemoryManagementPol<char,-1>; BSStringT takes it as a template template argument,
// which mangles as the game's BSStringT<char,-1,DynamicMemoryManagementPol>.
template <class CharT, int Size>
class DynamicMemoryManagementPol
{
protected:
    // @f4-second-body 0x140043110
    unsigned __int64 Allocate(unsigned __int64 auiSize, CharT*& arpString)
    {
        if (auiSize > (unsigned __int64)Size)
            auiSize = (unsigned __int64)Size;
        arpString = (CharT*)MemoryManager::Instance().Allocate(auiSize, 0, false);
        return arpString ? auiSize : 0;
    }
    // proven body, kept copy 0x140043380
    void Deallocate(CharT*& arpArray)
    {
        FreeMemory(arpArray);
        arpArray = 0;
    }
};

// The string's own bodies are visible here, as they are to the game's unit: with them the compiler sees that the
// local string's address does not escape through operator+=.
template <class CharT, int Size, template <class, int> class AllocPol>
class BSStringT : public AllocPol<CharT, Size>
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // proven body (destructor), kept copy 0x14006de70
    ~BSStringT()
    {
        if (pString)
        {
            AllocPol<CharT, Size>::Deallocate(pString);
        }
    }
    bool Set(const CharT* apText, unsigned __int64 auiMaxSize);
    BSStringT& operator+=(const CharT* apText);
    unsigned int QLength() const
    {
        if (sLen == 0xFFFF)
            return (unsigned int)strlen(pString);
        return sLen;
    }
    const CharT* c_str() const { return pString != 0 ? pString : ""; }

    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// @f4-second-body 0x140044040
template <class CharT, int Size, template <class, int> class AllocPol>
bool BSStringT<CharT, Size, AllocPol>::Set(const CharT* apText, unsigned __int64 auiMaxSize)
{
    unsigned __int64 uiLength = apText ? strlen(apText) : 0;
    if (!auiMaxSize)
        auiMaxSize = uiLength + 1;
    else
        ++auiMaxSize;
    CharT* pOldString = pString;
    if (auiMaxSize > sMaxLen)
    {
        unsigned __int64 uiAllocated = AllocPol<CharT, Size>::Allocate(auiMaxSize, pString);
        sMaxLen = uiAllocated <= 0xFFFF ? (unsigned short)uiAllocated : (unsigned short)0xFFFF;
        if (sMaxLen < auiMaxSize)
            auiMaxSize = sMaxLen;
    }
    if (auiMaxSize <= uiLength)
        uiLength = auiMaxSize - 1;
    if (pString)
    {
        if (apText)
        {
            if (sMaxLen >= 1)
            {
                unsigned __int64 uiCopySize = sMaxLen < uiLength ? sMaxLen : uiLength;
                if (apText + uiLength > pString && pString + uiCopySize > apText)
                    memmove_s(pString, uiCopySize, apText, uiLength);
                else
                    memcpy_s(pString, uiCopySize, apText, uiLength);
                pString[uiLength] = 0;
                sLen = uiLength <= 0xFFFF ? (unsigned short)uiLength : (unsigned short)0xFFFF;
            }
            else
            {
                sLen = 0;
            }
        }
        else if (auiMaxSize)
        {
            pString[0] = 0;
            sLen = 0;
        }
        else
        {
            pString = 0;
            sLen = 0;
            sMaxLen = 0;
        }
        if (pOldString != pString && pOldString)
            AllocPol<CharT, Size>::Deallocate(pOldString);
    }
    return uiLength != 0;
}

// @f4-second-body 0x14006e150
template <class CharT, int Size, template <class, int> class AllocPol>
BSStringT<CharT, Size, AllocPol>& BSStringT<CharT, Size, AllocPol>::operator+=(const CharT* apText)
{
    if (apText)
    {
        unsigned __int64 uiAddLength = strlen(apText);
        unsigned __int64 uiNewLength = QLength() + uiAddLength;
        if (uiNewLength >= sMaxLen)
        {
            Set(pString, uiNewLength);
            unsigned __int64 uiMaxLength = (unsigned __int64)sMaxLen - 1;
            uiNewLength = uiNewLength < uiMaxLength ? uiNewLength : uiMaxLength;
            uiAddLength = uiNewLength - QLength();
        }
        if (pString)
        {
            unsigned int uiOldLength = QLength();
            CharT* pDest = pString + uiOldLength;
            unsigned __int64 uiRoom = (unsigned __int64)sMaxLen - uiOldLength;
            unsigned __int64 uiCopySize = uiRoom < uiAddLength ? uiRoom : uiAddLength;
            if (apText + uiAddLength > pDest && pString + uiCopySize > apText)
                memmove_s(pDest, uiCopySize, apText, uiAddLength);
            else
                memcpy_s(pDest, uiCopySize, apText, uiAddLength);
            pString[uiNewLength] = 0;
            sLen = uiNewLength <= 0xFFFF ? (unsigned short)uiNewLength : (unsigned short)0xFFFF;
        }
        else
        {
            Set(apText, 0);
        }
    }
    return *this;
}

class ConsoleLog
{
public:
    void PrintLine(const char* pcFormat, ...);
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& other);
    ~BSPathingLocation();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};


class Script : public TESForm
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool CalcLowPathToPointFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

class Pathing;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern Actor* pPlayer_2;
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;

// Q14: stand-in layout, 0x48 bytes (fields unknown); the size decides the frame order.
class PathingLockData : public BSPathingLockData
{
public:
    PathingLockData(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle, bool bIgnoreLocks);
    virtual ~PathingLockData();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t LockData_pActorBase;
    uint64_t LockData_pKey1;
    uint64_t LockData_pKey2;
    uint64_t LockData_pOtherKeysA;
    uint64_t unk38;
    uint64_t unk40;
};

class BSPathingDoor
{
public:
    bool bWorldspace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pCell;
};

struct TeleportDoorEntry
{
    TESObjectREFR* pDoorRef;
    NiPoint3 position;
};

// Q14: stand-in layout, 0x50 bytes (two arrays, start and end points, one unknown field); the size decides the frame order.
class TeleportPath
{
public:
    TeleportPath();
    ~TeleportPath();
    float ComputeLength();

    PathArray<BSPathingDoor, BSTArrayHeapAllocator> doors;
    PathArray<TeleportDoorEntry, BSTArrayHeapAllocator> doorPositions;
    NiPoint3 startPosition;
    NiPoint3 endPosition;
    uint64_t unk48;
};

class BSPathing
{
public:
    enum DOOR_LOCK_DISPOSITION
    {
        DoorLockRespect = 0,
        DoorLockIgnore = 1
    };
};

class Pathing : public BSPathing
{
public:
    BSPathingLocation MakePathingLocation(const Actor* pActor);
    BSPathingLocation MakePathingLocation(const TESObjectREFR* pRef);
    BSPathingLocation MakePathingLocation(const NiPoint3& point, TESObjectCELL* pCell, TESWorldSpace* pWorldSpace);
    bool BuildLowPath(BSPathingLocation& start, BSPathingLocation& goal, TeleportPath* pTeleportPath, BSPathingLockData* pLockData, BSPathing::DOOR_LOCK_DISPOSITION eDisposition, bool bAllowDisabled);
};

struct FindTriangleForLocationFilter
{
    virtual ~FindTriangleForLocationFilter() {}

    uint64_t unk08;
    uint64_t unk10;
};

struct FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(unsigned char ucTraversalFlags, float fMinHeight, float fMaxHeight);
    ~FindTriangleForLocationTraversableFilter() {}
};

struct BSScrapNavmeshInfoPath
{
    BSScrapNavmeshInfoPath();

    PathArray<BSPathingDoor*, BSScrapArrayAllocator> paths;
    BSTArray<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> doors;
};

class BSNavmeshInfoSearch
{
public:
    BSNavmeshInfoSearch();
    virtual ~BSNavmeshInfoSearch();
    bool Pathfind(BSPathingLockData* pLockData, const NiPoint3& startPoint, const BSNavmeshInfo* pStartInfo, const NiPoint3& goalPoint, const BSNavmeshInfo* pGoalInfo, BSScrapNavmeshInfoPath& path, BSPathing::DOOR_LOCK_DISPOSITION eDisposition, bool bIgnoreLocks);

    uint64_t unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
};

extern const __m128 DirectX_g_XMInfinity;
// Q14: our helper for the engine's inline SIMD length of an aligned point (zero length stays zero).
inline float AlignedLengthXYZ(const NiPoint3A& point)
{
    __m128 square = _mm_mul_ps(point, point);
    __m128 zy = _mm_shuffle_ps(square, square, _MM_SHUFFLE(1, 2, 1, 2));
    __m128 sumXZ = _mm_add_ss(square, zy);
    __m128 sumXYZ = _mm_add_ss(sumXZ, _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1, 1, 1, 1)));
    __m128 root = _mm_sqrt_ps(_mm_shuffle_ps(sumXYZ, sumXYZ, _MM_SHUFFLE(0, 0, 0, 0)));
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(root, DirectX_g_XMInfinity), root));
}

class TESGlobal : public TESForm
{
public:
    uint64_t cFormEditorID_pString;
    uint64_t unk28;
    float fValue;
};

// src: PC_PDB_2019 0x1404f56d0
bool Script::CalcLowPathToPointFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    int iignorelocks = 0;
    int iallowdisabled = 0;
    int iignoreminuse = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &iignorelocks, &iallowdisabled, &iignoreminuse))
        return false;

    TeleportPath teleportPath;
    PathingLockData lockData(hPlayer_2, true);
    BSPathingLocation startLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pPlayer_2);
    BSPathingLocation goalLoc = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apRefObject);
    if (BSTSingletonSDMBase_pinstanceS_Pathing->BuildLowPath(startLoc, goalLoc, &teleportPath, &lockData, (BSPathing::DOOR_LOCK_DISPOSITION)(iignorelocks != 0), true))
    {
        unsigned int uiDoorIndex = 0;
        for (; uiDoorIndex < teleportPath.doorPositions.size; ++uiDoorIndex)
        {
            if (teleportPath.doors[uiDoorIndex].bWorldspace)
                {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    unsigned int formID = teleportPath.doors[uiDoorIndex].pWorldSpace->iFormID;
                    log->PrintLine("Worldspace %s (%08x)", teleportPath.doors[uiDoorIndex].pWorldSpace->GetFormEditorID(), formID);
                }
            else
                {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    unsigned int formID = teleportPath.doors[uiDoorIndex].pCell->iFormID;
                    log->PrintLine("Interior cell %s (%08x)", teleportPath.doors[uiDoorIndex].pCell->GetFormEditorID(), formID);
                }

            BSPathingLocation startLoc2 = (uiDoorIndex == 0) ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pPlayer_2) : BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(teleportPath.doorPositions[uiDoorIndex - 1].position, teleportPath.doors[uiDoorIndex].pCell, teleportPath.doors[uiDoorIndex].pWorldSpace);
            Pathing* pPathing = BSTSingletonSDMBase_pinstanceS_Pathing;
            BSPathingLocation goalLoc2 = pPathing->MakePathingLocation(TESObjectREFR_GetLinkedDoorTeleportPosition(teleportPath.doorPositions[uiDoorIndex].pDoorRef), teleportPath.doors[uiDoorIndex].pCell, teleportPath.doors[uiDoorIndex].pWorldSpace);
            bool bSegmentFound = true;
            FindTriangleForLocationTraversableFilter filter(pPlayer_2->GetTraversalFlags(), 0.0f, 64.0f);
            if (startLoc2.ResolveNavMeshInfo(filter) && goalLoc2.ResolveNavMeshInfo(filter))
            {
                BSNavmeshInfoSearch infoSearch;
                BSScrapNavmeshInfoPath infoPath;
                if (!infoSearch.Pathfind(&lockData, startLoc2.Location, startLoc2.GetBestNavMeshInfo(), goalLoc2.Location, goalLoc2.GetBestNavMeshInfo(), infoPath, (BSPathing::DOOR_LOCK_DISPOSITION)(iignorelocks != 0), false))
                    bSegmentFound = false;
                else
                {
                    for (unsigned int uiIndex = 0; uiIndex < infoPath.doors.size; ++uiIndex)
                    {
                        if (infoPath.doors[uiIndex].pPtr != NULL)
                            bSegmentFound = false;
                    }
                }
            }
            else
                bSegmentFound = false;
            if (!bSegmentFound)
            {
                if (uiDoorIndex > 0)
                {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    TESObjectREFR* pCurrentDoor = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
                    TESObjectREFR* pPreviousDoor = teleportPath.doorPositions[uiDoorIndex - 1].pDoorRef;
                    unsigned int curID = pCurrentDoor->iFormID;
                    unsigned int prevID = pPreviousDoor->iFormID;
                    log->PrintLine("Could not find navmesh path from Door %s (0x%08x) to Door %s (0x%08x)", pPreviousDoor->GetFormEditorID(), prevID, pCurrentDoor->GetFormEditorID(), curID);
                }
                else
                {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    TESObjectREFR* pDoor = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
                    unsigned int fid = pDoor->iFormID;
                    log->PrintLine("Could not find navmesh path from the Start to Door %s (0x%08x)", pDoor->GetFormEditorID(), fid);
                }
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Make sure that the navmeshes on the way are finalized and connected");
            }

            float fSegmentLength;
            if (uiDoorIndex > 0)
            {
                const NiPoint3& doorPos = teleportPath.doorPositions[uiDoorIndex].pDoorRef->data.Location;
                const NiPoint3& prevPos = teleportPath.doorPositions[uiDoorIndex - 1].position;
                __declspec(align(16)) NiPoint3A segmentOffset;   // the game keeps this point 16-byte aligned (header question: NiPoint3A declares no alignment)
                segmentOffset.x = prevPos.x - doorPos.x;
                segmentOffset.y = prevPos.y - doorPos.y;
                segmentOffset.z = prevPos.z - doorPos.z;
                fSegmentLength = AlignedLengthXYZ(segmentOffset);
            }
            else
            {
                const NiPoint3& doorPos = teleportPath.doorPositions[uiDoorIndex].pDoorRef->data.Location;
                __declspec(align(16)) NiPoint3A segmentOffset;
                segmentOffset.x = teleportPath.startPosition.x - doorPos.x;
                segmentOffset.y = teleportPath.startPosition.y - doorPos.y;
                segmentOffset.z = teleportPath.startPosition.z - doorPos.z;
                fSegmentLength = AlignedLengthXYZ(segmentOffset);
            }
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Travel %f units", fSegmentLength);

            TESObjectREFR* pDoorRef = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
            DoorTeleportData* pTeleport = TESObjectREFR_GetTeleport(pDoorRef);
            BSStringT<char, -1, DynamicMemoryManagementPol> flagtext;
            if (TESObjectREFR_GetLock(pDoorRef) != NULL && (TESObjectREFR_GetLock(pDoorRef)->uiFlags & 1) != 0)
                flagtext += "-Locked";
            NiPointer<TESObjectREFR> splinkedDoor;
            // Q14: the linked-door handle is passed as a temporary copy, as the listing shows.
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(pTeleport->linkedDoor), splinkedDoor);
            if (((unsigned char)(pDoorRef->iFormFlags >> 11) & 1) != 0 || (splinkedDoor != NULL && ((unsigned char)(splinkedDoor->iFormFlags >> 11) & 1) != 0))
                flagtext += "-Disabled";
            if (TESObjectREFR_GetMinUseDoor(pDoorRef) || TESObjectREFR_GetMinUseDoor(splinkedDoor))
                flagtext += "-MinUse";
            {
                TESObjectREFR* pActivateDoor = teleportPath.doorPositions[uiDoorIndex].pDoorRef;
                const char* pcFlags = flagtext.c_str();
                unsigned int formID = pActivateDoor->iFormID;
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                log->PrintLine("Activate Door %s (%08x) (%s)", pActivateDoor->GetFormEditorID(), formID, pcFlags);
            }
        }

        if (teleportPath.doors[uiDoorIndex].bWorldspace)
            {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                unsigned int formID = teleportPath.doors[uiDoorIndex].pWorldSpace->iFormID;
                log->PrintLine("Worldspace %s (%08x)", teleportPath.doors[uiDoorIndex].pWorldSpace->GetFormEditorID(), formID);
            }
        else
            {
                ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                unsigned int formID = teleportPath.doors[uiDoorIndex].pCell->iFormID;
                log->PrintLine("Interior cell %s (%08x)", teleportPath.doors[uiDoorIndex].pCell->GetFormEditorID(), formID);
            }

        BSPathingLocation startLoc3 = (uiDoorIndex == 0) ? BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(pPlayer_2) : BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(teleportPath.doorPositions[uiDoorIndex - 1].position, teleportPath.doors[uiDoorIndex].pCell, teleportPath.doors[uiDoorIndex].pWorldSpace);
        BSPathingLocation goalLoc3 = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apRefObject);
        bool bGoalFound = true;
        FindTriangleForLocationTraversableFilter filter(pPlayer_2->GetTraversalFlags(), 0.0f, 64.0f);
        if (startLoc3.ResolveNavMeshInfo(filter) && goalLoc3.ResolveNavMeshInfo(filter))
        {
            BSNavmeshInfoSearch infoSearch;
            BSScrapNavmeshInfoPath infoPath;
            if (!infoSearch.Pathfind(&lockData, startLoc3.Location, startLoc3.GetBestNavMeshInfo(), goalLoc3.Location, goalLoc3.GetBestNavMeshInfo(), infoPath, (BSPathing::DOOR_LOCK_DISPOSITION)(iignorelocks != 0), false))
                bGoalFound = false;
        }
        else
            bGoalFound = false;
        if (!bGoalFound)
        {
            if (uiDoorIndex != 0)
            {
                TESObjectREFR* pPreviousDoor = teleportPath.doorPositions[uiDoorIndex - 1].pDoorRef;
                {
                    ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_ConsoleLog;
                    unsigned int formID = pPreviousDoor->iFormID;
                    log->PrintLine("Could not find navmesh path from Door %s (0x%08x) to Goal", pPreviousDoor->GetFormEditorID(), formID);
                }
            }
            else
                BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Could not find navmesh path from the Start to Goal");
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Make sure that the navmeshes on the way are finalized and connected");
        }

        float fFinalLength;
        if (teleportPath.doorPositions.size == 0)
            fFinalLength = (teleportPath.startPosition - teleportPath.endPosition).Length();
        else
            fFinalLength = (teleportPath.doorPositions[uiDoorIndex - 1].position - teleportPath.endPosition).Length();
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Travel %f units", fFinalLength);

        float fTotalDistance = teleportPath.ComputeLength();
        TESGlobal* pTimeScale = static_cast<TESGlobal*>(TESForm_GetFormByNumericID(0x3a));
        float fPlayerSpeed = pPlayer_2->GetMoveModeSpeed();
        float fRealHours = fTotalDistance / fPlayerSpeed / 3600.0f;
        float fTimeScale = pTimeScale->fValue;
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("--Total distance: %.0f units.", fTotalDistance);
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("--Estimated Travel Time: %.2f game hours.", fTimeScale * fRealHours);
    }
    else
    {
        BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("No Path found.");
    }
    return true;
}
}   // namespace ns_Script_CalcLowPathToPointFunction
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14050fe60  shared/tesforms/gameplay/TESScriptFunctions.cpp:17626
namespace ns_Script_IsImageSpaceActiveFunction {
class ConsoleLog { public: void PrintLine(const char*, ...); };
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog;

struct MatchResult {
    uint8_t unk00[0x28];
    void* key;
};

struct ImageSpaceModifierInstance {
    virtual void unk00();
    virtual void Release();
    virtual void GetRTTI(); virtual void unk18(); virtual void unk20(); virtual void IsSwitchNode();
    virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape(); virtual void IsParticlesGeom();
    virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject();
    virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables();
    virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone(); virtual void PostLinkObject();
    virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize(); virtual void GetGroup();
    virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void IsExpired(); virtual void Apply();
    virtual void PrintInfo();
    virtual MatchResult* getKey();

    long m_uiRefCount;
    uint8_t unk0C[0x1C];
};

typedef BSSimpleList<ImageSpaceModifierInstance*> ImageSpaceList;

struct Registry {
    uint8_t unk00[0xa0];
    ImageSpaceList list;
};

extern Registry* tes_2;

class Script {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER*, const char*, unsigned&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
    static bool IsImageSpaceActiveFunction(const SCRIPT_PARAMETER*, const char*, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, float&, unsigned&);
};

class ImageSpaceRef {
public:
    ImageSpaceModifierInstance* item;
    ImageSpaceRef(ImageSpaceModifierInstance* p) : item(p) { if (p) _InterlockedIncrement(&p->m_uiRefCount); }
    ~ImageSpaceRef() { if (item && !_InterlockedDecrement(&item->m_uiRefCount)) item->Release(); }
};

// src: PC_PDB_2019 0x14050fe60
bool Script::IsImageSpaceActiveFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned& auiOffset)
{
    float fstrength = 1.0f;
    void* pmod = 0;
    afReturnValue = 0.0f;

    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmod, &fstrength))
        return false;

    Registry* registry = tes_2;
    ImageSpaceList* node = &registry->list;
    if (node) {
        do {
            ImageSpaceRef current(node->m_item);
            if (current.item) {
                MatchResult* result = current.item->getKey();
                if (result && result->key == pmod) {
                    afReturnValue = 1.0f;
                    break;
                }
            }
            node = node->m_pkNext;
        } while (node);
    }

    if (afReturnValue != 0.0f) BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("ImageSpace is active ");
    else BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("ImageSpace is not active ");
    return true;
}
}   // namespace ns_Script_IsImageSpaceActiveFunction

// @f4 0x1405123e0  shared/tesforms/gameplay/TESScriptFunctions.cpp:5029
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ScriptUtil_PlaceAtMeFunctionBase_uint {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" float cosf(float);
extern "C" float sinf(float);

class TESForm {
public:
    virtual ~TESForm();
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    unsigned char formType;
    uint8_t unk1b;
    uint32_t unk1c;
};
class TESObjectREFR;
class TESObject;
class TESWorldSpace;
class bhkPickData;
class ExtraDataList;
class ContainerItemExtra;
struct CALCED_OBJECT;
class TESLeveledList;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    static const BSUntypedPointerHandle hNull;
    unsigned int value;
};


class BSHandleRefObject {
public:
    struct Entry {
        virtual void unk00();
        virtual void Release();
        long refCount;
        uint32_t unk0c;
    } entry;
    void IncRef() {
        if (entry.refCount < 0) _InterlockedIncrement(&entry.refCount); else _InterlockedIncrement(&entry.refCount);
    }
    void DecRef() {
        if ((_InterlockedDecrement(&entry.refCount) & 0x3ff) == 0)
            entry.Release();
    }
};

class ExtraDataList {
public:
    long refCount;
    uint32_t unk04;
    ~ExtraDataList();
    void SetOverrideName(const char*);
    void SetCount(short);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
};

class ExtraDataPtr {
public:
    ExtraDataList* ptr;
    ExtraDataPtr() : ptr(0) {}
    ~ExtraDataPtr() {
        ExtraDataList* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                p->~ExtraDataList();
                MemoryManager::Instance().Deallocate(p, false);
            }
        }
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    void* pParentCell;
    uint64_t unkc0;
    uint64_t unkc8;
    NiPoint3 position;
    uint32_t unkdc;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    ExtraDataList* spExtraList;
    short GetCalcLevel() const;
    unsigned short GetCalcLevel(bool) const;
    TESWorldSpace* GetWorldspace();
    void SetHealth(float);
    void IncRefCount() { IncRef(); }
    void DecRefCount() { DecRef(); }
};

class TESObject : public TESForm {
public:
    virtual ~TESObject();
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v0a();
    virtual void v0b(); virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v1a(); virtual void v1b(); virtual void v1c(); virtual void v1d(); virtual void v1e();
    virtual void v1f(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v2a(); virtual void v2b(); virtual void v2c(); virtual void v2d();
    virtual bool IsBoundObject() const;
    virtual void vf2f();    virtual void vf30();    virtual void vf31();    virtual void vf32();    virtual void vf33();    virtual void vf34();    virtual void vf35();    virtual void vf36();    virtual void vf37();    virtual void vf38();    virtual void vf39();    virtual void vf3a();    virtual void vf3b();    virtual void vf3c();    virtual void vf3d();    virtual void vf3e();    virtual void vf3f();    virtual void vf40();    virtual void vf41();    virtual void vf42();    virtual void vf43();    virtual void vf44();    virtual void vf45();    virtual void vf46();    virtual void vf47();    virtual void vf48();    virtual void vf49();    virtual void vf4a();    virtual void vf4b();    virtual void vf4c();    virtual void vf4d();    virtual void vf4e();    virtual void vf4f();    virtual void vf50();    virtual void vf51();    virtual void vf52();    virtual void vf53();    virtual void vf54();    virtual void vf55();    virtual void vf56();    virtual void vf57();    virtual void vf58();    virtual void vf59();
    virtual bool IsStackable();
};

enum LeveledListAllBelowForce { LLABF_None = 0 };

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() {}
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned int i) { return QBuffer()[i]; }
    ~BSScrapArray() {
        if (this->data) {
            if (this->size) {
                T* p = static_cast<T*>(this->data);
                const unsigned int count = this->size;
                for (unsigned int n = 0; n != count; ++n, ++p)
                    p->~T();
            }
            this->Deallocate();
            this->size = 0;
        }
    }
};

class ContainerItemExtra {
public:
    ~ContainerItemExtra();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct INSTANCE_FILTER {
    unsigned int unk00;
    unsigned short unk04;
    unsigned char unk06;
    unsigned char pad07;
    BSScrapArray<unsigned int> arr;
    INSTANCE_FILTER() : unk00(0), unk04(0), unk06(0) {}
};

struct CALCED_OBJECT {
    void* object;
    const char* overrideName;
    int count;
    uint32_t unk14;
    ContainerItemExtra extra;
    INSTANCE_FILTER instanceData;
};

class TESLeveledList {
public:
    void CalculateCurrentFormList(unsigned short, unsigned short, BSScrapArray<CALCED_OBJECT>&, LeveledListAllBelowForce, bool, INSTANCE_FILTER*, const char*);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class TESBoundObject : public TESObject {
public:
    float GetBoundSize() const;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    TESLeveledList leveledList;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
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
};

class TESHealthForm : public TESForm {
public:
    static unsigned int GetFormHealth(const TESForm*, const TBO_InstanceData*);
};

class TES {
public:
    bool IsCoordInLoadedArea(const NiPoint3&);
    NiAVObject* Pick(bhkPickData&);
};

class CFilter {
public:
    CFilter(unsigned int v) { value = v; }
    unsigned int value;
};

class bhkPickData {
public:
    struct Picked {
        virtual void unk00();
        virtual void unk08();
        virtual void unk10();
        virtual void DeleteThis();
        long countAndFlags;
    };
    bhkPickData(CFilter, const NiPoint3&, const NiPoint3&);
    bool HasHit() const;
    uint64_t unk00;
    uint64_t unk08;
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    Picked* pickedRef;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    ~bhkPickData() { ReleasePicked(); }
    void ReleasePicked() {
        Picked* ref = pickedRef;
        if (!ref)
            return;
        if (*reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(&ref->countAndFlags) + 2) == 0)
            return;
        long expected;
        long updated;
        do {
            expected = ref->countAndFlags;
            updated = (expected & 0xffff0000) | ((expected - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&ref->countAndFlags, updated, expected) != expected);
        if ((uint16_t)updated == 0)
            ref->DeleteThis();
    }
};

struct NEW_REFR_DATA {
    virtual void Unk00();
    NiPoint3 position;
    NiPoint3 rotation;
    void* objectForm;
    void* pParentCell;
    void* worldSpace;
    void* unk38;
    void* unk40a;
    void* unk40b;
    ExtraDataPtr spExtra;
    void* unk58;
    void* unk60;
    uint16_t unk68;
    unsigned char forcePersist;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;

    NEW_REFR_DATA(const NiPoint3& pos, const NiPoint3& rot, void* form, TESWorldSpace* ws, void* cell, void* extra, bool persist)
        : position(pos), rotation(rot), objectForm(form), pParentCell(cell), worldSpace(ws),
          unk38(0), unk40a(0), unk40b(0), unk58(extra), unk60(0), unk68(0),
          forcePersist(persist), unk6b(1), unk6c(1), unk6d(0) {}
};

class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateReferenceAtLocation(NEW_REFR_DATA&);
};


template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out);
};

// Pointer handle table look-ups (0x14000ab60 clears a stale handle; 0x14000ac90 takes a const handle).
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) {
    const unsigned int iBits = h.value;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        out = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(iAge)
            || ((unsigned int)out->entry.refCount >> 11) != iIndex) {
            h.value = 0;
            out = 0;
        }
    } else {
        out = 0;
    }
    return static_cast<T*>(out) != 0;
}
template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& h, NiPointer<T>& out) {
    const uint32_t iBits = h.value;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        out = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!rEntry.IsValid(iAge)
            || ((unsigned int)out->entry.refCount >> 11) != iIndex) {
            out = 0;
        }
    } else {
        out = 0;
    }
    return !!static_cast<T*>(out);
}


extern const float DEG_45_TESScriptFunctions;
extern TES* tes_2;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BSTArrayHeapAllocator ScriptUtil_LastCreatedReferenceArray;
extern unsigned int ScriptUtil_LastCreatedReferenceArray_iAllocSize;
extern BSTArrayBase ScriptUtil_LastCreatedReferenceArray_iSize;

namespace BSRandom {
    float Float0To1();
}

// Appends a newly placed reference handle to the scratch handle array.
class ScriptUtilHelper {
public:
    static void StoreHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle) {
        unsigned int index = ScriptUtil_LastCreatedReferenceArray_iSize.AddUninitialized(
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&ScriptUtil_LastCreatedReferenceArray),
            ScriptUtil_LastCreatedReferenceArray_iAllocSize, sizeof(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >));
        if (index != 0xffffffffu) {
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* slot =
                static_cast<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*>(ScriptUtil_LastCreatedReferenceArray.data) + index;
            new (slot) BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(handle);
        }
    }
};


namespace ScriptUtil {
__forceinline NiPointer<TESObjectREFR> GetRefPtr(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& h) { NiPointer<TESObjectREFR> sp; BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(h, sp); return sp; }
}
namespace ScriptUtil {

// src: PC_PDB_2019 0x1405123e0
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > PlaceAtMeFunctionBase(
    TESObjectREFR* apPlaceAtRef, TESObject* apObject, unsigned int aiCount,
    NiPoint3 const& arCenter, NiPoint3 const& arRotation, float afHealthPerc,
    bool abForcePersist, bool abForceZ)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hplacedref;
    hplacedref.value = 0;
    if (ScriptUtil_LastCreatedReferenceArray.data != 0) {
        int __kp0 = 0; int __kp1 = 0;
        (void)__kp0;
        int __kp147 = 0; (void)__kp1;
        int __kp2 = 0; (void)__kp2;
        int __kp3 = 0; (void)__kp3;
        int __kp4 = 0; (void)__kp4;
        int __kp5 = 0; (void)__kp5;
        int __kp6 = 0; (void)__kp6;
        int __kp7 = 0; (void)__kp7;
        int __kp8 = 0; (void)__kp8;
        int __kp9 = 0; (void)__kp9;
        int __kp10 = 0; (void)__kp10;
        int __kp11 = 0; (void)__kp11;
        int __kp12 = 0; (void)__kp12;
        int __kp13 = 0; (void)__kp13;
        int __kp14 = 0; (void)__kp14;
        int __kp15 = 0; (void)__kp15;
        int __kp16 = 0; (void)__kp16;
        int __kp17 = 0; (void)__kp17;
        int __kp18 = 0; (void)__kp18;
        int __kp19 = 0; (void)__kp19;
        int __kp20 = 0; (void)__kp20;
        int __kp21 = 0; (void)__kp21;
        int __kp22 = 0; (void)__kp22;
        int __kp23 = 0; (void)__kp23;
        int __kp24 = 0; (void)__kp24;
        int __kp25 = 0; (void)__kp25;
        int __kp26 = 0; (void)__kp26;
        int __kp27 = 0; (void)__kp27;
        int __kp28 = 0; (void)__kp28;
        int __kp29 = 0; (void)__kp29;
        int __kp30 = 0; (void)__kp30;
        int __kp31 = 0; (void)__kp31;
        int __kp32 = 0; (void)__kp32;
        int __kp33 = 0; (void)__kp33;
        int __kp34 = 0; (void)__kp34;
        int __kp35 = 0; (void)__kp35;
        int __kp36 = 0; (void)__kp36;
        int __kp37 = 0; (void)__kp37;
        int __kp38 = 0; (void)__kp38;
        int __kp39 = 0; (void)__kp39;
        int __kp40 = 0; (void)__kp40;
        int __kp41 = 0; (void)__kp41;
        int __kp42 = 0; (void)__kp42;
        int __kp43 = 0; (void)__kp43;
        int __kp44 = 0; (void)__kp44;
        int __kp45 = 0; (void)__kp45;
        int __kp46 = 0; (void)__kp46;
        int __kp47 = 0; (void)__kp47;
        int __kp48 = 0; (void)__kp48;
        int __kp49 = 0; (void)__kp49;
        int __kp50 = 0; (void)__kp50;
        int __kp51 = 0; (void)__kp51;
        int __kp52 = 0; (void)__kp52;
        int __kp53 = 0; (void)__kp53;
        int __kp54 = 0; (void)__kp54;
        int __kp55 = 0; (void)__kp55;
        int __kp56 = 0; (void)__kp56;
        int __kp57 = 0; (void)__kp57;
        int __kp58 = 0; (void)__kp58;
        int __kp59 = 0; (void)__kp59;
        int __kp60 = 0; (void)__kp60;
        int __kp61 = 0; (void)__kp61;
        int __kp62 = 0; (void)__kp62;
        int __kp63 = 0; (void)__kp63;
        int __kp64 = 0; (void)__kp64;
        int __kp65 = 0; (void)__kp65;
        int __kp66 = 0; (void)__kp66;
        int __kp67 = 0; (void)__kp67;
        int __kp68 = 0; (void)__kp68;
        int __kp69 = 0; (void)__kp69;
        int __kp70 = 0; (void)__kp70;
        int __kp71 = 0; (void)__kp71;
        int __kp72 = 0; (void)__kp72;
        int __kp73 = 0; (void)__kp73;
        int __kp74 = 0; (void)__kp74;
        int __kp75 = 0; (void)__kp75;
        int __kp76 = 0; (void)__kp76;
        int __kp77 = 0; (void)__kp77;
        int __kp78 = 0; (void)__kp78;
        int32_t __kp79 = 0; (void)__kp79;
        int __kp80 = 0; (void)__kp80;
        int __kp81 = 0; (void)__kp81;
        int __kp82 = 0; (void)__kp82;
        int __kp83 = 0; (void)__kp83;
        int __kp84 = 0; (void)__kp84;
        int __kp85 = 0; (void)__kp85;
        int __kp86 = 0; (void)__kp86;
        int __kp87 = 0; (void)__kp87;
        int __kp88 = 0; (void)__kp88;
        int __kp89 = 0; (void)__kp89;
        int __kp90 = 0; (void)__kp90;
        int __kp91 = 0; (void)__kp91;
        int __kp92 = 0; (void)__kp92;
        int __kp93 = 0; (void)__kp93;
        int __kp94 = 0; (void)__kp94;
        int __kp95 = 0; (void)__kp95;
        int __kp96 = 0; (void)__kp96;
        int __kp97 = 0; (void)__kp97;
        int __kp98 = 0; (void)__kp98;
        int __kp99 = 0; (void)__kp99;
        int __kp100 = 0; (void)__kp100;
        int __kp101 = 0; (void)__kp101;
        int __kp102 = 0; (void)__kp102;
        int __kp103 = 0; (void)__kp103;
        int __kp104 = 0; (void)__kp104;
        int __kp105 = 0; (void)__kp105;
        int __kp106 = 0; (void)__kp106;
        int __kp107 = 0; (void)__kp107;
        int __kp108 = 0; (void)__kp108;
        int __kp109 = 0; (void)__kp109;
        int __kp110 = 0; (void)__kp110;
        int __kp111 = 0; (void)__kp111;
        int __kp112 = 0; (void)__kp112;
        int __kp113 = 0; (void)__kp113;
        int __kp114 = 0; (void)__kp114;
        int __kp115 = 0; (void)__kp115;
        int __kp116 = 0; (void)__kp116;
        int __kp117 = 0; (void)__kp117;
        int __kp118 = 0; (void)__kp118;
        int __kp119 = 0; (void)__kp119;
        int __kp120 = 0; (void)__kp120;
        int __kp121 = 0; (void)__kp121;
        int __kp122 = 0; (void)__kp122;
        int __kp123 = 0; (void)__kp123;
        int __kp124 = 0; (void)__kp124;
        int __kp125 = 0; (void)__kp125;
        int __kp126 = 0; (void)__kp126;
        int __kp127 = 0; (void)__kp127;
        int __kp128 = 0; (void)__kp128;
        int __kp129 = 0; (void)__kp129;
        int __kp130 = 0; (void)__kp130;
        int __kp131 = 0; (void)__kp131;
        int __kp132 = 0; (void)__kp132;
        int __kp133 = 0; (void)__kp133;
        int __kp134 = 0; (void)__kp134;
        int __kp135 = 0; (void)__kp135;
        int __kp136 = 0; (void)__kp136;
        int __kp137 = 0; (void)__kp137;
        int __kp138 = 0; (void)__kp138;
        int __kp139 = 0; (void)__kp139;
        int __kp140 = 0; (void)__kp140;
        int __kp141 = 0; (void)__kp141;
        int __kp142 = 0; (void)__kp142;
        int __kp143 = 0; (void)__kp143;
        int __kp144 = 0; (void)__kp144;
        int __kp145 = 0; (void)__kp145;
        int __kp146 = 0; (void)__kp146;
         (void)__kp147;
        int __kp148 = 0; (void)__kp148;
        int __kp149 = 0; (void)__kp149;
        int __kp150 = 0; (void)__kp150;
        int __kp151 = 0; (void)__kp151;
        int __kp152 = 0; (void)__kp152;
        int __kp153 = 0; (void)__kp153;
        int __kp154 = 0; (void)__kp154;
        int __kp155 = 0; (void)__kp155;
        int __kp156 = 0; (void)__kp156;
        int __kp157 = 0; (void)__kp157;
        int __kp159 = 0; (void)__kp159;
        int __kp158 = 0; (void)__kp158;
        int __kp160 = 0; (void)__kp160;
        int __kp161 = 0; (void)__kp161;
        int __kp162 = 0; (void)__kp162;
        int __kp163 = 0; (void)__kp163;
        int __kp164 = 0; (void)__kp164;
        int __kp165 = 0; (void)__kp165;
        int __kp166 = 0; (void)__kp166;
        int __kp167 = 0; (void)__kp167;
        int __kp168 = 0; (void)__kp168;
        int __kp169 = 0; (void)__kp169;
        int __kp170 = 0; (void)__kp170;
        int __kp171 = 0; (void)__kp171;
        int __kp172 = 0; (void)__kp172;
        int __kp173 = 0; (void)__kp173;
        int __kp174 = 0; (void)__kp174;
        int __kp175 = 0; (void)__kp175;
        int __kp176 = 0; (void)__kp176;
        int __kp177 = 0; (void)__kp177;
        int __kp178 = 0; (void)__kp178;
        int __kp179 = 0; (void)__kp179;
        int __kp180 = 0; (void)__kp180;
        int __kp181 = 0; (void)__kp181;
        int __kp182 = 0; (void)__kp182;
        int __kp183 = 0; (void)__kp183;
        int __kp184 = 0; (void)__kp184;
        int __kp185 = 0; (void)__kp185;
        int __kp186 = 0; (void)__kp186;
        int __kp187 = 0; (void)__kp187;
        int __kp188 = 0; (void)__kp188;
        int __kp189 = 0; (void)__kp189;
        int __kp190 = 0; (void)__kp190;
        int __kp191 = 0; (void)__kp191;
        int __kp192 = 0; (void)__kp192;
        int __kp193 = 0; (void)__kp193;
        int __kp194 = 0; (void)__kp194;
        int __kp195 = 0; (void)__kp195;
        int __kp196 = 0; (void)__kp196;
        int __kp197 = 0; (void)__kp197;
        int __kp198 = 0; (void)__kp198;
        int __kp199 = 0; (void)__kp199;
        int __kp200 = 0; (void)__kp200;
        int __kp201 = 0; (void)__kp201;
        int __kp202 = 0; (void)__kp202;
        int __kp203 = 0; (void)__kp203;
        int __kp204 = 0; (void)__kp204;
        int __kp205 = 0; (void)__kp205;
        int __kp206 = 0; (void)__kp206;
        int __kp207 = 0; (void)__kp207;
        int __kp208 = 0; (void)__kp208;
        int __kp209 = 0; (void)__kp209;
        int __kp210 = 0; (void)__kp210;
        int __kp211 = 0; (void)__kp211;
        int __kp212 = 0; (void)__kp212;
        int __kp213 = 0; (void)__kp213;
        int32_t __kp214 = 0; (void)__kp214;
        int __kp215 = 0; (void)__kp215;
        int __kp216 = 0; (void)__kp216;
        int __kp217 = 0; (void)__kp217;
        int __kp218 = 0; (void)__kp218;
        int __kp219 = 0; (void)__kp219;
        int __kp220 = 0; (void)__kp220;
        int __kp221 = 0; (void)__kp221;
        int __kp222 = 0; (void)__kp222;
        int __kp223 = 0; (void)__kp223;
        int __kp224 = 0; (void)__kp224;
        int __kp225 = 0; (void)__kp225;
        int __kp226 = 0; (void)__kp226;
        int __kp227 = 0; (void)__kp227;
        int __kp228 = 0; (void)__kp228;
        int __kp229 = 0; (void)__kp229;
        int __kp230 = 0; (void)__kp230;
        int __kp231 = 0; (void)__kp231;
        int __kp232 = 0; (void)__kp232;
        int __kp233 = 0; (void)__kp233;
        int __kp234 = 0; (void)__kp234;
        int __kp235 = 0; (void)__kp235;
        int __kp236 = 0; (void)__kp236;
        int __kp237 = 0; (void)__kp237;
        int __kp238 = 0; (void)__kp238;
        int __kp239 = 0; (void)__kp239;
        int __kp240 = 0; (void)__kp240;
        int __kp241 = 0; (void)__kp241;
        int __kp242 = 0; (void)__kp242;
        int __kp243 = 0; (void)__kp243;
        int __kp244 = 0; (void)__kp244;
        int __kp245 = 0; (void)__kp245;
        int __kp246 = 0; (void)__kp246;
        int __kp247 = 0; (void)__kp247;
        int __kp248 = 0; (void)__kp248;
        int __kp249 = 0; (void)__kp249;
        int __kp250 = 0; (void)__kp250;
        int __kp251 = 0; (void)__kp251;
        int __kp252 = 0; (void)__kp252;
        int __kp253 = 0; (void)__kp253;
        int __kp254 = 0; (void)__kp254;
        int __kp255 = 0; (void)__kp255;
        ScriptUtil_LastCreatedReferenceArray.Deallocate();
        ScriptUtil_LastCreatedReferenceArray_iSize.size = 0;
    }
    if (apPlaceAtRef && apObject) {
            NiPointer<TESObjectREFR> spplacedref;
            NiPointer<TESObjectREFR> spplaceatref(GetRefPtr(apPlaceAtRef->spExtraList->GetContainerReferenceHandle()));
            if (!spplaceatref) {
                spplaceatref = apPlaceAtRef;
            }

            NiPoint3 kCenter = arCenter;
            NiPoint3 kRot = arRotation;
            NiPoint3 pointArray[9];
            pointArray[0] = kCenter;
            float angle = BSRandom::Float0To1() * DEG_45_TESScriptFunctions;
            NiPoint3* p = &pointArray[1];
            for (int i = 0; i < 8; ++i) {
                NiPoint3* cur = p++;
                NiPoint3 dir;
                dir.x = cosf(angle);
                dir.y = sinf(angle);
                dir.z = 0.0f;
                dir *= 100.0f;
                angle += DEG_45_TESScriptFunctions;
                *cur = kCenter + dir;
            }

            if (apObject->formType == 0x2e || apObject->formType == 0x38) {
                unsigned short calcLevel = apPlaceAtRef->GetCalcLevel();
                BSScrapArray<CALCED_OBJECT> calcobjA;
                calcobjA.InitialReserve(
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&calcobjA), 0x10, 0x58);
                static_cast<TESBoundObject*>(apObject)->leveledList.CalculateCurrentFormList(
                    calcLevel, (unsigned short)aiCount, calcobjA, LLABF_None, true, 0, 0);
                for (unsigned int index = 0; index < calcobjA.size; ++index) {
                    if (calcobjA[index].object && calcobjA[index].count > 0) {
                        do {
                            NEW_REFR_DATA refData(kCenter, kRot, calcobjA[index].object,
                                spplaceatref->GetWorldspace(), spplaceatref->pParentCell,
                                &calcobjA[index].instanceData, (abForcePersist));

                            hplacedref = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
                            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hplacedref, spplacedref);
                            ScriptUtilHelper::StoreHandle(hplacedref);

                            if (calcobjA[index].overrideName && spplacedref)
                                spplacedref->spExtraList->SetOverrideName(calcobjA[index].overrideName);
                            if (static_cast<TESObject*>(calcobjA[index].object)->IsStackable() && spplacedref) {
                                spplacedref->spExtraList->SetCount((short)calcobjA[index].count);
                                calcobjA[index].count = 0;
                            } else {
                                --calcobjA[index].count;
                            }
                        } while (calcobjA[index].count > 0);
                    }
                }
            } else {
                if (apObject->IsBoundObject()) {
                    unsigned int health = TESHealthForm::GetFormHealth(apObject, 0);
                    bool skipRaycast = false;
                    if (!tes_2->IsCoordInLoadedArea(spplaceatref->position))
                        skipRaycast = true;
                    int pointIndex = 0;
                    for (unsigned int iter = 0; iter < aiCount; ++iter) {
                        NiPoint3 placePos;
                        if (pointIndex != 0 && !skipRaycast && tes_2->IsCoordInLoadedArea(pointArray[pointIndex])) {
                            NiPoint3 from = arCenter;
                            if (abForceZ) from.z += 64.0f;
                            float fx = from.x, fy = from.y, fz = from.z;
                            float tx = pointArray[pointIndex].x, ty = pointArray[pointIndex].y, tz = pointArray[pointIndex].z;
                            NiPoint3 to(tx, ty, tz);
                            if (abForceZ) { tz += 64.0f; to.z = tz; }
                            CFilter filter(0x3002a);
                            bhkPickData pd(filter, from, to);
                            tes_2->Pick(pd);
                            placePos = NiPoint3(tx, ty, tz);
                            if (pd.HasHit()) {
                                NiPoint3 delta(tx - fx, ty - fy, tz - fz);
                                if ((__int64)apObject < 0) delta.Unitize(); else delta.Unitize();
                                float boundSize = static_cast<TESBoundObject*>(apObject)->GetBoundSize();
                                placePos.x -= delta.x * boundSize;
                                placePos.y -= delta.y * boundSize;
                            }
                            placePos.z = (abForceZ) ? spplaceatref->position.z : arCenter.z;
                        } else {
                            placePos = arCenter;
                        }

                        INSTANCE_FILTER refDataList;
                        refDataList.unk00 = apPlaceAtRef->GetCalcLevel(false);

                        NEW_REFR_DATA refData(placePos, kRot, apObject,
                            spplaceatref->GetWorldspace(), spplaceatref->pParentCell,
                            &refDataList, abForcePersist);

                        hplacedref = BSTSingletonSDMBase_pinstanceS_TESDataHandler->CreateReferenceAtLocation(refData);
                        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hplacedref, spplacedref);
                        ScriptUtilHelper::StoreHandle(hplacedref);
                        if (!spplacedref) {
                            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hNull;
                            hNull.value = BSUntypedPointerHandle<21, 5>::hNull.value;
                            return hNull;
                        }
                        if (health != 0)
                            spplacedref->SetHealth((float)health * afHealthPerc);
                        ++pointIndex;
                        if (pointIndex == 9) {
                            int __kp0 = 0; int __kp69 = 0;
                            int __kp70 = 0;
                            (void)__kp0;
                            int __kp1 = 0; (void)__kp1;
                            int __kp2 = 0; (void)__kp2;
                            int __kp3 = 0; (void)__kp3;
                            int __kp4 = 0; (void)__kp4;
                            int __kp5 = 0; (void)__kp5;
                            int __kp6 = 0; (void)__kp6;
                            int __kp7 = 0; (void)__kp7;
                            int __kp8 = 0; (void)__kp8;
                            int32_t __kp9 = 0; (void)__kp9;
                            int __kp10 = 0; (void)__kp10;
                            int __kp11 = 0; (void)__kp11;
                            int __kp12 = 0; (void)__kp12;
                            int __kp13 = 0; (void)__kp13;
                            int __kp14 = 0; (void)__kp14;
                            int __kp15 = 0; (void)__kp15;
                            int __kp16 = 0; (void)__kp16;
                            int __kp17 = 0; (void)__kp17;
                            int __kp18 = 0; (void)__kp18;
                            int __kp19 = 0; (void)__kp19;
                            int __kp20 = 0; (void)__kp20;
                            int __kp21 = 0; (void)__kp21;
                            int __kp22 = 0; (void)__kp22;
                            int __kp23 = 0; (void)__kp23;
                            int __kp24 = 0; (void)__kp24;
                            int __kp25 = 0; (void)__kp25;
                            int __kp26 = 0; (void)__kp26;
                            int __kp27 = 0; (void)__kp27;
                            int __kp28 = 0; (void)__kp28;
                            int __kp29 = 0; (void)__kp29;
                            int __kp30 = 0; (void)__kp30;
                            int __kp31 = 0; (void)__kp31;
                            int __kp32 = 0; (void)__kp32;
                            int __kp33 = 0; (void)__kp33;
                            int __kp34 = 0; (void)__kp34;
                            int __kp35 = 0; (void)__kp35;
                            int __kp36 = 0; (void)__kp36;
                            int __kp37 = 0; (void)__kp37;
                            int __kp38 = 0; (void)__kp38;
                            int __kp39 = 0; (void)__kp39;
                            int __kp40 = 0; (void)__kp40;
                            int __kp41 = 0; (void)__kp41;
                            int __kp42 = 0; (void)__kp42;
                            int __kp43 = 0; (void)__kp43;
                            int __kp44 = 0; (void)__kp44;
                            int __kp45 = 0; (void)__kp45;
                            int __kp46 = 0; (void)__kp46;
                            int __kp47 = 0; (void)__kp47;
                            int __kp48 = 0; (void)__kp48;
                            int __kp49 = 0; (void)__kp49;
                            int __kp50 = 0; (void)__kp50;
                            int __kp51 = 0; (void)__kp51;
                            int __kp52 = 0; (void)__kp52;
                            int __kp53 = 0; (void)__kp53;
                            int __kp54 = 0; (void)__kp54;
                            int __kp55 = 0; (void)__kp55;
                            int __kp56 = 0; (void)__kp56;
                            int __kp57 = 0; (void)__kp57;
                            int __kp58 = 0; (void)__kp58;
                            int __kp59 = 0; (void)__kp59;
                            int __kp60 = 0; (void)__kp60;
                            int __kp61 = 0; (void)__kp61;
                            int __kp62 = 0; (void)__kp62;
                            int __kp63 = 0; (void)__kp63;
                            int __kp64 = 0; (void)__kp64;
                            int __kp65 = 0; (void)__kp65;
                            int __kp66 = 0; (void)__kp66;
                            int __kp67 = 0; (void)__kp67;
                            int __kp68 = 0; (void)__kp68;
                             (void)__kp69;
                             (void)__kp70;
                            int __kp71 = 0; (void)__kp71;
                            int __kp72 = 0; (void)__kp72;
                            int __kp73 = 0; (void)__kp73;
                            int __kp74 = 0; (void)__kp74;
                            int __kp75 = 0; (void)__kp75;
                            int __kp76 = 0; (void)__kp76;
                            int __kp77 = 0; (void)__kp77;
                            int __kp78 = 0; (void)__kp78;
                            int __kp79 = 0; (void)__kp79;
                            int __kp80 = 0; (void)__kp80;
                            int __kp81 = 0; (void)__kp81;
                            int __kp82 = 0; (void)__kp82;
                            int __kp83 = 0; (void)__kp83;
                            int __kp84 = 0; (void)__kp84;
                            int __kp85 = 0; (void)__kp85;
                            int __kp86 = 0; (void)__kp86;
                            int __kp87 = 0; (void)__kp87;
                            int __kp88 = 0; (void)__kp88;
                            int __kp89 = 0; (void)__kp89;
                            int __kp90 = 0; (void)__kp90;
                            int __kp91 = 0; (void)__kp91;
                            int __kp92 = 0; (void)__kp92;
                            int __kp93 = 0; (void)__kp93;
                            int __kp94 = 0; (void)__kp94;
                            int __kp95 = 0; (void)__kp95;
                            int __kp96 = 0; (void)__kp96;
                            int __kp97 = 0; (void)__kp97;
                            int __kp98 = 0; (void)__kp98;
                            int __kp99 = 0; (void)__kp99;
                            int __kp100 = 0; (void)__kp100;
                            int __kp101 = 0; (void)__kp101;
                            int __kp102 = 0; (void)__kp102;
                            int __kp103 = 0; (void)__kp103;
                            int __kp104 = 0; (void)__kp104;
                            int __kp105 = 0; (void)__kp105;
                            int __kp106 = 0; (void)__kp106;
                            int __kp107 = 0; (void)__kp107;
                            int __kp108 = 0; (void)__kp108;
                            int __kp109 = 0; (void)__kp109;
                            int __kp110 = 0; (void)__kp110;
                            int __kp111 = 0; (void)__kp111;
                            int __kp112 = 0; (void)__kp112;
                            int __kp113 = 0; (void)__kp113;
                            int __kp114 = 0; (void)__kp114;
                            int __kp115 = 0; (void)__kp115;
                            int __kp116 = 0; (void)__kp116;
                            int __kp117 = 0; (void)__kp117;
                            int __kp118 = 0; (void)__kp118;
                            int __kp119 = 0; (void)__kp119;
                            int __kp120 = 0; (void)__kp120;
                            int __kp121 = 0; (void)__kp121;
                            int __kp122 = 0; (void)__kp122;
                            int __kp123 = 0; (void)__kp123;
                            int __kp124 = 0; (void)__kp124;
                            int __kp125 = 0; (void)__kp125;
                            int __kp126 = 0; (void)__kp126;
                            int __kp127 = 0; (void)__kp127;
                            int __kp128 = 0; (void)__kp128;
                            int __kp129 = 0; (void)__kp129;
                            int __kp130 = 0; (void)__kp130;
                            int __kp131 = 0; (void)__kp131;
                            int __kp132 = 0; (void)__kp132;
                            int __kp133 = 0; (void)__kp133;
                            int __kp134 = 0; (void)__kp134;
                            int __kp135 = 0; (void)__kp135;
                            int __kp136 = 0; (void)__kp136;
                            int __kp137 = 0; (void)__kp137;
                            int __kp138 = 0; (void)__kp138;
                            int __kp139 = 0; (void)__kp139;
                            int __kp140 = 0; (void)__kp140;
                            int __kp141 = 0; (void)__kp141;
                            int __kp142 = 0; (void)__kp142;
                            int __kp143 = 0; (void)__kp143;
                            int __kp144 = 0; (void)__kp144;
                            int __kp145 = 0; (void)__kp145;
                            int __kp146 = 0; (void)__kp146;
                            int __kp147 = 0; (void)__kp147;
                            int __kp148 = 0; (void)__kp148;
                            int __kp149 = 0; (void)__kp149;
                            int __kp150 = 0; (void)__kp150;
                            int __kp151 = 0; (void)__kp151;
                            int __kp152 = 0; (void)__kp152;
                            int __kp153 = 0; (void)__kp153;
                            int __kp154 = 0; (void)__kp154;
                            int __kp155 = 0; (void)__kp155;
                            int __kp156 = 0; (void)__kp156;
                            int __kp157 = 0; (void)__kp157;
                            int __kp158 = 0; (void)__kp158;
                            int __kp159 = 0; (void)__kp159;
                            pointIndex = 0;
                        }
                    }
                }
            }
    }
    return hplacedref;
}

}
}   // namespace ns_ScriptUtil_PlaceAtMeFunctionBase_uint
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
