// NiObjectGarbage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject> &);
    static void Update();
    static void ClearAll(bool);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool IsEmpty();
    static unsigned int GetCount();
};   // 0x1
