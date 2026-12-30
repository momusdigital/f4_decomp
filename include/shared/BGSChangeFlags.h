#pragma once
#include "f4_common.h"

// Which parts of a form changed.  src: modding community (Buffout 4 PDB)
class TESForm;
struct BGSChangeFlags {
    uint32_t flags;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckFlags(int) const;
    void AddFlags(int);
    void RemoveFlags(int);
    static const char *GetFlagName(int, unsigned int, bool);
    bool ReduceToForcedChanges(TESForm *);
    static BGSChangeFlags GetUnrevertibleChanges(BGSChangeFlags, BGSChangeFlags, unsigned int, bool);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static bool IsForcedChange(int, unsigned int, unsigned int);
};
