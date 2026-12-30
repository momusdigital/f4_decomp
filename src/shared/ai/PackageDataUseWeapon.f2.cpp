// Functions of shared/ai/PackageDataUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "shared/TESPackageData.h"
#include "shared/TESObjectWEAP.h"
#include "types/PackageTarget.h"
#include "types/PackageLocation.h"
#include "types/TESUseWeaponPackageData.h"

// @f4 0x140724420  shared/ai/PackageDataUseWeapon.cpp:167
// src: PC_PDB_2019 0x140724420
// TESUseWeaponPackageData::Compare - true when the two use-weapon package
// data sets differ.





bool TESUseWeaponPackageData::Compare(TESPackageData* apCompare)
{
	TESUseWeaponPackageData* pCompare = dynamic_cast<TESUseWeaponPackageData*>(apCompare);
	if (!pCompare)
		return true;
	if (pWeapon != pCompare->pWeapon)
		return true;
	if (pAttackTarget)
	{
		if (pAttackTarget->Compare(pCompare->pAttackTarget))
			return true;
	}
	else if (pCompare->pAttackTarget)
	{
		return true;
	}
	if (pTargetLocation)
	{
		if (pTargetLocation->Compare(pCompare->pTargetLocation))
			return true;
	}
	else if (pCompare->pTargetLocation)
	{
		return true;
	}
	if (bAlwaysHit != pCompare->bAlwaysHit)
		return true;
	if (bDoNoDamage != pCompare->bDoNoDamage)
		return true;
	if (bCrouch != pCompare->bCrouch)
		return true;
	if (bHoldFire != pCompare->bHoldFire)
		return true;
	if (bVolleyFire != pCompare->bVolleyFire)
		return true;
	if (bRepeatFire != pCompare->bRepeatFire)
		return true;
	if (sBurstCount != pCompare->sBurstCount)
		return true;
	if (sVolleyShotsMin != pCompare->sVolleyShotsMin)
		return true;
	if (sVolleyShotsMax != pCompare->sVolleyShotsMax)
		return true;
	if (fabsf(fVolleyWaitMin - pCompare->fVolleyWaitMin) > 0.01)
		return true;
	if (fabsf(fVolleyWaitMax - pCompare->fVolleyWaitMax) > 0.01)
		return true;
	else
		return false;
}
