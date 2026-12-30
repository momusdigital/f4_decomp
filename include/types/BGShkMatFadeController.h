// BGShkMatFadeController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BShkFloatController.h"

class NiAVObject;
class hkbGeneratorOutput;

class BGShkMatFadeController : public BShkFloatController
{
public:
    virtual ~BGShkMatFadeController();
    virtual void Sync(const hkbGeneratorOutput &);
    void Reset();
    NiAVObject *QAVObjectTarget() const;

    float fLastFade;   // 0x18
};   // 0x20
