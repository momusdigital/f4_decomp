// Stars: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/SkyObject.h"

class NiNode;
class Sky;

class Stars : public SkyObject
{
public:
    virtual ~Stars();
    void Init(NiNode *);
    virtual void Update(Sky *, float);
    void LoadGeometry(const char *);

    NiPointer<NiNode> spStars;   // 0x10
    float fAlpha;   // 0x18

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UnloadGeometry();
    float GetVisibility();
};   // 0x20
