// Functions of game/magic/ActiveEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include "Setting.h"
#include "NiRefObject.h"
#include <math.h>
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "shared/EffectItemData.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "TESForm.h"
#include "types/TESConditionItem.h"
#include "types/NiNode.h"

// @f4 0x140c4e230  game/magic/ActiveEffect.cpp:1112
namespace ns_ActiveEffectFactory_CheckTargetLevelMagnitude {
struct Actor;
struct MagicItem;
struct TBO_InstanceData;

// CheckTargetArgs layout from the symbols of the 2019-10-20 PC development build.
struct ActiveEffectFactory
{
    struct CheckTargetArgs
    {
        MagicTarget* pTarget;         // 0x00
        Actor* pCaster;               // 0x08
        float fMagnitude;             // 0x10
        char pad14[4];
        void* pEffectSetting;         // 0x18
        MagicItem* pSpell;            // 0x20
        bool bDualCast;               // 0x28
        char pad29[3];
        int eFailReason;              // 0x2c
    };

    static bool CheckTargetLevelMagnitude(int aiTargetLevel, CheckTargetArgs& arArgs);
};

struct Actor
{
    char pad0[0x58];
    void* actorValueOwner; // 0x58
};

struct EffectSetting
{
    char pad0[0x70];
    unsigned int iFlags;              // 0x70
};

struct TBO_InstanceData
{
    virtual void dtr(int flags) = 0;  // 0x00, slot 0
    volatile long refCount;           // 0x08
};

struct BGSObjectInstance
{
    TESForm* pForm;                      // 0x00
    TBO_InstanceData* pInstanceData;  // 0x08
};

extern "C" {
    Actor* MagicTarget_GetTargetAsActor(void* pTarget);                                   // MagicTarget::GetTargetAsActor
    void BGSObjectInstance_ctor_TESForm(void* self, void* pForm, void* pInstance);          // BGSObjectInstance::BGSObjectInstance
    bool BGSEntryPoint_HandleEntryPoint(int entryPoint, void* pCaster, void* pSpellInstance, void* pTargetInstance, float* pMagnitude);
    float MagicItem_GetCost(void* pSpell, void* pCaster);                      // MagicItem::GetCost
    float MagicFormulas_CalcDualCastingEffectivenessMult(void* pOwner, float cost);                         // MagicFormulas::CalcDualCastingEffectivenessMult
}

// src: PC_PDB_2019 0x140c4e230
bool ActiveEffectFactory::CheckTargetLevelMagnitude(int aiTargetLevel, ActiveEffectFactory::CheckTargetArgs& arArgs)
{
    MagicTarget* pTarget = arArgs.pTarget;
    Actor* targetAsActor = (pTarget != nullptr) ? MagicTarget_GetTargetAsActor(pTarget) : nullptr;

    BGSObjectInstance targetInstance;
    BGSObjectInstance_ctor_TESForm(&targetInstance, targetAsActor, nullptr);

    BGSObjectInstance spellInstance;
    BGSObjectInstance_ctor_TESForm(&spellInstance, arArgs.pSpell, nullptr);

    BGSEntryPoint_HandleEntryPoint(29, arArgs.pCaster, &spellInstance, &targetInstance, &arArgs.fMagnitude);

    if (arArgs.bDualCast)
    {
        if (arArgs.pCaster != nullptr && arArgs.pEffectSetting != nullptr)
        {
            void* owner = &arArgs.pCaster->actorValueOwner;
            float cost = MagicItem_GetCost(arArgs.pSpell, arArgs.pCaster);
            float mult = MagicFormulas_CalcDualCastingEffectivenessMult(owner, cost);
            unsigned int flags = ((EffectSetting*)arArgs.pEffectSetting)->iFlags;
            if (((unsigned char)(flags >> 0x15) & 1) != 0)
                arArgs.fMagnitude = mult * arArgs.fMagnitude;
        }
    }

    bool result = (float)aiTargetLevel <= arArgs.fMagnitude;
    if (!result)
        arArgs.eFailReason = 2; // CTFR_TARGET_LEVEL_TOO_HIGH

    TBO_InstanceData* spellData = spellInstance.pInstanceData;
    if (spellData != nullptr && _InterlockedDecrement(&spellData->refCount) == 0)
        spellData->dtr(1);

    TBO_InstanceData* targetData = targetInstance.pInstanceData;
    if (targetData != nullptr && _InterlockedDecrement(&targetData->refCount) == 0)
        targetData->dtr(1);

    return result;
}
}   // namespace ns_ActiveEffectFactory_CheckTargetLevelMagnitude

// @f4 0x140c4e360  game/magic/ActiveEffect.cpp:127
namespace ns_ActiveEffect_ctor {
class ActiveEffect;
class ActorValueInfo;
class EffectSetting;
class ReferenceEffect;
class TESConditionItem;
class TESFile;
class TESObjectLIGH;
class TESEffectShader;

class TESForm {
public:
    bool IsCreated() const;
    virtual ~TESForm();

    TESFile** sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    unsigned int refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
class TESBoundObject : public TESForm {};
class MagicItem : public TESBoundObject {};
class AlchemyItem : public MagicItem {};

// src: reasoned from the effect setting flags and taper fields
struct EffectSettingData {
    unsigned int flags;
    float baseCost;
    TESForm* associatedForm;
    ActorValueInfo* associatedSkill;
    ActorValueInfo* resistance;
    unsigned short counterEffectCount;
    TESObjectLIGH* light;
    float taperWeight;
    TESEffectShader* hitShader;
    TESEffectShader* enchantShader;
    unsigned int minimumSkillLevel;
    unsigned int spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;

    enum FlagIndex {
        kRecoverBit = 1
    };

    bool HasFlag(FlagIndex index) const { return ((flags >> index) & 1) != 0; }
};

class EffectSetting {
public:
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    unsigned __int64 unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    EffectSettingData data;

    enum Flag {
        kNoDuration = 1 << 9,
        kNoMagnitude = 1 << 10
    };

};


class TESCondition {
public:
    TESConditionItem* head;
};

class EffectItem {
public:
    float GetMagnitude() const;
    int GetDuration() const;

    float GetTaperDuration() const
    {
        const EffectSettingData& setting = pEffectSetting->data;
        return (setting.flags & (EffectSetting::kNoDuration | EffectSetting::kNoMagnitude)) == 0
                   ? setting.taperDuration
                   : 0.0f;
    }

    EffectItemData data;
    EffectSetting* pEffectSetting;
    float fRawCost;
    TESCondition Conditions;
};

// src: RTTI and the handle creation signature
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(0) {}

    unsigned int value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle() {}

    Handle handle;
};

typedef BSUntypedPointerHandle<21, 5> UntypedRefHandle;
typedef BSPointerHandle<Actor, UntypedRefHandle> ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, UntypedRefHandle> CreateHandle(T* object);
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(nullptr) {}

private:
    T* pointer;
};

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    unsigned int refCount;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;

class ActiveEffectReferenceEffectController {
public:
    ActiveEffectReferenceEffectController()
        : effect(nullptr), position(NiPoint3_ZERO), state(0)
    {}
    virtual bool EffectShouldFaceTarget() const;

    ActiveEffect* effect;
    NiPoint3 position;
    unsigned int state;
};

class BSSoundHandle {
public:
    BSSoundHandle() : state(0) { soundID = ~0u; }

private:
    unsigned int soundID;
    unsigned short state;
};

namespace MagicSystem {
enum CastingSource {
    kOther = 4
};
}

class ActiveEffect : public BSIntrusiveRefCounted {
public:
    ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ActiveEffect();

private:
    enum ConditionStatus {
        kConditionNotChecked = 1
    };

    enum Flag {
        kHasConditions = 1 << 7,
        kNoTaper = 1 << 9
    };

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    ActorHandle hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    BSSimpleList<ReferenceEffect*>* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    unsigned int uiFlags;
    ConditionStatus eConditionStatus;
    unsigned short usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};

class BGSCreatedObjectManager {
public:
    void IncrementRef(AlchemyItem* item);
};

// src: reasoned from the load-state check before retaining a created item
struct SaveLoadState {
    unsigned __int64 unk000, unk008, unk010, unk018, unk020, unk028;
    unsigned __int64 unk030, unk038, unk040, unk048, unk050, unk058;
    unsigned __int64 unk060, unk068, unk070, unk078, unk080, unk088;
    unsigned __int64 unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    unsigned __int64 unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8;
    unsigned __int64 unk0F0, unk0F8, unk100, unk108, unk110, unk118;
    unsigned __int64 unk120, unk128, unk130, unk138, unk140, unk148;
    unsigned __int64 unk150, unk158, unk160, unk168, unk170, unk178;
    unsigned __int64 unk180, unk188, unk190, unk198, unk1A0, unk1A8;
    unsigned __int64 unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8;
    unsigned __int64 unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208;
    unsigned __int64 unk210, unk218, unk220, unk228, unk230, unk238;
    unsigned __int64 unk240, unk248, unk250, unk258, unk260, unk268;
    unsigned __int64 unk270, unk278, unk280, unk288, unk290, unk298;
    unsigned __int64 unk2A0, unk2A8, unk2B0, unk2B8, unk2C0, unk2C8;
    unsigned __int64 unk2D0, unk2D8, unk2E0, unk2E8, unk2F0, unk2F8;
    unsigned __int64 unk300, unk308, unk310, unk318, unk320, unk328;
    unsigned __int64 unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned int flags;

    bool IsLoading() const { return (flags >> 1) & 1; }
};

extern const UntypedRefHandle BSUntypedPointerHandle_21_5_hNull;
extern SaveLoadState* pSaveLoadGame;
extern BGSCreatedObjectManager* BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager;

// src: PC_PDB_2019 0x140c4e360
ActiveEffect::ActiveEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : spSourceNode(),
      pTarget(nullptr),
      pSource(nullptr),
      pHitEffects(nullptr),
      pDisplacementSpell(nullptr),
      fElapsedSeconds(0),
      uiFlags(0),
      usUniqueID(0)
{
    pSpell = apSpell;
    pEffect = apEffect;
    eConditionStatus = kConditionNotChecked;
    eCastingSource = MagicSystem::kOther;
    HitEffectController.effect = this;

    fMagnitude = apEffect->GetMagnitude();

    const float taper = apEffect->GetTaperDuration();
    fDuration = static_cast<float>(apEffect->GetDuration()) + taper;

    unsigned int casterHandle;
    if (apCaster && (apCaster->refCount & 0x3FF) == 0) {
        casterHandle = BSUntypedPointerHandle_21_5_hNull.value;
    } else {
        const ActorHandle handle = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apCaster);
        casterHandle = handle.handle.value;
    }
    hCaster.handle.value = casterHandle;

    const TESCondition* conditions = &apEffect->Conditions;
    if (conditions && conditions->head) {
        uiFlags |= kHasConditions;
    } else {
        uiFlags &= ~kHasConditions;
    }

    if (pEffect->pEffectSetting->data.HasFlag(EffectSettingData::kRecoverBit) ||
        pEffect->GetTaperDuration() == 0.0f) {
        uiFlags |= kNoTaper;
    } else {
        uiFlags &= ~kNoTaper;
    }

    const unsigned char kAlchemyFormType = 0x30;
    if (pSpell && pSpell->formType == kAlchemyFormType && pSpell->IsCreated()) {
        const SaveLoadState* saveLoad = pSaveLoadGame;
        if (!saveLoad || !saveLoad->IsLoading()) {
            BSTSingletonSDMBase_pinstanceS_BGSCreatedObjectManager->IncrementRef(static_cast<AlchemyItem*>(pSpell));
        }
    }
}
}   // namespace ns_ActiveEffect_ctor

// @f4 0x140c4e780  game/magic/ActiveEffect.cpp:859
namespace ns_ActiveEffect_Adjust {
class MagicItem {
public:
    bool ShouldAdjustEffects() const;
};

class EffectSetting {
public:
    enum { kNoDuration = 9, kNoMagnitude = 10, kPowerAffectsMagnitude = 21, kPowerAffectsDuration = 22 };

    bool HasFlag(unsigned int bit) const { return (flags >> bit & 1) != 0; }

    char precedingFields[0x70];
    uint32_t flags;
};

class EffectItem {
public:
    unsigned int GetHostileFlag() const;

    char precedingFields[0x10];
    EffectSetting* pEffectSetting;
};

class ActiveEffect {
public:
    void Adjust(float multiplier, bool hostileOnly);

private:
    char beforeMagicItem[0x48];
    MagicItem* magicItem;
    EffectItem* effect;
    char beforeDuration[0x7c - 0x58];
    float duration;
    float magnitude;
    enum { kDualCast = 12 };
    bool IsDualCast() const { return (flags >> kDualCast & 1) != 0; }
    uint32_t flags;
};

// src: PC_PDB_2019 0x140c4e780
void ActiveEffect::Adjust(float afMultiplier, bool abOnlyHostile)
{
    if (!magicItem || !magicItem->ShouldAdjustEffects() ||
        (abOnlyHostile && !static_cast<unsigned char>(effect->GetHostileFlag())))
        return;

    const unsigned int unscaled = (1u << EffectSetting::kNoDuration) | (1u << EffectSetting::kNoMagnitude);
    if ((effect->pEffectSetting->flags & unscaled) == unscaled || afMultiplier == 1.0f || !(afMultiplier >= 0.0f))
        return;

    if (effect->pEffectSetting->HasFlag(EffectSetting::kNoMagnitude) ||
        (IsDualCast() && effect->pEffectSetting->HasFlag(EffectSetting::kPowerAffectsDuration))) {
        duration *= afMultiplier;
        if (!IsDualCast() || !effect->pEffectSetting->HasFlag(EffectSetting::kPowerAffectsMagnitude))
            return;
    }
    magnitude *= afMultiplier;
}
}   // namespace ns_ActiveEffect_Adjust

// @f4 0x140c4ea50  game/magic/ActiveEffect.cpp:209
namespace ns_ActiveEffect_OnAdd {
// Stand-in for the object an active effect keeps at offset 0x48: the slots this function
// uses are the ones at table offsets 0x338, 0x348 and 0x358.
class MagicItem
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual unsigned int Unk338();
    virtual void Unk340();
    virtual int Unk348();
    virtual void Unk350();
    virtual int Unk358();
};

// The innermost object reached through the effect's offset 0x50; only its flag word matters.
class EffectSetting
{
public:
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t pMenuDispObject;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pFilterValidationFunction;
    uint64_t pFilterValidationItem;
    uint32_t unk70;
};

class EffectItem
{
public:
    uint64_t unk00;
    uint64_t unk08;
    EffectSetting* unk10;
};

// src: RTTI - ActiveEffect.
class ActiveEffect
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038(float scale, bool flag);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    MagicItem* unk48;
    EffectItem* unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint32_t unk78;
    float unk7C;
    uint32_t unk80;
    uint32_t unk84;

    bool OnAdd();
};

// Evaluates whether the effect still applies to its source and records the result in the
// effect's flag word.
bool ActiveEffect::OnAdd()
{
    Unk038(0.0f, true);

    bool sameSource;
    if (unk48->Unk348() == 2)
    {
        if (unk48->Unk358() == 0 || unk48->Unk358() == 4)
            sameSource = true;
        else
            sameSource = false;
    }
    else
    {
        sameSource = false;
    }

    unsigned int kind = unk48->Unk338();
    bool applies = (kind == 1 || kind == 4 || kind == 10)
        || (sameSource && (unk48->Unk358() != 0 || 0.0f == unk7C))
        || (((unsigned char)(unk50->unk10->unk70 >> 0x19) & 1) != 0);

    if (sameSource)
        unk84 |= 0x2000;
    else
        unk84 &= ~0x2000;

    if (applies)
        unk84 |= 0x4000;
    else
        unk84 &= ~0x4000;

    return applies;
}
}   // namespace ns_ActiveEffect_OnAdd

// @f4 0x140c4ee40  game/magic/ActiveEffect.cpp:306
namespace ns_ActiveEffect_EvaluateConditions {
// The function-local static 'const float fcheckConditionsRate' (PC_PDB_2019) and its init guard $S3; the shared map
// has no names for them yet, so they are reached by address.
extern float fcheckConditionsRate_ActiveEffect;
extern unsigned int S3_ActiveEffect;
extern SettingT<GameSettingCollection> fActiveEffectConditionUpdateInterval;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};






// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESCondition)
class TESCondition
{
public:
    bool IsTrue(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef) const throw();

    TESConditionItem* pHead;
};

// src: PC_PDB_2019 (EffectItem: its conditions at 0x20)
class EffectItem
{
public:
    char cData00[0x20];
    TESCondition kConditions;   // 0x20
};


// src: PC_PDB_2019 (ActiveEffect; fields from 0x38 on)
class MagicItem;
class ActiveEffect
{
public:
    enum ConditionStatus
    {
        CONDITION_STATUS_NOT_AVAILABLE = -1,
        CONDITION_STATUS_FALSE = 0,
        CONDITION_STATUS_TRUE = 1
    };

    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);

    bool CheckDisplacementSpellOnTarget() throw();
    bool GetFlag(uint32_t auiBit) const { return (uiFlags >> auiBit) & 1; }
    TESObjectREFR* GetTargetReference() const throw() { return pTarget->GetTargetStatsObject(); }

    char cData08[0x38 - 0x08];
    BSPointerHandle<Actor> hCaster;    // 0x38
    char cData3c[0x50 - 0x3c];
    EffectItem* pEffect;               // 0x50
    MagicTarget* pTarget;              // 0x58
    char cData60[0x70 - 0x60];
    MagicItem* pDisplacementSpell;          // 0x70
    float fElapsedSeconds;             // 0x78
    char cData7c[0x84 - 0x7c];
    uint32_t uiFlags;                  // 0x84
    ConditionStatus eConditionStatus;  // 0x88
};

// src: PC_PDB_2019 0x140c4ee40
void ActiveEffect::EvaluateConditions(float afTimeDelta, bool abForceUpdate)
{
    if (eConditionStatus == CONDITION_STATUS_NOT_AVAILABLE && !abForceUpdate)
        return;

    if (!GetFlag(7) && !pDisplacementSpell || !pTarget || !pTarget->GetTargetStatsObject())
    {
        eConditionStatus = CONDITION_STATUS_NOT_AVAILABLE;
        return;
    }

    // conditions are checked this many times per second of the effect's life
    // Q14: the static's one-time initialisation is written out (guard bit 1), as the compiler emits it for
    // 'static const float fcheckConditionsRate = ...;', because a local static would not bind to the map yet.
    float fcheckConditionsRate;
    if (!(S3_ActiveEffect & 1))
    {
        S3_ActiveEffect |= 1;
        fcheckConditionsRate = fActiveEffectConditionUpdateInterval.uValue.f != 0.0f
            ? 1.0f / fActiveEffectConditionUpdateInterval.uValue.f : 1.0f;
        fcheckConditionsRate_ActiveEffect = fcheckConditionsRate;
    }
    else
        fcheckConditionsRate = fcheckConditionsRate_ActiveEffect;
    if (!abForceUpdate
        && floorf(fElapsedSeconds * fcheckConditionsRate) == floorf((fElapsedSeconds + afTimeDelta) * fcheckConditionsRate))
        return;

    BSPointerHandle<Actor> hCasterCopy = hCaster;
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCasterCopy, spcaster);
    const EffectItem* const pEffectItem = pEffect;
    ConditionStatus eStatus;
    if (pEffectItem->kConditions.IsTrue(GetTargetReference(), spcaster)
        && !CheckDisplacementSpellOnTarget())
        eStatus = CONDITION_STATUS_TRUE;
    else
        eStatus = CONDITION_STATUS_FALSE;
    eConditionStatus = eStatus;
}
}   // namespace ns_ActiveEffect_EvaluateConditions

// @f4 0x140c4f2c0  game/magic/ActiveEffect.cpp:1147
namespace ns_ActiveEffect_IsExpired {
// addr: 0x140c4f2c0
// src: reasoned, PC_PDB_2019 0x140c4f2c0
// ActiveEffect::IsExpired, tells whether the effect has run past its duration


extern float fMagicConcentrationNotCasterMaintainedTimer_uValue_str;

struct EffectSetting
{
    char pad00[0x70];
    unsigned int uiFlags;       // 0x70
    char pad74[0x7c];
    int iCastingType;           // 0xf0
};

struct EffectItem
{
    char pad00[0x10];
    EffectSetting* pEffectSetting;    // 0x10
};

class ActiveEffect
{
public:
    char pad00[0x50];
    EffectItem* pEffect;  // 0x50
    char pad58[0x20];
    float fElapsedSeconds;             // 0x78
    float fDuration;            // 0x7c
    float fMagnitude;           // 0x80
    unsigned int uiFlags;       // 0x84

    static bool IsBitSet(const unsigned int& auiValue, unsigned int auiBit)
    {
        return ((auiValue >> auiBit) & 1) != 0;
    }

    int ActiveEffect_IsExpired();
};

int ActiveEffect::ActiveEffect_IsExpired()
{
    EffectSetting* pSetting = pEffect->pEffectSetting;
    if (pSetting->iCastingType == 2 && !IsBitSet(uiFlags, 13) && fDuration == 0.0f)
    {
        return fElapsedSeconds >= fMagicConcentrationNotCasterMaintainedTimer_uValue_str;
    }
    if (IsBitSet(uiFlags, 14) || IsBitSet(uiFlags, 8))
    {
        return 0;
    }
    if (IsBitSet(pSetting->uiFlags, 9) || fElapsedSeconds >= fDuration)
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_ActiveEffect_IsExpired
