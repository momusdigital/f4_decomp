// TrespassPackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/TESPackage.h"

class TESForm;

class TrespassPackage : public TESPackage
{
public:
    virtual ~TrespassPackage();
    void ModWarning(int);
    void ModWarningTimer(float);

    float fwarningtimer;   // 0xc8
    int iwarning;   // 0xcc
    TESForm *pOwner;   // 0xd0
    int iCrimeNumber;   // 0xd8
    int iwarninglevel;   // 0xdc
    int iNumberActors;   // 0xe0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    TESForm *GetTrespassOwner();
    void SetCrimeNumber(int);
    void ModNumberActors(int);
};   // 0xe8
