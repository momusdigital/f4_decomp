// Functions of gamebryo/corelibs/nimain/NiGeometryData in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <float.h>
#include <xmmintrin.h>
#include "shared/NiColorA.h"
#include "types/NiAdditionalGeometryData.h"

// @f4 0x141bae950  gamebryo/corelibs/nimain/NiGeometryData.cpp:788
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NiGeometryData_IsEqual {
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: Gamebryo 2.6 source NiPoint2.h, NiColor.h, NiBound.h (members used here)
class NiPoint2
{
public:
    bool operator==(const NiPoint2& pt) const { return x == pt.x && y == pt.y; }
    bool operator!=(const NiPoint2& pt) const { return !operator==(pt); }

    float x;
    float y;
};

// NiColorA::operator!= (kept out of line in the game)
bool NiColorA_operator_ne(const NiColorA& kColor, const NiColorA& kOther);

class NiBound
{
public:
    bool operator==(const NiBound& kBound) { return m_kCenter == kBound.m_kCenter && m_fRadius == kBound.m_fRadius; }
    bool operator!=(const NiBound& kBound) { return !(*this == kBound); }

    NiPoint3 m_kCenter;
    float m_fRadius;
};



// the array holder of NiGeometryData (PDB type NiGeometryData::TPtrAllocation<T>); members inferred from use
template <class T>
class TPtrAllocation
{
public:
    operator bool() const { return m_pData != 0; }
    T& operator[](int iIndex) const { return m_pData[iIndex]; }

    T* m_pData;
};

// src: PC_PDB_2019 layout (NiGeometryData, size 0x70); Gamebryo 2.6 source NiGeometryData.h
class NiGeometryData : public NiObject
{
public:
    enum
    {
        NBT_METHOD_NONE = 0x0000,
        NBT_METHOD_MASK = 0xF000,
        TEXTURE_SET_MASK = 0x0001
    };

    virtual bool IsEqual(NiObject* pkObject);

    unsigned int GetNormalBinormalTangentMethod() const { return m_usDataFlags & NBT_METHOD_MASK; }
    unsigned short GetTextureSets() const { return static_cast<unsigned short>(m_usDataFlags & TEXTURE_SET_MASK); }
    unsigned int GetKeepFlags() const { return m_ucKeepFlags; }
    unsigned int GetCompressFlags() const { return m_ucCompressFlags; }

    unsigned short m_usVertices;        // 0x10
    unsigned short m_usID;              // 0x12
    unsigned short m_usDirtyFlags;      // 0x14
    unsigned short m_usDataFlags;       // 0x16
    char m_pad18[8];                    // 0x18
    NiBound m_kBound;                   // 0x20
    TPtrAllocation<NiPoint3> VertexA;   // 0x30
    TPtrAllocation<NiPoint3> NormalA;   // 0x38
    TPtrAllocation<NiColorA> ColorA;    // 0x40
    TPtrAllocation<NiPoint2> TextureA;  // 0x48
    void* m_pkVBLock;                   // 0x50
    unsigned int m_uiMaterialCRC;       // 0x58
    NiAdditionalGeometryData* m_spAdditionalGeomData;  // 0x60
    unsigned char m_ucKeepFlags;        // 0x68
    unsigned char m_ucCompressFlags;    // 0x69
    bool m_bSaveVertexData;             // 0x6a
    bool m_bIgnoreKeepFlags;            // 0x6b
};

// src: PC_PDB_2019 0x141bae950
// src: Gamebryo 2.6 source NiGeometryData.cpp NiGeometryData::IsEqual
bool NiGeometryData::IsEqual(NiObject* pkObject)
{
    if (!NiObject::IsEqual(pkObject))
        return false;

    NiGeometryData* pkData = static_cast<NiGeometryData*>(pkObject);

    // vertices
    unsigned short usVertices = m_usVertices;
    if (usVertices != pkData->m_usVertices)
        return false;

    TPtrAllocation<NiPoint3> kVertex = VertexA;
    TPtrAllocation<NiPoint3> kOtherVertex = pkData->VertexA;
    // both arrays present or both absent
    if (kVertex != kOtherVertex)
        return false;

    if (GetKeepFlags() != pkData->GetKeepFlags())
        return false;

    if (GetCompressFlags() != pkData->GetCompressFlags())
        return false;

    if (kVertex)
    {
        for (unsigned int uiIndex = 0; uiIndex < usVertices; uiIndex++)
        {
            if (kVertex[uiIndex] != kOtherVertex[uiIndex])
                return false;
        }
    }

    // normals
    TPtrAllocation<NiPoint3> kNormal = NormalA;
    TPtrAllocation<NiPoint3> kOtherNormal = pkData->NormalA;
    if (kNormal != kOtherNormal)
        return false;

    if (kNormal)
    {
        if (GetNormalBinormalTangentMethod() !=
            pkData->GetNormalBinormalTangentMethod())
        {
            return false;
        }
        unsigned int uiCount =
            (GetNormalBinormalTangentMethod() == NBT_METHOD_NONE) ?
                usVertices : 3 * usVertices;
        for (unsigned int uiIndex = 0; uiIndex < uiCount; uiIndex++)
        {
            if (kNormal[uiIndex] != kOtherNormal[uiIndex])
                return false;
        }
    }

    // bounds
    if (m_kBound != pkData->m_kBound)
        return false;

    // colors
    // Q14: the other object's copy is declared first (the game tests this object's array first)
    TPtrAllocation<NiColorA> kOtherColor = pkData->ColorA;
    TPtrAllocation<NiColorA> kColor = ColorA;
    if (kColor != kOtherColor)
        return false;

    if (kColor)
    {
        for (unsigned int uiIndex = 0; uiIndex < usVertices; uiIndex++)
        {
            if (NiColorA_operator_ne(kColor[uiIndex], kOtherColor[uiIndex]))
                return false;
        }
    }

    // texture coordinates
    // Q14: as for the colors
    TPtrAllocation<NiPoint2> kOtherTexture = pkData->TextureA;
    TPtrAllocation<NiPoint2> kTexture = TextureA;
    if (kTexture != kOtherTexture)
        return false;

    if (kTexture)
    {
        if (GetTextureSets() != pkData->GetTextureSets())
            return false;

        unsigned int uiQuantity = usVertices * GetTextureSets();
        for (unsigned int uiIndex = 0; uiIndex < uiQuantity; uiIndex++)
        {
            if (kTexture[uiIndex] != kOtherTexture[uiIndex])
                return false;
        }
    }

    if ((m_spAdditionalGeomData && !pkData->m_spAdditionalGeomData) ||
        (!m_spAdditionalGeomData && pkData->m_spAdditionalGeomData))
    {
        return false;
    }

    if (m_spAdditionalGeomData && pkData->m_spAdditionalGeomData &&
        !(m_spAdditionalGeomData->IsEqual(pkData->m_spAdditionalGeomData)))
    {
        return false;
    }
    return true;
}
}   // namespace ns_NiGeometryData_IsEqual
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141bb03b0  gamebryo/corelibs/nimain/NiBound.inl:66
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool NiBound_operator_ne(const Vec4* a, const Vec4* b)
{
    int nEqual = a->m_fX == b->m_fX && a->m_fY == b->m_fY &&
                 a->m_fZ == b->m_fZ && a->m_fW == b->m_fW;

    return (uint8_t)nEqual == 0;
}

// @f4 0x141bb03f0  gamebryo/corelibs/nimain/NiColor.h:209
namespace ns_NiColorA_operator_ne {
struct Vector4 { float x; float y; float z; float w; };
static __forceinline bool Equal4(const Vector4& a, const Vector4& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}
bool NiColorA_operator_ne(const Vector4* a, const Vector4* c)
{
    return !Equal4(*a, *c);
}
}   // namespace ns_NiColorA_operator_ne
