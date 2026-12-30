#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "shared/NiColorA.h"
#include "shared/NiColor.h"
#include "NiAVObject.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicLines.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSLines.h"
#include "types/BSMeshLODTriShape.h"
#include "types/BSMultiStreamInstanceTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiDefaultAVObjectPalette.h"
#include "types/NiNode.h"
#include "types/NiPick.h"
#include "types/NiShadeProperty.h"
#include "types/NiStream.h"
#include "types/IRendererResourceManager.h"

// src: PC_PDB_2019 0x141cd90d0 (function name and parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (T0, I0, ...) are ours; bytes with no
// member names are gaps named by their offset)
namespace BSProceduralGeometry
{
    class Geometry;
}

// src: PDB 1.10.155 (the class template, from its instance NiGeometryData::TConstPtrAllocation<NiPoint3> (the parameter names are ours), the constructors, members at their offsets, the size, 0x8)
namespace NiGeometryData   // the PDB's NiGeometryData is a class: this namespace scope only names the nested type (decorated names are the same)
{
    template <class T0>
class TConstPtrAllocation
    {
    public:
        TConstPtrAllocation(const T0* aPtr);
        TConstPtrAllocation();

        T0* Ptr;
    };
}

// src: PDB 1.10.155 (the class template, from its instance NiGeometryData::TPtrAllocation<NiPoint3> (the parameter names are ours), base, the constructors, the size, 0x8)
namespace NiGeometryData   // the PDB's NiGeometryData is a class: this namespace scope only names the nested type (decorated names are the same)
{
    template <class T0>
class TPtrAllocation : public NiGeometryData::TConstPtrAllocation<T0>
    {
    public:
        TPtrAllocation(T0* aPtr);
        TPtrAllocation();
    };
}


// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, static members, the size, 0x10)


// src: PDB 1.10.155 (the destructor, the constructor, the members used, at their offsets, the size, 0x50, gaps named by their offset)
namespace BSProceduralGeometry
{
    class Geometry
    {
    public:
        Geometry();
        ~Geometry();

        unsigned short QNumVerts() const { return usNumVerts; }
        unsigned short QNumTris() const { return usNumTris; }
        const NiGeometryData::TPtrAllocation<NiPoint3>& QVerts() const { return Verts; }
        const NiGeometryData::TPtrAllocation<NiPoint2>& QTexCoords() const { return TexCoords; }
        unsigned short* QTriIndices() const { return pTriIndices; }
        const NiGeometryData::TPtrAllocation<NiColorA>& QVertColors() const { return VertColors; }
        const NiGeometryData::TPtrAllocation<NiPoint3> QNormals() const { return Normals; }
        bool QTangentSpace() const { return bTangentSpace; }

        unsigned short usNumVerts;
        unsigned short usNumTris;
        NiGeometryData::TPtrAllocation<NiPoint3> Verts;
        NiGeometryData::TPtrAllocation<NiPoint2> TexCoords;
        unsigned short* pTriIndices;
        NiGeometryData::TPtrAllocation<NiColorA> VertColors;
        NiGeometryData::TPtrAllocation<NiPoint3> Normals;
        NiBound Bound;
        bool bFreeResources;
        bool bTangentSpace;
        unsigned char unknown042[0xe];
    };
}

// src: PDB 1.10.155 (enumeration MEM_CONTEXT, the enumerator the code sets)
enum MEM_CONTEXT
{
    MC_RESOURCE_PROCEDURALGEOMETRY = 0x2d
};

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS);   // the kit's Setting.h declares the thread's context as uint32_t
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

class NiTexture;
namespace BSGraphics
{
    class Texture;
}


extern IRendererResourceManager* IRendererResourceManager_pInstance;   // IRendererResourceManager::pInstance (src: PDB 1.10.155)

namespace BSProceduralGeometry
{

BSDynamicTriShape* CreateDynamicTriShape(Geometry& arGeom)
{
    AutoMemContext memContext(MC_RESOURCE_PROCEDURALGEOMETRY, false, __FILE__, __LINE__);
    // Q14: the copy of the geometry's vertex allocation, kept for the bytes (the PDB lists no such local)
    NiGeometryData::TPtrAllocation<NiPoint3> verts = arGeom.QVerts();
    // Q14: the copy of the geometry's texture-coordinate allocation, kept for the bytes (the PDB lists no such local)
    NiGeometryData::TPtrAllocation<NiPoint2> texCoords = arGeom.QTexCoords();
    // Q14: the copy of the geometry's vertex-colour allocation, kept for the bytes (the PDB lists no such local)
    NiGeometryData::TPtrAllocation<NiColorA> vertColors = arGeom.QVertColors();
    NiPoint3* pNormals = 0;
    NiPoint3* pTangents = 0;
    NiPoint3* pBitangents = 0;
    if (arGeom.QTangentSpace())
    {
        pNormals = arGeom.QNormals().Ptr;
        pTangents = pNormals + arGeom.QNumVerts();
        pBitangents = pNormals + arGeom.QNumVerts() * 2;
    }
    BSDynamicTriShape* apTriShape = IRendererResourceManager_pInstance->CreateDynamicTriShape(
        1,
        arGeom.QNumTris(),
        arGeom.QTriIndices(),
        arGeom.QNumVerts(),
        verts.Ptr,
        texCoords.Ptr,
        0,
        pNormals,
        pTangents,
        pBitangents,
        vertColors.Ptr,
        0,
        0,
        0,
        0,
        0);
    arGeom.bFreeResources = false;
    return apTriShape;
}

}
