#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
class hkGeometry {public:struct Triangle {int m_a,m_b,m_c,m_material;

};};

namespace hkTrait {template<> struct IsPodType<hkGeometry::Triangle>:TypeIsPod {}; }
// src: PC_PDB_2019 0x14182f580
template<> void hkArrayBase<hkGeometry::Triangle>::_append(hkMemoryAllocator& alloc,hkGeometry::Triangle const* a,int numtoinsert){
 int newSize=m_size+numtoinsert;
 if(newSize>getCapacity())_reserve(alloc,newSize);
 hkArrayUtil::constructWithArray(m_data+m_size,numtoinsert,a,hkTrait::IsPodType<hkGeometry::Triangle>::type());
 m_size=newSize;
}

