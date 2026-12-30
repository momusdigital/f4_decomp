// Functions of Havok/common/scenedata/mesh/hkxVertexDescription in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141ac3260  Havok/common/scenedata/mesh/hkxVertexDescription.cpp:13
// src: PC_PDB_2019 0x141ac3260  hkxVertexDescription::hkxVertexDescription(hkFinishLoadedObjectFlag f)
struct hkxVertexDescription_ctor
{
    hkxVertexDescription_ctor();
};

hkxVertexDescription_ctor::hkxVertexDescription_ctor()
{
}

// @f4 0x141ac3270  Havok/common/scenedata/mesh/hkxVertexDescription.cpp:16
// src: PC_PDB_2019 0x141ac3270
struct hkxVertexDescription {
  struct ElementDecl {
    unsigned int m_byteOffset;
    unsigned short m_type;
    unsigned short m_usage;
    unsigned int m_byteStride;
    unsigned char m_numValues;
    char pad[11];
    bool operator==(const ElementDecl& o) const {
      return m_type == o.m_type && m_usage == o.m_usage && m_byteOffset == o.m_byteOffset
          && m_byteStride == o.m_byteStride && m_numValues == o.m_numValues;
    }
  };
  ElementDecl* m_data;
  int m_size;
  int m_cap;
  bool operator==(const hkxVertexDescription& other) const;
};
bool hkxVertexDescription::operator==(const hkxVertexDescription& other) const
{
  if (m_size == other.m_size) {
    for (int i = 0; i < m_size; i++) {
      if (!(m_data[i] == other.m_data[i])) return false;
    }
    return true;
  }
  return false;
}

// @f4 0x141ac32e0  Havok/common/base/container/array/hkarray.h:327
// src: PC_PDB_2019 0x141ac32e0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor
{
    hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor();
};

hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor::hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_ctor()
{
}

// @f4 0x141ac32f0  Havok/common/base/container/array/hkarray.h:291
// src: PC_PDB_2019 0x141ac32f0  hkArrayBase<hkxVertexDescription::ElementDecl>::hkArrayBase<hkxVertexDescription::ElementDecl>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkxVertexDescription_ElementDecl_ctor
{
    hkArrayBase_hkxVertexDescription_ElementDecl_ctor();
};

hkArrayBase_hkxVertexDescription_ElementDecl_ctor::hkArrayBase_hkxVertexDescription_ElementDecl_ctor()
{
}

// @f4 0x141ac3300  Havok/common/base/types/hkBaseTypes.h:771
namespace ns_hkEnum_hkxVertexDescription_DataType_unsigned_short_operator_ne {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkEnum_hkxVertexDescription_DataType_unsigned_short_operator_ne(Object* apArg1, Object2* apArg2, unsigned short e)
{
    apArg2->m0 = (apArg1->m0 != e);
    return apArg2;
}
}   // namespace ns_hkEnum_hkxVertexDescription_DataType_unsigned_short_operator_ne

// @f4 0x141ac3310  Havok/common/base/types/hkBaseTypes.h:771
namespace ns_hkEnum_hkxVertexDescription_DataUsage_unsigned_short_operator_ne {
struct Object;
struct Object2;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkEnum_hkxVertexDescription_DataUsage_unsigned_short_operator_ne(Object* apArg1, Object2* apArg2, unsigned short e)
{
    apArg2->m0 = (apArg1->m0 != e);
    return apArg2;
}
}   // namespace ns_hkEnum_hkxVertexDescription_DataUsage_unsigned_short_operator_ne
