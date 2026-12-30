#include "f4_common.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "Setting.h"

namespace BSContainer
{
    enum ForEachResult
    {
        kBreak = 0,
        kContinue = 1
    };
}

class EffectSetting
{
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t pMenuDispObject;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pKeywordsA;
    uint64_t unk58;
    uint64_t pFilterValidationFunction;
    uint64_t pFilterValidationItem;
    uint32_t flags;        // +0x70
    uint32_t data_fBaseCost;
    uint64_t data_pAssociatedForm;
    uint64_t data_pAssociatedSkill;
    uint64_t data_pResistVariable;
    uint64_t unk90;
    uint64_t data_pLight;
    uint64_t unkA0;
    uint64_t data_pEffectShader;
    uint64_t data_pEnchantEffect;
    uint64_t unkB8;
    uint64_t unkC0;
    float taperDuration;   // +0xC8

    bool IsDetrimental() const
    {
        return ((flags >> 2) & 1) != 0;
    }
};

class EffectItem
{
public:
    uint64_t unk00;
    uint64_t unk08;
    EffectSetting* effectSetting; // +0x10

    int GetDuration() const;
};

class ActiveEffect
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t HitEffectController_pEffect;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t spSourceNode_m_pObject;
    uint64_t pSpell;
    EffectItem* effect; // +0x50
};

namespace nsPipboyStatsData
{
    bool ShouldDisplayEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arEffect, float afDuration);
}

// uHUDActiveEffectWidget:Interface
extern "C" SettingT<INIPrefSettingCollection> nsHUDActiveEffects_uHUDActiveEffectWidget;

static inline uint32_t GetHUDActiveEffectWidgetMode()
{
    uint32_t mode = nsHUDActiveEffects_uHUDActiveEffectWidget.uValue.u;
    if (mode > 2u)
        mode = 2u;
    return mode;
}

struct PlayerActiveEffectData
{
    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spActiveEffect;
    int32_t iIcon;
    int32_t iColorGroup;

    float GetEffectDuration() const
    {
        float duration = 0.0f;
        ActiveEffect* active = spActiveEffect.pPtr;
        if (active)
        {
            EffectItem* item = active->effect;
            if (item)
            {
                EffectSetting* setting = item->effectSetting;
                float taper = (setting->flags & 0x600) == 0 ? setting->taperDuration : 0.0f;
                duration = float(item->GetDuration()) + taper;
            }
        }
        return duration;
    }

    bool CanDisplayOnPipboy() const
    {
        return nsPipboyStatsData::ShouldDisplayEffect(spActiveEffect, GetEffectDuration());
    }

    bool IsDetrimentalEffect() const
    {
        ActiveEffect* active = spActiveEffect.pPtr;
        return active && active->effect && active->effect->effectSetting && active->effect->effectSetting->IsDetrimental();
    }

    bool ShouldDisplayOnHUD() const
    {
        if (iIcon == 49)
            return false;
        switch (GetHUDActiveEffectWidgetMode())
        {
        case 1:
            return IsDetrimentalEffect();
        case 2:
            return true;
        default:
            return false;
        }
    }
};

static inline void SetIconBit(uint64_t* apGroups, const PlayerActiveEffectData& arData)
{
    int32_t bit = arData.iIcon;
    if (bit > 63)
        bit = 63;
    else if (bit < 0)
        bit = 0;

    uint64_t mask = uint64_t(1) << bit;
    int32_t group = arData.iColorGroup;
    if (group > 3)
        group = 3;
    else if (group < 0)
        group = 0;

    apGroups[group] |= mask;
}

struct lambda_f09adf5ee9c8e1133c65616dc07da57a
{
    uint64_t* pGroups;
    // src: PC_PDB_2019 0x140a0aaa0
    BSContainer::ForEachResult operator()(const PlayerActiveEffectData& arData, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140a0aaa0
BSContainer::ForEachResult lambda_f09adf5ee9c8e1133c65616dc07da57a::operator()(const PlayerActiveEffectData& arData, bool& abRemove) const
{
    int32_t icon = arData.iIcon;
    abRemove = !arData.CanDisplayOnPipboy() || icon >= 59;
    if (!abRemove && arData.ShouldDisplayOnHUD())
    {
        SetIconBit(pGroups, arData);
    }
    return BSContainer::kContinue;
}
