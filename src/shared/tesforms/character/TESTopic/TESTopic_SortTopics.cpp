#define BSSIMPLELIST_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <new>

class TESTopic : public TESForm {
public:
    static bool CompareTopics(TESTopic*, TESTopic*, bool);
    static void AddTopicToSortedList(TESTopic*, BSSimpleList<TESTopic*>*, bool);
    static void SortTopics(bool abSortByPriority, BSSimpleList<TESTopic*>* apTopicList);
};

typedef BSSimpleList<TESTopic*> TopicList;

class TESDataHandler {
public:
    enum { kTopic = 0x4e, kFormTypeCount = 0xa3 };
    unsigned char handlerState[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[kFormTypeCount];
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

template<class T, class Compare, class Allocator>
void HeapSort(BSTArray<T, Allocator>&, Compare&);

namespace {
    int QuickSortTopicCompareByPriority(TESForm*, TESForm*);
    int QuickSortTopicCompare(TESForm*, TESForm*);
}

// src: PC_PDB_2019 0x140003110
// Q14: Deallocate detached nodes inline through the engine memory manager.
__forceinline void operator delete(void* memory) {
    MemoryManager::Instance().Deallocate(memory, false);
}

// src: PC_PDB_2019 0x14061d340
// BSSimpleList<TESTopic*>::~BSSimpleList is absent from the shared declaration.
inline void BSSimpleList_TESTopic_dtor(TopicList* node) {
    while (node->m_pkNext) {
        TopicList* next = node->m_pkNext->m_pkNext;
        node->m_pkNext->m_pkNext = 0;
        TopicList* old = node->m_pkNext;
        if (old) {
            BSSimpleList_TESTopic_dtor(old);
            operator delete(old);
        }
        node->m_pkNext = next;
    }
    node->m_item = 0;
}

// src: PC_PDB_2019 0x1400030d0
inline void* operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 0, false);
}


__forceinline void AddHeadX(TopicList& list, TESTopic* const& item) {
    if (!item)
        return;
    if (list.m_item) {
        TopicList* pNode = new TopicList(list.m_item);
        pNode->m_pkNext = list.m_pkNext;
        list.m_pkNext = pNode;
        list.m_item = item;
    } else {
        list.m_item = item;
    }
}

// Retain ownership of the detached nodes until each topic has been reinserted.
struct PendingTopics {
    TopicList items;
    PendingTopics() : items(0) {}
    ~PendingTopics() { BSSimpleList_TESTopic_dtor(&items); }
};

// src: PC_PDB_2019 0x140619e70
void TESTopic::SortTopics(bool abSortByPriority, TopicList* apTopicList)
{
    if (!apTopicList) {
        if (abSortByPriority)
            HeapSort(BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[TESDataHandler::kTopic], QuickSortTopicCompareByPriority);
        else
            HeapSort(BSTSingletonSDMBase_pinstanceS_TESDataHandler->formArrays[TESDataHandler::kTopic], QuickSortTopicCompare);
        return;
    }

    // Q14: Keep the current and preceding nodes separate while moving topics to the temporary list.
    PendingTopics waiting;
    TopicList& sortlist = waiting.items;
    TopicList* current = apTopicList;
    TopicList* previous = 0;
    while (current && current->m_item) {
        TESTopic* topic = current->m_item;
        if (!current->m_pkNext || !CompareTopics(topic, current->m_pkNext->m_item, abSortByPriority)) {
            previous = current;
            current = current->m_pkNext;
            continue;
        }

        if (previous) {
            // Removal starts at the preceding node, which can itself hold the same topic.
            if (topic && (previous->m_pkNext || previous->m_item)) {
                TopicList* node = previous;
                TopicList* predecessor = previous;
                for (; node; node = node->m_pkNext) {
                    if (node->m_item == topic) {
                        if (node == previous) {
                            TopicList* next = previous->m_pkNext;
                            if (next) {
                                previous->m_pkNext = next->m_pkNext;
                                previous->m_item = next->m_item;
                                next->m_pkNext = 0;
                                BSSimpleList_TESTopic_dtor(next);
                                operator delete(next);
                            } else {
                                previous->m_item = 0;
                            }
                        } else {
                            predecessor->m_pkNext = node->m_pkNext;
                            node->m_pkNext = 0;
                            BSSimpleList_TESTopic_dtor(node);
                            operator delete(node);
                        }
                        break;
                    }
                    predecessor = node;
                }
            }
            current = previous->m_pkNext;
        } else {
            TopicList* next = current->m_pkNext;
            if (next) {
                current->m_pkNext = next->m_pkNext;
                current->m_item = next->m_item;
                next->m_pkNext = 0;
                BSSimpleList_TESTopic_dtor(next);
                operator delete(next);
            } else {
                current->m_item = 0;
            }
        }
        AddHeadX(sortlist, topic);
    }

    // Reinsert each detached topic using the same comparison as the first pass.
    while (sortlist.m_pkNext || sortlist.m_item) {
        TESTopic* topic = sortlist.m_item;
        if (sortlist.m_pkNext) {
            TopicList* next = sortlist.m_pkNext;
            sortlist.m_pkNext = next->m_pkNext;
            sortlist.m_item = next->m_item;
            next->m_pkNext = 0;
            BSSimpleList_TESTopic_dtor(next);
            operator delete(next);
        } else {
            sortlist.m_item = 0;
        }
        AddTopicToSortedList(topic, apTopicList, abSortByPriority);
    }
}
