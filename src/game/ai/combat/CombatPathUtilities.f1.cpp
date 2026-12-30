// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1411fd110  game/ai/combat/CombatUtilities.h:213
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3& rhs) const {
    NiPoint3 r;
    r.x = x - rhs.x;
    r.y = y - rhs.y;
    r.z = z - rhs.z;
    return r;
  }
  float SquaredLength() const { return x*x + y*y + z*z; }
};

bool CombatUtilities_CheckDistanceCloser_NiPoint3_NiPoint3_NiPoint3(NiPoint3 *arArg1,NiPoint3 *arArg2,NiPoint3 *arArg3)
{
  return (*arArg1 - *arArg3).SquaredLength() <
         (*arArg2 - *arArg3).SquaredLength();
}
