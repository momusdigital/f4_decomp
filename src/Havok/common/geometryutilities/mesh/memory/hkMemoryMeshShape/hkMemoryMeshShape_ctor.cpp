#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkMeshVertexBuffer.h"
#include "types/hkMeshMaterial.h"
#include "types/hkMeshShape.h"

struct hkMeshSection {
    enum PrimitiveType { PRIMITIVE_TYPE_UNKNOWN };
    enum MeshSectionIndexType { INDEX_TYPE_NONE, INDEX_TYPE_UINT16, INDEX_TYPE_UINT32 };
};
template<> void hkArrayBase<hkInt16>::_append(hkMemoryAllocator &, const hkInt16 *, int);
struct hkMeshBoneIndexMapping {
    hkArray<hkInt16> m_mapping;
    void copy(const hkMeshBoneIndexMapping &map) { m_mapping.clear(); m_mapping.append(map.m_mapping); }
};
struct hkMeshSectionCinfo {
    hkMeshVertexBuffer *m_vertexBuffer;
    hkMeshMaterial *m_material;
    hkMeshBoneIndexMapping m_boneMatrixMap;
    hkEnum<hkMeshSection::PrimitiveType,hkUint8> m_primitiveType;
    int m_numPrimitives;
    hkEnum<hkMeshSection::MeshSectionIndexType,hkUint8> m_indexType;
    const void *m_indices;
    int m_vertexStartIndex;
    int m_transformIndex;
};
class hkMeshPrimitiveUtil {
public:
    static int calculateNumIndices(hkMeshSection::PrimitiveType,int);
};
extern void hkString_memCpy(void *dst,const void *src,int bytes);
class hkMemoryMeshShape : public hkMeshShape {
public:
    struct Section {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
        hkRefPtr<hkMeshMaterial> m_material;
        hkMeshBoneIndexMapping m_boneMatrixMap;
        hkEnum<hkMeshSection::PrimitiveType,hkUint8> m_primitiveType;
        int m_numPrimitives;
        hkEnum<hkMeshSection::MeshSectionIndexType,hkUint8> m_indexType;
        int m_vertexStartIndex, m_transformIndex, m_indexBufferOffset;
        Section() : m_vertexBuffer(0), m_material(0), m_numPrimitives(0), m_indexBufferOffset(0) {}
        ~Section();
    };
    hkMemoryMeshShape(const hkMeshSectionCinfo *,int);
    virtual ~hkMemoryMeshShape();
    hkArray<Section> m_sections;
    hkArray<hkUint16> m_indices16;
    hkArray<hkUint32> m_indices32;
    hkStringPtr m_name;
};
// src: PC_PDB_2019 0x141f5bc30
hkMemoryMeshShape::hkMemoryMeshShape(const hkMeshSectionCinfo *sections,int numSections) {
    m_name=0;
    int count16=0,count32=0;
    for(int i=0;i<numSections;++i) {
        const hkMeshSectionCinfo &s=sections[i];
        int count=hkMeshPrimitiveUtil::calculateNumIndices(s.m_primitiveType,s.m_numPrimitives);
        switch(s.m_indexType) {
        case hkMeshSection::INDEX_TYPE_UINT16: count16+=count; break;
        case hkMeshSection::INDEX_TYPE_UINT32: count32+=count; break;
        }
    }
    m_indices16.reserve(count16);
    m_indices32.reserve(count32);
    m_sections.setSize(numSections);
    for(int i=0;i<numSections;++i) {
        const hkMeshSectionCinfo &s=sections[i];
        Section &dst=m_sections[i];
        dst.m_vertexBuffer=s.m_vertexBuffer;
        dst.m_material=s.m_material;
        dst.m_boneMatrixMap.copy(s.m_boneMatrixMap);
        dst.m_primitiveType=s.m_primitiveType;
        dst.m_numPrimitives=s.m_numPrimitives;
        dst.m_indexType=s.m_indexType;
        dst.m_vertexStartIndex=s.m_vertexStartIndex;
        dst.m_transformIndex=s.m_transformIndex;
        switch(s.m_indexType) {
        case hkMeshSection::INDEX_TYPE_UINT16: {
            int n=hkMeshPrimitiveUtil::calculateNumIndices(s.m_primitiveType,s.m_numPrimitives);
            dst.m_indexBufferOffset=m_indices16.getSize();
            hkString_memCpy(m_indices16.expandBy(n),s.m_indices,n*sizeof(hkUint16));
            break;
        }
        case hkMeshSection::INDEX_TYPE_UINT32: {
            int n=hkMeshPrimitiveUtil::calculateNumIndices(s.m_primitiveType,s.m_numPrimitives);
            dst.m_indexBufferOffset=m_indices32.getSize();
            hkString_memCpy(m_indices32.expandBy(n),s.m_indices,n*sizeof(hkUint32));
            break;
        }
        }
    }
}
