// Functions of bsmain/BSGeometryConstructor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>
#include "shared/ArrayCount.h"
#include "shared/InitializedOwner.h"
#include "shared/Member28_Object.h"
#include "shared/NiColorA.h"
#include "shared/RefCounted.h"
#include "shared/Vector3.h"
#include "shared/BSShapeConstructor.h"
#include "types/NiNode.h"
#include "types/BSNiTriShapeConstructor.h"
#include "types/BSNiLinesConstructor.h"
#include "types/BSGeometryConstructor.h"

// @f4 0x141ce1f20  bsmain/BSGeometryConstructor.cpp:23
uint64_t BSNiTriShapeConstructor_ctor();
uint64_t BSNiLinesConstructor_ctor(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSGeometryConstructor_ctor(uint64_t self, uint64_t apParent)
{
    BSNiTriShapeConstructor_ctor();
    BSNiLinesConstructor_ctor(self + 0x28, apParent);
    *reinterpret_cast<uint64_t*>(self + 0x50) = apParent;
    if (apParent == 0) {
        return self;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(apParent)->value);
    return self;
}

// @f4 0x141ce1f70  bsmain/BSGeometryConstructor.cpp:28
namespace ns_BSGeometryConstructor_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct BSGeometryConstructor
{
	char pad00[0x28];
	BSNiLinesConstructor LinesConstructor;
	NiRefObject* spParentNode;
};
void BSNiLinesConstructor_dtor(void* apThis);
void BSNiTriShapeConstructor_dtor(BSGeometryConstructor* apThis);

void BSGeometryConstructor_dtor(BSGeometryConstructor* apThis)
{
	if (NiRefObject* p50 = apThis->spParentNode)
	{
		if (_InterlockedDecrement(&p50->m_uiRefCount) == 0)
			p50->DeleteThis();
	}
	BSNiLinesConstructor_dtor(&apThis->LinesConstructor);
	BSNiTriShapeConstructor_dtor(apThis);
}
}   // namespace ns_BSGeometryConstructor_dtor

// @f4 0x141ce1fb0  bsmain/BSGeometryConstructor.cpp:38
namespace ns_BSGeometryConstructor_AddSphere {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSSphereConstructor_vftable[];

uint64_t BSGeometryConstructor_AddSphere(uint64_t self, float afRadius, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation, uint64_t auiIterations)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 sphereConstructor;
    sphereConstructor.value2 = afRadius;
    sphereConstructor.value1 = reinterpret_cast<uintptr_t>(BSSphereConstructor_vftable);
    sphereConstructor.value3 = static_cast<uint32_t>(auiIterations);
    BSGeometryConstructor_AddShape(self, reinterpret_cast<uintptr_t>(&sphereConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&sphereConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddSphere

// @f4 0x141ce2000  bsmain/BSGeometryConstructor.cpp:50
namespace ns_BSGeometryConstructor_AddWireSphere {
uint64_t BSGeometryConstructor_AddWireShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSSphereConstructor_vftable[];

uint64_t BSGeometryConstructor_AddWireSphere(uint64_t self, float afRadius, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation, uint64_t auiIterations)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 sphereConstructor;
    sphereConstructor.value2 = afRadius;
    sphereConstructor.value1 = reinterpret_cast<uintptr_t>(BSSphereConstructor_vftable);
    sphereConstructor.value3 = static_cast<uint32_t>(auiIterations);
    BSGeometryConstructor_AddWireShape(self, reinterpret_cast<uintptr_t>(&sphereConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&sphereConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddWireSphere

// @f4 0x141ce2050  bsmain/BSGeometryConstructor.cpp:63
namespace ns_BSGeometryConstructor_AddCylinder {
extern "C" void* BSCylinderConstructor_vftable;
extern "C" void BSGeometryConstructor_AddShape(void* self, void* desc, void* a, void* b, void* c);
extern "C" void BSShapeConstructor_dtor(void* self);

struct BSCylinderConstructor {
    void* vtable;
    float fTopRadius;
    float fBottomRadius;
    float fHeight;
    uint32_t u14;
    uint8_t b18;
};

extern "C" void BSGeometryConstructor_AddCylinder(BSGeometryConstructor* self, float afRadius, float afHeight, void* arCenter, void* arColor, void* arOrientation)
{
    BSCylinderConstructor cylinderConstructor;
    cylinderConstructor.vtable = &BSCylinderConstructor_vftable;
    cylinderConstructor.fTopRadius = afRadius;
    cylinderConstructor.fBottomRadius = afRadius;
    cylinderConstructor.fHeight = afHeight;
    cylinderConstructor.u14 = 0x24;
    cylinderConstructor.b18 = 0;
    BSGeometryConstructor_AddShape(self, &cylinderConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&cylinderConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddCylinder

// @f4 0x141ce20c0  bsmain/BSGeometryConstructor.cpp:75
namespace ns_BSGeometryConstructor_AddTube {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSCylinderConstructor_vftable[];

uint64_t BSGeometryConstructor_AddTube(uint64_t self, float afRadius, float afHeight, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        float value4;
        uint32_t value5;
        uint8_t value6;
    };
    LocalHelperState1 cylinderConstructor;
    cylinderConstructor.value2 = afRadius;
    cylinderConstructor.value3 = afRadius;
    cylinderConstructor.value4 = afHeight;
    cylinderConstructor.value1 = reinterpret_cast<uintptr_t>(BSCylinderConstructor_vftable);
    cylinderConstructor.value5 = 0x24;
    cylinderConstructor.value6 = 1;
    BSGeometryConstructor_AddShape(self, reinterpret_cast<uintptr_t>(&cylinderConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&cylinderConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddTube

// @f4 0x141ce2130  bsmain/BSGeometryConstructor.cpp:88
namespace ns_BSGeometryConstructor_AddCone_NiMatrix3 {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSCylinderConstructor_vftable[];

uint64_t BSGeometryConstructor_AddCone(uint64_t self, float afTopRadius, float afBottomRadius, float afHeight, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        float value4;
        uint32_t value5;
        uint8_t value6;
    };
    LocalHelperState1 coneConstructor;
    coneConstructor.value2 = afTopRadius;
    coneConstructor.value3 = afBottomRadius;
    coneConstructor.value4 = afHeight;
    coneConstructor.value1 = reinterpret_cast<uintptr_t>(BSCylinderConstructor_vftable);
    coneConstructor.value5 = 0x24;
    coneConstructor.value6 = 0;
    BSGeometryConstructor_AddShape(self, reinterpret_cast<uintptr_t>(&coneConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&coneConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddCone_NiMatrix3

// @f4 0x141ce24c0  bsmain/BSGeometryConstructor.cpp:130
namespace ns_BSGeometryConstructor_AddRoundedCone {


extern "C" const void* const BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_vftable[];

extern "C" void BSGeometryConstructor_AddShape(void* self, void* shape, const NiPoint3& center,
                              const NiColorA& color, const NiMatrix3& orientation);
extern "C" void BSShapeConstructor_dtor(void* self);

class BSGeometryConstructor {
public:
    void AddRoundedCone(float afAngle, float afHeight, const NiPoint3& arCenter,
                        const NiColorA& arColor, const NiMatrix3& arOrientation);
};

// src: PC_PDB_2019 0x141ce24c0
void BSGeometryConstructor::AddRoundedCone(float afAngle, float afHeight,
                                           const NiPoint3& arCenter, const NiColorA& arColor,
                                           const NiMatrix3& arOrientation)
{
    char functorStorage[8];
    struct ConeConstructor {
        const void* const* vtable;
        void* functor;
    } coneConstructor;

    coneConstructor.vtable = BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_vftable;
    coneConstructor.functor = functorStorage;

    BSGeometryConstructor_AddShape(this, &coneConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&coneConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddRoundedCone

// @f4 0x141ce2520  bsmain/BSGeometryConstructor.cpp:144
namespace ns_BSGeometryConstructor_AddCapsule_NiMatrix3 {
struct ShapeMesh;
struct ShapeTransform;
struct ShapeColor;
struct ShapeMaterial;

struct CapsuleMeshBuilder
{
    const void* vtable;
    float radius;
    float length;
    uint32_t segments;
};

extern const void* BSCapsuleConstructor_vftable[];
void BSGeometryConstructor_AddShape(ShapeMesh* mesh, CapsuleMeshBuilder* builder,
    const ShapeTransform* transform, const ShapeColor* color, const ShapeMaterial* material);
void BSShapeConstructor_dtor(CapsuleMeshBuilder* builder);

void BSGeometryConstructor_AddCapsule(ShapeMesh* mesh, float afRadius, float afHeight,
    const ShapeTransform* arCenter, const ShapeColor* arColor, const ShapeMaterial* arOrientation)
{
    CapsuleMeshBuilder capsuleConstructor;
    capsuleConstructor.radius = afRadius;
    capsuleConstructor.length = afHeight;
    capsuleConstructor.vtable = BSCapsuleConstructor_vftable;
    capsuleConstructor.segments = 36;
    BSGeometryConstructor_AddShape(mesh, &capsuleConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&capsuleConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddCapsule_NiMatrix3

// @f4 0x141ce2700  bsmain/BSGeometryConstructor.cpp:170
namespace ns_BSGeometryConstructor_AddWireCapsule_NiMatrix3 {
extern "C" void* BSCapsuleConstructor_vftable;
extern "C" void BSGeometryConstructor_AddWireShape(void* self, void* desc, void* a, void* b, void* c);
extern "C" void BSShapeConstructor_dtor(void* self);

struct BSCapsuleConstructor {
    void* vtable;
    float fRadius;
    float fHeight;
    uint32_t uiSlices;
};

extern "C" void BSGeometryConstructor_AddWireCapsule(BSCapsuleConstructor* self, float afRadius, float afHeight, void* arCenter, void* arColor, void* arOrientation, void* p4)
{
    struct {
        void* vtable;
        float fRadius;
        float fHeight;
        uint32_t uiSlices;
    } capsuleConstructor;
    capsuleConstructor.vtable = &BSCapsuleConstructor_vftable;
    capsuleConstructor.fRadius = afRadius;
    capsuleConstructor.fHeight = afHeight;
    capsuleConstructor.uiSlices = 0x14;
    BSGeometryConstructor_AddWireShape(self, &capsuleConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&capsuleConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddWireCapsule_NiMatrix3

// @f4 0x141ce28e0  bsmain/BSGeometryConstructor.cpp:195
namespace ns_BSGeometryConstructor_AddBox {
struct Arg1;
struct Localm28;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

struct Localm28
{
	void** pVtable;
	float f8;
	float fc;
	float f10;
};

extern void* BSBoxConstructor_vftable[];
void BSGeometryConstructor_AddShape(float, void*, unsigned __int64, unsigned __int64, unsigned __int64);
void BSShapeConstructor_dtor(void*);

void BSGeometryConstructor_AddBox(void*, Arg1* arExtents, unsigned __int64 arCenter, unsigned __int64 arColor, unsigned __int64 arOrientation)
{
	Localm28 boxConstructor;
	float v0 = arExtents->f0;
	float v1 = arExtents->f4;
	boxConstructor.pVtable = BSBoxConstructor_vftable;
	boxConstructor.f8 = v0;
	float v2 = arExtents->f8;
	boxConstructor.fc = v1;
	boxConstructor.f10 = v2;
	BSGeometryConstructor_AddShape(v2, &boxConstructor, arCenter, arColor, arOrientation);
	BSShapeConstructor_dtor(&boxConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddBox

// @f4 0x141ce2940  bsmain/BSGeometryConstructor.cpp:206
namespace ns_BSGeometryConstructor_AddWireBox {
class BSGeometryConstructor;
class BSBoxConstructor
{
public:
    BSBoxConstructor(float ix, float iy, float iz) : x(ix), y(iy), z(iz) {}
    virtual void Construct();

    float x;
    float y;
    float z;
};

extern void BSGeometryConstructor_AddWireShape(void* self, BSBoxConstructor* box, void* a3, void* a4, void* a5);
extern void BSShapeConstructor_dtor(BSBoxConstructor* box);

void BSGeometryConstructor_AddWireBox(BSGeometryConstructor* self, const float* arExtents, void* arCenter, void* arColor, void* arOrientation)
{
    BSBoxConstructor boxConstructor(arExtents[0], arExtents[1], arExtents[2]);
    BSGeometryConstructor_AddWireShape(self, &boxConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&boxConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddWireBox

// @f4 0x141ce29a0  bsmain/BSGeometryConstructor.cpp:219
namespace ns_BSGeometryConstructor_AddOrientedBox {
struct NiPoint3;
struct Object2;

struct NiPoint3
{
    float x; // +0x0
    float y; // +0x4
    float z; // +0x8
};

struct Object2
{
    float m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
};

struct StackObj30
{
    void* m0; // +0x0
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
};

extern unsigned char BSOrientedBoxConstructor_vftable[];
extern unsigned char NiPoint3_ZERO[];
void BSGeometryConstructor_AddShape(float, void*, void*, void*, void*);
void BSShapeConstructor_dtor(void*);

void BSGeometryConstructor_AddOrientedBox(void* __restrict apArg1, const NiPoint3& arLeftVertex, Object2* __restrict arRightVertex, float afDepth, float afHeight, void* arColor, void* arOrientation)
{
    StackObj30 orientedBoxConstructor;
    float value = arLeftVertex.x;
    float value2 = arLeftVertex.y;
    orientedBoxConstructor.m0 = BSOrientedBoxConstructor_vftable;
    orientedBoxConstructor.m8 = value;
    float value3 = arLeftVertex.z;
    orientedBoxConstructor.mc = value2;
    float value4 = arRightVertex->m0;
    orientedBoxConstructor.m10 = value3;
    orientedBoxConstructor.m14 = value4;
    orientedBoxConstructor.m18 = arRightVertex->m4;
    float value5 = arRightVertex->m8;
    orientedBoxConstructor.m24 = afHeight;
    orientedBoxConstructor.m20 = afDepth;
    orientedBoxConstructor.m1c = value5;
    BSGeometryConstructor_AddShape(afHeight, &orientedBoxConstructor, NiPoint3_ZERO, arColor, arOrientation);
    BSShapeConstructor_dtor(&orientedBoxConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddOrientedBox

// @f4 0x141ce2b00  bsmain/BSGeometryConstructor.cpp:244
namespace ns_BSGeometryConstructor_AddArrow {
struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3(const NiPoint3& a, const NiPoint3& b) : x(b.x - a.x), y(b.y - a.y), z(b.z - a.z) {}
};


class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float w, const NiPoint3& d) : delta(d) { width = w; }
    virtual void CreateTriangleData() {}
    float width;
    NiPoint3 delta;
};

struct BSGeometryConstructor {
    uint8_t unk00;
    void AddArrow(const NiPoint3& from, const NiPoint3& to, float width, void* arColor, void* arOrientation);
};

void BSGeometryConstructor_AddShape(BSGeometryConstructor* self, BSShapeConstructor* shape, const NiPoint3* from, void* arg5, void* arg6) throw();

void BSGeometryConstructor::AddArrow(const NiPoint3& arStart, const NiPoint3& arEnd, float afSize, void* arColor, void* arOrientation)
{
    BSArrowConstructor arrowConstructor(afSize, NiPoint3(arStart, arEnd));
    BSGeometryConstructor_AddShape(this, &arrowConstructor, &arStart, arColor, arOrientation);
}
}   // namespace ns_BSGeometryConstructor_AddArrow

// @f4 0x141ce2b80  bsmain/BSGeometryConstructor.cpp:256
namespace ns_BSGeometryConstructor_AddArrow_2 {
struct BSArrowConstructor
{
    virtual void unknown000();
    float fSize;
    Vector3 unknown00c;
};

void BSGeometryConstructor_AddShape(uint64_t object, BSArrowConstructor* arrow, uint64_t target, uint64_t firstInfo, uint64_t secondInfo);
void BSShapeConstructor_dtor(BSArrowConstructor* arrow);

void BSGeometryConstructor_AddArrow_2(uint64_t object, float afSize, const Vector3* arVector, uint64_t arStart, uint64_t arColor, uint64_t arOrientation)
{
    BSArrowConstructor arrowConstructor;
    arrowConstructor.fSize = afSize;
    arrowConstructor.unknown00c = *arVector;
    BSGeometryConstructor_AddShape(object, &arrowConstructor, arStart, arColor, arOrientation);
    BSShapeConstructor_dtor(&arrowConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddArrow_2

// @f4 0x141ce2c80  bsmain/BSGeometryConstructor.cpp:280
namespace ns_BSGeometryConstructor_AddWireArrow_2 {
struct BSArrowConstructor
{
    virtual void unknown000();
    float fSize;
    Vector3 unknown00c;
};

void BSGeometryConstructor_AddWireShape(uint64_t object, BSArrowConstructor* arrow, uint64_t target, uint64_t firstInfo, uint64_t secondInfo);
void BSShapeConstructor_dtor(BSArrowConstructor* arrow);

void BSGeometryConstructor_AddWireArrow(uint64_t object, float afSize, const Vector3* arVector, uint64_t arStart, uint64_t arColor, uint64_t arOrientation)
{
    BSArrowConstructor arrowConstructor;
    arrowConstructor.fSize = afSize;
    arrowConstructor.unknown00c = *arVector;
    BSGeometryConstructor_AddWireShape(object, &arrowConstructor, arStart, arColor, arOrientation);
    BSShapeConstructor_dtor(&arrowConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddWireArrow_2

// @f4 0x141ce2d00  bsmain/BSGeometryConstructor.cpp:290
namespace ns_BSGeometryConstructor_AddCircle {
uint64_t BSGeometryConstructor_AddWireShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSCircleConstructor_vftable[];

uint64_t BSGeometryConstructor_AddCircle(uint64_t self, float afRadius, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        uint32_t value3;
    };
    LocalHelperState1 circleConstructor;
    circleConstructor.value2 = afRadius;
    circleConstructor.value1 = reinterpret_cast<uintptr_t>(BSCircleConstructor_vftable);
    circleConstructor.value3 = 0x24;
    BSGeometryConstructor_AddWireShape(self, reinterpret_cast<uintptr_t>(&circleConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&circleConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddCircle

// @f4 0x141ce2d50  bsmain/BSGeometryConstructor.cpp:302
namespace ns_BSGeometryConstructor_AddRing {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSRingConstructor_vftable[];

uint64_t BSGeometryConstructor_AddRing(uint64_t self, float afInnerRadius, float afOuterRadius, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
        uint32_t value4;
    };
    LocalHelperState1 ringConstructor;
    ringConstructor.value2 = afOuterRadius;
    ringConstructor.value3 = afInnerRadius;
    ringConstructor.value1 = reinterpret_cast<uintptr_t>(BSRingConstructor_vftable);
    ringConstructor.value4 = 0x24;
    BSGeometryConstructor_AddShape(self, reinterpret_cast<uintptr_t>(&ringConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&ringConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddRing

// @f4 0x141ce2db0  bsmain/BSGeometryConstructor.cpp:337
namespace ns_BSGeometryConstructor_AddQuad_float {
uint64_t BSGeometryConstructor_AddShape(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSShapeConstructor_dtor(uint64_t);

extern unsigned char BSFlatQuadConstructor_vftable[];

uint64_t BSGeometryConstructor_AddQuad_float(uint64_t self, float afLength, float afWidth, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation)
{
    struct LocalHelperState1 {
        uint64_t value1;
        float value2;
        float value3;
    };
    LocalHelperState1 quadConstructor;
    quadConstructor.value2 = afLength;
    quadConstructor.value3 = afWidth;
    quadConstructor.value1 = reinterpret_cast<uintptr_t>(BSFlatQuadConstructor_vftable);
    BSGeometryConstructor_AddShape(self, reinterpret_cast<uintptr_t>(&quadConstructor), arCenter, arColor, arOrientation);
    const uint64_t callResult2 = BSShapeConstructor_dtor(reinterpret_cast<uintptr_t>(&quadConstructor));
    return callResult2;
}
}   // namespace ns_BSGeometryConstructor_AddQuad_float

// @f4 0x141ce2e70  bsmain/BSGeometryConstructor.cpp:361
namespace ns_BSGeometryConstructor_AddDisk_2 {
class BSGeometryConstructor;
// Disk-construction request built on the stack before dispatch.  src: RTTI (??_7BSDiskConstructor@@6B@)
class BSDiskConstructor {
public:
    virtual void describe();
    float x;
    float y;
    float z;
    int count;
};

extern "C" void BSGeometryConstructor_AddShape(void* ctx, BSDiskConstructor* obj, uint64_t arg5, uint64_t arg6, uint64_t arg7);
extern "C" void BSShapeConstructor_dtor(BSDiskConstructor* obj);

// src: reasoned name — builds a disk-construction request and hands it to the pipeline.
void BSGeometryConstructor_AddDisk(BSGeometryConstructor* ctx, float afRadius, float afStartAngle, float afEndAngle, uint64_t arCenter, uint64_t arColor, uint64_t arOrientation)
{
    BSDiskConstructor diskConstructor;
    diskConstructor.x = afRadius;
    diskConstructor.y = afStartAngle;
    diskConstructor.z = afEndAngle;
    diskConstructor.count = 0x24;
    BSGeometryConstructor_AddShape(ctx, &diskConstructor, arCenter, arColor, arOrientation);
    BSShapeConstructor_dtor(&diskConstructor);
}
}   // namespace ns_BSGeometryConstructor_AddDisk_2

// @f4 0x141ce31e0  bsmain/BSGeometryConstructor.cpp:420
// src: PC_PDB_2019 0x141ce31e0


extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;

extern void BSGeometryConstructor_TransformVertices(void* self, NiPoint3* out, unsigned int count, NiPoint3 const& input,
    NiMatrix3 const& matrix);
extern void BSNiTriShapeConstructor_AddTriangles(void* self, unsigned int count, NiPoint3 const* vertices,
    NiColorA const& color);

void BSGeometryConstructor_AddTriangle(void* self, NiPoint3 const* apVerts, NiColorA const& arColor) {
    NiPoint3 triangle[3];
    triangle[0].x = apVerts[0].x;
    triangle[0].y = apVerts[0].y;
    triangle[0].z = apVerts[0].z;
    triangle[1].x = apVerts[1].x;
    triangle[1].y = apVerts[1].y;
    triangle[1].z = apVerts[1].z;
    triangle[2].x = apVerts[2].x;
    triangle[2].y = apVerts[2].y;
    triangle[2].z = apVerts[2].z;
    BSGeometryConstructor_TransformVertices(self, triangle, 3, NiPoint3_ZERO, NiMatrix3_IDENTITY);
    BSNiTriShapeConstructor_AddTriangles(self, 3, triangle, arColor);
}

// @f4 0x141ce32a0  bsmain/BSGeometryConstructor.cpp:430




void BSGeometryConstructor_TransformVertices(BSGeometryConstructor* obj, NiPoint3* vertexArray, unsigned int count, const NiPoint3* source, const NiMatrix3& matrix);
void BSNiLinesConstructor_AddLines(BSNiLinesConstructor* obj, unsigned int count, const NiPoint3* vertices, const NiColorA* colors, const bool* flags);

extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;

// src: PC_PDB_2019 0x141ce32a0
void BSGeometryConstructor::AddWireTriangle(const NiPoint3* apVerts, const NiColorA& arColor)
{
    unsigned int boolArray;
    NiPoint3 vertexArray[4];
    NiColorA colorArray[4];

    boolArray = 0x10101;

    vertexArray[0].x = apVerts[0].x;
    vertexArray[0].y = apVerts[0].y;
    vertexArray[0].z = apVerts[0].z;
    vertexArray[1].x = apVerts[1].x;
    vertexArray[1].y = apVerts[1].y;
    vertexArray[1].z = apVerts[1].z;
    vertexArray[2].x = apVerts[2].x;
    vertexArray[2].y = apVerts[2].y;
    vertexArray[2].z = apVerts[2].z;
    vertexArray[3].x = apVerts[0].x;
    vertexArray[3].y = apVerts[0].y;
    vertexArray[3].z = apVerts[0].z;

    colorArray[0] = arColor;
    colorArray[1] = arColor;
    colorArray[2] = arColor;
    colorArray[3] = arColor;

    BSGeometryConstructor_TransformVertices(this, vertexArray, 4, &NiPoint3_ZERO, NiMatrix3_IDENTITY);
    BSNiLinesConstructor_AddLines(&this->LinesConstructor, 4, vertexArray, colorArray, reinterpret_cast<const bool*>(&boolArray));
}

// @f4 0x141ce3390  bsmain/BSGeometryConstructor.cpp:443
namespace ns_BSGeometryConstructor_AddQuad {
class NiColorA;
// src: PDB 1.10.155






extern "C" const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO  // src: PDB 1.10.155
extern "C" const NiMatrix3 NiMatrix3_IDENTITY;  // NiMatrix3::IDENTITY  // src: PDB 1.10.155

// BSGeometryConstructor::TransformVertices  // src: PDB 1.10.155
extern "C" void __fastcall BSGeometryConstructor_TransformVertices(BSGeometryConstructor *a_this, NiPoint3 *apVerts, unsigned int auiCount,
                                         const NiPoint3 *apTranslate, const NiMatrix3 *apRotate);
// BSNiTriShapeConstructor::AddTriangles  // src: PDB 1.10.155
extern "C" void __fastcall BSNiTriShapeConstructor_AddTriangles(BSNiTriShapeConstructor *a_this, unsigned int auiCount, const NiPoint3 *apVerts,
                                         const NiColorA *arColor);

// BSGeometryConstructor::AddQuad  // src: PDB 1.10.155
void BSGeometryConstructor_AddQuad(BSGeometryConstructor *a_this, const NiPoint3 *apVerts, const NiColorA& arColor)
{
    NiPoint3 triangle1[3];
    NiPoint3 triangle2[3];

    triangle1[0].x = apVerts[0].x;
    triangle1[0].y = apVerts[0].y;
    triangle1[0].z = apVerts[0].z;
    triangle1[1].x = apVerts[1].x;
    triangle1[1].y = apVerts[1].y;
    triangle1[1].z = apVerts[1].z;
    triangle1[2].x = apVerts[2].x;
    triangle1[2].y = apVerts[2].y;
    triangle1[2].z = apVerts[2].z;
    BSGeometryConstructor_TransformVertices(a_this, triangle1, 3, &NiPoint3_ZERO, &NiMatrix3_IDENTITY);
    BSNiTriShapeConstructor_AddTriangles(&a_this->TriShapeConstructor, 3, triangle1, &arColor);

    triangle2[0].x = apVerts[0].x;
    triangle2[0].y = apVerts[0].y;
    triangle2[0].z = apVerts[0].z;
    triangle2[1].x = apVerts[2].x;
    triangle2[1].y = apVerts[2].y;
    triangle2[1].z = apVerts[2].z;
    triangle2[2].x = apVerts[3].x;
    triangle2[2].y = apVerts[3].y;
    triangle2[2].z = apVerts[3].z;
    BSGeometryConstructor_TransformVertices(a_this, triangle2, 3, &NiPoint3_ZERO, &NiMatrix3_IDENTITY);
    BSNiTriShapeConstructor_AddTriangles(&a_this->TriShapeConstructor, 3, triangle2, &arColor);
}
}   // namespace ns_BSGeometryConstructor_AddQuad

// @f4 0x141ce3500  bsmain/BSGeometryConstructor.cpp:457
namespace ns_BSGeometryConstructor_AddWireQuad {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    float x, y, z;
};



class BSNiLinesConstructor
{
public:
    void AddLines(unsigned int auiCount, const NiPoint3* apVerts,
                  const NiColorA* apColors, const unsigned char* apucFlags);
};

class BSGeometryConstructor
{
public:
    unsigned char m_aucTriShape[0x28];       // BSNiTriShapeConstructor
    BSNiLinesConstructor LinesConstructor;   // +0x28
    unsigned char m_aucTail[0x28];           // ends at 0x58 = 88

    void AddWireQuad(const NiPoint3* apVerts, const NiColorA& arColor);

protected:
    void TransformVertices(NiPoint3* apVerts, unsigned int auiCount,
                           const NiPoint3& arArg, const NiMatrix3& arMatrix);
};

extern NiPoint3 NiPoint3_ZERO;
extern NiMatrix3 NiMatrix3_IDENTITY;

void BSGeometryConstructor::AddWireQuad(const NiPoint3* apVerts, const NiColorA& arColor)
{
    unsigned char boolArray[5] = { 1, 1, 1, 1, 0 };
    NiPoint3 vertexArray[5] = { apVerts[0], apVerts[1], apVerts[2], apVerts[3], apVerts[0] };
    NiColorA colorArray[5] = { arColor, arColor, arColor, arColor, arColor };

    TransformVertices(vertexArray, 5, NiPoint3_ZERO, NiMatrix3_IDENTITY);
    LinesConstructor.AddLines(5, vertexArray, colorArray, boolArray);
}
}   // namespace ns_BSGeometryConstructor_AddWireQuad

// @f4 0x141ce3620  bsmain/BSGeometryConstructor.cpp:312



extern NiMatrix3 NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141ce3620
void BSGeometryConstructor::AddLine(const NiPoint3& arStart, const NiPoint3& arEnd, const NiColorA& arColor)
{
    NiPoint3 lineVertices[2];
    lineVertices[0].x = arStart.x;
    lineVertices[0].y = arStart.y;
    lineVertices[0].z = arStart.z;
    lineVertices[1].x = arEnd.x;
    lineVertices[1].y = arEnd.y;
    lineVertices[1].z = arEnd.z;
    TransformVertices(lineVertices, 2, NiPoint3_ZERO, NiMatrix3_IDENTITY);
    LinesConstructor.AddLine(lineVertices[0], lineVertices[1], arColor, arColor);
}

// @f4 0x141ce36c0  bsmain/BSGeometryConstructor.cpp:324
namespace ns_BSGeometryConstructor_AddLine_2 {
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
};



struct BSGeometryConstructor
{
    unsigned char stateBeforeLines[0x28];
    BSNiLinesConstructor LinesConstructor;
    void AddLine(const NiPoint3& start, const NiPoint3& end, const NiColorA& startColor, const NiColorA& endColor);
};

struct Transform;
extern Transform NiMatrix3_IDENTITY;
extern NiPoint3 NiPoint3_ZERO;

void BSGeometryConstructor_TransformVertices(BSGeometryConstructor* state, NiPoint3* points, int count, const NiPoint3& origin,
                   const Transform& transform);
void BSNiLinesConstructor_AddLine(BSNiLinesConstructor* batch, const NiPoint3& start, const NiPoint3& end,
                   const NiColorA& startColor, const NiColorA& endColor);

void BSGeometryConstructor::AddLine(const NiPoint3& arStart, const NiPoint3& arEnd,
                   const NiColorA& arStartColor, const NiColorA& arEndColor)
{
    NiPoint3 lineVertices[] = {
        NiPoint3(arStart.x, arStart.y, arStart.z),
        NiPoint3(arEnd.x, arEnd.y, arEnd.z)
    };
    BSGeometryConstructor_TransformVertices(this, lineVertices, 2, NiPoint3_ZERO, NiMatrix3_IDENTITY);
    BSNiLinesConstructor_AddLine(&LinesConstructor, lineVertices[0], lineVertices[1], arStartColor, arEndColor);
}
}   // namespace ns_BSGeometryConstructor_AddLine_2

// @f4 0x141ce3de0  bsmain/BSGeometryConstructor.cpp:468
namespace ns_BSGeometryConstructor_Flush {
struct BSGeometryConstructor;

struct BSGeometryConstructor
{
	char pad00[0x28];
	Member28_Object k28;
    void Flush();
};

void BSNiTriShapeConstructor_Flush();
void BSNiLinesConstructor_Flush(void*);

void BSGeometryConstructor::Flush()
{
	BSNiTriShapeConstructor_Flush();
	BSNiLinesConstructor_Flush(&k28);
}
}   // namespace ns_BSGeometryConstructor_Flush

// @f4 0x141ce3e30  bsmain/BSGeometryConstructor.cpp:482
struct Cls {
    RefCounted* unk00;
    uint8_t unk08[0x40];
    RefCounted* unk48;
    RefCounted* unk50;
};

static inline void DecRef(RefCounted* ptr)
{
    if (ptr != nullptr) {
        long old = _InterlockedDecrement(&ptr->refCount);
        if (old == 0) {
            void** vtbl = *reinterpret_cast<void***>(ptr);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(ptr);
        }
    }
}

extern "C" void BSGeometryConstructor_SetParentNode(Cls* self, RefCounted* value)
{
    RefCounted* old = self->unk00;
    if (old != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk00 = value;
        DecRef(old);
    }

    RefCounted* old48 = self->unk48;
    if (old48 != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk48 = value;
        DecRef(old48);
    }

    RefCounted* old50 = self->unk50;
    if (old50 != value) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->unk50 = value;
        DecRef(old50);
    }
}

// @f4 0x141ce4570  bsmain/BSGeometryConstructor.cpp:553
void BSTArray_NiColorA_BSScrapArrayAllocator_SetSize(uint64_t, uint32_t);

void BSGeometryConstructor_FillColorArray(uint64_t self,int64_t arColorArray,uint32_t auiColorCount,uint32_t *arColor)

{
  uint32_t *destination1;
  uint64_t value2;
  int64_t index;

  BSTArray_NiColorA_BSScrapArrayAllocator_SetSize((uint64_t)(arColorArray),(uint32_t)(auiColorCount));
  if (auiColorCount != 0) {
    index = 0;
    value2 = (uint64_t)auiColorCount;
    do {
      destination1 = (uint32_t *)(*(int64_t *)(arColorArray + 8) + index);
      index = index + 0x10;
      *destination1 = *arColor;
      destination1[1] = arColor[1];
      destination1[2] = arColor[2];
      destination1[3] = arColor[3];
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}

// @f4 0x141ce45e0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiColorA_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_NiColorA_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_NiColorA_ctor

// @f4 0x141ce4630  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_NiColorA_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_ctor

// @f4 0x141ce4850
namespace ns_BSScrapArray_NiColorA_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_NiColorA_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_NiColorA_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_NiColorA_dtor

// @f4 0x141ce4890  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiColorA_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiColorA_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_dtor

// @f4 0x141ce4970
namespace ns_BSSupportedShapeConstructor_scalar_deleting_dtor {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSShapeConstructor_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t alignment);

// Scalar deleting destructor: destroys the object and frees its memory when bit 0 of flags is set.
ManagedObject* BSSupportedShapeConstructor_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSShapeConstructor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSupportedShapeConstructor_scalar_deleting_dtor

// @f4 0x141ce49d0
namespace ns_BSArrowConstructor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence

void MemoryManager_UpdateInitState(void *cbuffer, unsigned *initFence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155

void BSShapeConstructor_dtor(void *self);  // BSShapeConstructor::~BSShapeConstructor  // src: PDB 1.10.155

// BSArrowConstructor::`scalar deleting destructor' (virtual slot 0)  // src: PDB 1.10.155
void *BSArrowConstructor_scalar_deleting_dtor(void *thisPtr, int shouldDeallocate)
{
    BSShapeConstructor_dtor(thisPtr);
    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_BSArrowConstructor_scalar_deleting_dtor

// @f4 0x141ce4a30
namespace ns_BSBoxConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSBoxConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSBoxConstructor_scalar_deleting_dtor

// @f4 0x141ce4a90
namespace ns_BSCapsuleConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSCapsuleConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSCapsuleConstructor_scalar_deleting_dtor

// @f4 0x141ce4af0
namespace ns_BSCircleConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSCircleConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSCircleConstructor_scalar_deleting_dtor

// @f4 0x141ce4b50
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSCylinderConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x141ce4bb0
namespace ns_BSDiskConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSDiskConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSDiskConstructor_scalar_deleting_dtor

// @f4 0x141ce4c10
namespace ns_BSFlatQuadConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSFlatQuadConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSFlatQuadConstructor_scalar_deleting_dtor

// @f4 0x141ce4c70
namespace ns_BSOrientedBoxConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSOrientedBoxConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSOrientedBoxConstructor_scalar_deleting_dtor

// @f4 0x141ce4cd0
namespace ns_BSRingConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSRingConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSRingConstructor_scalar_deleting_dtor

// @f4 0x141ce4d30
namespace ns_BSShapeConstructor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShapeConstructor_dtor(void*, int);

void* BSShapeConstructor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShapeConstructor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSShapeConstructor_scalar_deleting_dtor

// @f4 0x141ce4d90
namespace ns_BSSphereConstructor_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Builds bounding spheres; its destructor runs out of line.
struct BSSphereConstructor
{
    void BSShapeConstructor_dtor();
    BSSphereConstructor* BSSphereConstructor_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: destroys the constructor and frees it when asked to.
BSSphereConstructor* BSSphereConstructor::BSSphereConstructor_scalar_deleting_dtor(uint32_t flags)
{
    BSShapeConstructor_dtor();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSSphereConstructor_scalar_deleting_dtor

// @f4 0x141ce4df0  bsmain/BSNiLinesConstructor.h:31
namespace ns_BSNiLinesConstructor_AddLine_BSGeometryConstructor {
void BSNiLinesConstructor_AddLine(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSNiLinesConstructor_AddLine_BSGeometryConstructor(unsigned __int64 auiArg0, unsigned __int64 arStart, unsigned __int64 arEnd, unsigned __int64 arColor)
{
	BSNiLinesConstructor_AddLine(auiArg0, arStart, arEnd, arColor, arColor);
}
}   // namespace ns_BSNiLinesConstructor_AddLine_BSGeometryConstructor

// @f4 0x141ce4e10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NiColorA_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NiColorA_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NiColorA_BSScrapArrayAllocator_Clear

// @f4 0x141ce4e70  bsmain/BSShapeConstructor.h:234
namespace ns_BSSupportedShapeConstructor_CreateTriangleData {
extern "C" void* BSSphereConstructor_vftable;
extern "C" float real_3f800000;
extern "C" void BSSphereConstructor_CreateTriangleData(void* self);
extern "C" void BSRoundedConeSupportFunctor_operator_call(void* self, void* item);
extern "C" void BSShapeConstructor_dtor(void* self);

struct SphereConstructor {
    void* vtable;
    float radius;
    uint32_t unk0c;
};

struct List {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

extern "C" bool BSSupportedShapeConstructor_CreateTriangleData(void* self, List* arVertexArray)
{
    SphereConstructor sphereConstructor;
    sphereConstructor.vtable = &BSSphereConstructor_vftable;
    sphereConstructor.radius = real_3f800000;
    sphereConstructor.unk0c = 3;
    BSSphereConstructor_CreateTriangleData(&sphereConstructor);

    uint32_t i = 0;
    if (arVertexArray->count > 0) {
        do {
            uint8_t* base = reinterpret_cast<uint8_t*>(arVertexArray->data);
            void* item = base + static_cast<uint64_t>(i) * 12;
            void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
            BSRoundedConeSupportFunctor_operator_call(target, item);
            ++i;
        } while (i < arVertexArray->count);
    }

    BSShapeConstructor_dtor(&sphereConstructor);
    return true;
}
}   // namespace ns_BSSupportedShapeConstructor_CreateTriangleData

// @f4 0x141ce4f00  bsmain/BSShapeConstructor.h:252
namespace ns_BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_CreateWireData {
extern "C" void* BSSphereConstructor_vftable;
extern "C" float real_3f800000;
extern "C" void BSShapeConstructor_CreateWireData(void* self);
extern "C" void BSRoundedConeSupportFunctor_operator_call(void* self, void* item);
extern "C" void BSShapeConstructor_dtor(void* self);

struct SphereConstructor {
    void* vtable;
    float radius;
    uint32_t unk0c;
};

struct List {
    uint64_t unk00;
    void* data;
    uint64_t unk10;
    uint32_t count;
};

extern "C" bool BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_CreateWireData(void* self, List* arVertexArray)
{
    SphereConstructor sphereConstructor;
    sphereConstructor.vtable = &BSSphereConstructor_vftable;
    sphereConstructor.radius = real_3f800000;
    sphereConstructor.unk0c = 3;
    BSShapeConstructor_CreateWireData(&sphereConstructor);

    uint32_t i = 0;
    if (arVertexArray->count > 0) {
        do {
            uint8_t* base = reinterpret_cast<uint8_t*>(arVertexArray->data);
            void* item = base + static_cast<uint64_t>(i) * 12;
            void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
            BSRoundedConeSupportFunctor_operator_call(target, item);
            ++i;
        } while (i < arVertexArray->count);
    }

    BSShapeConstructor_dtor(&sphereConstructor);
    return true;
}
}   // namespace ns_BSSupportedShapeConstructor_BSRoundedConeSupportFunctor_CreateWireData

// @f4 0x141ce5000  bscore/BSTArray.inl:380
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_141ce5000 {
    uint64_t a;
    uint64_t b;
    Elem_141ce5000() : a(0), b(0) {}
};

struct Arr_141ce5000 {
    void* pHeap;
    Elem_141ce5000* pData;
    uint32_t uiCapacity;
    uint32_t pad14;
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_141ce5000* p = pData + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141ce5000();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x141ce5000
bool Arr_141ce5000::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (pData) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > uiCapacity) {
            if (uiCapacity == 0) {
                bResult = BSScrapArrayAllocator_Allocate(this, auiNewSize, sizeof(Elem_141ce5000));
            } else {
                bResult = BSScrapArrayAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_141ce5000));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}

// @f4 0x142af5410  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSGeometryConstructor {
extern float DEG_TO_RAD_BSGeometryConstructor;
extern float DEG_1_BSGeometryConstructor;

void init_DEG_1_BSGeometryConstructor()
{
    DEG_1_BSGeometryConstructor = DEG_TO_RAD_BSGeometryConstructor;
}
}   // namespace ns_init_DEG_1_BSGeometryConstructor

// @f4 0x142af5430  bscore/bscoremath.h:58
extern float DEG_360_BSGeometryConstructor;
extern float DEG_1_BSGeometryConstructor;

void init_DEG_360_BSGeometryConstructor()
{
    DEG_360_BSGeometryConstructor = DEG_1_BSGeometryConstructor * 3.6e+02f;
}
