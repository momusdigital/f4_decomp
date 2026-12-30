// CellLoaderTask: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/IOTask.h"
#include "shared/QueuedFile.h"
#include "types/CELL_LOAD_DATA.h"

class ExteriorCellLoader;

class CellLoaderTask : public IOTask
{
public:
    virtual ~CellLoaderTask();
    virtual void Run();
    virtual void PostProcess();
    virtual void GenerateKey();

    CELL_LOAD_DATA CellData;   // 0x40
    ExteriorCellLoader *pLoader;   // 0x60
    NiPointer<QueuedFile> spAuxLoadTask;   // 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int GetKey() const;
    bool GetCanCancel();
    bool GetCanAttach();
    void CancelAuxLoad();
};   // 0x70
