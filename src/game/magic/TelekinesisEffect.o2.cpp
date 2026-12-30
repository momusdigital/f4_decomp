// Functions of game/magic/TelekinesisEffect in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TelekinesisEffect
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140c890c0  game/magic/TelekinesisEffect.cpp:320
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
// The unit's float comparison mask table (the SDK declares it 16 byte aligned).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TelekinesisEffect

class hknpBSMouseSpringAction;

// hknpBSMouseSpringAction::getLocalPosition
extern const hkVector4f* hknpBSMouseSpringAction_getWorldPosition(hknpBSMouseSpringAction* action);

// The closure of the lambda TelekinesisEffect.cpp reads a spring action's position with: it captures the point to fill in.
class lambda_0804e018db01211287b2a60eebab23ea
{
public:
    int operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const;

    NiPoint3* pkPosition;   // 0x00: the captured NiPoint3, by reference
};

// Copies the spring action's local position into the captured point, scaled from Havok units to game units
// (69.99125f is the scale the executable keeps as the float constant fHk2BSScaleSC).
// src: PC_PDB_2019 0x140c890c0
int lambda_0804e018db01211287b2a60eebab23ea::operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const
{
    const hkVector4f* worldPosition = hknpBSMouseSpringAction_getWorldPosition(arSpringAction.val());
    NiPoint3* out = pkPosition;

    // Q14: each component goes through a named float; multiplied straight out of the extraction the registers differ
    hkFloat32 vx = (hkFloat32)worldPosition->getComponent(0);
    out->x = vx * 69.99125f;
    hkFloat32 vy = (hkFloat32)worldPosition->getComponent(1);
    out->y = vy * 69.99125f;
    hkFloat32 vz = (hkFloat32)worldPosition->getComponent(2);
    out->z = vz * 69.99125f;

    return 0;
}
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
