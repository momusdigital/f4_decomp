// Functions of Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/HkReferencedObject.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkpSolverResults.h"
#include "types/hkpBridgeAtoms.h"

// @f4 0x1419310e0  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:222
namespace ns_hkpPointToPathConstraintData_setInWorldSpace {
class hkpParametricCurve : public hkReferencedObject {
public:
    virtual void getPoint(float, hkVector4f&) const;
    virtual float getNearestPoint(float, const hkVector4f&, hkVector4f&) const;
    virtual void getTangent(float, hkVector4f&) const;
    virtual float getStart() const;
    virtual float getEnd() const;
    virtual float getLengthFromStart(float) const;
    virtual void getBinormal(float, hkVector4f&) const;
};
class hkpConstraintData : public hkReferencedObject {
    hkUlong m_userData;
};
struct __declspec(align(16)) hkpBridgeAtoms {
    char m_bridgeAtom[32];
};
class hkpPointToPathConstraintData : public hkpConstraintData {
    hkpBridgeAtoms m_atoms;
    hkpParametricCurve* m_path;
    float m_maxFrictionForce;
    signed char m_angularConstrainedDOF;
    hkTransformf m_transform_OS_KS[2];
public:
    void setInWorldSpace(const hkTransformf&, const hkTransformf&, const hkVector4f&, hkpParametricCurve*, const hkTransformf&);
};

// src: PC_PDB_2019 0x1419310e0
void hkpPointToPathConstraintData::setInWorldSpace(const hkTransformf& ws_T_Aos, const hkTransformf& ws_T_Ros,
    const hkVector4f& pivotWs, hkpParametricCurve* path, const hkTransformf& os_T_Rks) {
    if (path) path->addReference();
    if (m_path) m_path->removeReference();
    m_path = path;
    m_transform_OS_KS[1] = os_T_Rks;
    hkTransformf ws_T_Rks;
    ws_T_Rks.setMul(ws_T_Ros, os_T_Rks);
    hkVector4f pathPoint;
    pathPoint._setTransformedInversePos(ws_T_Rks, pivotWs);
    float t = m_path->getNearestPoint(0, pathPoint, pathPoint);
    hkVector4f tangent, rightR;
    m_path->getTangent(t, tangent);
    m_path->getBinormal(t, rightR);
    hkTransformf ks_T_Rks;
    hkVector4f normal;
    normal.setCross(tangent, rightR);
    ks_T_Rks.getRotation().setCols(tangent, rightR, normal);
    ks_T_Rks.getTranslation() = pathPoint;
    hkTransformf os_T_RAks, ws_T_Aks, os_T_Aks;
    os_T_RAks.setMul(os_T_Rks, ks_T_Rks);
    ws_T_Aks.setMul(ws_T_Ros, os_T_RAks);
    os_T_Aks.setMulInverseMul(ws_T_Aos, ws_T_Aks);
    m_transform_OS_KS[0] = os_T_Aks;
}
}   // namespace ns_hkpPointToPathConstraintData_setInWorldSpace

// @f4 0x141931320  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:267
namespace ns_hkpPointToPathConstraintData_setInBodySpace {
// src: PC_PDB_2019 0x141931320
// src: Havok Content Tools 2012.1.0
// The point-to-path constraint keeps a path and two body-space transforms.
// Replacing the path retains the new one and releases the old one; the
// transforms are reset to the identity rotation with the pivots as origins.

typedef unsigned short hkUint16;

class hkVector4f {
public:
    __m128 m_quad;
};

class hkTransformf {
public:
    __m128 m_rotation[3];
    __m128 m_translation;
};


// The reference count is the low half of the word at +8; the high half holds
// the object's memory size and flags.
class hkpParametricCurve {
public:
    void* m_vtable;
    hkUint16 m_refCount;
    hkUint16 m_flags;

    __forceinline void addReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long old;
        long next;
        do {
            old = *ref;
            next = (((old + 1) ^ old) & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(ref, next, old) != old);
    }

    __forceinline void removeReference() {
        if (m_flags == 0) return;
        long* ref = (long*)&m_refCount;
        long old;
        long next;
        do {
            old = *ref;
            next = (((old - 1) ^ old) & 0xffff) ^ old;
        } while (_InterlockedCompareExchange(ref, next, old) != old);
        if ((hkUint16)next == 0) {
            void** vt = (void**)m_vtable;
            typedef void (__fastcall *DestroyFn)(hkpParametricCurve*);
            ((DestroyFn)vt[3])(this);
        }
    }
};

class hkpConstraintData {
public:
    void* m_vtable;
    char m_storage[0x18];
};

extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;

class hkpPointToPathConstraintData : public hkpConstraintData {
public:
    hkpBridgeAtoms m_atoms;
    hkpParametricCurve* m_path;
    float m_maxFrictionForce;
    signed char m_angularConstrainedDOF;
    char m_reserved[3];
    hkTransformf m_transform_OS_KS[2];

    void setInBodySpace(const hkVector4f& pivotA, const hkVector4f& pivotB, hkpParametricCurve* path);
};


__forceinline void putTranslations(hkTransformf* transforms, const __m128& first, const __m128& second)
{
    transforms[0].m_translation = first;
    transforms[1].m_translation = second;
}

void hkpPointToPathConstraintData::setInBodySpace(const hkVector4f& pivotA, const hkVector4f& pivotB, hkpParametricCurve* path)
{
    if (path) path->addReference();

    hkpParametricCurve* oldPath = m_path;
    if (oldPath) oldPath->removeReference();

    m_path = path;

    m_transform_OS_KS[0].m_rotation[0] = g_vectorfConstants_29_m128_f32_0;
    m_transform_OS_KS[0].m_rotation[1] = g_vectorfConstants_30_m128_f32_0;
    m_transform_OS_KS[0].m_rotation[2] = g_vectorfConstants_31_m128_f32_0;
    m_transform_OS_KS[0].m_translation = _mm_setzero_ps();
    m_transform_OS_KS[1].m_rotation[0] = g_vectorfConstants_29_m128_f32_0;
    m_transform_OS_KS[1].m_rotation[1] = g_vectorfConstants_30_m128_f32_0;
    m_transform_OS_KS[1].m_rotation[2] = g_vectorfConstants_31_m128_f32_0;
    m_transform_OS_KS[1].m_translation = _mm_setzero_ps();

    putTranslations(m_transform_OS_KS, pivotA.m_quad, pivotB.m_quad);
}
}   // namespace ns_hkpPointToPathConstraintData_setInBodySpace

// @f4 0x141931440  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:40
namespace ns_hkpPointToPathConstraintData_setPath {
struct hkpPointToPathConstraintData;

class hkpParametricCurve;
struct hkpPointToPathConstraintData
{
    uint8_t pad0[0x40];
    void* m_path; // +0x40
    void setPath(hkpParametricCurve* apArg2);
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkpPointToPathConstraintData::setPath(hkpParametricCurve* path)
{
    if (path != 0)
    {
        HkAddReference(path);
    }
    if (m_path != 0)
    {
        HkRemoveReference(m_path);
    }
    m_path = path;
}
}   // namespace ns_hkpPointToPathConstraintData_setPath

// @f4 0x1419314f0  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:216
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hkpPointToPathConstraintData_getType()
{
    return 3;
}

// @f4 0x141931500  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:209
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
    uint8_t pad48[0x4];
    unsigned char m4c; // +0x4c
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkpPointToPathConstraintData_isValid(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m40 != 0)
    {
        if (apArg1->m4c != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}

// @f4 0x141931530  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:53
namespace ns_hkpPointToPathConstraintData_getConstraintInfo {
struct hkpPointToPathConstraintData;
struct ConstraintInfo;

struct hkpPointToPathConstraintData
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct ConstraintInfo
{
    int m_maxSizeOfSchema; // +0x0
    int m_sizeOfSchemas; // +0x4
    int m_numSolverResults; // +0x8
    int m_numSolverElemTemps; // +0xc
    void* m_atoms; // +0x10
    int m_sizeOfAllAtoms; // +0x18
};


void* hkpPointToPathConstraintData_getConstraintInfo(hkpPointToPathConstraintData* apArg1, ConstraintInfo* info)
{
    info->m_sizeOfAllAtoms = 0x20;
    info->m_maxSizeOfSchema = 0;
    info->m_sizeOfSchemas = 0x190;
    info->m_numSolverResults = 8;
    info->m_numSolverElemTemps = 8;
    info->m_atoms = &apArg1->m20;
    return &apArg1->m20;
}
}   // namespace ns_hkpPointToPathConstraintData_getConstraintInfo

// @f4 0x141931570  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:72
namespace ns_hkpPointToPathConstraintData_getRuntimeInfo {
class hkpPointToPathConstraintData;
struct RuntimeInfo;

struct RuntimeInfo
{
    int m_sizeOfExternalRuntime; // +0x0
    int m_numSolverResults; // +0x4
};


void hkpPointToPathConstraintData_getRuntimeInfo(const hkpPointToPathConstraintData* apArg1, void* wantRuntime, RuntimeInfo* infoOut)
{
    infoOut->m_numSolverResults = 8;
    infoOut->m_sizeOfExternalRuntime = 0x44;
}
}   // namespace ns_hkpPointToPathConstraintData_getRuntimeInfo

// @f4 0x141931590  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.cpp:85
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkpPointToPathConstraintData_buildJacobian {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141931590); hkpParametricCurve virtual names/order from PC_PDB_2019 type stream (cf. SDK hkpParametricCurve.h); hkp1d*Info layouts from PC_PDB_2019; callees named FUN_<addr> (names: dl/pdb155_names.tsv)
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkpPointToPathConstraintData::buildJacobian (0x141931590, 1101 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?buildJacobian@hkpPointToPathConstraintData@@UEAAXAEBVhkpConstraintQueryIn@@AEAVhkpConstraintQueryOut@@@Z
// signature:  public: virtual void __cdecl hkpPointToPathConstraintData::buildJacobian(class hkpConstraintQueryIn const &,class hkpConstraintQueryOut &)
// params:     hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out
// locals:     ws_T_Rks, ws_T_Aks, bp, pathPoint, tangent, lfi, bp2, rightR, bpLim  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x141507a10 hkTransformf::setMul
//   note:     hkTransformf::setMul is a member of the shared hkTransformf: public: void __cdecl hkTransformf::setMul(class hkTransformf const &,class hkTransformf const &)
// vcalls:     through vtable slots +0x28 (slot 5), +0x30 (slot 6), +0x38 (slot 7), +0x40 (slot 8), +0x48 (slot 9), +0x50 (slot 10), +0x58 (slot 11), +0x88 (slot 17)
//   vtable:   hkpConstraintData: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
//   vtable:   hkpParametricCurve: slot 4 (+0x20) holds _purecall, not a hkpParametricCurve member (folded code or pure virtual)
//   vtable:   hkpPointToPathConstraintData: base hkpConstraintData: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
// lines:      93 statement groups from the dev PDB line table (1.10.155 rva 0x1931580, relocations only)
//   +0x00..+0x2a hkppointtopathconstraintdata.cpp:85  12 ins
//   +0x2b..+0x2e hkppointtopathconstraintdata.cpp:88  1 ins
//   +0x2f..+0x34 hkppointtopathconstraintdata.cpp:85  2 ins
//   +0x35..+0x55 hkppointtopathconstraintdata.cpp:88  7 ins  calls qword ptr [rsi + 0x88]
//   +0x56..+0x6a hkppointtopathconstraintdata.cpp:102  4 ins  calls ?setMul@hkTransformf@@QEAAXAEBV1@0@Z
//   +0x6b..+0x7b hkppointtopathconstraintdata.cpp:103  4 ins  calls ?setMul@hkTransformf@@QEAAXAEBV1@0@Z
//   +0x7c..+0x83 hkppointtopathconstraintdata.cpp:115  2 ins
//   +0x84..+0x94 hkppointtopathconstraintdata.cpp:114  4 ins
//   +0x95..+0x9e hkppointtopathconstraintdata.cpp:115  2 ins
//   +0x9f..+0xe3 hkppointtopathconstraintdata.cpp:114  20 ins
//   +0xe4..+0xee hkppointtopathconstraintdata.cpp:115  3 ins  calls qword ptr [rax + 0x28]
//   +0xef..+0xf3 hkppointtopathconstraintdata.cpp:116  1 ins
//   +0xf4..+0xf8 hkppointtopathconstraintdata.cpp:124  1 ins
//   +0xf9..+0xff hkppointtopathconstraintdata.cpp:116  2 ins
//   +0x100..+0x104 hkppointtopathconstraintdata.cpp:115  1 ins
//   +0x105..+0x108 hkppointtopathconstraintdata.cpp:124  1 ins
//   +0x109..+0x115 hkppointtopathconstraintdata.cpp:116  3 ins
//   +0x116..+0x118 hkppointtopathconstraintdata.cpp:124  1 ins
//   +0x119..+0x12a hkppointtopathconstraintdata.cpp:116  4 ins
//   +0x12b..+0x12d hkppointtopathconstraintdata.cpp:124  1 ins
//   +0x12e..+0x136 hkppointtopathconstraintdata.cpp:116  2 ins
//   +0x137..+0x139 hkppointtopathconstraintdata.cpp:124  1 ins  calls qword ptr [rax + 0x30]
//   +0x13a..+0x160 hkppointtopathconstraintdata.cpp:126  10 ins
//   +0x161..+0x164 hkppointtopathconstraintdata.cpp:132  1 ins
//   +0x165..+0x167 hkppointtopathconstraintdata.cpp:126  1 ins
//   +0x168..+0x176 hkppointtopathconstraintdata.cpp:127  3 ins
//   +0x177..+0x179 hkppointtopathconstraintdata.cpp:132  1 ins
//   +0x17a..+0x1d8 hkppointtopathconstraintdata.cpp:127  27 ins
//   +0x1d9..+0x21d hkppointtopathconstraintdata.cpp:128  19 ins
//   +0x21e..+0x220 hkppointtopathconstraintdata.cpp:129  1 ins
//   +0x221..+0x223 hkppointtopathconstraintdata.cpp:128  1 ins
//   +0x224..+0x227 hkppointtopathconstraintdata.cpp:129  1 ins
//   +0x228..+0x22a hkppointtopathconstraintdata.cpp:128  1 ins
//   +0x22b..+0x22f hkppointtopathconstraintdata.cpp:132  1 ins
//   +0x230..+0x232 hkppointtopathconstraintdata.cpp:128  1 ins
//   +0x233..+0x24b hkppointtopathconstraintdata.cpp:129  6 ins
//   +0x24c..+0x24e hkppointtopathconstraintdata.cpp:132  1 ins  calls qword ptr [rax + 0x48]
//   +0x24f..+0x259 hkppointtopathconstraintdata.cpp:136  2 ins
//   +0x25a..+0x266 hkppointtopathconstraintdata.cpp:139  2 ins
//   +0x267..+0x277 hkppointtopathconstraintdata.cpp:136  3 ins
//   +0x278..+0x27a hkppointtopathconstraintdata.cpp:139  1 ins
//   +0x27b..+0x282 hkppointtopathconstraintdata.cpp:136  2 ins
//   +0x283..+0x284 hkppointtopathconstraintdata.cpp:139  1 ins
//   +0x285..+0x28f hkppointtopathconstraintdata.cpp:150  3 ins
//   +0x290..+0x295 hkppointtopathconstraintdata.cpp:148  1 ins
//   +0x296..+0x29a hkppointtopathconstraintdata.cpp:144  1 ins
//   +0x29b..+0x2a0 hkppointtopathconstraintdata.cpp:147  1 ins
//   +0x2a1..+0x2a5 hkppointtopathconstraintdata.cpp:149  1 ins
//   +0x2a6..+0x2ae hkppointtopathconstraintdata.cpp:150  2 ins
//   +0x2af..+0x2b8 hkppointtopathconstraintdata.cpp:158  3 ins
//   +0x2b9..+0x2bc hkppointtopathconstraintdata.cpp:155  1 ins
//   +0x2bd..+0x2c1 hkppointtopathconstraintdata.cpp:156  1 ins
//   +0x2c2..+0x2c5 hkppointtopathconstraintdata.cpp:157  1 ins
//   +0x2c6..+0x2ca hkppointtopathconstraintdata.cpp:158  1 ins
//   +0x2cb..+0x2d1 hkppointtopathconstraintdata.cpp:160  2 ins
//   +0x2d2..+0x2d6 hkppointtopathconstraintdata.cpp:159  1 ins
//   +0x2d7..+0x2de hkppointtopathconstraintdata.cpp:160  2 ins
//   +0x2df..+0x2e8 hkppointtopathconstraintdata.cpp:165  2 ins
//   +0x2e9..+0x2ec hkppointtopathconstraintdata.cpp:169  1 ins
//   +0x2ed..+0x2f0 hkppointtopathconstraintdata.cpp:170  1 ins
//   +0x2f1..+0x2fb hkppointtopathconstraintdata.cpp:171  3 ins
//   +0x2fc..+0x300 hkppointtopathconstraintdata.cpp:169  1 ins
//   +0x301..+0x305 hkppointtopathconstraintdata.cpp:170  1 ins
//   +0x306..+0x30a hkppointtopathconstraintdata.cpp:168  1 ins
//   +0x30b..+0x30f hkppointtopathconstraintdata.cpp:171  1 ins
//   +0x310..+0x315 hkppointtopathconstraintdata.cpp:174  1 ins
//   +0x316..+0x320 hkppointtopathconstraintdata.cpp:175  3 ins
//   +0x321..+0x329 hkppointtopathconstraintdata.cpp:173  2 ins
//   +0x32a..+0x335 hkppointtopathconstraintdata.cpp:174  3 ins
//   +0x336..+0x33a hkppointtopathconstraintdata.cpp:175  1 ins
//   +0x33b..+0x340 hkppointtopathconstraintdata.cpp:177  2 ins
//   +0x341..+0x354 hkppointtopathconstraintdata.cpp:179  5 ins  calls qword ptr [rax + 0x50]
//   +0x355..+0x359 hkppointtopathconstraintdata.cpp:180  1 ins
//   +0x35a..+0x35d hkppointtopathconstraintdata.cpp:182  1 ins
//   +0x35e..+0x368 hkppointtopathconstraintdata.cpp:186  3 ins
//   +0x369..+0x36d hkppointtopathconstraintdata.cpp:182  1 ins
//   +0x36e..+0x38f hkppointtopathconstraintdata.cpp:180  9 ins
//   +0x390..+0x398 hkppointtopathconstraintdata.cpp:184  2 ins
//   +0x399..+0x39b hkppointtopathconstraintdata.cpp:180  1 ins
//   +0x39c..+0x3a3 hkppointtopathconstraintdata.cpp:183  2 ins
//   ... 13 more groups
//   statement order: 85 88 85 88 102 103 115 114 115 114 115 116 124 116 115 124 116 124 116 124 116 124 126 132 126 127 132 127 128 129 128 129 128 132 128 129 132 136 139 136 139 136 139 150 148 144 147 149 150 158 155 156 157 158 160 159 160 165 169 170
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkpPointToPathConstraintData.obj  (module hkpPointToPathConstraintData.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Constraint/Data/PointToPath/hkpPointToPathConstraintData.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION HK_PHYSICS_BUILD _UNICODE UNICODE
// class hdr:  havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h:21
// types:      12 defined here, 2 forward-declared, 4 enums
// enums:      hkpConstraintAtom::AtomType, hkpPointToPathConstraintData::OrientationConstraintType, hkpVelocityAccumulator::hkpAccumulatorContext, hkpVelocityAccumulator::hkpAccumulatorType (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkpBridgeAtoms;
struct hkpBridgeConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
struct hkpConstraintInstance;
class hkpConstraintQueryIn;
class hkpConstraintQueryOut;
class hkpConstraintQueryStepInfo;
struct hkpConstraintRuntime;
class hkpJacobianSchema;
class hkpParametricCurve;
class hkpPointToPathConstraintData;
class hkpVelocityAccumulator;
struct hkpViolatedConstraintArray;
// havok/source/physics/constraint/atom/hkpconstraintatom.h:32  (size 0x2)
struct hkpConstraintAtom
{
    enum AtomType {};   // enumerators are not in the PDB facts
    hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;   // 0x0
};
// havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h:24  (size 0x20)
struct hkpBridgeConstraintAtom : public hkpConstraintAtom
{
    void* m_buildJacobianFunc;   // 0x8; function pointer of unrecorded signature
    hkpConstraintData* m_constraintData;   // 0x10
    unsigned char m_padding[4];   // 0x18
};
// havok/source/physics/constraint/atom/bridge/hkpbridgeconstraintatom.h:68  (size 0x20)
struct hkpBridgeAtoms
{
    hkpBridgeConstraintAtom m_bridgeAtom;   // 0x0
};
// havok/source/physics/constraint/data/hkpconstraintdata.h:33  (size 0x18)
class hkpConstraintData : public hkReferencedObject
{
public:
    // virtual list not emitted: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
    unsigned __int64 m_userData;   // 0x10
};
// havok/source/physics/constraint/data/pointtopath/hkppointtopathconstraintdata.h:21  (size 0xd0)
class hkpPointToPathConstraintData : public hkpConstraintData
{
public:
    enum OrientationConstraintType {};   // enumerators are not in the PDB facts
    // virtual list not emitted: base hkpConstraintData: slot 4 (+0x20) holds _purecall, not a hkpConstraintData member (folded code or pure virtual)
    virtual void buildJacobian(hkpConstraintQueryIn const & in, hkpConstraintQueryOut & out);   // the target
    unsigned char pad_0018[0x8];
    hkpBridgeAtoms m_atoms;   // 0x20
    hkpParametricCurve* m_path;   // 0x40
    float m_maxFrictionForce;   // 0x48
    hkEnum<hkpPointToPathConstraintData::OrientationConstraintType,signed char> m_angularConstrainedDOF;   // 0x4c
    hkTransformf m_transform_OS_KS[2];   // 0x50
};
// havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h:16  (size 0x10)
class hkpParametricCurve : public hkReferencedObject
{
public:
    virtual void getPoint(float t, hkVector4f& pointOnPathOut) const = 0;
    virtual float getNearestPoint(float t, const hkVector4f& nearPoint, hkVector4f& pointOnPathOut) const = 0;
    virtual void getTangent(float t, hkVector4f& tangentOut) const = 0;
    virtual float getStart() const = 0;
    virtual float getEnd() const = 0;
    virtual float getLengthFromStart(float t) const = 0;
    virtual void getBinormal(float t, hkVector4f& up) const = 0;
    virtual hkBool isClosedLoop() const = 0;
};
// Havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h:21  (size 0x30)
class hkpConstraintQueryStepInfo
{
public:
    hkPadSpu<float> m_subStepDeltaTime;   // 0x0
    hkPadSpu<float> m_microStepDeltaTime;   // 0x4
    hkPadSpu<float> m_subStepInvDeltaTime;   // 0x8
    hkPadSpu<float> m_frameDeltaTime;   // 0xc
    hkPadSpu<float> m_frameInvDeltaTime;   // 0x10
    hkPadSpu<float> m_invNumSteps;   // 0x14
    hkPadSpu<float> m_invNumStepsTimesMicroSteps;   // 0x18
    hkPadSpu<float> m_maxConstraintViolationSqrd;   // 0x1c
    hkPadSpu<float> m_rhsFactor;   // 0x20
    hkPadSpu<float> m_virtMassFactor;   // 0x24
    hkPadSpu<float> m_frictionRhsFactor;   // 0x28
    unsigned char pad_002c[0x4];
};
// Havok/physics/constraintsolver/constraint/hkpconstraintqueryin.h:56  (size 0x90)
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    hkPadSpu<hkpVelocityAccumulator const *> m_bodyA;   // 0x30
    hkPadSpu<hkpVelocityAccumulator const *> m_bodyB;   // 0x38
    hkPadSpu<hkTransformf const *> m_transformA;   // 0x40
    hkPadSpu<hkTransformf const *> m_transformB;   // 0x48
    hkPadSpu<float> m_tau;   // 0x50
    hkPadSpu<float> m_damping;   // 0x54
    hkSimdFloat32 m_maxConstraintViolationSqrd;   // 0x60
    hkPadSpu<hkpConstraintInstance *> m_constraintInstance;   // 0x70
    hkPadSpu<hkpViolatedConstraintArray *> m_violatedConstraints;   // 0x78
    hkPadSpu<unsigned int> m_accumulatorAIndex;   // 0x80
    hkPadSpu<unsigned int> m_accumulatorBIndex;   // 0x84
    void (*m_beginConstraints)(const hkpConstraintQueryIn&, hkpConstraintQueryOut&, hkpSolverResults*, int);   // 0x88
};
// Havok/physics/constraintsolver/accumulator/hkpvelocityaccumulator.h:18  (size 0x80)
class hkpVelocityAccumulator
{
public:
    enum hkpAccumulatorContext {};   // enumerators are not in the PDB facts
    enum hkpAccumulatorType {};   // enumerators are not in the PDB facts
    hkEnum<hkpVelocityAccumulator::hkpAccumulatorType,unsigned char> m_type;   // 0x0
    hkEnum<hkpVelocityAccumulator::hkpAccumulatorContext,unsigned char> m_context;   // 0x1
    unsigned int m_deactivationClass;   // 0x4
    float m_gravityFactor;   // 0x8
    hkVector4f m_linearVel;   // 0x10
    hkVector4f m_angularVel;   // 0x20
    hkVector4f m_invMasses;   // 0x30
    hkVector4f m_scratch0;   // 0x40
    hkVector4f m_scratch1;   // 0x50
    hkVector4f m_scratch2;   // 0x60
    hkVector4f m_scratch3;   // 0x70
};
// Havok/physics/constraintsolver/solve/hkpsolverinfo.h:225  (size 0x408)
struct hkpViolatedConstraintArray
{
    unsigned int m_nextFreeElement;   // 0x0
    hkpConstraintInstance* m_constraints[128];   // 0x8
};
// Havok/physics/constraintsolver/constraint/hkpconstraintqueryout.h:19  (size 0x18)
class hkpConstraintQueryOut
{
public:
    hkPadSpu<hkpJacobianSchema *> m_jacobianSchemas;   // 0x0
    hkPadSpu<hkpConstraintRuntime *> m_constraintRuntime;   // 0x8
    hkPadSpu<void *> m_constraintRuntimeInMainMemory;   // 0x10
};
// Havok/physics/constraintsolver/jacobian/hkpjacobianschema.h:64  (size 0x1)
class hkpJacobianSchema
{
public:
};


struct hkp1dLinearBilateralConstraintInfo { hkVector4f m_pivotA; hkVector4f m_pivotB; hkVector4f m_constrainedDofW; };
struct hkp1dAngularBilateralConstraintInfo { hkVector4f m_zeroErrorAxisAinW; hkVector4f m_constrainedDofW; hkVector4f m_perpZeroErrorAxisBinW; };
struct hkp1dLinearLimitInfo : public hkp1dLinearBilateralConstraintInfo { float m_min; float m_max; };
struct hkp1dLinearFrictionInfo { hkVector4f m_pivot; hkVector4f m_constrainedDofW; float m_maxFrictionForce; hkpSolverResults* m_lastSolverResults; };

void hk1dLinearBilateralConstraintBuildJacobian(const hkp1dLinearBilateralConstraintInfo& bp, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
void hk1dAngularBilateralConstraintBuildJacobian(const hkp1dAngularBilateralConstraintInfo& bp, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
void hk1dLinearLimitBuildJacobian(const hkp1dLinearLimitInfo& bp, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);
void hk1dLinearFrictionBuildJacobian(const hkp1dLinearFrictionInfo& lfi, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

struct hkpPTPRuntime { hkpSolverResults m_solverResults[8]; float m_parametricPosition; };

void hkpPointToPathConstraintData::buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
	in.m_beginConstraints(in, out, (hkpSolverResults*)out.m_constraintRuntime.val(), 8);

	hkTransformf ws_T_Rks;
	ws_T_Rks.setMul(*in.m_transformB.val(), m_transform_OS_KS[1]);
	hkTransformf ws_T_Aks;
	ws_T_Aks.setMul(*in.m_transformA.val(), m_transform_OS_KS[0]);

	hkpPTPRuntime* runtime = (hkpPTPRuntime*)out.m_constraintRuntime.val();
	hkp1dLinearBilateralConstraintInfo bp;
	hkVector4f pivotB;
	{
		hkVector4f pathPoint;
		hkVector4f d;
		d.setSub(ws_T_Aks.getTranslation(), ws_T_Rks.getTranslation());
		pathPoint._setRotatedInverseDir(ws_T_Rks.getRotation(), d);
		runtime->m_parametricPosition = m_path->getNearestPoint(runtime->m_parametricPosition, pathPoint, pathPoint);
		pivotB._setTransformedPos(ws_T_Rks, pathPoint);
	}

	hkVector4f tangentWs;
	{
		hkVector4f tangent;
		m_path->getTangent(runtime->m_parametricPosition, tangent);
		tangentWs._setRotatedDir(ws_T_Rks.getRotation(), tangent);
	}

	hkVector4f perp;
	hkVector4Util::calculatePerpendicularVector(tangentWs, perp);
	perp.normalize<3>();
	hkVector4f rightR;
	rightR.setCross(tangentWs, perp);

	hkVector4f piv;
	{
		hkReal len = m_path->getLengthFromStart(runtime->m_parametricPosition);
		hkSimdFloat32 s; s.setFromFloat(-len);
		piv.setMul(s, tangentWs);
		piv.add(ws_T_Aks.getTranslation());
	}
	if (m_maxFrictionForce > 0.0f)
	{
		hkp1dLinearFrictionInfo lfi;
		lfi.m_constrainedDofW = tangentWs;
		lfi.m_pivot = piv;
		lfi.m_maxFrictionForce = m_maxFrictionForce;
		lfi.m_lastSolverResults = runtime->m_solverResults;
		hk1dLinearFrictionBuildJacobian(lfi, in, out);
	}
	bp.m_pivotA = ws_T_Aks.getTranslation();
	bp.m_pivotB = pivotB;
	bp.m_constrainedDofW = perp;
	hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);
	bp.m_constrainedDofW = rightR;
	hk1dLinearBilateralConstraintBuildJacobian(bp, in, out);

	if (m_angularConstrainedDOF.val() > 1)
	{
		hkp1dAngularBilateralConstraintInfo bp2;
		bp2.m_zeroErrorAxisAinW = tangentWs;
		bp2.m_perpZeroErrorAxisBinW = ws_T_Aks.getColumn<2>();
		bp2.m_constrainedDofW = ws_T_Aks.getColumn<1>();
		hk1dAngularBilateralConstraintBuildJacobian(bp2, in, out);
		bp2.m_perpZeroErrorAxisBinW = ws_T_Aks.getColumn<1>();
		bp2.m_constrainedDofW.setNeg<4>(ws_T_Aks.getColumn<2>());
		hk1dAngularBilateralConstraintBuildJacobian(bp2, in, out);
		if (m_angularConstrainedDOF.val() == 3)
		{
			hkVector4f up;
			m_path->getBinormal(runtime->m_parametricPosition, up);
			hkVector4f upWs; upWs._setRotatedDir(ws_T_Rks.getRotation(), up);
			bp2.m_zeroErrorAxisAinW = ws_T_Aks.getColumn<2>();
			bp2.m_perpZeroErrorAxisBinW.setNeg<4>(upWs);
			bp2.m_constrainedDofW = ws_T_Aks.getColumn<0>();
			hk1dAngularBilateralConstraintBuildJacobian(bp2, in, out);
		}
	}

	if (!m_path->isClosedLoop())
	{
		hkp1dLinearLimitInfo bpLim;
		bpLim.m_pivotA = ws_T_Aks.getTranslation();
		bpLim.m_pivotB = piv;
		bpLim.m_min = m_path->getLengthFromStart(m_path->getStart());
		bpLim.m_max = m_path->getLengthFromStart(m_path->getEnd());
		bpLim.m_constrainedDofW = tangentWs;
		hk1dLinearLimitBuildJacobian(bpLim, in, out);
	}
}
}   // namespace ns_hkpPointToPathConstraintData_buildJacobian
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141931a90  Havok/physics/constraint/data/pointtopath/hkpPointToPathConstraintData.h:57
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkpPointToPathConstraintData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141931b30
namespace ns_hkpPointToPathConstraintData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkpPointToPathConstraintData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkpPointToPathConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpPointToPathConstraintData_scalar_deleting_dtor
