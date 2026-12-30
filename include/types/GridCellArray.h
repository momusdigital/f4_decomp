// GridCellArray: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/GridArray.h"

struct GridCell;
class NiNode;
struct RunAnimationsParams;
class TESObjectCELL;

class GridCellArray : public GridArray
{
public:
    virtual ~GridCellArray();
    GridCell *Get(unsigned int, unsigned int) const;
    void Set(unsigned int, unsigned int, TESObjectCELL *);
    void Set(unsigned int, unsigned int, GridCell *);
    bool GetAttached(unsigned int, unsigned int) const;
    bool HasAllCellsLoaded() const;
    bool HasPendingAttachDetach() const;
    virtual void KillAll();
    virtual bool SetCenter(int, int);
    virtual void Detach(unsigned int, unsigned int);
    virtual void ClearItem(unsigned int, unsigned int);
    virtual void MoveItem(unsigned int, unsigned int, unsigned int, unsigned int);
    virtual void SwapItem(unsigned int, unsigned int, unsigned int, unsigned int);
    void AttachAllLand3D();
    void UpdateDistantLandBlending();
    void AttachToWorld(NiNode *, unsigned int, unsigned int);
    void RunAnimations(const RunAnimationsParams &) const;
    void ShowLandBorders(bool);
    void ClearItemForCell(TESObjectCELL *);
    void EnableQueuedCellAttachDetach(bool);
    void PerformQueuedCellAttachDetach(bool);
    void ReleaseCell(TESObjectCELL *);

    GridCell *pGridCellA;   // 0x18
    unsigned int CellAttachDetachQueueDisabled;   // 0x20
    __declspec(align(8)) uint8_t QueuedAttachA[0x18];   // BSTArray<GridCellArray::QueuedAttach,BSTArrayHeapAllocator>, 0x28
    __declspec(align(8)) uint8_t QueuedDetachA[0x18];   // BSTArray<GridCellArray::QueuedDetach,BSTArrayHeapAllocator>, 0x40
    NiPoint3 WorldCenter;   // 0x58
    bool bLandAttached;   // 0x64

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Init(bool);
    void UpdateManagedNodes(float, void *);
};   // 0x68
