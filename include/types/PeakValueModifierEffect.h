// PeakValueModifierEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/ValueModifierEffect.h"

class ActiveEffect;
class Actor;
class BGSKeyword;
class EffectItem;
class MagicItem;
class PeakValueModifierEffect : public ValueModifierEffect
{
public:
    virtual ~PeakValueModifierEffect();
    virtual void ClearTargetImpl();
    virtual void OnRemove();
    virtual void EvaluateActiveStatus(float, bool);
    bool IsPeakValueMatch(PeakValueModifierEffect *);
    void FindListPosition();

    __declspec(align(8)) uint8_t spNext[0x8];   // BSTSmartPointer<ActiveEffect,BSTSmartPointerIntrusiveRefCount>, 0xa8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static ActiveEffect *Instantiate(Actor *, MagicItem *, EffectItem *);
    BGSKeyword *GetKeyword();
    bool HasMatchingKeyword(PeakValueModifierEffect *);
};   // 0xb0
