#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "ActorValue.h"
#include "BSTSingletonImplicit.h"

class ActorValueInfo;
class EffectItem;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace MagicSystem
{
    enum CastingType
    {
        kConstantEffect = 0,
        kFireAndForget = 1
    };

    enum Delivery
    {
        kSelf = 0,
        kTouch = 1
    };
}

namespace EffectArchetypes
{
    enum ArchetypeID
    {
        kValueModifier = 0
    };
}

template <>
class BSTArray<EffectItem*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(EffectItem* const* apCurrent) : pCurrent(apCurrent) {}

        EffectItem* operator*() const { return *pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        bool operator!=(const const_iterator& aRHS) const { return pCurrent != aRHS.pCurrent; }

    private:
        EffectItem* const* pCurrent;
    };

    __forceinline const_iterator begin() const
    {
        EffectItem* const* first = 0;
        if (size)
            first = static_cast<EffectItem* const*>(data);
        return const_iterator(first);
    }

    __forceinline const_iterator end() const
    {
        EffectItem* const* last;
        if (!size)
            last = 0;
        else
            last = static_cast<EffectItem* const*>(data) + size;
        return const_iterator(last);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& aFunctor) const
    {
        for (EffectItem* pItem : *this)
        {
            if (aFunctor(pItem) == BSContainer::kStop)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

class MagicItem : public TESForm
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual MagicSystem::CastingType GetCastingType() const;   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual MagicSystem::Delivery GetDelivery() const;   // slot 107 (+0x358)

    unsigned char pad_020[0x98 - 0x20];
    BSTArray<EffectItem*, BSTArrayHeapAllocator> listOfEffects;
};

class EnchantmentItem : public MagicItem
{
};




class EffectSetting : public TESForm
{
public:
    struct EffectSettingData
    {
        unsigned int iFlags;
        unsigned char pad_004[0x60 - 0x4];
        EffectArchetypes::ArchetypeID eArchetype;
        ActorValueInfo* pPrimaryAV;
    };

    const ActorValueInfo* QPrimaryAV() const { return data.pPrimaryAV; }

    unsigned char pad_020[0x70 - 0x20];
    EffectSettingData data;
};

class EffectItem
{
public:
    int GetDuration() const;
    float GetMagnitude() const;

    unsigned char data[0x10];
    EffectSetting* pEffectSetting;
};

struct AddEffectMagnitude
{
    float& fTotal;

    BSContainer::ForEachResult operator()(EffectItem* pEffect) const
    {
        if (pEffect && pEffect->pEffectSetting->data.eArchetype == EffectArchetypes::kValueModifier && ((unsigned char)(pEffect->pEffectSetting->data.iFlags >> 2) & 1))
        {
            if (pEffect->pEffectSetting->QPrimaryAV() == ActorValue::QInstance().pHEALTH || pEffect->pEffectSetting->QPrimaryAV() == ActorValue::QInstance().pRADS)
            {
                int iDuration = pEffect->GetDuration();
                fTotal += pEffect->GetMagnitude() * (float)(iDuration > 1 ? iDuration : 1);
            }
        }
        return BSContainer::kContinue;
    }
};

struct lambda_a2ad2d38d737966876fc69c69aeaa0d5
{
    float& fTotal;

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const;
};

// src: PC_PDB_2019 0x140fc1ed0
BSContainer::ForEachResult lambda_a2ad2d38d737966876fc69c69aeaa0d5::operator()(EnchantmentItem* apEnchantment) const
{
    if (apEnchantment && apEnchantment->GetCastingType() == MagicSystem::kFireAndForget && apEnchantment->GetDelivery() == MagicSystem::kTouch)
    {
        AddEffectMagnitude AddEffect = { fTotal };
        apEnchantment->listOfEffects.ForEach(AddEffect);
    }
    return BSContainer::kContinue;
}
