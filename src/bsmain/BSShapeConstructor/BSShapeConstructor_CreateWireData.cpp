#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/NiColor.h"

inline void* operator new(unsigned __int64, void* apStorage) { return apStorage; }
inline void operator delete(void*, void*) {}


// src: PC_PDB_2019 (class layout: four floats)
// Colour with alpha: copies the colour part, then the alpha.
class NiColorA : public NiColor
{
public:
    NiColorA() {}
    NiColorA(const NiColorA& arColor) : NiColor(arColor), a(arColor.a) {}

    float a;
};

// src: PC_PDB_2019 (bases and inline array helpers)
template <class T>
class BSTArray<T, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (BSScrapArrayAllocator::QBuffer())
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(BSScrapArrayAllocator::QBuffer())[auiIndex]; }

    bool SetAllocSize(uint32_t auiNewSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                          BSScrapArrayAllocator::QAllocSize(), auiNewSize, sizeof(T));
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, BSScrapArrayAllocator::QAllocSize(), sizeof(T));
    }

    template <class Arg0>
    void ConstructItems(uint32_t auiStart, uint32_t auiCount, Arg0 aArg0)
    {
        T* pItem = static_cast<T*>(BSScrapArrayAllocator::QBuffer()) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            new (pItem) T(static_cast<Arg0&&>(aArg0));
            ++pItem;
        }
    }

    template <class Arg0>
    uint32_t Add(Arg0 aArg0)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
        {
            ConstructItems<Arg0>(uiIndex, 1, aArg0);
        }
        return uiIndex;
    }

    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF)
        {
            ConstructItems<const T&>(uiIndex, 1, arItem);
        }
        return uiIndex;
    }
};

// src: PC_PDB_2019 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (virtual slots 0 to 2)
class BSShapeConstructor
{
public:
    virtual ~BSShapeConstructor();
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                    BSScrapArray<unsigned short>& arIndexArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                BSScrapArray<unsigned char>& arBoolArray);
};

// src: PC_PDB_2019 0x141d03c10
// Builds the shape's triangle data and converts each triangle into a closed
// four-vertex wireframe loop (v0, v1, v2, v0), copying matching per-vertex
// colors when present and marking the first three vertices of each loop as
// continuing segments and the fourth as a break.
bool BSShapeConstructor::CreateWireData(BSScrapArray<NiPoint3>& arVertexArray, BSScrapArray<NiColorA>& arColorArray,
                                        BSScrapArray<unsigned char>& arBoolArray)
{
    BSScrapArray<NiPoint3> vertexArray;
    BSScrapArray<NiColorA> colorArray;
    BSScrapArray<unsigned short> indicesArray;

    bool bResult = CreateTriangleData(vertexArray, colorArray, indicesArray);
    if (bResult)
    {
        uint32_t uiTriangles = indicesArray.size / 3;
        arVertexArray.SetAllocSize(uiTriangles * 4);
        arBoolArray.SetAllocSize(uiTriangles * 4);

        for (uint32_t i = 0; i < uiTriangles; ++i)
        {
            unsigned short usIndex0 = indicesArray[i * 3];
            unsigned short usIndex1 = indicesArray[i * 3 + 1];
            unsigned short usIndex2 = indicesArray[i * 3 + 2];

            arVertexArray.Add(vertexArray[usIndex0]);
            arVertexArray.Add(vertexArray[usIndex1]);
            arVertexArray.Add(vertexArray[usIndex2]);
            arVertexArray.Add(vertexArray[usIndex0]);

            if (colorArray.size)
            {
                arColorArray.Add(colorArray[usIndex0]);
                arColorArray.Add(colorArray[usIndex1]);
                arColorArray.Add(colorArray[usIndex2]);
                arColorArray.Add(colorArray[usIndex0]);
            }

            arBoolArray.Add(true);
            arBoolArray.Add(true);
            arBoolArray.Add(true);
            arBoolArray.Add(false);
        }
    }

    return bResult;
}
