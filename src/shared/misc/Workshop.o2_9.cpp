// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/BSTArrayConstIterator.h"

// @f4 0x1401f8cd0  shared/misc/Workshop.cpp:14939
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#define BSTARRAYHEAP_SPECIAL_MEMBERS


template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(QBuffer())[auiIndex]; }
};

namespace Workshop
{
    class BGSKeyword;
    class BGSConstructibleObject;
    class TESForm;

    class WorkshopMenuNode
    {
    public:
        BGSKeyword* pFilterKeyword;
        WorkshopMenuNode* pParent;
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
        BGSConstructibleObject* pRecipe;
        BGSConstructibleObject* pSourceFormListRecipe;
        TESForm* pForm;
        unsigned int uiUniqueID;
        unsigned short uiRow;
        unsigned short uiColumn;
        bool bSelected;
    };

    extern WorkshopMenuNode Workshop_RootNode;

    // src: PC_PDB_2019 0x1401f8cd0
    WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& auiColumn)
    {
        auiColumn = 0;
        WorkshopMenuNode* pNode = 0;
        for (WorkshopMenuNode* pChild : Workshop_RootNode.ChildA)
        {
            if (pChild->bSelected)
            {
                pNode = pChild;
                break;
            }
            ++auiColumn;
        }
        if (!pNode)
        {
            Workshop_RootNode.ChildA[0]->bSelected = true;
            auiColumn = 0;
            pNode = Workshop_RootNode.ChildA[0];
        }
        unsigned int uiRow = 0;
        while (uiRow < auiRow)
        {
            auiColumn = 0;
            if (!pNode || pNode->ChildA.size <= 0)
                break;
            WorkshopMenuNode* pSelectedChild = 0;
            for (WorkshopMenuNode* pChild : pNode->ChildA)
            {
                if (pChild->bSelected)
                {
                    pSelectedChild = pChild;
                    break;
                }
                ++auiColumn;
            }
            if (pSelectedChild)
            {
                ++uiRow;
                pNode = pSelectedChild;
            }
            else
            {
                pNode->ChildA[0]->bSelected = true;
                auiColumn = 0;
                pNode = pNode->ChildA[0];
            }
        }
        return uiRow == auiRow ? pNode : 0;
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
