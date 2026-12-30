// Functions of game/ai/movement/StaticAvoidNodeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140f4e4b0  bscore/bstarrayalg.h:197
struct StaticAvoidNode {
    float x, y, z;
    unsigned fRadius;
    unsigned uiFlags;
};

struct AvoidPointList {
    StaticAvoidNode* data;
    unsigned capacity;
    unsigned allocationState;
    unsigned size;
};

int Find_StaticAvoidNode(const AvoidPointList& arArray, const StaticAvoidNode& arValue, unsigned aiStartIndex, const float& arFunctor) {
    int found = -1;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == -1; ++i) {
        const StaticAvoidNode& point = arArray.data[i];
        if (point.uiFlags == arValue.uiFlags) {
            float dx = arValue.x - point.x;
            float dy = arValue.y - point.y;
            float dz = arValue.z - point.z;
            if (dx * dx + dy * dy + dz * dz < arFunctor)
                found = i;
        }
    }
    return found;
}
