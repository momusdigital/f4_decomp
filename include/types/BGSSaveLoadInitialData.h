// BGSSaveLoadInitialData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "ENUM_FORM_ID.h"

class BGSChangeFlags;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;
class BGSUnloadedFormBuffer;
struct ReferenceInitialData;
class TESForm;

class BGSSaveLoadInitialData
{
public:
    static int GetInitialDataType(unsigned int, ENUM_FORM_ID, BGSChangeFlags);
    static int GetInitialDataType(TESForm *, BGSChangeFlags);
    static unsigned int GetInitialDataTypeDataSize(int);
    static unsigned int LoadInitialDataStruct(char *, int, void *);
    static unsigned int LoadInitialDataStruct(const BGSUnloadedFormBuffer &, int, void *);
    static unsigned int LoadInitialDataStruct(BGSLoadFormBuffer *, int, void *);
    static unsigned int LoadInitialDataStruct(BGSSaveLoadFile *, unsigned int, int, void *);
    static int SaveInitialData(BGSSaveFormBuffer *, TESForm *, BGSChangeFlags);
    static int LoadInitialData(BGSLoadFormBuffer *, TESForm *, BGSChangeFlags);
    static TESForm *CreateReference(unsigned int, ReferenceInitialData *, TESForm *);
};   // 0x1
