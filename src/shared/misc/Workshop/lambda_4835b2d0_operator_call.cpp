#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "types/BGSKeyword.h"
#include "types/TESFullName.h"

class BGSConstructibleObject;
#include "TESForm.h"
#include <string.h>
class BGSListForm : public TESForm
{
public:
    int GetItemIndex(const TESForm*) const;
};

// Fields used by the recipe and source-list comparisons in 0x140221670.
class BGSConstructibleObject
{
public:
    unsigned char unknown00[0x60];
    TESForm* pCreatedObject;
    unsigned char unknown68[10];
    unsigned short priority;
};


// src: PDB 1.10.155 (the game's global new over the memory manager; kept copy 0x1400030d0)
inline void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray::Insert, kept copies e.g. 0x140bb5d00)
    bool Insert(unsigned int auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        if (!InsertUninitialized(kFunctor, this->data, this->capacity, auiIndex, sizeof(T)))
            return false;
        new (static_cast<T*>(this->data) + auiIndex) T(arItem);
        return true;
    }
};

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::WorkshopMenuNode, 0x50 bytes); a private copy of the flag-only Workshop_WorkshopMenuNode.h
    // with the constructor's body (the game inlines it here; kept copy 0x1402367f0)
    class WorkshopMenuNode
    {
    public:
        WorkshopMenuNode() : pFilterKeyword(0), pParent(0), pRecipe(0), pSourceFormListRecipe(0), pForm(0), uiUniqueID(0xFFFFFFFF), uiRow(0), uiColumn(0), bSelected(false) {}

        BGSKeyword* pFilterKeyword;   // 0x0
        WorkshopMenuNode* pParent;   // 0x8
        BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;   // 0x10
        BGSConstructibleObject* pRecipe;   // 0x28
        BGSConstructibleObject* pSourceFormListRecipe;   // 0x30
        TESForm* pForm;   // 0x38
        unsigned int uiUniqueID;   // 0x40
        unsigned short uiRow;   // 0x44
        unsigned short uiColumn;   // 0x46
        bool bSelected;   // 0x48
    };
}

using Workshop::WorkshopMenuNode;

extern unsigned int uiUniqueID_Workshop;   // the last menu node unique ID (no map name)

// src: PC_PDB_2019 (<lambda_2225447fb66634e855bb228ad83b0164>: the node sort order)
class lambda_2225447fb66634e855bb228ad83b0164
{
public:
    lambda_2225447fb66634e855bb228ad83b0164() {}

    static void CopyName(char (&buffer)[1024], const WorkshopMenuNode* node)
    {
        if (node->pRecipe)
        {
            const char* name = TESFullName::GetFullName(node->pRecipe->pCreatedObject);
            if (name && *name)
                strcpy_s(buffer, TESFullName::GetFullName(node->pRecipe->pCreatedObject));
        }
        else if (node->pForm)
            strcpy_s(buffer, TESFullName::GetFullName(node->pForm));
        else if (node->pFilterKeyword)
            strcpy_s(buffer, TESFullName::GetFullName(node->pFilterKeyword));
    }

    int operator()(const WorkshopMenuNode* left, const WorkshopMenuNode* right) const
    {
        BGSConstructibleObject* a = left->pSourceFormListRecipe;
        BGSConstructibleObject* b = right->pSourceFormListRecipe;
        BGSListForm* first = a ? static_cast<BGSListForm*>(a->pCreatedObject) : nullptr;
        BGSListForm* second = b ? static_cast<BGSListForm*>(b->pCreatedObject) : nullptr;
        if (first != second)
        {
            if (first && second)
            {
                if (a->priority != b->priority)
                    return a->priority < b->priority ? -1 : 1;
                const char* x = TESFullName::GetFullName(first);
                const char* y = TESFullName::GetFullName(second);
                if (!x || !*x) return -1;
                if (!y || !*y) return 1;
                int order = strcmp(x, y);
                if (order) return order;
            }
            else if (left->pRecipe->priority != right->pRecipe->priority)
                return left->pRecipe->priority < right->pRecipe->priority ? -1 : 1;
        }
        else if (first)
        {
            int i = first->GetItemIndex(left->pForm);
            int j = second->GetItemIndex(right->pForm);
            if (i != j) return i < j ? -1 : 1;
        }
        if (left->pRecipe && right->pRecipe && left->pRecipe->priority != right->pRecipe->priority)
            return left->pRecipe->priority < right->pRecipe->priority ? -1 : 1;
        char leftName[1024] = {};
        CopyName(leftName, left);
        char rightName[1024] = {};
        CopyName(rightName, right);
        return strncmp(leftName, rightName, sizeof(leftName));
    }
};

// src: PC_PDB_2019 (FindFirstGreaterEqualSorted<WorkshopMenuNode*, lambda_2225447fb66634e855bb228ad83b0164,
// BSTArrayHeapAllocator, WorkshopMenuNode*>; the map has no name for this instance)
unsigned int FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(const BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator>& arArray, WorkshopMenuNode* const& arItem,
                           const lambda_2225447fb66634e855bb228ad83b0164& arFunctor, bool& arbFound)
{
    arbFound = false;
    int lo = 0;
    int hi = arArray.size - 1;
    int found = -1;
    while (lo <= hi && found == -1)
    {
        int mid = lo + ((hi - lo) >> 1);
        int cmp = arFunctor(arItem, static_cast<WorkshopMenuNode**>(arArray.data)[mid]);
        if (cmp > 0)
            lo = mid + 1;
        else if (cmp < 0)
            hi = mid - 1;
        else
        {
            found = mid;
            arbFound = true;
        }
    }
    return found == -1 ? lo : found;
}

// src: PC_PDB_2019 (<lambda_4835b2d0aa8797c0bfe721fd3aa8e789>: adds a recipe node under the captured parent)
class lambda_4835b2d0aa8797c0bfe721fd3aa8e789
{
public:
    void operator()(BGSConstructibleObject* apObject, BGSKeyword* apKeyword, BGSConstructibleObject* apSourceFormListRecipe,
                    TESForm* apForm) const;

    WorkshopMenuNode*& pchild;
    unsigned short& auiRow;
};

// src: PC_PDB_2019 0x140211cf0
void lambda_4835b2d0aa8797c0bfe721fd3aa8e789::operator()(BGSConstructibleObject* apObject, BGSKeyword* apKeyword,
                                                         BGSConstructibleObject* apSourceFormListRecipe, TESForm* apForm) const
{
    WorkshopMenuNode* pendChild = new WorkshopMenuNode;
    const unsigned int uiUniqueID = uiUniqueID_Workshop + 1;
    pendChild->uiUniqueID = uiUniqueID;
    uiUniqueID_Workshop = uiUniqueID;
    pendChild->pParent = pchild;
    pendChild->uiRow = auiRow + 1;
    pendChild->uiColumn = static_cast<unsigned short>(pchild->ChildA.size);
    pendChild->bSelected = false;
    pendChild->pFilterKeyword = apKeyword;
    pendChild->pRecipe = apObject;
    pendChild->pSourceFormListRecipe = apSourceFormListRecipe;
    pendChild->pForm = apForm;
    bool bFound;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator>& kChildren = pchild->ChildA;
    const unsigned int uiIndex = FindFirstGreaterEqualSorted_Workshop_WorkshopMenuNode_lambda_2225447f_bool(kChildren, pendChild, lambda_2225447fb66634e855bb228ad83b0164(), bFound);
    if (uiIndex != 0xFFFFFFFF)
        kChildren.Insert(uiIndex, pendChild);
}

