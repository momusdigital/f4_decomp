// Functions of Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141e847e0  Havok/cloth/cloth/operator/objectspaceskin/hclObjectSpaceSkinPOperatorCpu.cpp:27
// Reference: FNV hkxattributeholder.cpp and local matched array helper. This target releases 256/128-byte element arrays then calls its base destructor.
struct hkMemoryAllocator {virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void ReturnMemory(void*,int);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
template<class T>struct Array {T* data;int count,capacity;void Clear(hkMemoryAllocator& allocator){count=0;if((capacity&0x80000000)==0)allocator.ReturnMemory(data,(capacity&0x3fffffff)*sizeof(T));data=0;capacity=0x80000000;}};
// src: target vtable hclObjectSpaceSkinPOperator and base destructor 0x141f89770, independently matched in local task-0828.
struct hclObjectSpaceSkinOperator_dtor_ {virtual ~hclObjectSpaceSkinOperator_dtor_();
void* field8;
void* field10;
void* field18;
void* field20;
void* field28;
void* field30;
void* field38;
void* field40;
void* field48;
void* field50;
void* field58;
void* field60;
void* field68;
void* field70;
void* field78;
void* field80;
void* field88;
void* field90;
void* field98;
};
struct Entry128 {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
};
struct Entry256 {
unsigned __int64 field0;
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
unsigned __int64 field68;
unsigned __int64 field70;
unsigned __int64 field78;
unsigned __int64 field80;
unsigned __int64 field88;
unsigned __int64 field90;
unsigned __int64 field98;
unsigned __int64 fielda0;
unsigned __int64 fielda8;
unsigned __int64 fieldb0;
unsigned __int64 fieldb8;
unsigned __int64 fieldc0;
unsigned __int64 fieldc8;
unsigned __int64 fieldd0;
unsigned __int64 fieldd8;
unsigned __int64 fielde0;
unsigned __int64 fielde8;
unsigned __int64 fieldf0;
unsigned __int64 fieldf8;
};
struct hclObjectSpaceSkinPOperator:hclObjectSpaceSkinOperator_dtor_ {Array<Entry128> first;Array<Entry256> second;virtual ~hclObjectSpaceSkinPOperator();};
hclObjectSpaceSkinPOperator::~hclObjectSpaceSkinPOperator(){second.Clear(hkContainerHeapAllocator_s_alloc);first.Clear(hkContainerHeapAllocator_s_alloc);}
