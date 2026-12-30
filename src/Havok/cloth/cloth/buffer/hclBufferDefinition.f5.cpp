// Functions of Havok/cloth/cloth/buffer/hclBufferDefinition in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f80560  Havok/cloth/cloth/buffer/hclBufferDefinition.cpp:121
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f80560 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and
// virtual slots of the stand-in types; gaps named by their offset)

struct hclRuntimeConversionInfo
{
    // src: PDB 1.10.155 (enumeration VectorConversion, the enumerators)
    enum VectorConversion
    {
        VC_FLOAT4 = 0,
        VC_FLOAT3 = 1,
        VC_BYTE4 = 2,
        VC_SHORT3 = 3,
        VC_HFLOAT3 = 4,
        VC_CUSTOM_A = 0x14,
        VC_CUSTOM_B = 0x15,
        VC_CUSTOM_C = 0x16,
        VC_CUSTOM_D = 0x17,
        VC_CUSTOM_E = 0x18,
        VC_NONE = 0xfa
    };
};

// src: PDB 1.10.155 (struct, the nested structs, members at their offsets, the size, 0x1a)
struct hclBufferLayout
{
    // src: PDB 1.10.155 (enumeration SlotFlags, the enumerators)
    enum SlotFlags
    {
        SF_NO_ALIGNED_START = 0,
        SF_16BYTE_ALIGNED_START = 1,
        SF_64BYTE_ALIGNED_START = 3
    };

    // src: PDB 1.10.155 (enumeration TriangleFormat, the enumerators)
    enum TriangleFormat
    {
        TF_THREE_INT32S = 0,
        TF_THREE_INT16S = 1,
        TF_OTHER = 2
    };

    // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x4)
    struct BufferElement
    {
        hkEnum<enum hclRuntimeConversionInfo::VectorConversion, unsigned char> m_vectorConversion;
        unsigned char m_vectorSize;
        unsigned char m_slotId;
        unsigned char m_slotStart;
    };

    // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x2)
    struct Slot
    {
        hkEnum<enum hclBufferLayout::SlotFlags, unsigned char> m_flags;
        unsigned char m_stride;
    };

    BufferElement m_elementsLayout[4];
    Slot m_slots[4];
    unsigned char m_numSlots;
    hkEnum<enum hclBufferLayout::TriangleFormat, unsigned char> m_triangleFormat;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
struct hclVectorBuffer
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x10)
struct hclTriangleBuffer
{
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    hkBool m_use16BitsIndices;
};

// src: PDB 1.10.155 (struct, the nested enumeration, members at their offsets, the size, 0x5)
struct hclBufferUsage
{
    // src: PDB 1.10.155 (enumeration Component, the enumerators)
    enum Component
    {
        COMPONENT_POSITION = 0,
        COMPONENT_NORMAL = 1,
        COMPONENT_TANGENT = 2,
        COMPONENT_BITANGENT = 3
    };

    unsigned char m_perComponentFlags[4];
    hkBool m_trianglesRead;
};

// src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x110)
class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    hclVectorBuffer m_tangents;
    hclVectorBuffer m_biTangents;
    unsigned char unknown080[0x110 - 0x80];
};

// src: PDB 1.10.155 (class, base, virtual slots 4 to 5 in descending order, members at their offsets, the size, 0x48)
class hclBufferDefinition : public hkReferencedObject
{
public:
    virtual hkBool checkBufferValidity(const hclBuffer* buffer) const;
    virtual hkBool checkBufferValidity(const hclBuffer* buffer, const hclBufferUsage& bufferUsage) const;

    hkStringPtr m_name;
    int m_type;
    int m_subType;
    unsigned int m_numVertices;
    unsigned int m_numTriangles;
    hclBufferLayout m_bufferLayout;
};

// @f4-second-body 0x141f80710
static const hclVectorBuffer& getVectorBuffer(const hclBuffer* buffer, int element) // _getVectorBuffer
{
    switch (element)
    {
    case 0:
        return buffer->m_positions;
    case 1:
        return buffer->m_normals;
    case 2:
        return buffer->m_tangents;
    case 3:
        return buffer->m_biTangents;
    default:
        return buffer->m_positions;
    }
}

// @f4-second-body 0x141f80740
static bool buffersOverlap(const hclVectorBuffer& bufferA, const hclVectorBuffer& bufferB) // _buffersOverlap
{
    const char* bufferBStart = (const char*)bufferB.m_bufferStart;
    const char* bufferAStart = (const char*)bufferA.m_bufferStart;
    bool overlaps;
    if (bufferAStart >= bufferBStart + bufferB.m_stride)
    {
        overlaps = false;
    }
    else
    {
        overlaps = bufferBStart < bufferAStart + bufferA.m_stride;
    }
    return overlaps;
}

// src: PC_PDB_2019 0x141f80560
hkBool hclBufferDefinition::checkBufferValidity(const hclBuffer* buffer, const hclBufferUsage& bufferUsage) const
{
    hkBool result = checkBufferValidity(buffer);
    if (m_bufferLayout.m_numSlots == 0xff)
    {
        return result;
    }
    if (m_type == 7 || m_type == 8)
    {
        return result;
    }

    for (int i = 0; i < 4; ++i)
    {
        if (bufferUsage.m_perComponentFlags[i] != 0)
        {
            const hclVectorBuffer& vectorBuffer = getVectorBuffer(buffer, i);
            if (vectorBuffer.m_bufferStart != 0)
            {
                if (vectorBuffer.m_stride != m_bufferLayout.m_slots[m_bufferLayout.m_elementsLayout[i].m_slotId].m_stride)
                {
                    result = false;
                    break;
                }

                switch (m_bufferLayout.m_elementsLayout[i].m_vectorConversion)
                {
                case hclRuntimeConversionInfo::VC_FLOAT4:
                    if ((vectorBuffer.m_flags & 1) == 0)
                    {
                        result = false;
                    }
                    break;
                case hclRuntimeConversionInfo::VC_NONE:
                    result = false;
                    break;
                default:
                    if ((vectorBuffer.m_flags & 1) != 0)
                    {
                        result = false;
                    }
                    break;
                }

                for (int j = 0; j < 4; ++j)
                {
                    if (i == j)
                    {
                        continue;
                    }
                    if (bufferUsage.m_perComponentFlags[j] == 0)
                    {
                        continue;
                    }
                    const hclVectorBuffer& otherBuffer = getVectorBuffer(buffer, j);
                    const hclBufferLayout::BufferElement& otherElement = m_bufferLayout.m_elementsLayout[j];
                    if (otherElement.m_vectorConversion == hclRuntimeConversionInfo::VC_NONE)
                    {
                        continue;
                    }
                    if (otherBuffer.m_bufferStart == 0)
                    {
                        continue;
                    }
                    if (otherElement.m_slotId == m_bufferLayout.m_elementsLayout[i].m_slotId)
                    {
                        if (vectorBuffer.m_stride != otherBuffer.m_stride)
                        {
                            result = false;
                        }
                        else if (!buffersOverlap(vectorBuffer, otherBuffer))
                        {
                            result = false;
                        }
                    }
                    else if (buffersOverlap(vectorBuffer, otherBuffer))
                    {
                        result = false;
                    }
                }
            }

            if (m_numTriangles != 0 && bufferUsage.m_trianglesRead)
            {
                const int triangleFormat = m_bufferLayout.m_triangleFormat;
                switch (triangleFormat)
                {
                case hclBufferLayout::TF_THREE_INT32S:
                    if (buffer->m_triangles.m_use16BitsIndices || buffer->m_triangles.m_stride != 12)
                    {
                        result = false;
                        continue;
                    }
                case hclBufferLayout::TF_THREE_INT16S:
                    if (!buffer->m_triangles.m_use16BitsIndices || buffer->m_triangles.m_stride != 6)
                    {
                        result = false;
                    }
                    break;
                default:
                    break;
                }
            }
        }
    }
    return result;
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
