#pragma once
#include "f4_common.h"

struct PipboyValue {
  void *methods;
  char valueState[16];

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetId() const;
    void ClearDirtyToCompanion();
    void SetDirty();
    void SetDirtyToGame();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDirtyToCompanion();
};
