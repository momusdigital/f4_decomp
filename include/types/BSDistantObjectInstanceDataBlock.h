// BSDistantObjectInstanceDataBlock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiObject.h"

class NiCloningProcess;
class NiObject;

class BSDistantObjectInstanceDataBlock : public NiObject
{
public:
    virtual ~BSDistantObjectInstanceDataBlock();
    void CopyMembers(BSDistantObjectInstanceDataBlock *, NiCloningProcess &);
    static NiObject *CreateObject();

    void *pData;   // BSDistantObjectInstanceDataBlock::Instance *, 0x10
    unsigned int *pIDs;   // 0x18
    unsigned int uiInstanceCount;   // 0x20
    unsigned int uiObject;   // 0x24
};   // 0x28
