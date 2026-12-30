// hkbManualSelectorTransitionEffect: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbTransitionEffect.h"

class hkbBehaviorGraph;
class hkbContext;
class hkbStateMachine;
class hkbTransitionEffect;

class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
    virtual ~hkbManualSelectorTransitionEffect();
    virtual void activate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual bool isDone();
    void selectCurrentTransitionEffect(const hkbContext &);

    __declspec(align(8)) uint8_t m_transitionEffects[0x10];   // hkArray<hkbTransitionEffect *,hkContainerHeapAllocator>, 0xa8
    unsigned char m_selectedIndex;   // 0xb8
    __declspec(align(8)) uint8_t m_indexSelector[0x8];   // hkRefPtr<hkbCustomIdSelector>, 0xc0
    unsigned char m_currentTransitionEffectIndex;   // 0xc8
    hkbTransitionEffect *m_currentTransitionEffect;   // 0xd0
    const hkbStateMachine *m_parentStateMachine;   // 0xd8
    const hkbBehaviorGraph *m_referenceBehavior;   // 0xe0
};   // 0xe8
