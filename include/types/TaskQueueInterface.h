// TaskQueueInterface: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class ActiveEffect;
class Actor;
class ActorValueInfo;
class BGSDecalEmitter;
class BGSEquipIndex;
class BGSInventoryItem;
class BGSMaterialSwap;
class BGSPerk;
class BGSTextureSet;
class BSFixedString;
class BSGeometry;
struct BSPackedTask;
class BSPackedTaskQueue;
class BSTempEffect;
class Crime;
struct DISMEMBER_DATA;
class EffectItem;
class Hazard;
class HitData;
class NiAVObject;
class NiColor;
class NiColorA;
class NiNode;
class NiPoint3;
class Projectile;
class QueuedAnimationObject;
class ShaderReferenceEffect;
class TESAmmo;
class TESObjectCELL;
class TESObjectLIGH;
class TESObjectREFR;
class TESObjectWEAP;
class TESTopicInfo;
class TESWeather;
class bhkNPCollisionObject;
class bhkWorld;

class BSFaceGenPendingHeadData;
class TESWorldSpace;
class TaskQueueInterface
{
public:
    bool ProcessQueues(float, unsigned int);
    void FlushQueues();
    void ForceFlushQueues();
    void QueueSkyEmittanceUpdate(NiNode *, NiColor *);
    void QueueScriptFunctionCall(unsigned int, TESObjectREFR *, ...);
    void QueueWeaponFire(TESObjectWEAP *, TESObjectREFR *, BGSEquipIndex, TESAmmo *);
    void QueueCellTransformChildTask(NiNode *);
    void QueueNodeAttach(NiAVObject *, NiNode *, bool, bool);
    void QueueNodeDetach(NiAVObject *);
    void QueueNodeRemoveAllChildren(NiNode *);
    void QueueSSNRemoveObject(NiAVObject *, int);
    void QueueActorHitMe(Actor *, const HitData &);
    void QueueMHEInstantiateHitEffects(ActiveEffect *);
    void QueueUpdateDestructibleObject(TESObjectREFR *, float, const ActorValueInfo *, bool);
    void QueuePickedUpObjectRemoval(TESObjectREFR *, bool);
    void QueueActorKill(Actor *, float, DISMEMBER_DATA *, bool, bool);
    void QueueActorMeleeAttack(Actor *, BGSEquipIndex, bool);
    void QueueActorKnockParalyze(Actor *, bool);
    void QueueActorKnockExplosion(Actor *, float, float, float, float);
    void QueueActorClearKnock(Actor *, const bool);
    void QueueActorUpdateModel(Actor &, unsigned short);
    void QueueActorGreetPlayer(Actor &, TESTopicInfo *);
    void QueueActorStopCombat(Actor &);
    void QueueHavokInit(TESObjectREFR *);
    void QueueHavokAdd(NiAVObject *, bhkWorld *, unsigned int, int);
    void QueueHavokRemove(NiAVObject *);
    void QueueHavokMotionChange(NiAVObject *, int, bool);
    void QueueHavokCollisionLayerChange(NiAVObject *, unsigned int);
    void QueueHavokCollisionFilterChange(bhkNPCollisionObject *, unsigned int);
    void QueueHavokCollisionLayerGroupChange(NiAVObject *, int, unsigned int);
    void QueueHavokScaleDynamicMass(NiAVObject *, float);
    void QueueHavokMove(TESObjectREFR *);
    void QueueHavokDetach(TESObjectREFR *);
    void QueueHavokCollisionGroupChangeForFlyActionRequest(Actor *, bool);
    void QueueHavokConstrainObjectsAndAdd(int, TESObjectREFR *, TESObjectREFR *, NiAVObject *, NiAVObject *, const NiPoint3 &, const NiPoint3 &, unsigned int, float, bool);
    void QueueCharConBumperState(Actor &, bool);
    void QueueKillHavok(NiAVObject *);
    void QueueClothScaleSkinBones(NiAVObject &, Actor &);
    void QueueAttachEnchantmentVisuals(TESObjectREFR *);
    void QueueAttachAnimationObject(QueuedAnimationObject *);
    void QueueAttachWeapon(Actor *, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex);
    void QueueRemoveWeapon(Actor *, TESObjectWEAP *, BGSEquipIndex);
    void QueueReparentWeapon(Actor *, const TESObjectWEAP *, BGSEquipIndex, bool);
    void QueueAttachTorch(Actor *, TESObjectLIGH *, BGSEquipIndex);
    void QueueAttachAmmo(Actor *, TESAmmo *, BGSEquipIndex);
    void QueueSet3DNull(TESObjectREFR *);
    void QueueUpdate3D(TESObjectREFR *, unsigned int);
    void QueueSetSwitchnodeIndex(TESObjectREFR *, unsigned int);
    void QueueObstacleDoorOpenClose(TESObjectREFR *, bool);
    void QueueCharacterReset3D(Actor *, bool, unsigned int, unsigned int);
    void QueueSetOpenState(TESObjectREFR *, bool, bool);
    void QueueActorSetPosition(Actor *, TESObjectCELL *, const NiPoint3 &, float, bool, bool);
    void QueueActorSetRotation(Actor &, const NiPoint3 &);
    void QueueWaterSplashEffects(float, const NiPoint3 &);
    void QueueAddRipple(float, const NiPoint3 &);
    void QueueActorTriggerPain(Actor *, bool, bool);
    void QueueActorApplyCriticalStage(Actor *);
    void QueueActorMoveCharController(Actor *, bool);
    void QueueActorSetWorldCharController(Actor *, bhkWorld *);
    void QueueDeleteActiveEffect(ActiveEffect *);
    void QueueNonActorMagicCasterUpdate(TESObjectREFR &, float);
    void QueueAttachDetachCastingAudioVisuals(Actor *, int, bool, bool);
    void QueueClearShaderReferenceEffect(ShaderReferenceEffect *);
    void QueueForceWeather(TESWeather *, bool);
    void QueueKillHazard(Hazard *);
    void QueueInitializeHazard3D(Hazard *);
    void QueueAttachHazardLight(Hazard *);
    void QueueUpdateHazardLight(Hazard *, float);
    void QueueDetachHazardLight(Hazard *);
    void QueueActorSetFlyState(Actor *, int);
    void QueueRemoveDecal(unsigned int, bool);
    void QueueAddDecalEmitter(BGSDecalEmitter *);
    void QueueSetRagdollPhysicsWorld(Actor *, bhkWorld *);
    void QueueAddRagdollToWorld(Actor *);
    void QueueShow1stPerson(bool);
    void QueueAddTempEffect(BSTempEffect *);
    void QueueRemoveTempEffect(BSTempEffect *);
    void QueueDetachTempEffect(BSTempEffect *);
    void QueueDisableReference(TESObjectREFR *);
    void QueueTutorialMenu(int);
    void QueueRemovePerk(Actor *, BGSPerk *, bool);
    void QueueApplyPerk(Actor *, BGSPerk *, unsigned char, unsigned char);
    void QueueWeaponKillForce(const HitData &);
    void QueueSwapTextures(BSGeometry *, BGSTextureSet *);
    void QueueCullPlayerGeometry(bool, bool);
    void QueueVATSEffectDisable();
    void QueueTintScenegraph(NiAVObject *, const NiColorA &);
    void QueueShowPipboy(int);
    void QueueTogglePipboyLight();
    void QueueSetTimeSlowdown(float, float);
    void QueueLooksMenuPick();
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR *, bool, BGSInventoryItem *, bool, bool);
    void QueueCallForHelp(Actor *, Crime *);
    void QueueBreakableParticleFX(unsigned int, NiNode &);
    void QueueRebuildBendableSpline(TESObjectREFR &, bool, NiAVObject *);
    void QueueRepairWorkshopObject(TESObjectREFR &);
    void QueueProcessWorkshopSwitchEvent(TESObjectREFR &, TESObjectREFR &, bool);
    void QueueProcessWorkshopDestructionEvent(TESObjectREFR &, TESObjectREFR &, bool, bool);
    void QueueRefillSharedWorkshopContainer();
    void QueueAttackedBy(Actor &, Actor &, const BGSObjectInstanceT<TESObjectWEAP> *, EffectItem *);
    void QueueSetLightState(TESObjectREFR &, bool);
    void QueueAddOrRemoveLight(TESObjectREFR &, bool, bool);
    void QueueProjectileCombatHit(Projectile &, Actor *);
    void QueueApplyMaterialSwap(NiAVObject *, BGSMaterialSwap *, float, bool, bool);
    void QueueStartAnimatedCamera(const BSFixedString &, bool);
    void QueueAlertActorsToDoorOpen(TESObjectREFR &);
    void QueueProjectile3DLoaded(Projectile *);
    static void Instantiate(BSPackedTaskQueue &, BSPackedTaskQueue &);
    static void Shutdown();
    static void TaskUnpackFunc(const BSPackedTask &);

    BSPackedTaskQueue *pQueue;   // 0x0
    BSPackedTaskQueue *pSecondaryQueue;   // 0x8
    BSPackedTaskQueue *pActiveQueue;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void QueueActiveEffectStart(ActiveEffect *);
    void QueueActorKillAll();
    void QueueActorStartCombat(Actor &, Actor &, bool);
    void QueueGetUpFromKnock(Actor &);
    void QueueMenuTextureDegrade(unsigned int, unsigned int);
    void QueueMoveRefToNewSpace(TESObjectREFR *, TESObjectCELL *, TESWorldSpace *);
    void QueueSendRaceSwitchComplete(Actor *);
    void QueuePlayerPassTime(int, bool);
    void QueueClosePipboy();
    void QueueActorHeadPostLoad(BSFaceGenPendingHeadData *);
    void QueueIfActive(const BSPackedTask &);
};   // 0x18
