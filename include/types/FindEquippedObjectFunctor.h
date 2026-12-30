// FindEquippedObjectFunctor: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"
#include "shared/BGSObjectInstance.h"

class TESBoundObject;

class FindEquippedObjectFunctor
{
public:
    TESBoundObject *pObject;   // 0x0
    int eBodyPart;   // 0x8
    ENUM_FORM_ID eFormType;   // 0xc
    BGSObjectInstance Object;   // 0x10
};   // 0x20
