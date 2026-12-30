// BSMergeInstancedTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSTriShape.h"

class NiCloningProcess;
class NiObject;

class BSMergeInstancedTriShape : public BSTriShape
{
public:
    virtual ~BSMergeInstancedTriShape();
    virtual NiObject *CreateClone(NiCloningProcess &);
    static NiObject *CreateObject();
    unsigned int GetStartIndex(unsigned int) const;
    unsigned int GetNumPrimitivesAtLodMode(unsigned int) const;
    bool GetRenderable(unsigned int, unsigned int, bool);

    void *pShapeDataBuffer;   // BSGraphics::StructuredBuffer *, 0x170
    void *pLookupTableBuffer;   // BSGraphics::ByteBuffer *, 0x178
    unsigned int pVertexShaderConstants[8];   // 0x180
    unsigned int NumberOfPrimitivesInLodLevelA[3];   // 0x1a0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSMergeInstancedTriShape *, NiCloningProcess &);
    void *QLookupTableBuffer() const;
    void SetupVertexShaderConstants(unsigned __int64, unsigned int);
    void SetupShapeDataBuffer(void *, unsigned int);
    void SetupShapeIdLookupTable(void *, unsigned int);
};   // 0x1b0
