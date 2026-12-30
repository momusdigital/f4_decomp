#pragma once
#include "f4_common.h"

class IPathFollowerState {
public:
    // src: PC_PDB_2019
    enum PATH_FOLLOWER_STATE_RESULT
    {
        PATH_FOLLOWER_STATE_RESULT_CONTINUE,
        PATH_FOLLOWER_STATE_RESULT_DONE,
    };

  virtual ~IPathFollowerState();
};
