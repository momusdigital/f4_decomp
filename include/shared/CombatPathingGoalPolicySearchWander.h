#pragma once
#include "f4_common.h"

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is CombatPathingGoalPolicySearchWander_dtor.
struct CombatPathingGoalPolicySearchWander
{
	uint64_t unk00;  // 00

	void CombatPathingGoalPolicySearchWander_dtor();
};
