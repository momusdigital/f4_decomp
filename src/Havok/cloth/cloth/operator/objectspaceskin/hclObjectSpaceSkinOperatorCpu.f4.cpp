// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f89770  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinOperatorCpu.cpp:27
// Reference: FNV array cleanup template and local task-0826 matched helper. Target RTTI and member teardown sequence independently verified.
struct Allocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,int);};extern Allocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count,capacity;void Clear(Allocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
// src: target vtable sequence hclObjectSpaceSkinOperator -> hclOperator -> hkBaseObject.
struct BaseMember {void* field0;void hkStringPtr_dtor();};
struct hclOperator:hkBaseObject {void* field8;BaseMember member;void* field18;virtual ~hclOperator(){member.hkStringPtr_dtor();}};
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28,field30,field38;};
struct Member {void* field0;void hclObjectSpaceDeformer_dtor();};
struct hclObjectSpaceSkinOperator:hclOperator {Array<Entry> entries;Array<unsigned short> indices;void* field40;Member member48;virtual ~hclObjectSpaceSkinOperator();};
hclObjectSpaceSkinOperator::~hclObjectSpaceSkinOperator(){member48.hclObjectSpaceDeformer_dtor();indices.Clear(hkContainerHeapAllocator_s_alloc);entries.Clear(hkContainerHeapAllocator_s_alloc);}
