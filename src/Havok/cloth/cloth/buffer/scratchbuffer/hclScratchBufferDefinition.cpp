// Functions of Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hclVectorBuffer.h"

// @f4 0x141f89930  Havok/cloth/cloth/buffer/scratchbuffer/hclScratchBufferDefinition.cpp:21
struct hclTriangleBuffer {
    const void *m_bufferStart;
    unsigned m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};
class hclBuffer : public hkReferencedObject {
  public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
};
class hclBufferDefinition : public hkReferencedObject {
  public:
    hkStringPtr m_name;
    int m_type;
    int m_subType;
    unsigned m_numVertices;
    unsigned m_numTriangles;
    unsigned m_layoutSlots[4];
    unsigned m_layoutFlags[4];
    virtual hkBool checkBufferValidity(const hclBuffer *buffer) const;
};
class hclScratchBufferDefinition : public hclBufferDefinition {
  public:
    hkArray<unsigned short> m_triangleIndices;
    hkBool m_storeNormals;
    hkBool m_storeTangentsAndBiTangents;
    virtual hkBool checkBufferValidity(const hclBuffer *buffer) const;
};

extern int hkError_messageWarning(int, const char *, const char *, int);

// src: PC_PDB_2019 0x141f89930
hkBool hclScratchBufferDefinition::checkBufferValidity(const hclBuffer *buffer) const {
    hkBool result = hclBufferDefinition::checkBufferValidity(buffer);
    if (!result) {
        return false;
    }
    if (m_numTriangles != static_cast<unsigned>(m_triangleIndices.getSize() / 3)) {
        char assertBuf[512];
        {
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Badly setup scratch buffer definition - inconsistent number of triangles.";
            hkError_messageWarning(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 29);
        }
        return false;
    }
    if (buffer->m_triangles.m_bufferStart) {
        if (buffer->m_triangles.m_bufferStart != m_triangleIndices.begin()) {
            char assertBuf[512];
            {
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Unexpected triangle indices used in scratch buffer.";
                hkError_messageWarning(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 38);
            }
            return false;
        }
        if (buffer->m_triangles.m_use16BitsIndices) {
            char assertBuf[512];
            {
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Scratch buffer triangles expected to use 32 bit indices.";
                hkError_messageWarning(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 43);
            }
            return false;
        }
    }
    unsigned numVertices = buffer->m_positions.m_numElements;
    if (numVertices != m_numVertices) {
        char assertBuf[512];
        {
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid number of vertices (" << numVertices << "). Expected " << m_numVertices << " vertices";
            hkError_messageWarning(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 52);
        }
        result = false;
    }
    if (m_numTriangles && buffer->m_triangles.m_numElements != m_numTriangles) {
        unsigned numTriangles = buffer->m_triangles.m_numElements;
        char assertBuf[512];
        {
            hkErrStream ostr(assertBuf, sizeof(assertBuf));
            ostr << "Invalid number of triangles (" << numTriangles << "). Expected " << m_numTriangles << " triangles";
            hkError_messageWarning(0xabba7aaa, assertBuf, "Buffer\\ScratchBuffer\\hclScratchBufferDefinition.cpp", 62);
        }
        result = false;
    }
    return result;
}
