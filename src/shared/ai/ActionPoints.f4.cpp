// Functions of shared/ai/ActionPoints in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include "types/VATSCameraContext.h"
#include "types/Projectile.h"
#include "types/BSLight.h"
#include "types/WeaponFiredEvent.h"
#include "types/ProjectileBeginUpdateEvent.h"
#include "types/TESDeathEvent.h"
#include "types/VATS.h"

// @f4 0x140699380  shared/ai/ActionPoints.cpp:167
class PlayerCharacter : public Actor
{
public:
    static bool IsGodMode();
};


class VATSCommand;
class TESIdleForm;
struct TESHitEvent;


class BGSEntryPoint
{
public:
    enum ENTRY_POINT : int {};
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fActionPointsPowerAttackMult;
extern SettingT<GameSettingCollection> fActionPointsVATSMeleeMult;
extern SettingT<GameSettingCollection> fActionPointsRunAndGunMult;

class ActionPoints
{
public:
    enum Action : int {};
    static float AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack);
};

// src: PC_PDB_2019 0x140699380
float ActionPoints::AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack)
{
    float freloadAdjust;
    float fResult = afBaseActionPoints;
    if (PlayerCharacter::IsGodMode())
        fResult = 0.0f;
    else
    {
        switch (aeAction)
        {
        case static_cast<Action>(5):
            if (abVATS)
            {
                freloadAdjust = 1.0f;
                // Q14: named attacker temporaries; the ternary inline in the call does not match
                const NiPointer<Actor>& rspAttacker = BSTSingletonSDMBase_pinstanceS_VATS->spVATSAttacker;
                Actor* pAttacker = rspAttacker ? rspAttacker : NiPointer<Actor>(pPlayer);
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x75), pAttacker, &freloadAdjust);
                fResult = freloadAdjust * fResult;
            }
            break;
        case static_cast<Action>(0):
        case static_cast<Action>(1):
        case static_cast<Action>(2):
            if (abSpecialAttack)
                fResult = fActionPointsPowerAttackMult.Float() * fResult;
            if (abVATS)
                fResult *= fActionPointsVATSMeleeMult.Float();
            break;
        }

        if (!abVATS)
            fResult *= fActionPointsRunAndGunMult.Float();
    }
    return fResult;
}

// @f4 0x142bb7ba0
// src: PC_PDB_2019 0x142a54d60: fActionPointsAttackMagic. One definition, two functions: its dynamic initializer 0x142a54d60 and its atexit
// destructor 0x142bb7ba0.
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);

// @f4 0x142bb7be0
// src: PC_PDB_2019 0x142a54dd0: fActionPointsAttackOneHandMelee. One definition, two functions: its dynamic initializer 0x142a54dd0 and its atexit
// destructor 0x142bb7be0.
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);

// @f4 0x142bb7c20
// src: PC_PDB_2019 0x142a54e40: fActionPointsAttackRanged. One definition, two functions: its dynamic initializer 0x142a54e40 and its atexit
// destructor 0x142bb7c20.
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);

// @f4 0x142bb7c60
// src: PC_PDB_2019 0x142a54eb0: fActionPointsAttackTwoHandMelee. One definition, two functions: its dynamic initializer 0x142a54eb0 and its atexit
// destructor 0x142bb7c60.
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);

// @f4 0x142bb7ca0
// src: PC_PDB_2019 0x142a54f20: fActionPointsAttackUnarmed. One definition, two functions: its dynamic initializer 0x142a54f20 and its atexit
// destructor 0x142bb7ca0.
SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);

// @f4 0x142bb7ce0
// src: PC_PDB_2019 0x142a54f90: fActionPointsHeal. One definition, two functions: its dynamic initializer 0x142a54f90 and its atexit
// destructor 0x142bb7ce0.
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);

// @f4 0x142bb7d20
// src: PC_PDB_2019 0x142a55000: fActionPointsPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a55000 and its atexit
// destructor 0x142bb7d20.
SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);

// @f4 0x142bb7d60
// src: PC_PDB_2019 0x142a55070: fActionPointsReload. One definition, two functions: its dynamic initializer 0x142a55070 and its atexit
// destructor 0x142bb7d60.
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);

// @f4 0x142bb7da0
// src: PC_PDB_2019 0x142a550e0: fActionPointsRestoreRate. One definition, two functions: its dynamic initializer 0x142a550e0 and its atexit
// destructor 0x142bb7da0.
SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);

// @f4 0x142bb7de0
// src: PC_PDB_2019 0x142a55150: fActionPointsRunAndGunMult. One definition, two functions: its dynamic initializer 0x142a55150 and its atexit
// destructor 0x142bb7de0.
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);

// @f4 0x142bb7e20
// src: PC_PDB_2019 0x142a551c0: fActionPointsSwitchWeapon. One definition, two functions: its dynamic initializer 0x142a551c0 and its atexit
// destructor 0x142bb7e20.
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);

// @f4 0x142bb7e60
// src: PC_PDB_2019 0x142a55230: fActionPointsToggleWeaponDrawn. One definition, two functions: its dynamic initializer 0x142a55230 and its atexit
// destructor 0x142bb7e60.
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);

// @f4 0x142bb7ea0
// src: PC_PDB_2019 0x142a552a0: fActionPointsVATSMeleeMult. One definition, two functions: its dynamic initializer 0x142a552a0 and its atexit
// destructor 0x142bb7ea0.
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);
