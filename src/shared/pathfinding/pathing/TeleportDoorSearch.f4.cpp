// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14077d120  shared/pathfinding/pathing/TeleportDoorSearch.cpp:192
// src: PC_PDB_2019 0x14077d120
// Shared/Pathfinding/Pathing/TeleportDoorSearch.cpp: the closure that checks one teleport door by ID.

class BSIntrusiveRefCounted
{
public:
    uint32_t IncRef() const { return (uint32_t)_InterlockedIncrement((long*)&uiRefCount); }
    uint32_t DecRef() const { return (uint32_t)_InterlockedDecrement((long*)&uiRefCount); }
    mutable uint32_t uiRefCount;
};

class PathingDoor : public BSIntrusiveRefCounted
{
public:
    PathingDoor(uint32_t aID);
    virtual ~PathingDoor();

    uint8_t pad0C[0x80 - 0x0C];
};

template <class T>
class BSPathfindingTemporary : public T
{
public:
    BSPathfindingTemporary(uint32_t aID) : T(aID) { this->IncRef(); }
    virtual ~BSPathfindingTemporary() { this->DecRef(); }
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { if (pPtr) pPtr->IncRef(); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRef() == 0)
            delete p;
    }
    T* pPtr;
};

class BSPathingLockData
{
public:
    virtual ~BSPathingLockData();
    virtual void GetType();
    virtual void Unk10();
    virtual void Unk18();
    virtual bool CheckDoor(const BSTSmartPointer<PathingDoor>& aspDoor);
};

struct TeleportDoorSearch
{
    uint8_t pad000[0x1C0];
    BSPathingLockData* pChecker;
};

struct TeleportDoorSearchClosure
{
    TeleportDoorSearch* pSearch;
    bool TeleportDoorSearch_lambda_61c32295_operator_call(uint32_t aID) const;
};

bool TeleportDoorSearchClosure::TeleportDoorSearch_lambda_61c32295_operator_call(uint32_t aID) const
{
    bool bResult = false;
    if (pSearch->pChecker)
    {
        BSPathfindingTemporary<PathingDoor> pathingDoor(aID);
        BSTSmartPointer<PathingDoor> sppathingDoor(&pathingDoor);
        bResult = pSearch->pChecker->CheckDoor(sppathingDoor);
    }
    return bResult;
}
