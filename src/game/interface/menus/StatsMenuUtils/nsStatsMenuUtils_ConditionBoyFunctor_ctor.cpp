#include "f4_common.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "Setting.h"
#include "TESForm.h"
#include "BSTSingletonImplicit.h"
#include "types/EffectItem.h"

// src: PC_PDB_2019 0x140bc4880

class ActorValueInfo;
class SpellItem;

extern SettingT<GameSettingCollection> fLethalRads;
extern const float real_38d1b717;


class ActorValue {
public:
    uint64_t reserved0[2];
    ActorValueInfo* Aggression;
    ActorValueInfo* av_018[16];
    ActorValueInfo* Confidence;
    ActorValueInfo* av_0a0[15];
    ActorValueInfo* LeftAttackCondition;    // 0x118
    ActorValueInfo* av_120;
    ActorValueInfo* LeftMobilityCondition;  // 0x128
    ActorValueInfo* av_130[9];
    ActorValueInfo* PerceptionCondition;    // 0x178
    ActorValueInfo* av_180[10];
    ActorValueInfo* Rads;                   // 0x1d0
    ActorValueInfo* av_1d8[4];
    ActorValueInfo* RightAttackCondition;   // 0x1f8
    ActorValueInfo* av_200;
    ActorValueInfo* RightMobilityCondition; // 0x208
};

namespace MagicSystem {
enum SpellType {
    kSpell = 0,
    kDisease = 1,
    kPower = 2,
    kLesserPower = 3,
    kAbility = 4,
    kPoison = 5,
    kEnchantment = 6,
    kAlchemy = 7,
    kIngredient = 8,
    kLeveledSpell = 9,
    kAddiction = 10
};
}

class MagicItem : public TESForm {
public:
    virtual void magic_vfunc_74();
    virtual void magic_vfunc_75();
    virtual void magic_vfunc_76();
    virtual void magic_vfunc_77();
    virtual void magic_vfunc_78();
    virtual void magic_vfunc_79();
    virtual void magic_vfunc_80();
    virtual void magic_vfunc_81();
    virtual void magic_vfunc_82();
    virtual void magic_vfunc_83();
    virtual void magic_vfunc_84();
    virtual void magic_vfunc_85();
    virtual void magic_vfunc_86();
    virtual void magic_vfunc_87();
    virtual void magic_vfunc_88();
    virtual void magic_vfunc_89();
    virtual void magic_vfunc_90();
    virtual void magic_vfunc_91();
    virtual void magic_vfunc_92();
    virtual void magic_vfunc_93();
    virtual void magic_vfunc_94();
    virtual void magic_vfunc_95();
    virtual void magic_vfunc_96();
    virtual void magic_vfunc_97();
    virtual void magic_vfunc_98();
    virtual void magic_vfunc_99();
    virtual void magic_vfunc_100();
    virtual void magic_vfunc_101();
    virtual void magic_vfunc_102();
    virtual MagicSystem::SpellType GetSpellType() const = 0; // +0x338

    uint64_t boundAndComponents[22]; // 0x20..0xd0
};

class AlchemyItem : public MagicItem {
public:
    struct Data {
        int iCostOverride;          // 0x1a8
        unsigned int uiFlags;       // 0x1ac
        SpellItem* pAddictionItem;  // 0x1b0
    };

    uint64_t alchemyComponents[27]; // 0xd0..0x1a8
    Data data;                      // 0x1a8
};

class EffectSetting {
public:
    struct EffectSettingData {
        unsigned int flags; // +0x70
    };

    bool IsHiddenInUI() const { return ((data.flags >> 15) & 1) != 0; }

    void* vftable;                  // 0x00
    uint64_t baseFields[13];        // 0x08..0x70
    EffectSettingData data;         // 0x70
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
    bool IsActive() const { return !((uiFlags >> 15) & 1); }

    void* vftable;                  // 0x00
    uint64_t fields0[8];            // 0x08..0x48
    MagicItem* pSpell;              // 0x48
    EffectItem* pEffect;            // 0x50
    uint64_t fields1[5];            // 0x58..0x80
    unsigned int uiFlags0;          // 0x80
    unsigned int uiFlags;           // 0x84
};

class ActiveEffectList {
public:
    typedef BSTSmartPointer<ActiveEffect, ::BSTSmartPointerIntrusiveRefCount> Elem;

    struct Iterator {
        Elem* ptr;
        Iterator(Elem* p) : ptr(p) {}
        bool operator!=(const Iterator& rhs) const { return ptr != rhs.ptr; }
        Iterator& operator++() { ++ptr; return *this; }
        Elem& operator*() const { return *ptr; }
    };

    Iterator QBegin() const {
        return Iterator((data.size == 0) ? 0 : static_cast<Elem*>(data.data));
    }

    Iterator QEnd() const {
        return Iterator((data.size == 0) ? 0 : static_cast<Elem*>(data.data) + data.size);
    }

    BSTArray<Elem, BSTArrayHeapAllocator> data;
    unsigned char ucIterating; // 0x18
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    virtual void mt_vfunc_1();
    virtual void mt_vfunc_2();
    virtual void mt_vfunc_3();
    virtual void mt_vfunc_4();
    virtual void mt_vfunc_5();
    virtual void mt_vfunc_6();
    virtual ActiveEffectList* GetActiveEffectList(); // +0x38

    uint64_t mtFields[2]; // 0x08..0x18
};

class TESObjectREFR : public TESForm {
public:
    uint64_t refrBase0[7];          // 0x20..0x58
    ActorValueOwner avOwner;        // 0x58
    uint64_t refrTail[22];          // 0x60..0x110
};

class Actor : public TESObjectREFR, public MagicTarget {
};

class PlayerCharacter : public Actor {
};

extern PlayerCharacter* pPlayer_2;

namespace nsStatsMenuUtils {

class ConditionBoyFunctor {
public:
    ConditionBoyFunctor();

    unsigned int BodyFlags;
    unsigned int HeadFlags;
};

static inline float AbsFloat(float x) {
    return x < 0.0f ? -x : x;
}

static inline float GetPlayerActorValue(PlayerCharacter* player, const ActorValueInfo& av) {
    return player->avOwner.GetActorValue(av);
}

static inline float GetPlayerActorValue(const ActorValueInfo* av) {
    return pPlayer_2->avOwner.GetActorValue(*av);
}

static inline bool ShowConditionBoyIrradiated();

struct ConditionBoySpellVisitor {
    bool& hasAddiction;
    bool& hasDisease;

    ConditionBoySpellVisitor(bool& add, bool& dis) : hasAddiction(add), hasDisease(dis) {}

    void operator()(MagicItem* spell) const {
        hasAddiction = hasAddiction || (spell->GetSpellType() == MagicSystem::kAlchemy && static_cast<AlchemyItem*>(spell)->data.pAddictionItem != 0);
        hasDisease = hasDisease || (spell->GetSpellType() == MagicSystem::kAddiction);
    }

private:
    ConditionBoySpellVisitor& operator=(const ConditionBoySpellVisitor&);
};

ConditionBoyFunctor::ConditionBoyFunctor() : BodyFlags(0), HeadFlags(0) {
    BodyFlags |= !(AbsFloat(GetPlayerActorValue(BSTSingletonImplicit<ActorValue>::QInstance().LeftAttackCondition)) > real_38d1b717) ? 1u : 0u;
    BodyFlags |= !(AbsFloat(GetPlayerActorValue(BSTSingletonImplicit<ActorValue>::QInstance().RightAttackCondition)) > real_38d1b717) ? 2u : 0u;
    BodyFlags |= !(AbsFloat(GetPlayerActorValue(BSTSingletonImplicit<ActorValue>::QInstance().LeftMobilityCondition)) > real_38d1b717) ? 4u : 0u;
    BodyFlags |= !(AbsFloat(GetPlayerActorValue(BSTSingletonImplicit<ActorValue>::QInstance().RightMobilityCondition)) > real_38d1b717) ? 8u : 0u;

    bool hasAddiction = false;
    bool hasDisease = false;

    ActiveEffectList* effectList = pPlayer_2->GetActiveEffectList();
    if (effectList) {
        effectList->ucIterating++;
        ActiveEffectList::Iterator it = effectList->QBegin();
        ActiveEffectList::Iterator end = effectList->QEnd();
        for (; it != end; ++it) {
            if ((*it).pPtr && (*it).pPtr->IsActive() && !(*it).pPtr->QEffectSetting()->IsHiddenInUI()) {
                ConditionBoySpellVisitor(hasAddiction, hasDisease)((*it).pPtr->pSpell);
            }
            if (hasAddiction && hasDisease) {
                break;
            }
        }
        effectList->ucIterating--;
    }

    HeadFlags |= (BodyFlags != 0 ? 1u : 0u) | (hasDisease ? 4u : 0u) | (hasAddiction ? 2u : 0u);
    HeadFlags |= ShowConditionBoyIrradiated() ? 8 : 0;
    HeadFlags |= !(AbsFloat(GetPlayerActorValue(BSTSingletonImplicit<ActorValue>::QInstance().PerceptionCondition)) > real_38d1b717) ? 0x10u : 0u;
}

static inline bool ShowConditionBoyIrradiated() {
    PlayerCharacter* player = pPlayer_2;
    float threshold = fLethalRads.uValue.f;
    return GetPlayerActorValue(player, *BSTSingletonImplicit<ActorValue>::QInstance().Rads) >= threshold * 0.6f;
}

}
