// ActorMagicCaster: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/MagicCaster.h"
#include "types/SimpleAnimationGraphManagerHolder.h"

class Actor;
class BGSAction;
class BGSArtObject;
class BGSArtObjectCloneTask;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
struct BSAnimationGraphEvent;
class BSFixedString;
class BSLight;
class MagicItem;
class NiNode;
class NiPoint3;
class WeaponEnchantmentController;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class ShadowSceneNode;
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ActorMagicCaster();
    virtual bool StartChargeImpl();
    virtual void FinishCastImpl();
    virtual NiNode *GetMagicNode();
    virtual void ClearMagicNode();
    virtual void Update(float);
    virtual void SpellCast(bool, unsigned int, MagicItem *);
    virtual bool CheckCast(MagicItem *, bool, float *, int *, bool);
    virtual int GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    void DetachCastingArt(bool);
    void AdjustLight(const NiPoint3 &);
    void AttachEnchantmentVisuals();
    void DetachEnchantmentVisuals();
    void SwitchCastingNode();
    virtual void SelectSpellImpl();
    virtual void SetSkipCheckCast();
    BGSAction *GetReleaseAction();
    const BSFixedString &GetReleaseEvent();
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void PrepareSound(int, MagicItem *);
    NiNode *GetThirdPersonMagicNode();
    virtual void ModifyInitialAnimationStateImpl(const bool);
    bool GetCastingString(BSFixedString &);
    void CheckAttachCastingArt();

    __declspec(align(8)) uint8_t CastingArtData[0x48];   // RefAttachTechniqueInput, 0x68
    NiPointer<BGSArtObjectCloneTask> spCloneTask;   // 0xb0
    Actor *pCasterActor;   // 0xb8
    NiNode *pMagicNode;   // 0xc0
    NiPointer<BSLight> spLight;   // 0xc8
    void *pfInterruptHandler;   // function *, 0xd0
    BGSLoadGameSubBuffer LoadGameSubBuffer;   // 0xd8
    BGSArtObject *pWaitingForCastingArt;   // 0xe0
    WeaponEnchantmentController *pWeaponEnchantmentController;   // 0xe8
    float fCostCharged;   // 0xf0
    int eCastingSource;   // 0xf4
    unsigned int uiFlags;   // 0xf8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FailCast(int);
    void AttachCastingArt();
    void AttachCastingArt(BGSArtObject *);
    static void SaveReticuleController(BGSSaveGameBuffer *);
    static void LoadReticuleController(BGSLoadGameBuffer *);
    void ReAddLight(ShadowSceneNode &);
    bool IsFlagSet(unsigned int) const;
    void SetFlag(int, bool);
    void InterruptCastingAnimation();
    bool StartCastingAnimations();
    void AttachLight();
    void DetachLight();
};   // 0x100
