// src/f4staging/f4blk_141ba0000_e_f2_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x141bae950
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_141bae950 {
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

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// NiColorA::operator!= (kept out of line in the game)
bool FUN_141bb03f0(const NiColorA& kColor, const NiColorA& kOther);

class NiBound
{
public:
    bool operator==(const NiBound& kBound) { return m_kCenter == kBound.m_kCenter && m_fRadius == kBound.m_fRadius; }
    bool operator!=(const NiBound& kBound) { return !(*this == kBound); }

    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiAdditionalGeometryData : public NiObject
{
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
            if (FUN_141bb03f0(kColor[uiIndex], kOtherColor[uiIndex]))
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
}   // namespace f4m_141bae950
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
