// BGShkPhonemeController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/BShkFloatController.h"

class NiAVObject;
class hkbGeneratorOutput;

class BSFaceGenNiNode;
class BGShkPhonemeController : public BShkFloatController
{
public:
    virtual ~BGShkPhonemeController();
    virtual void Sync(const hkbGeneratorOutput &);
    virtual bool FindTarget(const char *, NiAVObject *);

    BSFixedString TargetName;   // 0x18
    unsigned short nTarget;   // 0x20
    short iTargetState;   // 0x22

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BSFaceGenNiNode *QFaceGenNiNodeTarget() const;
};   // 0x28
