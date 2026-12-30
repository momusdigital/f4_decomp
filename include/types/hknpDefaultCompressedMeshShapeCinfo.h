// hknpDefaultCompressedMeshShapeCinfo: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hknpCompressedMeshShapeCinfo.h"

struct hkGeometry;
class hkVector4f;
struct hknpShapeInstance;

class hknpDefaultCompressedMeshShapeCinfo : public hknpCompressedMeshShapeCinfo
{
public:
    virtual ~hknpDefaultCompressedMeshShapeCinfo();
    virtual int getNumVertices() const;
    virtual void getVertex(int, hkVector4f &) const;
    virtual int getNumConvexShapes() const;
    virtual unsigned short getConvexShapeTag(int) const;

    const hkGeometry *m_geometry;   // 0x38
    const hknpShapeInstance *m_convexShapes;   // 0x40
    int m_numConvexShapes;   // 0x48
};   // 0x50
