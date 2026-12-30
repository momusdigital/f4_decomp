// BSFaceGenModelMap: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"

class BSFaceGenModel;

class BSFixedString;
class BSFaceGenModelMap
{
public:
    void SetAt(const char *, BSFaceGenModel *);
    bool GetAt(const char *, NiPointer<BSFaceGenModel> &);
    void RemoveAllUnusedModels();
    void UnloadAllMeshData();

    __declspec(align(8)) uint8_t Map[0x30];   // BSTHashMap<BSFixedString,NiPointer<BSFaceGenModelMap::Entry>,BSTDefaultScatterTable>, 0x0
    BSReadWriteLock Lock;   // 0x30
    bool bHasFaceGenData;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool Remove(const BSFixedString &);
};   // 0x40
