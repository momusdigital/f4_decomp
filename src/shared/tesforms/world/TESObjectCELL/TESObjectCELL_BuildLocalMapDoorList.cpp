#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "TESFileContainer.h"
#include "OBJ_REFR.h"
#include "types/DoorTeleportData.h"
#include "types/INTERIOR_DATA.h"
#include "types/NavMeshArray.h"


class ScrapHeap
{
public:
    void* Allocate(uint64_t uiSize, uint64_t uiAlignment);
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};




template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }
};

template <class T>
class BSTListNode
{
public:
    BSTListNode* pNext;   // name is a guess
    BSTListNode* pPrev;   // name is a guess
    T kItem;              // name is a guess
};

class BSTListScrapAllocator
{
public:
    static void* Allocate(uint64_t uiSize)
    {
        return MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiSize, 8);
    }
};

// A ring of nodes around a sentinel node that CreateList makes.
template <class T, class Allocator>
class BSTList
{
public:
    bool AddBack(const T& arItem)
    {
        if (!pSentinel && !CreateList())
            return false;
        BSTListNode<T>* pNode = CreateNode(arItem);
        if (!pNode)
            return false;
        pNode->pNext = pSentinel;
        pNode->pPrev = pSentinel->pPrev;
        pSentinel->pPrev->pNext = pNode;
        pSentinel->pPrev = pNode;
        return true;
    }

private:
    bool CreateList();
    BSTListNode<T>* CreateNode(const T& arItem)
    {
        BSTListNode<T>* pNode = static_cast<BSTListNode<T>*>(Allocator::Allocate(sizeof(BSTListNode<T>)));
        if (!pNode)
            return 0;
        new (&pNode->kItem) T(arItem);
        return pNode;
    }

    BSTListNode<T>* pSentinel;   // name is a guess
};

template <class T>
class BSScrapList : public BSTList<T, BSTListScrapAllocator>
{
};

class TESFile;
class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (iFormFlags & 0x20) != 0; }    // guess: flag meaning
    bool IsDisabled() const { return (iFormFlags & 0x800) != 0; }  // guess: flag meaning

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

enum { FORM_TYPE_DOOR = 0x20 };   // guess: name; TESObjectDOOR's factory form type

class TESBoundObject : public TESForm {};

class TESObjectDOOR : public TESBoundObject
{
public:
    bool IsRandomDoor();
};


class TESObjectCELL;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    DoorTeleportData* GetTeleport() const;

    uint64_t uiUnknown30;    // meaning unknown (event sink bases)
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    uint64_t uiUnknown60;    // meaning unknown (event source base)
    uint64_t uiUnknown68;    // meaning unknown
    uint64_t uiUnknown70;    // meaning unknown
    uint64_t uiUnknown78;    // meaning unknown
    uint64_t uiUnknown80;    // meaning unknown
    uint64_t uiUnknown88;    // meaning unknown
    uint64_t uiUnknown90;    // meaning unknown
    uint64_t uiUnknown98;    // meaning unknown
    uint64_t uiUnknownA0;    // meaning unknown
    uint64_t uiUnknownA8;    // meaning unknown
    uint64_t uiUnknownB0;    // meaning unknown
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

extern TESObjectDOOR* pJailMarker;   // a door the local map skips; real symbol name unknown

class TESFullName
{
public:
    virtual ~TESFullName();
    uint64_t uiUnknown08;    // meaning unknown
};

class ExtraDataList;
class TESObjectLAND;
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    void BuildLocalMapDoorList(BSScrapList<NiPointer<TESObjectREFR> >& arDoors);

private:
    void CellRefLockEnter();
    void CellRefLockLeave() { kSpinLock.Unlock(); }

public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    ExtraDataList* spExtraList;          // BSTSmartPointer<ExtraDataList>, not used here
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    void* spAutoWater;          // BSTSmartPointer<BGSWaterCollisionManager::AutoWater>, not used here
    uint64_t uiUnknown90;       // WaterSet (BSTSet), not used here
    uint64_t uiUnknown98;
    uint64_t uiUnknownA0;
    uint64_t uiUnknownA8;
    uint64_t uiUnknownB0;
    uint64_t uiUnknownB8;
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x1403badd0
void TESObjectCELL::BuildLocalMapDoorList(BSScrapList<NiPointer<TESObjectREFR> >& arDoors)
{
    AutoMemContext kContext(static_cast<MEM_CONTEXT>(0x60), false, 0, 0);
    CellRefLockEnter();
    for (int i = ReferencesA.size - 1; i >= 0; --i)
    {
        TESObjectREFR* pRef = ReferencesA[i];
        if (pRef)
        {
            NiPointer<TESObjectREFR> spRef(pRef);
            if (!spRef->IsDisabled() && !spRef->IsDeleted())
            {
                TESBoundObject* pBase = spRef->data.pObjectReference;
                if (pBase->cFormType == FORM_TYPE_DOOR && pBase != pJailMarker)
                {
                    if (spRef->GetTeleport() || static_cast<TESObjectDOOR*>(pBase)->IsRandomDoor())
                        arDoors.AddBack(spRef);
                }
            }
        }
    }
    CellRefLockLeave();
}

