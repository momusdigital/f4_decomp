// Functions of shared/los/BGSLOSUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <atomic>
#include <stdint.h>
#include <string.h>
#include "shared/BSTPointDefaultOps.h"
#include "shared/BSTPoint2Base.h"
#include "shared/BSTPoint2.h"
#include "types/BGSLOSUtilities.h"
#include "types/BSGeometryConstructor.h"
#include "types/BGSLOSData.h"

// @f4 0x1407fde70  shared/los/BGSLOSUtilities.cpp:21

// src: PC_PDB_2019 0x1407fde70
void BGSLOSUtilities::SetBit(unsigned char* bits, unsigned int index, bool value) {
    const unsigned int byte = index >> 3;
    index &= 7;
    if (value) {
        bits[byte] |= static_cast<unsigned char>(1u << index);
    } else {
        bits[byte] &= static_cast<unsigned char>(~(1u << index));
    }
}

// @f4 0x1407fdea0  shared/los/BGSLOSUtilities.cpp:37
// name: bit test in byte array

// src: reasoned name (tests bit `index` of a byte array)
bool IsBitSet(const uint8_t* bits, uint32_t index)
{
    return (bits[index >> 3] & (1 << (index & 7))) != 0;
}

// @f4 0x1407fded0  shared/los/BGSLOSUtilities.cpp:49
struct Object;

struct Object
{
	unsigned int u0;
	unsigned int u4;
};

unsigned short BGSLOSUtilities_CalculateCellIndex(Object* apThis)
{
	unsigned int v0 = apThis->u0;
	if ((v0 + 2) <= 4)
	{
	unsigned int v1 = apThis->u4;
	if ((v1 + 2) <= 4)
	{
	return ((v0 + (v1 * 4)) + 0xc) + v1;
	}
	}
	return 0xffff;
}

// @f4 0x1407fdf00  shared/los/BGSLOSUtilities.cpp:64
namespace ns_BGSLOSUtilities_GetFullLOSData {
// src: PC_PDB_2019 0x1407fdf00 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TPointCoord, TPointCoordOps, ...) are ours; bytes no
// member names are gaps named by their offset)





// src: PDB 1.10.155 (the class template, from its instance BSTPoint3Base<int> (the parameter names are ours), the constructors, the copy assignment, members at their offsets, the size, 0xc)
template <class TPointCoord>
class BSTPoint3Base
{
public:
    BSTPoint3Base(const BSTPoint3Base<TPointCoord>&);
    BSTPoint3Base(TPointCoord ax, TPointCoord ay, TPointCoord az);
    BSTPoint3Base();
    BSTPoint3Base<TPointCoord>& operator=(const BSTPoint3Base<TPointCoord>&);

    TPointCoord x;
    TPointCoord y;
    TPointCoord z;
};

// src: PDB 1.10.155 (the class template, from its instance BSTPoint3<int, BSTPointDefaultOps<int> > (the parameter names are ours), bases, the constructors, static members, the size, 0xc)
template <class TPointCoord, class TPointCoordOps>
class BSTPoint3 : public BSTPoint3Base<TPointCoord>, private TPointCoordOps
{
public:
    BSTPoint3(TPointCoord ax, TPointCoord ay, TPointCoord az);
    BSTPoint3();

    static const BSTPoint3<TPointCoord, TPointCoordOps> ZERO;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_X;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_Y;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_Z;
    static const BSTPoint3<TPointCoord, TPointCoordOps> UNIT_ALL;
};

class BGSLOSQuadGrid;

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 2 to 4, methods ContainsPoint, QMaxCorner, QMinCorner, SetMaxCorner, SetMinCorner, parameter names, static members, members at their offsets, the size, 0x28)
class BGSLOSQuadGrid : public NiRefObject
{
public:
    BGSLOSQuadGrid();

    virtual ~BGSLOSQuadGrid();
    virtual unsigned short GetQuadIndex(const BSTPoint3<int, BSTPointDefaultOps<int> >&) const = 0;
    virtual unsigned int GetQuadOffset(unsigned short) const = 0;
    virtual void CreateDebugGeometry(BSGeometryConstructor&, unsigned char*, unsigned short) const = 0;

    const BSTPoint3<int, BSTPointDefaultOps<int> >& QMinCorner() const;
    const BSTPoint3<int, BSTPointDefaultOps<int> >& QMaxCorner() const;
    bool ContainsPoint(const BSTPoint3<int, BSTPointDefaultOps<int> >&) const;
    void SetMinCorner(const BSTPoint3<int, BSTPointDefaultOps<int> >&);
    void SetMaxCorner(const BSTPoint3<int, BSTPointDefaultOps<int> >&);

    static const unsigned int OVERLAPPING_QUAD_FLAG;

    BSTPoint3<int, BSTPointDefaultOps<int> > MinCorner;
    BSTPoint3<int, BSTPointDefaultOps<int> > MaxCorner;
};


// src: PDB 1.10.155 (class, methods CalculateCellIndex, GetFullLOSData, SetBit, TestBit, parameter names; the size, 0x1)
class BGSLOSUtilities
{
public:
    static void SetBit(unsigned char* apBuffer, unsigned int auiBit, bool abValue)
    {
        const unsigned int uiByte = auiBit >> 3;
        const unsigned int uiBit = auiBit & 7;
        if (abValue)
            apBuffer[uiByte] |= 1 << uiBit;
        else
            apBuffer[uiByte] &= ~(1 << uiBit);
    }

    static bool TestBit(unsigned char* apBuffer, unsigned int auiBit);
    static unsigned short CalculateCellIndex(const BSTPoint2<int, BSTPointDefaultOps<int> >& arCellOffset);
    static unsigned char* GetFullLOSData(unsigned short ausQuadIndex, BGSLOSQuadGrid* apGrid, BGSLOSData* apLOSData);

private:
    unsigned char unknown000[0x1];
};

// src: PC_PDB_2019 0x1407fdf00
unsigned char* BGSLOSUtilities::GetFullLOSData(unsigned short ausQuadIndex, BGSLOSQuadGrid* apGrid, BGSLOSData* apLOSData)
{
    const unsigned int uiSize = (apLOSData->usIndexCount + 7) >> 3;
    unsigned char* pFullLOSData =
        static_cast<unsigned char*>(MemoryManager::Instance().Allocate(uiSize, 0, false));
    memset(pFullLOSData, 0, uiSize);

    for (unsigned short usIndex = 0; usIndex < ausQuadIndex; ++usIndex)
    {
        const unsigned int uiOffset = apGrid->GetQuadOffset(usIndex);  // Q14: the quad offset, kept for the bytes (the PDB lists no such local; written in the call the target DIFFERS)
        if (apLOSData->CheckLOS(uiOffset, ausQuadIndex - usIndex - 1))
            SetBit(pFullLOSData, usIndex, true);
    }

    SetBit(pFullLOSData, ausQuadIndex, true);
    const unsigned int uiQuadOffset = apGrid->GetQuadOffset(ausQuadIndex);  // Q14: this quad's offset, kept for the bytes (the PDB lists no such local; written in the call the target DIFFERS)
    apLOSData->GetFullLOSData(uiQuadOffset, pFullLOSData, ausQuadIndex + 1,
                              apLOSData->usIndexCount - ausQuadIndex - 1);
    return pFullLOSData;
}
}   // namespace ns_BGSLOSUtilities_GetFullLOSData
