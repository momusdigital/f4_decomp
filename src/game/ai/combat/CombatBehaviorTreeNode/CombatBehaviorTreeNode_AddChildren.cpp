#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

inline void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();

    void AddChildren(const BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>& arChildArray);

    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    uint32_t uiChildCount;
};

// src: PC_PDB_2019 0x1410cba70
void CombatBehaviorTreeNode::AddChildren(const BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>& arChildArray)
{
    uiChildCount = arChildArray.size;
    pChildArray = new CombatBehaviorTreeNode*[uiChildCount];

    for (uint32_t i = 0; i < uiChildCount; ++i) {
        CombatBehaviorTreeNode* pChild = arChildArray[i];
        while (pChild->pParent) {
            pChild = pChild->pParent;
        }
        pChildArray[i] = pChild;
        pChildArray[i]->pParent = this;
    }
}
