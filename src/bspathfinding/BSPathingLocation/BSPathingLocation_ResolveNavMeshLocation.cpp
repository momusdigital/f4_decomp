#include "f4_common.h"
#include "types/hkbCharacter.h"
#include "types/hkbBehaviorGraph.h"
#include "types/hkbNode.h"
#include "types/hkbVariableBindingSet.h"

struct BSNavmeshInfo {
    uint8_t unk00[0x40];
    hkbBehaviorGraph* graph;
};
bool BSNavmesh_IsWaterTriangle(hkbVariableBindingSet* set, uint16_t index);
bool BSNavmesh_ComputeTriangleZForLocation(hkbBehaviorGraph* graph, uint16_t index, struct BSPathingLocation* ref, void* value);
void BSNavmeshInfo_GetNavMesh(BSNavmeshInfo* bindings, hkbVariableBindingSet** out);

struct BSPathingLocation {
    bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter();
    bool BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(void* unused);

    uint64_t unk00;
    uint64_t value;
    BSNavmeshInfo* bindings;
    uint64_t pNavMeshes;
    uint64_t spCell;
    uint16_t usTriangle;

    hkbBehaviorGraph* GetGraph() const { return bindings->graph; }
};

// True when the reference's variable can be bound.
bool BSPathingLocation::BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(void* arFilter) {
    if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter()) {
        return false;
    }
    if (!bindings || !bindings->graph) {
        return false;
    }
    if (usTriangle == 0xffff) {
        return false;
    }
    hkbVariableBindingSet* set;
    BSNavmeshInfo_GetNavMesh(bindings, &set);
    if ((set && BSNavmesh_IsWaterTriangle(set, usTriangle)) || BSNavmesh_ComputeTriangleZForLocation(GetGraph(), usTriangle, this, &value)) {
        return true;
    }
    return false;
}
