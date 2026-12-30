// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141f63540  Havok/common/geometryutilities/mesh/skin/hkSkinnedRefMeshShape.cpp:55
// src: checked FO4 array-release reference. Derived/base identity follows target RTTI vtables; member layouts and packed reference ownership reconstructed from target.
struct Allocator{virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Ref{virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{Ref* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(Allocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}~Array(){Clear(hkContainerHeapAllocator_s_alloc);}};
struct Entry{void* first;void* second;};struct Member{void* value;void hkStringPtr_dtor();~Member(){hkStringPtr_dtor();}};
struct hkSkinnedRefMeshShape:hkBaseObject{unsigned short memorySizeAndFlags,referenceCount;unsigned fieldc;RefPtr shape;Array<unsigned short> indices;Array<Entry> sections;Member member;virtual ~hkSkinnedRefMeshShape();};
hkSkinnedRefMeshShape::~hkSkinnedRefMeshShape(){shape.Reset();indices.Clear(hkContainerHeapAllocator_s_alloc);}
