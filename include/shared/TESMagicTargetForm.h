#pragma once
#include "f4_common.h"

// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESForm;
class TESMagicTargetForm {

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool CanBeMagicTarget(TESForm *);
};
