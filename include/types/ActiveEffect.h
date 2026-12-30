// ActiveEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSimpleList.h"
#include "BSSoundHandle.h"
#include "NiPointer.h"
#include "types/ActiveEffectReferenceEffectController.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class EffectItem;
class EffectSetting;
class MagicItem;
class MagicTarget;
class NiNode;
class NiPoint3;
class ReferenceEffect;
class TESBoundObject;
class TESObjectREFR;

class ActiveEffectReferenceEffectController;
class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor *, MagicTarget *);
    virtual void OnAdd(MagicTarget *);
    virtual void OnRemove();
    virtual TESObjectREFR *GetVisualsTarget() const;
    virtual void Update(float);
    virtual void EvaluateConditions(float, bool);
    virtual void EvaluateActiveStatus(float, bool);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3 &);
    virtual void SaveGame(BGSSaveFormBuffer *) const;
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual int Compare(ActiveEffect *);
    virtual void HandleEvent(const BSFixedString &);
    virtual void SwitchAttachedRoot(NiNode *, NiNode *);
    virtual void HandleQueuedStart();
    virtual bool ShouldDispelOnDeath() const;
    virtual bool GetAllowMultipleCastingSourceStacking() const;
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    virtual bool CanFinish() const;
    virtual bool CheckCustomSkillUseConditions() const;
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;
    void Adjust(float, bool);
    void SetTarget(MagicTarget *);
    MagicItem *QSpell() const;
    EffectSetting *QEffectSetting() const;
    float GetMagnitude() const;
    void SetElapsedTime(float);
    void Restart();
    bool CheckDisplacementSpellOnTarget();
    void Dispel(bool);
    bool ShouldUpdate() const;
    void InstantiateHitEffects();
    bool IsFlagSet(unsigned int) const;
    bool IsFlagSet(int) const;
    bool IsDone() const;
    bool IsActive() const;
    bool IsExpired() const;
    void EnableAudioVisuals(bool);
    void SaveActiveEffect(BGSSaveFormBuffer *) const;
    static ActiveEffect *LoadActiveEffect(BGSLoadFormBuffer *);
    bool IsCaster(const Actor *) const;
    bool InRange(Actor *) const;
    void SetExplosionLocation(const NiPoint3 &);
    void ClearTarget();
    void UpdateEffect(float);
    void StartSound();
    void DoStandardCustomSkillUsage(float);
    bool CheckSkillUseConditions() const;
    unsigned short FindNextUniqueID() const;

    ActiveEffectReferenceEffectController HitEffectController;   // 0x10
    BSSoundHandle PersistentSound;   // 0x30
    __declspec(align(4)) uint8_t hCaster[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x38
    NiPointer<NiNode> spSourceNode;   // 0x40
    MagicItem *pSpell;   // 0x48
    EffectItem *pEffect;   // 0x50
    MagicTarget *pTarget;   // 0x58
    TESBoundObject *pSource;   // 0x60
    BSSimpleList<ReferenceEffect *> *pHitEffects;   // 0x68
    MagicItem *pDisplacementSpell;   // 0x70
    float fElapsedSeconds;   // 0x78
    float fDuration;   // 0x7c
    float fMagnitude;   // 0x80
    unsigned int uiFlags;   // 0x84
    int eConditionStatus;   // 0x88
    unsigned short usUniqueID;   // 0x8c
    int eCastingSource;   // 0x90

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void StopHitEffects();
    void SetEnchantmentSource(TESBoundObject *, bool);
    void RemoveHitEffect(ReferenceEffect *);
    bool FromWornEnchantment() const;
    void SetLoadCasting(bool);
    unsigned short QUniqueID() const;
    void GetDescription(BSStringT<char,-1,DynamicMemoryManagementPol> &, const char *, const char *);
    void StartHitEffects();
    ActiveEffectReferenceEffectController &QHitEffectController();
};   // 0x98
