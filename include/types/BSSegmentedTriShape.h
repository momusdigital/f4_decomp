// BSSegmentedTriShape: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSGeometrySegmentData.h"
#include "types/NiTriShape.h"

class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiRTTI;

class BSGeometrySegmentData;
class BSSegmentedTriShape : public NiTriShape
{
public:
    virtual ~BSSegmentedTriShape();
    virtual const NiRTTI *GetRTTI() const;
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void OnVisible(NiCullingProcess &);

    BSGeometrySegmentData SegmentData;   // 0x150

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CopyMembers(BSSegmentedTriShape *, NiCloningProcess &);
    static NiObject *CreateObject();
    BSGeometrySegmentData &GetSegmentData();
};   // 0x190
