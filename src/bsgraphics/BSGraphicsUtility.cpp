// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint2.h"
#include "NiExtraData.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "NiObject.h"
#include <new>
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "NiPointer_NiTexture.h"
#include <emmintrin.h>
#include <utility>
#include "BSScrapArray.h"
#include <DirectXPackedVector.h>
#include <wchar.h>
#include "Setting.h"
#include <stdlib.h>
#include "shared/ArenaPage.h"
#include "shared/BlockPool.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/PoolBlock.h"
#include "shared/QueueNode.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "BSReadWriteLock.h"
#include "shared/Sink.h"
#include "shared/NiColorA.h"
#include "NiPointer.h"
#include "shared/NiTNewInterface.h"
#include "shared/BSStaticStringT.h"
#include "shared/NiBinaryStream.h"
#include "fields/NiBinaryExtraData.h"
#include "types/NiRTTI.h"
#include "types/NiGeometry.h"
#include "types/ScrapHeap.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiAlphaProperty.h"
#include "types/NiCloningProcess.h"
#include "types/NiControllerManager.h"
#include "types/NiCullingProcess.h"
#include "types/NiBinaryExtraData.h"
#include "types/BSGeometrySegmentData.h"
#include "types/BSMeshLODTriShape.h"
#include "types/NiCollisionObject.h"
#include "types/BSGeometry.h"
#include "types/BSLeafAnimNode.h"
#include "types/NiNode.h"
#include "types/NiExtraDataContainer.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x141d23a20  bsgraphics/BSGraphicsUtility.cpp:102
namespace ns_BSGraphics_Utility_CalculateBoneMatrices {
namespace BSSkin { class BoneData; }


namespace BSSkin {
    class Instance {
    public:
        unsigned char unk000[0x28];
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> worldTransforms;
        BoneData* boneData;
        unsigned char unk048[8];
        NiPoint3A* scales;
        BSSpinLock lock;
        unsigned char unk060[0x40];
        float* currentPalette;
        float* previousPalette;
        unsigned int numMatrices, rowsPerMatrix, capacityBytes, lastFrame;
    };
}
class BSGeometry {
public:
    unsigned char unk000[0x140];
    BSSkin::Instance* spSkinInstance;
};
extern unsigned int BSGraphics_gState_uiFrameCount;
void* _NiAlignedMalloc(size_t, size_t);
void _NiAlignedFree(void*);

struct BoneMatrixWriter {
    NiPoint3A*& scales;
    unsigned int& boneIndex;
    const BSSkin::BoneData* boneData;
    float*& matrices;
    unsigned int& outputIndex;
};

extern "C" int BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069(const BSTArray<const NiTransform*, BSTArrayHeapAllocator>*, BoneMatrixWriter);

namespace BSGraphics { namespace Utility {
    void CalculateBoneMatrices(const BSGeometry& arGeometry);
} }

// src: PC_PDB_2019 0x141d23a20
void BSGraphics::Utility::CalculateBoneMatrices(const BSGeometry& arGeometry)
{
    BSSkin::Instance* skin = arGeometry.spSkinInstance;
    { BSAutoLock<BSSpinLock> guard(skin->lock); }
    if (skin->lastFrame != BSGraphics_gState_uiFrameCount) {

        bool resized = false;
        const unsigned int count = skin->worldTransforms.size;
        float* pfBoneMatrices = skin->currentPalette;
        float* history = skin->previousPalette;
        const unsigned int bytes = count * 3 * 16;
        if (bytes > skin->capacityBytes) {
            _NiAlignedFree(pfBoneMatrices);
            pfBoneMatrices = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            skin->capacityBytes = bytes;
            skin->currentPalette = pfBoneMatrices;
            _NiAlignedFree(history);
            skin->previousPalette = history = static_cast<float*>(_NiAlignedMalloc(count * 12 * sizeof(float), 16));
            resized = true;
        } else {
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        }
        NiPoint3A* pscaleA = skin->scales;
        skin->numMatrices = count;
        skin->rowsPerMatrix = 3;
        unsigned int I = 0, uiIndex = 0;
        const BoneMatrixWriter writer = { pscaleA, I, skin->boneData, pfBoneMatrices, uiIndex };
        BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069(&skin->worldTransforms, writer);
        if (resized)
            memcpy_s(history, count * 3 * (4 * sizeof(float)), pfBoneMatrices, count * 3 * (4 * sizeof(float)));
        skin->lastFrame = BSGraphics_gState_uiFrameCount;
    }
}
}   // namespace ns_BSGraphics_Utility_CalculateBoneMatrices

// @f4 0x141d23c10  bsgraphics/BSGraphicsUtility.cpp:355
namespace ns_BSGraphics_Utility_PackVertexData {
class NiColorA {
public:
    float r,g,b,a;
    void GetRGBA(unsigned int* apDest) const {
        unsigned int uiR = (unsigned int)(r * 255.0f);
        unsigned int uiG = (unsigned int)(g * 255.0f);
        unsigned int uiB = (unsigned int)(b * 255.0f);
        unsigned int uiA = (unsigned int)(a * 255.0f);
        *apDest = (uiR & 0xFF);
        *apDest |= ((uiG & 0xFF) << 8);
        *apDest |= ((uiB & 0xFF) << 16);
        *apDest |= ((uiA & 0xFF) << 24);
    }
};
static_assert(sizeof(NiColorA)==16 && sizeof(NiPoint2)==8 && sizeof(NiPoint3)==12,"vertex channels");

namespace BSGraphics {
    enum VertexDescEntry { Position, TexCoord0, TexCoord1, Normal, Binormal, Color, Skin, Landscape, Eye };
}

namespace DirectX
{
namespace PackedVector
{
// DirectX::PackedVector::XMConvertFloatToHalfStream (src: PC_PDB_2019 0x141bc40c0)
unsigned short* XMConvertFloatToHalfStream(unsigned short* apOut, uint64_t auiOutStride, const float* apIn, uint64_t auiInStride, uint64_t auiCount);
}
}

namespace BSGraphics
{
namespace Utility
{
// BSGraphics::Utility::ConvertFloatToHalfStream (src: PC_PDB_2019 0x141d27a40)
void ConvertFloatToHalfStream(unsigned short* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, unsigned short* apVertexMap);
// BSGraphics::Utility::ConvertFloatToUByteStream (src: PC_PDB_2019 0x141d27dc0)
void ConvertFloatToUByteStream(unsigned char* apOut, unsigned int auiOutStride, float* apIn, unsigned int auiInStride, unsigned int auiCount, float afMin, float afMax, unsigned short* apVertexMap);

// @f4-second-body 0x141d2d280
// src: PC_PDB_2019 0x141d2d280 (BSGraphics::Utility::PackVertexData_ProcessAttribute, wasInlined)
void PackVertexData_ProcessAttribute(void* apSourceData,unsigned& auiOffset,
        unsigned* apStride,uint64_t& auiVertexDesc,VertexDescEntry aeEntry,unsigned auiSourceDataSize,unsigned auiDynamicFlags)
{
    const unsigned stream=(auiDynamicFlags >> aeEntry)&1;
    if (apSourceData || stream) {
        auiOffset=apStride[stream];
        if (aeEntry!=Position) {
            auiVertexDesc=(auiVertexDesc & ~(uint64_t(15)<<(4*aeEntry+4))) | (uint64_t(auiOffset)<<(4*aeEntry+2));
        }
        auiVertexDesc |= (uint64_t(1)<<44) << (10*stream+aeEntry);
        apStride[stream]+=auiSourceDataSize;
    }
}

// src: PC_PDB_2019 0x141d23c10
uint64_t PackVertexData(unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1,
                        NiPoint3* apNormals, NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors,
                        NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices, NiColorA* apLandscapeData1,
                        NiColorA* apLandscapeData2, float* apEyeData, char* apBuffer, unsigned int& auiBufferSize,
                        unsigned short* apVertexMap, unsigned int auiDynamicFlags, unsigned short* apTangentXBuffer,
                        unsigned int auiTangentXBufferStride)
{
    uint64_t uiDesc=0;
    unsigned uistride[2];
    unsigned uiPositionsOffset=0;
    unsigned uiTexCoords0Offset=0;
    unsigned uiTexCoords1Offset=0;
    unsigned uiNormalsOffset=0;
    unsigned uiBinormalsOffset=0;
    unsigned uiColorsOffset=0;
    unsigned uiSkinBoneWeightsOffset=0;
    unsigned uiLandscapeDataOffset=0;
    unsigned uiEyeDataOffset=0;
    uistride[0]=0;
    uistride[1]=0;
    PackVertexData_ProcessAttribute(apPositions,uiPositionsOffset,uistride,uiDesc,Position,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords0,uiTexCoords0Offset,uistride,uiDesc,TexCoord0,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apTexCoords1,uiTexCoords1Offset,uistride,uiDesc,TexCoord1,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apNormals,uiNormalsOffset,uistride,uiDesc,Normal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apBinormals,uiBinormalsOffset,uistride,uiDesc,Binormal,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apColors,uiColorsOffset,uistride,uiDesc,Color,4,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apSkinBoneWeights,uiSkinBoneWeightsOffset,uistride,uiDesc,Skin,12,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apLandscapeData1,uiLandscapeDataOffset,uistride,uiDesc,Landscape,8,auiDynamicFlags);
    PackVertexData_ProcessAttribute(apEyeData,uiEyeDataOffset,uistride,uiDesc,Eye,4,auiDynamicFlags);
    uiDesc=(uiDesc & ~uint64_t(15)) | (uint64_t(uistride[0])>>2);
    uiDesc=(uiDesc & ~uint64_t(0xf0)) | (uint64_t(uistride[1])<<2);
    const unsigned uiNeededSize=uistride[0]*auiNumVertices;
    if (apBuffer && uiNeededSize <= auiBufferSize)
    {
        if (apPositions && !(auiDynamicFlags & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)apBuffer, uistride[0], (float*)apPositions, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 2), uistride[0], (float*)apPositions + 1, 12, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + 4), uistride[0], (float*)apPositions + 2, 12, auiNumVertices, apVertexMap);
        }

        const unsigned tangentDynamic=(auiDynamicFlags>>4)&1;
        if (apTangents && !tangentDynamic)
        {
            if (auiDynamicFlags & 1)
                ConvertFloatToHalfStream(apTangentXBuffer, auiTangentXBufferStride, (float*)apTangents, 12, auiNumVertices, apVertexMap);
            else
                ConvertFloatToHalfStream((unsigned short*)(apBuffer + 6), uistride[0], (float*)apTangents, 12, auiNumVertices, apVertexMap);
        }

        if (apTexCoords0 && !((auiDynamicFlags >> 1) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiTexCoords0Offset);
            ConvertFloatToHalfStream(pDst, uistride[0], (float*)apTexCoords0, 8, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apTexCoords0 + 1, 8, auiNumVertices, apVertexMap);
        }

        if (apTexCoords1 && !((auiDynamicFlags >> 2) & 1))
        {
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset), uistride[0], (float*)apTexCoords1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 2), uistride[0], (float*)apTexCoords1 + 1, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 4), uistride[0], (float*)apTexCoords1 + 2, 16, auiNumVertices, apVertexMap);
            ConvertFloatToHalfStream((unsigned short*)(apBuffer + uiTexCoords1Offset + 6), uistride[0], (float*)apTexCoords1 + 3, 16, auiNumVertices, apVertexMap);
        }

        const float maximum=1.0f;
        const float minimum=-1.0f;
        if (apNormals && !((auiDynamicFlags >> 3) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset), uistride[0], (float*)apNormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 1), uistride[0], (float*)apNormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 2), uistride[0], (float*)apNormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiNormalsOffset + 3), uistride[0], (float*)apTangents + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apBinormals && !tangentDynamic)
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset), uistride[0], (float*)apBinormals, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 1), uistride[0], (float*)apBinormals + 1, 12, auiNumVertices, minimum, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 2), uistride[0], (float*)apBinormals + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
            if (apTangents)
                ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiBinormalsOffset + 3), uistride[0], (float*)apTangents + 2, 12, auiNumVertices, minimum, maximum, apVertexMap);
        }

        if (apColors && !((auiDynamicFlags >> 5) & 1))
        {
            uint32_t* pDst=reinterpret_cast<uint32_t*>(apBuffer+uiColorsOffset);
            unsigned step=uistride[0]/4;
            for (unsigned i=0; i<auiNumVertices; ++i) {
                const NiColorA& c=apColors[apVertexMap ? apVertexMap[i] : i];
                c.GetRGBA(pDst);
                pDst+=step;
            }
        }

        if (apSkinBoneWeights && !((auiDynamicFlags >> 6) & 1))
        {
            unsigned short* pDst = (unsigned short*)(apBuffer + uiSkinBoneWeightsOffset);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst, uistride[0], (float*)apSkinBoneWeights, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 1, uistride[0], (float*)apSkinBoneWeights + 1, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 2, uistride[0], (float*)apSkinBoneWeights + 2, 16, auiNumVertices);
            DirectX::PackedVector::XMConvertFloatToHalfStream(pDst + 3, uistride[0], (float*)apSkinBoneWeights + 3, 16, auiNumVertices);

            const unsigned indexStride=uistride[0]>>2;
            uint32_t* pIndicesDst = (uint32_t*)(pDst + 4);
            uint32_t* pIndicesSrc = (uint32_t*)apSkinBoneIndices;
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                *pIndicesDst = *pIndicesSrc;
                ++pIndicesSrc;
                pIndicesDst += indexStride;
            }
        }

        if (apLandscapeData1 && !((auiDynamicFlags >> 7) & 1))
        {
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset), uistride[0], (float*)apLandscapeData1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 1), uistride[0], (float*)apLandscapeData1 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 2), uistride[0], (float*)apLandscapeData1 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 3), uistride[0], (float*)apLandscapeData1 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 4), uistride[0], (float*)apLandscapeData2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 5), uistride[0], (float*)apLandscapeData2 + 1, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 6), uistride[0], (float*)apLandscapeData2 + 2, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
            ConvertFloatToUByteStream((unsigned char*)(apBuffer + uiLandscapeDataOffset + 7), uistride[0], (float*)apLandscapeData2 + 3, 16, auiNumVertices, 0.0f, maximum, apVertexMap);
        }

        if (apEyeData && !((auiDynamicFlags >> 8) & 1))
        {
            const unsigned eyeStride=uistride[0]>>2;
            float* pDst = reinterpret_cast<float*>(apBuffer + uiEyeDataOffset);
            for (unsigned int i = 0; i < auiNumVertices; ++i)
            {
                unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
                *pDst = apEyeData[uiIndex];
                pDst += eyeStride;
            }
        }
    }

    auiBufferSize = uiNeededSize;
    return uiDesc;
}
}
}
}   // namespace ns_BSGraphics_Utility_PackVertexData

// @f4 0x141d26960  bsgraphics/BSGraphicsUtility.cpp:743
namespace ns_BSGraphics_Utility_CreateTriShape {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class NiObjectNET { public: bool AddExtraData(NiExtraData* d); };
class BSPositionData : public NiExtraData {
public:
  struct VertexDescInfo { unsigned int a, b, c, d; };  // src: reasoned
  static BSPositionData* CreateFromVertexIndexData(void* buf, unsigned short* idx, unsigned int numVerts, unsigned int numIdx, const VertexDescInfo& info, bool skinned);
};
class BSTriShape : public NiObjectNET {
public:
  char pad[0x120];  // NiObjectNET stand-in is empty: base adds 0 bytes
  NiBound kBound;
  char pad2[0x140 - 0x121];
  void* spSkinInstance;  // src: reasoned
  char pad3[8];
  unsigned long long vertexDesc;  // src: reasoned
  char pad4[0x170 - 0x158];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris);
  BSTriShape();
};
namespace BSGraphics {
namespace Utility {
BSTriShape* CreateTriShape(unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData, bool aGeneratePositionData)
{
  if (auiNumVertices && auiNumTriangles) {
    ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
    unsigned int uibufsize = 0;
    PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
    char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
    unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
      apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
    TriShape* shape = BSGraphics_gRenderer.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
    BSTriShape* result = new BSTriShape(shape, desc, auiNumVertices, auiNumTriangles);
    if (result && aGeneratePositionData) {
      unsigned long long vd = result->vertexDesc;
      BSPositionData::VertexDescInfo vertexDescInfo;
      vertexDescInfo.a = (unsigned int)((vd << 2) & 0x3c);
      vertexDescInfo.b = (unsigned int)((vd >> 2) & 0x3c);
      vertexDescInfo.c = (unsigned int)((vd >> 14) & 0x3c);
      bool skinned = result->spSkinInstance != 0;
      if (skinned) vertexDescInfo.d = (unsigned int)((vd >> 26) & 0x3c);
      BSPositionData* pd = BSPositionData::CreateFromVertexIndexData(buf, apIndices, auiNumVertices, auiNumTriangles * 3, vertexDescInfo, skinned);
      if (pd) result->AddExtraData(pd);
    }
    heap->Deallocate(buf);
    result->kBound.ComputeFromData(auiNumVertices, apPositions);
    return result;
  }
  return new BSTriShape();
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateTriShape

// @f4 0x141d26d40  bsgraphics/BSGraphicsUtility.cpp:812
namespace ns_BSGraphics_Utility_CreateDynamicTriShape {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class DynamicTriShape;
class Renderer {
public:
  char pad;
  DynamicTriShape* CreateDynamicTriShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSDynamicTriShape;
void* BSDynamicTriShape_LockDynamicData(BSDynamicTriShape* s);
void BSGeometry_SetRendererData(BSDynamicTriShape* s, BSGraphics::DynamicTriShape* r);
class BSDynamicTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x1b0 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSDynamicTriShape(unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int dynSize);
  void UnlockDynamicData();
};
namespace BSGraphics {
namespace Utility {
BSDynamicTriShape* CreateDynamicTriShape(unsigned int auiDynamicFlags, unsigned int auiNumTriangles, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, auiDynamicFlags, 0, 0);
  unsigned int stride = (unsigned int)((desc >> 2) & 0x3c);
  char* buf = (char*)heap->Allocate(uibufsize, 8);
  BSDynamicTriShape* result = new BSDynamicTriShape(desc, auiNumVertices, auiNumTriangles, stride * auiNumVertices);
  unsigned short* dyn = (unsigned short*)BSDynamicTriShape_LockDynamicData(result) + 3;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, auiDynamicFlags, dyn, stride);
  DynamicTriShape* shape = BSGraphics_gRenderer.CreateDynamicTriShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumTriangles * 3);
  BSGeometry_SetRendererData(result, shape);
  if (apPositions) result->kBound.ComputeFromData(auiNumVertices, apPositions);
  heap->Deallocate(buf);
  result->UnlockDynamicData();
  return result;
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateDynamicTriShape

// @f4 0x141d27060  bsgraphics/BSGraphicsUtility.cpp:869
namespace ns_BSGraphics_Utility_CreateSubIndexTriShape {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class TriShape;
class Renderer {
public:
  char pad;
  TriShape* CreateTriShape(unsigned int& size, void* data, unsigned long long desc, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSSubIndexTriShape {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x190 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSSubIndexTriShape(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numTris, unsigned int numSegs);
};
namespace BSGraphics {
namespace Utility {
BSSubIndexTriShape* CreateSubIndexTriShape(unsigned int auiNumTriangles, unsigned int auiNumSegments, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  TriShape* shape = BSGraphics_gRenderer.CreateTriShape(uibufsize, buf, desc, apIndices, auiNumTriangles * 3);
  BSSubIndexTriShape* result = new BSSubIndexTriShape(shape, desc, auiNumVertices, auiNumTriangles, auiNumSegments);
  heap->Deallocate(buf);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateSubIndexTriShape

// @f4 0x141d27340  bsgraphics/BSGraphicsUtility.cpp:926
namespace ns_BSGraphics_Utility_CreateLineShape {
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
  static MemoryManager& GetSingleton()
  {
    if (MemoryManager_Instance_uiinitFence != 2) UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *(MemoryManager*)&MemoryManager_Instance_cbuffer;
  }
  void* Allocate(unsigned long long size, unsigned int align, bool aligned);
  void Deallocate(void* p, bool aligned);
  ScrapHeap* GetThreadScrapHeap();
protected:
  static void UpdateInitState(char* mm, unsigned int* state);
};
class NiBound { public: void ComputeFromData(int n, const NiPoint3* p); };
namespace BSGraphics {
class LineShape;
class Renderer {
public:
  char pad;
  LineShape* CreateLineShape(void* data, unsigned int size, unsigned long long desc, unsigned int numVerts, unsigned short* idx, unsigned int numIdx);
};
namespace Utility {
unsigned long long PackVertexData(unsigned int n, NiPoint3* pos, NiPoint2* uv0, NiColorA* uv1, NiPoint3* nrm, NiPoint3* bin, NiPoint3* tan,
  NiColorA* col, NiColorA* skinW, unsigned char* skinI, NiColorA* land1, NiColorA* land2, float* eye,
  char* buf, unsigned int& bufsize, unsigned short* idx, unsigned int numTri, unsigned short* idx2, unsigned int numTri2);
}
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
class BSLines {
public:
  char pad[0x120];
  NiBound kBound;
  char pad2[0x170 - 0x121];
  static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0x10, true); }
  static void operator delete(void* p) { MemoryManager::GetSingleton().Deallocate(p, true); }
  BSLines(void* shape, unsigned long long desc, unsigned int numVerts, unsigned int numLines);
};
namespace BSGraphics {
namespace Utility {
BSLines* CreateLineShape(unsigned int auiNumLines, unsigned short* apIndices,
  unsigned int auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
  NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, unsigned char* apSkinBoneIndices,
  NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
{
  ScrapHeap* heap = MemoryManager::GetSingleton().GetThreadScrapHeap();
  unsigned int uibufsize = 0;
  PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, uibufsize, 0, 0, 0, 0);
  char* buf = (char*)heap->Allocate(uibufsize * 2, 8);
  unsigned long long desc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
    apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buf, uibufsize, 0, 0, 0, 0);
  LineShape* shape = BSGraphics_gRenderer.CreateLineShape(buf, uibufsize, desc, auiNumVertices, apIndices, auiNumLines * 2);
  heap->Deallocate(buf);
  BSLines* result = new BSLines(shape, desc, auiNumVertices, auiNumLines);
  result->kBound.ComputeFromData(auiNumVertices, apPositions);
  return result;
}
}
}
}   // namespace ns_BSGraphics_Utility_CreateLineShape

// @f4 0x141d27610  bsgraphics/BSGraphicsUtility.cpp:962
namespace ns_BSGraphics_Utility_CreateDynamicLineShape {
// Builds a dynamic line shape: packs the vertex streams into a scrap buffer, creates the
// BSDynamicLines geometry, fills its dynamic data and renderer shape, and computes its bound.


// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);
    // src: PC_PDB_2019 0x141b0e470
    ScrapHeap* GetThreadScrapHeap();

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
// src: PC_PDB_2019
// src: PC_PDB_2019


// Objects of the Ni hierarchy live on the aligned engine heap.  src: PC_PDB_2019
class NiMemObject {
public:
    void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0x10, true); }
    void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, true); }
};

namespace BSGraphics {
    // src: PC_PDB_2019
    class DynamicLineShape;

    // src: PC_PDB_2019
    class Renderer {
    public:
        // src: PC_PDB_2019 0x141d0d180
        DynamicLineShape* CreateDynamicLineShape(void* vertexData, uint32_t vertexDataSize, uint64_t vertexDesc,
            uint32_t vertexCount, uint16_t* indices, uint32_t indexCount);
    };
}

// src: PC_PDB_2019
class BSDynamicLines : public NiMemObject {
public:
    // src: PC_PDB_2019 0x142976c50
    BSDynamicLines(uint64_t vertexDesc, uint32_t vertexCount, uint32_t lineCount, uint32_t dynamicDataSize);

    // src: PC_PDB_2019 0x142976db0
    void* LockDynamicData();
    // src: PC_PDB_2019 0x142976de0
    void UnlockDynamicData();

    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    NiBound bound;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t spSkinInstance_m_pObject;
    uint64_t pRendererData;
    uint64_t uiVertexDesc;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t pDynamicData;
    uint64_t unk188;
};

void BSGeometry_SetRendererData(BSDynamicLines* geometry, BSGraphics::DynamicLineShape* shape);

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSGraphics {
namespace Utility {

    // src: PC_PDB_2019 0x141d23c10
    uint64_t PackVertexData(uint32_t vertexCount, NiPoint3* positions, NiPoint2* texCoords0, NiColorA* colors,
        NiPoint3* normals, NiPoint3* binormals, NiPoint3* tangents, NiColorA* texCoords1, NiColorA* texCoords2,
        uint8_t* boneIndices, NiColorA* boneWeights, NiColorA* landData, float* eyeData, char* buffer,
        uint32_t& bufferSize, uint16_t* triangles, uint32_t triangleCount, uint16_t* dynamicData,
        uint32_t dynamicStride);

    // src: PC_PDB_2019 0x141d27610
    BSDynamicLines* CreateDynamicLineShape(uint32_t auiDynamicFlags, uint32_t indexLineCount, uint16_t* apIndices,
        uint32_t auiNumVertices, NiPoint3* apPositions, NiPoint2* apTexCoords0, NiColorA* apTexCoords1, NiPoint3* apNormals,
        NiPoint3* apBinormals, NiPoint3* apTangents, NiColorA* apColors, NiColorA* apSkinBoneWeights, uint8_t* apSkinBoneIndices,
        NiColorA* apLandscapeData1, NiColorA* apLandscapeData2, float* apEyeData)
    {
        ScrapHeap* scrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
        uint32_t bufferSize = 0;
        uint64_t vertexDesc = PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals,
            apTangents, apColors, apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, 0, bufferSize, 0,
            auiDynamicFlags, 0, 0);
        uint32_t stride = (vertexDesc >> 2) & 0x3C;
        char* buffer = static_cast<char*>(scrapHeap->Allocate(bufferSize, 8));
        BSDynamicLines* lines = new BSDynamicLines(vertexDesc, auiNumVertices, indexLineCount, stride * auiNumVertices);
        uint16_t* dynamicData = static_cast<uint16_t*>(lines->LockDynamicData()) + 3;
        PackVertexData(auiNumVertices, apPositions, apTexCoords0, apTexCoords1, apNormals, apBinormals, apTangents, apColors,
            apSkinBoneWeights, apSkinBoneIndices, apLandscapeData1, apLandscapeData2, apEyeData, buffer, bufferSize, 0, auiDynamicFlags,
            dynamicData, stride);
        BSGraphics::DynamicLineShape* shape = BSGraphics_gRenderer.CreateDynamicLineShape(buffer, bufferSize, vertexDesc,
            auiNumVertices, apIndices, indexLineCount * 2);
        BSGeometry_SetRendererData(lines, shape);
        lines->UnlockDynamicData();
        if (apPositions) {
            lines->bound.ComputeFromData(auiNumVertices, apPositions);
        }
        scrapHeap->Deallocate(buffer);
        return lines;
    }

}
}
}   // namespace ns_BSGraphics_Utility_CreateDynamicLineShape

// @f4 0x141d27930  bsgraphics/BSGraphicsUtility.cpp:1008
void DirectX_PackedVector_XMConvertHalfToFloatStream(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSGraphics_Utility_ConvertHALFToNiPoint3Stream(int64_t apSrc,int64_t apDest,uint32_t auiCount,uint32_t auiStride)

{

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(apDest),(uint64_t)(0xc),(uint64_t)(apSrc),(uint64_t)(auiStride),(uint64_t)(auiCount));

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(apDest + 4),(uint64_t)(0xc),(uint64_t)(apSrc + 2),(uint64_t)(auiStride),(uint64_t)(auiCount));

  DirectX_PackedVector_XMConvertHalfToFloatStream((uint64_t)(apDest + 8),(uint64_t)(0xc),(uint64_t)(apSrc + 4),(uint64_t)(auiStride),(uint64_t)(auiCount));

  return;

}

// @f4 0x141d279c0  bsgraphics/BSGraphicsUtility.cpp:1015
uint64_t DirectX_PackedVector_XMConvertFloatToHalfStream(uint64_t, uint32_t, uint64_t, uint32_t, uint64_t);

uint64_t BSGraphics_Utility_ConvertNiPoint3ToHALFStream(uint64_t apSrc, uint64_t apDest, uint64_t auiCount)
{
    DirectX_PackedVector_XMConvertFloatToHalfStream(apDest, static_cast<uint32_t>(static_cast<uint64_t>(12) - 0x4), apSrc, 12, static_cast<uint64_t>(static_cast<uint32_t>(auiCount)));
    DirectX_PackedVector_XMConvertFloatToHalfStream(apDest + 0x2, 8, apSrc + 0x4, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(auiCount)));
    const uint64_t callResult3 = DirectX_PackedVector_XMConvertFloatToHalfStream(apDest + 0x4, 8, apSrc + 0x8, static_cast<uint32_t>(static_cast<uint64_t>(8) + 0x4), static_cast<uint64_t>(static_cast<uint32_t>(auiCount)));
    return callResult3;
}

// @f4 0x141d27a40  bsgraphics/BSGraphicsUtility.cpp:307
namespace ns_BSGraphics_Utility_ConvertFloatToHalfStream {
// src: PC_PDB_2019 0x141d27a40 (function name)
// src: PDB 1.10.155 (parameter names; ConvertFloatToHalf and its parameter)

namespace BSGraphics
{
    namespace Utility
    {
        // One float as a 16-bit float. The sign bit moves down to bit 15. A magnitude above the largest half
        // saturates; one below the smallest normal half is shifted down into a denormal; any other gets the half's
        // exponent bias. The result is rounded to nearest (ties to even) and keeps ten bits of mantissa.
        // This function is defined here, written inline only so the checker accepts a second definition: the
        // original unit defined it beside the function below (its own copy is at 0x141d2d200), and the compiler
        // inlines it there, as in the game.
        inline unsigned short ConvertFloatToHalf(float Value)
        {
            unsigned int bits = *reinterpret_cast<unsigned int*>(&Value);
            unsigned int sign = (bits & 0x80000000) >> 16;
            bits &= 0x7FFFFFFF;

            unsigned int half;
            if (bits > 0x47FFEFFF)
            {
                half = 0x7FFF;
            }
            else
            {
                if (bits < 0x38800000)
                {
                    unsigned int shift = 113 - (bits >> 23);
                    bits = (0x800000 | (bits & 0x7FFFFF)) >> shift;
                }
                else
                {
                    bits += 0xC8000000;
                }
                half = ((bits + 0xFFF + ((bits >> 13) & 1)) >> 13) & 0x7FFF;
            }
            return static_cast<unsigned short>(half | sign);
        }

        // Converts auiCount floats to half precision. The strides are in bytes; with a vertex map, element i of the
        // destination takes the source element the map names, otherwise source element i.
        void ConvertFloatToHalfStream(unsigned short* apDestBuffer, unsigned int auiDestStride, float* apSourceBuffer,
            unsigned int auiSourceStride, unsigned int auiCount, unsigned short* apVertexMap)
        {
            unsigned int sourceStep = auiSourceStride / 4;
            unsigned int destStep = auiDestStride / 2;
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                unsigned int source = apVertexMap ? apVertexMap[i] : i;
                *apDestBuffer = ConvertFloatToHalf(apSourceBuffer[source * sourceStep]);
                apDestBuffer += destStep;
            }
        }
    }
}
}   // namespace ns_BSGraphics_Utility_ConvertFloatToHalfStream

// @f4 0x141d27dc0  bsgraphics/BSGraphicsUtility.cpp:229
namespace ns_BSGraphics_Utility_ConvertFloatToUByteStream {
// src: PC_PDB_2019 0x141d27dc0

namespace BSGraphics {
namespace Utility {

void ConvertFloatToUByteStream(unsigned char* apDestBuffer, unsigned int auiDestStride,
                               float* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    unsigned int i = 0;
    const float fScale = 255.0f / (afMax - afMin);
    const unsigned int uiSrcStride = auiSourceStride >> 2;
    unsigned char* pDest = apDestBuffer;

    for (; i < auiCount; ++i) {
        const unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *pDest = (unsigned char)(__int64)((apSourceBuffer[uiIndex * uiSrcStride] - afMin) * fScale);
        pDest += auiDestStride;
    }
}

}  // namespace Utility
}  // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_ConvertFloatToUByteStream

// @f4 0x141d27f50  bsgraphics/BSGraphicsUtility.cpp:252
namespace ns_BSGraphics_Utility_ConvertUByteToFloatStream {
// src: PC_PDB_2019 0x141d27f50
namespace BSGraphics { namespace Utility {

void ConvertUByteToFloatStream(float* apDestBuffer, unsigned int auiDestStride,
                               unsigned char const* apSourceBuffer, unsigned int auiSourceStride,
                               unsigned int auiCount, float afMin, float afMax,
                               unsigned short* apVertexMap)
{
    float fScale = 255.0f / (afMax - afMin);
    for (unsigned int i = 0; i < auiCount; i++) {
        unsigned int uiIndex = apVertexMap ? apVertexMap[i] : i;
        *apDestBuffer = (float)apSourceBuffer[uiIndex * auiSourceStride] * (1.0f / fScale) + afMin;
        apDestBuffer += auiDestStride;
    }
}

}}
}   // namespace ns_BSGraphics_Utility_ConvertUByteToFloatStream

// @f4 0x141d28110  bsgraphics/BSGraphicsUtility.cpp:1022
// A 16-byte record of four 32-bit values.
struct FourU32 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
};

// BSGraphics_Utility_CopyNiColorAToFloat: copies the four fields of src into dst.
void BSGraphics_Utility_CopyNiColorAToFloat(FourU32* dst, const FourU32* src) {
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->d = src->d;
}

// @f4 0x141d28130  bsgraphics/BSGraphicsUtility.cpp:1030
namespace ns_BSGraphics_Utility_CopyNiColorToFloat {
struct Value
{
    uint32_t elements[3];
};

void BSGraphics_Utility_CopyNiColorToFloat(Value* afConstant, const Value* aNewValue)
{
    *afConstant = *aNewValue;
}
}   // namespace ns_BSGraphics_Utility_CopyNiColorToFloat

// @f4 0x141d28150  bsgraphics/BSGraphicsUtility.cpp:1399
namespace ns_BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape {
template <class T> class NiPointer;
class BSDynamicTriShape;
class BSGeometry;
class BSTriShape;
class NiAVObject;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual const NiControllerManager *IsNiControllerManager() const;
};
class NiCollisionObject : public NiObject {
public:
  NiAVObject *m_pkSceneObject;
  virtual void SetSceneGraphObject(NiAVObject *);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *object) {
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};
class NiObjectNET : public NiObject {
public:
  BSFixedString m_kName;
  void *m_spControllers, *pExtra;
  NiExtraData *GetExtraData(const BSFixedString &) const;
  bool RemoveExtraData(const BSFixedString &);
};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual bool GetAppCulled() const;
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
  NiNode *m_pkParent;
  NiTransform m_kLocal, m_kWorld;
  char m_kWorldBound[16];
  NiTransform m_kPreviousWorld;
  NiPointer<NiCollisionObject> m_spCollisionObject;
  unsigned __int64 m_uFlags, uiUserData;
  float fFadeAmount;
  unsigned m_lodAndType;
  void CopyTransforms(const NiAVObject *);
};
class BSShaderProperty : public NiObjectNET {
public:
  float fAlpha;
  int iLastRenderPassState;
  unsigned __int64 ulFlags;
  unsigned __int64 GetFlag(unsigned n) const { return (ulFlags & (1ull << n)); }
  virtual int Type() const;
  virtual void Update(NiUpdateData &);
  virtual bool SetupGeometry(BSGeometry *);
};
class NiDefaultAVObjectPalette : public NiObject {
public:
  virtual NiAVObject *GetAVObject(const BSFixedString &);
  virtual void SetAVObject(const BSFixedString &, NiAVObject *);
};
namespace BSSkin {
class Instance;
}
namespace BSGraphics {
typedef unsigned __int64 VertexDesc;
class TriShape {
public:
  VertexDesc uiVertexDesc;
};
class DynamicTriShape;
class Renderer {
public:
  DynamicTriShape *ConvertTriShapeToDynamicTriShape(TriShape *, unsigned);
};
} // namespace BSGraphics
class BSGeometry : public NiAVObject {
public:
  char kModelBound[16];
  NiAlphaProperty *spAlphaProperty;
  NiPointer<BSShaderProperty> spShaderProperty;
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  BSGraphics::VertexDesc uiVertexDesc;
  unsigned char ucType;
  char registration[7];
  virtual void UpdatePropertyControllers(NiUpdateData &);
  virtual BSGeometrySegmentData *GetSegmentData() const;
  virtual void SetSegmentData(BSGeometrySegmentData *);
  BSGraphics::VertexDesc GetVertexDesc() const;
  void SetSkinInstance(BSSkin::Instance *);
  __forceinline void SetShaderProperty(BSShaderProperty *property) {
    if (property)
      property->SetupGeometry(this);
    spShaderProperty = property;
  }
  __forceinline void SetCollisionObject(NiCollisionObject *object) {
    m_spCollisionObject = object;
    if (m_spCollisionObject.m_pObject &&
        m_spCollisionObject.m_pObject->m_pkSceneObject != this)
      m_spCollisionObject.m_pObject->SetSceneGraphObject(this);
  }
};
class __declspec(align(16)) BSTriShape : public BSGeometry {
public:
  unsigned TriangleCount;
  unsigned short VertexCount;
  unsigned GetVertexCount() const { return VertexCount; }
  unsigned GetTriangleCount() const { return TriangleCount; }
};
class BSDynamicTriShape : public BSTriShape {
public:
  char dynamicGeometry[64];
  BSDynamicTriShape(BSGraphics::VertexDesc, unsigned, unsigned, unsigned);
  static void *operator new(size_t size) {
    return MemoryManager::Instance().Allocate(size, 16, true);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, true);
  }
  void UnlockDynamicData();
};
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern const BSFixedString BSDynPosData_TagS;
// The returned vertex buffer is the destination of the checked copy.
extern void *BSDynamicTriShape_LockDynamicData(BSDynamicTriShape *);
// The second argument is the renderer's new shape. The callee also copies its
// descriptor.
extern void BSGeometry_SetRendererData(BSGeometry *, BSGraphics::DynamicTriShape *);
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &&);
struct CopyExtraData {
  BSDynamicTriShape *&geometry;
};
extern int NiObjectNET_ForEachExtraData_lambda_4d91f0af(const NiObjectNET *, const CopyExtraData &);

namespace BSGraphics {
namespace Utility {
__forceinline VertexDesc MakeDynamicVertexDesc(VertexDesc desc,
                                               bool preserveAttribute8) {
  desc &= ~(1ull << 44);
  desc |= 1ull << 54;
  if (!preserveAttribute8)
    desc |= 1ull << 62;
  unsigned stride = unsigned(desc << 2) & 60;
  desc = (desc & ~15ull) | (VertexDesc(stride - 8) >> 2);
  desc = (desc & ~0xf0ull) | (12ull << 2);
  for (unsigned attribute = 1; attribute < 10; ++attribute) {
    unsigned shift = attribute * 4 + 2;
    unsigned offset = unsigned(desc >> shift) & 60;
    if (offset >= 8)
      desc = (desc & ~(60ull << shift)) | (VertexDesc(offset - 8) << shift);
  }
  if (!preserveAttribute8)
    desc = (desc & ~(15ull << 36)) | (2ull << 36);
  return desc;
}
// src: PC_PDB_2019 0x141d28150
BSDynamicTriShape *
ConvertBSTriShapeToBSDynamicTriShape(BSTriShape *apTriShape,
                                     NiDefaultAVObjectPalette *apObjectPal) {
  BSDynamicTriShape *pgeom = 0;
  if (apTriShape->spShaderProperty.m_pObject) {
    NiBinaryExtraData *vertices = static_cast<NiBinaryExtraData *>(
        apTriShape->GetExtraData(BSDynPosData_TagS));
    if (vertices) {
      BSShaderProperty *shader = apTriShape->spShaderProperty.m_pObject;
      bool preserveAttribute8 = shader && shader->GetFlag(17) > 0;
      unsigned size = apTriShape->GetVertexCount() * 12;
      pgeom = new BSDynamicTriShape(apTriShape->GetVertexDesc(),
                                    apTriShape->GetVertexCount(),
                                    apTriShape->GetTriangleCount(), size);
      void *data = BSDynamicTriShape_LockDynamicData(pgeom);
      memcpy_s(data, size, vertices->m_pcBinaryData, size);
      apTriShape->RemoveExtraData(BSDynPosData_TagS);
      pgeom->UnlockDynamicData();
      TriShape *renderer = apTriShape->pRendererData;
      VertexDesc vertexDesc = renderer->uiVertexDesc;
      if (!((static_cast<unsigned char>(vertexDesc >> 2)) & 60))
        renderer->uiVertexDesc =
            MakeDynamicVertexDesc(vertexDesc, preserveAttribute8);
      BSGeometry_SetRendererData(pgeom, BSGraphics_gRenderer.ConvertTriShapeToDynamicTriShape(
                               renderer, apTriShape->GetVertexCount()));
      pgeom->AttachProperty(apTriShape->spAlphaProperty);
      pgeom->SetShaderProperty(apTriShape->spShaderProperty.m_pObject);
      pgeom->SetSegmentData(apTriShape->GetSegmentData());
      pgeom->CopyTransforms(apTriShape);
      NiObjectNET_SetName(pgeom, static_cast<BSFixedString &&>(apTriShape->m_kName));
      pgeom->SetCollisionObject(apTriShape->m_spCollisionObject.m_pObject);
      pgeom->m_uFlags = apTriShape->m_uFlags;
      pgeom->SetSkinInstance(apTriShape->spSkinInstance);
      CopyExtraData copy = {pgeom};
      NiObjectNET_ForEachExtraData_lambda_4d91f0af(apTriShape, copy);
    }
  }
  if (apObjectPal) {
    apObjectPal->GetAVObject(apTriShape->m_kName);
    apObjectPal->SetAVObject(apTriShape->m_kName, pgeom);
  }
  return pgeom;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_ConvertBSTriShapeToBSDynamicTriShape

// @f4 0x141d28660  bsgraphics/BSGraphicsUtility.cpp:1598
namespace ns_BSGraphics_Utility_ConvertBSDynamicTriShapeToBSTriShape_NiNode {
class NiNode;
struct NiRTTI;
class NiSwitchNode;
class BSGeometry;
class BSTriShape;
class NiStream;
class NiTimeController;
class NiUpdateData;


class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiSwitchNode* AsSwitchNode();
    virtual BSFadeNode* AsFadeNode();
    virtual BSMultiBoundNode* AsMultiBoundNode();
    virtual BSGeometry* AsGeometry();
    virtual NiObject* AsGeometryVariant();
    virtual BSTriShape* AsTriShape();
    virtual BSDynamicTriShape* AsDynamicTriShape();
    virtual BSMeshLODTriShape* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual BSSubIndexTriShape* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};


class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);

private:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};


class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData& data);
    virtual void ApplyTransform(const void* rotation, const void* translation, bool onLeft);
    virtual void VisitObjects(void* visitor);
    virtual void SetMaterialNeedsUpdate(bool value);
    virtual void SetDefaultMaterialNeedsUpdate(bool value);
    virtual void SetAppCulled(bool culled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void SetSelectiveUpdateFlags(bool& selectiveUpdate, bool transform, bool& rigid);
    virtual void UpdateDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* data);
    virtual void UpdateTransformAndBounds(NiUpdateData& data);
    virtual void UpdateTransforms(NiUpdateData& data);
    virtual void UpdateLocalBound();
    virtual void UpdateWorldTransform();
    virtual void OnVisible(NiCullingProcess& culling);

private:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t m_userData;
    float m_fFadeAmount;
    uint8_t m_eMultType;
    uint8_t m_cMeshLODFadingLevel;
    uint8_t m_ucCurrentMeshLODLevel;
    uint8_t m_ucPreviousMeshLODLevel;
};

template <class T, class Allocator> class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int index) const { return m_pBase[index]; }

private:
    T* m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};

class NiNode : public NiAVObject {
public:
    virtual void AttachChild(NiAVObject* child, bool firstAvailable);
    virtual void InsertChildAt(unsigned int index, NiAVObject* child);
    virtual void DetachChild(NiAVObject* child);
    virtual void DetachChild(NiAVObject* child, NiPointer<NiAVObject>& detachedChild);
    virtual void DetachChildAt(unsigned int index);
    virtual void DetachChildAt(unsigned int index, NiPointer<NiAVObject>& detachedChild);
    virtual void SetAt(unsigned int index, NiAVObject* child);
    virtual void SetAt(unsigned int index, NiAVObject* child, NiPointer<NiAVObject>& replacedChild);

    unsigned int GetArrayCount() const { return m_kChildren.GetSize(); }
    NiAVObject* GetAt(unsigned int index) const { return m_kChildren.GetAt(index); }

private:
    NiTObjectArray<NiPointer<NiAVObject>> m_kChildren;
};

class BSGeometry : public NiAVObject {};
class BSTriShape : public BSGeometry {};
extern const BSFixedString BSEyeCenterExtraData_Key;

namespace BSGraphics {
namespace Utility {
BSTriShape* ConvertBSDynamicTriShapeToBSTriShape(BSDynamicTriShape* shape);

// src: PC_PDB_2019 0x141d28660
void ConvertBSDynamicTriShapeToBSTriShape(NiNode* node)
{
    for (unsigned int index = 0; index < node->GetArrayCount(); ++index) {
        NiAVObject* child = node->GetAt(index);
        NiNode* childNode = child->AsNode();
        BSDynamicTriShape* dynamicShape = child->AsDynamicTriShape();
        if (childNode) {
            ConvertBSDynamicTriShapeToBSTriShape(childNode);
        } else if (dynamicShape) {
            NiPointer<NiExtraData> extraData = dynamicShape->GetExtraData(BSEyeCenterExtraData_Key);
            BSTriShape* shape = ConvertBSDynamicTriShapeToBSTriShape(dynamicShape);
            if (extraData)
                shape->AddExtraData(extraData);
            node->SetAt(index, shape);
        }
    }
}
}
}
}   // namespace ns_BSGraphics_Utility_ConvertBSDynamicTriShapeToBSTriShape_NiNode

// @f4 0x141d28760  bsgraphics/BSGraphicsUtility.cpp:899
uint32_t BSGraphics_Utility_ConvertLineConnectivityListToIndexList(uint32_t count, const uint8_t* flags, uint16_t* out)
{
    uint32_t outIndex = 0;
    uint32_t i = 0;

    if (count != 0)
    {
        do
        {
            if (*flags != 0)
            {
                out[outIndex] = (uint16_t)i;
                out[outIndex + 1] = (uint16_t)(i + 1);
                outIndex += 2;
            }
            ++i;
            ++flags;
        } while (i < count);
    }

    return outIndex;
}

// @f4 0x141d29fa0  bsgraphics/BSGraphicsUtility.cpp:2134
namespace ns_BSGraphics_Utility_SetClearColor {
// Logs the point.  src: reasoned name
extern "C" void BSGraphics_Renderer_SetClearColor(void* aLog, float aX, float aY, float aZ, float aW);

// The log channel.  src: reasoned name
extern "C" char BSGraphics_gRenderer[];

// The four-float point.  src: reasoned name
struct NiColorA
{
    float r;  // 0x00
    float g;  // 0x04
    float b;  // 0x08
    float a;  // 0x0c
};

// Logs the point.
// src: reasoned name
void BSGraphics_Utility_SetClearColor(const NiColorA& arColor)
{
    BSGraphics_Renderer_SetClearColor(BSGraphics_gRenderer, arColor.r, arColor.g, arColor.b, arColor.a);
}
}   // namespace ns_BSGraphics_Utility_SetClearColor

// @f4 0x141d2a020  bsgraphics/BSGraphicsUtility.cpp:2154
namespace ns_BSGraphics_Utility_GetSSFMetadataFilename {
// src: PC_PDB_2019 0x141d2a020
extern const char* pstartPrefix; // pstartPrefix ("meshes\\")


namespace FilePathUtilities
{
    bool SplitExt(const char* apPath, BSStaticStringT<260>& arBase, BSStaticStringT<260>& arExt);
}

const char* BSstristr(const char* apString, const char* apSubString);
int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...); // BSsprintf

namespace BSGraphics { namespace Utility {

void GetSSFMetadataFilename(const char* apNIFName, char* apSSFBuffer, unsigned __int64 auiBufferSize)
{
    BSStaticStringT<260> crootName;
    BSStaticStringT<260> cext;
    FilePathUtilities::SplitExt(apNIFName, crootName, cext);
    const char* pName = crootName.c_str();
    const char* pPrefix = "";
    const char* pFound = BSstristr(pName, pstartPrefix);
    pName = pFound ? pFound : pName;
    pPrefix = !pFound ? "meshes\\" : pPrefix;
    FormatTextBuffer(apSSFBuffer, auiBufferSize, "%s%s.ssf", pPrefix, pName);
}

} }
}   // namespace ns_BSGraphics_Utility_GetSSFMetadataFilename

// @f4 0x141d2a0f0  bsgraphics/BSGraphicsUtility.cpp:2220
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSGraphics_Utility_LoadSSFMetadata_NiAVObject {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
namespace std {
struct _Container_base0 {
  __declspec(dllimport) void _Orphan_all();
};
} // namespace std

struct MemberName {
  union {
    char buffer[16];
    char *ptr;
  } storage;
  size_t size, capacity;

  const char *c_str() const {
    return capacity >= sizeof(storage.buffer) ? storage.ptr : storage.buffer;
  }
  __forceinline ~MemberName() {
    if (capacity >= sizeof(storage.buffer)) {
      char *allocation = storage.ptr;
      MemoryManager::Instance().Deallocate(allocation, false);
    }
    capacity = sizeof(storage.buffer) - 1;
    size = 0;
    storage.buffer[0] = 0;
  }
};

class MemberNames : public std::_Container_base0 {
public:
  MemberName *first, *last, *limit;

  struct Iterator {
    const MemberName *current;
    explicit Iterator(const MemberName *p) : current(p) {}
    const MemberName &operator*() const { return *current; }
    Iterator &operator++() {
      ++current;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const {
      return current != rhs.current;
    }
  };
  Iterator begin() const { return Iterator(first); }
  Iterator end() const { return Iterator(last); }
  __forceinline ~MemberNames() {
    if (first) {
      _Orphan_all();
      MemberName *endName = last;
      for (MemberName *name = first; name != endName; ++name)
        name->~MemberName();
      MemberName *allocation = first;
      MemoryManager::Instance().Deallocate(allocation, false);
      first = last = limit = 0;
    }
  }
};

namespace Json {
enum ValueType {
  nullValue,
  intValue,
  uintValue,
  realValue,
  stringValue,
  booleanValue,
  arrayValue,
  objectValue
};
class Value {
public:
  Value(ValueType type = nullValue);
  ~Value();
  // The returned vector owns three pointers and destroys each 32-byte string
  // before releasing its storage.
  MemberNames getMemberNames() const;
  Value &operator[](const char *key);

private:
  union {
    __int64 integer;
    double real;
    void *object;
  } value_;
  ValueType type_ : 8;
  unsigned allocated_ : 1;
  struct CommentInfo;
  CommentInfo *comments_;
  size_t start_, limit_;
};
} // namespace Json

class BSGeometrySegmentFlagData {
public:
  void ReadFromJson(const Json::Value &data);
};
struct BSGeometrySegmentSharedData {
  unsigned refCount;
  BSFixedString SSFFileName;
  unsigned uiNumSegments, uiTotalNumSegments;
  unsigned *pSegmentStarts;
  struct PerSegmentSharedData *pPerSegmentSharedData;
  BSGeometrySegmentFlagData SegmentsEnabledData;
};
class BSGeometrySegmentData;

class BSGeometry;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
public:
  virtual NiRTTI const *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual NiNode const *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &);
  virtual void LoadBinary(NiStream &);
  virtual void LinkObject(NiStream &);
  virtual bool RegisterStreamables(NiStream &stream);
  virtual void SaveBinary(NiStream &);
  virtual bool IsEqual(NiObject *pObject);
  virtual void ProcessClone(NiCloningProcess &kCloning);
  virtual unsigned int GetBlockAllocationSize() const;
  virtual void PostLinkObject(NiStream &);
  virtual NiRTTI const *GetStreamableRTTI() const;
  virtual void SetGroup(NiObjectGroup *);
  virtual NiObjectGroup *GetGroup() const;
  virtual NiControllerManager *IsNiControllerManager();
  virtual const NiControllerManager *IsNiControllerManager() const;
};
class BSGeometrySegmentData : public NiObject {
public:
  BSGeometrySegmentSharedData *spSharedData;
};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {
public:
  virtual void UpdateControllers(NiUpdateData &arData);
  virtual void PerformOp(PerformOpFunc &arOperation);
  virtual void AttachProperty(NiAlphaProperty *);
  virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
  virtual bool GetAppCulled() const;
  virtual void SetAppCulled(bool bAppCulled);
  virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
  virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                       bool bSelectiveUpdateTransforms,
                                       bool &bRigid);
  virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
  virtual void UpdateSelectedDownwardPass(NiUpdateData &arData,
                                          unsigned int uFlags);
  virtual void UpdateRigidDownwardPass(NiUpdateData &arData,
                                       unsigned int uFlags);
  virtual void UpdateWorldBound();
  virtual void UpdateWorldData(NiUpdateData *apData);
  virtual void UpdateTransformAndBounds(NiUpdateData &arData);
  virtual void UpdateTransforms(NiUpdateData &arData);
  virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
  virtual void PostAttachUpdate();
  virtual void OnVisible(NiCullingProcess &);
};
class BSGeometry : public NiAVObject {
public:
  virtual void UpdatePropertyControllers(NiUpdateData &);
  virtual BSGeometrySegmentData *GetSegmentData() const;
};
namespace BSGraphics {
namespace Utility {
bool LoadSSFMetadata(const char *apSSFName, Json::Value &arOutJSONRoot);

// src: PC_PDB_2019 0x141d2a0f0
bool LoadSSFMetadata(NiAVObject *apRoot, const char *apSSFName) {
  if (apRoot) {
    Json::Value root;
    bool loaded = LoadSSFMetadata(apSSFName, root);
    if (!loaded)
      return false;
    {
      MemberNames names = root.getMemberNames();
      for (const auto &name : names) {
        const char *key = name.c_str();
        const Json::Value &data = root[key];
        BSFixedString geometryName(key);
        NiAVObject *object = apRoot->GetObjectByName(geometryName);
        if (!object)
          continue;
        BSGeometry *geometry = object->IsGeometry();
        if (!geometry)
          continue;
        BSGeometrySegmentData *segments = geometry->GetSegmentData();
        if (segments && segments->spSharedData)
          segments->spSharedData->SegmentsEnabledData.ReadFromJson(data);
      }
    }
    return loaded;
  }
  return false;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_LoadSSFMetadata_NiAVObject
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x141d2a2f0  bsgraphics/BSGraphicsUtility.cpp:2176
namespace ns_BSGraphics_Utility_LoadSSFMetadata_Json {
namespace BSResource {
class Location;
}


class BSResourceNiBinaryStream : public NiBinaryStream {
public:
    BSResourceNiBinaryStream(const char* apName, bool abWrite, BSResource::Location* apLocation, bool abUnk);
    virtual ~BSResourceNiBinaryStream();
    unsigned int GetSize() const;

    char pad10[0x30 - 0x10];
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t auiSize, size_t auiAlignment);
        ~AutoScrapBuffer();
        void* GetPtr() const { return pData; }

    private:
        void* pData;
    };
};

namespace Json {
class Value;

class Reader {
public:
    Reader();
    ~Reader();
    bool parse(const char* beginDoc, const char* endDoc, Value& root, bool collectComments);

    char data[0xc0];
};
}

namespace BSGraphics {
namespace Utility {

bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot);

// src: PC_PDB_2019 0x141d2a2f0
bool LoadSSFMetadata(const char* apSSFName, Json::Value& arOutJSONRoot)
{
    bool bresult = false;
    if (apSSFName && *apSSFName) {
        BSResourceNiBinaryStream stream(apSSFName, false, 0, false);
        unsigned int uiSize = stream.GetSize();
        if (uiSize) {
            MemoryManager::AutoScrapBuffer buffer(uiSize + 1, 8);
            char* pbuffer = static_cast<char*>(buffer.GetPtr());
            stream.Read(pbuffer, stream.GetSize());
            pbuffer[uiSize] = 0;
            for (unsigned int i = 0; i < uiSize; ++i) {
                if (pbuffer[i] == '\\' && pbuffer[i + 1] != '\\')
                    pbuffer[i] = '/';
            }
            Json::Reader reader;
            const char* pend = strrchr(pbuffer, '}');
            if (pend && reader.parse(pbuffer, pend + 1, arOutJSONRoot, false))
                bresult = true;
        }
    }
    return bresult;
}

}
}
}   // namespace ns_BSGraphics_Utility_LoadSSFMetadata_Json

// @f4 0x141d2a7f0  bsgraphics/BSGraphicsUtility.cpp:2391
namespace ns_BSGraphics_Utility_ApplySkinningToGeometry_NiPoint3 {
class MemoryManager {
public:
  static void UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

inline void XMStoreFloat3(NiPoint3 *pDestination, const __m128 &V) {
  __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
  __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
  _mm_store_ss(&pDestination->x, V);
  _mm_store_ss(&pDestination->y, T1);
  _mm_store_ss(&pDestination->z, T2);
}

class BSTriShape {
public:
  char pad000[0x164];
  unsigned short usVertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess;
namespace Utility {
void ApplySkinningToGeometry(BSTriShape *apTriShape, __m128 *apVerticesOut, __m128 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
void ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut, NiPoint3 *apNormalsOut,
                             TriShapeDataAccess *apTriShapeDataAccess);
}
}
// src: PC_PDB_2019 0x141d2a7f0
void BSGraphics::Utility::ApplySkinningToGeometry(BSTriShape *apTriShape, NiPoint3 *apVerticesOut,
                                                  NiPoint3 *apNormalsOut,
                                                  TriShapeDataAccess *apTriShapeDataAccess) {
  unsigned int uiVertexCount = apTriShape->usVertexCount;
  __m128 *pVertices = static_cast<__m128 *>(
      GetMemoryManager().GetThreadScrapHeap()->Allocate(uiVertexCount * sizeof(__m128), 16));
  __m128 *pNormals = 0;
  if (apNormalsOut)
    pNormals = static_cast<__m128 *>(
        GetMemoryManager().GetThreadScrapHeap()->Allocate(uiVertexCount * sizeof(__m128), 16));
  ApplySkinningToGeometry(apTriShape, pVertices, pNormals, apTriShapeDataAccess);
  for (unsigned int i = 0; i < uiVertexCount; ++i) {
    XMStoreFloat3(&apVerticesOut[i], pVertices[i]);
    if (apNormalsOut)
      XMStoreFloat3(&apNormalsOut[i], pNormals[i]);
  }
  GetMemoryManager().GetThreadScrapHeap()->Deallocate(pVertices);
  GetMemoryManager().GetThreadScrapHeap()->Deallocate(pNormals);
}
}   // namespace ns_BSGraphics_Utility_ApplySkinningToGeometry_NiPoint3

// @f4 0x141d2b380  bsgraphics/BSGraphicsUtility.cpp:2700
namespace ns_BSGraphics_Utility_AttachCustomizationRemapExtraData {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static __forceinline MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignmentRequired);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


class NiExtraData : public NiObject
{
public:
    NiExtraData();

private:
    BSFixedString m_name;
};

class NiBinaryExtraData : public NiExtraData
{
public:
    __forceinline NiBinaryExtraData(unsigned int size, unsigned char* bytes)
    {
        m_size = size;
        m_data = bytes;
    }
    virtual ~NiBinaryExtraData();

    static __forceinline void* operator new(size_t size)
    {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
    static void operator delete(void* storage);

    unsigned char* m_data;
    unsigned int m_size;
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
    bool AddExtraData(NiExtraData* extraData);
};

class BSTriShape : public NiObjectNET
{
public:
    unsigned char m_geometryState[0x154];
    unsigned short m_numVertices;
};

extern const BSFixedString CustomizationRemapExtraDataKey;

// Assigns the extra data's BSFixedString name.
extern "C" void NiExtraData_SetName(NiExtraData* extraData, const BSFixedString& name);

namespace BSGraphics
{
namespace Utility
{
    bool CreateCustomizationRemapData(BSTriShape* source, BSTriShape* target, unsigned char* remapData);
    void AttachCustomizationRemapExtraData(BSTriShape* source, BSTriShape* target);
}
}

// src: PC_PDB_2019 0x141d2b380
void BSGraphics::Utility::AttachCustomizationRemapExtraData(BSTriShape* apSimpleTriShape, BSTriShape* apFaceBonesTriShape)
{
    const NiBinaryExtraData* existing = static_cast<const NiBinaryExtraData*>(apFaceBonesTriShape->GetExtraData(CustomizationRemapExtraDataKey));
    if (existing && existing->m_data)
        return;

    const unsigned int size = apFaceBonesTriShape->m_numVertices * 3 * sizeof(float);
    if (!size)
        return;

    unsigned char* remapData = static_cast<unsigned char*>(MemoryManager::GetSingleton().Allocate(size, 0, false));
    NiBinaryExtraData* extraData = new NiBinaryExtraData(size, remapData);
    NiExtraData_SetName(extraData, CustomizationRemapExtraDataKey);
    CreateCustomizationRemapData(apSimpleTriShape, apFaceBonesTriShape, remapData);
    apFaceBonesTriShape->AddExtraData(extraData);
}
}   // namespace ns_BSGraphics_Utility_AttachCustomizationRemapExtraData

// @f4 0x141d2b4b0  bsgraphics/BSGraphicsUtility.cpp:2726
namespace ns_BSGraphics_Utility_GetCustomizationRemapExtraData {
uint64_t NiObjectNET_GetExtraData(uint64_t, uint64_t);

extern unsigned char CustomizationRemapExtraDataKey[];

uint64_t BSGraphics_Utility_GetCustomizationRemapExtraData(uint64_t apSrcTriShape)
{
    const uint64_t callResult1 = NiObjectNET_GetExtraData(apSrcTriShape, reinterpret_cast<uintptr_t>(CustomizationRemapExtraDataKey));
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x18);
        return value2;
    }
    return callResult1;
}
}   // namespace ns_BSGraphics_Utility_GetCustomizationRemapExtraData

// @f4 0x141d2b4e0  bsgraphics/BSGraphicsUtility.cpp:2745
namespace ns_BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData {
struct NiExtraData
{
    void* unk00; // +0x00
    void* unk08; // +0x08
    void* m_kName_pData; // +0x10
    void* unk18; // +0x18
    unsigned int unk20; // +0x20
};

extern uint8_t CustomizationRemapNewBonesExtraDataKey;
extern "C" void* NiObjectNET_GetExtraData(void* apTriShape, void* apName);

unsigned char* BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData(BSTriShape* apSrcTriShape, unsigned int& auiNewBones)
{
    unsigned char* result = 0;
    NiExtraData* pData = static_cast<NiExtraData*>(NiObjectNET_GetExtraData(apSrcTriShape, &CustomizationRemapNewBonesExtraDataKey));
    if (pData)
    {
        unsigned long long count = (&pData->unk20)[0];
        unsigned char* pointer = static_cast<unsigned char*>((&pData->unk18)[0]);
        const unsigned long long& value = count;
        unsigned long long quotient = value / 0xd0;
        unsigned long long remainder = value % 0xd0;
        if (remainder != 0)
        {
            (&auiNewBones)[0] = 0;
        }
        else
        {
            (&auiNewBones)[0] = static_cast<unsigned int>(quotient);
            result = pointer;
        }
    }
    return result;
}
}   // namespace ns_BSGraphics_Utility_GetCustomizationRemapNewBonesExtraData

// @f4 0x141d2b550  bsgraphics/BSGraphicsUtility.cpp:3068
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSGraphics_Utility_ApplyExtraDataRemapBones {
// src: PC_PDB_2019 0x141d2b550 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and local names, layouts; parameter names of the called members)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiExtraDataContainer;
class NiProperty;
class NiTimeController;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObjectGroup;
class NiParticles;
class NiParticleSystem;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkNPCollisionObject;
class bhkRigidBody;
class BSLines;
class BSFadeNode;
class BSGeometry;
class BSTriShape;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSDynamicTriShape;
class BSGeometrySegmentData;
class BSCombinedTriShape;
class BSMergeInstancedTriShape;
class BSMultiIndexTriShape;
namespace BSGraphics { class IndexBuffer; }
namespace BSSkin { class Instance; class BoneData; }

// src: PDB 1.10.155 (the pool entry declaration)
namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (member)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the allocator base's members, its constructor, destructor, Deallocate and buffer accessors)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase();
    void Deallocate();
    void* QBuffer() { return pBuffer; }
    const void* QBuffer() const { return pBuffer; }
    unsigned int QAllocSize() const { return iAllocSize; }

    void* pBuffer;            // 0
    unsigned int iAllocSize;  // 8
    unsigned char unknown00C[4];

protected:
    ~BSTAlignedHeapArrayAllocatorBase();
};

// src: PDB 1.10.155 (the aligned allocator template)
template <unsigned int U0>
struct BSTAlignedHeapArrayAllocator
{
    class Allocator;
};

// src: PDB 1.10.155 (the sixteen-byte aligned allocator)
template <>
struct BSTAlignedHeapArrayAllocator<16>
{
    class Allocator;
};

// src: PDB 1.10.155 (bases; the constructor that reserves and constructs, the item access, the appending and the
// destructor, with parameter names of the called members from their game copies; the reserve parameter names are ours)
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) { InitialSetup(aiReserveSize, aiInitialSize); }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int Add(T aItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(aItem);
        return uiIndex;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PDB 1.10.155 (members)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        Set(arRhs.x, arRhs.y, arRhs.z, arRhs.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
    float x, y, z, w;
};

// src: PDB 1.10.155 (members)
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];   // 0x00
};

// src: PDB 1.10.155 (members)
struct NiTransform
{
    NiMatrix3 m_Rotate;     // 0x00
    NiPoint3 m_Translate;   // 0x30
    float m_fScale;         // 0x3c
};

// src: PDB 1.10.155 (members of the bound)
class NiBound
{
public:
    const NiBound& operator=(const NiBound& aRhs)
    {
        SetCenterAndRadius(aRhs.m_kCenter, aRhs.m_fRadius);
        return *this;
    }
    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;  // 0
    float m_fRadius;      // C
};

class BSDynamicTriShape;
class BSGeometrySegmentData;
// src: PDB 1.10.155 (base, the destructor, the constructors, the copy assignment, virtual slots 2 to 39 (overload groups in descending slot order), static members, the size, 0x10)
class NiObject : public NiRefObject
{
protected:
    NiObject(const NiObject&);
    NiObject();
public:
    NiObject& operator=(const NiObject&);

    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void LoadBinary(NiStream&);
    virtual void LinkObject(NiStream&);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject* pObject);
    virtual void ProcessClone(NiCloningProcess& kCloning);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();

    static const NiRTTI ms_RTTI;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, static members, the size, 0x28, gaps named by their offset)
class NiObjectNET : public NiObject
{
public:
    enum CopyType;

protected:
    NiObjectNET();

public:
    virtual ~NiObjectNET();

    NiExtraData* GetExtraData(const BSFixedString& kKey) const;

    static const NiRTTI ms_RTTI;
    static NiObjectNET::CopyType ms_eCopyType;
    static char ms_cAppendCharacter;

    BSFixedString m_kName;                              // 010
    NiPointer<NiTimeController> m_spControllers;    // 018
    NiExtraDataContainer* pExtra;                 // 020
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 40 to 57 (overload groups in descending slot order), parameter names, static members, the size, 0x120, gaps named by their offset)
class NiAVObject : public NiObjectNET
{
protected:
    NiAVObject();

public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData& arData);
    virtual void PerformOp(PerformOpFunc& arOperation);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject* GetObjectByName(const BSFixedString& kName);
    virtual void SetSelectiveUpdateFlags(bool& bSelectiveUpdate, bool bSelectiveUpdateTransforms, bool& bRigid);
    virtual void UpdateDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData& arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData* apData);
    virtual void UpdateTransformAndBounds(NiUpdateData& arData);
    virtual void UpdateTransforms(NiUpdateData& arData);
    virtual void PreAttachUpdate(NiNode* pEventualParent, NiUpdateData& arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    static const NiRTTI ms_RTTI;
    static const unsigned __int64 APP_CULLED_MASK;
    static const unsigned __int64 SELECTIVE_UPDATE_MASK;
    static const unsigned __int64 SELECTIVE_XFORMS_MASK;
    static const unsigned __int64 SELECTIVE_CONTROLLER_MASK;
    static const unsigned __int64 SELECTIVE_RIGID_MASK;
    static const unsigned __int64 DISPLAY_OBJECT_MASK;
    static const unsigned __int64 DISABLE_SORTING;
    static const unsigned __int64 SELECTIVE_XFORMS_OVERRIDE_MASK;
    static const unsigned __int64 SAVE_EXTERNAL_GEOMDATA;
    static const unsigned __int64 NO_DECALS;
    static const unsigned __int64 ALWAYS_DRAW;
    static const unsigned __int64 MESH_LOD;
    static const unsigned __int64 FIXED_BOUND;
    static const unsigned __int64 TOP_FADENODE;
    static const unsigned __int64 IGNORE_FADE;
    static const unsigned __int64 NO_ANIMSYNC_X;
    static const unsigned __int64 NO_ANIMSYNC_Y;
    static const unsigned __int64 NO_ANIMSYNC_Z;
    static const unsigned __int64 NO_ANIMSYNC_S;
    static const unsigned __int64 SAVE_FLAG_MASK;
    static const unsigned __int64 NO_DISMEMBER;
    static const unsigned __int64 NO_DISMEMBER_VALIDITY;
    static const unsigned __int64 MATERIALS_APPLIED;
    static const unsigned __int64 OLD_MESH_LOD;
    static const unsigned __int64 HIGH_DETAIL;
    static const unsigned __int64 FORCE_UPDATE;
    static const unsigned __int64 PREPROCESSED_NODE;
    static const unsigned __int64 OBJECT_PREPARED_MASK;
    static const unsigned __int64 MANDATORY_UPDATE;
    static const unsigned __int64 SCENEGRAPH_CHANGE;
    static const unsigned __int64 WORLD_BOUND_CHANGE;
    static const unsigned __int64 MESHLOD_LEVEL_CHANGE;
    static const unsigned __int64 MESHLOD_USE_BOUND_SCALE;
    static const unsigned __int64 NEEDS_LIGHTING_UPDATE;
    static const unsigned __int64 NEEDS_CUSTOM_RENDER;
    static const unsigned __int64 INSTANCED;
    static const unsigned __int64 LOD_FADING_OUT;
    static const unsigned __int64 FADED_IN;
    static const unsigned __int64 FORCE_FADEOUT;
    static const unsigned __int64 NOT_VISIBLE;
    static const unsigned __int64 NOT_SHADOW_CASTER;
    static const unsigned __int64 NEEDS_RENDERER_DATA;
    static const unsigned __int64 ACCUMULATED;
    static const unsigned __int64 ALREADY_TRAVERSED;
    static const unsigned __int64 PICK_OFF;
    static const unsigned __int64 TRANS_IS_IDENTITY;
    static const unsigned __int64 HAS_PROPERTY_CONTROLLER;
    static const unsigned __int64 LOCKED_CHILDREN;
    static const unsigned __int64 NO_OCCLUSION;
    static const unsigned __int64 HAS_MOVING_SOUND;
    static const unsigned __int64 FIRST_PERSON_HIRES;
    static const unsigned __int64 DEFERRED_ATTACHES;
    static const unsigned __int64 FORCE_NO_LIGHTING_UPDATE;
    static NiBound NullBoundS;

    NiNode* m_pkParent;                                // 028
    unsigned char unknown030[0xf0];
};

// src: PDB 1.10.155 (base, the destructor, the constructors, virtual slots 58 to 65 (overload groups in descending slot order), parameter names, static members, the size, 0x160, gaps named by their offset)
class BSGeometry : public NiAVObject
{
protected:
    BSGeometry(void* apRendererData, unsigned __int64 auiVertexDesc);
public:
    BSGeometry();

    virtual ~BSGeometry();
    virtual void UpdatePropertyControllers(NiUpdateData& UpdateData);
    virtual BSGeometrySegmentData* GetSegmentData() const;
    virtual void SetSegmentData(BSGeometrySegmentData*);
    virtual BSGraphics::IndexBuffer* GetCustomIndexBuffer() const;
    virtual BSCombinedTriShape* IsBSCombinedTriShape();
    virtual BSMergeInstancedTriShape* IsBSMergeInstancedTriShape();
    virtual BSMultiIndexTriShape* IsMultiIndexTriShape();
    virtual unsigned int GetRenderableTris(unsigned int auiLODMode);

    static const NiRTTI ms_RTTI;

    NiBound kModelBound;                                   // 120
    NiPointer<NiProperty> spProperties[2];             // 130
    NiPointer<BSSkin::Instance> spSkinInstance;        // 140
    void* pRendererData;                               // 148
    unsigned __int64 uiVertexDesc;                     // 150
    unsigned char ucType;                              // 158
    bool Registered;
};

// src: PDB 1.10.155 (base, the destructor, the constructors, parameter names, the members used, at their offsets, static members, the size, 0x170, gaps named by their offset)
class BSTriShape : public BSGeometry
{
public:
    BSTriShape();
    BSTriShape(void* apRendererData, unsigned __int64 auiVertexDesc, unsigned int auiVertexCount, unsigned int auiTriangleCount);

    virtual ~BSTriShape();

    static const NiRTTI ms_RTTI;

    unsigned int TriangleCount;
    unsigned short VertexCount;
    unsigned char unknown166[0xa];
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slots 58 to 66 (overload groups in descending slot order), parameter names, static members, the size, 0x140, gaps named by their offset)
class NiNode : public NiAVObject
{
public:
    NiNode(unsigned int uiNumChildren);

    virtual ~NiNode();
    virtual void AttachChild(NiAVObject* pkChild, bool bFirstAvail);
    virtual void InsertChildAt(unsigned int i, NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild);
    virtual void DetachChild(NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void DetachChildAt(unsigned int i);
    virtual void DetachChildAt(unsigned int i, NiPointer<NiAVObject>& aspAVObject);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild);
    virtual void SetAt(unsigned int i, NiAVObject* pkChild, NiPointer<NiAVObject>& aspAVObject);
    virtual void UpdateUpwardPass(NiUpdateData& arData);

    static const NiRTTI ms_RTTI;

    unsigned char unknown120[0x20];
};

// src: PDB 1.10.155 (base, the static member the function calls, the size, 0x1c0)
class BSFadeNode : public NiNode
{
public:
    static BSFadeNode* FindParentFadeNode(NiAVObject* apObject);

    unsigned char unknown140[0x80];
};

namespace BSSkin
{
    // src: PDB 1.10.155 (members)
    struct BoundTransform
    {
        NiBound Bound;          // 0
        NiTransform Transform;  // 10
    };

    // src: PDB 1.10.155 (members)
    class Instance : public NiObject
    {
    public:
        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> BoneA;             // 10
        BSTArray<const NiTransform*, BSTArrayHeapAllocator> BoneTransA;       // 28
        NiPointer<BoneData> spBoneData;                                       // 40
        const NiAVObject* pRootParent;                                        // 48
        NiPoint3A* pScaleA;                                                   // 50
        BSSpinLock ProcessingBonesLock;                                       // 58
        NiTransform kPivotOriginOffset;                                       // 60
        void* pvBoneMatrices;                                                 // A0
        void* pvPrevBoneMatrices;                                             // A8
        unsigned int uiNumMatrices;                                           // B0
        unsigned int uiNumRegisters;                                          // B4
        unsigned int uiAllocatedSize;                                         // B8
        unsigned int uiFrameID;                                               // BC
    };

}

// src: PDB 1.10.155 (the aligned instance: bases, the constructor that reserves and constructs, the item access,
// the destructor and InitialSetup; the reserve parameter names are ours)
template <>
class BSTArray<BSSkin::BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize, unsigned int aiInitialSize) { InitialSetup(aiReserveSize, aiInitialSize); }
    ~BSTArray()
    {
        if (QBuffer())
        {
            Deallocate();
            size = 0;
        }
    }

    BSSkin::BoundTransform& operator[](unsigned int auiIndex) { return static_cast<BSSkin::BoundTransform*>(QBuffer())[auiIndex]; }
    const BSSkin::BoundTransform& operator[](unsigned int auiIndex) const { return static_cast<const BSSkin::BoundTransform*>(QBuffer())[auiIndex]; }

private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

namespace BSSkin
{
    // src: PDB 1.10.155 (base, the constructors, the item access, Set with its parameter names, the member at its offset, the size, 0x28)
    class BoneData : public NiObject
    {
    public:
        BoneData();
        BoneData(unsigned int auiSize) : DataA(auiSize, auiSize) {}


        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BSTArray<BoundTransform, BSTAlignedHeapArrayAllocator<16>::Allocator> DataA;  // 10
    };
}

extern BSFixedString CustomizationRemapNewBonesExtraDataKey;  // CustomizationRemapNewBonesExtraDataKey (src: PDB 1.10.155; no map name)

// src: PDB 1.10.155 (base, members)
class NiBinaryExtraData : public NiExtraData
{
public:
    char* m_pcBinaryData;     // 18
    unsigned int m_uiSize;    // 20
};

namespace BSGraphics
{
    namespace Utility
    {
        // src: PDB 1.10.155 (members)
        struct CustomizationRemapBoneData
        {
            char kBoneName[128];               // 0
            BSSkin::BoundTransform kBoundTransform;  // 80
        };

        // src: PDB 1.10.155 (base, the method the function calls, the size, 0xc0)
        class BSExtendableSkinInstance : public BSSkin::Instance
        {
        public:
            void AppendBones(const BSTArray<const NiAVObject*, BSTArrayHeapAllocator>& aNewBones, const BSSkin::BoneData& aNewBoneData);
        };
    }
}

// Appends the bones named by a shape's customization remap extra data (when their names resolve under the
// shape's fade node, or its topmost ancestor without one) to the shape's skin instance, with their bounds and
// transforms; a shape without the extra data, or with a byte count the entry size does not divide, needs nothing.
namespace BSGraphics
{
    namespace Utility
    {
        bool ApplyExtraDataRemapBones(BSTriShape* apTriShape, bool& arBonesAdded)
        {
            unsigned int uiNewBones = 0;
            bool bResult = true;
            if (apTriShape->GetExtraData(CustomizationRemapNewBonesExtraDataKey))
            {
                NiBinaryExtraData* pkExtraData = static_cast<NiBinaryExtraData*>(apTriShape->GetExtraData(CustomizationRemapNewBonesExtraDataKey));
                if (pkExtraData)
                {
                    CustomizationRemapBoneData* pkBoneData = reinterpret_cast<CustomizationRemapBoneData*>(pkExtraData->m_pcBinaryData);
                    uiNewBones = pkExtraData->m_uiSize / sizeof(CustomizationRemapBoneData);
                    if (pkExtraData->m_uiSize % sizeof(CustomizationRemapBoneData) != 0)
                        uiNewBones = 0;
                    else if (uiNewBones != 0)
                    {
                        NiAVObject* pkRoot = BSFadeNode::FindParentFadeNode(apTriShape);
                        if (!pkRoot)
                        {
                            for (NiAVObject* pkParent = apTriShape->m_pkParent; pkParent; pkParent = pkParent->m_pkParent)
                                pkRoot = pkParent;
                        }

                        BSTArray<const NiAVObject*, BSTArrayHeapAllocator> kdstnewbones;
                        BSSkin::BoneData kdstnewbonedata(uiNewBones);

                        for (unsigned int uiBone = 0; uiBone < uiNewBones; ++uiBone)
                        {
                            NiAVObject* pkBone = pkRoot->GetObjectByName(BSFixedString(pkBoneData[uiBone].kBoneName));
                            if (pkBone)
                            {
                                kdstnewbones.Add(pkBone);
                                kdstnewbonedata.DataA[uiBone].Bound = pkBoneData[uiBone].kBoundTransform.Bound;
                                kdstnewbonedata.DataA[uiBone].Transform = pkBoneData[uiBone].kBoundTransform.Transform;
                            }
                            else
                                bResult = false;
                        }

                        if (bResult)
                        {
                            BSSkin::Instance* pkSkinInstance = apTriShape->spSkinInstance;
                            static_cast<BSExtendableSkinInstance*>(pkSkinInstance)->AppendBones(kdstnewbones, kdstnewbonedata);
                        }
                    }
                }
            }

            arBonesAdded = uiNewBones != 0;
            return bResult;
        }
    }
}
}   // namespace ns_BSGraphics_Utility_ApplyExtraDataRemapBones
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x141d2bd80  bsgraphics/BSGraphicsUtility.cpp:2891
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIREFOBJECT_SPECIAL_MEMBERS")
namespace ns_BSGraphics_Utility_CreateCustomizationRemapData {
#define BSTARRAY_SPECIAL_MEMBERS
#define NIREFOBJECT_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiObject : public NiRefObject {
protected:
  NiObject();
};

class NiTimeController;
class NiExtraDataContainer;
class NiAVObject {
public:
  struct Dispatch {
    void *objectMethods[4];
    NiAVObject *(*AsNode)(const NiAVObject *);
    void *nodeMethod;
    NiAVObject *(*AsFadeNode)(NiAVObject *);
    void *sceneMethods[39];
    NiAVObject *(*GetObjectByName)(NiAVObject *, const BSFixedString &);
  } *vtable;
  unsigned refCount;
  BSFixedString name;
  NiTimeController* controllers;
  NiExtraDataContainer* extraData;
  NiAVObject *parent;
};
extern void BSTAlignedHeapArrayAllocatorBase_ctor(BSTAlignedHeapArrayAllocatorBase *);
extern void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase *);
extern void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase *);
struct BoneAllocator
    : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator {
  BoneAllocator() { BSTAlignedHeapArrayAllocatorBase_ctor(this); }
  ~BoneAllocator() { BSTAlignedHeapArrayAllocatorBase_dtor(this); }
};
struct NiBound {
  NiPoint3 center;
  float radius;
  void Set(const NiBound &other) {
    float r = other.radius;
    center = other.center;
    radius = r;
  }
};
extern bool BSTArray_InitialSetup_BSSkin(void *self, unsigned reserveSize,
                          unsigned initialSize);

namespace BSSkin {
struct BoundTransform {
  NiBound Bound;
  NiTransform Transform;

  NiBound &GetBound() { return Bound; }
  NiTransform &GetTransform() { return Transform; }
};

template <>
class BSTArray<ns_BSGraphics_Utility_CreateCustomizationRemapData::BSSkin::BoundTransform, ns_BSGraphics_Utility_CreateCustomizationRemapData::BoneAllocator> : public ns_BSGraphics_Utility_CreateCustomizationRemapData::BoneAllocator, public BSTArrayBase {
public:
  BSTArray(unsigned count) { BSTArray_InitialSetup_BSSkin(this, count, count); }
  ~BSTArray() {
    if (pBuffer) {
      BSTAlignedHeapArrayAllocatorBase_Deallocate(this);
      size = 0;
    }
  }
  ns_BSGraphics_Utility_CreateCustomizationRemapData::BSSkin::BoundTransform *GetData() const {
    return static_cast<ns_BSGraphics_Utility_CreateCustomizationRemapData::BSSkin::BoundTransform *>(pBuffer);
  }
  ns_BSGraphics_Utility_CreateCustomizationRemapData::BSSkin::BoundTransform *begin() const { return GetData(); }
  ns_BSGraphics_Utility_CreateCustomizationRemapData::BSSkin::BoundTransform &operator[](size_t i) const { return begin()[i]; }
};
struct BoundArray : BSTArray<BoundTransform, BoneAllocator> {
  BoundArray(unsigned count) : BSTArray<BoundTransform, BoneAllocator>(count) {}
};

static inline void SetComponent(NiPoint4 &row, unsigned index, float value) {
  row.m_pt[index] = value;
}
static inline void SetRow(NiPoint4 &dst, float x, float y, float z, float w) {
  SetComponent(dst, 0, x);
  SetComponent(dst, 1, y);
  SetComponent(dst, 2, z);
  SetComponent(dst, 3, w);
}

static inline NiPoint4 &Row(NiMatrix3 &mat, unsigned i) {
  return mat.m_pEntry[i];
}
static inline const NiPoint4 &Row(const NiMatrix3 &mat, unsigned i) {
  return mat.m_pEntry[i];
}
static inline float Component(const NiPoint4 &row, unsigned index) {
  return row.m_pt[index];
}
static inline void CopyRow(NiPoint4 &dst, const NiPoint4 &src) {
  SetRow(dst, Component(src, 0), Component(src, 1), Component(src, 2),
         Component(src, 3));
}

class BoneData : public NiObject {
public:
  BoundArray DataA;
  void Set(unsigned slot, const NiBound &Bound, const NiTransform &Transform) {
    DataA[slot].GetBound().Set(Bound);
    NiTransform &to = DataA[slot].GetTransform();
    CopyRow(Row(to.m_Rotate, 0), Row(Transform.m_Rotate, 0));
    CopyRow(Row(to.m_Rotate, 1), Row(Transform.m_Rotate, 1));
    CopyRow(Row(to.m_Rotate, 2), Row(Transform.m_Rotate, 2));
    to.m_Translate = Transform.m_Translate;
    to.m_fScale = Transform.m_fScale;
  }
  BoneData(unsigned count) : DataA(count) {}
};
} // namespace BSSkin

template <>
class BSTArray<const NiAVObject *, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  const NiAVObject **items() const {
    return static_cast<const NiAVObject **>(data);
  }
  void Add(const NiAVObject *bone) {
    unsigned idx;
    {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
      idx = AddUninitialized(functor, capacity, sizeof(bone));
    }
    if (idx != ~0u)
      new (&items()[idx]) const NiAVObject *(bone);
  }
};
struct NewBones : BSTArray<const NiAVObject *, BSTArrayHeapAllocator> {};

template <> class NiPointer<BSSkin::BoneData> {
public:
  BSSkin::BoneData *m_pObject;
  BSSkin::BoneData *operator->() const { return m_pObject; }
};
namespace BSSkin {
class Instance : public NiObject {
public:
  struct BoneArray {
    const NiAVObject **data;
    unsigned capacity;
    unsigned allocatorTail;
    unsigned size;
  } BoneA;
  BSTArray<const NiTransform *, BSTArrayHeapAllocator> BoneTransA;
  NiPointer<BoneData> spBoneData;
};
} // namespace BSSkin
typedef BSSkin::Instance SkinInstance;

class BSGeometry {
public:
  uint64_t GetVertexDesc() const;
  char sceneObject[0x140];
  SkinInstance *skin;
  void *rendererData;
  uint64_t vertexDesc;
  unsigned char type;
};
class BSTriShape : public BSGeometry {
public:
  unsigned triangleCount;
  unsigned short vertexCount;
};
namespace BSGraphics {
class TriShapeDataAccess;
class Renderer {
public:
  void ReleaseTriShapeDataAccess(TriShapeDataAccess *apTSDA);
};
class DynamicTriShape;
class TriShapeDataAccess {
public:
  char vertexBuffer[0x28];
  unsigned char *vertices;
};

} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;
// The two renderer entry points share a signature. The shape type selects one.
extern BSGraphics::TriShapeDataAccess *
BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(BSGraphics::Renderer *, BSGraphics::DynamicTriShape *, bool);
extern BSGraphics::TriShapeDataAccess *
BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer *, BSGraphics::DynamicTriShape *, bool);
namespace BSGraphics {
namespace Utility {
class BSExtendableSkinInstance : public BSSkin::Instance {
public:
  void AppendBones(const BSTArray<const NiAVObject *, BSTArrayHeapAllocator> &,
                   const BSSkin::BoneData &);
};
} // namespace Utility
} // namespace BSGraphics

static inline unsigned char FindBone(const NiAVObject *const *bones,
                                     unsigned count, const BSFixedString &name,
                                     unsigned start) {
  for (unsigned char i = 0; i < count; ++i) {
    if (bones[i]->name.pData == name.pData)
      return static_cast<unsigned char>(start + i);
  }
  return 0xff;
}

namespace BSGraphics {
namespace Utility {
// src: PC_PDB_2019 0x141d2bd80
bool CreateCustomizationRemapData(BSTriShape *apDestTriShape,
                                  BSTriShape *apSrcTriShape,
                                  unsigned char *apDataOut) {
  bool success = true;
  // The output uses the source mesh's skeleton and the destination mesh's
  // weights.
  SkinInstance *dst = apSrcTriShape->skin;
  SkinInstance *src = apDestTriShape->skin;
  uint64_t desc = apDestTriShape->GetVertexDesc();
  unsigned skinOffset = (desc >> 26) & 60;
  TriShapeDataAccess *access =
      apDestTriShape->type != 4
          ? BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(
                &BSGraphics_gRenderer,
                static_cast<DynamicTriShape *>(apDestTriShape->rendererData),
                true)
          : BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(
                &BSGraphics_gRenderer,
                static_cast<DynamicTriShape *>(apDestTriShape->rendererData),
                true);
  unsigned char *weights = access->vertices + skinOffset;
  size_t stride = (desc * 4) & 60;
  unsigned oldCount = dst->BoneTransA.size, srcCount = src->BoneTransA.size;

  NewBones kdstnewbones;
  BSSkin::BoneData kdstnewbonedata(srcCount);
  MemoryManager::AutoScrapBuffer buffer(srcCount, 8);
  unsigned char *indices = static_cast<unsigned char *>(buffer.pPtr);

  NiAVObject *root = 0;
  for (unsigned char i = 0; i < srcCount; ++i) {
    const NiAVObject *const *bones = src->BoneA.data;
    const BSFixedString &name = bones[i]->name;
    unsigned char index = FindBone(dst->BoneA.data, oldCount, name, 0);
    if (index == 0xff)
      index = FindBone(kdstnewbones.items(), kdstnewbones.size, name, oldCount);
    if (index == 0xff) {
      if (!root) {
        NiAVObject *last =
            dst->BoneA.data[0]->vtable->AsNode(dst->BoneA.data[0]);
        for (root = dst->BoneA.data[0]->parent;
             root && !root->vtable->AsFadeNode(root); root = root->parent)
          last = root;
        if (!root)
          root = last;
      }
      NiAVObject *bone = root->vtable->GetObjectByName(root, name);
      if (bone) {
        kdstnewbones.Add(bone);
        kdstnewbonedata.Set(kdstnewbones.size - 1,
                            src->spBoneData->DataA[i].GetBound(),
                            src->spBoneData->DataA[i].GetTransform());
        index = static_cast<unsigned char>(oldCount + kdstnewbones.size - 1);
      } else {
        success = false;
        index = 0;
      }
    }
    indices[i] = index;
  }

  if (success) {
    if (kdstnewbones.size)
      static_cast<BSExtendableSkinInstance *>(dst)->AppendBones(
          kdstnewbones, kdstnewbonedata);

    unsigned in = 0, out = 0;
    for (unsigned i = 0; i < apSrcTriShape->vertexCount;
         ++i, in += static_cast<unsigned>(stride), out += 12) {
      memcpy_s(apDataOut + out, 8, weights + in, 8);
      apDataOut[out + 8] = indices[weights[in + 8]];
      apDataOut[out + 9] = indices[weights[in + 9]];
      apDataOut[out + 10] = indices[weights[in + 10]];
      const unsigned lastBone = weights[in + 11];
      apDataOut[out + 11] = indices[lastBone];
    }
  }

  BSGraphics_gRenderer.ReleaseTriShapeDataAccess(access);
  return success;
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_CreateCustomizationRemapData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIREFOBJECT_SPECIAL_MEMBERS")

// @f4 0x141d2c2a0  bsgraphics/BSGraphicsUtility.cpp:81
namespace ns_BSGraphics_Utility_GetTriShapeDataAccess {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(void*, void*, bool);
void BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(void*, void*, bool);


void BSGraphics_Utility_GetTriShapeDataAccess(BSTriShape* apTriShape, bool abWaitUntilReady)
{
    if (apTriShape->ucType != 4)
    {
        BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(BSGraphics_gRenderer, apTriShape->pRendererData, abWaitUntilReady);
        return;
    }
    BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics_gRenderer, apTriShape->pRendererData, abWaitUntilReady);
}
}   // namespace ns_BSGraphics_Utility_GetTriShapeDataAccess

// @f4 0x141d2c2d0  bsgraphics/BSGraphicsUtility.cpp:3328
namespace ns_BSGraphics_Utility_UndoCombinations {

struct NiNode {
    virtual void virtual00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void virtual03();
    virtual void virtual04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void virtual0a();
    virtual void virtual0b();
    virtual void virtual0c();
    virtual void virtual0d();
    virtual void virtual0e();
    virtual void virtual0f();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void virtual1a();
    virtual void virtual1b();
    virtual void virtual1c();
    virtual void virtual1d();
    virtual void virtual1e();
    virtual void virtual1f();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void virtual2a();
    virtual void virtual2b();
    virtual void virtual2c();
    virtual void virtual2d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    virtual void virtual2f();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void virtual3a();
    virtual void virtual3b();
    virtual void virtual3c();
    virtual void DetachChild_2(NiAVObject* child);
    void* field08;
    BSFixedString m_kName;
};

struct StaticString10 {
    char buffer[10];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};
struct StaticString128;
bool BSStringT_char_128_FixedLengthMemoryManagementPol_Set(StaticString128* str, const char* source, size_t count);
struct StaticString128 {
    char buffer[128];
    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    StaticString128(const char* text) : pString(0), sLen(0), sMaxLen(0) { BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, text, 0); }
    ~StaticString128() { sLen = 0; }
};
struct UncullFunctor {};

extern const char str_empty[];
extern const char str_Combined[];
extern const unsigned char BSGraphics_Utility_UndoCombinations_data[];
StaticString128* BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(StaticString128* str, const char* suffix);
unsigned int BSVisit_TraverseScenegraphGeometries_lambda_18debf14(NiAVObject* node, UncullFunctor* visitor);

namespace BSGraphics { namespace Utility {
void UndoCombinations(NiNode* apNode);
}}

// src: PC_PDB_2019 0x141d2c2d0
void BSGraphics::Utility::UndoCombinations(NiNode* apNode)
{
    UncullFunctor funcUncullTriShapes;
    {
        StaticString128 scombinedName(apNode->m_kName.QString());

        StaticString10 combined;
        combined.sLen = 0;
        combined.sMaxLen = 10;
        combined.pString = combined.buffer;
        if (BSGraphics_Utility_UndoCombinations_data <= (const unsigned char*)combined.buffer || (const unsigned char*)combined.buffer + 8 <= (const unsigned char*)str_Combined)
            memcpy_s(combined.buffer, 8, str_Combined, 8);
        else
            memmove_s(combined.buffer, 8, str_Combined, 8);
        combined.pString[8] = 0;
        combined.sLen = 8;

        const char* suffix = str_empty;
        if (combined.pString != 0)
            suffix = combined.pString;
        BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(&scombinedName, suffix);

        const char* combinedText = str_empty;
        if (scombinedName.pString != 0)
            combinedText = scombinedName.pString;

        NiAVObject* pCombined = apNode->GetObjectByName(BSFixedString(combinedText));
        if (pCombined != 0)
            apNode->DetachChild_2(pCombined);

    }
    BSVisit_TraverseScenegraphGeometries_lambda_18debf14((NiAVObject*)apNode, &funcUncullTriShapes);
}
}   // namespace ns_BSGraphics_Utility_UndoCombinations

// @f4 0x141d2c430  bsgraphics/BSGraphicsUtility.cpp:3205
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGraphics_Utility_CombineIntoTriShapes {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};
template <class T, class Allocator, int PageSize> class BSTObjectArena : private Allocator {
  public:
    struct Page {
        char buffer[sizeof(T) * PageSize];
        Page *pNext;
    };

    struct const_iterator {
        const T *pPos;
        const Page *pPage;

        const_iterator(const T *apPos, const Page *apPage) throw()
            : pPos(apPos), pPage(apPage) {}
        const_iterator(const const_iterator &aRhs) throw()
            : pPos(aRhs.pPos), pPage(aRhs.pPage) {}

        const T &operator*() const throw() { return *pPos; }
        bool operator!=(const const_iterator &aRhs) const throw() { return pPos != aRhs.pPos; }
        const_iterator &operator++() throw() {
            ++pPos;
            if (reinterpret_cast<const char *>(pPos) >= pPage->buffer + sizeof(pPage->buffer)) {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = reinterpret_cast<const T *>(pPage);
            }
            return *this;
        }
    };

    BSTObjectArena() throw()
        : pHead(0), ppNext(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena() throw();

    unsigned size() const { return uiSize; }
    const_iterator end() const throw() {
        const T *pPos = pEnd;
        if (pTail &&
            reinterpret_cast<const char *>(pPos) >= pTail->buffer + sizeof(pTail->buffer) &&
            pTail->pNext)
            pPos = reinterpret_cast<const T *>(pTail->pNext);
        return const_iterator(pPos, 0);
    }
    const_iterator begin() const throw() {
        return pBegin == pEnd ? end() : const_iterator(pHead ? pBegin : 0, pHead);
    }

  private:
    Page *pHead;
    Page **ppNext;
    Page *pTail;
    Page *pFree;
    T *pEnd;
    T *pBegin;
    unsigned uiSize;
};

template <class T> class NiPointer;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiAlphaProperty;
class NiCloningProcess;
class NiControllerManager;
class NiCullingProcess;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class PerformOpFunc;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiObject : public NiRefObject {
  public:
    virtual NiRTTI const *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual NiNode const *IsNode() const;
    virtual NiSwitchNode *IsSwitchNode();
    virtual BSFadeNode *IsFadeNode();
    virtual BSMultiBoundNode *IsMultiBoundNode();
    virtual BSGeometry *IsGeometry();
    virtual NiTriStrips *IsTriStrips();
    virtual BSTriShape *IsTriShape();
    virtual BSDynamicTriShape *IsDynamicTriShape();
    virtual BSSegmentedTriShape *IsSegmentedTriShape();
    virtual BSSubIndexTriShape *IsSubIndexTriShape();
    virtual NiGeometry *IsNiGeometry();
    virtual NiTriBasedGeom *IsNiTriBasedGeom();
    virtual NiTriShape *IsNiTriShape();
    virtual NiParticles *IsParticlesGeom();
    virtual NiParticleSystem *IsParticleSystem();
    virtual BSLines *IsLinesGeom();
    virtual NiLight *IsLight();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual bhkRigidBody *IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *pObject);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual unsigned int GetBlockAllocationSize() const;
    virtual void PostLinkObject(NiStream &);
    virtual NiRTTI const *GetStreamableRTTI() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiObjectGroup *GetGroup() const;
    virtual NiControllerManager *IsNiControllerManager();
    virtual const NiControllerManager *IsNiControllerManager() const;
};
class NiObjectNET : public NiObject {
  public:
    BSFixedString m_kName;
    void *m_spControllers, *pExtra;
    NiExtraData *GetExtraData(const BSFixedString &) const;
    bool RemoveExtraData(const BSFixedString &);
};
class NiAVObject : public NiObjectNET {
  public:
    virtual void UpdateControllers(NiUpdateData &arData);
    virtual void PerformOp(PerformOpFunc &arOperation);
    virtual void AttachProperty(NiAlphaProperty *);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual bool GetAppCulled() const;
    virtual void SetAppCulled(bool bAppCulled);
    virtual NiAVObject *GetObjectByName(BSFixedString const &kName);
    virtual void SetSelectiveUpdateFlags(bool &bSelectiveUpdate,
                                         bool bSelectiveUpdateTransforms, bool &bRigid);
    virtual void UpdateDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData &arData, unsigned int uFlags);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
    virtual void UpdateTransformAndBounds(NiUpdateData &arData);
    virtual void UpdateTransforms(NiUpdateData &arData);
    virtual void PreAttachUpdate(NiNode *pEventualParent, NiUpdateData &arData);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess &);
    NiNode *m_pkParent;
    __declspec(align(16)) NiTransform m_kLocal, m_kWorld;
};
class NiNode : public NiAVObject {
  public:
    virtual void AttachChild(NiAVObject *, bool);
    virtual void InsertChildAt(unsigned, NiAVObject *);
    virtual void DetachChild(NiAVObject *);
    virtual void DetachChild(NiAVObject *, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned);
    virtual void DetachChildAt(unsigned, NiPointer<NiAVObject> &);
    virtual void SetAt(unsigned, NiAVObject *);
    virtual void SetAt(unsigned, NiAVObject *, NiPointer<NiAVObject> &);
    virtual void UpdateUpwardPass(NiUpdateData &);
};
class BSTreeNode;
class BSTriShape : public NiAVObject {
  public:
    char geometryState[0x160 - 0xb0];
    unsigned uiNumTriangles;
};
typedef BSTObjectArena<BSTriShape *, BSTObjectArenaScrapAlloc, 32> ShapeArena;
struct CollectShapes {
    ShapeArena &shapes;
};
extern unsigned BSVisit_TraverseScenegraphGeometries_lambda_fc0c40fc(NiNode *, CollectShapes &);
// Only the descriptor entry supplies DescriptorAllocator. Its array destructor
// releases the nested shape arrays before destroying the two array bases.
template <class Entry>
class BSTArray<Entry, typename Entry::DescriptorAllocator> : public BSTArrayHeapAllocator,
                                                             public BSTArrayBase {
  public:
    ~BSTArray();
};
template <class T> class NiPointer {
  public:
    T *m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
template <>
class BSTArray<ns_BSGraphics_Utility_CombineIntoTriShapes::NiPointer<ns_BSGraphics_Utility_CombineIntoTriShapes::BSTriShape>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator,
                                                               public BSTArrayBase {
  public:
    ~BSTArray() {
        ns_BSGraphics_Utility_CombineIntoTriShapes::NiPointer<ns_BSGraphics_Utility_CombineIntoTriShapes::BSTriShape> *objects = static_cast<ns_BSGraphics_Utility_CombineIntoTriShapes::NiPointer<ns_BSGraphics_Utility_CombineIntoTriShapes::BSTriShape> *>(data);
        if (objects) {
            const unsigned count = size;
            for (unsigned i = 0; i < count; ++i)
                objects[i].~NiPointer<ns_BSGraphics_Utility_CombineIntoTriShapes::BSTriShape>();
            Deallocate();
            size = 0;
        }
    }
};
class BSMeshCombiner {
  public:
    struct ShapeEntry;
    struct DescEntry {
        typedef BSTArrayHeapAllocator DescriptorAllocator;
        unsigned __int64 uldesc;
        BSTArray<ShapeEntry, BSTArrayHeapAllocator> shapes[3];
        unsigned uiNumVerts;
        float fExtraLeafAnimData[2];
        bool bHasExtraLeafAnimData;
    };
    struct Markers : BSTArray<NiPointer<BSTriShape>, BSTArrayHeapAllocator> {};
    BSTArray<DescEntry, BSTArrayHeapAllocator> entries;
    Markers markers;
    bool bGenerateExtra;
    BSMeshCombiner() : bGenerateExtra(false) {}
    void AddTriShape(BSTriShape *, bool, unsigned short, unsigned, unsigned, BSLeafAnimNode *,
                     unsigned *);
    NiNode *DoCombine(const char *);
};
template <class C, int N, class Policy> class BSStringT {
  public:
    C storage[N];
    C *pString;
    unsigned short size, capacity;
    BSStringT() {}
    explicit BSStringT(const C *value);
    const C *c_str() const;
    ~BSStringT() { pString = 0; }
    BSStringT &operator+=(const C *);
};
// In 0x141d2c430 (as in sibling UndoCombinations 0x141d2c2d0 and CombineIntoCombinedTriShapes 0x141d2c9c0),
// the N=128 string has an unwind entry while the N=10 suffix does not; dropping this empty specialization
// adds an extra cleanup-table state for suffix.
template <> inline BSStringT<char, 10, FixedLengthMemoryManagementPol>::~BSStringT() {}
extern const float real_3f800000;
extern const char str_empty[];
extern const char str_Combined[];
template <class C, int N, class P> inline const C *BSStringT<C, N, P>::c_str() const {
    return pString ? pString : str_empty;
}
typedef BSStringT<char, 128, FixedLengthMemoryManagementPol> ShapeName;
extern bool BSStringT_char_128_FixedLengthMemoryManagementPol_Set(ShapeName *, const char *, size_t);
template <> inline ShapeName::BSStringT(const char *value) : pString(0), size(0), capacity(0) {
    BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, value, 0);
}
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &&);
namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
    __m128 v;
};
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORF32 g_XMOne;
} // namespace DirectX
static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y,
                                               __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                   _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                              _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}
static __forceinline void InvertTransform(const NiTransform &source, NiTransform &dest) {
    __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
    __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
    __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
    __m128 w = DirectX::g_XMIdentityR3.v;
    const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
    const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
    const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
    __m128 translation = _mm_load_ps(&source.m_Translate.x);
    x = _mm_shuffle_ps(xy, zw, 0x88);
    y = _mm_shuffle_ps(xy, zw, 0xdd);
    const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
    z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    __m128 scale =
        _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
    translation = _mm_sub_ps(_mm_setzero_ps(), translation);
    __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
    // Store the reciprocal scale in the W component.
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    inv = _mm_move_ss(inv, scale);
    inv = _mm_shuffle_ps(inv, inv, 0x27);
    _mm_store_ps(dest.m_Rotate.m_pEntry[0].m_pt, x);
    _mm_store_ps(dest.m_Rotate.m_pEntry[1].m_pt, y);
    _mm_store_ps(dest.m_Rotate.m_pEntry[2].m_pt, z);
    _mm_store_ps(&dest.m_Translate.x, inv);
}
namespace BSGraphics {
namespace Utility {
// src: PC_PDB_2019 0x141d2c430
void CombineIntoTriShapes(NiNode *apNode, bool abDetachGeometries) {
    ShapeArena ashapes;
    CollectShapes func = {ashapes};
    BSVisit_TraverseScenegraphGeometries_lambda_fc0c40fc(apNode, func);
    BSLeafAnimNode *leaf;
    if (apNode->IsFadeNode()) {
        BSFadeNode *node = apNode->IsFadeNode();
        leaf = node->IsLeafAnimNode();
    } else
        leaf = 0;
    if (ashapes.size() > 1) {
        BSMeshCombiner combiner;
        for (ShapeArena::const_iterator it = ashapes.begin(), end = ashapes.end(); it != end;
             ++it) {
            BSTriShape *shape = *it;
            const unsigned count = shape->uiNumTriangles;
            combiner.AddTriShape(shape, false, 0, count, 0, leaf, 0);
        }
        NiNode *combined = combiner.DoCombine(0);
        {
            const char *rootName = apNode->m_kName.QString();
            ShapeName tmp(rootName);
            BSStringT<char, 10, FixedLengthMemoryManagementPol> suffix;
            suffix.size = 0;
            suffix.capacity = 10;
            suffix.pString = suffix.storage;
            const char *text = str_Combined;
            if (text + 8 > suffix.storage && suffix.storage + 8 > text)
                memmove_s(suffix.storage, 8, text, 8);
            else
                memcpy_s(suffix.storage, 8, text, 8);
            suffix.pString[8] = 0;
            suffix.size = 8;
            tmp += suffix.c_str();
            {
                BSFixedString scombinedName(tmp.c_str());
                NiObjectNET_SetName(combined, std::move(scombinedName));
            }
        }
        NiTransform localTransform;
        localTransform.m_fScale = real_3f800000;
        InvertTransform(apNode->m_kWorld, localTransform);
        for (unsigned row = 0; row < 3; ++row) {
            const NiPoint4 &in = localTransform.m_Rotate.m_pEntry[row];
            NiPoint4 &out = combined->m_kLocal.m_Rotate.m_pEntry[row];
            out.v.x = in.v.x;
            out.v.y = in.v.y;
            out.v.z = in.v.z;
            out.v.w = in.v.w;
        }
        combined->m_kLocal.m_Translate.x = localTransform.m_Translate.x;
        combined->m_kLocal.m_Translate.y = localTransform.m_Translate.y;
        combined->m_kLocal.m_Translate.z = localTransform.m_Translate.z;
        combined->m_kLocal.m_fScale = localTransform.m_fScale;
        apNode->AttachChild(combined, true);
        for (ShapeArena::const_iterator it = ashapes.begin(), end = ashapes.end(); it != end;
             ++it) {
            if (abDetachGeometries) {
                BSTriShape *shape = *it;
                if (shape->m_pkParent)
                    shape->m_pkParent->DetachChild(shape);
            } else
                (*it)->SetAppCulled(true);
        }
    }
}
} // namespace Utility
} // namespace BSGraphics
}   // namespace ns_BSGraphics_Utility_CombineIntoTriShapes
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d2c9c0  bsgraphics/BSGraphicsUtility.cpp:3266
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSGraphics_Utility_CombineIntoCombinedTriShapes {
// src: PC_PDB_2019 0x141d2c9c0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class NiAVObject;
class BSFadeNode;



template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class T, unsigned int N>
class FixedLengthMemoryManagementPol {
public:
    char cBuffer[N];
};

struct StaticString {
    bool Set(const char* apStr, size_t auiMaxLen);
};

template <class T, unsigned int N, template <class, unsigned int> class Pol>
class BSStringT : public Pol<T, N> {
public:
    BSStringT() : pData(nullptr), usLength(0), usMaxLength(0) {}
    explicit BSStringT(const char* apStr) : pData(nullptr), usLength(0), usMaxLength(0)
    {
        reinterpret_cast<StaticString*>(this)->Set(apStr, 0);
    }
    ~BSStringT() { if (pData) { pData = nullptr; } }

    BSStringT& operator+=(const char* apStr);

    const char* c_str() const
    {
        return pData ? pData : "";
    }

    char* pData;
    unsigned short usLength;
    unsigned short usMaxLength;
};

class BSStaticString10 {
public:
    explicit BSStaticString10(const char* apStr)
    {
        usLength = 0;
        usMaxLength = 10;
        pData = cBuffer;
        const size_t uiLen = 8;
        if (apStr + uiLen > cBuffer && cBuffer + uiLen > apStr) {
            memmove_s(cBuffer, uiLen, apStr, uiLen);
        } else {
            memcpy_s(cBuffer, uiLen, apStr, uiLen);
        }
        pData[uiLen] = '\0';
        usLength = static_cast<unsigned short>(uiLen);
    }

    const char* c_str() const
    {
        return pData ? pData : "";
    }

    char cBuffer[16];
    char* pData;
    unsigned short usLength;
    unsigned short usMaxLength;
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode(); // +0x30 (slot 6)
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail); // +0x1d0 (slot 58)

    unsigned char pad08[0x08];
    BSFixedString m_kName; // +0x10
};


class BSCombinedNode : public NiNode {
public:
    BSCombinedNode();
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
};

class BSFadeNode : public NiNode {
public:
    BSFadeNode();
    void* operator new(size_t auiSize)
    {
        return MemoryManager::Instance().Allocate(auiSize, 0x10, true);
    }
    unsigned char pad140[0x80];
};

void BSVisit_TraverseScenegraphGeometries_lambda_9468df09(NiNode* apNode, void* apVisitor);
void NiObjectNET_SetName(NiNode* apNode, const BSFixedString& arName);
void BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec(NiNode* apNode, void* apVisitor);

class BSShaderUtil {
public:
    static void CombineObjects(NiNode* apNode, BSScrapArray<BSTriShape*>& arShapes, unsigned int auiCount, bool abFlag, unsigned int auiUnk);
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2c9c0
void CombineIntoCombinedTriShapes(NiNode* apNode, bool abDetachGeometries, unsigned int* apuiOriginalCount, unsigned int* apuiCombinedCount)
{
    BSScrapArray<BSTriShape*> ashapes;
    struct CollectVisitor {
        BSScrapArray<BSTriShape*>* pShapes;
    } funcCollectGeometries = { &ashapes };

    BSVisit_TraverseScenegraphGeometries_lambda_9468df09(apNode, &funcCollectGeometries);
    if (ashapes.size > 1) {
        NiNode* pTarget = new BSCombinedNode();

        {
            BSStringT<char, 128, FixedLengthMemoryManagementPol> tmp(apNode->m_kName.QString());
            BSStaticString10 kSuffix("Combined");
            tmp += kSuffix.c_str();
            BSFixedString scombinedName(tmp.c_str());
            NiObjectNET_SetName(pTarget, scombinedName);
        }

        if (!apNode->IsFadeNode()) {
            pTarget = new BSFadeNode();
            pTarget->AttachChild(pTarget, true);
        }

        apNode->AttachChild(pTarget, true);

        BSShaderUtil::CombineObjects(pTarget, ashapes, ashapes.size, abDetachGeometries, 0);

        struct CountVisitor {
            unsigned int* pCount;
        } funcCountShapes = { apuiCombinedCount };

        if (apuiOriginalCount) {
            *apuiOriginalCount = ashapes.size;
        }
        if (apuiCombinedCount) {
            BSVisit_TraverseScenegraphGeometries_lambda_4716c5ec(pTarget, &funcCountShapes);
        }
    }
}

}
}
}   // namespace ns_BSGraphics_Utility_CombineIntoCombinedTriShapes
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d2cc70  bsgraphics/BSGraphicsUtility.cpp:3140
namespace ns_BSGraphics_Utility_InsertVertexColors {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int *puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cc70
unsigned __int64 InsertVertexColors(const unsigned char *apSource, unsigned __int64 aDesc,
                                    unsigned int aNumVerts, const NiColorA *apColors,
                                    unsigned char *apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char *pDest = apDest;
    const unsigned char *pSrc = apSource;
    const NiColorA *pColor = apColors;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        pColor->GetRGBA(reinterpret_cast<unsigned int *>(pDest));
        ++pColor;
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace ns_BSGraphics_Utility_InsertVertexColors

// @f4 0x141d2cdb0  bsgraphics/BSGraphicsUtility.cpp:3174
namespace ns_BSGraphics_Utility_InsertSameVertexColorForAllVertices {
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    void GetRGBA(unsigned int* puiRGBA) const
    {
        unsigned int auiColor[4];
        auiColor[1] = static_cast<unsigned int>(g * 255.0f);
        auiColor[2] = static_cast<unsigned int>(b * 255.0f);
        auiColor[3] = static_cast<unsigned int>(a * 255.0f);
        *puiRGBA = (((((auiColor[3] << 8) | (auiColor[2] & 255)) << 8) | (auiColor[1] & 255)) << 8)
            | (static_cast<unsigned int>(r * 255.0f) & 255);
    }
};

namespace BSGraphics {
namespace Utility {

// src: PC_PDB_2019 0x141d2cdb0
unsigned __int64 InsertSameVertexColorForAllVertices(const unsigned char* apSource, unsigned __int64 aDesc,
                                                     unsigned int aNumVerts, const NiColorA& arColorC,
                                                     unsigned char* apDest)
{
    const unsigned int sourceStride = static_cast<unsigned int>(aDesc << 2) & 0x3C;
    const unsigned int destStride = sourceStride + 4;
    unsigned int remaining = destStride * aNumVerts;

    unsigned char* pDest = apDest;
    const unsigned char* pSrc = apSource;
    for (unsigned int i = 0; i < aNumVerts; ++i) {
        memcpy_s(pDest, remaining, pSrc, sourceStride);
        pDest += sourceStride;
        pSrc += sourceStride;
        arColorC.GetRGBA(reinterpret_cast<unsigned int*>(pDest));
        pDest += 4;
        remaining -= sourceStride;
        remaining -= 4;
    }

    return (aDesc & ~0x0F00000FULL) | ((static_cast<unsigned __int64>(sourceStride) | (1ULL << 27)) << 22)
        | (destStride >> 2);
}

}
}
}   // namespace ns_BSGraphics_Utility_InsertSameVertexColorForAllVertices

// @f4 0x141d2cf80  bsgraphics/BSGraphicsUtility.cpp:151
namespace ns_BSGraphicsUtility_lambda_35d00069_operator_call {
extern const __m128 xmm_3f0000003f0000003f0000003f000000;
extern const __m128 DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask;
extern const __m128 x0y0z0w1C_BSGraphicsUtility;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct SkinData {
  void *vtable;
  unsigned int referenceCount;
  unsigned int count;
  BoneRecord *bones;
};
struct BoneScale {
  float x, y, z, alignment;
};
struct SkinWriteContext {
  const BoneScale **scales;
  unsigned int *boneIndex;
  SkinData *skin;
  float **output;
  unsigned int *outputOffset;
};

unsigned int BSGraphicsUtility_lambda_35d00069_operator_call(SkinWriteContext *context,
                           const BoneTransform *const *arTrans) {
  if (*arTrans) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const BoneScale &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps((*arTrans)->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(xmm_3f0000003f0000003f0000003f000000, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, x0y0z0w1C_BSGraphicsUtility, DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask);
    MatrixRows local = (*arTrans)->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
  return BSContainer::Continue;
}
}   // namespace ns_BSGraphicsUtility_lambda_35d00069_operator_call

// @f4 0x141d2d280  bsgraphics/BSGraphicsUtility.cpp:322
// Records one 32-bit field into a bit-packed mask and advances the slot.
// src: reasoned name
void BSGraphics_Utility_PackVertexData_ProcessAttribute(const void* owner, uint32_t* out, uint32_t* base,
                   uint64_t* bits, uint32_t index, uint32_t value,
                   uint32_t flagIndex)
{
    uint32_t flag = (flagIndex >> index) & 1u;
    if (!owner && !flag)
        return;

    uint32_t* slot = base + flag;
    uint32_t current = *slot;
    *out = current;

    if (index != 0) {
        uint64_t keep = ~(0x0full << (index * 4 + 4));
        *bits = (*bits & keep) | ((uint64_t)current << (index * 4 + 2));
    }

    *bits |= (uint64_t)0x100000000000ull << (index + flag * 10);
    *slot += value;
}

// @f4 0x141d2d310  bsgraphics/BSGraphicsUtility.cpp:590
namespace ns_BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex {
// `BSGraphics::Utility::PackDynamicParticleData'::`2'::ParticleVertex::AddVertex
// src: PC_PDB_2019 0x141d2d310
namespace DirectX {
typedef __m128 XMVECTOR;
struct XMFLOAT3 { float x, y, z; };
inline void XMStoreFloat3(XMFLOAT3* pDestination, XMVECTOR V)
{
    XMVECTOR T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&pDestination->x, V);
    _mm_store_ss(&pDestination->y, T1);
    _mm_store_ss(&pDestination->z, T2);
}
namespace PackedVector {
unsigned short XMConvertFloatToHalf(float Value);
}
}

struct ParticleVertex
{
    unsigned short x, y, z, w;
    unsigned int uiColor;
    float fAge;

    void BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex(const DirectX::XMVECTOR& kPos, unsigned int auiColor, unsigned int auiIndex, float afValue);
};

void ParticleVertex::BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex(const DirectX::XMVECTOR& aPosition, unsigned int auiColor, unsigned int auiIndex, float afAge)
{
    DirectX::XMFLOAT3 pos;
    DirectX::XMStoreFloat3(&pos, aPosition);
    x = DirectX::PackedVector::XMConvertFloatToHalf(pos.x);
    y = DirectX::PackedVector::XMConvertFloatToHalf(pos.y);
    z = DirectX::PackedVector::XMConvertFloatToHalf(pos.z);
    w = DirectX::PackedVector::XMConvertFloatToHalf((float)auiIndex);
    uiColor = auiColor;
    fAge = afAge;
}
}   // namespace ns_BSGraphics_Utility_PackDynamicParticleData_ParticleVertex_AddVertex

// @f4 0x141d2d3b0  bsgraphics/BSGraphicsUtility.cpp:1053
namespace ns_BSGraphics_Utility_FindSpecialGeometry {

class NiNode;
class NiParticleSystem;
class NiPSysModifier;
class NiPSysMeshEmitter;

// src: Gamebryo (NiTPointerList node: next, previous, element)
template <class T>
struct NiTListItem
{
    NiTListItem* m_pkNext;         // 00
    NiTListItem* m_pkPrev;         // 08
    T m_element;                   // 10
};

// src: Gamebryo (NiTPointerList<T>; only the head)
template <class T>
class NiTPointerList
{
public:
    NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListItem<T>*& arPos) const
    {
        T& element = arPos->m_element;
        arPos = arPos->m_pkNext;
        return element;
    }

    NiTListItem<T>* m_pkHead;      // 00
};

// src: Gamebryo (NiTArray<T>; only the parts used here)
template <class T>
class NiTArray
{
public:
    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void* vtable;                  // 00
    T* m_pBase;                    // 08
    unsigned short m_usMaxSize;    // 10
    unsigned short m_usSize;       // 12
};

// src: PC_PDB_2019 (NiAVObject; only the virtuals used here)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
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
    virtual NiParticleSystem* IsParticleSystem();
};

// src: PC_PDB_2019 (NiNode; only the children)
class NiNode : public NiAVObject
{
public:
    char pad008[0x120 - 0x008];
    NiTArray<NiAVObject*> m_kChildren;              // 120
};

// src: PC_PDB_2019 (NiParticleSystem; only the modifier list)
class NiParticleSystem : public NiAVObject
{
public:
    char pad008[0x170 - 0x008];
    NiTPointerList<NiPSysModifier*> m_kModifierList;   // 170
};

// src: Gamebryo (NiPSysModifier: an NiObject)
class NiPSysModifier
{
public:
    virtual ~NiPSysModifier();
    virtual void VirtualSlot01();
    virtual const NiRTTI* GetRTTI() const;
};

// src: Gamebryo (NiPSysMeshEmitter; only the emitter geometry array)
class NiPSysMeshEmitter : public NiPSysModifier
{
public:
    static const NiRTTI ms_RTTI;

    unsigned int GetGeometryEmitterCount() const { return m_kGeomEmitterArray.GetSize(); }
    NiGeometry* GetGeometryEmitter(unsigned int uiWhichEmitter) const
    {
        if (uiWhichEmitter < m_kGeomEmitterArray.GetSize())
            return m_kGeomEmitterArray.GetAt(uiWhichEmitter);
        return 0;
    }

    char pad008[0xc8 - 0x008];
    NiTArray<NiGeometry*> m_kGeomEmitterArray;      // c8
};

// The RTTI record of NiPSysMeshEmitter.
extern const NiRTTI NiPSysMeshEmitter_ms_RTTI;

// src: Gamebryo (NiIsKindOf)
inline bool IsMeshEmitter(const NiPSysModifier* apModifier)
{
    for (const NiRTTI* pRTTI = apModifier->GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
    {
        if (pRTTI == &NiPSysMeshEmitter_ms_RTTI)
            return true;
    }
    return false;
}

namespace BSGraphics
{
    namespace Utility
    {
        // src: PC_PDB_2019 (BSGraphics::Utility::EmitTarget)
        struct EmitTarget
        {
            NiGeometry* pNiGeom;                    // 00
            NiPSysMeshEmitter* pEmitter;            // 08
        };

        void FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets);
    }
}

// src: PC_PDB_2019 0x141d2d3b0 (BSGraphics/BSGraphicsUtility.cpp)
// Collects every geometry that a mesh emitter in this subtree emits from.
void BSGraphics::Utility::FindSpecialGeometry(NiAVObject* apObject, EmitTarget* apEmitTargets, unsigned int& auiNumEmitTargets)
{
    if (apObject->IsParticleSystem())
    {
        NiParticleSystem* pSystem = static_cast<NiParticleSystem*>(apObject);
        NiTListItem<NiPSysModifier*>* pPos = pSystem->m_kModifierList.GetHeadPos();
        while (pPos)
        {
            NiPSysModifier* pModifier = pSystem->m_kModifierList.GetNext(pPos);
            if (pModifier && IsMeshEmitter(pModifier))
            {
                NiPSysMeshEmitter* pEmitter = static_cast<NiPSysMeshEmitter*>(pModifier);
                for (unsigned int i = 0; i < pEmitter->GetGeometryEmitterCount(); ++i)
                {
                    apEmitTargets[auiNumEmitTargets].pEmitter = pEmitter;
                    apEmitTargets[auiNumEmitTargets].pNiGeom = pEmitter->GetGeometryEmitter(i);
                    ++auiNumEmitTargets;
                }
            }
        }
    }

    if (apObject->IsNode())
    {
        NiNode* pNode = static_cast<NiNode*>(apObject);
        for (unsigned int i = 0; i < pNode->m_kChildren.GetSize(); ++i)
        {
            NiAVObject* pChild = pNode->m_kChildren.GetAt(i);
            if (pChild)
                FindSpecialGeometry(pChild, apEmitTargets, auiNumEmitTargets);
        }
    }
}
}   // namespace ns_BSGraphics_Utility_FindSpecialGeometry

// @f4 0x141d2d4f0  bsgraphics/BSGraphicsUtility.cpp:1092
namespace ns_BSGraphics_Utility_ConvertSegments {
struct Result;

class BSSubIndexTriShape
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual Result* GetSegmentData();
};

void BSGeometrySegmentData_CopyFrom(Result* result, void* dest);
void BSGeometrySegmentData_EnableAllSegments(Result* result);

class BSSegmentedTriShape
{
public:
    void BSGraphics_Utility_ConvertSegments(BSSubIndexTriShape* source);

    char pad00[0x150];
    char field150[0x10];        // 0x150
};

void BSSegmentedTriShape::BSGraphics_Utility_ConvertSegments(BSSubIndexTriShape* apDst)
{
    Result* result = apDst->GetSegmentData();
    BSGeometrySegmentData_CopyFrom(result, field150);
    BSGeometrySegmentData_EnableAllSegments(result);
}
}   // namespace ns_BSGraphics_Utility_ConvertSegments

// @f4 0x141d2d550  bsgraphics/BSGraphicsUtility.cpp:1464
namespace ns_BSGraphicsUtility_lambda_4d91f0af_operator_call {
void NiObjectNET_AddExtraData(void* target, void* source);

int BSGraphicsUtility_lambda_4d91f0af_operator_call(void*** handle, void* apExtra)
{
    if (apExtra != 0)
        NiObjectNET_AddExtraData(**handle, apExtra);
    return BSContainer::Continue;
}
}   // namespace ns_BSGraphicsUtility_lambda_4d91f0af_operator_call

// @f4 0x141d2dd20  bsgraphics/BSGraphicsUtility.cpp:1571
namespace ns_BSGraphicsUtility_lambda_8494ca67_operator_call {
void NiObjectNET_AddExtraData(void* target, void* source);

int BSGraphicsUtility_lambda_8494ca67_operator_call(void*** handle, void* apExtra)
{
    if (apExtra != 0)
        NiObjectNET_AddExtraData(**handle, apExtra);
    return BSContainer::Continue;
}
}   // namespace ns_BSGraphicsUtility_lambda_8494ca67_operator_call

// @f4 0x141d2dd50  bsgraphics/BSGraphicsUtility.cpp:2567
namespace ns_BSGraphics_Utility_PrepareSkinningData {
typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};

inline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}
inline XMVECTOR XMMatrixRow(XMVECTOR w, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(w, w, 0x00);
    XMVECTOR y = _mm_shuffle_ps(w, w, 0x55);
    XMVECTOR z = _mm_shuffle_ps(w, w, 0xaa);
    w = _mm_shuffle_ps(w, w, 0xff);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    w = _mm_mul_ps(w, m.r[3]);
    x = _mm_add_ps(x, z);
    y = _mm_add_ps(y, w);
    return _mm_add_ps(x, y);
}
inline XMMATRIX XMMatrixMultiply(const XMMATRIX &m1, const XMMATRIX &m2) {
    XMMATRIX result;
    result.r[0] = XMMatrixRow(m1.r[0], m2);
    result.r[1] = XMMatrixRow(m1.r[1], m2);
    result.r[2] = XMMatrixRow(m1.r[2], m2);
    result.r[3] = XMMatrixRow(m1.r[3], m2);
    return result;
}
inline XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX &m1, const XMMATRIX &m2) {
    return XMMatrixTranspose(XMMatrixMultiply(m1, m2));
}
extern const XMVECTOR DirectX_g_XMMask3, DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3;
extern const XMVECTOR DirectX_g_XMIdentityR0, DirectX_g_XMIdentityR1, DirectX_g_XMIdentityR2;
inline XMMATRIX XMMatrixTranslationFromVector(XMVECTOR position) {
    XMMATRIX offset;
    offset.r[0] = DirectX_g_XMIdentityR0;
    offset.r[1] = DirectX_g_XMIdentityR1;
    offset.r[2] = DirectX_g_XMIdentityR2;
    offset.r[3] = _mm_or_ps(_mm_and_ps(DirectX_g_XMSelect1110, position),
                            _mm_andnot_ps(DirectX_g_XMSelect1110, DirectX_g_XMIdentityR3));
    return offset;
}


class BSTriShape;
class BSGeometry;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned *apuiInitFence);
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self);
extern void *ScrapHeap_Allocate(ScrapHeap *self, size_t aSize, size_t aAlignment);
extern unsigned __int64 BSGeometry_GetVertexDesc(const BSGeometry *self);
extern const void *BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape *self);
extern void BSGraphics_Utility_CalculateBoneMatrices(const BSGeometry &arGeometry);

struct Instance {
    char skinObject[0x38];
    unsigned BoneTransA_iSize;
    char skinningState[0xa0 - 0x3c];
    float *pvBoneMatrices;
};
struct GeometryMethods {
    void *objectQueries[11];
    BSDynamicTriShape *(*AsDynamicTriShape)(BSGeometry *);
};
class BSGeometry {
public:
    GeometryMethods *methods;
    char localTransformAndWorldRotation[0xa0 - sizeof(void *)];
    XMVECTOR worldTranslateAndScale;
    char boundsAndProperties[0x90];
    Instance *skin;
    void *rendererData;
    unsigned __int64 vertexDesc;
    unsigned char type;
};
class BSTriShape : public BSGeometry {
public:
    unsigned numTriangles;
    unsigned short numVertices;
};
namespace BSGraphics {
    struct TriShapeDataAccess {
        char streamInfo[0x28];
        unsigned char *vertexData;
    };
    struct Renderer;
    namespace Utility {
        struct SoftwareSkinningData {
            void *rendererData;
            TriShapeDataAccess *staticData;
            BSDynamicTriShape *dynamicShape;
            unsigned numVertices;
            void *staticVertices;
            unsigned dynamicPositions;
            const void *positions;
            unsigned numBones;
            const void *weights;
            unsigned weightOffset, vertexStride, positionStride;
            XMMATRIX *boneTransforms;
        };
    }
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(BSGraphics::Renderer *, void *, bool);
extern BSGraphics::TriShapeDataAccess *BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(BSGraphics::Renderer *, void *, bool);
extern const XMVECTOR xmm_3f800000000000000000000000000000;

namespace BSGraphics { namespace Utility {
// src: PC_PDB_2019 0x141d2dd50
void PrepareSkinningData(BSTriShape *apTriShape, SoftwareSkinningData *apSkinningData) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap *heap = MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer));
    unsigned __int64 desc = BSGeometry_GetVertexDesc(apTriShape);
    Instance *skin = apTriShape->skin;
    apSkinningData->rendererData = apTriShape->rendererData;
    apSkinningData->staticData = apTriShape->type != 4
        ? BSGraphics_Renderer_GetTriShapeDataAccess_TriShape(&BSGraphics_gRenderer, apTriShape->rendererData, true)
        : BSGraphics_Renderer_GetDynamicTriShapeStaticDataAccess(&BSGraphics_gRenderer, apTriShape->rendererData, true);
    apSkinningData->dynamicShape = apTriShape->methods->AsDynamicTriShape(apTriShape);
    apSkinningData->numVertices = apTriShape->numVertices;
    apSkinningData->staticVertices = apSkinningData->staticData->vertexData;
    apSkinningData->dynamicPositions = ((desc >> 44) & 1) == 0;
    apSkinningData->positions = !apSkinningData->dynamicPositions
        ? apSkinningData->staticData->vertexData : BSDynamicTriShape_LockDynamicDataForRead(apSkinningData->dynamicShape);
    apSkinningData->numBones = skin->BoneTransA_iSize;
    apSkinningData->weights = apSkinningData->staticData->vertexData + ((desc >> 26) & 60);
    apSkinningData->weightOffset = (unsigned)(desc >> 26) & 60;
    apSkinningData->positionStride = apSkinningData->vertexStride = (unsigned)(desc << 2) & 60;
    if (apSkinningData->dynamicShape)
        apSkinningData->positionStride = static_cast<unsigned>((apTriShape->vertexDesc & 0xf0) >> 2);
    apSkinningData->boneTransforms = static_cast<XMMATRIX *>(ScrapHeap_Allocate(heap,
        sizeof(XMMATRIX) * apSkinningData->numBones, 16));
    BSGraphics_Utility_CalculateBoneMatrices(*apTriShape);
    const float *matrices = skin->pvBoneMatrices;
    for (unsigned i = 0; i < apSkinningData->numBones; ++i) {
        XMMATRIX kbonetransf;
        memcpy_s(&kbonetransf, sizeof(kbonetransf), matrices + i * 12, sizeof(float) * 12);
        kbonetransf.r[3] = xmm_3f800000000000000000000000000000;
        kbonetransf = XMMatrixTranspose(kbonetransf);
        XMVECTOR position = _mm_and_ps(apTriShape->worldTranslateAndScale, DirectX_g_XMMask3);
        XMMATRIX offset = XMMatrixTranslationFromVector(_mm_sub_ps(_mm_setzero_ps(), position));
        apSkinningData->boneTransforms[i] =
            XMMatrixMultiplyTranspose(kbonetransf, offset);
    }
}
}}
}   // namespace ns_BSGraphics_Utility_PrepareSkinningData

// @f4 0x141d2e120  bsgraphics/BSGraphicsUtility.cpp:2613
namespace ns_BSGraphics_Utility_SkinVertex {
namespace BSGraphics {
    namespace Utility {
        void SkinVertex(__m128& avOut, const __m128& avIn, unsigned char* apVertBoneData, DirectX::XMMATRIX* apBoneTransforms, bool abInverse);
    }
}

// src: PC_PDB_2019 0x141d2e120
void BSGraphics::Utility::SkinVertex(__m128& avOut, const __m128& avIn, unsigned char* apVertBoneData, DirectX::XMMATRIX* apBoneTransforms, bool abInverse)
{
    using namespace DirectX;
    using namespace DirectX::PackedVector;

    const unsigned char* pIndices = apVertBoneData + 8;
    const XMHALF4* pHalfWeights = reinterpret_cast<const XMHALF4*>(apVertBoneData);
    XMVECTORF32 vWeights = {
        XMConvertHalfToFloat(pHalfWeights->x),
        XMConvertHalfToFloat(pHalfWeights->y),
        XMConvertHalfToFloat(pHalfWeights->z),
        XMConvertHalfToFloat(pHalfWeights->w)
    };
    XMVECTOR weights = vWeights.v;

    XMMATRIX xmskinxform;
    xmskinxform.r[0] = XMVectorZero();
    xmskinxform.r[1] = XMVectorZero();
    xmskinxform.r[2] = XMVectorZero();
    xmskinxform.r[3] = XMVectorSetW(XMVectorZero(), 1.0f);

    float totalWeight = 0.0f;
    for (unsigned int i = 0; i < 4; ++i) {
        unsigned int boneIdx = pIndices[i];
        float w;
        if (i != 3) {
            w = weights.m128_f32[i];
            totalWeight += w;
        } else {
            w = 1.0f - totalWeight;
        }
        if (w > 0.0f) {
            xmskinxform.r[0] = XMVectorAdd(xmskinxform.r[0], XMVectorScale(apBoneTransforms[boneIdx].r[0], w));
            xmskinxform.r[1] = XMVectorAdd(xmskinxform.r[1], XMVectorScale(apBoneTransforms[boneIdx].r[1], w));
            xmskinxform.r[2] = XMVectorAdd(xmskinxform.r[2], XMVectorScale(apBoneTransforms[boneIdx].r[2], w));
        }
    }

    if (abInverse) {
        XMVECTOR determ;
        XMMATRIX xmskininv = XMMatrixInverse(&determ, xmskinxform);
        xmskinxform = xmskininv;
    }

    XMVECTOR x = XMVector4Dot(avIn, xmskinxform.r[0]);
    XMVECTOR y = XMVector4Dot(avIn, xmskinxform.r[1]);
    XMVECTOR z = XMVector4Dot(avIn, xmskinxform.r[2]);
    XMVECTOR yz = XMVectorPermute<0, 1, 6, 3>(y, z);
    avOut = XMVectorPermute<0, 5, 6, 3>(x, yz);
}
}   // namespace ns_BSGraphics_Utility_SkinVertex

// @f4 0x141d2e360  bsgraphics/BSGraphicsUtility.cpp:2676
namespace ns_BSGraphics_Utility_ReleaseSkinningData {
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void* MemoryManager_GetThreadScrapHeap(void* memoryManager);
void ScrapHeap_Deallocate(void* heap, void* data);
void BSDynamicTriShape_UnlockDynamicData(void* ptr);
void BSGraphics_Renderer_ReleaseTriShapeDataAccess(void* dest, void* src);
}

struct SoftwareSkinningData
{
    void* ptrishape;
    void* ptridata;
    void* pdtrishape;
    void* unk18;
    void* pvertices;
    uint32_t uiposstream;
    uint32_t unk2c;
    void* ppositions;
    void* unk38;
    void* pbones;
    void* unk48;
    void* unk50;
    void* pbonetransf;
};

void BSGraphics_Utility_ReleaseSkinningData(SoftwareSkinningData* apSkinningData)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apSkinningData->pbonetransf);

    if (apSkinningData->uiposstream != 0)
        BSDynamicTriShape_UnlockDynamicData(apSkinningData->pdtrishape);

    if (apSkinningData->ptridata != 0)
        BSGraphics_Renderer_ReleaseTriShapeDataAccess(&BSGraphics_gRenderer, apSkinningData->ptridata);
}
}   // namespace ns_BSGraphics_Utility_ReleaseSkinningData

// @f4 0x141d2e3f0  bsgraphics/BSGraphicsUtility.cpp:3210
namespace ns_BSGraphicsUtility_lambda_fc0c40fc_operator_call {
class TESObjectREFR {
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void* GetLinkedRef();

    uint8_t unk08[0x100];
    uint8_t refFlags;
};

class NiObject {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual TESObjectREFR* GetReference();
};

struct RefCollector;
TESObjectREFR** BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(RefCollector* collector);

struct RefVisitor {
    uint32_t BSGraphicsUtility_lambda_fc0c40fc_operator_call(NiObject* source);

    RefCollector* collector;
};

// Adds unlinked, enabled references to the collector.
uint32_t RefVisitor::BSGraphicsUtility_lambda_fc0c40fc_operator_call(NiObject* apGeometry) {
    TESObjectREFR* ref = apGeometry->GetReference();
    if (ref && !ref->GetLinkedRef() && !(ref->refFlags & 1)) {
        TESObjectREFR** slot = BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(collector);
        if (slot) {
            *slot = ref;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSGraphicsUtility_lambda_fc0c40fc_operator_call

// @f4 0x141d2e460  bsgraphics/BSGraphicsUtility.cpp:3271
namespace ns_BSGraphicsUtility_lambda_9468df09_operator_call {
struct BSGeometry;
struct BSShaderProperty;

struct NiObject {
    virtual void a0();  virtual void a1();  virtual void a2();  virtual void a3();
    virtual void a4();  virtual void a5();  virtual void a6();  virtual void a7();
    virtual void a8();  virtual void a9();
    virtual BSGeometry* GetItem();
};

struct BSShaderProperty {
    virtual void s0();  virtual void s1();  virtual void s2();  virtual void s3();
    virtual void s4();  virtual void s5();  virtual void s6();  virtual void s7();
    virtual void s8();  virtual void s9();  virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual void s48(); virtual void s49(); virtual void s50(); virtual void s51();
    virtual void s52(); virtual void s53();
    virtual int GetKind();
};

struct BSGeometry {
    virtual void i0();  virtual void i1();  virtual void i2();  virtual void i3();
    virtual void i4();  virtual void i5();  virtual void i6();  virtual void i7();
    virtual void i8();  virtual void i9();  virtual void i10(); virtual void i11();
    virtual void i12(); virtual void i13(); virtual void i14(); virtual void i15();
    virtual void i16(); virtual void i17(); virtual void i18(); virtual void i19();
    virtual void i20(); virtual void i21(); virtual void i22(); virtual void i23();
    virtual void i24(); virtual void i25(); virtual void i26(); virtual void i27();
    virtual void i28(); virtual void i29(); virtual void i30(); virtual void i31();
    virtual void i32(); virtual void i33(); virtual void i34(); virtual void i35();
    virtual void i36(); virtual void i37(); virtual void i38(); virtual void i39();
    virtual void i40(); virtual void i41(); virtual void i42(); virtual void i43();
    virtual void i44(); virtual void i45(); virtual void i46(); virtual void i47();
    virtual void i48(); virtual void i49(); virtual void i50(); virtual void i51();
    virtual void i52(); virtual void i53(); virtual void i54(); virtual void i55();
    virtual void i56(); virtual void i57(); virtual void i58(); virtual void i59();
    virtual void i60(); virtual void i61();
    virtual BSGeometry* GetAttach();
    uint8_t pad8[0x100];
    uint8_t flags;
    uint8_t pad109[0x2f];
    BSShaderProperty* sub;
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct Frame {
    uintptr_t vt;
    void* alloc;

    __forceinline Frame(void* aAllocator) : vt((uintptr_t)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), alloc(aAllocator) {}
    __forceinline ~Frame() { alloc = 0; }
};

int BSTArrayBase_AddUninitialized(void*, void*, int, int);

static __forceinline uint32_t AddUninitialized(void* arr)
{
    Frame frame(arr);
    return (uint32_t)BSTArrayBase_AddUninitialized((uint8_t*)arr + 0x18, &frame, *(int*)((uint8_t*)arr + 0x10), 8);
}

void* BSGraphicsUtility_lambda_9468df09_operator_call(void* aArray, NiObject* apGeometry)
{
    BSGeometry* item = apGeometry->GetItem();
    if (item == 0 || item->GetAttach() != 0 || (item->flags & 1) != 0)
        return 0;
    BSShaderProperty* sub = item->sub;
    if (sub == 0 || sub->GetKind() != 8)
        return 0;
    void* arr = *(void**)aArray;
    uint32_t index = AddUninitialized(arr);
    if (index == 0xFFFFFFFF)
        return 0;
    BSGeometry** slot = (BSGeometry**)((uint8_t*)*(void**)((uint8_t*)arr + 8) + (uint64_t)index * 8);
    if (slot == 0)
        return 0;
    *slot = item;
    return 0;
}
}   // namespace ns_BSGraphicsUtility_lambda_9468df09_operator_call

// @f4 0x141d2e530  bsgraphics/BSGraphicsUtility.cpp:3304
class DispatchInterface_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t BSGraphicsUtility_lambda_4716c5ec_operator_call(uint64_t self, uint64_t apGeometry)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_f*>(apGeometry)->Invoke();
    if (callResult1 == 0) {
        return 0;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint32_t*>(value3) = (*reinterpret_cast<const uint32_t*>(value3) + 1);
    return 0;
}

// @f4 0x141d2e560  bsgraphics/BSGraphicsUtility.cpp:3341
namespace ns_BSGraphicsUtility_lambda_18debf14_operator_call {
struct NiAVObject
{
    virtual void unknown000() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual void IsTriShape() = 0;
    virtual void IsDynamicTriShape() = 0;
    virtual void IsSegmentedTriShape() = 0;
    virtual void IsSubIndexTriShape() = 0;
    virtual void IsNiGeometry() = 0;
    virtual void IsNiTriBasedGeom() = 0;
    virtual void IsNiTriShape() = 0;
    virtual void IsParticlesGeom() = 0;
    virtual void IsParticleSystem() = 0;
    virtual void IsLinesGeom() = 0;
    virtual void IsLight() = 0;
    virtual void IsBhkNiCollisionObject() = 0;
    virtual void IsBhkBlendCollisionObject() = 0;
    virtual void IsBhkRigidBody() = 0;
    virtual void IsBhkLimitedHingeConstraint() = 0;
    virtual void IsbhkNPCollisionObject() = 0;
    virtual void CreateClone() = 0;
    virtual void LoadBinary() = 0;
    virtual void LinkObject() = 0;
    virtual void RegisterStreamables() = 0;
    virtual void SaveBinary() = 0;
    virtual void IsEqual() = 0;
    virtual void ProcessClone() = 0;
    virtual void PostLinkObject() = 0;
    virtual void StreamCanSkip() = 0;
    virtual void GetStreamableRTTI() = 0;
    virtual void GetBlockAllocationSize() = 0;
    virtual void GetGroup() = 0;
    virtual void SetGroup() = 0;
    virtual void IsNiControllerManager() = 0;
    virtual void UpdateControllers() = 0;
    virtual void PerformOp() = 0;
    virtual void AttachProperty() = 0;
    virtual void SetMaterialNeedsUpdate() = 0;
    virtual void SetDefaultMaterialNeedsUpdateFlag() = 0;
    virtual void SetAppCulled(int value) = 0;
};

struct NiObject
{
    virtual void unknown000() = 0;
    virtual void DeleteThis() = 0;
    virtual void GetRTTI() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void IsSwitchNode() = 0;
    virtual void IsFadeNode() = 0;
    virtual void IsMultiBoundNode() = 0;
    virtual void IsGeometry() = 0;
    virtual void IsTriStrips() = 0;
    virtual NiAVObject* IsTriShape() = 0;
};

int BSGraphicsUtility_lambda_18debf14_operator_call(uint64_t handle, NiObject& apGeometry)
{
    NiAVObject* object = apGeometry.IsTriShape();
    if (object != NULL)
    {
        object->SetAppCulled(0);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSGraphicsUtility_lambda_18debf14_operator_call

// @f4 0x141d2e590  bsgraphics/BSGraphicsUtility.cpp:3348

int BSGraphicsUtility_lambda_18debf14_helper_func_cdecl(BSGeometry* object)
{
    BSGeometry* child = object->IsTriShape();
    if (child != 0)
        child->SetAppCulled(0);
    return 0;
}

// @f4 0x141d2e5e0  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSGraphicsUtility_lambda_89f7b3f9_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x141d2e670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSGraphicsUtility_lambda_ce115d5e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSGraphicsUtility_lambda_ce115d5e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSGraphicsUtility_lambda_ce115d5e_operator_call

// @f4 0x141d2e6c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSGraphicsUtility_lambda_ce115d5e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSGraphicsUtility_lambda_ce115d5e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSGraphicsUtility_lambda_ce115d5e_helper_func_cdecl

// @f4 0x141d2e720  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject {

extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor vtable
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable

// The heap allocator's functor as the array code builds it: the destructor puts the base vtable back.
struct HeapAllocatorFunctor {
    HeapAllocatorFunctor(BSTArrayHeapAllocator* apAllocator) : pVTable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(apAllocator) {}
    ~HeapAllocatorFunctor() { pVTable = BSTArrayBase_IAllocatorFunctor_vftable; }

    operator BSTArrayBase::IAllocatorFunctor&() { return *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(this); }

    const void* pVTable;
    BSTArrayHeapAllocator* allocator;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    uint32_t Add(U aP0)
    {
        uint32_t index = AddUninitialized(HeapAllocatorFunctor(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&static_cast<T*>(this->data)[index]) T(aP0);
        return index;
    }
};

// src: PC_PDB_2019 0x141d2e720
template uint32_t BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::Add<NiAVObject*>(NiAVObject*);
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_Add_NiAVObject

// @f4 0x141d2e7f0  bscore/BSTArray.h:712
namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069 {
extern const __m128 xmm_3f0000003f0000003f0000003f000000;
extern const __m128 DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask;
extern const __m128 x0y0z0w1C_BSGraphicsUtility;

template <unsigned x, unsigned y, unsigned z, unsigned w>
inline __m128 permuteLanes(__m128 a, __m128 b, __m128 selectB) {
  const int lanes = _MM_SHUFFLE(w & 3, z & 3, y & 3, x & 3);
  __m128 left = _mm_shuffle_ps(a, a, lanes);
  __m128 right = _mm_shuffle_ps(b, b, lanes);
  return _mm_or_ps(_mm_and_ps(right, selectB), _mm_andnot_ps(selectB, left));
}

struct MatrixRows {
  __m128 row[4];

  MatrixRows transpose() const {
    __m128 xy = _mm_shuffle_ps(row[0], row[1], 0x44);
    __m128 xyHigh = _mm_shuffle_ps(row[0], row[1], 0xee);
    __m128 zw = _mm_shuffle_ps(row[2], row[3], 0x44);
    __m128 zwHigh = _mm_shuffle_ps(row[2], row[3], 0xee);
    MatrixRows result;
    result.row[0] = _mm_shuffle_ps(xy, zw, 0x88);
    result.row[1] = _mm_shuffle_ps(xy, zw, 0xdd);
    result.row[2] = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
    result.row[3] = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
    return result;
  }

  MatrixRows compose(const MatrixRows &rhs) const {
    MatrixRows result;
    result.row[0] = rhs.transform(row[0]);
    result.row[1] = rhs.transform(row[1]);
    result.row[2] = rhs.transform(row[2]);
    result.row[3] = rhs.transform(row[3]);
    return result;
  }
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), row[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), row[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), row[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), row[3]);
    return _mm_add_ps(_mm_add_ps(x, z), _mm_add_ps(y, w));
  }
};

struct BoneTransform {
  MatrixRows matrix;
  MatrixRows asMatrix() const {
    MatrixRows m = matrix;
    return m;
  }
};

struct BoneRecord {
  __m128 bound;
  BoneTransform transform;
};
struct BoneData {
  const struct SkinDispatch *dispatch;
  unsigned int references;
  unsigned int count;
  BoneRecord *bones;
};
struct SkinWriteContext {
  const NiPoint3A **scales;
  unsigned int *boneIndex;
  BoneData *skin;
  float **output;
  unsigned int *outputOffset;
};

inline void WriteSkinBone(SkinWriteContext *context,
                          const BoneTransform *const &bone) {
  if (bone) {
    __m128 scale = _mm_setzero_ps();
    if (*context->scales) {
      const NiPoint3A &s = (*context->scales)[*context->boneIndex];
      float values[4] = {s.x, s.y, s.z, 0.0f};
      scale = _mm_loadu_ps(values);
    }
    __m128 uniform = _mm_set1_ps(bone->matrix.row[3].m128_f32[3]);
    __m128 active =
        _mm_cmplt_ps(xmm_3f0000003f0000003f0000003f000000, _mm_shuffle_ps(scale, scale, 0));
    __m128 factor = _mm_or_ps(_mm_and_ps(active, _mm_mul_ps(uniform, scale)),
                              _mm_andnot_ps(active, uniform));
    factor = permuteLanes<0, 1, 2, 7>(factor, x0y0z0w1C_BSGraphicsUtility, DirectX_Internal_PermuteHelper_228_0_0_0_1_Permute_selectMask);
    MatrixRows local = bone->asMatrix().transpose();
    MatrixRows bind = context->skin->bones[*context->boneIndex]
                          .transform.asMatrix()
                          .transpose();
    local.row[0] = _mm_mul_ps(local.row[0], factor);
    local.row[1] = _mm_mul_ps(local.row[1], factor);
    local.row[2] = _mm_mul_ps(local.row[2], factor);
    MatrixRows result = local.compose(bind);
    _mm_store_ps(*context->output + *context->outputOffset, result.row[0]);
    _mm_store_ps(*context->output + (*context->outputOffset + 4),
                 result.row[1]);
    _mm_store_ps(*context->output + (*context->outputOffset + 8),
                 result.row[2]);
  }
  ++*context->boneIndex;
  *context->outputOffset += 12;
}

struct BoneIterator {
  const BoneTransform *const *current;
  BoneIterator() {}
  const BoneTransform *const &operator*() const { return *current; }
  bool operator!=(const BoneIterator &other) const {
    return current != other.current;
  }
  BoneIterator &operator++() {
    ++current;
    return *this;
  }
};
struct BoneArray {
  BoneIterator BSTArray_NiTransform_BSTArrayHeapAllocator_begin() const;
  BoneIterator BSTArray_NiTransform_BSTArrayHeapAllocator_end() const;
};

unsigned BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069(const BoneArray *bones, SkinWriteContext &functor) {
  const BoneArray *array = bones;
  BoneIterator first = array->BSTArray_NiTransform_BSTArrayHeapAllocator_begin();
  BoneIterator last = array->BSTArray_NiTransform_BSTArrayHeapAllocator_end();
  BoneIterator cur = first;
  BoneIterator stop = last;
  for (; cur != stop; ++cur) {
    const BoneTransform *const &bone = *cur;
    WriteSkinBone(&functor, bone);
  }
  return BSContainer::Continue;
}
}   // namespace ns_BSTArray_NiTransform_BSTArrayHeapAllocator_ForEach_lambda_35d00069

// @f4 0x141d2eae0  gamebryo/corelibs/nimain/NiObjectNET.inl:51
namespace ns_NiObjectNET_ForEachExtraData_lambda_4d91f0af {
// ForEachExtraData: hands each extra data of an object to a visitor that adds it to a target object
// (NiObjectNET_AddExtraData, NiObjectNET::Internal_AddExtraData per F4SE 0.6.23 NiObjects.h) and answers 1 (go on). The count
// and each entry are read under the extra-data container's read lock (an object without a container has none).
// Class names from RTTI; the container (CommonLibF4 NiObjectNET.h names it NiExtraDataContainer; its entries laid out
// as include/BSTArray.h, the lock at +0x18) and the visitor are private stand-ins; the lock scope after CommonLibF4
// BSLock.h (BSAutoReadLock).


void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};


struct NiExtraDataContainer
{
    // The number of entries, read under the lock.
    uint32_t Count()
    {
        BSAutoReadLock lock(&unknown018);
        return base.size;
    }

    // The entry at an index, read under the lock.
    NiExtraData* At(uint16_t index)
    {
        BSAutoReadLock lock(&unknown018);
        return static_cast<NiExtraData**>(allocator.data)[index];
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint8_t unknown014[0x4];
    BSReadWriteLock unknown018;
};

class NiObjectNET;

class ExtraDataAdder
{
public:
    uint32_t operator()(NiExtraData* data) const;

    NiObjectNET*& target;
};

// src: RTTI (class name); the container pointer at +0x20 after CommonLibF4 NiObjectNET.h
class NiObjectNET
{
public:
    void NiObjectNET_AddExtraData(NiExtraData* data);   // NiObjectNET::Internal_AddExtraData (src: F4SE 0.6.23 NiObjects.h)

    uint32_t ForEachExtraData(const ExtraDataAdder& visitor) const;

    uint16_t GetExtraDataCount() const
    {
        NiExtraDataContainer* container = extra;
        if (!container)
            return 0;
        return static_cast<uint16_t>(container->Count());
    }

    NiExtraData* GetExtraDataAt(uint16_t index) const
    {
        NiExtraDataContainer* container = extra;
        if (!container)
            return 0;
        return container->At(index);
    }

    uint8_t unknown000[0x20];
    NiExtraDataContainer* extra;   // 20
};

inline uint32_t ExtraDataAdder::operator()(NiExtraData* data) const
{
    target->NiObjectNET_AddExtraData(data);
    return 1;
}

uint32_t NiObjectNET::ForEachExtraData(const ExtraDataAdder& aFunctor) const
{
    for (uint16_t i = 0; i < GetExtraDataCount(); ++i)
    {
        NiExtraData* data = GetExtraDataAt(i);
        if (data)
            aFunctor(data);
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiObjectNET_ForEachExtraData_lambda_4d91f0af

// @f4 0x141d2eb90  gamebryo/corelibs/nimain/NiObjectNET.inl:51
namespace ns_NiObjectNET_ForEachExtraData_lambda_8494ca67 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the read side of a lock until Leave.
struct ReadLockScope {
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Item;

struct NiExtraDataContainer {
    Item** ExtraA_pBuffer;
    uint8_t unk08[0x8];
    uint32_t ExtraA_iSize;
    uint8_t unk14[0x4];
    BSSpinLock lock;

    uint32_t GetCount()
    {
        ReadLockScope scope;
        scope.Enter(lock);
        uint32_t result = ExtraA_iSize;
        scope.Leave();
        return result;
    }

    Item* GetAt(uint16_t index)
    {
        ReadLockScope scope;
        scope.Enter(lock);
        Item* item = ExtraA_pBuffer[index];
        scope.Leave();
        return item;
    }
};

struct NiObjectNET {
    uint8_t unk00[0x20];
    NiExtraDataContainer* list;

    uint32_t GetItemCount() { return list ? list->GetCount() : 0; }
    Item* GetItem(uint16_t index) { return list ? list->GetAt(index) : nullptr; }
    uint32_t ForEachExtraData(Sink*** sink);
};

void NiObjectNET_AddExtraData(Sink* sink, Item* item);

// Hands every item in the owner's list to the sink.
uint32_t NiObjectNET::ForEachExtraData(Sink*** aFunctor)
{
    for (uint16_t i = 0; i < static_cast<uint16_t>(GetItemCount()); ++i) {
        Item* item = GetItem(i);
        if (item)
            NiObjectNET_AddExtraData(**aFunctor, item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiObjectNET_ForEachExtraData_lambda_8494ca67

// @f4 0x141d2ec40  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_18debf14 {
struct Sub {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void Apply(uint32_t arg);
};

struct NiNode;
struct NiObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual Sub* GetSub();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual NiObject* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(NiObject* g) const {
        Sub* s = g->GetSub();
        if (s) {
            s->Apply(0);
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x141d2ec40
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        NiObject* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_18debf14

// @f4 0x141d2edd0  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9468df09 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSGraphicsUtility_lambda_9468df09_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_9468df09(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSGraphicsUtility_lambda_9468df09_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_9468df09(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9468df09

// @f4 0x141d2ee90  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fc0c40fc {
extern "C" void** BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(void* arr);

struct BSGeometry {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void UpdatePropertyControllers();
    virtual void GetSegmentData();
    virtual void SetSegmentData();
    virtual void GetCustomIndexBuffer();
    virtual void* Check();
    uint8_t pad08[0x100];
    uint8_t flags;
};

struct NiNode;
struct NiObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSGeometry* GetSub();
};
struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual NiObject* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* arr;
    uint32_t operator()(NiObject* g) const {
        BSGeometry* s = g->GetSub();
        if (s && !s->Check() && (s->flags & 1) == 0) {
            void** slot = BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(arr);
            if (slot) {
                *slot = s;
            }
        }
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x141d2ee90
uint32_t Traverse(NiAVObject* apAVObject, Functor& visitor) {
    uint32_t res = 0;
    if (apAVObject) {
        NiObject* geom = apAVObject->IsGeometry();
        if (geom) {
            res = visitor(geom);
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, visitor);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fc0c40fc

// @f4 0x141d2f000  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTriShape_ctor_BSGraphicsUtility {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSTriShape_ctor_BSGraphicsUtility(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSTriShape_ctor_BSGraphicsUtility

// @f4 0x141d2f030  bscore/bsstring.h:957
namespace ns_BSStaticStringT_10_ctor {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void BSStringT_char_10_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStaticStringT_10_ctor(Object* apThis, unsigned __int64 apString)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSStringT_char_10_FixedLengthMemoryManagementPol_Set(apThis, apString, 0);
	return apThis;
}
}   // namespace ns_BSStaticStringT_10_ctor

// @f4 0x141d2f060  bscore/bsstring.h:957
namespace ns_BSStaticStringT_128_ctor {
uint64_t BSStringT_char_128_FixedLengthMemoryManagementPol_Set(uint64_t, uint64_t, uint32_t);

uint64_t BSStaticStringT_128_ctor(uint64_t self, uint64_t apString)
{
    *reinterpret_cast<uint64_t*>(self + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(self + 0x88) = 0;
    BSStringT_char_128_FixedLengthMemoryManagementPol_Set(self, apString, 0);
    return self;
}
}   // namespace ns_BSStaticStringT_128_ctor

// @f4 0x141d2f090  bscore/bsstring.h:649
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_ctor {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

void BSStringT_char_10_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_char_10_FixedLengthMemoryManagementPol_ctor(Object* apThis, unsigned __int64 apString)
{
	apThis->u10 = 0;
	apThis->u18 = 0;
	BSStringT_char_10_FixedLengthMemoryManagementPol_Set(apThis, apString, 0);
	return apThis;
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_ctor

// @f4 0x141d2f0c0  bscore/bsstring.h:649
namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_ctor {
struct Object;

struct Object
{
	char pad00[0x80];
	unsigned __int64 u80;
	unsigned int u88;
};

void BSStringT_char_128_FixedLengthMemoryManagementPol_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_char_128_FixedLengthMemoryManagementPol_ctor(Object* apThis, unsigned __int64 apString)
{
	apThis->u80 = 0;
	apThis->u88 = 0;
	BSStringT_char_128_FixedLengthMemoryManagementPol_Set(apThis, apString, 0);
	return apThis;
}
}   // namespace ns_BSStringT_char_128_FixedLengthMemoryManagementPol_ctor

// @f4 0x141d2f0f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_BSGraphicsUtility {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_BSGraphicsUtility(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_ctor_BSGraphicsUtility

// @f4 0x141d2f120  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x141d2f1e0  gamebryo/corelibs/nimain/NiBinaryExtraData.inl:25
namespace ns_NiBinaryExtraData_ctor_uint {
struct NiBinaryExtraData;

struct NiBinaryExtraData
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 m_pcBinaryData;
	unsigned int m_uiSize;
};

extern void* NiBinaryExtraData_vftable[];
void NiExtraData_ctor();

NiBinaryExtraData* NiBinaryExtraData_ctor_uint(NiBinaryExtraData* apThis, unsigned int uiSize, unsigned __int64 pcBinaryData)
{
	NiExtraData_ctor();
	apThis->m_uiSize = (unsigned int)uiSize;
	apThis->pVtable = NiBinaryExtraData_vftable;
	apThis->m_pcBinaryData = pcBinaryData;
	return apThis;
}
}   // namespace ns_NiBinaryExtraData_ctor_uint

// @f4 0x141d2f2a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor {

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase();
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void* storage) const;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    unsigned int count;

    void FreeFrontPage(Page* page, Page* next)
    {
        if (page == tail) {
            write = 0;
            read = 0;
            tailLink = &head;
            tail = 0;
        } else {
            read = next->items;
        }
        this->Deallocate(page);
        head = next;
    }

public:
    ~BSTObjectArena();
};

// src: PC_PDB_2019 0x141d2f2a0
template <>
BSTObjectArena<BSTriShape*, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    while (count) {
        ++read;
        Page* page = head;
        Page** endLink = &page->next;
        if (read >= reinterpret_cast<BSTriShape**>(endLink))
            FreeFrontPage(page, *endLink);
        --count;
    }
    while (head) {
        Page* next = head->next;
        FreeFrontPage(head, next);
    }
    tailLink = &head;
    tail = 0;
    write = 0;
    read = 0;
    while (freePages) {
        Page* next = freePages->next;
        this->Deallocate(freePages);
        freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141d2f3c0  gamebryo/corelibs/nimain/nismartpointer.h:119
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void NiPointer_BSEyeCenterExtraData_dtor(RefCounted** apObject)
{
	RefCounted* pObject = *apObject;
	if (pObject && _InterlockedDecrement(&pObject->iRefCount) == 0)
		pObject->DeleteThis();
}

// @f4 0x141d2f560  bscore/bsstring.h:978
namespace ns_BSStaticStringT_128_operator_add_assign {
void BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(void* apThis);

void* BSStaticStringT_128_operator_add_assign(void* apThis)
{
	BSStringT_char_128_FixedLengthMemoryManagementPol_operator_add_assign(apThis);
	return apThis;
}
}   // namespace ns_BSStaticStringT_128_operator_add_assign

// @f4 0x141d2f580  bscore/bsstring.h:869
extern "C" {
bool __fastcall BSStringT_char_128_FixedLengthMemoryManagementPol_Set(void* self, const char* str, size_t minSize);
}

struct LocalBSStringT {
    uint8_t kBuf[0x80];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    LocalBSStringT& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x141d2f580
LocalBSStringT& LocalBSStringT::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_char_128_FixedLengthMemoryManagementPol_Set(this, apStr, 0);
        }
    }
    return *this;
}

// @f4 0x141d2f720  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Add_BSGraphicsUtility {
// src: PDB 1.10.155

class BSTriShape;

extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSScrapArrayAllocator* allocator;
    __forceinline LocalFunctor(BSScrapArrayAllocator* a) : vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
};

template <>
uint32_t BSTArray<BSTriShape*, BSScrapArrayAllocator>::Add(BSTriShape* const& aValue) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(BSTriShape*));
    }
    if (idx != 0xffffffffu) {
        ::new (static_cast<BSTriShape**>(data) + idx) BSTriShape*(aValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_BSTriShape_BSScrapArrayAllocator_Add_BSGraphicsUtility

// @f4 0x141d2f790  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Add {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Add(TargetObject* object, SourceObject* arElem)
{
    DestinationObject* result = BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(object, arElem);
    if (result != NULL)
        result->unknown000 = arElem->unknown000;
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141d2fa40  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x141d2fab0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141d2fc00  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront(bool abFreeMemory)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x141d2fec0  bsgraphics/BSGraphicsUtility.cpp:1780
extern const __m128 DirectX_g_XMMask3;

inline __m128 cross3(__m128 lhs, __m128 rhs)
{
    __m128 lhsYZX = _mm_shuffle_ps(lhs, lhs, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsZXY = _mm_shuffle_ps(rhs, rhs, _MM_SHUFFLE(3, 1, 0, 2));
    __m128 first = _mm_mul_ps(lhsYZX, rhsZXY);
    __m128 lhsZXY = _mm_shuffle_ps(lhsYZX, lhsYZX, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 rhsYZX = _mm_shuffle_ps(rhsZXY, rhsZXY, _MM_SHUFFLE(3, 1, 0, 2));
    return _mm_and_ps(_mm_sub_ps(first, _mm_mul_ps(lhsZXY, rhsYZX)), DirectX_g_XMMask3);
}

inline __m128 dot3(__m128 a, __m128 b)
{
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    product = _mm_add_ss(product, yz);
    return _mm_shuffle_ps(product, product, 0);
}

inline bool firstLaneSet(__m128 mask)
{
    return _mm_cvtsi128_si32(_mm_castps_si128(mask)) != 0;
}

inline __m128 either(__m128 a, __m128 b)
{
    return _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(a), _mm_castps_si128(b)));
}

// src: reasoned from the ray, triangle, barycentric coordinates and hit point
bool BSGraphics_Utility_IntersectTriangle(const __m128& origin, const __m128& direction,
                          const __m128& vV1, const __m128& vV2, const __m128& vV3,
                          bool cullBackFaces, __m128& hit, float& distance,
                          float& baryU, float& baryV)
{
    __m128 edge1 = _mm_sub_ps(vV2, vV1);
    __m128 edge2 = _mm_sub_ps(vV3, vV1);
    __m128 p = cross3(direction, edge2);
    __m128 det = dot3(edge1, p);
    __m128 zero = _mm_setzero_ps();
    __m128 u, v, t;
    if (_mm_cvtss_f32(det) >= 0.00001f) {
        __m128 s = _mm_sub_ps(origin, vV1);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmplt_ps(u, zero), _mm_cmplt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmplt_ps(v, zero), _mm_cmpgt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmplt_ps(t, zero)))
            return false;
    } else if (!(_mm_cvtss_f32(det) > -0.00001f) && !cullBackFaces) {
        __m128 s = _mm_sub_ps(origin, vV1);
        u = dot3(s, p);
        if (firstLaneSet(either(_mm_cmpgt_ps(u, zero), _mm_cmpgt_ps(det, u))))
            return false;
        __m128 q = cross3(s, edge1);
        v = dot3(direction, q);
        if (firstLaneSet(either(_mm_cmpgt_ps(v, zero), _mm_cmplt_ps(_mm_add_ps(u, v), det))))
            return false;
        t = dot3(edge2, q);
        if (firstLaneSet(_mm_cmpgt_ps(t, zero)))
            return false;
    } else {
        return false;
    }
    __m128 inverse = _mm_div_ps(_mm_set1_ps(1.0f), det);
    t = _mm_mul_ps(t, inverse);
    baryU = _mm_cvtss_f32(_mm_mul_ps(u, inverse));
    baryV = _mm_cvtss_f32(_mm_mul_ps(v, inverse));
    distance = _mm_cvtss_f32(t);
    hit = _mm_add_ps(_mm_mul_ps(direction, _mm_shuffle_ps(t, t, 0)), origin);
    return true;
}

// @f4 0x141d30380  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x141d30400  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141d30490  bscore/bsstring.h:717
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_Set {
struct StaticString {
    char buf[0xa];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool StaticString::Set(const char* apString, size_t auiMaxLen) {
    size_t slen = apString ? strlen(apString) : 0;
    if (!auiMaxLen) {
        auiMaxLen = slen + 1;
    } else {
        ++auiMaxLen;
    }
    if (auiMaxLen > cap) {
        data = buf;
        cap = 0xa;
        if (auiMaxLen > 0xa) {
            auiMaxLen = 0xa;
        }
    }
    if (auiMaxLen <= slen) {
        slen = auiMaxLen - 1;
    }
    if (data) {
        if (apString) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (apString + slen > data && data + copyCap > apString) {
                    memmove_s(data, copyCap, apString, slen);
                } else {
                    memcpy_s(data, copyCap, apString, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (auiMaxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_Set

// @f4 0x141d30590  gamebryo/corelibs/nimain/BSSkinInstance.h:90
namespace ns_BSSkin_BoneData_Set {
// The engine's four-float vector, one rotation matrix row.  src: PDB 1.10.155
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};


class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiBound& operator=(const NiBound& src)
    {
        SetCenterAndRadius(src.m_kCenter, src.m_fRadius);
        return *this;
    }

    void SetCenterAndRadius(const NiPoint3& kCenter, float fRadius)
    {
        m_kCenter = kCenter;
        m_fRadius = fRadius;
    }

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PC_PDB_2019
namespace BSSkin
{
    // One bone's bounding sphere and world transform, 0x50 bytes.
    struct BoundTransform
    {
        NiBound Bound;
        NiTransform Transform;
    };

    // The element list of the bone data, in the layout of BSTArray's aligned allocator.
    class BoundTransformArray
    {
    public:
        BoundTransform& operator[](unsigned int auiIndex) { return data[auiIndex]; }

        BoundTransform* data;
        unsigned int capacity;
        unsigned int size;
    };

    class BoneData : public NiObject
    {
    public:
        void Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans);

        BoundTransformArray DataA;
    };
}

// src: PC_PDB_2019 0x141d30590
void BSSkin::BoneData::Set(unsigned int auiIndex, const NiBound& arBound, const NiTransform& arTrans)
{
    BoundTransform* pData = DataA.data;

    DataA[auiIndex].Bound = arBound;
    pData[auiIndex].Transform = arTrans;
}
}   // namespace ns_BSSkin_BoneData_Set

// @f4 0x141d30680  gamebryo/corelibs/nimain/BSSkinInstance.h:181
namespace ns_BSSkin_Instance_SetBoneMatrixCache {
struct Instance;

struct Instance
{
	char pad00[0xa0];
	unsigned __int64 pvBoneMatrices;
	char pada8[0x10];
	unsigned int uiAllocatedSize;
    void SetBoneMatrixCache(unsigned __int64 auiArg1, unsigned int auiArg2);
};

void Instance::SetBoneMatrixCache(unsigned __int64 apvMatrices, unsigned int auiAllocatedSize)
{
	pvBoneMatrices = apvMatrices;
	uiAllocatedSize = (unsigned int)auiAllocatedSize;
}
}   // namespace ns_BSSkin_Instance_SetBoneMatrixCache

// @f4 0x141d30690  gamebryo/corelibs/nimain/BSSkinInstance.h:187
namespace ns_BSSkin_Instance_SetBoneMatrixInfo {
struct Instance;

struct Instance
{
	char pad00[0xb0];
	unsigned int uiNumMatrices;
	unsigned int uiNumRegisters;
    void SetBoneMatrixInfo(unsigned int auiArg1, unsigned int auiArg2);
};

void Instance::SetBoneMatrixInfo(unsigned int auiNumMatrices, unsigned int auiNumRegisters)
{
	uiNumMatrices = (unsigned int)auiNumMatrices;
	uiNumRegisters = (unsigned int)auiNumRegisters;
}
}   // namespace ns_BSSkin_Instance_SetBoneMatrixInfo

// @f4 0x141d306a0  gamebryo/corelibs/nimain/BSSkinInstance.h:165
namespace ns_BSSkin_Instance_SetFrameID {
struct Instance {
    char m_pad[0xbc];
    int uiFrameID;
    void SetFrameID(unsigned int v);
};

void Instance::SetFrameID(unsigned int auiID) { uiFrameID = auiID; }
}   // namespace ns_BSSkin_Instance_SetFrameID

// @f4 0x141d306b0  bscore/bsstring.h:597
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetLength {
struct Object {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the width, capped at 0xffff. Name unknown.
void BSStringT_char_10_FixedLengthMemoryManagementPol_SetLength(Object* object, unsigned long long auiLen)
{
    object->width = (unsigned short)(auiLen <= 0xffff ? auiLen : 0xffff);
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetLength

// @f4 0x141d306d0  bscore/bsstring.h:600
namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetMaxLength {
struct Object {
    char unk00[0x18];
    unsigned short width;   // 18
    unsigned short height;  // 1a
};

// src: reasoned; stores the height, capped at 0xffff. Name unknown.
void BSStringT_char_10_FixedLengthMemoryManagementPol_SetMaxLength(Object* object, unsigned long long auiLen)
{
    object->height = (unsigned short)(auiLen <= 0xffff ? auiLen : 0xffff);
}
}   // namespace ns_BSStringT_char_10_FixedLengthMemoryManagementPol_SetMaxLength

// @f4 0x141d306f0  gamebryo/corelibs/nimain/BSSkinInstance.h:184
namespace ns_BSSkin_Instance_SetPreviousBoneMatrixCache {
struct Instance {
    char m_pad_0x0[0xa8];
    void* pvPrevBoneMatrices;
    void SetPreviousBoneMatrixCache(void* v);
};

void Instance::SetPreviousBoneMatrixCache(void* apvMatrices) { pvPrevBoneMatrices = apvMatrices; }
}   // namespace ns_BSSkin_Instance_SetPreviousBoneMatrixCache

// @f4 0x141d30700  gamebryo/corelibs/nicollision/NiPick.inl:274
namespace ns_NiPick_Record_SetTexture {

struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t m_intersect_x;
    uint32_t m_intersect_y;
    uint32_t m_intersect_z;
    uint32_t m_normal_x;
    uint32_t m_normal_y;
    uint32_t m_normal_z;
    uint32_t m_fDistance;
    NiPoint2 m_texture;

    void NiPick_Record_SetTexture(const NiPoint2& value);
};

static_assert(offsetof(Record, m_texture) == 0x24, "pair sits at 0x24");

// Stores the pointed-to pair into the field at 0x24.
void Record::NiPick_Record_SetTexture(const NiPoint2& texture) { m_texture = texture; }
}   // namespace ns_NiPick_Record_SetTexture

// @f4 0x141d30710  gamebryo/corelibs/nicollision/NiPick.inl:238
namespace ns_NiPick_Record_SetTriangleIndex {
// Stand-in for the object whose 0x38 member this unit writes.
class Record
{
public:
    int unk00;
    int unk04;
    int m_intersect_x;
    int m_intersect_y;
    int m_intersect_z;
    int m_normal_x;
    int m_normal_y;
    int m_normal_z;
    int m_fDistance;
    int m_texture_x;
    int m_texture_y;
    int unk2c;
    int unk30;
    int unk34;
    uint16_t m_usTriangleIndex;

    void NiPick_Record_SetTriangleIndex(uint16_t value);
};

static_assert(offsetof(Record, m_usTriangleIndex) == 0x38, "");

// Stores a 16-bit value into the member at offset 0x38.
void Record::NiPick_Record_SetTriangleIndex(uint16_t usIndex)
{
    m_usTriangleIndex = usIndex;
}
}   // namespace ns_NiPick_Record_SetTriangleIndex

// @f4 0x141d30720  gamebryo/corelibs/nimain/NiBinaryExtraData.inl:44
// Stores a 32-bit value at offset 0x20 and a 64-bit value at offset 0x18 of the object.
void NiBinaryExtraData_SetValue(char *obj, int a, void *b)
{
    *(int *)&((fields::NiBinaryExtraData *)obj)->m_uiSize = a;
    *(void * *)&((fields::NiBinaryExtraData *)obj)->m_pcBinaryData = b;
}

// @f4 0x141d30730  WindowsKits/8.0/include/um/directxmathconvert.inl:548
namespace ns_DirectX_XMLoadFloat3A {
extern const __m128 DirectX_g_XMMask3;

// src: reasoned; the vector with the global lane mask applied (an absolute value). Name unknown.
__m128 DirectX_XMLoadFloat3A(const __m128* pSource)
{
    return _mm_and_ps(*pSource, DirectX_g_XMMask3);
}
}   // namespace ns_DirectX_XMLoadFloat3A

// @f4 0x141d30740  WindowsKits/8.0/include/um/directxpackedvector.inl:214
float DirectX_PackedVector_XMConvertHalfToFloat(uint16_t half); // half to float

// Two packed halves.
struct Half2
{
    uint16_t x;
    uint16_t y;
};

// Expands to a vector (x, y, 0, 0).
__m128 DirectX_PackedVector_XMLoadHalf2(const Half2* value)
{
    union
    {
        __m128 m;
        struct
        {
            float    x;
            float    y;
            uint64_t zw;
        } f;
    } result;
    result.f.x = DirectX_PackedVector_XMConvertHalfToFloat(value->x);
    result.f.y = DirectX_PackedVector_XMConvertHalfToFloat(value->y);
    result.f.zw = 0;
    return result.m;
}

// @f4 0x141d307f0  WindowsKits/8.0/include/um/directxmathmisc.inl:732
namespace ns_DirectX_XMQuaternionRotationAxis {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMQNaN;

namespace DirectX
{
    __m128 XMQuaternionRotationNormal(const __m128& NormalAxis, float Angle);
}

__m128 DirectX_XMQuaternionRotationAxis(const __m128& Axis, float Angle)
{
    __m128 Normal = Axis;
    __m128 squared = _mm_mul_ps(Normal, Normal);
    __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
    squared = _mm_add_ss(squared, shuffled);
    shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
    squared = _mm_add_ss(squared, shuffled);
    squared = _mm_shuffle_ps(squared, squared, 0x00);
    __m128 length = _mm_sqrt_ps(squared);
    __m128 mask = _mm_cmpneq_ps(DirectX_g_XMInfinity, squared);
    Normal = _mm_div_ps(Normal, length);
    Normal = _mm_and_ps(Normal, _mm_cmpneq_ps(length, _mm_setzero_ps()));
    Normal = _mm_and_ps(Normal, mask);
    Normal = _mm_or_ps(Normal, _mm_andnot_ps(mask, DirectX_g_XMQNaN));
    return DirectX::XMQuaternionRotationNormal(Normal, Angle);
}
}   // namespace ns_DirectX_XMQuaternionRotationAxis

// @f4 0x141d30860  WindowsKits/8.0/include/um/directxmathmisc.inl:699
namespace ns_DirectX_XMQuaternionRotationNormal {
extern "C" {
    extern const __m128 DirectX_g_XMIdentityR3;
    extern const __m128 DirectX_g_XMOne;
    extern const __m128 DirectX_g_XMMask3;
    extern const __m128 DirectX_g_XMMaskW;
    extern const __m128 DirectX_g_XMNegativeOne;
    extern const __m128 DirectX_g_XMNegativeZero;
    extern const __m128 DirectX_g_XMPi;
    extern const __m128 DirectX_g_XMTwoPi;
    extern const __m128 DirectX_g_XMHalfPi;
    extern const __m128 DirectX_g_XMReciprocalTwoPi;
    extern const __m128 DirectX_g_XMSinCoefficients0;
    extern const __m128 DirectX_g_XMSinCoefficients1;
    extern const __m128 DirectX_g_XMCosCoefficients0;
    extern const __m128 DirectX_g_XMCosCoefficients1;
    extern const __m128i DirectX_g_XMNoFraction;
    extern const __m128i DirectX_g_XMAbsMask;
}

namespace DirectX
{
    inline __m128 LoadConstF(const __m128& c) { return c; }
    inline __m128i LoadConstI(const __m128i& c) { return c; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), LoadConstI(DirectX_g_XMAbsMask));
        vTest = _mm_cmplt_epi32(vTest, LoadConstI(DirectX_g_XMNoFraction));
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, LoadConstF(DirectX_g_XMReciprocalTwoPi));
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, LoadConstF(DirectX_g_XMTwoPi));
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    inline void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, LoadConstF(DirectX_g_XMNegativeZero));
        __m128 c = _mm_or_ps(LoadConstF(DirectX_g_XMPi), sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, LoadConstF(DirectX_g_XMHalfPi));
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadConstF(DirectX_g_XMOne));
        select1 = _mm_andnot_ps(comp, LoadConstF(DirectX_g_XMNegativeOne));
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = LoadConstF(DirectX_g_XMSinCoefficients1);
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = LoadConstF(DirectX_g_XMSinCoefficients0);
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DirectX_g_XMOne));
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = LoadConstF(DirectX_g_XMCosCoefficients1);
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = LoadConstF(DirectX_g_XMCosCoefficients0);
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadConstF(DirectX_g_XMOne));
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }

    // src: PC_PDB_2019 0x141d30860
    __m128 XMQuaternionRotationNormal(__m128 const& NormalAxis, float Angle)
    {
        __m128 N = _mm_and_ps(NormalAxis, LoadConstF(DirectX_g_XMMask3));
        N = _mm_or_ps(N, LoadConstF(DirectX_g_XMIdentityR3));
        __m128 Scale = _mm_set_ps1(0.5f * Angle);
        __m128 vSine;
        __m128 vCosine;
        XMVectorSinCos(&vSine, &vCosine, Scale);
        Scale = _mm_and_ps(vSine, LoadConstF(DirectX_g_XMMask3));
        vCosine = _mm_and_ps(vCosine, LoadConstF(DirectX_g_XMMaskW));
        Scale = _mm_or_ps(Scale, vCosine);
        N = _mm_mul_ps(N, Scale);
        return N;
    }
}
}   // namespace ns_DirectX_XMQuaternionRotationNormal

// @f4 0x141d30a10  WindowsKits/8.0/include/um/directxmathvector.inl:8408
namespace ns_DirectX_XMVector3Rotate {
extern const __m128 DirectX_g_XMSelect1110;
extern const __m128 DirectX_XMQuaternionMultiply_ControlWZYX;
extern const __m128 DirectX_XMQuaternionMultiply_ControlZWXY;
extern const __m128 DirectX_XMQuaternionMultiply_ControlYXWZ;
extern const __m128 DirectX_XMQuaternionConjugate_NegativeOne3;

// src: PC_PDB_2019 0x141d30a10
namespace DirectX
{
__m128 XMVector3Rotate(__m128 const& V, __m128 const& RotationQuaternion)
{
    __m128 control = DirectX_g_XMSelect1110;
    __m128 A = _mm_or_ps(_mm_andnot_ps(control, control), _mm_and_ps(_mm_load_ps((const float*)&V), control));
    __m128 Q = _mm_mul_ps(RotationQuaternion, DirectX_XMQuaternionConjugate_NegativeOne3);

    __m128 Q2X = A;
    __m128 Q2Y = A;
    __m128 Q2Z = A;
    __m128 vResult = A;
    vResult = _mm_shuffle_ps(vResult, vResult, 0xff);
    Q2X = _mm_shuffle_ps(Q2X, Q2X, 0x00);
    Q2Y = _mm_shuffle_ps(Q2Y, Q2Y, 0x55);
    Q2Z = _mm_shuffle_ps(Q2Z, Q2Z, 0xaa);
    vResult = _mm_mul_ps(vResult, Q);
    __m128 Q1Shuffle = Q;
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2X = _mm_mul_ps(Q2X, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0xb1);
    Q2X = _mm_mul_ps(Q2X, DirectX_XMQuaternionMultiply_ControlWZYX);
    vResult = _mm_add_ps(Q2X, vResult);
    Q2Y = _mm_mul_ps(Q2Y, Q1Shuffle);
    Q1Shuffle = _mm_shuffle_ps(Q1Shuffle, Q1Shuffle, 0x1b);
    Q2Y = _mm_mul_ps(Q2Y, DirectX_XMQuaternionMultiply_ControlZWXY);
    Q2Z = _mm_mul_ps(Q2Z, Q1Shuffle);
    Q2Z = _mm_mul_ps(Q2Z, DirectX_XMQuaternionMultiply_ControlYXWZ);
    Q2Y = _mm_add_ps(Q2Z, Q2Y);
    vResult = _mm_add_ps(vResult, Q2Y);

    __m128 Q2Xa = RotationQuaternion;
    __m128 Q2Ya = RotationQuaternion;
    __m128 Q2Za = RotationQuaternion;
    __m128 vResultA = RotationQuaternion;
    vResultA = _mm_shuffle_ps(vResultA, vResultA, 0xff);
    Q2Xa = _mm_shuffle_ps(Q2Xa, Q2Xa, 0x00);
    Q2Ya = _mm_shuffle_ps(Q2Ya, Q2Ya, 0x55);
    Q2Za = _mm_shuffle_ps(Q2Za, Q2Za, 0xaa);
    vResultA = _mm_mul_ps(vResultA, vResult);
    __m128 Q1ShuffleA = vResult;
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Xa = _mm_mul_ps(Q2Xa, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0xb1);
    Q2Xa = _mm_mul_ps(Q2Xa, DirectX_XMQuaternionMultiply_ControlWZYX);
    vResultA = _mm_add_ps(Q2Xa, vResultA);
    Q2Ya = _mm_mul_ps(Q2Ya, Q1ShuffleA);
    Q1ShuffleA = _mm_shuffle_ps(Q1ShuffleA, Q1ShuffleA, 0x1b);
    Q2Ya = _mm_mul_ps(Q2Ya, DirectX_XMQuaternionMultiply_ControlZWXY);
    Q2Za = _mm_mul_ps(Q2Za, Q1ShuffleA);
    Q2Za = _mm_mul_ps(Q2Za, DirectX_XMQuaternionMultiply_ControlYXWZ);
    Q2Ya = _mm_add_ps(Q2Za, Q2Ya);
    return _mm_add_ps(vResultA, Q2Ya);
}
}
}   // namespace ns_DirectX_XMVector3Rotate

// @f4 0x141d30ba0  WindowsKits/8.0/include/um/directxmathvector.inl:3626
namespace ns_DirectX_XMVectorSinCos {
extern "C" {
    extern const __m128 DirectX_g_XMOne;
    extern const __m128 DirectX_g_XMNegativeOne;
    extern const __m128 DirectX_g_XMNegativeZero;
    extern const __m128 DirectX_g_XMPi;
    extern const __m128 DirectX_g_XMTwoPi;
    extern const __m128 DirectX_g_XMHalfPi;
    extern const __m128 DirectX_g_XMReciprocalTwoPi;
    extern const __m128 DirectX_g_XMSinCoefficients0;
    extern const __m128 DirectX_g_XMSinCoefficients1;
    extern const __m128 DirectX_g_XMCosCoefficients0;
    extern const __m128 DirectX_g_XMCosCoefficients1;
    extern const __m128i DirectX_g_XMNoFraction;
    extern const __m128i DirectX_g_XMAbsMask;
}

namespace DirectX
{
    inline __m128 LoadXMOne() { return DirectX_g_XMOne; }
    inline __m128 LoadXMNegativeOne() { return DirectX_g_XMNegativeOne; }

    inline __m128 XMVectorRound(const __m128& V)
    {
        __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DirectX_g_XMAbsMask);
        vTest = _mm_cmplt_epi32(vTest, DirectX_g_XMNoFraction);
        __m128i vInt = _mm_cvtps_epi32(V);
        __m128 vResult = _mm_cvtepi32_ps(vInt);
        vResult = _mm_and_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
        vResult = _mm_or_ps(vResult, reinterpret_cast<const __m128*>(&vTest)[0]);
        return vResult;
    }

    inline __m128 XMVectorModAngles(const __m128& Angles)
    {
        __m128 vResult = _mm_mul_ps(Angles, DirectX_g_XMReciprocalTwoPi);
        vResult = XMVectorRound(vResult);
        vResult = _mm_mul_ps(vResult, DirectX_g_XMTwoPi);
        vResult = _mm_sub_ps(Angles, vResult);
        return vResult;
    }

    // src: PC_PDB_2019 0x141d30ba0
    void XMVectorSinCos(__m128* pSin, __m128* pCos, __m128 const& V)
    {
        __m128 x = XMVectorModAngles(V);

        __m128 sign = _mm_and_ps(x, DirectX_g_XMNegativeZero);
        __m128 c = _mm_or_ps(DirectX_g_XMPi, sign);
        __m128 absx = _mm_andnot_ps(sign, x);
        __m128 rflx = _mm_sub_ps(c, x);
        __m128 comp = _mm_cmple_ps(absx, DirectX_g_XMHalfPi);
        __m128 select0 = _mm_and_ps(comp, x);
        __m128 select1 = _mm_andnot_ps(comp, rflx);
        x = _mm_or_ps(select0, select1);
        select0 = _mm_and_ps(comp, LoadXMOne());
        select1 = _mm_andnot_ps(comp, LoadXMNegativeOne());
        sign = _mm_or_ps(select0, select1);

        __m128 x2 = _mm_mul_ps(x, x);

        const __m128 SC1 = DirectX_g_XMSinCoefficients1;
        __m128 vConstants = _mm_shuffle_ps(SC1, SC1, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 Result = _mm_mul_ps(vConstants, x2);

        const __m128 SC0 = DirectX_g_XMSinCoefficients0;
        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(SC0, SC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, x);
        *pSin = Result;

        const __m128 CC1 = DirectX_g_XMCosCoefficients1;
        vConstants = _mm_shuffle_ps(CC1, CC1, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_mul_ps(vConstants, x2);

        const __m128 CC0 = DirectX_g_XMCosCoefficients0;
        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(3, 3, 3, 3));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(2, 2, 2, 2));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(1, 1, 1, 1));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);

        vConstants = _mm_shuffle_ps(CC0, CC0, _MM_SHUFFLE(0, 0, 0, 0));
        Result = _mm_add_ps(Result, vConstants);
        Result = _mm_mul_ps(Result, x2);
        Result = _mm_add_ps(Result, LoadXMOne());
        Result = _mm_mul_ps(Result, sign);
        *pCos = Result;
    }
}
}   // namespace ns_DirectX_XMVectorSinCos

// @f4 0x141d30d00  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BSTriShape_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x142af6d30  bsgraphics/BSGraphicsUtility.cpp:2685
namespace ns_init_BSGraphics_Utility_CustomizationRemapExtraDataKey {
class BSFixedString;

extern BSFixedString CustomizationRemapExtraDataKey;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapDataFixedString()
{
    BSFixedString_ctor_char(&CustomizationRemapExtraDataKey, "CustomizationRemapData");
    atexit_atonexit(atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey);
}
}   // namespace ns_init_BSGraphics_Utility_CustomizationRemapExtraDataKey

// @f4 0x142af6d60  bsgraphics/BSGraphicsUtility.cpp:2686
namespace ns_init_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey {
class BSFixedString;

extern BSFixedString CustomizationRemapNewBonesExtraDataKey;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey();

// src: The initializer's string literal supplies the name.
void InitializeCustomizationRemapNewBonesDataFixedString()
{
    BSFixedString_ctor_char(&CustomizationRemapNewBonesExtraDataKey, "CustomizationRemapNewBonesData");
    atexit_atonexit(atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey);
}
}   // namespace ns_init_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey

// @f4 0x142bff6c0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomizationRemapExtraDataKey;
void BSFixedString_dtor(void *object);

void atexit_BSGraphics_Utility_CustomizationRemapExtraDataKey() { BSFixedString_dtor(&CustomizationRemapExtraDataKey); }

// @f4 0x142bff6d0
namespace ns_atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomizationRemapNewBonesExtraDataKey;
void BSFixedString_dtor(void *object);

void atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey() { BSFixedString_dtor(&CustomizationRemapNewBonesExtraDataKey); }
}   // namespace ns_atexit_BSGraphics_Utility_CustomizationRemapNewBonesExtraDataKey
