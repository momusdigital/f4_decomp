// Functions of shared/pathfinding/pathing/PathingCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/PathingCellInfo.h"

// @f4 0x140776650  shared/pathfinding/pathing/PathingCell.cpp:76
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject) {
            RefManager::Release(pObject);
        }
    }
    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefManager>& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew) {
            RefManager::Acquire(pNew);
        }
        pPtr = pNew;
        if (pOld) {
            RefManager::Release(pOld);
        }
        return *this;
    }
    T* pPtr;
};

class BSPathingSpace
{
public:
    virtual void GetType();
    virtual void IsEqual();
    virtual void GetFlightMaximumHeightAtPosition();
    virtual ~BSPathingSpace();
    volatile long uiRefCount;
};

class PathingSpace : public BSPathingSpace
{
};

class Pathing
{
public:
    void MakePathingSpace(unsigned int auiSpaceID, BSTSmartPointer<PathingSpace>& arspSpace);
};

extern "C" Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

class BSPathingCell
{
public:
    virtual ~BSPathingCell();
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& aspRetSpace) const = 0;
    volatile long uiRefCount;
};

class PathingCell : public BSPathingCell
{
public:
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& aspRetSpace) const;

    PathingCellInfo Info;   // +0x10
};

// src: PC_PDB_2019 0x140776650
void PathingCell::GetSpace(BSTSmartPointer<BSPathingSpace>& aspRetSpace) const
{
    BSTSmartPointer<PathingSpace> sppace;
    if (Info.uiWorldSpaceID)
        BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingSpace(Info.uiWorldSpaceID, sppace);
    else
        BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingSpace(Info.uiCellID, sppace);
    aspRetSpace = sppace;
}
