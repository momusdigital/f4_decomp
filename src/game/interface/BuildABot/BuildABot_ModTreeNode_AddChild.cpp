// candidate for BuildABot::ModTreeNode::AddChild (BuildABot_ModTreeNode_AddChild)
#define BSTARRAYHEAP_SPECIAL_MEMBERS            // the kit's opt-in: QBuffer / QAllocSize inline
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <new>

class BGSKeyword;

namespace BuildABot {
class ModTreeNode;
}

template <>
class BSTArray<BuildABot::ModTreeNode*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(BuildABot::ModTreeNode* const* a_p) : m_p(a_p) {}
        BuildABot::ModTreeNode* const& operator*() const { return *m_p; }
        const_iterator& operator++() { ++m_p; return *this; }
        bool operator!=(const const_iterator& a_rhs) const { return m_p != a_rhs.m_p; }

    private:
        BuildABot::ModTreeNode* const* m_p;
    };

    bool empty() const { return size == 0; }
    const_iterator begin() const { return const_iterator(empty() ? nullptr : static_cast<BuildABot::ModTreeNode* const*>(data)); }
    const_iterator end() const { return const_iterator(empty() ? nullptr : static_cast<BuildABot::ModTreeNode* const*>(data) + size); }

    unsigned int Add(BuildABot::ModTreeNode* const& aValue)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned int uiIndex = AddUninitialized(functor, QAllocSize(), sizeof(BuildABot::ModTreeNode*));
        if (uiIndex != -1) {
            BuildABot::ModTreeNode** pItem = static_cast<BuildABot::ModTreeNode**>(QBuffer()) + uiIndex;
            if (pItem)
                *pItem = aValue;
        }
        return uiIndex;
    }
};

namespace BuildABot {
class ModTreeNode
{
public:
    ModTreeNode* AddChild(const BGSKeyword& arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);

private:
    ModTreeNode(ModTreeNode& aParent, const BGSKeyword& aKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry);

    // whether one of this node's children carries the keyword and index
    bool QHasChild(const BGSKeyword& arKeyword, unsigned char aIndex) const
    {
        for (ModTreeNode* pNode : children) {
            if (pNode && pNode->keyword == &arKeyword && pNode->index == aIndex)
                return true;
        }
        return false;
    }

    unsigned char unused000[0x8];
    BSTArray<ModTreeNode*, BSTArrayHeapAllocator> children;
    unsigned char unused020[0x20];
    const BGSKeyword* keyword;
    unsigned char unused048[0x4];
    unsigned char index;
    unsigned char unused04D[0x3];
};

// src: PC_PDB_2019 0x1409e8740
ModTreeNode* ModTreeNode::AddChild(const BGSKeyword& arKeyword, unsigned char aIndex, bool aAddEmptyAvailableEntry)
{
    ModTreeNode* pNew = nullptr;
    if (!QHasChild(arKeyword, aIndex)) {
        void* pMemory = MemoryManager::Instance().Allocate(sizeof(ModTreeNode), 0, false);
        if (pMemory)
            pNew = new (pMemory) ModTreeNode(*this, arKeyword, aIndex, aAddEmptyAvailableEntry);
        children.Add(pNew);
    }
    return pNew;
}
}
