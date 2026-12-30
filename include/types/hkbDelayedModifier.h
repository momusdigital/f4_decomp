// hkbDelayedModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifierWrapper.h"

class hkReferencedObject;
class hkbContext;
class hkbGeneratorOutput;

class hkbDelayedModifier : public hkbModifierWrapper
{
public:
    virtual ~hkbDelayedModifier();
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject *createInternalState();
    bool isChildActive() const;

    float m_delaySeconds;   // 0x60
    float m_durationSeconds;   // 0x64
    float m_secondsElapsed;   // 0x68
    hkBool m_isActive;   // 0x6c
};   // 0x70
