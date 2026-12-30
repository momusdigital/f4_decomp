// ConsoleData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BSStringT.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/IUIMessageData.h"

class NiBinaryStream;

class ConsoleData : public IUIMessageData
{
public:
    // src: PC_PDB_2019
    enum DataType
    {
        HistoryLine,
        PickRef,
        BatchFile,
        ClearConsole,
        ActiveOverlay,
        None,
    };

    virtual ~ConsoleData();

    int Type;   // 0x18
    BSStringT<char,-1,DynamicMemoryManagementPol> *pString;   // 0x20
    __declspec(align(4)) uint8_t hPickRef[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x28
    NiBinaryStream *pFile;   // 0x30
};   // 0x38
