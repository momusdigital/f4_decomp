// Functions of Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142002680  Havok/common/geometryutilities/mesh/utils/vertexbufferutil/hkMeshVertexBufferUtil.cpp:1975
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
class hkVertexFormat {public:
 enum ComponentType{TYPE_NONE};enum ComponentUsage{USAGE_NONE,USAGE_POSITION,USAGE_NORMAL,USAGE_COLOR,USAGE_TANGENT,USAGE_BINORMAL};enum HintFlags{HINT_NONE};
 struct Element {hkEnum<ComponentType,hkUint8> m_dataType;hkUint8 m_numValues;hkEnum<ComponentUsage,hkUint8> m_usage;hkUint8 m_subUsage;hkFlags<HintFlags,hkUint8> m_flags;hkUint8 m_pad[3];};
};
class hkMeshVertexBuffer {public:struct LockedVertices {struct Buffer{void* m_start;int m_stride;hkVertexFormat::Element m_element;};};};
class hkMeshVertexBufferUtil {public:static void transform(const hkMeshVertexBuffer::LockedVertices::Buffer&,const hkMatrix4f&,int,int);};
// src: PC_PDB_2019 0x142002680
void hkMeshVertexBufferUtil::transform(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer,const hkMatrix4f& transform,int transformFlags,int numVertices){
 hkUint8* data=static_cast<hkUint8*>(srcBuffer.m_start);
 int stride=srcBuffer.m_stride;
 switch(srcBuffer.m_element.m_usage){
 case hkVertexFormat::USAGE_POSITION:
  for(int i=0;i<numVertices;++i,data+=stride){
   hkVector4f value;value.load<3,HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(data));
   transform.transformPosition(value,value);
   value.store<3,HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float*>(data));
  }break;
 case hkVertexFormat::USAGE_NORMAL:
 case hkVertexFormat::USAGE_BINORMAL:
  for(int i=0;i<numVertices;++i,data+=stride){
   hkVector4f value;value.load<3,HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(data));
   if(transformFlags&2)value.setNeg<4>(value);
   hkVector4f input=value;
   value.setMul(input.getComponent<1>(),transform.getColumn<1>());
   value.addMul(input.getComponent<0>(),transform.getColumn<0>());
   value.addMul(input.getComponent<2>(),transform.getColumn<2>());
   if(transformFlags&4)value.setNeg<4>(value);
   if(transformFlags&1)value.normalizeIfNotZero<3>();
   value.store<3,HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float*>(data));
  }break;
 case hkVertexFormat::USAGE_TANGENT:
  for(int i=0;i<numVertices;++i,data+=stride){
   hkVector4f value;value.load<3,HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(data));
   hkVector4f x,y,z;
   y.setMul(value.getComponent<1>(),transform.getColumn<1>());
   x.setMul(value.getComponent<0>(),transform.getColumn<0>());
   z.setMul(value.getComponent<2>(),transform.getColumn<2>());
   value.setAdd(y,x);value.add(z);
   if(transformFlags&1)value.normalizeIfNotZero<3>();
   value.store<3,HK_IO_NATIVE_ALIGNED>(reinterpret_cast<float*>(data));
  }break;
 default:break;
 }
}

#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
