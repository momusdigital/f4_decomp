// ExteriorCellLoader: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"

struct CELL_LOAD_DATA;
class CellLoaderTask;
class TESObjectCELL;
class TESWorldSpace;

class ExteriorCellLoader
{
public:
    static void Initialize();
    bool CellIsQueued(TESObjectCELL *) const;
    bool CellIsQueued(short, short) const;
    void GetQueuedCell(short, short, NiPointer<CellLoaderTask> &) const;
    void QueueCellLoad(TESWorldSpace *, short, short, bool);
    void QueueCellLoad(TESObjectCELL *, TESWorldSpace *, short, short, bool, int, bool);
    unsigned int TryCancelTasks();
    void WaitForTasks();
    void PostProcessCompletedTasks();
    void RemoveCell(unsigned int);
    void RemoveCell(short, short);
    void TryCancelInterior(unsigned int);
    unsigned int QueuedCellCount() const;
    static void LoadCellData(CELL_LOAD_DATA &);
    void AttachLoadedCell(TESObjectCELL *, bool);
    void ClearData();

    BSReadWriteLock MapLock;   // 0x0
    __declspec(align(8)) uint8_t QueuedCellMap[0x30];   // BSTHashMap<unsigned int,NiPointer<CellLoaderTask>,BSTDefaultScatterTable>, 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Release();
    void CancelAllCellLoads();
    void FinishLoadingAllQueuedCells();
};   // 0x38
