// hclBuffer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "types/hclTriangleBuffer.h"
#include "types/hclVectorBuffer.h"
#include "types/hkMatrix4f.h"

struct hclBufferUsage;
struct hkResult;

class hclBuffer : public hkReferencedObject
{
public:
    virtual ~hclBuffer();
    virtual unsigned int _getRuntimeBufferSize();
    virtual void *_prepareRuntimeBuffers(void *);
    virtual hkResult notifyBeginAccess(const hclBufferUsage &);
    virtual hkResult notifyEndAccess();
    virtual hkResult notifyActive();
    virtual hkResult notifyInactive();

    hclVectorBuffer m_positions;   // 0x10
    hclTriangleBuffer m_triangles;   // 0x28
    hclVectorBuffer m_normals;   // 0x38
    hclVectorBuffer m_tangents;   // 0x50
    hclVectorBuffer m_biTangents;   // 0x68
    hkMatrix4f m_worldFromMesh;   // 0x80
    hkMatrix4f m_meshFromWorld;   // 0xc0
    unsigned int m_currentShadowIndex;   // 0x100
};   // 0x110
