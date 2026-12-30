// BSMultiBoundCapsule: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSMultiBoundShape.h"

class NiCloningProcess;
class NiObject;
class NiPoint3;
class BSMultiBoundCapsule : public BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundCapsule();

    NiPoint3 PointA;   // 0x18
    NiPoint3 PointB;   // 0x24
    float Radius;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMultiBoundCapsule *, NiCloningProcess &);
    static NiObject *CreateObject();
    const NiPoint3 &QPointA() const;
    const NiPoint3 &QPointB() const;
    float QRadius() const;
    void SetPointA(const NiPoint3 &);
    void SetPointB(const NiPoint3 &);
    void SetRadius(float);
};   // 0x38
