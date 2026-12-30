// Functions of gamebryo/corelibs/nimain/NiTriShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"
#include "shared/NiColorA.h"
#include "NiPoint2.h"

// @f4 0x141bc9f50  gamebryo/corelibs/nimain/NiTriShape.cpp:41
namespace ns_NiTriShape_ctor_ushort_NiColorA_NiPoint2 {
// src: PC_PDB_2019 0x141bc9f50
class MemoryManager
{
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiAlignment, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}


class NiGeometryData
{
public:
    template <class T> class TConstPtrAllocation
    {
    public:
        T* m_pPtr;
    };
    template <class T> class TPtrAllocation : public TConstPtrAllocation<T>
    {
    };
};

class NiTriShapeData
{
public:
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        unsigned int uiTriangles, unsigned short* pusTriList);
    static void* operator new(size_t uiSize) { return MemoryManager::GetSingleton().Allocate(uiSize, 0, false); }
    char data[0x90];
};

void NiTriBasedGeom_ctor_NiTriBasedGeomData(void* apThis, NiTriShapeData* apData); // NiTriBasedGeom::NiTriBasedGeom

class __declspec(novtable) NiTriBasedGeom
{
public:
    NiTriBasedGeom(NiTriShapeData* apData) { NiTriBasedGeom_ctor_NiTriBasedGeomData(this, apData); }
    virtual ~NiTriBasedGeom();
    char pad08[0x148];
};

class NiTriShape : public NiTriBasedGeom
{
public:
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
        NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
        unsigned short usTriangles, unsigned short* pusTriList);
    virtual ~NiTriShape();
};

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
    NiGeometryData::TPtrAllocation<NiColorA> pkColor, NiGeometryData::TPtrAllocation<NiPoint2> pkTexture,
    unsigned short usTriangles, unsigned short* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkColor, pkTexture, usTriangles, pusTriList))
{
}
}   // namespace ns_NiTriShape_ctor_ushort_NiColorA_NiPoint2

// @f4 0x141bca2e0  gamebryo/corelibs/nimain/NiTriShape.cpp:87
namespace ns_NiTriShape_ctor_ushort_DataFlags {
// src: PC_PDB_2019 0x141bca2e0
extern int32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(char* manager, int32_t* state);

struct NiPoint3;

struct NiGeometryData
{
    enum DataFlags { NBT_METHOD_NONE = 0 };
    template <class T> struct TPtrAllocation { T* pointer; };
};

namespace NiTriShapeData_ctor_ushort_DataFlags
{
struct NiTriShapeData
{
    NiTriShapeData(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                   NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
                   unsigned int uiTriangles, unsigned short* pusTriList);
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    void operator delete(void*) {}

    void* vtable;
    uint8_t geometryState[0x90 - 8];
};
}
using NiTriShapeData_ctor_ushort_DataFlags::NiTriShapeData;

namespace NiTriBasedGeom_ctor_NiTriBasedGeomData
{
struct NiTriBasedGeom
{
    NiTriBasedGeom(NiTriShapeData* pkModelData);
    virtual ~NiTriBasedGeom();
};
}
using NiTriBasedGeom_ctor_NiTriBasedGeomData::NiTriBasedGeom;

struct NiTriShape : NiTriBasedGeom
{
    NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
               NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
               unsigned short usTriangles, unsigned short* pusTriList);
    virtual ~NiTriShape();
};

NiTriShape::NiTriShape(unsigned short usVertices, NiGeometryData::TPtrAllocation<NiPoint3> pkVertex,
                       NiGeometryData::TPtrAllocation<NiPoint3> pkNormal, NiGeometryData::DataFlags eNBTMethod,
                       unsigned short usTriangles, unsigned short* pusTriList)
    : NiTriBasedGeom(new NiTriShapeData(usVertices, pkVertex, pkNormal, eNBTMethod, usTriangles, pusTriList))
{
}
}   // namespace ns_NiTriShape_ctor_ushort_DataFlags
