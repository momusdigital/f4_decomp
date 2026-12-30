// Functions of shared/facegen/BSFaceGenMorph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "types/ScrapHeap.h"
#include "types/FffTriMorphS.h"
#include "types/WrinkleWeightData.h"

// @f4 0x140682290  shared/facegen/BSFaceGenMorph.cpp:215
namespace ns_BSFaceGenMorph_ApplyMorphs {

class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class BSGeometry : public NiObjectNET
{
public:
    uint64_t GetVertexDesc() const;

    uint64_t GetDynamicVertexDesc() const { return vertexDesc; }

private:
    unsigned char geometryData[0x150];
    uint64_t vertexDesc;
};

class BSTriShape : public BSGeometry
{
public:
    unsigned short GetVertexCount() const { return vertexCount; }

private:
    unsigned char triangleData[0xC];
    unsigned short vertexCount;
};

class BSDynamicTriShape : public BSTriShape
{
public:
    void UnlockDynamicData();
    void UpdateDynamicPositions(NiPoint3* positions, bool updateBounds);
    void UpdateDynamicPositionsEyeData(NiPoint3* positions, float* eyeData, bool updateBounds);
};


extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    class AutoScrapBuffer
    {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* GetBuffer() const { return buffer; }

    private:
        void* buffer;
    };

    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* instance, unsigned int* state);
};

class CompactingStore
{
public:
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        CompactingStore* store;
        void* buffer;
    };
};

class BSFaceGenBaseMorphExtraData
{
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor& accessor) const;
};

struct FffTriMorphS
{
    unsigned char nameData[8];
    unsigned char type;
};


namespace BSGraphics
{
namespace Utility
{
void ConvertHALFToNiPoint3Stream(const unsigned short* source, NiPoint3* destination, unsigned int count,
                                unsigned int stride);
void ConvertUByteToFloatStream(float* destination, unsigned int components, const unsigned char* source,
                               unsigned int stride, unsigned int count, float minimum, float maximum,
                               unsigned short* indices);
}
}

extern "C" const unsigned short* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* shape);
extern "C" void ApplyDifferentialMorph_FffTriDiffMorphS_float(FffTriMorphS* morph, float weight, NiPoint3* positions, unsigned int vertexCount);
extern "C" void ApplyWrinkleWeightsToGeometry(WrinkleWeightData* wrinkle, float weight, float* eyeData, unsigned int vertexCount);
extern "C" void ApplyStatisticalMorphToGeometry(FffTriMorphS* morph, float weight, NiPoint3* positions, NiPoint3* basePositions);
extern "C" bool BSFaceGenManager_bApplyWrinkles_uValue_str;
extern "C" const BSFixedString BSFaceGenBaseMorphExtraData_sTag;

namespace BSFaceGenMorph
{
// src: PC_PDB_2019 0x140682290
void ApplyMorphs(unsigned int auiNumMorphs, FffTriMorphS** apMorphs, WrinkleWeightData** apWrinkles, float* apModifiers,
                 BSTriShape* apGeom)
{
    if (!apGeom || !apMorphs || !apModifiers)
        return;

    BSDynamicTriShape* dynamicShape = static_cast<BSDynamicTriShape*>(apGeom);
    ScrapHeap* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    const unsigned short* dynamicData = BSDynamicTriShape_LockDynamicDataForRead(dynamicShape);
    const unsigned int stride = static_cast<unsigned int>(apGeom->GetDynamicVertexDesc() >> 2) & 0x3C;
    float* eyeData = nullptr;
    MemoryManager::AutoScrapBuffer destVertsBuffer(apGeom->GetVertexCount() * sizeof(NiPoint3), 8);
    NiPoint3* positions = static_cast<NiPoint3*>(destVertsBuffer.GetBuffer());
    BSGraphics::Utility::ConvertHALFToNiPoint3Stream(dynamicData, positions, apGeom->GetVertexCount(), stride);

    const uint64_t eyeDataMask = 0x4010000000000000ull;
    const bool hasEyeData = (apGeom->GetVertexDesc() & eyeDataMask) != 0;
    if (hasEyeData)
    {
        eyeData = static_cast<float*>(scrapHeap->Allocate(apGeom->GetVertexCount() * sizeof(float), 8));
        const unsigned int eyeDataOffset = static_cast<unsigned int>(apGeom->GetDynamicVertexDesc() >> 34) & 0x3C;
        BSGraphics::Utility::ConvertUByteToFloatStream(eyeData, 1,
                                                      reinterpret_cast<const unsigned char*>(dynamicData) + eyeDataOffset,
                                                      stride, apGeom->GetVertexCount(), 0.0f, 1.0f, nullptr);
    }

    CompactingStore::Accessor bvaccess;
    NiPoint3* basePositions = nullptr;
    for (unsigned int i = 0; i < auiNumMorphs; ++i)
    {
        FffTriMorphS* morph = apMorphs[i];
        WrinkleWeightData* wrinkle = apWrinkles ? apWrinkles[i] : nullptr;
        const float weight = apModifiers[i];
        if (morph->type == 0)
        {
            ApplyDifferentialMorph_FffTriDiffMorphS_float(morph, weight, positions, apGeom->GetVertexCount());
            if (wrinkle && hasEyeData && BSFaceGenManager_bApplyWrinkles_uValue_str)
                ApplyWrinkleWeightsToGeometry(wrinkle, weight, eyeData, apGeom->GetVertexCount());
        }
        else
        {
            if (!basePositions)
            {
                BSFaceGenBaseMorphExtraData* baseMorph = reinterpret_cast<BSFaceGenBaseMorphExtraData*>(
                    apGeom->GetExtraData(BSFaceGenBaseMorphExtraData_sTag));
                basePositions = baseMorph->AccessBaseVerts(bvaccess);
            }
            ApplyStatisticalMorphToGeometry(morph, weight, positions, basePositions);
        }
    }

    if (hasEyeData)
        dynamicShape->UpdateDynamicPositionsEyeData(positions, eyeData, false);
    else
        dynamicShape->UpdateDynamicPositions(positions, false);
    dynamicShape->UnlockDynamicData();
    scrapHeap->Deallocate(eyeData);
}
}
}   // namespace ns_BSFaceGenMorph_ApplyMorphs

// @f4 0x140682580  shared/facegen/BSFaceGenMorph.cpp:288
namespace ns_BSFaceGenMorph_ApplyMorphsToBase {
class NiExtraData {};
class NiObjectNET {
public:
    NiExtraData* GetExtraData(BSFixedString const&) const;
};
class BSTriShape : public NiObjectNET {};
class CompactingStore {
public:
    class Accessor {
    public:
        Accessor();
        ~Accessor();
    private:
        CompactingStore* store;
        void* data;
    };
};
class BSFaceGenBaseMorphExtraData : public NiExtraData {
public:
    NiPoint3* AccessBaseVerts(CompactingStore::Accessor&) const;
    char morphData[0x24];
    unsigned int vertexCount;
};
struct FffTriMorphS {
    char name[8];
    unsigned char format;
};
struct SparseTriMorph : FffTriMorphS {
    char morphData[0x27];
    unsigned int requiredVertexCount;
};
struct DenseTriMorph : FffTriMorphS {
    char morphData[0x1f];
    unsigned int vertexCount;
};
extern "C" BSFixedString BSFaceGenBaseMorphExtraData_sTag;
extern "C" void ApplyDifferentialMorph_FffTriDiffMorphS_float(SparseTriMorph*, float, NiPoint3*, unsigned int);
extern "C" void ApplyStatisticalMorphToBase(DenseTriMorph*, float, NiPoint3*, unsigned int);

namespace BSFaceGenMorph {
// src: PC_PDB_2019 0x140682580
void ApplyMorphsToBase(unsigned int auiNumMorphs, FffTriMorphS** apMorphs, float* apModifiers, BSTriShape* apGeom)
{
    if (!apGeom || !apMorphs || !apModifiers)
        return;

    BSFaceGenBaseMorphExtraData* base = static_cast<BSFaceGenBaseMorphExtraData*>(apGeom->GetExtraData(BSFaceGenBaseMorphExtraData_sTag));
    unsigned int vertexCount = base->vertexCount;
    CompactingStore::Accessor bvaccess;
    NiPoint3* verts = base->AccessBaseVerts(bvaccess);
    for (unsigned int i = 0; i < auiNumMorphs; ++i) {
        FffTriMorphS* morph = *apMorphs;
        float weight = *apModifiers;
        if (morph->format == 0 && weight >= -1.0f && !(weight > 1.0f) &&
            vertexCount >= static_cast<SparseTriMorph*>(morph)->requiredVertexCount) {
            ApplyDifferentialMorph_FffTriDiffMorphS_float(static_cast<SparseTriMorph*>(morph), weight, verts, vertexCount);
        } else if (morph->format == 1) {
            DenseTriMorph* dense = static_cast<DenseTriMorph*>(morph);
            ApplyStatisticalMorphToBase(dense, weight, verts, vertexCount < dense->vertexCount ? vertexCount : dense->vertexCount);
        }
        ++apMorphs;
        ++apModifiers;
    }
}
}
}   // namespace ns_BSFaceGenMorph_ApplyMorphsToBase

// @f4 0x140682a90  shared/facegen/BSFaceGenMorph.cpp:73
namespace ns_ApplyDifferentialMorph {
namespace CompactingStore
{
    class StoreBlock;

    // src: PC_PDB_2019 (??0Accessor@CompactingStore@@QEAA@XZ 0x141b16c20, ??1Accessor@CompactingStore@@QEAA@XZ 0x141b16ce0);
    // layout as HandleType::Access 0x141b16bb0 fills it (store block, then the block's address)
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

        StoreBlock* pStoreBlock;
        void* pAddress;
    };
}

// src: PC_PDB_2019 (??0?$CSArray@I@@QEAA@XZ 0x142935bd0 builds the heap allocator, then BSTArrayBase at +0x10)
template <class T>
class CSArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (the element buffer, null while the array is empty)
    T* QData() const { return size ? static_cast<T*>(data) : 0; }
};


// src: PC_PDB_2019 (56 bytes)
struct FffTriDiffMorphS : FffTriMorphS
{
    CSArray<short> vtxDelta;            // 0x10
    float fScale;                       // 0x28
    unsigned int uiVertCount;           // 0x2c
    unsigned int uiDestVertCount;       // 0x30
    unsigned int uiRunCount;            // 0x34
};

// DirectXMath XMVECTOR constants used by XMLoadShort4 (no map names; their game addresses)
extern const __m128 DirectX_g_XMMaskX16Y16Z16W16;     // g_XMMaskX16Y16Z16W16
extern const __m128 DirectX_g_XMFlipX16Y16Z16W16;     // g_XMFlipX16Y16Z16W16
extern const __m128 DirectX_g_XMFixX16Y16Z16W16;     // g_XMFixX16Y16Z16W16
extern const __m128 DirectX_g_XMFixupY16W16;     // g_XMFixupY16W16

namespace
{
    // src: reasoned name (the body of DirectXMath's XMLoadShort4, Windows 8 SDK: four signed shorts to floats)
    inline __m128 LoadShort4(const short* apSource)
    {
        __m128d vIntd = _mm_load1_pd(reinterpret_cast<const double*>(apSource));
        __m128 vTemp = _mm_and_ps(_mm_castpd_ps(vIntd), DirectX_g_XMMaskX16Y16Z16W16);
        vTemp = _mm_xor_ps(vTemp, DirectX_g_XMFlipX16Y16Z16W16);
        vTemp = _mm_cvtepi32_ps(_mm_castps_si128(vTemp));
        vTemp = _mm_add_ps(vTemp, DirectX_g_XMFixX16Y16Z16W16);
        vTemp = _mm_mul_ps(vTemp, DirectX_g_XMFixupY16W16);
        return _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 1, 2, 0));
    }

    // src: reasoned name (four vertices = three vectors of positions, moved by three vectors of packed deltas)
    inline void ApplyDeltaBlock(NiPoint3*& arpVert, const short*& arpDelta, __m128 aWeight)
    {
        float* pPos = &arpVert->x;
        __m128 vBase1 = _mm_loadu_ps(pPos + 0);
        __m128 vBase2 = _mm_loadu_ps(pPos + 4);
        __m128 vBase3 = _mm_loadu_ps(pPos + 8);
        __m128 vDelta1 = LoadShort4(arpDelta + 0);
        __m128 vDelta2 = LoadShort4(arpDelta + 4);
        __m128 vDelta3 = LoadShort4(arpDelta + 8);
        _mm_storeu_ps(pPos + 0, _mm_add_ps(_mm_mul_ps(vDelta1, aWeight), vBase1));
        _mm_storeu_ps(pPos + 4, _mm_add_ps(_mm_mul_ps(vDelta2, aWeight), vBase2));
        _mm_storeu_ps(pPos + 8, _mm_add_ps(_mm_mul_ps(vDelta3, aWeight), vBase3));
        arpVert += 4;
        arpDelta += 12;
    }

    // src: PC_PDB_2019 0x140682a90
    void ApplyDifferentialMorph(const FffTriDiffMorphS* apMorph, float afModifierValue, NiPoint3* apVerts, unsigned int auiNumVerts)
    {
        float fScale = afModifierValue * apMorph->fScale;
        if (auiNumVerts < apMorph->uiDestVertCount)
            return;
        unsigned int uiRuns = apMorph->uiRunCount;
        unsigned int uiRemaining = apMorph->uiVertCount;
        CompactingStore::Accessor runAccess;
        const short* pDeltaData = uiRuns ? apMorph->vtxDelta.QData() : 0;
        const signed char* pRun = pDeltaData ? reinterpret_cast<const signed char*>(pDeltaData + 3u * apMorph->uiVertCount) : 0;
        CompactingStore::Accessor srcVertAccess;
        const short* pDelta = apMorph->vtxDelta.QData();
        __m128 vWeight = _mm_set1_ps(fScale);
        while (uiRuns)
        {
            int iLength = *pRun++;
            --uiRuns;
            if (iLength < 0)
                apVerts += (-iLength) * 4;
            else
            {
                uiRemaining -= iLength * 4;
                while (iLength--)
                    ApplyDeltaBlock(apVerts, pDelta, vWeight);
            }
        }
        for (unsigned int i = 0; i < (uiRemaining >> 2); ++i)
            ApplyDeltaBlock(apVerts, pDelta, vWeight);
        uiRemaining %= 4;
        for (unsigned int i = 0; i < uiRemaining; ++i)
        {
            apVerts->x += (*pDelta++) * fScale;
            apVerts->y += (*pDelta++) * fScale;
            apVerts->z += (*pDelta++) * fScale;
            ++apVerts;
        }
    }
}
}   // namespace ns_ApplyDifferentialMorph
