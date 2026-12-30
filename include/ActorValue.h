// ActorValue.h: ActorValue (shared/ai/actorvalue.h, class, 0x478): the table of the engine's ActorValueInfo forms
// Header wave, 10 Dec 2026 (requested by contributor #900310 and xwcg): written from the PC_PDB_2019 facts (credit: mathisto).
// The compiler's own layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: all 135 offsets
// and the size. Flag-only under Q5: a private copy stays accepted (counted as Q5 debt); including this header is preferred.
// Reach it the way the game does: ActorValue::QInstance() (BSTSingletonImplicit<ActorValue>::QInstance, 0x14006b1f0), then
// read the field, e.g. *ActorValue::QInstance().pLOGIC_OPERATION.
// Methods: the ones the PDB links to a 1.10.163 address whose parameter types the shared headers have. Not declared: the
// Q<NAME>() accessors (inline in the game, kept copies at several addresses each), ForEachActorValue (a template over
// lambdas), RegisterActorValue (takes a std::function) and the two static counters iFullCacheIndexCounter and
// iPermanentCacheIndexCounter (the PDB facts give them no address). AVType's enumerators are not in the PDB facts, so the
// enumeration is declared without them (opaque, int-sized as in the game).
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"

class ActorValueInfo;

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    enum AVType : int;

    static const ActorValueInfo* RemapActorValueIndex(int aiIndex);   // 0x14069b3a0
    static unsigned int GetAVTypeCount(AVType aeType);   // 0x14069b440
    static void AddConditionActorValue(ActorValueInfo* apActorValue);   // 0x14069f010
    void RegisterActorValues();   // 0x14069b460
    void FreeActorValues();   // 0x14069efc0

    ActorValueInfo* pABSORB_CHANCE;   // 0x0
    ActorValueInfo* pACTION_POINTS;   // 0x8
    ActorValueInfo* pAGGRESSION;   // 0x10
    ActorValueInfo* pAGILITY;   // 0x18
    ActorValueInfo* pAIM_STABILITY;   // 0x20
    ActorValueInfo* pALCHEMY;   // 0x28
    ActorValueInfo* pANIMATION_MULT;   // 0x30
    ActorValueInfo* pARMOR_PERKS;   // 0x38
    ActorValueInfo* pASSISTANCE;   // 0x40
    ActorValueInfo* pATTACK_DAMAGE_MULT;   // 0x48
    ActorValueInfo* pBLINDNESS;   // 0x50
    ActorValueInfo* pBLOCK;   // 0x58
    ActorValueInfo* pBLOODY_MESS;   // 0x60
    ActorValueInfo* pBOW_SPEED_BONUS;   // 0x68
    ActorValueInfo* pBOW_STAGGER_BONUS;   // 0x70
    ActorValueInfo* pBRAIN_CONDITION;   // 0x78
    ActorValueInfo* pCARRY_WEIGHT;   // 0x80
    ActorValueInfo* pCHARISMA;   // 0x88
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;   // 0x90
    ActorValueInfo* pCONFIDENCE;   // 0x98
    ActorValueInfo* pCRITICAL_CHANCE;   // 0xa0
    ActorValueInfo* pDAMAGE_RESISTANCE;   // 0xa8
    ActorValueInfo* pDEAFNESS;   // 0xb0
    ActorValueInfo* pENCHANTING;   // 0xb8
    ActorValueInfo* pENDURANCE;   // 0xc0
    ActorValueInfo* pENDURANCE_CONDITION;   // 0xc8
    ActorValueInfo* pEXPERIENCE;   // 0xd0
    ActorValueInfo* pHEALTH;   // 0xd8
    ActorValueInfo* pHEAL_RATE_MULT;   // 0xe0
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;   // 0xe8
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;   // 0xf0
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;   // 0xf8
    ActorValueInfo* pINTELLIGENCE;   // 0x100
    ActorValueInfo* pINVISIBILITY;   // 0x108
    ActorValueInfo* pKARMA;   // 0x110
    ActorValueInfo* pLEFT_ATTACK_CONDITION;   // 0x118
    ActorValueInfo* pLEFT_ITEM_CHARGE;   // 0x120
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;   // 0x128
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;   // 0x130
    ActorValueInfo* pLOCKPICKING;   // 0x138
    ActorValueInfo* pLUCK;   // 0x140
    ActorValueInfo* pMASS;   // 0x148
    ActorValueInfo* pMELEE_DAMAGE;   // 0x150
    ActorValueInfo* pMORALITY;   // 0x158
    ActorValueInfo* pMOVEMENT_NOISE_MULT;   // 0x160
    ActorValueInfo* pNIGHT_EYE_BONUS;   // 0x168
    ActorValueInfo* pPERCEPTION;   // 0x170
    ActorValueInfo* pPERCEPTION_CONDITION;   // 0x178
    ActorValueInfo* pPICKPOCKET;   // 0x180
    ActorValueInfo* pPOISON_RESISTANCE;   // 0x188
    ActorValueInfo* pPOWER_ARMOR_BATTERY;   // 0x190
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;   // 0x198
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;   // 0x1a0
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;   // 0x1a8
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;   // 0x1b0
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;   // 0x1b8
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;   // 0x1c0
    ActorValueInfo* pRAD_HEALTH_MAX;   // 0x1c8
    ActorValueInfo* pRADS;   // 0x1d0
    ActorValueInfo* pFATIGUE_AP_MAX;   // 0x1d8
    ActorValueInfo* pFATIGUE;   // 0x1e0
    ActorValueInfo* pREFLECT_DAMAGE;   // 0x1e8
    ActorValueInfo* pRESTORE_CONDITION_RATE;   // 0x1f0
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;   // 0x1f8
    ActorValueInfo* pRIGHT_ITEM_CHARGE;   // 0x200
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;   // 0x208
    ActorValueInfo* pROTATION_SPEED_CONDITION;   // 0x210
    ActorValueInfo* pSHIELD_PERKS;   // 0x218
    ActorValueInfo* pSHOUT_RECOVERY_MULT;   // 0x220
    ActorValueInfo* pSNEAK;   // 0x228
    ActorValueInfo* pSPEECHCRAFT;   // 0x230
    ActorValueInfo* pSPEED_MULT;   // 0x238
    ActorValueInfo* pSTAMINA;   // 0x240
    ActorValueInfo* pSTRENGTH;   // 0x248
    ActorValueInfo* pSUSPICIOUS;   // 0x250
    ActorValueInfo* pTELEKINESIS;   // 0x258
    ActorValueInfo* pUNARMED_DAMAGE;   // 0x260
    ActorValueInfo* pVANS_PERK;   // 0x268
    ActorValueInfo* pWARD_POWER;   // 0x270
    ActorValueInfo* pWAITING_FOR_PLAYER;   // 0x278
    ActorValueInfo* pWATER_BREATHING;   // 0x280
    ActorValueInfo* pWATER_WALKING;   // 0x288
    ActorValueInfo* pWEAPON_SPEED_MULT;   // 0x290
    ActorValueInfo* pWEAP_RELOAD_SPEED_MULT;   // 0x298
    ActorValueInfo* pRESTORE_HEALTH_RATE;   // 0x2a0
    ActorValueInfo* pRESTORE_AP_RATE;   // 0x2a8
    ActorValueInfo* pAP_RATE_MULT;   // 0x2b0
    ActorValueInfo* pRESTORE_RADS_RATE;   // 0x2b8
    ActorValueInfo* pRADS_RATE_MULT;   // 0x2c0
    ActorValueInfo* pRESTORE_FATIGUE_RATE;   // 0x2c8
    ActorValueInfo* pFATIGUE_RATE_MULT;   // 0x2d0
    ActorValueInfo* pCONDITION_RATE_MULT;   // 0x2d8
    ActorValueInfo* pFIRE_RESISTANCE;   // 0x2e0
    ActorValueInfo* pELECTRICAL_RESISTANCE;   // 0x2e8
    ActorValueInfo* pFROST_RESISTANCE;   // 0x2f0
    ActorValueInfo* pMAGIC_RESISTANCE;   // 0x2f8
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 0x300
    ActorValueInfo* pRAD_EXPOSURE_RESISTANCE;   // 0x308
    ActorValueInfo* pENERGY;   // 0x310
    ActorValueInfo* pENERGY_RESISTANCE;   // 0x318
    ActorValueInfo* pPARALYSIS;   // 0x320
    ActorValueInfo* pATTACK_CONDITION_ALT1;   // 0x328
    ActorValueInfo* pATTACK_CONDITION_ALT2;   // 0x330
    ActorValueInfo* pATTACK_CONDITION_ALT3;   // 0x338
    ActorValueInfo* pPOWER_GENERATED;   // 0x340
    ActorValueInfo* pPOWER_RADIATION;   // 0x348
    ActorValueInfo* pPOWER_REQUIRED;   // 0x350
    ActorValueInfo* pRESOURCE_FOOD;   // 0x358
    ActorValueInfo* pRESOURCE_WATER;   // 0x360
    ActorValueInfo* pRESOURCE_SAFETY;   // 0x368
    ActorValueInfo* pRESOURCE_BED;   // 0x370
    ActorValueInfo* pRESOURCE_HAPPINESS;   // 0x378
    ActorValueInfo* pRESOURCE_ARTILLERY;   // 0x380
    ActorValueInfo* pWORKSHOP_ITEM_OVERLAP;   // 0x388
    ActorValueInfo* pWORKSHOP_ITEM_CLAMP_DIRECTION;   // 0x390
    ActorValueInfo* pWORKSHOP_ITEM_Z_OFFSET;   // 0x398
    ActorValueInfo* pWORKSHOP_PLAYER_OWNED;   // 0x3a0
    ActorValueInfo* pWORKSHOP_ACTOR_WOUNDED;   // 0x3a8
    ActorValueInfo* pWORKSHOP_STACKABLE_ITEM;   // 0x3b0
    ActorValueInfo* pWORKSHOP_SNAP_POINT_RADIUS;   // 0x3b8
    ActorValueInfo* pWORKSHOP_ANYTHING_IS_GROUND;   // 0x3c0
    ActorValueInfo* pWORKSHOP_MAX_TRIANGLES;   // 0x3c8
    ActorValueInfo* pWORKSHOP_MAX_DRAWS;   // 0x3d0
    ActorValueInfo* pWORKSHOP_CURRENT_TRIANGLES;   // 0x3d8
    ActorValueInfo* pWORKSHOP_CURRENT_DRAWS;   // 0x3e0
    ActorValueInfo* pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;   // 0x3e8
    ActorValueInfo* pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;   // 0x3f0
    ActorValueInfo* pWORKSHOP_SNAP_TRANSMITS_POWER;   // 0x3f8
    ActorValueInfo* pWORKSHOP_POWER_CONNECTION;   // 0x400
    ActorValueInfo* pLOGIC_OPERATION;   // 0x408
    ActorValueInfo* pLOGIC_OUTPUT;   // 0x410
    ActorValueInfo* pIGNORE_PLAYER_WHILE_FRENZIED;   // 0x418
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> kHardcodedActorValuesA;   // 0x420
    BSTArray<ActorValueInfo*, BSTArrayHeapAllocator> ConditionActorValuesA;   // 0x438
    unsigned int uiAVTypeCounts[10];   // 0x450

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const ActorValueInfo &QAGILITY();
    static const ActorValueInfo &QPERCEPTION();
    static const ActorValueInfo &QRADS();
    static const ActorValueInfo &QAP_RATE_MULT();
    static const ActorValueInfo &QRAD_INGESTION_RESISTANCE();
    static const ActorValueInfo &QWORKSHOP_PLAYER_OWNED();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const ActorValueInfo &QABSORB_CHANCE();
    static const ActorValueInfo &QACTION_POINTS();
    static const ActorValueInfo &QAGGRESSION();
    static const ActorValueInfo &QAIM_STABILITY();
    static const ActorValueInfo &QALCHEMY();
    static const ActorValueInfo &QANIMATION_MULT();
    static const ActorValueInfo &QARMOR_PERKS();
    static const ActorValueInfo &QASSISTANCE();
    static const ActorValueInfo &QATTACK_DAMAGE_MULT();
    static const ActorValueInfo &QBLINDNESS();
    static const ActorValueInfo &QBLOCK();
    static const ActorValueInfo &QBLOODY_MESS();
    static const ActorValueInfo &QBOW_SPEED_BONUS();
    static const ActorValueInfo &QBRAIN_CONDITION();
    static const ActorValueInfo &QCARRY_WEIGHT();
    static const ActorValueInfo &QCHARISMA();
    static const ActorValueInfo &QCOMBAT_HEALTH_REGEN_MULT();
    static const ActorValueInfo &QCONFIDENCE();
    static const ActorValueInfo &QCRITICAL_CHANCE();
    static const ActorValueInfo &QDAMAGE_RESISTANCE();
    static const ActorValueInfo &QENCHANTING();
    static const ActorValueInfo &QENDURANCE();
    static const ActorValueInfo &QENDURANCE_CONDITION();
    static const ActorValueInfo &QEXPERIENCE();
    static const ActorValueInfo &QHEALTH();
    static const ActorValueInfo &QHEAL_RATE_MULT();
    static const ActorValueInfo &QIGNORE_CRIPPLED_LIMBS();
    static const ActorValueInfo &QINTELLIGENCE();
    static const ActorValueInfo &QINVISIBILITY();
    static const ActorValueInfo &QLEFT_ATTACK_CONDITION();
    static const ActorValueInfo &QLEFT_MOBILITY_CONDITION();
    static const ActorValueInfo &QLEFT_WEAPON_SPEED_MULT();
    static const ActorValueInfo &QLOCKPICKING();
    static const ActorValueInfo &QLUCK();
    static const ActorValueInfo &QMASS();
    static const ActorValueInfo &QMELEE_DAMAGE();
    static const ActorValueInfo &QMORALITY();
    static const ActorValueInfo &QNIGHT_EYE_BONUS();
    static const ActorValueInfo &QPERCEPTION_CONDITION();
    static const ActorValueInfo &QPOISON_RESISTANCE();
    static const ActorValueInfo &QPOWER_ARMOR_BATTERY();
    static const ActorValueInfo &QPOWER_ARMOR_HEAD_CONDITION();
    static const ActorValueInfo &QPOWER_ARMOR_TORSO_CONDITION();
    static const ActorValueInfo &QPOWER_ARMOR_LEFT_ARM_CONDITION();
    static const ActorValueInfo &QPOWER_ARMOR_RIGHT_ARM_CONDITION();
    static const ActorValueInfo &QPOWER_ARMOR_LEFT_LEG_CONDITION();
    static const ActorValueInfo &QPOWER_ARMOR_RIGHT_LEG_CONDITION();
    static const ActorValueInfo &QFATIGUE();
    static const ActorValueInfo &QRESTORE_CONDITION_RATE();
    static const ActorValueInfo &QRIGHT_ATTACK_CONDITION();
    static const ActorValueInfo &QRIGHT_ITEM_CHARGE();
    static const ActorValueInfo &QRIGHT_MOBILITY_CONDITION();
    static const ActorValueInfo &QSPEED_MULT();
    static const ActorValueInfo &QSTRENGTH();
    static const ActorValueInfo &QTELEKINESIS();
    static const ActorValueInfo &QUNARMED_DAMAGE();
    static const ActorValueInfo &QVANS_PERK();
    static const ActorValueInfo &QWARD_POWER();
    static const ActorValueInfo &QWAITING_FOR_PLAYER();
    static const ActorValueInfo &QWEAPON_SPEED_MULT();
    static const ActorValueInfo &QRESTORE_HEALTH_RATE();
    static const ActorValueInfo &QRESTORE_AP_RATE();
    static const ActorValueInfo &QCONDITION_RATE_MULT();
    static const ActorValueInfo &QFIRE_RESISTANCE();
    static const ActorValueInfo &QELECTRICAL_RESISTANCE();
    static const ActorValueInfo &QFROST_RESISTANCE();
    static const ActorValueInfo &QMAGIC_RESISTANCE();
    static const ActorValueInfo &QRAD_EXPOSURE_RESISTANCE();
    static const ActorValueInfo &QENERGY();
    static const ActorValueInfo &QENERGY_RESISTANCE();
    static const ActorValueInfo &QPARALYSIS();
    static const ActorValueInfo &QATTACK_CONDITION_ALT1();
    static const ActorValueInfo &QATTACK_CONDITION_ALT2();
    static const ActorValueInfo &QPOWER_GENERATED();
    static const ActorValueInfo &QPOWER_RADIATION();
    static const ActorValueInfo &QPOWER_REQUIRED();
    static const ActorValueInfo &QRESOURCE_FOOD();
    static const ActorValueInfo &QRESOURCE_WATER();
    static const ActorValueInfo &QRESOURCE_SAFETY();
    static const ActorValueInfo &QRESOURCE_BED();
    static const ActorValueInfo &QWORKSHOP_ITEM_OVERLAP();
    static const ActorValueInfo &QWORKSHOP_ITEM_CLAMP_DIRECTION();
    static const ActorValueInfo &QWORKSHOP_STACKABLE_ITEM();
    static const ActorValueInfo &QWORKSHOP_SNAP_POINT_RADIUS();
    static const ActorValueInfo &QWORKSHOP_ANYTHING_IS_GROUND();
    static const ActorValueInfo &QWORKSHOP_MAX_TRIANGLES();
    static const ActorValueInfo &QWORKSHOP_MAX_DRAWS();
    static const ActorValueInfo &QWORKSHOP_CURRENT_TRIANGLES();
    static const ActorValueInfo &QWORKSHOP_CURRENT_DRAWS();
    static const ActorValueInfo &QWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS();
    static const ActorValueInfo &QWORKSHOP_ALLOW_UNSUPPORTED_STACKING();
    static const ActorValueInfo &QWORKSHOP_SNAP_TRANSMITS_POWER();
    static const ActorValueInfo &QWORKSHOP_POWER_CONNECTION();
    static const ActorValueInfo &QLOGIC_OPERATION();
    static const ActorValueInfo &QLOGIC_OUTPUT();
    static void InitializeActorValues();
    static void AddHardcodedActorValuesToDataHandler();
};
