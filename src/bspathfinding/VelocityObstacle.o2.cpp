// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <float.h>
#include "shared/NiColorA.h"
#include "types/BSGeometryConstructor.h"

// @f4 0x1425639f0  bspathfinding/VelocityObstacle.cpp:274
namespace ns_VelocityObstacle_Polygon_Read {
class BSPathingStreamRead {
public:
	virtual void Reserved0();
	virtual void ReadValue(void* apValue);
	virtual void Reserved2();
	virtual void Reserved3();
	virtual void ReadCount(unsigned int& auiCount);
};

struct NiPoint3ArraySmall120 {
	unsigned int capacityAndFlag;
	union {
		NiPoint3* heapData;
		NiPoint3 inlineData[10];
	};
	bool SetSize(unsigned int auiSize);
	NiPoint3* Data() { return (capacityAndFlag & 0x80000000) ? inlineData : heapData; }
};

namespace VelocityObstacle {
struct Polygon {
	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	NiPoint3ArraySmall120 Vertices;
	void Read(BSPathingStreamRead& arStream);
};
}

static void ReadPoint(BSPathingStreamRead& s, NiPoint3* p)
{
	s.ReadValue(&p->x);
	s.ReadValue(&p->y);
	s.ReadValue(&p->z);
}

// src: PC_PDB_2019 0x1425639f0
void VelocityObstacle::Polygon::Read(BSPathingStreamRead& arStream)
{
	ReadPoint(arStream, &BoundsMin);
	ReadPoint(arStream, &BoundsMax);
	unsigned int uinumVerts = 0;
	arStream.ReadCount(uinumVerts);
	Vertices.SetSize(uinumVerts);
	for (unsigned int i = 0; i < uinumVerts; ++i) {
		ReadPoint(arStream, &Vertices.Data()[i]);
	}
}
}   // namespace ns_VelocityObstacle_Polygon_Read

// @f4 0x142563af0  bspathfinding/VelocityObstacle.cpp:289
namespace ns_VelocityObstacle_Polygon_CreateDebugGeometry {

// An array that keeps up to uiInlineCount elements inside the object before falling back to the heap.
template <class T, uint32_t uiInlineCount>
class BSTSmallArray
{
public:
	const T& operator[](uint32_t auiIndex) const
	{
		return (bUsingInternalBuffer ? kInternalBuffer : pHeapBuffer)[auiIndex];
	}

	uint32_t uiAllocSize : 31;
	uint32_t bUsingInternalBuffer : 1;
	uint32_t uiPadding;
	union
	{
		T* pHeapBuffer;
		T kInternalBuffer[uiInlineCount];
	};
	uint32_t uiSize;
};

namespace VelocityObstacle
{
class Polygon
{
public:
	void CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const;

	NiPoint3 BoundsMin;
	NiPoint3 BoundsMax;
	BSTSmallArray<NiPoint3, 10> Vertices;
};
}

// src: PC_PDB_2019 0x142563af0
void VelocityObstacle::Polygon::CreateDebugGeometry(BSGeometryConstructor& arConstructor, const NiColorA& arColor) const
{
	for (uint32_t uiIndex = 0; uiIndex < Vertices.uiSize - 1; ++uiIndex)
	{
		arConstructor.AddLine(Vertices[uiIndex], Vertices[uiIndex + 1], arColor);
	}
}
}   // namespace ns_VelocityObstacle_Polygon_CreateDebugGeometry
