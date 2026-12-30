// hclBufferUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hclTriangleBuffer;
struct hclVectorBuffer;
class hkVector4f;

class hclBuffer;
class hclBufferUtils
{
public:
    static void getTriangleIndices(const hclTriangleBuffer &, const void *, unsigned short &, unsigned short &, unsigned short &);
    static void *getVectorStart(const hclVectorBuffer &, unsigned short);
    static void *getVectorStart(const hclVectorBuffer &, unsigned int);
    static hkVector4f &accessVectorSIMD(const hclVectorBuffer &, unsigned short);
    static hkVector4f &accessVectorSIMD(const hclVectorBuffer &, unsigned int);
    static void getVector(const hclVectorBuffer &, const void *, hkVector4f &);
    static void getVector(const hclVectorBuffer &, unsigned short, hkVector4f &);
    static void getVector(const hclVectorBuffer &, unsigned int, hkVector4f &);
    static void setVector(const hclVectorBuffer &, void *, const hkVector4f &);
    static void setVector(const hclVectorBuffer &, unsigned short, const hkVector4f &);
    static void setVector(const hclVectorBuffer &, unsigned int, const hkVector4f &);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void clampBuffer(const hclBuffer &, unsigned int, unsigned int, hclBuffer &);
};   // 0x1
