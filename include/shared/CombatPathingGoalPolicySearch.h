#pragma once
#include "f4_common.h"

// The request's goal policy (class named from the request type in the vtable's RTTI name); its teardown is CombatPathingGoalPolicySearch_dtor.
struct CombatPathingGoalPolicySearch
{
	uint64_t unk00;  // 00

	void CombatPathingGoalPolicySearch_dtor();
};
