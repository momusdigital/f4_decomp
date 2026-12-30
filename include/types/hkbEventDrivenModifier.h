// hkbEventDrivenModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifierWrapper.h"

class hkReferencedObject;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;

class hkbEventDrivenModifier : public hkbModifierWrapper
{
public:
    virtual ~hkbEventDrivenModifier();
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    int m_activateEventId;   // 0x60
    int m_deactivateEventId;   // 0x64
    hkBool m_activeByDefault;   // 0x68
    hkBool m_isActive;   // 0x69
};   // 0x70
