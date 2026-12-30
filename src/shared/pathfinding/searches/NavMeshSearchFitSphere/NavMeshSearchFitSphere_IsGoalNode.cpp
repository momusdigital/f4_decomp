#include "f4_common.h"
#include "fields/NavMeshSearchFitSphere.h"

class BSPathing;
class BSPathingAvoidNodeArray;
class BSPathingLocation;
class NiPoint3;
bool NavMeshSearchFitSphere_IsGoalNode(uint8_t *self,uint8_t *a1);
class BSPathing {
public:
    bool CheckSphere(::BSPathingLocation &, float, unsigned char) const;
    bool CheckSphereNoWater(::BSPathingLocation &, float, unsigned char) const;
};
class BSPathingAvoidNodeArray {
public:
    float GetCostForPoint(::NiPoint3 const &) const;
};

extern uint8_t * BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
uint8_t BSPathingLocation_ctor_BSFastNavmeshTriLocation(uint8_t *, uint8_t *);
void BSPathingLocation_dtor(uint8_t *);

bool NavMeshSearchFitSphere_IsGoalNode(uint8_t *self,uint8_t *apNode)
{
    bool v1;
    float v2;
    uint8_t loc[48];

    BSPathingLocation_ctor_BSFastNavmeshTriLocation(loc,(uint8_t *)(apNode + 8));
    v1 = false;
    if (*(uint8_t * *)&((fields::NavMeshSearchFitSphere *)self)->pAvoidNodeArray != (uint8_t *)0x0) {
        v2 = ((::BSPathingAvoidNodeArray *)(*(uint8_t * *)&((fields::NavMeshSearchFitSphere *)self)->pAvoidNodeArray))->GetCostForPoint(*(::NiPoint3 const *)(loc));
        if (0.0f < v2) goto LAB;
    }
    if (self[0x1a0] != (uint8_t)0x0) {
        v1 = ((::BSPathing *)(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS))->CheckSphere(*(::BSPathingLocation *)(loc), ((fields::NavMeshSearchFitSphere *)self)->fSphereRadius, (uint8_t)self[0x1a1]);
    }
    else {
        if ((*(uint8_t *)(*(int64_t *)(*(int64_t *)(apNode + 8) + 0x28) + 0x14 + (uint64_t)*(uint16_t *)(apNode + 0x10) * 0x18) & 4) == 0) {
            v1 = ((::BSPathing *)(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS))->CheckSphereNoWater(*(::BSPathingLocation *)(loc), ((fields::NavMeshSearchFitSphere *)self)->fSphereRadius, (uint8_t)self[0x1a1]) ;
            if (v1) {
                v1 = true;
                goto LAB;
            }
        }
        v1 = false;
    }
LAB:
    BSPathingLocation_dtor(loc);
    return v1;
}
