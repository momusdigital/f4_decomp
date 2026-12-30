// Functions of Havok/common/base/memory/tracker/hkTrackerClassDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <limits.h>
#include <stdint.h>

// @f4 0x141ac7950  Havok/common/base/memory/tracker/hkTrackerClassDefinition.cpp:22
// A node of the singly linked list at hkTrackerTypeInit_s_initLinkedList.
struct ListNode {
    void* item;               // 00
    ListNode* next;  // 08
};
extern ListNode* hkTrackerTypeInit_s_initLinkedList;

// A visitor; slot 6 is called for every item.
struct hkMemoryTracker {
    virtual void onNewReferencedObject();
    virtual void onDeleteReferencedObject();
    virtual void onNewObject();
    virtual void onDeleteObject();
    virtual void onNewRaw();
    virtual void onDeleteRaw();
    virtual void Visit(void* item);
};

// Call `visitor` for every item of the global list.
void hkTrackerTypeInit_registerTypes(hkMemoryTracker* tracker)
{
    for (ListNode* node = hkTrackerTypeInit_s_initLinkedList; node != NULL; node = node->next)
    {
        tracker->Visit(node->item);
    }
}
