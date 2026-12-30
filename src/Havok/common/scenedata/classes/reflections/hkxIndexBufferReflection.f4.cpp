// Functions of Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a977b0
namespace ns_hkxIndexBuffer_dtor {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator





class __declspec(novtable) hkxIndexBuffer : public hkReferencedObject
{
public:
	virtual ~hkxIndexBuffer();

	uint64_t unk10;                    // 10
	hkArray<uint16_t> m_indices16;     // 18
	hkArray<uint32_t> m_indices32;     // 28
};

// src: PC_PDB_2019 0x141a977b0
hkxIndexBuffer::~hkxIndexBuffer()
{
}
}   // namespace ns_hkxIndexBuffer_dtor
