// hkbDetectCloseToGroundModifier: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hkbEventProperty.h"
#include "types/hkBool.h"
#include "types/hkbModifier.h"

class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;

class hkbDetectCloseToGroundModifier : public hkbModifier
{
public:
    virtual ~hkbDetectCloseToGroundModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual hkbNode *cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject *createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);

    hkbEventProperty m_closeToGroundEvent;   // 0x58
    float m_closeToGroundHeight;   // 0x68
    float m_raycastDistanceDown;   // 0x6c
    unsigned int m_collisionFilterInfo;   // 0x70
    short m_boneIndex;   // 0x74
    short m_animBoneIndex;   // 0x76
    hkBool m_isCloseToGround;   // 0x78
};   // 0x80
