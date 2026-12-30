// Functions of bsmain/BSShapeConstructor in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include <math.h>
#include <new>
#include "shared/NiColorA.h"

// @f4 0x141d06f40  bsmain/BSShapeConstructor.cpp:594
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141d06f40 (function name, parameter names, local names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)
// Private stand-ins until include/ has these types.

// src: PDB 1.10.155 (constants the shared map names: Head, NI_HALF_PI, DEG_90)
extern const unsigned short Head[24];
extern const float NI_HALF_PI_BSShapeConstructor;
extern const float DEG_90_BSShapeConstructor;

// src: map (NiPoint3::UnitizeGetLength, out of line here)
float NiPoint3_UnitizeGetLength(NiPoint3& pt);

// src: PDB 1.10.155 (bases, Add, SetAllocSize use, operator[])
template <class T, class StoragePolicy>
class BSTArray : protected StoragePolicy, public BSTArrayBase
{
public:
    // Q14: grows the block once when the new count passes the capacity
    void Reserve(unsigned int auiCount)
    {
        if (auiCount > this->capacity)
        {
            SetAllocSize(BSTArrayAllocatorFunctor<StoragePolicy>(this), this->capacity, auiCount, sizeof(T));
        }
    }
    unsigned int Add(const T& aItem)
    {
        // Q14: the capacity is read from the field here, not through QAllocSize()
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<StoragePolicy>(this), this->capacity, sizeof(T));
        new (&static_cast<T*>(StoragePolicy::QBuffer())[uiIndex]) T(aItem);
        return uiIndex;
    }
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(StoragePolicy::QBuffer())[uiIndex]; }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (virtual slots 0 to 2)
class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor() {}
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                    BSScrapArray<unsigned short>& arIndicesArray) = 0;
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                BSScrapArray<unsigned char>& arBoolArray) = 0;
};

// src: PDB 1.10.155 (base, members, CreateTriangleData)
class BSBoxConstructor : public BSShapeConstructor
{
public:
    bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                            BSScrapArray<unsigned short>& arIndicesArray);
    bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                        BSScrapArray<unsigned char>& arBoolArray);

    NiPoint3 Extents;
};

// src: PDB 1.10.155 (base, members, CreateTriangleData)
class BSArrowConstructor : public BSShapeConstructor
{
public:
    bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                            BSScrapArray<unsigned short>& arIndicesArray);
    bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                        BSScrapArray<unsigned char>& arBoolArray);

    float fSize;
    NiPoint3 Vector;
};

// The arrow along the x axis: a box for the shaft (when the arrow is longer than its head) shifted so it starts at the
// origin, then the head's six points and eight triangles; finally every point is turned to point along Vector.
bool BSArrowConstructor::CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                            BSScrapArray<unsigned short>& arIndicesArray)
{
    float fLength = NiPoint3_UnitizeGetLength(Vector);
    if (fLength > 0.0f)
    {
        float fHeadLength = fSize * 5.0f;
        float fShaftLength = 0.0f;
        if (fLength > fHeadLength)
        {
            fShaftLength = fLength - fHeadLength;
            if (fShaftLength > 0.0f)
            {
                BSBoxConstructor boxConstructor;
                boxConstructor.Extents.x = fShaftLength;
                boxConstructor.Extents.y = fSize;
                boxConstructor.Extents.z = fSize;
                boxConstructor.CreateTriangleData(arVertexArray, arColorArray, arIndicesArray);
                // Q14: the shift is named before the loop so it is computed before the loop's first test
                float fOffset = fShaftLength * 0.5f;
                for (unsigned int i = 0; i < arVertexArray.GetSize(); ++i)
                {
                    arVertexArray[i].x += fOffset;
                }
            }
        }

        unsigned int uiFirstVertex = arVertexArray.GetSize();
        float fHalfSize = fSize * 0.5f;
        float fHeadWidth = fSize * 3.0f;
        arVertexArray.Reserve(arVertexArray.GetSize() + 6);
        arVertexArray.Add(NiPoint3(fLength, 0.0f, fHalfSize));
        arVertexArray.Add(NiPoint3(fLength, 0.0f, -fHalfSize));
        arVertexArray.Add(NiPoint3(fShaftLength, fHeadWidth, fHalfSize));
        arVertexArray.Add(NiPoint3(fShaftLength, fHeadWidth, -fHalfSize));
        arVertexArray.Add(NiPoint3(fShaftLength, -fHeadWidth, fHalfSize));
        arVertexArray.Add(NiPoint3(fShaftLength, -fHeadWidth, -fHalfSize));

        arIndicesArray.Reserve(arIndicesArray.GetSize() + 24);
        for (unsigned int i = 0; i < 24; ++i)
        {
            arIndicesArray.Add((unsigned short)(uiFirstVertex + Head[i]));
        }

        NiMatrix3 orientation;
        // Q14: the counter of the last loop is set in both branches below, so it is set before the angle calls
        unsigned int i;
        // Q14: the direction is read through a reference so its address is taken again here, not kept from the start
        const NiPoint3& kDirection = Vector;
        float fZAngle;
        if (kDirection.x == 0.0f && kDirection.y == 0.0f)
        {
            fZAngle = 0.0f;
            i = 0;
        }
        else
        {
            fZAngle = kDirection.GetUnclampedZAngleFromVector() - DEG_90_BSShapeConstructor;
            i = 0;
        }
        float fYAngle;
        if (Vector.z > -1.0f)
        {
            if (Vector.z < 1.0f)
            {
                fYAngle = asinf(Vector.z);
            }
            else
            {
                fYAngle = NI_HALF_PI_BSShapeConstructor;
            }
        }
        else
        {
            fYAngle = -NI_HALF_PI_BSShapeConstructor;
        }
        orientation.FromEulerAnglesZYX(fZAngle, fYAngle, 0.0f);
        for (; i < arVertexArray.GetSize(); ++i)
        {
            NiPoint3& kPoint = arVertexArray[i];
            kPoint = orientation * kPoint;
        }
    }
    return true;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
