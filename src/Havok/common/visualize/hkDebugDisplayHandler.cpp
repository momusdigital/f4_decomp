// Functions of Havok/common/visualize/hkDebugDisplayHandler in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include "havok_base.h"
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>
#include <Windows.h>
#include "shared/ValueBuffer.h"
#include "shared/hkFixedArray.h"

// @f4 0x1419cf680  Havok/common/visualize/hkDebugDisplayHandler.cpp:38
namespace ns_hkDebugDisplayHandler_updateGeometry {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplayHandler.h, Common/Base/Math/Matrix/hkMatrix4f.h,
// Common/Base/Math/Vector/hkVector4f.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h,
// Common/Base/Types/hkBaseDefs.h, Common/Base/Types/Color/hkColor.h, Common/Base/Types/Geometry/hkGeometry.h

typedef unsigned __int64 hkUlong;
typedef __m128 hkQuadFloat32;



class hkDisplayGeometry;

class hkColor
{
public:
    typedef unsigned int Argb;
};

struct hkGeometry
{
    enum GeometryType
    {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
};



class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}

    virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform,
                                 hkUlong id, int tag, hkUlong shapeIdHint,
                                 hkGeometry::GeometryType createDyanamicGeometry) = 0;
    virtual hkResult addGeometryInstance(hkUlong origianalGeomId, const hkTransformf& transform, hkUlong id, int tag,
                                         hkUlong shapeIdHint) = 0;
    virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isEnabled, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(hkColor::Argb color, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryTransparency(float alpha, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransformf& transform, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f& transform, hkUlong id, int tag) = 0;
    // src: PC_PDB_2019 0x1419cf680
    hkResult updateGeometry(const hkQsTransformf& transform, hkUlong id, int tag);
};

// src: PC_PDB_2019 0x1419cf680 (function name)
// src: PDB 1.10.155 (local name)
hkResult hkDebugDisplayHandler::updateGeometry(const hkQsTransformf& transform, hkUlong id, int tag)
{
    hkMatrix4f transformAsMatrix;
    transformAsMatrix.set(transform);
    return updateGeometry(transformAsMatrix, id, tag);
}
}   // namespace ns_hkDebugDisplayHandler_updateGeometry

// @f4 0x1419cf6e0  Havok/common/visualize/hkDebugDisplayHandler.cpp:26
namespace ns_hkDebugDisplayHandler_updateGeometries {
// src: Havok 2014.1.0 SDK, Common/Visualize/hkDebugDisplayHandler.h, Common/Base/Math/Matrix/hkTransformf.h,
// Common/Base/Math/Matrix/hkRotationf.h, Common/Base/Math/Matrix/hkMatrix3f.h, Common/Base/Math/Vector/hkVector4f.h,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h,
// Common/Base/Types/Color/hkColor.h, Common/Base/Types/Geometry/hkGeometry.h

typedef unsigned __int64 hkUlong;
typedef __m128 hkQuadFloat32;



class hkDisplayGeometry;

class hkColor
{
public:
    typedef unsigned int Argb;
};

struct hkGeometry
{
    enum GeometryType
    {
        GEOMETRY_STATIC,
        GEOMETRY_DYNAMIC_VERTICES,
    };
};





class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler() {}

    virtual hkResult addGeometry(hkDisplayGeometry* geometry, hkUlong id, int tag, hkUlong shapeIdHint);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>& geometries, const hkTransformf& transform,
                                 hkUlong id, int tag, hkUlong shapeIdHint,
                                 hkGeometry::GeometryType createDyanamicGeometry) = 0;
    virtual hkResult addGeometryInstance(hkUlong origianalGeomId, const hkTransformf& transform, hkUlong id, int tag,
                                         hkUlong shapeIdHint) = 0;
    virtual hkResult setGeometryPickable(hkBool isPickable, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryVisibility(int geometryIndex, bool isEnabled, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryColor(hkColor::Argb color, hkUlong id, int tag) = 0;
    virtual hkResult setGeometryTransparency(float alpha, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkTransformf& transform, hkUlong id, int tag) = 0;
    virtual hkResult updateGeometry(const hkMatrix4f& transform, hkUlong id, int tag) = 0;
    // src: PC_PDB_2019 0x1419cf6e0
    virtual hkResult updateGeometries(const hkTransformf* transforms, const hkUlong* ids, int numIds, int tag);
};

// src: PC_PDB_2019 0x1419cf6e0 (function name)
// src: PDB 1.10.155 (parameter names)
hkResult hkDebugDisplayHandler::updateGeometries(const hkTransformf* transforms, const hkUlong* ids, int numIds, int tag)
{
    for (int i = 0; i < numIds; i++)
    {
        if (updateGeometry(transforms[i], ids[i], tag) == HK_FAILURE)
        {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkDebugDisplayHandler_updateGeometries

// @f4 0x1419cf790  Havok/common/visualize/hkDebugDisplayHandler.cpp:46
namespace ns_hkDebugDisplayHandler_skinGeometry {
class hkDebugDisplayHandler {
public:
    virtual hkResult v0() = 0;
    virtual hkResult v1() = 0;
    virtual hkResult v2() = 0;
    virtual hkResult addGeometryInstance() = 0;
    virtual hkResult setGeometryPickable() = 0;
    virtual hkResult setGeometryVisibility() = 0;
    virtual hkResult setGeometryColor() = 0;
    virtual hkResult setGeometryTransparency() = 0;
    virtual hkResult v8() = 0;
    virtual hkResult v9() = 0;
    virtual hkResult updateGeometries() = 0;
    virtual hkResult skinGeometry(hkUint64* ids, int numIds, const hkMatrix4f* poseModel, int numPoseModel, const hkMatrix4f& worldFromModel, int tag) = 0;

    hkResult skinGeometry(hkUint64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag);
};

// src: PC_PDB_2019 0x1419cf790
hkResult hkDebugDisplayHandler::skinGeometry(hkUint64* ids, int numIds, const hkQsTransformf* poseModel, int numPoseModel, const hkQsTransformf& worldFromModel, int tag)
{
    hkMatrix4f* poseModelAsMatrix = hkAllocateStack<hkMatrix4f>(numPoseModel);
    for (int i = 0; i < numPoseModel; i++)
        poseModelAsMatrix[i].set(poseModel[i]);
    hkMatrix4f worldFromModelAsMatrix;
    worldFromModelAsMatrix.set(worldFromModel);
    hkResult res = skinGeometry(ids, numIds, poseModelAsMatrix, numPoseModel, worldFromModelAsMatrix, tag);
    hkDeallocateStack(poseModelAsMatrix, numPoseModel);
    return res;
}
}   // namespace ns_hkDebugDisplayHandler_skinGeometry

// @f4 0x1419cf930  Havok/common/visualize/hkDebugDisplayHandler.cpp:61
namespace ns_hkDebugDisplayHandler_displayFrame_hkQsTransformf {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












// hkColor::RED, hkColor::GREEN, hkColor::BLUE
extern const hkColor::Argb hkColor_RED;
extern const hkColor::Argb hkColor_GREEN;
extern const hkColor::Argb hkColor_BLUE;

class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

    void displayArrow(const hkVector4f& from, const hkVector4f& dir, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);

};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);

    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// The three local axes of the frame as red, green and blue arrows of the given length.
// src: PC_PDB_2019 0x1419cf930
void hkDebugDisplayHandler::displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag)
{
    hkVector4f vec;
    vec.setZero();
    hkVector4f ZERO; ZERO.setTransformedPos(worldFromLocal, vec);
    vec.set(size, 0, 0, 0);
    hkVector4f X; X.setTransformedPos(worldFromLocal, vec);
    vec.set(0, size, 0, 0);
    hkVector4f Y; Y.setTransformedPos(worldFromLocal, vec);
    vec.set(0, 0, size, 0);
    hkVector4f Z; Z.setTransformedPos(worldFromLocal, vec);

    hkVector4f dirX; dirX.setSub(X, ZERO);
    hkVector4f dirY; dirY.setSub(Y, ZERO);
    hkVector4f dirZ; dirZ.setSub(Z, ZERO);

    displayArrow(ZERO, dirX, hkColor_RED, id, tag);
    displayArrow(ZERO, dirY, hkColor_GREEN, id, tag);
    displayArrow(ZERO, dirZ, hkColor_BLUE, id, tag);
}
}   // namespace ns_hkDebugDisplayHandler_displayFrame_hkQsTransformf

// @f4 0x1419cfa90  Havok/common/visualize/hkDebugDisplayHandler.cpp:86
namespace ns_hkDebugDisplayHandler_displayFrame_hkTransformf {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}












class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayFrame(const hkQsTransformf& worldFromLocal, float size, int id, int tag);
    void displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag);
};

class hkDebugDisplay : public hkReferencedObject
{
public:
    void displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);
    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);


    hkArray<hkDebugDisplayHandler*, hkContainerHeapAllocator> m_debugDisplayHandlers;
};

// src: PC_PDB_2019 0x1419cfa90
void hkDebugDisplayHandler::displayFrame(const hkTransformf& worldFromLocal, float size, int id, int tag)
{
    hkQsTransformf t;
    t.setFromTransform(worldFromLocal);
    displayFrame(t, size, id, tag);
}
}   // namespace ns_hkDebugDisplayHandler_displayFrame_hkTransformf

// @f4 0x1419cfaf0  Havok/common/visualize/hkDebugDisplayHandler.cpp:93
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkDebugDisplayHandler_displayArrow {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkDisplayGeometry;
class hkDebugDisplayHandler {
public:
    virtual ~hkDebugDisplayHandler();
    virtual hkResult addGeometry(hkDisplayGeometry*, hkUlong, int, hkUlong);
    virtual hkResult addGeometry(const hkArrayBase<hkDisplayGeometry*>&, const hkTransformf&, hkUlong, int, hkUlong, int);
    virtual hkResult addGeometryInstance(hkUlong,const hkTransformf&,hkUlong,int,hkUlong);
    virtual hkResult setGeometryPickable(hkBool,hkUlong,int);
    virtual hkResult setGeometryVisibility(int,bool,hkUlong,int);
    virtual hkResult setGeometryColor(unsigned,hkUlong,int);
    virtual hkResult setGeometryTransparency(float,hkUlong,int);
    virtual hkResult updateGeometry(const hkTransformf&,hkUlong,int);
    virtual hkResult updateGeometry(const hkMatrix4f&,hkUlong,int);
    virtual hkResult updateGeometries(const hkTransformf*,const hkUlong*,int,int);
    virtual hkResult skinGeometry(hkUlong*,int,const hkMatrix4f*,int,const hkMatrix4f&,int);
    virtual void addTextureSearchPath(const char*);
    virtual void displayOperation13();
    virtual hkResult removeGeometry(hkUlong,int,hkUlong);
    virtual hkResult updateCamera(const hkVector4f&,const hkVector4f&,const hkVector4f&,float,float,float,const char*);
    virtual hkResult displayPoint(const hkVector4f&,unsigned,int,int);
    virtual hkResult displayLine(const hkVector4f&,const hkVector4f&,unsigned,int,int)=0;
    void displayArrow(const hkVector4f&,const hkVector4f&,unsigned,int,int);
};
// src: PC_PDB_2019 0x1419cfaf0
void hkDebugDisplayHandler::displayArrow(const hkVector4f& from, const hkVector4f& dir, unsigned color, int id, int tag) {
    if (dir.lengthSquared<3>().getReal() >= 1.192092896e-7f) {
        hkVector4f to, perp, cross, center, p0, p1, p2, p3;
        to.setAdd(from,dir);
        hkVector4fUtil::calculatePerpendicularVector(dir,perp);
        perp.normalize<3>();
        cross.setCross(dir,perp);
        perp.mul(dir.length<3>());
        hkSimdFloat32 fraction=hkSimdFloat32::fromFloat(0.85f);
        hkSimdFloat32 width=hkSimdFloat32::fromFloat(1.0f-0.85f);
        center.setInterpolate(from,to,fraction);
        p0.setAddMul(center,perp,width);
        p1.setAddMul(center,perp,-width);
        p2.setAddMul(center,cross,width);
        p3.setAddMul(center,cross,-width);
        displayLine(from,to,color,id,tag);
        displayLine(to,p0,color,id,tag);
        displayLine(to,p1,color,id,tag);
        displayLine(to,p2,color,id,tag);
        displayLine(to,p3,color,id,tag);
    }
}
}   // namespace ns_hkDebugDisplayHandler_displayArrow
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1419cfe60  Havok/common/visualize/hkDebugDisplayHandler.cpp:123
namespace ns_hkDebugDisplayHandler_displayStar {
typedef uint32_t hkUint32;



namespace hkColor
{
    typedef hkUint32 Argb;
}


class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual hkResult displayLine(const hkVector4f& start, const hkVector4f& end, hkColor::Argb color, int id, int tag);

    void displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag);
};

// Three axis-aligned lines of length 2*scale crossing at position.
// src: PC_PDB_2019 0x1419cfe60
void hkDebugDisplayHandler::displayStar(const hkVector4f& position, float scale, hkColor::Argb color, int id, int tag)
{
    for (int k = 0; k < 3; k++)
    {
        hkVector4f star;
        star.setZero();
        star(k) = scale;
        hkVector4f pt1;
        pt1.setAdd(position, star);
        hkVector4f pt2;
        pt2.setSub(position, star);
        displayLine(pt1, pt2, color, id, tag);
    }
}
}   // namespace ns_hkDebugDisplayHandler_displayStar

// @f4 0x1419d0360  Havok/common/visualize/hkDebugDisplayHandler.cpp:201
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkDebugDisplayHandler_displayLocalSpacePose {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkDebugDisplayHandler::displayLocalSpacePose (0x1419d0360, 596 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?displayLocalSpacePose@hkDebugDisplayHandler@@QEAAXHPEBFPEBVhkQsTransformf@@AEBV2@IHH@Z
// signature:  public: void __cdecl hkDebugDisplayHandler::displayLocalSpacePose(int,short const *,class hkQsTransformf const *,class hkQsTransformf const &,unsigned int,int,int)
// params:     int numTransforms, short const * parentIndices, hkQsTransformf const * localSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag
// locals:     (none)  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141506f20 hkLifoAllocator::allocateFromNewSlab
// callee:     0x1419cff30 hkDebugDisplayHandler::displayModelSpacePose
// callee:     0x141507190 hkLifoAllocator::slowBlockFree
//   note:     hkLifoAllocator::allocateFromNewSlab is a member of the shared hkLifoAllocator: protected: void * __cdecl hkLifoAllocator::allocateFromNewSlab(int)
//   note:     hkLifoAllocator::slowBlockFree is a member of the shared hkLifoAllocator: protected: void __cdecl hkLifoAllocator::slowBlockFree(void *,int)
// lines:      13 statement groups from the dev PDB line table (1.10.155 rva 0x19d0350, relocations only)
//   +0x00..+0x1e hkdebugdisplayhandler.cpp:201  9 ins
//   +0x1f..+0x24 hkdebugdisplayhandler.cpp:203  1 ins
//   +0x25..+0x2d hkdebugdisplayhandler.cpp:201  3 ins
//   +0x2e..+0x68 hkdebugdisplayhandler.cpp:203  18 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?allocateFromNewSlab@hkLifoAllocator@@IEAAPEAXH@Z
//   +0x69..+0x8f hkdebugdisplayhandler.cpp:205  9 ins
//   +0x90..+0x94 hkdebugdisplayhandler.cpp:207  1 ins
//   +0x95..+0xa9 hkdebugdisplayhandler.cpp:209  7 ins
//   +0xaa..+0xb2 hkdebugdisplayhandler.cpp:210  2 ins
//   +0xb3..+0xb9 hkdebugdisplayhandler.cpp:205  2 ins
//   +0xba..+0x1a5 hkdebugdisplayhandler.cpp:210  67 ins
//   +0x1a6..+0x1b3 hkdebugdisplayhandler.cpp:205  3 ins
//   +0x1b4..+0x1f2 hkdebugdisplayhandler.cpp:214  13 ins  calls ?displayModelSpacePose@hkDebugDisplayHandler@@QEAAXHPEBFPEBV
//   +0x1f3..+0x253 hkdebugdisplayhandler.cpp:215  25 ins  calls qword ptr [rip -> __imp_TlsGetValue], ?slowBlockFree@hkLifoAllocator@@IEAAXPEAXH@Z
//   statement order: 201 203 201 203 205 207 209 210 205 210 205 214 215
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkDebugDisplayHandler.obj  (module hkDebugDisplayHandler.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Common/Visualize/hkDebugDisplayHandler.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuCommon/Visualize/hkVisualize.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_COMMON_BUILD _UNICODE UNICODE
// class hdr:  Havok/common/visualize/hkdebugdisplayhandler.h:45
// types:      1 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkDebugDisplayHandler;
// Havok/common/visualize/hkdebugdisplayhandler.h:45  (size 0x8)
class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();   // the vptr at 0 (declared only)
    void displayLocalSpacePose(int numTransforms, short const * parentIndices, hkQsTransformf const * localSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag);   // the target
    void displayModelSpacePose(int numTransforms, short const * parentIndices, hkQsTransformf const * modelSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag);   // callee 0x1419cff30
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hkDebugDisplayHandler hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 8 ? 1 : -1];

extern const hkQsTransformf hkQsTransformf_identityStorage_2;

void hkDebugDisplayHandler::displayLocalSpacePose(int numTransforms, short const * parentIndices, hkQsTransformf const * localSpacePose, hkQsTransformf const & worldFromModel, unsigned int color, int id, int tag)
{
    hkQsTransformf* modelSpacePose = hkAllocateStack<hkQsTransformf>(numTransforms);
    for (int i = 0; i < numTransforms; i++)
    {
        int p = parentIndices[i];
        const hkQsTransformf& parent = (p != -1) ? modelSpacePose[p] : hkQsTransformf_identityStorage_2;
        modelSpacePose[i].setMul(parent, localSpacePose[i]);
    }
    displayModelSpacePose(numTransforms, parentIndices, modelSpacePose, worldFromModel, color, id, tag);
    hkDeallocateStack(modelSpacePose, numTransforms);
}
}   // namespace ns_hkDebugDisplayHandler_displayLocalSpacePose
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419d07b0  Havok/common/visualize/hkDebugDisplayHandler.cpp:247
namespace ns_hkDebugDisplayHandler_addGeometryHash {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;


namespace hkColor
{
    typedef hkUint32 Argb;
}

class hkDisplayGeometryBuilder;



// hkVector4f constant HK_QUADREAL_MAX and hkTransformf::getIdentity()
extern const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;


class hkDebugDisplayHandler
{
public:
    virtual ~hkDebugDisplayHandler();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    // Slot 35: adds geometry built on demand by the builder, keyed by hash, with its bounds, color and transform.
    virtual hkResult addGeometryHashWithBounds(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash,
                                               const hkAabb& aabb, hkColor::Argb color, const hkTransformf& transform, hkUlong id, int tag);

    hkResult addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash, hkUlong id, int tag);
};

// Adds hashed lazily-built geometry with empty bounds, no color and the identity transform.
// src: PC_PDB_2019 0x1419d07b0
hkResult hkDebugDisplayHandler::addGeometryHash(const hkReferencedObject* source, hkDisplayGeometryBuilder* builder, const hkUlong& hash, hkUlong id, int tag)
{
    hkAabb dummy;
    dummy.setEmpty();
    return addGeometryHashWithBounds(source, builder, hash, dummy, 0, g_vectorfConstants_29_m128_f32_0, id, tag);
}
}   // namespace ns_hkDebugDisplayHandler_addGeometryHash

// @f4 0x1419d0850  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkMatrix4f {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_hkMatrix4f(int n)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(n * 64);
}
}   // namespace ns_hkAllocateStack_hkMatrix4f

// @f4 0x1419d08a0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkMatrix4f {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};


template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x1419d08a0
template<>
void hkDeallocateStack<hkMatrix4f>(hkMatrix4f* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkMatrix4f) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(ptr, rounded);
}
}   // namespace ns_hkDeallocateStack_hkMatrix4f

// @f4 0x1419d09b0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkMatrix4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;


class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};


template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x1419d09b0
template <>
hkLocalBuffer<hkMatrix4f>::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMatrix4f*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMatrix4f))));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkMatrix4f_ctor

// @f4 0x1419d0a20  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkDisplayGeometry_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a20)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDisplayGeometry_hkContainerHeapAllocator_dtor

// @f4 0x1419d0a90  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkDisplayGeometry_1_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0a90)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkDisplayGeometry_1_hkContainerHeapAllocator_dtor

// @f4 0x1419d0af0  Havok/common/base/container/array/hkarray.h:389
namespace ns_hkInplaceArray_hkDisplayGeometry_8_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0af0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_hkDisplayGeometry_8_hkContainerHeapAllocator_dtor

// @f4 0x1419d0b50  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkMatrix4f_dtor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};


// src: PC_PDB_2019 0x1419d0b50
template <>
hkLocalBuffer<hkMatrix4f>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkMatrix4f)) + 127) & ~127;
    hkMatrix4f* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace ns_hkLocalBuffer_hkMatrix4f_dtor

// @f4 0x1419d0c00  Havok/common/base/container/array/hkarray.inl:169
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkDisplayGeometry_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}

// @f4 0x1419d0c90  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDisplayGeometry_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419d0c90)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDisplayGeometry_hkContainerHeapAllocator_clearAndDeallocate
