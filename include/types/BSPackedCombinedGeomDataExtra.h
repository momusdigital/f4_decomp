// BSPackedCombinedGeomDataExtra: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiExtraData.h"

class BSFadeNode;
class BSMergeInstancedTriShape;
class BSTriShape;
class NiObject;
class NiStream;

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    virtual ~BSPackedCombinedGeomDataExtra();
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual void SaveBinary(NiStream &);
    static NiObject *CreateObject();
    void BuildTriShapeData(BSTriShape &, BSFadeNode *) const;
    void BuildMergeInstancedTriShapeData(BSMergeInstancedTriShape &, BSFadeNode *) const;
    void AddShape(BSTriShape *);
    void SetVertexDesc(unsigned __int64);
    void SetLeafAnimParams(float, float);
    void QLeafAnimParams(float &, float &) const;
    bool ShouldUseMergeInstancing() const;
    unsigned int CountShapes() const;
    unsigned int CalculateBestIndexAlignment() const;

    __declspec(align(8)) uint8_t DataMap[0x30];   // BSTHashMap<BSStaticTriShapeDB::CpuBuffer *,unsigned int,BSTDefaultScatterTable>, 0x18
    __declspec(align(8)) uint8_t SrcDataMap[0x30];   // BSTHashMap<BSGraphics::TriShape *,unsigned int,BSTDefaultScatterTable>, 0x48
    __declspec(align(8)) uint8_t ShapeDataA[0x18];   // BSTArray<BSPackedCombinedGeomDataExtra::ShapeData,BSTArrayHeapAllocator>, 0x78
    unsigned __int64 uiVertexDesc;   // 0x90
    unsigned int uiTotalVerts;   // 0x98
    unsigned int uiTotalPrims;   // 0x9c
    float fExtraLeafAnimDatas[2];   // 0xa0
    bool bOwnShapeData;   // 0xa8
};   // 0xb0
