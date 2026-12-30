// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14077d800  bspathfinding/astarsearch.h:610
unsigned char BSTBTreePolicy_GetAtImpl_ParentSpaceNode(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_ParentSpaceNode(__int64);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(__int64, __int64, __int64);

int AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(__int64 value, __int64 aiKey, float afCost, __int64 arHelper, __int64 arpRetNode)
{
    __int64 value3;
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 value4;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value5;
    __int64 ptr6;
    __int64 value6;
    value3 = value + 80;
    if (BSTBTreePolicy_GetAtImpl_ParentSpaceNode(value3, (__int64)&aiKey, arpRetNode) != 0) {
        ptr = *(__int64*)arpRetNode;
        if (!(afCost < *(float*)ptr)) {
            result = 2;
            goto done;
        }
        ptr2 = *(__int64*)(ptr + 0x48);
        if (ptr2 != 0) {
            *(__int64*)ptr2 = *(__int64*)(ptr + 0x50);
        }
        ptr3 = *(__int64*)(ptr + 0x50);
        if (ptr3 != 0) {
            *(__int64*)(ptr3 + 0x48) = *(__int64*)(ptr + 0x48);
        }
        *(__int64*)(ptr + 0x48) = 0;
        *(__int64*)(ptr + 0x50) = 0;
        *(float*)*(__int64*)arpRetNode = afCost;
        result = (unsigned int)0 + 1;
        goto done;
    }
    value4 = *(__int64*)arHelper;
    ptr4 = *(__int64*)(arHelper + 8);
    ptr5 = BSTObjectArena_Reserve_ParentSpaceNode(value4);
    if (ptr5 != 0) {
        *(__int64*)ptr5 = 0;
        *(__int64*)(ptr5 + 8) = *(__int64*)ptr4;
        *(__int64*)(ptr5 + 0x10) = *(__int64*)(ptr4 + 8);
        value5 = *(__int64*)(ptr4 + 0x10);
        *(__int64*)(ptr5 + 0x38) = 0;
        *(__int64*)(ptr5 + 0x40) = 0;
        *(__int64*)(ptr5 + 0x48) = 0;
        *(__int64*)(ptr5 + 0x50) = 0;
        *(__int64*)(ptr5 + 0x18) = value5;
    } else {
        ptr5 = 0;
    }
    *(__int64*)arpRetNode = ptr5;
    *(__int64*)(ptr5 + 0x38) = aiKey;
    ptr6 = *(__int64*)arpRetNode;
    value6 = value3;
    *(float*)ptr6 = afCost;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(value6, (__int64)&aiKey, arpRetNode);
    result = 0;
    done:
    return result;
}

// @f4 0x14077f100  bspathfinding/astarsearch.h:521
struct Node {
    float f00;
    float f04;
    uint8_t pad08[0x38];
    Node* parent;
    Node** prev;
    Node* next;
};

struct SmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Node** heapData;
        Node* inlineData;
    };
    uint32_t size;

    Node** Data() {
        return (capacityFlags & 0x80000000u) ? &inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            size = 0;
        }
    }
};

struct SearchCtx {
    virtual void V0() = 0;
    virtual void GetNeighbors(Node* n, SmallArray* out) = 0;
    virtual bool IsGoal(Node* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    Node* buckets[20];
    Node* bestNode;
    Node* curNode;
    uint8_t pad120[0x18];
    SmallArray arr;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(void* ctx, Node* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool SearchCtx::AdvanceSearch() {
    if (IsGoal(curNode)) {
        bestNode = curNode;
        curNode = 0;
        return true;
    }
    arr.Clear();
    GetNeighbors(curNode, &arr);
    for (uint32_t i = 0; i < arr.size; ++i) {
        Node* n = arr.Data()[i];
        float f0 = n->f00;
        float f1 = n->f04;
        if (n->prev) {
            *n->prev = n->next;
        }
        if (n->next) {
            n->next->prev = n->prev;
        }
        n->prev = 0;
        n->next = 0;
        Node* cur = curNode;
        if (cur->f00 > f0) {
            n->f00 = cur->f00;
        }
        cur = curNode;
        if (cur->parent == n) {
            curNode = 0;
            break;
        }
        n->parent = cur;
        AStarQueue_ParentSpaceNode_TeleportLink_AddNode(bucketState68, n);
        if (f1 < bestNode->f04) {
            bestNode = n;
        }
    }
    Node* next = 0;
    uint32_t i = 0;
    Node** b = buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->next) {
                next->next->prev = b;
                *b = (*b)->next;
            } else {
                *b = 0;
            }
            next->prev = 0;
            next->next = 0;
            break;
        }
    }
    curNode = next;
    return false;
}
