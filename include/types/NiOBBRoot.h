// NiOBBRoot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"

class NiAVObject;
class NiOBBNode;
class NiPick;
class NiPoint3;
class NiTransform;

class NiOBBRoot
{
public:
    virtual ~NiOBBRoot();
    virtual bool TestCollision(NiOBBRoot *, NiAVObject *, NiAVObject *, int, int);
    virtual int FindCollisions(NiOBBRoot *, NiAVObject *, NiAVObject *, NiAVObject *, NiAVObject *, int, int, bool &);
    virtual int FindIntersections(const NiPoint3 &, const NiPoint3 &, NiPick &, bool &, NiAVObject *, unsigned int);
    float GetDeltaTime() const;
    const NiPoint3 &GetVelocity() const;
    void Transform(const NiTransform &);

    float m_fDeltaTime;   // 0x8
    NiOBBNode *m_pTree;   // 0x10
    bool m_bTransformChanged;   // 0x18
    NiPoint3 m_velocity;   // 0x1c
    NiTransform m_xform;   // 0x30
    unsigned int m_uiChangeStamp;   // 0x70
};   // 0x80
