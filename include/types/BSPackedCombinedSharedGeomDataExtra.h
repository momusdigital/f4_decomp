// BSPackedCombinedSharedGeomDataExtra: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSPackedCombinedGeomDataExtra.h"

class NiObject;
class NiStream;

class BSPackedCombinedSharedGeomDataExtra : public BSPackedCombinedGeomDataExtra
{
public:
    virtual ~BSPackedCombinedSharedGeomDataExtra();
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    static NiObject *CreateObject();

    void *pGeomDataIDA;   // BSStaticTriShapeDB::ShapeID *, 0xb0
};   // 0xb8
