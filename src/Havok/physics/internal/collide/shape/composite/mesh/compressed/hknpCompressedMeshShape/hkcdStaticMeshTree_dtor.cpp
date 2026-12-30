#include "f4_common.h"

typedef int hkInt32;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get(m_data).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkcdStaticMeshTreeBase
{
public:
	~hkcdStaticMeshTreeBase();

	char m_base[0x70];
};

template <class IndexType, class VertexType, int A, int B> struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun
{
	unsigned int m_value;
};

template <class Config, class DataRun> class hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
public:
	~hkcdStaticMeshTree();

	hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DataRun, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PC_PDB_2019 0x1415d81f0
template <class Config, class DataRun> hkcdStaticMeshTree<Config, DataRun>::~hkcdStaticMeshTree()
{
}

template hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::~hkcdStaticMeshTree();
