#pragma once
#include "f4_common.h"

class BSFixedString;
class NiPoint3A;
class IMovementQueryPathFollowing { public:
    // src: PC_PDB_2019
    enum PATH_FOLLOWER_TURN_IN_PLACE_RESULT
    {
        TIPR_NOT_TURNING,
        TIPR_TURNING_TO_START_PATH,
        TIPR_TURNING_WHILE_ON_PATH,
        TIPR_TURNING_TO_END_PATH,
        TIPR_TURNING_TO_FACE_TARGET,
    };

private:
public: virtual ~IMovementQueryPathFollowing();

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
    bool FindPointOnPath(float, NiPoint3A &, NiPoint3A &) const;
    bool FindClosestPointOnPath(const NiPoint3A &, NiPoint3A &, NiPoint3A &) const;
};
