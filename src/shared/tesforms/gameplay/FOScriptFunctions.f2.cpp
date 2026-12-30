// Functions of shared/tesforms/gameplay/FOScriptFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

class Actor;
// @f4 0x1404c6c00  game/ai/combat/CombatUtilities.h:143
float CombatUtilities_CalculateMeleeDistanceSquared(void* aA);
float CombatUtilities_GetAttackerTargetExtents_Actor(void* aA, void* aB);

// The positive square root of the difference between the two measures.
// src: reasoned name
float CombatUtilities_CalculateMeleeRange(void* apAttacker, void* apTarget)
{
    float first = CombatUtilities_CalculateMeleeDistanceSquared(apAttacker);
    float second = CombatUtilities_GetAttackerTargetExtents_Actor(apAttacker, apTarget);
    float root = sqrtf(first - second);
    float result = 0.0f;
    if (root > 0.0f)
        result = root;
    return result;
}
