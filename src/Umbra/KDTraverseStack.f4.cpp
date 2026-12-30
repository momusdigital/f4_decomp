// Functions of Umbra/KDTraverseStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142910860
struct TreeTraverseStackEntry {
    int32_t nodeIndex;
    uint32_t pad04;
    uint64_t field08;
    uint8_t field10;
    uint8_t nodeFlags;
    uint16_t pad12;
    int32_t childKind;
    int32_t distVal;
    uint64_t field1C;
};

struct TreeTraverser;

extern "C" {
    int32_t Umbra_KDTree_rank(TreeTraverser* self, int32_t nodeIndex);
}

struct TreeTraverser {
    uint64_t field00;
    uint32_t* bitArray;
    uint64_t fields10[4];
    int32_t stackTop;
    uint32_t pad34;
    uint64_t field38;
    TreeTraverseStackEntry stack[64];

    void PushChildren(int32_t mask, int32_t unusedParam, bool swapOrder, int32_t leftDist, int32_t rightDist);
};

// src: reasoned name 0x142910860
void TreeTraverser::PushChildren(int32_t mask, int32_t unusedParam, bool swapOrder, int32_t leftDist, int32_t rightDist) {
    (void)unusedParam;
    int32_t both = (mask == 3) ? 1 : 0;
    int32_t order = (swapOrder ? 1 : 0) & both;
    int32_t rightChild = Umbra_KDTree_rank(this, stack[stackTop].nodeIndex) << 1;
    if (mask & 2) {
        int32_t idx = stackTop + ((order ^ 1) & both);
        stack[idx].nodeIndex = rightChild;
        stack[idx].nodeFlags = (uint8_t)((bitArray[(int64_t)(rightChild * 2) >> 5] >> ((rightChild & 15) * 2)) & 3);
        stack[idx].childKind = 2;
        stack[idx].distVal = rightDist;
    }
    if (mask & 1) {
        int32_t leftChild = rightChild - 1;
        int32_t idx = stackTop + order;
        stack[idx].nodeIndex = leftChild;
        stack[idx].nodeFlags = (uint8_t)((bitArray[(int64_t)(leftChild * 2) >> 5] >> ((leftChild & 15) * 2)) & 3);
        stack[idx].childKind = 1;
        stack[idx].distVal = leftDist;
    }
    stackTop += both;
}
