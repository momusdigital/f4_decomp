// Functions of shared/misc/BGSPrimitive in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1401bc720  shared/misc/BGSPrimitive.cpp:411
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#define NIPOINT3COPY_SPECIAL_MEMBERS

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;  // src: reasoned
};

class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arPoint)
    {
        Set(arPoint.x, arPoint.y, arPoint.z, arPoint.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;  // src: reasoned (NiPoint3's x, y, z plus w)
};

class NiMatrix3
{
public:
    NiMatrix3() {}
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiMatrix3& operator=(const NiMatrix3& arMat)
    {
        for (int i = 0; i < 3; ++i)
            m_pEntry[i] = arMat.m_pEntry[i];
        return *this;
    }
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);

    NiPoint4 m_pEntry[3];  // src: reasoned (Gamebryo NiMatrix3 rows)
};

extern const NiPoint3 NiPoint3_ZERO;   // all-zero point
extern const NiMatrix3 NiMatrix3_IDENTITY;  // identity rotation

class BSMultiBoundShape : public NiObject
{
public:
    enum BSMBCullResult
    {
        BS_CULL_UNTESTED
    };
    BSMultiBoundShape();

    BSMBCullResult kCullResult;
};

class __declspec(align(16)) BSMultiBoundAABB : public BSMultiBoundShape
{
public:
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 16, true); }
    static void operator delete(void* pMem);
    BSMultiBoundAABB(const NiPoint3& kCenter, const NiPoint3& kHalfExtents)
        : kCenter(kCenter), kHalfExtents(kHalfExtents)
    {
    }

    __declspec(align(16)) NiPoint3 kCenter;       // src: reasoned
    __declspec(align(16)) NiPoint3 kHalfExtents;  // src: reasoned
};

class BSMultiBoundOBB : public BSMultiBoundAABB
{
public:
    BSMultiBoundOBB(const NiPoint3& kCenter, const NiPoint3& kHalfExtents, const NiMatrix3& kAxis)
        : BSMultiBoundAABB(kCenter, kHalfExtents), kAxis(kAxis)
    {
    }

    NiMatrix3 kAxis;  // src: reasoned
};

class BGSPrimitive
{
public:
    virtual ~BGSPrimitive();
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& akAngle) const = 0;

    unsigned int eType;  // src: reasoned
    NiPoint3 kRadii;     // src: reasoned
};

class BGSPrimitiveBox : public BGSPrimitive
{
public:
    virtual BSMultiBoundShape* MakeMultiBoundShape(const NiPoint3& akAngle) const;
};

// src: PC_PDB_2019 0x1401bc720
BSMultiBoundShape* BGSPrimitiveBox::MakeMultiBoundShape(const NiPoint3& akAngle) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x1d), false, 0, 0);
    bool bRotated = false;
    if (fabsf(akAngle.x) > 0.01f)
        bRotated = true;
    if (fabsf(akAngle.y) > 0.01f)
        bRotated = true;
    if (fabsf(akAngle.z) > 0.01f)
        bRotated = true;
    if (bRotated)
    {
        BSMultiBoundOBB* pOBB = new BSMultiBoundOBB(NiPoint3_ZERO, kRadii, NiMatrix3_IDENTITY);
        NiMatrix3 mat;
        mat.FromEulerAnglesXYZ(akAngle.x, akAngle.y, akAngle.z);
        pOBB->kAxis = mat;
        return pOBB;
    }
    return new BSMultiBoundAABB(NiPoint3_ZERO, kRadii);
}
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
