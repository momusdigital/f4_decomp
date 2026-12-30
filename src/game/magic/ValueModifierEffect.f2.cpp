// Functions of game/magic/ValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <math.h>
#include "BSTSingletonImplicit.h"

// @f4 0x140c8ac70  game/magic/ValueModifierEffect.cpp:144
namespace ns_ValueModifierEffect_ShouldModifyOnStart {
// src: RTTI (AbsorbEffect, virtual slot 27). True when the effect setting has flag bit 1, or when the target count
// from EffectItem_GetDuration is zero and ValueModifierEffect_IsZeroDurationException does not object. Real name unknown.

struct EffectSetting
{
    bool HasFlag1() const { return (flags >> 1) & 1; }

    char unk00[0x70];
    uint32_t flags;   // 70
};

int32_t EffectItem_GetDuration(void* target);

class EffectItem;
class AbsorbEffect
{
public:
    EffectSetting* ActiveEffect_QEffectSetting();   // base effect setting
    bool ValueModifierEffect_IsZeroDurationException();
    bool ValueModifierEffect_ShouldModifyOnStart();

    char unk00[0x50];
    EffectItem* target;   // 50
};

bool AbsorbEffect::ValueModifierEffect_ShouldModifyOnStart()
{
    if (!ActiveEffect_QEffectSetting()->HasFlag1()) {
        if ((float)EffectItem_GetDuration(target) != 0.0f || ValueModifierEffect_IsZeroDurationException())
            return false;
    }
    return true;
}
}   // namespace ns_ValueModifierEffect_ShouldModifyOnStart

// @f4 0x140c8ae20  game/magic/ValueModifierEffect.cpp:173
namespace ns_ValueModifierEffect_ShouldModifyOnUpdate {
// Resolves the effect's owner object.  src: traced callee
extern "C" void* ActiveEffect_QEffectSetting(void* pSelf);

// Tests the effect's secondary condition.  src: traced callee
extern "C" bool ValueModifierEffect_IsZeroDurationException(void* pSelf);

// The absorb effect object.  src: RTTI (AbsorbEffect)
struct AbsorbEffect {
    uint8_t m_pad000[0x70];
    uint32_t m_uField70;   // +0x70
    uint8_t m_pad074[8];
    float m_fField7c;      // +0x7c
};

// Tests whether the effect should be absorbed.  src: RTTI (AbsorbEffect,
// virtual slot 29)
bool ValueModifierEffect_ShouldModifyOnUpdate(AbsorbEffect* self)
{
    AbsorbEffect* pOwner = (AbsorbEffect*)ActiveEffect_QEffectSetting(self);

    uint8_t bit = (uint8_t)(pOwner->m_uField70 >> 1) & 1;
    if (bit || (self->m_fField7c == 0.0f && !ValueModifierEffect_IsZeroDurationException(self)))
        return false;

    return true;
}
}   // namespace ns_ValueModifierEffect_ShouldModifyOnUpdate

// @f4 0x140c8af50  game/magic/ValueModifierEffect.cpp:258
class ActorValueInfo;

enum ACTOR_VALUE_MODIFIER {
    AVM_PERMANENT = 0,
    AVM_TEMP = 1,
    AVM_DAMAGE = 2
};

class ActorValue {
public:
    char pad[0xd8];
    const ActorValueInfo* pHealth;
};


class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const = 0;
};

class MagicTarget {
public:
    void AdjustResistedEffects(const ActorValueInfo& arInfo);
};

class TESObjectREFR {
public:
    virtual void va_00() = 0; virtual void va_01() = 0; virtual void va_02() = 0; virtual void va_03() = 0;
    virtual void va_04() = 0; virtual void va_05() = 0; virtual void va_06() = 0; virtual void va_07() = 0;
    virtual void va_08() = 0; virtual void va_09() = 0; virtual void va_10() = 0; virtual void va_11() = 0;
    virtual void va_12() = 0; virtual void va_13() = 0; virtual void va_14() = 0; virtual void va_15() = 0;
    virtual void va_16() = 0; virtual void va_17() = 0; virtual void va_18() = 0; virtual void va_19() = 0;
    virtual void va_20() = 0; virtual void va_21() = 0; virtual void va_22() = 0; virtual void va_23() = 0;
    virtual void va_24() = 0; virtual void va_25() = 0; virtual void va_26() = 0; virtual void va_27() = 0;
    virtual void va_28() = 0; virtual void va_29() = 0; virtual void va_30() = 0; virtual void va_31() = 0;
    virtual void va_32() = 0; virtual void va_33() = 0; virtual void va_34() = 0; virtual void va_35() = 0;
    virtual void va_36() = 0; virtual void va_37() = 0; virtual void va_38() = 0; virtual void va_39() = 0;
    virtual void va_40() = 0; virtual void va_41() = 0; virtual void va_42() = 0; virtual void va_43() = 0;
    virtual void va_44() = 0; virtual void va_45() = 0; virtual void va_46() = 0; virtual void va_47() = 0;
    virtual void va_48() = 0; virtual void va_49() = 0; virtual void va_50() = 0; virtual void va_51() = 0;
    virtual void va_52() = 0; virtual void va_53() = 0; virtual void va_54() = 0; virtual void va_55() = 0;
    virtual void va_56() = 0; virtual void va_57() = 0; virtual void va_58() = 0; virtual void va_59() = 0;
    virtual void va_60() = 0; virtual void va_61() = 0; virtual void va_62() = 0; virtual void va_63() = 0;
    virtual void va_64() = 0; virtual void va_65() = 0; virtual void va_66() = 0; virtual void va_67() = 0;
    virtual void va_68() = 0; virtual void va_69() = 0; virtual void va_70() = 0; virtual void va_71() = 0;
    virtual void va_72() = 0; virtual void va_73() = 0; virtual void va_74() = 0; virtual void va_75() = 0;
    virtual void va_76() = 0; virtual void va_77() = 0; virtual void va_78() = 0; virtual void va_79() = 0;
    virtual void va_80() = 0; virtual void va_81() = 0; virtual void va_82() = 0; virtual void va_83() = 0;
    virtual void va_84() = 0; virtual void va_85() = 0; virtual void va_86() = 0; virtual void va_87() = 0;
    virtual void va_88() = 0; virtual void va_89() = 0; virtual void va_90() = 0; virtual void va_91() = 0;
    virtual void va_92() = 0; virtual void va_93() = 0; virtual void va_94() = 0; virtual void va_95() = 0;
    virtual void va_96() = 0; virtual void va_97() = 0; virtual void va_98() = 0; virtual void va_99() = 0;
    virtual void va_100() = 0; virtual void va_101() = 0; virtual void va_102() = 0; virtual void va_103() = 0;
    virtual void va_104() = 0; virtual void va_105() = 0; virtual void va_106() = 0; virtual void va_107() = 0;
    virtual void va_108() = 0; virtual void va_109() = 0; virtual void va_110() = 0; virtual void va_111() = 0;
    virtual void va_112() = 0; virtual void va_113() = 0; virtual void va_114() = 0; virtual void va_115() = 0;
    virtual void va_116() = 0; virtual void va_117() = 0; virtual void va_118() = 0; virtual void va_119() = 0;
    virtual void va_120() = 0; virtual void va_121() = 0; virtual void va_122() = 0; virtual void va_123() = 0;
    virtual void va_124() = 0; virtual void va_125() = 0; virtual void va_126() = 0; virtual void va_127() = 0;
    virtual void va_128() = 0; virtual void va_129() = 0; virtual void va_130() = 0; virtual void va_131() = 0;
    virtual void va_132() = 0; virtual void va_133() = 0; virtual void va_134() = 0; virtual void va_135() = 0;
    virtual void va_136() = 0; virtual void va_137() = 0; virtual void va_138() = 0; virtual void va_139() = 0;
    virtual void va_140() = 0; virtual void va_141() = 0; virtual void va_142() = 0; virtual void va_143() = 0;
    virtual void va_144() = 0; virtual void va_145() = 0; virtual void va_146() = 0; virtual void va_147() = 0;
    virtual void va_148() = 0; virtual void va_149() = 0; virtual void va_150() = 0; virtual void va_151() = 0;
    virtual void va_152() = 0; virtual void va_153() = 0; virtual void va_154() = 0; virtual void va_155() = 0;
    virtual void va_156() = 0; virtual void va_157() = 0; virtual void va_158() = 0; virtual void va_159() = 0;
    virtual void va_160() = 0; virtual void va_161() = 0; virtual void va_162() = 0; virtual void va_163() = 0;
    virtual void va_164() = 0; virtual void va_165() = 0; virtual void va_166() = 0; virtual void va_167() = 0;
    virtual void va_168() = 0; virtual void va_169() = 0; virtual void va_170() = 0; virtual void va_171() = 0;
    virtual void va_172() = 0; virtual void va_173() = 0; virtual void va_174() = 0; virtual void va_175() = 0;
    virtual void va_176() = 0; virtual void va_177() = 0; virtual void va_178() = 0; virtual void va_179() = 0;
    virtual void va_180() = 0; virtual void va_181() = 0; virtual void va_182() = 0; virtual void va_183() = 0;
    virtual void va_184() = 0; virtual void va_185() = 0; virtual void va_186() = 0; virtual void va_187() = 0;
    virtual void va_188() = 0; virtual void va_189() = 0; virtual void va_190() = 0; virtual void va_191() = 0;
    virtual bool IsDead(bool abNotEssential) const = 0;
    char pad_08[0x50];

    float GetHealth() const;
};

class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    char pad_60[0xb0];
    MagicTarget kMagicTarget;

    void ModActorValue(ACTOR_VALUE_MODIFIER aeMod, const ActorValueInfo& arInfo, float afValue, Actor* apSource);
};

class ValueModifierEffect {
public:
    virtual void vv_00() = 0; virtual void vv_01() = 0; virtual void vv_02() = 0; virtual void vv_03() = 0;
    virtual void vv_04() = 0; virtual void vv_05() = 0; virtual void vv_06() = 0; virtual void vv_07() = 0;
    virtual void vv_08() = 0; virtual void vv_09() = 0; virtual void vv_10() = 0; virtual void vv_11() = 0;
    virtual void vv_12() = 0; virtual void vv_13() = 0; virtual void vv_14() = 0; virtual void vv_15() = 0;
    virtual void vv_16() = 0; virtual void vv_17() = 0; virtual void vv_18() = 0; virtual void vv_19() = 0;
    virtual void vv_20() = 0; virtual void vv_21() = 0; virtual void vv_22() = 0; virtual void vv_23() = 0;
    virtual void vv_24() = 0; virtual void vv_25() = 0; virtual void vv_26() = 0; virtual void vv_27() = 0;
    virtual void vv_28() = 0; virtual void vv_29() = 0; virtual void vv_30() = 0; virtual void vv_31() = 0;
    virtual void vv_32() = 0;
    virtual void ModifyActorValue(Actor* apTarget, float afValue, Actor* apCaster) = 0;
    char pad_08[0x90];
    const ActorValueInfo* pWhichActorValue;

protected:
    float CheckAdjustNoNegativeMagnitude(float afValue, Actor* apTarget);
    virtual void ModifyOnFinish(Actor* apCaster, Actor* apTarget, float afMagnitude);
};

// src: PC_PDB_2019 0x140c8af50
void ValueModifierEffect::ModifyOnFinish(Actor* apCaster, Actor* apTarget, float afMagnitude) {
    if (!apTarget) {
        return;
    }

    if (afMagnitude > 0.0f) {
        float fAdj = CheckAdjustNoNegativeMagnitude(-afMagnitude, apTarget);
        float fDiff = fAdj + afMagnitude;
        if (pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pHealth) {
            if (!(apTarget->GetHealth() + fDiff > afMagnitude + 1.0f)) {
                fDiff += 1.0f;
            }
        }
        if (fDiff != 0.0f) {
            apTarget->ModActorValue(AVM_DAMAGE, *pWhichActorValue, fDiff, apCaster);
        }
    }

    ModifyActorValue(apTarget, -afMagnitude, nullptr);
    apTarget->kMagicTarget.AdjustResistedEffects(*pWhichActorValue);

    if (apTarget->IsDead(false)) {
        const ActorValueInfo* pHealth = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
        if (pHealth == pWhichActorValue) {
            const ActorValueInfo* pHealthAV = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
            float fHealth = apTarget->GetActorValue(*pHealthAV);
            if (fHealth > 0.0f) {
                const ActorValueInfo* pHealthAV2 = BSTSingletonImplicit<ActorValue>::QInstance().pHealth;
                apTarget->ModActorValue(AVM_DAMAGE, *pHealthAV2, -fHealth, nullptr);
            }
        }
    }
}

// @f4 0x140c8b680  game/magic/ValueModifierEffect.cpp:221
// addr: 0x140c8b680
// src: PC_PDB_2019 0x140c8b680
// src: public symbol name, PC_PDB_2019 0x140c8b680
// ValueModifierEffect::GetCustomSkillUseMagnitudeMultiplier

class LocalActiveEffect
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual bool IsCustomSkillUse();

    // ActiveEffect::GetMagnitude
    float ActiveEffect_GetMagnitude() const;

    char pad08[0x90];
};

class LocalValueModifierEffect : public LocalActiveEffect
{
public:
    const void* pWhichActorValue;
    float fLastAVDelta;

    float ValueModifierEffect_GetCustomSkillUseMagnitudeMultiplier(float afSecondsElapsed);
};

static inline float ClampF(float v, float lo, float hi)
{
    if (v > hi)
        return hi;
    if (v >= lo)
        return v;
    return lo;
}

float LocalValueModifierEffect::ValueModifierEffect_GetCustomSkillUseMagnitudeMultiplier(float afSecondsElapsed)
{
    float result = 0.0f;
    if (fLastAVDelta != 0.0f)
    {
        float magnitude = ActiveEffect_GetMagnitude();
        if (IsCustomSkillUse())
            magnitude *= afSecondsElapsed;

        if (magnitude != 0.0f)
            result = ClampF(fabsf(fLastAVDelta / magnitude), 0.0f, 1.0f);
        else
            result = 1.0f;
    }
    return result;
}
