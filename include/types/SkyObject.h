// SkyObject: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"

class NiNode;
class Sky;

class SkyObject
{
public:
    virtual ~SkyObject();
    virtual NiNode *GetRoot() const;
    virtual void Update(Sky *, float);
    void InitSkyObj(NiNode *);

    NiPointer<NiNode> spRoot;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDisplayObject(bool);
};   // 0x10
