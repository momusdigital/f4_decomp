// Functions of bspathfinding/MovementManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <cfloat>
#include <intrin.h>

// @f4 0x142519010  bspathfinding/movementarbitrationaverage.h:53
struct WeightedModifier {
    float fWeight;
    float Value;
};

struct WeightedModifierVisitor {
    struct VTable {
        void* reserved;
        bool (*GetFirst)(WeightedModifierVisitor* self, WeightedModifier& modifier);
        bool (*GetNext)(WeightedModifierVisitor* self, WeightedModifier& modifier);
    }* vftable;
};

bool MovementArbitrationAverage_float_Arbitrate(void* self, WeightedModifierVisitor& arVisitor, float& arRetValue)
{
    (void)self;
    WeightedModifier modifier;
    modifier.fWeight = 0.0f;
    bool result = false;
    if (arVisitor.vftable->GetFirst(&arVisitor, modifier))
    {
        float fWeight = modifier.fWeight;
        bool hasNext = true;
        while (fWeight == 0.0f)
        {
            hasNext = arVisitor.vftable->GetNext(&arVisitor, modifier);
            if (!hasNext)
                break;
            fWeight = modifier.fWeight;
        }
        if (hasNext)
        {
            arRetValue = modifier.Value;
            if (arVisitor.vftable->GetNext(&arVisitor, modifier))
            {
                do
                {
                    float weight = modifier.fWeight;
                    if (weight != 0.0f)
                    {
                        arRetValue = modifier.Value + arRetValue;
                        fWeight = fWeight + weight;
                    }
                } while (arVisitor.vftable->GetNext(&arVisitor, modifier));
            }
            if (fWeight != 0.0f)
            {
                arRetValue = arRetValue / fWeight;
                result = true;
            }
        }
    }
    return result;
}
