// hkMeshVertexBufferUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMatrix4f;
class hkMeshSystem;
class hkMeshVertexBuffer;
struct hkResult;
struct hkVertexFormat;

class hkMeshVertexBufferUtil
{
public:
    static void stridedCopy(const void *, int, void *, int, int, int);
    static void stridedZero(void *, int, int, int);
    static void convert(hkMeshVertexBuffer *, hkMeshVertexBuffer *);
    static hkResult transform(hkMeshVertexBuffer *, const hkMatrix4f &, int);
    static hkMeshVertexBuffer *concatVertexBuffers(hkMeshSystem *, hkMeshVertexBuffer **, int);
    static void mergeVertexFormat(hkVertexFormat &, const hkVertexFormat &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void partitionVertexFormat(const hkVertexFormat &, hkVertexFormat &, hkVertexFormat &);
    static bool bufferIsSkinnable(hkMeshVertexBuffer *);
    static bool bufferHasWeights(hkMeshVertexBuffer *);
    static void computeMostFittingVertexFormat(hkVertexFormat &, const hkVertexFormat *, int);
    static hkMeshVertexBuffer *cloneBuffer(hkMeshSystem *, hkMeshVertexBuffer *);
};   // 0x1
