// BSLookAtCapturePoseModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkbBehaviorGraph;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNode;

class BSLookAtCapturePoseModifier : public hkbModifier
{
public:
    virtual ~BSLookAtCapturePoseModifier();
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);

    int m_capturePoseEventId;   // 0x58
    hkBool m_capturePoseOnActivate;   // 0x5c
    hkBool m_capturePose;   // 0x5d
};   // 0x60
