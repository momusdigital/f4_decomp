// hknpExternMeshShapeGeometry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkVector4f;

class hknpExternMeshShapeGeometry : public hkReferencedObject
{
public:
    virtual ~hknpExternMeshShapeGeometry();
    virtual int getNumTriangles() const;
    virtual void getTriangleVertices(int, hkVector4f *) const;
    virtual unsigned short getTriangleShapeTag(int) const;
    virtual bool isMutable() const;
};   // 0x10
