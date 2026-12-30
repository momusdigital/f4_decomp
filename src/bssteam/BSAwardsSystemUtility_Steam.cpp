// Functions of bssteam/BSAwardsSystemUtility_Steam in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141481640  bssteam/BSAwardsSystemUtility_Steam.cpp:17
namespace ns_BSAwardsSystemUtility_QInstance {
extern int S1_BSAwardsSystemUtility_Steam;
extern unsigned char stawardsSystemUtility[];
void BSSteamAwardsSystemUtility_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility();

void* BSAwardsSystemUtility_QInstance()
{
    if ((S1_BSAwardsSystemUtility_Steam & 1) == 0)
    {
        S1_BSAwardsSystemUtility_Steam = S1_BSAwardsSystemUtility_Steam | 1;
        BSSteamAwardsSystemUtility_ctor(stawardsSystemUtility);
        atexit_atonexit(atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility);
    }
    return stawardsSystemUtility;
}
}   // namespace ns_BSAwardsSystemUtility_QInstance

// @f4 0x142bfbe70
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stawardsSystemUtility;
void BSAwardsSystemUtility_dtor(void *object);

void atexit_BSAwardsSystemUtility_QInstance_stawardsSystemUtility() { BSAwardsSystemUtility_dtor(&stawardsSystemUtility); }
