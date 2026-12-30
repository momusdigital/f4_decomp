#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiColorA.h"

// src: PC_PDB_2019 0x141bd7a60
// NiTriStrips constructor: allocates the strip data for the given vertices and
// strips, passes it to the triangle-based geometry base and takes the
// NiTriStrips vftable.

extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager init fence
extern uint8_t MemoryManager_Instance_cbuffer[];   // MemoryManager buffer
extern char NiTriStrips_vftable;        // NiTriStrips vftable

void* MemoryManager_Allocate(void* pMemoryManager, size_t uiSize, int aiAlign, bool abZero);
void MemoryManager_UpdateInitState(char* pBuffer, uint32_t* puiFence);
void NiTriBasedGeom_ctor_NiTriBasedGeomData(void* pSelf, void* pkData);

// The engine's allocation entry point; the manager initialises on first use.
inline void* operator new(size_t uiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, uiSize, 0, false);
}



class NiGeometryData
{
public:
    // A pointer handed to the data, kept by the allocation that owns it.
    template <class T>
    class TConstPtrAllocation
    {
    public:
        T* m_pObject;   // 0x00
    };

    template <class T>
    class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
};

class NiTriStripsData
{
public:
    NiTriStripsData(unsigned short usVertices,
                    NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                    NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                    unsigned short usTriangles,
                    unsigned short usStrips,
                    unsigned short* pusStripLengths,
                    unsigned short* pusStripLists);

    char m_unknown000[0xa0];
};

class NiTriBasedGeom
{
public:
    void* m_pVftable;    // 0x000
    char m_unknown008[0x148];
};

class NiTriStrips : public NiTriBasedGeom
{
public:
    NiTriStrips(unsigned short usVertices,
                NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                unsigned short usTriangles,
                unsigned short usStrips,
                unsigned short* pusStripLengths,
                unsigned short* pusStripLists);
};

NiTriStrips::NiTriStrips(unsigned short usVertices,
                         NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                         NiGeometryData::TPtrAllocation<NiColorA> pkColor,
                         unsigned short usTriangles,
                         unsigned short usStrips,
                         unsigned short* pusStripLengths,
                         unsigned short* pusStripLists)
{
    NiTriBasedGeom_ctor_NiTriBasedGeomData(this, new NiTriStripsData(usVertices, pkVertex, pkColor,
                                            usTriangles, usStrips,
                                            pusStripLengths, pusStripLists));
    m_pVftable = &NiTriStrips_vftable;
}
