#include "f4_common.h"
#include "NiPoint3.h"

extern const float DEG_90_CombatUtilities;

class CombatUtilities {
public:
    static float CalculateMovementAngle(const NiPoint3& origin, const NiPoint3& from, const NiPoint3& to);
    static bool CheckMovementAngle(float angle, float maxAngle);
    static bool CheckMovementAngle(const NiPoint3& origin, const NiPoint3& from,
                                   const NiPoint3& to, float maxAngle);
};

// src: PC_PDB_2019 0x1410b8720
bool CombatUtilities::CheckMovementAngle(const NiPoint3& origin, const NiPoint3& from,
                                        const NiPoint3& to, float maxAngle) {
    return CheckMovementAngle(CalculateMovementAngle(origin, from, to), maxAngle);
}

inline bool CombatUtilities::CheckMovementAngle(float angle, float maxAngle) {
    bool isWithinAngle;
    if (!(angle > DEG_90_CombatUtilities))
        isWithinAngle = maxAngle > angle;
    else
        isWithinAngle = angle > 3.14159265358979323846f - maxAngle;
    return isWithinAngle;
}
