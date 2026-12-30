// BShkNonTransformController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class NiAVObject;
class hkStringPtr;
class hkbGeneratorOutput;

class BShkNonTransformController
{
public:
    virtual ~BShkNonTransformController();
    virtual void Init();
    virtual void Sync(const hkbGeneratorOutput &);
    virtual bool FindTarget(const char *, NiAVObject *);
    static BShkNonTransformController *Create(const hkStringPtr &, unsigned int, NiAVObject *);

    unsigned int uiSource;   // 0x8
    NiPointer<NiRefObject> spTarget;   // 0x10
};   // 0x18
