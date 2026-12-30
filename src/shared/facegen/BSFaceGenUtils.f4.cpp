// Functions of shared/facegen/BSFaceGenUtils in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiBound.h"
#include "NiPoint2.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "NiPointer_NiTexture.h"
#include <math.h>
#include <float.h>
#include <new>
#include <stdlib.h>
#include "BSFaceGenAnimationData.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include <limits.h>
#include <stdio.h>
#include <wchar.h>
#include <vector>
#include "shared/BSTIteratorBase.h"
#include "shared/NiTObjectArray.h"
#include "NiPointer.h"
#include "SEX.h"
#include "shared/BSTHashMapTraits.h"
#include "NiExtraData.h"
#include "shared/NiColorA.h"
#include "NiMatrix3.h"
#include "shared/NiColor.h"
#include "shared/ContainerObject.h"
#include "shared/FACTION_RANK.h"
#include "BSTEventSink.h"
#include "shared/BGSTypedKeywordValue.h"
#include "shared/BGSPreloadable.h"
#include "BSTSingletonSDM.h"
#include "types/NiCamera.h"
#include "types/BGSColorForm.h"
#include "types/BSGeometry.h"
#include "types/BSLight.h"
#include "types/BSShaderProperty.h"
#include "types/BGSHeadPart.h"
#include "types/BSFaceGenPendingHeadData.h"
#include "types/BSShaderMaterial.h"
#include "types/BGSMaterialSwap.h"
#include "types/BGSListForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSAttackDataMap.h"
#include "types/BGSKeyword.h"
#include "types/BGSBodyPartData.h"
#include "types/BGSMaterialType.h"
#include "types/BGSMovementType.h"
#include "types/BGSDebris.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEquipSlot.h"
#include "types/ACTOR_BASE_DATA.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPerkRankArray.h"
#include "types/BGSOverridePackCollection.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSBipedObjectForm.h"
#include "types/BGSBehaviorGraphModel.h"
#include "types/NiCollisionObject.h"
#include "NiObjectNET.h"
#include "types/BSTriShape.h"
#include "types/BSFaceGenModel.h"
#include "types/BSFaceGenModelExtraData.h"
#include "types/NiRTTI.h"
#include "types/BSFaceGenModelMeshData.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiNode.h"
#include "enums/BGSCharacterTint.h"
#include "enums/BSGraphics.h"

// @f4 0x140687b90  shared/facegen/BSFaceGenUtils.cpp:778
namespace ns_BSFaceGenUtils_LoadFaceGenGeometry {
class NiObjectNET : public NiRefObject {
public:
    void RemoveAllControllers();
    void RemoveAllExtraData();
};

class NiUpdateData {
public:
    float time;
    NiCamera* camera;
    void* context;
    unsigned int flags;
    NiUpdateData() : time(0.0f), camera(0), context(0), flags(0) {}
};

class BSGeometry;
namespace BSSkin {
class Instance {
public:
    unsigned char pad[0x48];
    BSGeometry* geometry;
};
}

class NiAVObject : public NiObjectNET {
public:
    unsigned char pad10[0x108 - 0x10];
    struct Flags {
        enum { SelectiveUpdate = 2 };
        uint64_t bits;
        void Set(uint64_t mask) { bits |= mask; }
    } flags;
    void Update(NiUpdateData&);
};

class BSGeometry : public NiAVObject {
public:
    unsigned char pad110[0x140 - 0x110];
    BSSkin::Instance* skinInstance;
};

class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {};


namespace BSResource { enum ErrorCode; }
namespace BSModelDB {
struct DBTraits {
    struct ArgsType {
        uint64_t options;
        unsigned char loadFlags : 6;
        ArgsType() : options(0), loadFlags(0x2e) {}
    };
};
BSResource::ErrorCode Demand(const char*, NiPointer<NiNode>&, const DBTraits::ArgsType&);
}

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x140687b90
bool LoadFaceGenGeometry(NiPointer<BSTriShape>& aspReturnMesh, const char* apNIFFilename)
{
    bool success = true;
    NiPointer<NiNode> pn;
    BSModelDB::Demand(apNIFFilename, pn, BSModelDB::DBTraits::ArgsType());
    if (pn) {
        if (aspReturnMesh) {
            aspReturnMesh->RemoveAllControllers();
            aspReturnMesh->RemoveAllExtraData();
            if (aspReturnMesh->skinInstance)
                aspReturnMesh->skinInstance->geometry = aspReturnMesh;
            aspReturnMesh->flags.Set(NiAVObject::Flags::SelectiveUpdate);
        } else {
            success = false;
        }
        NiUpdateData updateData;
        pn->Update(updateData);
    } else {
        success = false;
    }
    return success;
}
}
}   // namespace ns_BSFaceGenUtils_LoadFaceGenGeometry

// @f4 0x140688a50  shared/facegen/BSFaceGenUtils.cpp:411
namespace ns_BSFaceGenUtils_BlendFaceCoord {

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern __declspec(thread) unsigned etMemContextS;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
extern const char str_g_f4_code_gamesln_facegen_matrixVT_hpp[];
void fr2Assert(const char*, int);

namespace std
{
struct _Container_base0
{
    __declspec(dllimport) void _Orphan_all();
};
} // namespace std
struct FloatVector : std::_Container_base0
{
    typedef const float* const_iterator;
    float* first;
    float* finish;
    float* limit;

    FloatVector() : first(0), finish(0), limit(0)
    {
    }
    ~FloatVector()
    {
        if (first)
        {
            _Orphan_all();
            float* storage = first;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            first = 0;
            finish = 0;
            limit = 0;
        }
    }
    const float* begin() const
    {
        return first;
    }
    const float* end() const
    {
        return finish;
    }
    size_t size() const
    {
        return finish - first;
    }
    float* data()
    {
        return first;
    }
    const float* data() const
    {
        return first;
    }
};
void std_vector_float_std_allocator_float_resize(FloatVector*, size_t);

struct FaceMemoryScope
{
    unsigned previous;
    FaceMemoryScope() : previous(etMemContextS)
    {
        etMemContextS = 77;
    }
    ~FaceMemoryScope()
    {
        etMemContextS = previous;
    }
};

struct FaceMatrix
{
    FloatVector data;
    unsigned rows, cols;

    FaceMatrix(unsigned r, unsigned c) : rows(r), cols(c)
    {
        std_vector_float_std_allocator_float_resize(&data, rows * cols);
    }
    // Q14: cols is zeroed first and both sizes are assigned in the body, kept for the bytes
    FaceMatrix(const FaceMatrix& other) : cols(0)
    {
        rows = other.rows;
        cols = other.cols;
        FaceMemoryScope scope;
        std_vector_float_std_allocator_float_resize(&data, rows * cols);
        if (data.size() && other.data.size())
            memcpy(data.data(), other.data.data(), sizeof(float) * (cols * rows));
    }

    FaceMatrix operator+(const FaceMatrix& rhs) const
    {
        const FaceMatrix& lhs = *this;
        if (lhs.rows != rhs.rows || lhs.cols != rhs.cols)
            fr2Assert(str_g_f4_code_gamesln_facegen_matrixVT_hpp, 372);
        FaceMatrix sum(lhs.rows, lhs.cols);
        float* out = sum.data.data();
        const float* addend = rhs.data.data();
        for (FloatVector::const_iterator it = lhs.data.begin(); it != lhs.data.end(); ++it)
            *out++ = *it + *addend++;
        return sum;
    }
    FaceMatrix& operator=(const FaceMatrix& src)
    {
        if (this != &src)
        {
            rows = src.rows;
            cols = src.cols;
            std_vector_float_std_allocator_float_resize(&data, rows * cols);
            memcpy(data.data(), src.data.data(), sizeof(float) * (rows * cols));
        }
        return *this;
    }
    void SetSize(const FaceMatrix& source)
    {
        SetSize(source.rows, source.cols);
    }
    void SetSize(int r, int c)
    {
        rows = r;
        cols = c;
        std_vector_float_std_allocator_float_resize(&data, r * c);
    }
};
static_assert(sizeof(FloatVector) == 24 && sizeof(FaceMatrix) == 32, "matrix layout");
FaceMatrix operator*(float scale, const FaceMatrix& matrix)
{
    FaceMatrix result(matrix.rows, matrix.cols);
    const float* source = matrix.data.begin();
    float* dest = result.data.data();
    for (; source != matrix.data.end(); ++source)
        *dest++ = scale * *source;
    return result;
}
struct FaceCoordinates
{
    FaceMatrix matrices[2][2];
};
void BSFaceGenUtils_BlendFaceCoord(float afBlendAmount, const FaceCoordinates& arBlendFromCoord, const FaceCoordinates& arBlendToCoord,
                   FaceCoordinates& arOutCoord, bool abNoTextureBlend)
{
    for (ptrdiff_t group = 0; group < 2; ++group)
    {
        for (ptrdiff_t part = 0; part < 2; ++part)
        {
            if (!arBlendFromCoord.matrices[group][part].rows || !arBlendFromCoord.matrices[group][part].cols)
            {
                arOutCoord.matrices[group][part].SetSize(0, 0);
                continue;
            }
            arOutCoord.matrices[group][part].SetSize(arBlendFromCoord.matrices[group][part]);
            if (group == 1 && abNoTextureBlend)
            {
                arOutCoord.matrices[1][part] = arBlendFromCoord.matrices[1][part];
            }
            else
            {
                arOutCoord.matrices[group][part] =
                    (1.0f - afBlendAmount) * arBlendFromCoord.matrices[group][part] + afBlendAmount * arBlendToCoord.matrices[group][part];
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_BlendFaceCoord

// @f4 0x140689260  shared/facegen/BSFaceGenUtils.cpp:571
namespace ns_BSFaceGenUtils_LoadRawTextureBuffer {
class BSEventFlag;
class BSFixedString;

// src: PDB 1.10.155 (class, members, methods, virtual slots and parameter names of the stream stand-ins)
namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };
    enum SeekMode
    {
    };
    class Location;
    class AsyncStream;
    class ICacheDriveOp;
    struct Info;
}

// src: PDB 1.10.155 (struct template BSTSmartPointerIntrusiveRefCount, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr)
    {
        if (apPtr)
            apPtr->DecRef();
    }
};

// src: PDB 1.10.155 (the Acquire body over the stream's IncRef)
template <class T>
T* BSTSmartPointerIntrusiveRefCount<T>::Acquire(T* apPtr)
{
    if (apPtr)
        apPtr->IncRef();
    return apPtr;
}

// src: PDB 1.10.155 (class template BSTSmartPointer, member pPtr, the copy constructor, the destructor, operator-> and operator bool)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefManager<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSResource
{
    // src: PDB 1.10.155 (class StreamBase, uiTotalSize and uiFlags at their offsets, the virtual slots, Open, Close, the accessors and the reference count and flag helpers; the size, 0x10)
    class StreamBase
    {
    public:
        virtual ~StreamBase();
        virtual ErrorCode DoOpen() = 0;
        virtual void DoClose() = 0;
        virtual unsigned __int64 DoGetKey() const;
        virtual ErrorCode DoGetInfo(Info&);

        ErrorCode Open(bool abBuffered, bool abFullReadHint)
        {
            if (abBuffered)
                OrUserFlags(0x2);
            if (abFullReadHint)
                OrUserFlags(0x8);
            return DoOpen();
        }

        void Close()
        {
            AndUserFlags(0xfffffff1);
            DoClose();
        }

        unsigned int QTotalSize() const { return uiTotalSize; }
        unsigned int QFlags() const { return uiFlags; }
        unsigned int QWritable() const { return uiFlags & 1; }

        unsigned int IncRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags + 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            return uiNewFlags & 0xFFFFF000;
        }

        unsigned int DecRef()
        {
            unsigned int uiSeenFlags = uiFlags;
            unsigned int uiOldFlags;
            unsigned int uiNewFlags;
            do
            {
                uiOldFlags = uiSeenFlags;
                uiNewFlags = uiOldFlags - 0x1000;
                uiSeenFlags = _InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiNewFlags, uiOldFlags);
            } while (uiSeenFlags != uiOldFlags);
            unsigned int uiRefCount = uiNewFlags & 0xFFFFF000;
            if (uiRefCount == 0)
                delete this;
            return uiRefCount;
        }

        void OrUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags | auiMask, uiOldFlags) != uiOldFlags);
        }

        void AndUserFlags(unsigned int auiMask)
        {
            unsigned int uiOldFlags;
            do
            {
                uiOldFlags = uiFlags;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&uiFlags), uiOldFlags & auiMask, uiOldFlags) != uiOldFlags);
        }

    protected:
        unsigned int uiTotalSize;
        unsigned int uiFlags;
    };

    // src: PDB 1.10.155 (class Stream, its base, the virtual slots with their parameters and Read; the size, 0x10)
    class Stream : public StreamBase
    {
    public:
        virtual ~Stream();
        virtual void DoClone(BSTSmartPointer<Stream>&) const = 0;
        virtual ErrorCode DoRead(void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoReadAt(void*, unsigned __int64, unsigned __int64, unsigned __int64&) const;
        virtual ErrorCode DoWrite(const void*, unsigned __int64, unsigned __int64&) const = 0;
        virtual ErrorCode DoSeek(__int64, SeekMode, unsigned __int64&) const = 0;
        virtual ErrorCode DoSetEndOfStream();
        virtual ErrorCode DoPrefetchAt(unsigned __int64, unsigned __int64, unsigned int) const;
        virtual ErrorCode DoStartTaggedPrioritizedRead(void*, unsigned __int64, unsigned __int64, unsigned int, volatile unsigned int*, unsigned int&, BSEventFlag*) const;
        virtual ErrorCode DoWaitTags(volatile unsigned int*, unsigned int, BSEventFlag*) const;
        virtual ErrorCode DoPrefetchAll(unsigned int) const;
        virtual bool DoGetName(BSFixedString&) const;
        virtual ErrorCode DoCreateAsync(BSTSmartPointer<AsyncStream>&) const;
        virtual bool DoQTaggedPrioritizedReadSupported() const;
        virtual ErrorCode DoCreateOp(BSTSmartPointer<ICacheDriveOp>&, const char*) const;
        virtual bool DoGetIsFromArchive() const;

        ErrorCode Read(void* apBuffer, unsigned __int64 auiBytes, unsigned __int64& auiRead) const
        {
            return DoRead(apBuffer, auiBytes, auiRead);
        }
    };

    ErrorCode GetOrCreateStream(const char* apFilename, BSTSmartPointer<Stream>& arspStream, bool abNoWait, Location* apLocation);
}

// src: PC_PDB_2019 0x140689260 (function name, parameters and locals)
namespace BSFaceGenUtils
{
void LoadRawTextureBuffer(char* apBuffer, char* apFilename, unsigned int auiWidth, unsigned int auiHeight, unsigned int auiHeaderSize)
{
    if (apBuffer == 0)
        return;
    unsigned int uiRequestedSize = auiHeaderSize + auiWidth * auiHeight * 3;
    BSTSmartPointer<BSResource::Stream> spmyStream;
    unsigned __int64 uiread;
    BSResource::GetOrCreateStream(apFilename, spmyStream, false, 0);
    if (spmyStream && spmyStream->Open(false, true) == BSResource::EC_NONE)
    {
        unsigned __int64 uiTotalSize = spmyStream->QTotalSize(); // Q14: the stream total size, kept for the bytes (the PDB lists no such local; read at its two uses instead, the target DIFFERs)
        if (uiTotalSize <= uiRequestedSize + 0x104 && !spmyStream->QWritable())
            spmyStream->Read(apBuffer, uiTotalSize, uiread);
        spmyStream->Close();
    }
}
}
}   // namespace ns_BSFaceGenUtils_LoadRawTextureBuffer

// @f4 0x140689710  shared/facegen/BSFaceGenUtils.cpp:701
namespace ns_BSFaceGenUtils_RemoveSkinInstances {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();

        void* buffer;
    };

    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern const NiPoint3 NiPoint3_ZERO; // Zero translation.


class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), context(nullptr), state(0), updateState(0) {}

    float time;
    NiCamera* context;
    union {
        uint64_t state;
        struct {
            unsigned int flags;
            unsigned int geometryCount;
        } traversal;
    };
    unsigned int updateState;
};

namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;

class TriShape {
public:
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    uint64_t vertexDesc;
    VertexBuffer* vertexBuffer;
    IndexBuffer* indexBuffer;
    const void* rawVertexData;
    const uint16_t* rawIndexData;
};

class Renderer {
public:
    void IncRef(IndexBuffer* buffer);
    void IncRef(VertexBuffer* buffer);
};

namespace Utility {
void ConvertHALFToNiPoint3Stream(const uint16_t* input, NiPoint3* output, unsigned int count, unsigned int stride);
}
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

namespace BSSkin {
class Instance;
}

class BSShaderProperty {
public:
    enum { kSkinned = 1 };
    void SetFlag(unsigned int flag, bool enable);
};

class NiAVObject;
class BSGeometry;
class BSDynamicTriShape;

struct SceneObjectDispatch {
    void (*objectMethods[10])();
    BSGeometry* (*asGeometry)(NiAVObject*);
    BSDynamicTriShape* (*asDynamicTriShape)(NiAVObject*);
    void (*sceneMethods[39])();
    void (*updateWorldBound)(NiAVObject*);
};

class NiAVObject {
public:
    BSGeometry* AsGeometry() { return dispatch->asGeometry(this); }
    BSDynamicTriShape* AsDynamicTriShape() { return dispatch->asDynamicTriShape(this); }
    void UpdateWorldBound() { dispatch->updateWorldBound(this); }
    void Update(NiUpdateData& data);

    const SceneObjectDispatch* dispatch;
    char namedObjectAndLocalRotation[0x58];
    NiPoint3 localTranslation;
    char localScaleAndSceneState[0xb4];
};

struct SceneChildArray {
    const void* dispatch;
    NiAVObject** data;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growth;
};

class BSFaceGenNiNode : public NiAVObject {
public:
    SceneChildArray children;
};

class BSGeometry : public NiAVObject {
public:
    void SetSkinInstance(BSSkin::Instance* skin);
    uint64_t GetVertexDesc() const;

    NiBound modelBound;
    const void* effectProperty;
    BSShaderProperty* shaderProperty;
    BSSkin::Instance* skinInstance;
    BSGraphics::TriShape* rendererData;
    uint64_t vertexDesc;
};

class BSDynamicTriShape : public BSGeometry {
public:
    uint32_t triangleCount;
    char shapeData[8];
    uint16_t vertexCount;
};

void BSGeometry_SetRendererData(BSGeometry* geometry, BSGraphics::TriShape* data); // Sets renderer data and synchronizes its descriptor.
void BSGeometry_SetVertexDesc(BSGeometry* geometry, uint64_t vertexDesc); // Sets the geometry and renderer vertex descriptors.
void* BSDynamicTriShape_LockDynamicDataForRead(BSDynamicTriShape* shape); // Locks and returns the dynamic vertex data.

namespace BSFaceGenUtils {
// src: shared symbol map
void RemoveSkinInstances(BSFaceGenNiNode* faceNode)
{
    const uint64_t skinnedVertexFlag = UINT64_C(1) << 50;
    for (unsigned int index = 0; index < faceNode->children.size; ++index) {
        NiAVObject* child = faceNode->children.data[index];
        if (!child) {
            continue;
        }
        BSGeometry* geometry = child->AsGeometry();
        if (!geometry) {
            continue;
        }

        if (geometry->skinInstance) {
            geometry->SetSkinInstance(nullptr);
            geometry->shaderProperty->SetFlag(BSShaderProperty::kSkinned, false);

            const BSGraphics::TriShape* oldData = geometry->rendererData;
            BSGraphics::TriShape* newData = new BSGraphics::TriShape(*oldData);
            BSGraphics_gRenderer.IncRef(newData->indexBuffer);
            BSGraphics_gRenderer.IncRef(newData->vertexBuffer);
            BSGeometry_SetRendererData(geometry, nullptr);
            BSGeometry_SetRendererData(geometry, newData);
            BSGeometry_SetVertexDesc(geometry, geometry->GetVertexDesc() & ~skinnedVertexFlag);
        }

        if (BSDynamicTriShape* shape = geometry->AsDynamicTriShape()) {
            const uint16_t* vertices = static_cast<const uint16_t*>(BSDynamicTriShape_LockDynamicDataForRead(shape));
            const unsigned int stride = static_cast<unsigned int>(shape->vertexDesc >> 2) & 0x3c;
            MemoryManager::AutoScrapBuffer scratch(sizeof(NiPoint3) * shape->vertexCount, 8);
            NiPoint3* points = static_cast<NiPoint3*>(scratch.buffer);
            BSGraphics::Utility::ConvertHALFToNiPoint3Stream(vertices, points, shape->vertexCount, stride);
            shape->modelBound.ComputeFromData(shape->vertexCount, points);
        }

        geometry->localTranslation.x = NiPoint3_ZERO.x;
        geometry->localTranslation.y = NiPoint3_ZERO.y;
        geometry->localTranslation.z = NiPoint3_ZERO.z;
        geometry->UpdateWorldBound();
        NiUpdateData UpdateData;
        geometry->Update(UpdateData);
    }
}
}
}   // namespace ns_BSFaceGenUtils_RemoveSkinInstances

// @f4 0x1406899a0  shared/facegen/BSFaceGenUtils.cpp:2521
namespace ns_BSFaceGenUtils_GenerateFaceCustomizationForNPC {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct JobProgress;
bool BSTextureArray_StaticTexture_PollLoadSlices(JobProgress* progress);

struct JobState
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t flags;
};

// The four progress counters and the state the job waits on.
struct JobTasks
{
    JobProgress* entries[4];
    JobState* state;

    void Clear()
    {
        entries[0] = 0;
        entries[1] = 0;
        entries[2] = 0;
        entries[3] = 0;
        state = 0;
    }
};

struct FaceGenData
{
    long refCount;
    JobTasks tasks;
    uint32_t unk30;
    uint8_t data[0x200];
    uint32_t unk234;

    bool IsPending() const
    {
        bool pending = false;
        if (tasks.state)
        {
            uint32_t value = tasks.state->flags & 0x70000000;
            pending = value == 0x10000000 || value == 0x20000000;
        }
        return pending;
    }

    bool IsComplete() const
    {
        bool complete = !IsPending();
        for (uint32_t i = 0; i < 4 && complete; ++i)
        {
            if (tasks.entries[i])
                complete &= BSTextureArray_StaticTexture_PollLoadSlices(tasks.entries[i]);
        }
        return complete;
    }
};

void BSFaceGenUtils_FaceGenData_Reset(FaceGenData* job);
void BSFaceGenUtils_FaceGenData_dtor(FaceGenData* job);
bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(void* owner, void* source, FaceGenData* job, void* buffer, uint32_t mode, bool immediate);
void BSFaceGenUtils_RenderFaceCustomizationTextures(FaceGenData* job, void* buffer);

// Back-off used while polling: yield for the first 10000 tries, then sleep.
struct SpinWait
{
    uint32_t count;

    void Wait()
    {
        if (count < 10000)
        {
            ++count;
            Sleep(0);
        }
        else
            Sleep(1);
    }
};

struct AutoScrapBuffer
{
    void* pPtr;
};

AutoScrapBuffer* MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, size_t size, size_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);

struct JobPointer
{
    FaceGenData* object;

    JobPointer(FaceGenData* job) : object(job)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }

    ~JobPointer()
    {
        if (object)
        {
            if (_InterlockedDecrement(&object->refCount) == 0)
            {
                BSFaceGenUtils_FaceGenData_dtor(object);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(object, false);
            }
        }
    }
};

bool BSFaceGenUtils_GenerateFaceCustomizationForNPC(void* arNPC, void* arData, FaceGenData* apFaceGenData, bool abForceMaxLayers)
{
    JobPointer job(apFaceGenData);
    if (!apFaceGenData)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        FaceGenData* created = static_cast<FaceGenData*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(FaceGenData), 0, false));
        if (created)
        {
            created->refCount = 0;
            created->tasks.Clear();
            created->unk30 = 0;
            created->unk234 = 0;
            BSFaceGenUtils_FaceGenData_Reset(created);
            _InterlockedIncrement(&created->refCount);
            job.object = created;
        }
    }
    AutoScrapBuffer buffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, 0x1400, 8);
    bool result = BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(arNPC, arData, job.object, buffer.pPtr, 0, abForceMaxLayers);
    if (result)
    {
        SpinWait wait = {0};
        while (!job.object->IsComplete())
            wait.Wait();
        BSFaceGenUtils_RenderFaceCustomizationTextures(job.object, buffer.pPtr);
    }
    MemoryManager_AutoScrapBuffer_dtor(&buffer);
    return result;
}
}   // namespace ns_BSFaceGenUtils_GenerateFaceCustomizationForNPC

// @f4 0x140689bb0  shared/facegen/BSFaceGenUtils.cpp:2002
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// The game's 1/255 channel scale in .rdata. It is a constant of this unit: pointer stores cannot alias it.
static const float real_3b808081 = 1.0f / 255.0f;
extern unsigned S19_BSFaceGenUtils;
extern BSFixedString facegenName;
extern void atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName();

namespace BSResource {
struct FileID {
    unsigned uiFile, uiExt;
    FileID() : uiFile(0), uiExt(0) {}
    uint64_t Key() const { return uiFile | (uint64_t(uiExt) << 32); }
    FileID& operator=(const FileID& rhs) {
        uint64_t key = rhs.Key();
        uiFile = unsigned(key);
        uiExt = unsigned(key >> 32);
        return *this;
    }
};
struct ID : FileID {
    unsigned uiDir;
    ID() : uiDir(0) {}
    explicit ID(const char*);
    ID& operator=(const ID& rhs) {
        uiDir = rhs.uiDir;
        FileID::operator=(rhs);
        return *this;
    }
    bool operator!=(const ID& rhs) const {
        bool equal = static_cast<unsigned char>((Key() == rhs.Key()) & (uiDir == rhs.uiDir)) != 0;
        return !equal;
    }
};
}
namespace BSTextureDB {
struct NameContext {
    explicit NameContext(const char*);
    ~NameContext();
    char cBuff[260];
    const char* pName;
};
bool ExistsIn(const BSResource::ID&);
}
class BSTextureSet;
class BGSTextureSet;
namespace BGSCharacterMorph { class Group; }
class TESRace {
public:
    struct FaceRelatedData {
        char tinting[16];
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
        char presets[32];
        BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>* pMorphGroupsA;
    };
    FaceRelatedData* GetFaceRelatedData(int sex) const { return pFaceRelatedData[sex]; }
    char raceData[0x698];
    FaceRelatedData* pFaceRelatedData[2];
    char bodyMorphs[16];
    struct { void* component; BSFixedString TextureName; } HairColorLookupTexture;
};
class TESActorBase {
public:
    char components[0x70];
    unsigned char iActorBaseFlags[4];
    char actorData[0x1b0 - 0x74];
};
class TESNPC : public TESActorBase {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;
        BGSColorForm* pFacialHairColor;
        BGSTextureSet* pFaceDetails;
    };
    void* raceForm;
    TESRace* pFormRace;
    char npcData[0x88];
    HeadRelatedData* pHeadRelatedData;
};
namespace BGSCharacterTint {
namespace Template {
class Entry {
public:
    char templateData[0x18];
    int eSlot;
    unsigned short usUniqueID;
    unsigned char cFlags;
};
class Palette : public Entry {
public:
    BSFixedString cMaskTextureName;
};
class TextureSet : public Entry {
public:
    BSFixedString cDiffuseTextureName, cNormalTextureName, cSmoothSpecTextureName;
    int eDiffuseBlendOp;
};
}
class Entry {
public:
    virtual ~Entry();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual int GetType() const;
    Template::Entry* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
    float Value() const { return cTintingValue * 0.01f; }
};
class PaletteEntry : public Entry {
public:
    unsigned uiTintingColor;
};
}

namespace BSTextureArray {
class StaticTexture : public NiRefObject {
public:
    struct LoadDesc {
        BSResource::ID ID;
        unsigned uiIndex, uiPriority;
        bool bSuccess;
    };
    BSFixedString m_kName;
    char textureState[0x48];
    // Inherited texture methods occupy slots 2 through 40.
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual unsigned StartLoadSlices(LoadDesc*, unsigned);
};
class StaticTextureIndexed : public StaticTexture {
public:
    BSTArray<BSResource::ID, BSTArrayHeapAllocator> ContainedIDs;
    StaticTextureIndexed(unsigned, unsigned, bool);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
};
}
template<> class NiPointer<BSTextureArray::StaticTextureIndexed> {
public:
    typedef BSTextureArray::StaticTextureIndexed Texture;
    Texture* m_pObject;
    Texture* operator->() const { return m_pObject; }
    void operator=(Texture* texture) {
        Texture* old = m_pObject;
        if (old != texture) {
            if (texture) texture->IncRefCount();
            m_pObject = texture;
            if (old) old->DecRefCount();
        }
    }
};
namespace BSFaceGenUtils {
class FaceGenData : public BSIntrusiveRefCounted {
public:
    NiPointer<BSTextureArray::StaticTextureIndexed> spTexturesA[4];
    void* HairLookupTexture;
    unsigned LayerCount, LRU[128], Stamp;
};
}
// The sex result indexes the two face records directly.
extern int TESActorBase_GetSex(TESActorBase const *self);
extern class BSTextureSet * BGSTextureSet_GetAsShaderTextureSet(BGSTextureSet *self);
// The third argument receives the texture ID for the numbered shader slot.
extern bool BSTextureSet_GetTextureFileID(BSTextureSet const *self, int aiType, void * arResult);
extern class BGSColorForm const * TESNPC_GetHairColor(TESNPC const *self);
// The palette pointer is the receiver and the blend operation selects a layer flag.
extern int BGSCharacterTint_Template_Palette_GetBlendOpForColor(void *self, unsigned int aColor, float aLookupValue);
// The request takes the address of the hair texture handle and discards the error code.
extern int BSTextureDB_Request_char(char const * apNameText, void * aResult, bool abAllowSearch, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade);
// The two calls pass the captured variables as a single closure pointer.
extern void BSFaceGenUtils_lambda_5f145208_operator_call(void* fillLayer);
extern int BSFaceGenUtils_lambda_ba125011_operator_call(void* visitGroup, BGSCharacterMorph::Group* group);

namespace BSFaceGenUtils {
using BSResource::ID;

struct CustomizationBuffer {
    unsigned flags[128];
    struct Color {
        float r, g, b, a;
        Color(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
        __forceinline void Linearize() {
            r = powf(r, 2.2f);
            g = powf(g, 2.2f);
            b = powf(b, 2.2f);
        }
    };
    Color colors[128];
    float blend[128];
    unsigned textureIDs[4][128];
};
struct ResetLayer {
    ID* texIDA;
    const ID& nullID;
    __forceinline void operator()() const {
        for (int i = 0; i < 4; ++i) texIDA[i] = nullID;
    }
};
struct FillLayer {
    FaceGenData& arFaceGenData;
    ID* texIDA;
    ID (*layerTexIDA)[128];
    unsigned*& uitextureFlags;
    unsigned& layerCount;
};
struct VisitGroup {
    TESNPC& arNPC;
    ResetLayer& resetLayer;
    struct NameToID& nameToID;
    ID* texIDA;
    unsigned*& flags;
    unsigned& layerCount;
    float*& fblendMult;
    FillLayer& fillLayer;
};
struct IteratorBase { ~IteratorBase() {} };
struct GroupIterator : IteratorBase {
    BGSCharacterMorph::Group** current;
    explicit GroupIterator(BGSCharacterMorph::Group** p) : current(p) {}
    void operator++() { ++current; }
};
static __forceinline unsigned blendFlags(int op) {
    switch (op) {
    case 1: return 0x100;
    case 2: return 0x200;
    case 3: return 0x400;
    case 4: return 0x800;
    default: return 0x80;
    }
}
struct NameToID {
    __forceinline void operator()(const char* name, ID& id) const {
        if (!*name) {
            id = ID();
        } else {
            BSTextureDB::NameContext context(name);
            id = ID(context.pName);
        }
    }
};

// src: PC_PDB_2019 0x140689bb0
bool StartFaceCustomizationGenerationForNPC(TESNPC& arNPC,
    const BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>& arData,
    FaceGenData& arFaceGenData, void* apCustomizationBuffer, unsigned auiLoadingPriority, bool abForceMaxLayers) {
    using namespace BGSCharacterTint;
    using namespace BSTextureArray;
    ID nullID;
    if (++arFaceGenData.Stamp == 0)
        memset(arFaceGenData.LRU, 0, sizeof(arFaceGenData.LRU));
    unsigned layerCount = 0;
    bool success = true;
    ID layerTexIDA[4], texIDA[4][128];
    CustomizationBuffer* buffer = static_cast<CustomizationBuffer*>(apCustomizationBuffer);
    memset(buffer, 0, sizeof(*buffer));
    unsigned* flags = buffer->flags;
    CustomizationBuffer::Color* colors = buffer->colors;
    float* fblendMult = buffer->blend;
    // Texture indices immediately follow the layer weights.
    unsigned* uitextureFlags = reinterpret_cast<unsigned*>(fblendMult + _countof(buffer->blend));
    ResetLayer resetLayer = { layerTexIDA, nullID };
    FillLayer fillLayer = { arFaceGenData, layerTexIDA, texIDA, uitextureFlags, layerCount };
    BGSTextureSet* details = arNPC.pHeadRelatedData ? arNPC.pHeadRelatedData->pFaceDetails : 0;
    if (!details) {
        TESRace* race = arNPC.pFormRace;
        TESRace::FaceRelatedData* face = race->GetFaceRelatedData(TESActorBase_GetSex(&arNPC));
        if (face) details = face->pDefaultFaceDetailsTextureSet;
    }
    if (details) {
        BSTextureSet* textures = BGSTextureSet_GetAsShaderTextureSet(details);
        if (textures) {
            resetLayer();
            ID id;
            if (BSTextureSet_GetTextureFileID(textures, BSShaderProperty::TEXTYPE_DIFFUSE, &id) && BSTextureDB::ExistsIn(id)) layerTexIDA[1] = id;
            if (BSTextureSet_GetTextureFileID(textures, BSShaderProperty::TEXTYPE_NORMAL, &id) && BSTextureDB::ExistsIn(id)) layerTexIDA[2] = id;
            if (BSTextureSet_GetTextureFileID(textures, BSShaderProperty::TEXTYPE_SMOOTHSPEC, &id) && BSTextureDB::ExistsIn(id)) layerTexIDA[3] = id;
            flags[layerCount] = 14;
            flags[layerCount] |= 0x80;
            if (arNPC.iActorBaseFlags[3] & 1) flags[layerCount] |= 0x40;
            fblendMult[layerCount] = 1.0f;
            BSFaceGenUtils_lambda_5f145208_operator_call(&fillLayer);
            ++layerCount;
        }
    }
    NameToID nameToID;
    VisitGroup visit = { arNPC, resetLayer, nameToID, layerTexIDA, flags, layerCount, fblendMult, fillLayer };
    TESRace* race = arNPC.pFormRace;
    TESRace::FaceRelatedData* face = race->GetFaceRelatedData(TESActorBase_GetSex(&arNPC));
    if (face && face->pMorphGroupsA) {
        const auto& groups = *face->pMorphGroupsA;
        typedef BGSCharacterMorph::Group** Cursor;
        Cursor first = 0;
        if (groups.size) first = static_cast<Cursor>(groups.data);
        GroupIterator it(first);
        Cursor end = !groups.size ? 0 : static_cast<Cursor>(groups.data) + groups.size;
        for (; it.current != end; ++it)
            if (BSFaceGenUtils_lambda_ba125011_operator_call(&visit, *it.current) != 1) break;
    }
    for (int i = arData.size - 1; i >= 0; --i) {
        Entry* entry = static_cast<Entry**>(arData.data)[i];
        if (!entry || !(entry->Value() > 0.0f)) continue;
        switch (entry->GetType()) {
        case 2: {
            Template::TextureSet* set = static_cast<Template::TextureSet*>(entry->pTemplate);
            if (!set) break;
            resetLayer();
            fblendMult[layerCount] = entry->Value();
            ID id;
            nameToID(set->cDiffuseTextureName.QString(), id);
            if (BSTextureDB::ExistsIn(id)) {
                flags[layerCount] |= 2;
                flags[layerCount] |= blendFlags(set->eDiffuseBlendOp);
                if (set->eSlot == ::BGSCharacterTint::Slot_Brow) {
                    flags[layerCount] |= 0x20;
                    const BGSColorForm* hair = TESNPC_GetHairColor(&arNPC);
                    float lookup = hair && (hair->uiFlags & 2) ? hair->fRemappingIndex : FLT_MAX;
                    CustomizationBuffer::Color hairColor(lookup, 0.0f, 0.0f, 0.0f);
                    colors[layerCount] = hairColor;
                }
                layerTexIDA[1] = id;
            }
            nameToID(set->cNormalTextureName.QString(), id);
            if (BSTextureDB::ExistsIn(id)) {
                flags[layerCount] |= 4;
                layerTexIDA[2] = id;
            }
            nameToID(set->cSmoothSpecTextureName.QString(), id);
            if (BSTextureDB::ExistsIn(id)) {
                flags[layerCount] |= 8;
                layerTexIDA[3] = id;
            }
            BSFaceGenUtils_lambda_5f145208_operator_call(&fillLayer);
            ++layerCount;
            break;
        }
        case 1: {
            Template::Palette* palette = static_cast<Template::Palette*>(entry->pTemplate);
            if (!palette) break;
            ID id;
            nameToID(palette->cMaskTextureName.QString(), id);
            if (!BSTextureDB::ExistsIn(id)) break;
            const float inv = real_3b808081;  // Normalize an eight-bit channel.
            resetLayer();
            layerTexIDA[0] = id;
            flags[layerCount] |= 1;
            unsigned packed = static_cast<PaletteEntry*>(entry)->uiTintingColor;
            CustomizationBuffer::Color tint(
                (unsigned char)packed * inv,
                (unsigned char)((unsigned short)packed >> 8) * inv,
                (unsigned char)(packed >> 16) * inv,
                inv
            );
            tint.r = static_cast<unsigned char>(tint.r * 255.0f) * inv;
            tint.g = static_cast<unsigned char>(tint.g * 255.0f) * inv;
            tint.b = static_cast<unsigned char>(tint.b * 255.0f) * inv;
            tint.Linearize();
            colors[layerCount] = tint;
            flags[layerCount] |= 0x10;
            fblendMult[layerCount] = entry->Value();
            unsigned op = palette->eSlot == ::BGSCharacterTint::Slot_SkinTone ? 3 : BGSCharacterTint_Template_Palette_GetBlendOpForColor(palette, packed, entry->Value());
            unsigned blend;
            switch (op) {
            case 1: blend = 0x100; break;
            case 2: blend = 0x200; break;
            case 3: blend = 0x400; break;
            case 4: blend = 0x800; break;
            default: blend = 0x80; break;
            }
            flags[layerCount] |= blend;
            BSFaceGenUtils_lambda_5f145208_operator_call(&fillLayer);
            ++layerCount;
            break;
        }
        }
    }
    // Find the first nonempty texture in each map.
    ID validIDA[4];
    for (unsigned uimapIndex = 0; uimapIndex < 4; ++uimapIndex) {
        bool found = false;
        for (unsigned i = 0; i < layerCount && !found; ++i) {
            const ID& id = texIDA[uimapIndex][i];
            if (id != nullID) {
                validIDA[uimapIndex] = id;
                found = true;
            }
        }
    }
    MemoryManager::AutoScrapBuffer scratch(layerCount * sizeof(StaticTexture::LoadDesc), 8);
    StaticTexture::LoadDesc* loads = static_cast<StaticTexture::LoadDesc*>(scratch.pPtr);
    unsigned slices = abForceMaxLayers ? 128 : layerCount;
    for (unsigned uimapIndex = 0; uimapIndex < 4 && success; ++uimapIndex) {
        unsigned count = 0;
        for (unsigned i = 0; i < 128; ++i) {
            const ID& id = texIDA[uimapIndex][i];
            if (id != nullID) {
                StaticTexture::LoadDesc& load = loads[count];
                load.ID = id;
                load.uiIndex = i;
                load.uiPriority = auiLoadingPriority;
                load.bSuccess = false;
                ++count;
            }
        }
        if (count) {
            auto& texture = arFaceGenData.spTexturesA[uimapIndex];
            if (!texture.m_pObject) {
                texture = new StaticTextureIndexed(slices, 1, uimapIndex == 1);
                // Initialize the shared texture name on first use.
                if (!(S19_BSFaceGenUtils & 1)) {
                    S19_BSFaceGenUtils |= 1;
                    new (&facegenName) BSFixedString("[FaceGen]");
                    atexit(atexit_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC_facegenName);
                }
                texture->m_kName = facegenName;
            }
            success = texture->StartLoadSlices(loads, count) == count;
        }
    }
    BSFixedString lookuptex(arNPC.pFormRace->HairColorLookupTexture.TextureName.QString());
    if (lookuptex.QLength())
        BSTextureDB_Request_char(lookuptex.QString(), &arFaceGenData.HairLookupTexture, true, false, 0, auiLoadingPriority, false, true, true);
    arFaceGenData.LayerCount = layerCount;
    return success;
}
}
}   // namespace ns_BSFaceGenUtils_StartFaceCustomizationGenerationForNPC
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14068aae0  shared/facegen/BSFaceGenUtils.cpp:2468
namespace ns_BSFaceGenUtils_RenderFaceCustomizationTextures {
namespace BSGraphics {
class Texture;
class Renderer;

enum SetRenderTargetMode {
    kClear = 0,
    kPreserve = 3,
};

class RenderTargetManager {
public:
    void AcquireRenderTarget(int target);
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentDepthStencilTarget(int target, SetRenderTargetMode mode, int slice, bool readOnly);
    void SetCurrentViewportForceToRenderTargetDimensions();
};
}  // namespace BSGraphics

class NiTexture {
public:
    uint8_t textureState[0x38];
    BSGraphics::Texture* rendererTexture;
};

namespace BSTextureArray {
class StaticTexture : public NiTexture {};
}  // namespace BSTextureArray


class BSShader {
public:
    uint8_t shaderState[0x120];
    BSGeometry* fullscreenGeometry;
};

class BSShaderManager {
public:
    static BSShader* GetShader(int shaderID);
};

class BSRenderPass {
public:
    BSRenderPass(BSShader* shader, BSShaderProperty* property, BSGeometry* geometry,
                 unsigned int technique, unsigned char lightCount, BSLight** lights);
    ~BSRenderPass();

    char* commandBuffer;
    BSShader* shader;
    BSShaderProperty* shaderProperty;
    BSGeometry* geometry;
    uint8_t geometryState[0x10];
    BSLight** lights;
    BSRenderPass* next;
    uint8_t passState[8];
    unsigned int technique;
    uint8_t geometryType;
    uint8_t passFlags;
    uint8_t lodMode;
    uint8_t renderFlags;
    uint8_t lightCount;
};

class BSBatchRenderer {
public:
    static bool RenderPassImmediately(BSRenderPass* pass, unsigned int technique, bool alphaTest);
    static void EndPass();
};

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::Renderer BSGraphics_gRenderer;
void BSGraphics_Renderer_Lock(BSGraphics::Renderer* renderer);
void BSGraphics_Renderer_Unlock(BSGraphics::Renderer* renderer);

namespace BSFaceGenUtils {
namespace {
const int kMaxTintLayers = 128;
const int kFaceCustomizationGeometryShader = 11;
const int kFaceTargetFirst = 16;
const int kFaceTargetSecond = 17;
const int kFaceTargetThird = 18;
const int kNoRenderTarget = -1;

struct TintColor {
    float red;
    float green;
    float blue;
    float alpha;
};

struct TintTextureSlices {
    uint32_t indices[4];
};

inline BSGraphics::Texture* GetRendererTexture(const NiTexture* texture) {
    if (texture) {
        return texture->rendererTexture;
    }
    return nullptr;
}
}  // namespace

struct FaceTextureEntry {
    uint8_t resourceState[0x20];
    NiTexture* texture;
};

class FaceGenData {
public:
    uint32_t refCount;
    BSTextureArray::StaticTexture* textureArrays[4];
    FaceTextureEntry* detailTexture;
    uint32_t tintLayerCount;
    uint32_t layerGenerations[kMaxTintLayers];
    uint32_t updateGeneration;
};

extern BSShader* BSFaceCustomizationShader_pInstance;
extern BSGraphics::Texture* BSFaceCustomizationShader_pmaskTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_pdiffuseTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_pnormalTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_psmoothspecTexA;
extern BSGraphics::Texture* BSFaceCustomizationShader_pColorLookupTex;
extern uint32_t BSFaceCustomizationShader_uiTextureCount;
extern uint32_t* BSFaceCustomizationShader_uiTextureFlags;
extern TintColor* BSFaceCustomizationShader_fTintColors;
extern float* BSFaceCustomizationShader_fBlendMult;
extern TintTextureSlices* BSFaceCustomizationShader_uiMapIndices;

// src: PC_PDB_2019 0x14068aae0
void RenderFaceCustomizationTextures(const FaceGenData& arFaceGenData, void* apCustomizationBuffer) {
    uint8_t* cursor = static_cast<uint8_t*>(apCustomizationBuffer);
    BSFaceCustomizationShader_uiTextureFlags = reinterpret_cast<uint32_t*>(cursor);
    cursor += kMaxTintLayers * sizeof(uint32_t);
    BSFaceCustomizationShader_fTintColors = reinterpret_cast<TintColor*>(cursor);
    cursor += kMaxTintLayers * sizeof(TintColor);
    BSFaceCustomizationShader_fBlendMult = reinterpret_cast<float*>(cursor);
    cursor += kMaxTintLayers * sizeof(float);
    BSFaceCustomizationShader_uiMapIndices = reinterpret_cast<TintTextureSlices*>(cursor);

    BSFaceCustomizationShader_pmaskTexA = GetRendererTexture(arFaceGenData.textureArrays[0]);
    BSFaceCustomizationShader_pdiffuseTexA = GetRendererTexture(arFaceGenData.textureArrays[1]);
    BSFaceCustomizationShader_pnormalTexA = GetRendererTexture(arFaceGenData.textureArrays[2]);
    BSFaceCustomizationShader_psmoothspecTexA = GetRendererTexture(arFaceGenData.textureArrays[3]);
    BSFaceCustomizationShader_uiTextureCount = arFaceGenData.tintLayerCount;
    if (arFaceGenData.detailTexture && arFaceGenData.detailTexture->texture) {
        BSFaceCustomizationShader_pColorLookupTex = arFaceGenData.detailTexture->texture->rendererTexture;
    } else {
        BSFaceCustomizationShader_pColorLookupTex = nullptr;
    }

    BSGraphics_gRenderTargetManager.AcquireRenderTarget(kFaceTargetFirst);
    BSGraphics_gRenderTargetManager.AcquireRenderTarget(kFaceTargetSecond);
    BSGraphics_gRenderTargetManager.AcquireRenderTarget(kFaceTargetThird);

    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, kFaceTargetFirst, BSGraphics::kClear);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, kFaceTargetSecond, BSGraphics::kClear);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, kFaceTargetThird, BSGraphics::kClear);
    BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, BSGraphics::kPreserve, 0, false);
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();

    BSGeometry* geometry = BSShaderManager::GetShader(kFaceCustomizationGeometryShader)->fullscreenGeometry;
    BSRenderPass temppass(BSFaceCustomizationShader_pInstance, nullptr, geometry, 0, 0, nullptr);
    temppass.lodMode = 0;
    BSBatchRenderer::RenderPassImmediately(&temppass, temppass.technique, false);
    BSBatchRenderer::EndPass();

    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, kNoRenderTarget, BSGraphics::kPreserve);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(1, kNoRenderTarget, BSGraphics::kPreserve);
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(2, kNoRenderTarget, BSGraphics::kPreserve);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
}
}  // namespace BSFaceGenUtils
}   // namespace ns_BSFaceGenUtils_RenderFaceCustomizationTextures

// @f4 0x14068afc0  shared/facegen/BSFaceGenUtils.cpp:1442
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_CreateHeadForNPC {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern __declspec(thread) uint32_t etMemContextS;

enum MEM_CONTEXT { };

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

    MEM_CONTEXT eOldContext;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
    void Reserve(uint32_t auiCount)
    {
        if (auiCount > capacity)
        {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
            SetAllocSize(functor, capacity, auiCount, sizeof(T));
        }
    }

    class iterator : public BSTIteratorBase
    {
    public:
        iterator(T* p) : pItem(p) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& r) const { return pItem != r.pItem; }

        T* pItem;
    };
    iterator begin() { return iterator(!size ? 0 : (T*)data); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
};


extern BSFixedString HeadNodeNameC;

namespace BSSkin { class Instance; }

class NiAVObject : public NiRefObject {
public:
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void Slot08();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual NiAVObject* IsGeometry();
};

class BSGeometry : public NiAVObject {
public:
    uint8_t pad010[0x140 - 0x10];
    BSSkin::Instance* spSkinInstance;
};

class BSFaceGenNiNode : public NiAVObject {
public:
    BSFaceGenNiNode();
    void NiObjectNET_SetName(const BSFixedString& arName);
    void SetName(const BSFixedString& arName) { NiObjectNET_SetName(arName); }
    void SetAnimationData(BSFaceGenAnimationData* apData);
    void SetFlag(bool abSet, uint16_t auiMask)
    {
        if (abSet)
            usFlags |= auiMask;
        else
            usFlags &= ~auiMask;
    }
    uint32_t GetArrayCount() const { return usSize; }
    NiAVObject* GetAt(uint32_t i) const { return pChildren[i]; }

    uint8_t pad010[0x128 - 0x10];
    NiAVObject** pChildren;
    uint16_t usMaxSize;
    uint16_t usSize;
    uint8_t pad134[0x17c - 0x134];
    uint16_t usFlags;
};


class TESRace {
public:
    bool HasFaceGenHead() const { return (uiFlags >> 1) & 1; }

    uint8_t pad000[0x1a0];
    uint32_t uiFlags;
};


namespace BSFaceGenUtils { namespace { struct CopyOutHeadParts; } }

class TESNPC {
public:
    SEX GetSex();
    void ScaleFaceBones(BSSkin::Instance* apSkin) const;
    void TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode(BSFaceGenNiNode* apNode) const;
    void ApplyWeightFaceMorph(BSFaceGenNiNode* apNode) const { TESNPC_ApplyWeightFaceMorph_BSFaceGenNiNode(apNode); }
    void ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart*>& arHeadParts, BSFaceGenNiNode* apNode) const;
    void GenerateFlattenedHeadPartArray(BSScrapArray<BGSHeadPart*>& arHeadParts) const;
    // TESNPC::ForEachHeadPart<BSFaceGenUtils::`anonymous namespace'::CopyOutHeadParts> (template instance, bound by address)
    void TESNPC_ForEachHeadPart_BSFaceGenUtils_CopyOutHeadParts(const BSFaceGenUtils::CopyOutHeadParts& arFunctor) const;

    uint8_t pad000[0x10];
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint8_t pad018[0x1b8 - 0x18];
    TESRace* pFormRace;
    uint8_t pad1c0[0x2e8 - 0x1c0];
    uint8_t uiNumHeadParts;
};


extern bool BSFaceGenManager_bUseRaceMorph_uValue_str;
extern bool BSFaceGenManager_bUseCustomizationMorphs_uValue_str;

namespace BSVisit {
    enum BSVisitControl { kContinue, kStop };
    template <class F> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apObject, F& arFunctor);
}

namespace BSFaceGenUtils {

class CopyToBackBufferFunctor {
public:
    CopyToBackBufferFunctor(bool abCopy) : bCopy(abCopy) {}
    bool bCopy;
};

namespace {
struct CopyOutHeadParts {
    CopyOutHeadParts(BSScrapArray<BGSHeadPart*>& arArray, uint32_t auiCount) : pArray(&arArray)
    {
        arArray.Reserve(arArray.size + auiCount);
    }
    BSScrapArray<BGSHeadPart*>* pArray;
};
}

void PrepareHeadPart(BSFaceGenNiNode* apNode, BGSHeadPart* apPart, const TESNPC* apNPC, bool abChargen);
void PrepareHeadForShaders(const BSScrapArray<BGSHeadPart*>& arHeadParts, BSFaceGenNiNode* apNode, TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingHeadData);

struct ScaleFaceBonesFunctor {
    ScaleFaceBonesFunctor(TESNPC*& arpNPC) : rpNPC(arpNPC) {}
    TESNPC*& rpNPC;
    BSVisit::BSVisitControl operator()(NiAVObject* apChild) const
    {
        if (apChild->IsGeometry() && static_cast<BSGeometry*>(apChild)->spSkinInstance)
            rpNPC->ScaleFaceBones(static_cast<BSGeometry*>(apChild)->spSkinInstance);
        return BSVisit::kContinue;
    }
};

template <class F> inline void ForEachChild(BSFaceGenNiNode* apNode, const F& aFunctor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    for (uint32_t i = 0; eResult == BSVisit::kContinue && i < apNode->GetArrayCount(); ++i)
    {
        NiAVObject* pChild = apNode->GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
    }
}

bool CreateHeadForNPC(TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& arspOutNodeSkinned, bool abChargen, bool abPrepareForShaders, BSFaceGenPendingHeadData* apPendingHeadData);

}

// src: PC_PDB_2019 0x14068afc0
bool BSFaceGenUtils::CreateHeadForNPC(TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& arspOutNodeSkinned, bool abChargen, bool abPrepareForShaders, BSFaceGenPendingHeadData* apPendingHeadData)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x4d), false, 0, 0);
    bool bResult = false;
    if (apNPC->pFormRace->HasFaceGenHead())
    {
        BSFaceGenAnimationData* pAnimData = new (MemoryManager::Instance().Allocate(sizeof(BSFaceGenAnimationData), 0, false)) BSFaceGenAnimationData;
        arspOutNodeSkinned = new (MemoryManager::Instance().Allocate(0x190, 0x10, true)) BSFaceGenNiNode;
        arspOutNodeSkinned->SetName(HeadNodeNameC);
        arspOutNodeSkinned->SetAnimationData(pAnimData);
        arspOutNodeSkinned->SetFlag(false, 4);
        arspOutNodeSkinned->SetFlag(false, 0x10);

        BSScrapArray<BGSHeadPart*> flattenedHeadPartsA;
        if (apNPC->uiNumHeadParts)
        {
            CopyOutHeadParts copier(flattenedHeadPartsA, apNPC->uiNumHeadParts);
            apNPC->TESNPC_ForEachHeadPart_BSFaceGenUtils_CopyOutHeadParts(copier);
        }
        else
            apNPC->GenerateFlattenedHeadPartArray(flattenedHeadPartsA);

        {
            NiPointer<BSFaceGenNiNode> spNode(arspOutNodeSkinned);
            for (BSScrapArray<BGSHeadPart*>::iterator it = flattenedHeadPartsA.begin(), e = flattenedHeadPartsA.end(); it != e; ++it)
                PrepareHeadPart(spNode, *it, apNPC, abChargen);
        }

        apNPC->ApplyWeightFaceMorph(arspOutNodeSkinned);
        if (abChargen)
        {
            ForEachChild(arspOutNodeSkinned, ScaleFaceBonesFunctor(apNPC));
        }
        if (BSFaceGenManager_bUseCustomizationMorphs_uValue_str)
            apNPC->ApplyAllCustomizationMorphs(flattenedHeadPartsA, arspOutNodeSkinned);
        if (BSFaceGenManager_bUseRaceMorph_uValue_str || BSFaceGenManager_bUseCustomizationMorphs_uValue_str)
        {
            CopyToBackBufferFunctor copyFunctor(true);
            BSVisit::TraverseScenegraphGeometries(arspOutNodeSkinned, copyFunctor);
        }
        if (abPrepareForShaders && (!abChargen || !static_cast<bool>((apNPC->iFormFlags >> 14) & 1)))   // form flag 0x4000
            PrepareHeadForShaders(flattenedHeadPartsA, arspOutNodeSkinned, apNPC, apPendingHeadData);
        arspOutNodeSkinned->SetFlag(apNPC->iFormID == 7, 0x20);
        arspOutNodeSkinned->SetFlag(apNPC->GetSex() == SEX_FEMALE, 0x2000);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSFaceGenUtils_CreateHeadForNPC
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14068b3b0  shared/facegen/BSFaceGenUtils.cpp:1288
namespace ns_BSFaceGenUtils_BuildHeadNodeForNPC {
class NiCloningProcess;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& aspObject)
    {
        if (m_pObject != aspObject.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = aspObject.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiObject : public NiRefObject
{
public:
    NiObject* Clone(NiCloningProcess& arCloning);
};

class NiObjectNET : public NiObject
{
public:
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

struct NiPoint4 { float x, y, z, w; };   // field names are guesses
struct NiMatrix3 { NiPoint4 m_pEntry[3]; };
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
class NiNode;
class NiCollisionObject;

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    uint64_t uiUnknownB0;   // m_kWorldBound (NiBound), layout unknown
    uint64_t uiUnknownB8;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
};

void* AllocateDefaultAlignedBytes(size_t uiSize);

class BSFaceGenNiNode : public NiNode
{
public:
    void SetAnimationData(BSFaceGenAnimationData* apAnimData);

    uint64_t uiUnknown138;   // meaning unknown
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    unsigned int uiUnknown178;   // meaning unknown
    unsigned short usFlags;   // src: reasoned
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    ~BSTScatterTableBase();

public:
    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 256> > type;
};


template <class K, class V, template <class, class> class Table>
class BSTHashMap : public BSTHashMapTraits<K, V>, public Table<K, V>::type
{
};

extern const char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;   // the clone map's end-of-chain marker
extern const char BSTScatterTableKernel_deadbeef_NiObject_bool_256;   // the processed map's end-of-chain marker
extern unsigned int NiObjectNET_ms_eCopyType;   // default copy type
extern char NiObjectNET_ms_cAppendCharacter;   // default append character

// src: PC_PDB_2019 (class name); the field names are reasoned.
class NiCloningProcess
{
public:
    BSTHashMap<NiObject*, NiObject*, BSTDefaultScatterTable> kCloneMap;
    BSTHashMap<NiObject*, bool, BSTDefaultScatterTable> kProcessMap;
    unsigned int eCopyType;
    char cAppendChar;
    NiPoint3 kScale;
};

// src: reasoned; the actor base flags follow the base data component's vtable.
struct ACTOR_BASE_DATA
{
    unsigned int iActorBaseFlags;
};

class TESActorBaseData : public BaseFormComponent
{
public:
    ACTOR_BASE_DATA actorData;
};

class TESBoundObject : public TESForm
{
public:
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
};

class TESNPC : public TESBoundObject, public TESActorBaseData
{
public:
    bool GetFaceGenGeomFileName(char* apBuffer) const;
};

namespace TESModelDB
{
    bool ExistsIn(const char* apName);
}

int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0   // src: reasoned
    };

    struct ID
    {
        ID(const char* apName);

        unsigned int uiFile;   // src: reasoned
        unsigned int uiExt;   // src: reasoned
        unsigned int uiDir;   // src: reasoned
    };

    struct DAP;

    struct EntryBase
    {
    };

    class EntryDBBaseUtil
    {
    public:
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
    };

    template <class T> class EntryDB;
    template <class T, class D> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class U>
    class Entry : public EntryBase
    {
    public:
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
        uint64_t uiUnknown18;   // meaning unknown
        T data;   // src: reasoned
    };

    template <class T, class A, class P, unsigned int N> struct EntryCacheTraits {};
}

namespace BSModelDB
{
    struct DBTraits;

    // src: reasoned; the processed name follows a 260-character buffer.
    class NameContext
    {
    public:
        NameContext(const char* apName);
        ~NameContext();

        char acBuffer[260];
        const char* pName;
    };
}

namespace BSResource
{
    typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;
    typedef EntryCacheTraits<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs, DAP, 64> ModelCacheTraits;

    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T* apEntry);

        T* pEntry;
    };
}

typedef BSResource::RHandleType<BSResource::ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSFaceGenUtils
{
    bool BuildHeadNodeForNPC(const TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned, ModelHandle& arhFaceGenGeomHandle);
}

namespace BSResource
{
    template <class Traits>
    class REntryCache
    {
        // the decorated name marks NoOpFunctor private static (CA), so this caller needs access
        friend bool BSFaceGenUtils::BuildHeadNodeForNPC(const TESNPC*, NiPointer<BSFaceGenNiNode>&, ModelHandle&);

    public:
        template <class F> ModelEntry* Acquire(const ID& arID, F& arFunctor);

    private:
        static void NoOpFunctor(const ModelEntry& arEntry);
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        uint64_t uiUnknown000[48];   // meaning unknown
        REntryCache<ModelCacheTraits> kCache;   // src: reasoned
    };
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;   // pinstance

// src: PC_PDB_2019 (lambda type name); captures by reference.
struct lambda_8fbaf7f885c1949773373430ed7e9b2c
{
    char (&filename)[260];
    NiPointer<NiNode>& pn;
    NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned;
    const TESNPC*& apNPC;
    bool& bfoundHead;
    bool& berror;
};

// src: PC_PDB_2019 (lambda type name)
struct lambda_2cbd58e2a8259cea535aa595cd425dc2
{
    // the closure constructor the compiler gives a lambda (it is passed as a temporary)
    lambda_2cbd58e2a8259cea535aa595cd425dc2(const TESNPC* apNPCValue, NiPointer<BSFaceGenNiNode>& aspOut, NiPointer<NiNode>& apn, lambda_8fbaf7f885c1949773373430ed7e9b2c& abuildNode)
        : apNPC(apNPCValue), aspOutNodeSkinned(aspOut), pn(apn), buildNode(abuildNode) {}

    const TESNPC* apNPC;
    NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned;
    NiPointer<NiNode>& pn;
    lambda_8fbaf7f885c1949773373430ed7e9b2c& buildNode;
};

void BSFaceGenUtils_lambda_8fbaf7f8_operator_call(lambda_8fbaf7f885c1949773373430ed7e9b2c* apLambda);
bool BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2(BSResource::EntryDB<BSModelDB::DBTraits>* apDB, ModelHandle& arHandle, const lambda_2cbd58e2a8259cea535aa595cd425dc2& arCreate);
void NiPointer_BSFaceGenNiNode_operator_assign(NiPointer<BSFaceGenNiNode>* apPointer, NiObject* apObject);

// src: PC_PDB_2019 0x14068b3b0
bool BSFaceGenUtils::BuildHeadNodeForNPC(const TESNPC* apNPC, NiPointer<BSFaceGenNiNode>& aspOutNodeSkinned, ModelHandle& arhFaceGenGeomHandle)
{
    char filename[260];
    bool bfoundHead = false;
    if (apNPC->GetFaceGenGeomFileName(filename) && TESModelDB::ExistsIn(filename))
    {
        bool berror = false;
        NiPointer<NiNode> pn;
        lambda_8fbaf7f885c1949773373430ed7e9b2c buildNode = { filename, pn, aspOutNodeSkinned, apNPC, bfoundHead, berror };
        bool bbuildNow = (apNPC->actorData.iActorBaseFlags >> 5) & 1;   // src: reasoned
        if (!bbuildNow)
        {
            char processedfilename[260];
            FormatTextBuffer(processedfilename, 260, "%s.p", filename);
            BSModelDB::NameContext ctx(processedfilename);
            BSResource::ID id(ctx.pName);
            BSResource::ErrorCode eResult = static_cast<BSResource::ErrorCode>(8);
            BSResource::ModelEntry* pEntry = BSTSingletonSDMBase_pinstanceS_BSModelDB->kCache.Acquire(id, BSResource::REntryCache<BSResource::ModelCacheTraits>::NoOpFunctor);
            if (pEntry)
            {
                if (arhFaceGenGeomHandle.pEntry == pEntry)
                    arhFaceGenGeomHandle = 0;
                eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
            }
            arhFaceGenGeomHandle = pEntry;
            if (eResult == BSResource::RC_OK
                || !BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_2cbd58e2(BSTSingletonSDMBase_pinstanceS_BSModelDB, arhFaceGenGeomHandle, lambda_2cbd58e2a8259cea535aa595cd425dc2(apNPC, aspOutNodeSkinned, pn, buildNode)))
            {
                pn = arhFaceGenGeomHandle.pEntry->data;
                if (pn->m_kChildren.m_usESize > 0)
                {
                    NiCloningProcess cloneData;
                    cloneData.kCloneMap.uiSize = 0;
                    cloneData.kCloneMap.uiFree = 0;
                    cloneData.kCloneMap.uiLastFree = 0;
                    cloneData.kCloneMap.pTerminator = (BSTScatterTableEntry<NiObject*, NiObject*, BSTScatterTableDefaultKVStorage>*)&BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
                    cloneData.kCloneMap.pTable = 0;
                    cloneData.kProcessMap.uiSize = 0;
                    cloneData.kProcessMap.uiFree = 0;
                    cloneData.kProcessMap.uiLastFree = 0;
                    cloneData.kProcessMap.pTerminator = (BSTScatterTableEntry<NiObject*, bool, BSTScatterTableDefaultKVStorage>*)&BSTScatterTableKernel_deadbeef_NiObject_bool_256;
                    cloneData.kProcessMap.pTable = 0;
                    cloneData.eCopyType = NiObjectNET_ms_eCopyType;
                    cloneData.cAppendChar = NiObjectNET_ms_cAppendCharacter;
                    cloneData.kScale.x = cloneData.kScale.y = cloneData.kScale.z = 1.0f;
                    NiPointer_BSFaceGenNiNode_operator_assign(&aspOutNodeSkinned, pn->Clone(cloneData));
                    bool bnoAnimation = (apNPC->actorData.iActorBaseFlags >> 20) & 1;   // src: reasoned
                    if (aspOutNodeSkinned && !bnoAnimation)
                    {
                        aspOutNodeSkinned->SetAnimationData(new BSFaceGenAnimationData);
                        aspOutNodeSkinned->usFlags |= 4;
                    }
                }
                bfoundHead = true;
            }
        }
        else
        {
            BSFaceGenUtils_lambda_8fbaf7f8_operator_call(&buildNode);
        }
    }
    return bfoundHead;
}
}   // namespace ns_BSFaceGenUtils_BuildHeadNodeForNPC

// @f4 0x14068b6e0  shared/facegen/BSFaceGenUtils.cpp:1531
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_PrepareHeadPart {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

class TESModel : public BaseFormComponent {
public:
    virtual const char *GetModel() const;
    BSFixedString cModel;
    char resources[32];
};
class TESModelTri : public TESModel {};
class TESTexture : public BaseFormComponent {
public:
    BSFixedString TextureName;
};
class BSLightingShaderProperty;
class BSShaderData {
public:
    void ApplyWetnessMaterialData(BSLightingShaderProperty *);
};
class BGSTextureSet {
public:
    enum TexType { Diffuse = 0 };
    TESTexture *GetTESTexture(TexType);
    char formAndBounds[0x78];
    BSFixedString cMaterialName;
    char texturesAndFiles[0xf0];
    BSShaderData MaterialData;
};
class TESFullName : public BaseFormComponent {
public:
    BSFixedString cFullName;
};
class BGSModelMaterialSwap : public TESModel {
public:
    char materialSwap[16];
};
class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    char cFlags;
    int eType;
    char ExtraParts[24];
    BGSTextureSet *pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    char colorRaceAndConditions[24];
    BSFixedString cFormEditorID;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned>(cFlags) >> bit) & 1; }
};
struct FaceRelatedData {
    char faceData[0x60];
    BSFixedString WrinkleMapPath;
};
class TESRace : public TESForm {
public:
    char raceData[0x678];
    FaceRelatedData *pFaceRelatedData[2];
};
struct HeadRelatedData {
    void *pHairColor;
    void *pFacialHairColor;
    BGSTextureSet *pFaceDetails;
};
class TESActorBase : public TESForm {
public:
    SEX GetSex() const;
};
class TESNPC : public TESActorBase {
public:
    BGSTextureSet *GetBodyTextureSet() const;
    char actorData[0x198];
    TESRace *race;
    char npcData[0x88];
    HeadRelatedData *headRelatedData;
    BGSTextureSet *GetFaceDetails() const { return headRelatedData ? headRelatedData->pFaceDetails : 0; }
};
extern int BSsprintf(char *, size_t, const char *, ...);
class NiObject : public NiRefObject {
public:
    virtual const void *GetRTTI() const;
    NiObject *Clone();
};
class NiObjectNET : public NiObject {
public:
    NiExtraData *GetExtraData(const BSFixedString &) const;
    bool AddExtraData(NiExtraData *);
};
class NiAVObject : public NiObjectNET {};
namespace BSClothUtils {
void CacheCurrentAVObjectName(NiAVObject &);
};
class BSTriShape : public NiAVObject {
public:
    // The two segment accessors follow the inherited virtual slots.
    virtual void ObjectSlot3();
    virtual void ObjectSlot4();
    virtual void ObjectSlot5();
    virtual void ObjectSlot6();
    virtual void ObjectSlot7();
    virtual void ObjectSlot8();
    virtual void ObjectSlot9();
    virtual void ObjectSlot10();
    virtual void ObjectSlot11();
    virtual void ObjectSlot12();
    virtual void ObjectSlot13();
    virtual void ObjectSlot14();
    virtual void ObjectSlot15();
    virtual void ObjectSlot16();
    virtual void ObjectSlot17();
    virtual void ObjectSlot18();
    virtual void ObjectSlot19();
    virtual void ObjectSlot20();
    virtual void ObjectSlot21();
    virtual void ObjectSlot22();
    virtual void ObjectSlot23();
    virtual void ObjectSlot24();
    virtual void ObjectSlot25();
    virtual void ObjectSlot26();
    virtual void ObjectSlot27();
    virtual void ObjectSlot28();
    virtual void ObjectSlot29();
    virtual void ObjectSlot30();
    virtual void ObjectSlot31();
    virtual void ObjectSlot32();
    virtual void ObjectSlot33();
    virtual void ObjectSlot34();
    virtual void ObjectSlot35();
    virtual void ObjectSlot36();
    virtual void ObjectSlot37();
    virtual void ObjectSlot38();
    virtual void ObjectSlot39();
    virtual void ObjectSlot40();
    virtual void ObjectSlot41();
    virtual void ObjectSlot42();
    virtual void ObjectSlot43();
    virtual void ObjectSlot44();
    virtual void ObjectSlot45();
    virtual void ObjectSlot46();
    virtual void ObjectSlot47();
    virtual void ObjectSlot48();
    virtual void ObjectSlot49();
    virtual void ObjectSlot50();
    virtual void ObjectSlot51();
    virtual void ObjectSlot52();
    virtual void ObjectSlot53();
    virtual void ObjectSlot54();
    virtual void ObjectSlot55();
    virtual void ObjectSlot56();
    virtual void ObjectSlot57();
    virtual void ObjectSlot58();
    virtual NiObject *GetSegmentData();
    virtual void SetSegmentData(NiObject *);
    char geometry[0x128];
    BSLightingShaderProperty *shaderProperty;
};
class NiTexture : public NiObject {};
class BSLightingShaderProperty : public NiObject {
public:
    void SetDiffuseTexture(NiTexture *);
};
class BSFaceGenNiNode;
struct NodeMethods {
    void *nodeMethods[58];
    void (*AttachChild)(BSFaceGenNiNode *, BSTriShape *, bool);
};
class BSFaceGenNiNode {
public:
    NodeMethods *methods;
};
class BSFaceGenModel : public NiRefObject {
public:
    BSFaceGenModelMeshData *spMeshData;
    bool ApplyMorphToNewMesh(const BSFixedString &, TESModelTri *, NiPointer<BSTriShape> &, float);
};
class BSFaceGenManager {
public:
    void GetFaceGenModel(const char *, const char *, NiPointer<BSFaceGenModel> &, bool, bool, bool, const char *);
};
extern BSFaceGenManager *BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern BSFixedString BSClothExtraData_ExtraDataStr;
extern const char BSLightingShaderProperty_ms_RTTI[];
class TES {
public:
    void CreateTextureImage(const char *, NiPointer<NiTexture> &, bool, bool, bool);
};
extern TES *tes_2;
// The call passes the editor ID directly to the rvalue overload.
extern void NiObjectNET_SetName(NiObjectNET *, BSFixedString &&);

namespace BSFaceGenUtils {
// src: PC_PDB_2019 0x14068b6e0
void PrepareHeadPart(BSFaceGenNiNode *apFaceNode, BGSHeadPart *apHeadPart, const TESNPC *apNPC, bool abChargen) {
    NiPointer<BSFaceGenModel> pmodelFG;
    NiPointer<NiTexture> sptexBase;
    NiPointer<BSTriShape> spshape;
    if (apHeadPart && apHeadPart->cModel.QLength() && apHeadPart->GetModel()) {
        TESModel &model = *apHeadPart;
        const char *wrinkle;
        bool face = apHeadPart->eType == ::BGSHeadPart::HeadPartFace;
        if (face) {
            TESRace *race = apNPC->race;
            FaceRelatedData *data = race->pFaceRelatedData[apNPC->GetSex()];
            if (data)
                wrinkle = data->WrinkleMapPath.QString();
            else
                wrinkle = 0;
        } else
            wrinkle = 0;
        if (abChargen) {
            TESModelTri *tri = &apHeadPart->MorphsA[1];
            const char *chargen = apHeadPart->ChargenModel.GetModel();
            BSFaceGenManager *manager = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
            manager->GetFaceGenModel(chargen, tri->GetModel(), pmodelFG, true, false, face, wrinkle);
        }
        if (!pmodelFG) {
            BSFaceGenManager *manager = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
            manager->GetFaceGenModel(model.GetModel(), apHeadPart->MorphsA[1].GetModel(), pmodelFG, true, false,
                                     face, wrinkle);
        }
        if (pmodelFG) {
            char strgenderMorph[4096];
            TESRace *race = apNPC->race;
            const char *gender = apNPC->GetSex() == 0 ? "Male" : "Female";
            BSsprintf(strgenderMorph, sizeof(strgenderMorph), "%s%s", race->GetFormEditorID(), gender);
            BSFixedString sgenderMorphName(strgenderMorph);
            pmodelFG->ApplyMorphToNewMesh(sgenderMorphName, &apHeadPart->MorphsA[2], spshape, 1.0f);
        }
        if (spshape) {
            NiObject *segment = spshape->GetSegmentData();
            if (segment) {
                spshape->SetSegmentData(segment->Clone());
            }
            BSFaceGenModelMeshData *data = pmodelFG->spMeshData;
            if (data && data->spModelRoot) {
                NiExtraData *extra = data->spModelRoot->GetExtraData(BSClothExtraData_ExtraDataStr);
                if (extra) {
                    BSClothUtils::CacheCurrentAVObjectName(*spshape);
                    spshape->AddExtraData(extra);
                }
            }
            NiObjectNET_SetName(spshape, static_cast<BSFixedString &&>(apHeadPart->cFormEditorID));
            BSLightingShaderProperty *prop = spshape->shaderProperty;
            if (prop && prop->GetRTTI() == BSLightingShaderProperty_ms_RTTI) {
                BGSTextureSet *set = 0;
                TESTexture *tex = 0;
                if (apHeadPart->eType == ::BGSHeadPart::HeadPartFace && apNPC) {
                    set = apNPC->GetFaceDetails();
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (apHeadPart->HasFlag(5) && apNPC) {
                    set = apNPC->GetBodyTextureSet();
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (!set || !tex) {
                    set = apHeadPart->pTextureSet;
                    if (set)
                        tex = set->GetTESTexture(BGSTextureSet::Diffuse);
                }
                if (set) {
                    if (tex && tex->TextureName.QLength()) {
                        const char *name = tex->TextureName.QString();
                        tes_2->CreateTextureImage(name, sptexBase, false, false, true);
                        if (sptexBase)
                            prop->SetDiffuseTexture(sptexBase);
                    }
                    if (set->cMaterialName.QLength())
                        set->MaterialData.ApplyWetnessMaterialData(prop);
                }
            }
            apFaceNode->methods->AttachChild(apFaceNode, spshape, true);
            pmodelFG = 0;
            sptexBase = 0;
            spshape = 0;
        }
    }
}
} // namespace BSFaceGenUtils
}   // namespace ns_BSFaceGenUtils_PrepareHeadPart
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14068bc70  shared/facegen/BSFaceGenUtils.cpp:1701
namespace ns_BSFaceGenUtils_PrepareHeadGeometry {
// src: PC_PDB_2019 0x14068bc70

class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

class NiRTTI;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long uiRefCount;
};


struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apObject);

    T* pPtr;
};

class BSGeometry;

class NiObjectNET : public NiRefObject {
public:
    bool AddExtraData(NiExtraData* apExtraData);
};

class BSShaderProperty : public NiRefObject {
public:
    void SetMaterial(BSShaderMaterial* apMaterial, bool abUnique);

    char pad10[0x48];
    BSShaderMaterial* pMaterial;
};

extern const NiRTTI BSLightingShaderProperty_ms_RTTI;

class NiAVObject : public NiObjectNET {
public:
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void Unk08();
    virtual void IsTriStrips();
    virtual BSGeometry* IsGeometry();
};

class BSGeometry : public NiAVObject {
public:
    char pad10[0x128];
    BSShaderProperty* pShaderProperty;
};

struct FffTriFileDataS;

struct BSFaceGenTriData {
    char pad00[0x10];
    char kData[0x48];
    void* pMorphs;
};

struct BSFaceGenMorphData {
    char pad00[0x20];
    BSFaceGenTriData* pTriData;
};

class BSFaceGenModelMeshData {
public:
    BSFaceGenModelMeshData();
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    void* pVTable;
    uint64_t uiRefCount;
    NiPointer<BSGeometry> spGeometry;
    BSFaceGenMorphData* pMorphData;
    uint64_t spCharGenMorphs_m_pObject;
};

class BSFaceGenModel {
public:
    BSFaceGenModel();
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    uint64_t unk00;
    uint64_t unk08;
    BSTSmartPointer<BSFaceGenModelMeshData> spMeshData;
    uint64_t unk18;
};

class BSFaceGenModelExtraData {
public:
    BSFaceGenModelExtraData(BSFaceGenModel* apModel);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    operator NiExtraData*() { return (NiExtraData*)this; }

    char pad00[0x420];
};

class BSFaceGenBaseMorphExtraData {
public:
    BSFaceGenBaseMorphExtraData(BSGeometry* apGeometry, const FffTriFileDataS& arData);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    operator NiExtraData*() { return (NiExtraData*)this; }

    char pad00[0x28];
};

class TESModel {
public:
    virtual ~TESModel();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual const char* GetModel() const;

    char pad08[0x28];
};

class TESModelTri : public TESModel {
};

class BGSHeadPart {
public:
    char pad00[0xc8];
    TESModelTri MorphsA[3];
};

class TESNPC {
public:
    bool GetFlag20() const { return (uiFlags70 >> 20) & 1; }

    char pad00[0x70];
    uint32_t uiFlags70;
};

namespace BSFaceGenUtils {
    void LoadFaceGenMorphData(BSFaceGenModelMeshData* apMeshData, const char* apFileName, bool abFlag);
    void PrepareHeadGeometry(const TESNPC* apNPC, NiAVObject* apHeadGeometry, const BGSHeadPart* apHeadPart);
}

void BSFaceGenUtils::PrepareHeadGeometry(const TESNPC* apNPC, NiAVObject* apHeadGeometry, const BGSHeadPart* apHeadPart)
{
    BSGeometry* pGeometry = apHeadGeometry->IsGeometry();
    if (pGeometry) {
        BSFaceGenModel* pModel = new BSFaceGenModel();
        BSFaceGenModelMeshData* pMeshData = new BSFaceGenModelMeshData();
        pMeshData->spGeometry = pGeometry;
        if (!apNPC->GetFlag20()) {
            const TESModelTri* pMorph = &apHeadPart->MorphsA[1];
            if (pMorph)
                LoadFaceGenMorphData(pMeshData, pMorph->GetModel(), false);
            if (pMeshData->pMorphData && pMeshData->pMorphData->pTriData && pMeshData->pMorphData->pTriData->pMorphs) {
                BSFaceGenBaseMorphExtraData* pExtra = new BSFaceGenBaseMorphExtraData(pMeshData->spGeometry, *(const FffTriFileDataS*)pMeshData->pMorphData->pTriData->kData);
                if (pExtra)
                    apHeadGeometry->AddExtraData(*pExtra);
            }
        }
        pModel->spMeshData = pMeshData;
        apHeadGeometry->AddExtraData(*new BSFaceGenModelExtraData(pModel));
        BSShaderProperty* pProperty = pGeometry->pShaderProperty;
        if (pProperty && pProperty->GetRTTI() == &BSLightingShaderProperty_ms_RTTI)
            pProperty->SetMaterial(pProperty->pMaterial, true);
    }
}
}   // namespace ns_BSFaceGenUtils_PrepareHeadGeometry

// @f4 0x14068bfc0  shared/facegen/BSFaceGenUtils.cpp:1775
namespace ns_BSFaceGenUtils_PrepareHeadPartForShaders {
// src: PDB 1.10.155 (class layouts and virtual methods)
struct NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiTimeController;
class NiExtraDataContainer;
class NiUpdateData;
class PerformOpFunc;
class NiCollisionObject;
class NiAlphaProperty;
class NiProperty;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object) {
            const unsigned int count = _InterlockedDecrement(reinterpret_cast<long*>(&object->m_uiRefCount));
            if (count == 0)
                object->DeleteThis();
        }
    }

    T* m_pObject;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual const NiNode* IsNode() const;
    virtual NiNode* IsNode();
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
    virtual bool RegisterStreamables(NiStream&);
    virtual void SaveBinary(NiStream&);
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void PostLinkObject(NiStream&);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup*);
    virtual NiControllerManager* IsNiControllerManager();
};

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};


struct NiPoint4 {
    float x, y, z, w;
};



class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


class NiAVObject : public NiObjectNET {
public:
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiPointer<NiCollisionObject> m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType;
    unsigned char cMeshLODFadingLevel;
    unsigned char ucCurrentMeshLODLevel;
    unsigned char ucPreviousMeshLODLevel;
};

class BSGeometry : public NiAVObject {
public:
    unsigned int UpdateShaderProperty();
    NiBound kModelBound;
    NiPointer<NiProperty> spProperties[2];
};

class BSTriShape : public BSGeometry {};
class NiNode : public NiAVObject {};
class BSFaceGenNiNode : public NiNode {};

class NiProperty : public NiObjectNET {
public:
    virtual int Type();
    virtual void Update(NiUpdateData&);
};

class NiShadeProperty : public NiProperty {
public:
    virtual bool SetupGeometry(BSGeometry*);
};

extern void* AllocateDefaultAlignedBytes(size_t size);
extern void FreeDefaultAlignedAllocation(void* memory);

template <class T, class Base>
class NiTFlags {
public:
    T Flags;
};

class NiAlphaProperty : public NiProperty {
public:
    enum {
        SRC_BLEND_MASK = 0x1e,
        SRC_BLEND_POS = 1,
        DEST_BLEND_MASK = 0x1e0,
        DEST_BLEND_POS = 5,
        TEST_ENABLE_MASK = 0x200
    };
    enum AlphaFunction {
        ALPHA_SRCALPHA = 6,
        ALPHA_INVSRCALPHA = 7
    };

    void SetSrcBlendMode(AlphaFunction mode)
    {
        SetField(mode, SRC_BLEND_MASK, SRC_BLEND_POS);
    }

    void SetDestBlendMode(AlphaFunction mode)
    {
        SetField(mode, DEST_BLEND_MASK, DEST_BLEND_POS);
    }

    void SetAlphaTesting(bool enabled)
    {
        if (enabled)
            m_uFlags.Flags |= TEST_ENABLE_MASK;
        else
            m_uFlags.Flags &= ~TEST_ENABLE_MASK;
    }

    void SetField(unsigned short value, unsigned short mask, unsigned short position)
    {
        m_uFlags.Flags = (m_uFlags.Flags & ~mask) | (value << position);
    }

    NiAlphaProperty();
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
    static void operator delete(void* memory) { FreeDefaultAlignedAllocation(memory); }
    NiTFlags<unsigned short, NiProperty> m_uFlags;
    unsigned char m_ucAlphaTestRef;
};

class BSEffectShaderData;
class BSShaderAccumulator;
class BSRenderPass;
class BSShaderMaterial;
class NiTexture;
class BSTextureSet;
class BSShaderProperty;


class BSShaderMaterial : public BSIntrusiveRefCounted {
public:
    virtual ~BSShaderMaterial();
    virtual BSShaderMaterial* Create();
    virtual void CopyMembers(const BSShaderMaterial*);
    virtual unsigned int ComputeCRC32(unsigned int, bool);
    virtual BSShaderMaterial* GetDefault();
    virtual unsigned int GetFeature() const;

    NiPoint2 kTexCoordOffset[2];
    NiPoint2 kTexCoordScale[2];
    unsigned int uiHashKey;
    unsigned int uiUniqueCode;
};


class BSLightingShaderMaterialBase : public BSShaderMaterial {
public:
    NiColor kSpecularColor;
    NiPointer<NiTexture> spDiffuseTexture;
    NiPointer<NiTexture> spNormalTexture;
    NiPointer<NiTexture> spRimSoftLightingTexture;
    NiPointer<NiTexture> spSmoothnessSpecMaskTexture;
    NiPointer<NiTexture> spLookupTexture;
    unsigned int eTextureClampMode;
    NiPointer<BSTextureSet> spTextureSet;
    float fMaterialAlpha;
    float fRefractionPower;
    float fSmoothness;
    float fSpecularColorScale;
    float fFresnelPower;
    float fWetnessControl_SpecScale;
    float fWetnessControl_SpecPowerScale;
    float fWetnessControl_SpecMin;
    float fWetnessControl_EnvMapScale;
    float fWetnessControl_FresnelPower;
    float fWetnessControl_Metalness;
    float fSubSurfaceLightRolloff;
    float fRimLightPower;
    float fBackLightPower;
    float fLookupScale;
    unsigned int LoadTextureSetLock;
};

class BSLightingShaderMaterialSkinTint : public BSLightingShaderMaterialBase {
public:
    NiColorA kTintColor;
};

class BSShaderProperty : public NiShadeProperty {
public:
    struct RenderPassArray {
        BSRenderPass* pPassList;
    };
    class ForEachVisitor;
    enum EShaderPropertyFlag {
        BSSP_FLAG_FACE = 10,
        BSSP_FLAG_ALPHA_TEST = 57
    };
    enum TextureTypeEnum {
        TEXTYPE_NORMAL = 1,
        TEXTYPE_SMOOTHSPEC = 7
    };

    virtual RenderPassArray* GetRenderPasses(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_ShadowMapOrMask(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual RenderPassArray* GetRenderPasses_LocalMap(BSGeometry*, unsigned int, BSShaderAccumulator*);
    virtual BSRenderPass* CreateVatsMaskRenderPass(BSGeometry*);
    virtual unsigned short GetNumberofPasses(BSGeometry*);
    virtual BSRenderPass* GetRenderDepthPass(BSGeometry*);
    virtual bool CanMerge(const BSShaderProperty*);
    virtual void SetMaterialAlpha(float);
    virtual float QMaterialAlpha();
    virtual const BSFixedString& GetRootName();
    virtual int ForEachTexture(ForEachVisitor&);
    virtual int QShader();
    virtual void ClearUnusedMaterialValues();
    virtual BSShaderProperty* ClarifyShader(BSGeometry*, bool, bool);
    virtual NiTexture* GetBaseTexture();
    virtual RenderPassArray* GetWaterFogPassList(BSGeometry*);
    virtual bool AcceptsEffectData();
    virtual void PrecacheTextures();

    void SetFlag(unsigned int flag, bool enabled);
    float fAlpha;
    int iLastRenderPassState;
    uint64_t ulFlags;
    RenderPassArray kRenderPassList;
    RenderPassArray kDebugRenderPassList;
    BSFadeNode* pFadeNode;
    BSEffectShaderData* pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSLightingShaderProperty : public BSShaderProperty {};
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;

class TESForm;
class TESFileArray;
class TESConditionItem;
class BGSTextureSet;

namespace BSResource {
struct ID;
}


class TESForm : public BaseFormComponent {
public:
    struct TESFileContainer {
        const TESFileArray* pArray;
    } SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESFullName : public BaseFormComponent {
public:
    const void* strFullName;
};

class TESModel : public BaseFormComponent {
public:
    virtual const char* GetModel() const;
    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};


class TESModelTri : public TESModel {};

class TESCondition {
public:
    TESConditionItem* pHead;
};


class BGSColorForm : public TESForm, public TESFullName {
public:
    enum { UseRemappingIndex = 1 << 1 };
    float fRemappingIndex;
    TESCondition Conditions;
    unsigned int uiFlags;
};

class BGSHeadPart : public TESForm, public TESFullName, public BGSModelMaterialSwap {
public:
    enum HeadPartType { HeadPartFace = 1 };
    enum {
        ClearFaceShaderFlag = 1 << 4,
        UseBodyTextureSet = 1 << 5
    };
    char cFlags;
    HeadPartType eType;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> ExtraParts;
    BGSTextureSet* pTextureSet;
    TESModel ChargenModel;
    TESModelTri MorphsA[3];
    BGSColorForm* pColorForm;
    BGSListForm* pValidRaces;
    TESCondition ChargenConditions;
    BSFixedString cFormEditorID;
};

class TESNPC;
class TESRace;
class TESObjectARMO;
class TESLevItem;
class BGSVoiceType;
class TESGlobal;
class TESPackage;
class BGSTerminal;
class TESClass;
class DestructibleObjectData;
class BGSTransform;
class BGSArtObject;
class BGSSoundDescriptorForm;
class ActorValueInfo;
class TESObjectWEAP;
class TESQuest;
class BGSExplosion;
namespace BGSCharacterTint {
class Entry;
}

enum SEX { SEX_NONE = -1, SEX_MALE, SEX_FEMALE, SEX_COUNT };

struct NiNPShortPoint3 {
    short x, y, z;
};

namespace BGSMod {
namespace Template {
class Item;

class Items : public BaseFormComponent {
public:
    BSTArray<Item*, BSTArrayHeapAllocator> ItemA;
};
}
}

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent {};

class TESBoundObject : public TESForm {
public:
    struct BOUND_DATA {
        NiNPShortPoint3 BoundMin, BoundMax;
    } BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};



class TESActorBaseData : public BaseFormComponent {
public:
    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem* pDeathItem;
    BGSVoiceType* pVoiceType;
    TESForm* pBaseTemplateForm;
    TESForm** ppTemplateFormA;
    TESGlobal* pLegendChance;
    TESForm* pLegendTemplate;
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESSpellList : public BaseFormComponent {
public:
    class SpellData;
    SpellData* pSpellData;
};

struct AIDATA_GAME {
    unsigned int cAggression : 2;
    unsigned int cConfidence : 3;
    unsigned int cEnergy : 8;
    unsigned int cMorality : 2;
    unsigned int cUnused : 3;
    unsigned int cAssistance : 2;
    unsigned int bAggroRadius : 1;
    unsigned short uiAggroRadius[3];
    unsigned int bNoSlowApproach : 1;
};

class TESAIForm : public BaseFormComponent {
public:
    AIDATA_GAME AIData;
    BSSimpleList<TESPackage*> AIPackList;
};



class BGSSkinForm : public BaseFormComponent {
public:
    TESObjectARMO* pFormSkin;
};



class BGSAttackDataForm : public BaseFormComponent {
public:
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

struct PerkRankData;


class BGSPropertySheet : public BaseFormComponent {
public:
    struct Property;
    BSTArray<Property, BSTArrayHeapAllocator>* pProperties;
};

class TESActorBase : public TESBoundObject, public TESActorBaseData, public TESContainer,
                     public TESSpellList, public TESAIForm, public TESFullName,
                     public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm,
                     public BGSPerkRankArray, public BGSPropertySheet {};

class TESRaceForm : public BaseFormComponent {
public:
    TESRace* pFormRace;
};




struct MenuOpenCloseEvent;



template <int Type>
class BGSTypedKeywordValueArray {
public:
    BGSTypedKeywordValue<Type>* pArray;
    unsigned int uiSize;
};

class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};

struct NPC_DATA {
    short sAutoCalcHealth;
    short sAutoCalcActionPoints;
    unsigned short usFarDistance;
    unsigned char cGearedUpWeapons;
};

class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection,
               public BGSForcedLocRefType, public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    struct HeadRelatedData {
        BGSColorForm* pHairColor;
        BGSColorForm* pFacialHairColor;
        BGSTextureSet* pFaceDetails;
    };

    SEX GetSex();
    const BGSColorForm* GetHairColor() const;
    BGSTextureSet* GetBodyTextureSet() const;
    void CalculateBodyTintColor(NiColorA&, BGSCharacterTint::Entry*, bool, bool);

    BGSAttachParentArray AttachParents;
    NPC_DATA data;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
};

class TESDescription : public BaseFormComponent {
public:
    unsigned int uiFileOffset;
    unsigned int uiChunkOffset;
    unsigned int DescriptionText;
};


class BGSTextureModel : public TESModel {};

struct RACE_DATA {
    float fHeight[SEX_COUNT];
    NiPoint3 kWeight[SEX_COUNT];
    int iFlags;
    float fAccelerate;
    float fDecelerate;
    int eRaceSize;
    int eHeadObject;
    int eHairObject;
    int eBeardObject;
    float fInjuredHealthPercent;
    int eShieldObject;
    int eBodyObject;
    float fAimAngleTolerance;
    float fFlightRadius;
    float fAngleAccelerate;
    float fAngleTolerance;
    unsigned int uiFlags2;
    NiPoint3 MountOffset;
    NiPoint3 DismountOffset;
    NiPoint3 MountCameraOffset;
    int ePipboyObject;
    short sXPValue;
    BGSExplosion* pOnCrippleExplosion;
    BGSDebris* pOnCrippleGenericDebris;
    BGSImpactDataSet* pOnCrippleImpactDataSet;
    float fOnCrippleGenericDebrisScale;
    unsigned char cOnCrippleGenericDebrisCount;
    unsigned char cOnCrippleDecalCount;
    BGSExplosion* pDismemberExplosion;
    BGSDebris* pDismemberGenericDebris;
    BGSImpactDataSet* pDismemberImpactDataSet;
    float fDismemberGenericDebrisScale;
    unsigned char cDismemberGenericDebrisCount;
    unsigned char cDismemberDecalCount;
    BGSExplosion* pExplosion;
    BGSDebris* pExplosionGenericDebris;
    BGSImpactDataSet* pExplosionImpactDataSet;
    float fExplosionGenericDebrisScale;
    unsigned char cExplosionGenericDebrisCount;
    unsigned char cExplosionDecalCount;
    BGSExplosion* pSubsegmentExplosion;
    float fMaxPitch;
    float fMaxRoll;
    float fDefaultHeadHeight;
};

struct EquipSlotData;
struct BSFaceGenRaceSliderEntry;

class FaceGenRaceSliders {
    struct Table {
        struct Kernel {
            struct Traits {};
            struct HashPolicy {};
            Traits traits;
            HashPolicy hashPolicy;
            unsigned int uiSize;
            unsigned int uiFree;
            unsigned int uiLastFree;
            BSFaceGenRaceSliderEntry* pTerminator;
        } kernel;
        struct ScatterHeapAllocator {} allocator;
        BSFaceGenRaceSliderEntry* pTable;
    };
    struct Traits {};
    Traits traits;
    Table table;
};

class TESRace : public TESForm, public TESFullName, public TESDescription, public TESSpellList,
                public BGSSkinForm, public BGSBipedObjectForm, public BGSKeywordForm,
                public BGSAttackDataForm, public BGSPropertySheet, public BGSPreloadable {
public:
    struct FaceRelatedData {
        struct TintGroups;
        TintGroups* pTintingTemplate;
        BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pFaceDetailsTextureSetsA;
        BGSTextureSet* pDefaultFaceDetailsTextureSet;
    };
    struct MOVEMENT_SPEED_OVERRIDE;

    TESModel pSkeletonModel[SEX_COUNT];
    TESModel pSkeletonChargenModel[SEX_COUNT];
    RACE_DATA Data;
    float fClampFaceGeoValue;
    float fClampFaceGeoValue2;
    BGSTextureModel pBodyTextureModels[SEX_COUNT];
    BGSBehaviorGraphModel pBehaviorGraph[SEX_COUNT];
    BSFixedString pRootBehaviorGraphName[SEX_COUNT];
    BSFixedString pBehaviorGraphProjectName[SEX_COUNT];
    BGSVoiceType* pDefaultVoiceType[SEX_COUNT];
    BGSBodyPartData* pBodyPartData;
    BGSSoundTagComponent SoundTagComponent;
    BGSAttachParentArray AttachParents;
    BSFixedString cFormEditorID;
    BGSMaterialType* pBloodImpactMaterial;
    BGSArtObject* pDismemberBlood;
    BGSTextureSet* pMeatCapTextureSet;
    BGSTextureSet* pMeatCollarTextureSet;
    BGSSoundDescriptorForm* pCorpseOpenSound;
    BGSSoundDescriptorForm* pCorpseCloseSound;
    BSFixedString cBipedObjectNameA[32];
    ActorValueInfo* pBipedObjectConditionA[32];
    BSTArray<EquipSlotData, BSTArrayHeapAllocator> EquipSlotArray;
    unsigned int uiValidEquipTypes;
    TESObjectWEAP* pUnarmedWeapon;
    TESRace* pMorphRace;
    TESRace* pArmorParentRace;
    TESQuest* pDialogueQuest;
    BSTArray<MOVEMENT_SPEED_OVERRIDE, BSTArrayHeapAllocator> SpeedOverrideA;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> pPhonemeTargetsA;
    FaceGenRaceSliders MorphSliders;
    BGSMovementType* pBaseMoveTypesA[4];
    FaceRelatedData* pFaceRelatedData[SEX_COUNT];
};

class BSFaceGenModel : public NiRefObject {};
class BSFaceGenPendingHeadData;

extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void*, bool);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char*, unsigned int*);
};

namespace BSFaceGenUtils {
class FaceGenData : public BSIntrusiveRefCounted {
public:
    ~FaceGenData();
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->uiRefCount)) == 0) {
            ptr->~T();
            MemoryManager::GetSingleton()->Deallocate(ptr, false);
        }
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }

    T* pPtr;
};

class BSFaceGenManager;
extern BSFaceGenManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;



template <class Traits, class Operation>
class BSTSingletonSDMBase : public Traits, public Operation {};


class BSFaceGenManager : public BSTSingletonSDM<BSFaceGenManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void GetFaceGenModel(const char*, const char*, NiPointer<BSFaceGenModel>&, bool, bool, bool, const char*);
    void OverrideHeadPartTextures(BGSTextureSet*, BSLightingShaderProperty*, unsigned int, bool);
    void QueueCustomizationTexturesForNPC(TESNPC*, NiAVObject*, bool, bool, BSFaceGenPendingHeadData*,
                                          const BSTSmartPointer<BSFaceGenUtils::FaceGenData,
                                                                BSTSmartPointerIntrusiveRefCount>&);
    bool bCustomFaceGenerationDisabled;
};

static_assert(sizeof(NiAlphaProperty) == 0x30, "NiAlphaProperty size");
static_assert(offsetof(BSGeometry, spProperties) == 0x130, "BSGeometry properties");
static_assert(offsetof(BSLightingShaderProperty, pMaterial) == 0x58, "BSLightingShaderProperty material");
static_assert(offsetof(BSLightingShaderMaterialBase, fLookupScale) == 0xb8, "Lookup scale");
static_assert(offsetof(BSLightingShaderMaterialSkinTint, kTintColor) == 0xc0, "Skin tint");
static_assert(sizeof(TESForm) == 0x20, "TESForm size");
static_assert(offsetof(TESModel, cModel) == 0x8, "TESModel string");
static_assert(offsetof(BGSHeadPart, cFlags) == 0x70, "Head part flags");
static_assert(offsetof(BGSHeadPart, MorphsA) == 0xc8, "Head part morphs");
static_assert(offsetof(BGSHeadPart, cFormEditorID) == 0x170, "Head part editor ID");
static_assert(offsetof(BGSColorForm, uiFlags) == 0x40, "Color flags");
static_assert(offsetof(TESNPC, actorData) == 0x70, "NPC actor data");
static_assert(offsetof(TESNPC, pFormRace) == 0x1b8, "NPC race");
static_assert(offsetof(TESNPC, pHeadRelatedData) == 0x248, "NPC face data");
static_assert(offsetof(TESRace, pFaceRelatedData) == 0x698, "Race face data");
static_assert(offsetof(BSFaceGenManager, bCustomFaceGenerationDisabled) == 1, "Custom face generation flag");

namespace BSFaceGenUtils {

// src: PC_PDB_2019 0x14068bfc0
void PrepareHeadPartForShaders(BSFaceGenNiNode* apNode, BGSHeadPart* apHeadPart,
                               TESNPC* apNPC, BSFaceGenPendingHeadData* apPendingHeadData)
{
    NiPointer<BSFaceGenModel> spmodelFG;
    if (!apHeadPart || !apHeadPart->cModel.QLength() || !apHeadPart->GetModel())
        return;

    BSFaceGenManager* manager = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
    const char* morphModel = apHeadPart->MorphsA[1].GetModel();
    const char* model = apHeadPart->GetModel();
    manager->GetFaceGenModel(model, morphModel, spmodelFG, true, false, false, 0);
    if (!spmodelFG.m_pObject)
        return;

    NiAVObject* object = apNode->GetObjectByName(apHeadPart->cFormEditorID);
    if (!object)
        return;
    BSTriShape* geometry = object->IsTriShape();
    if (!geometry)
        return;
    NiProperty* property = geometry->spProperties[1].m_pObject;
    if (!property || property->GetRTTI() != &BSLightingShaderProperty_ms_RTTI)
        return;
    BSLightingShaderProperty* lighting = static_cast<BSLightingShaderProperty*>(property);

    BGSTextureSet* texture = 0;
    const bool isFace = apHeadPart->eType == BGSHeadPart::HeadPartFace;
    if (isFace && apNPC) {
        if (apNPC->pHeadRelatedData)
            texture = apNPC->pHeadRelatedData->pFaceDetails;
        if (!texture) {
            TESRace* race = apNPC->pFormRace;
            if (race) {
                TESRace::FaceRelatedData* faceData = race->pFaceRelatedData[apNPC->GetSex()];
                if (faceData)
                    texture = faceData->pDefaultFaceDetailsTextureSet;
                else
                    texture = 0;
            } else {
                texture = 0;
            }
        }
        if ((static_cast<unsigned int>(apNPC->actorData.iActorBaseFlags) >> 24) & 1u) {
            lighting->SetFlag(BSShaderProperty::BSSP_FLAG_ALPHA_TEST, true);
            NiAlphaProperty* alpha = new NiAlphaProperty;
            alpha->SetAlphaTesting(true);
            alpha->SetSrcBlendMode(NiAlphaProperty::ALPHA_SRCALPHA);
            alpha->SetDestBlendMode(NiAlphaProperty::ALPHA_INVSRCALPHA);
            geometry->AttachProperty(alpha);
            geometry->UpdateShaderProperty();
        }
    }
    if ((static_cast<uint8_t>(static_cast<uint32_t>(apHeadPart->cFlags) >> 5) & 1) && apNPC)
        texture = apNPC->GetBodyTextureSet();
    if (!texture)
        texture = apHeadPart->pTextureSet;

    BSLightingShaderMaterialBase* material = static_cast<BSLightingShaderMaterialBase*>(lighting->pMaterial);
    unsigned int feature = 0;
    if (material)
        feature = material->GetFeature();
    const BGSColorForm* hairColor = apHeadPart->pColorForm;
    if (!hairColor && apNPC)
        hairColor = apNPC->GetHairColor();
    if (hairColor && (hairColor->uiFlags & BGSColorForm::UseRemappingIndex) > 0) {
        if (material)
            material->fLookupScale = hairColor->fRemappingIndex;
        geometry->UpdateShaderProperty();
    }

    enum { FaceMaterial = 4, SkinTintMaterial = 5 };
    switch (feature) {
    case FaceMaterial:
        if (isFace) {
            if (!BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->bCustomFaceGenerationDisabled) {
                BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->QueueCustomizationTexturesForNPC(
                    apNPC, geometry, false, true, apPendingHeadData,
                    BSTSmartPointer<FaceGenData, BSTSmartPointerIntrusiveRefCount>());
            } else {
                const unsigned int allTextureSlots = 0xffffffffu;
                BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->OverrideHeadPartTextures(texture, lighting, allTextureSlots, false);
            }
        } else if (static_cast<uint8_t>(static_cast<uint32_t>(apHeadPart->cFlags) >> 4) & 1) {
            lighting->SetFlag(BSShaderProperty::BSSP_FLAG_FACE, false);
        }
        break;
    case SkinTintMaterial:
        if (apNPC) {
            NiColorA& tint = static_cast<BSLightingShaderMaterialSkinTint*>(lighting->pMaterial)->kTintColor;
            apNPC->CalculateBodyTintColor(tint, 0, false, false);
        }
        if (texture) {
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->OverrideHeadPartTextures(texture, lighting, BSShaderProperty::TEXTYPE_NORMAL, false);
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->OverrideHeadPartTextures(texture, lighting, BSShaderProperty::TEXTYPE_SMOOTHSPEC, false);
        }
        geometry->UpdateShaderProperty();
        break;
    }
    lighting->PrecacheTextures();
}

}
}   // namespace ns_BSFaceGenUtils_PrepareHeadPartForShaders

// @f4 0x14068c3d0  shared/facegen/BSFaceGenUtils.cpp:2582
namespace ns_BSFaceGenUtils_AddBoneTint {

class NiNode;
class TESRace;

class NiAVObject
{
public:
    struct VTable
    {
        void (*refObjectAndRTTISlots[4])();
        NiNode* (*IsNode)(NiAVObject*);
    };

    const VTable* vtable;
};

class NiNode : public NiAVObject
{};

class TESObjectREFR
{
public:
    struct VTable
    {
        void (*formAndReferenceSlots[140])();
        NiAVObject* (*Get3D)(const TESObjectREFR*);
        void (*referenceSlots[4])();
        TESRace* (*GetRace)(const TESObjectREFR*);
    };

    const VTable* vtable;
};

namespace BGSCharacterMorph
{
struct TransformMinMax;

struct BoneTransformMap
{
    struct Entry
    {
        BSFixedString name;
        TransformMinMax* transform;
        Entry* next;
    };

    unsigned int hashState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* sentinel;
    const void* allocatorState;
    Entry* entries;
};

class FacialBoneRegion
{
public:
    unsigned char regionProperties[0x48];
    BoneTransformMap boneTransforms;
};
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int regionID) const;
};

namespace BSFaceGenUtils
{
namespace
{
const unsigned int MaxTintBones = 128;

struct ClearBoneTint
{};

struct FindTintBones
{
    FindTintBones(BSFixedString (&boneNames)[MaxTintBones], unsigned int& boneCount, NiNode*& sceneRoot)
        : names(boneNames), count(boneCount), root(sceneRoot)
    {}

    BSFixedString (&names)[MaxTintBones];
    unsigned int& count;
    NiNode*& root;
};

struct ApplyBoneTint
{
    ApplyBoneTint(unsigned int& boneCount, BSFixedString (&boneNames)[MaxTintBones])
        : count(boneCount), names(boneNames)
    {}

    unsigned int& count;
    BSFixedString (&names)[MaxTintBones];
};
}

void BSVisit_TraverseScenegraphGeometries_lambda_3c0bff4e(NiAVObject* object, const ClearBoneTint& tint);
void BSTScatterTableBase_ForEachImpl_lambda_1ff4ca40(const BGSCharacterMorph::BoneTransformMap& bones, const FindTintBones& tint);
void BSVisit_TraverseScenegraphGeometries_lambda_85f794f5(NiAVObject* object, const ApplyBoneTint& tint);

// src: PC_PDB_2019 0x14068c3d0
void AddBoneTint(TESObjectREFR* reference, int regionID)
{
    NiAVObject* object = reference->vtable->Get3D(reference);
    NiNode* root = object->vtable->IsNode(object);
    BSVisit_TraverseScenegraphGeometries_lambda_3c0bff4e(root, ClearBoneTint());

    if (regionID != INT_MAX)
    {
        unsigned int count = 0;
        BSFixedString pBones[MaxTintBones];
        const TESRace* race = reference->vtable->GetRace(reference);
        if (race)
        {
            const BGSCharacterMorph::FacialBoneRegion* region = race->GetFacialBoneRegion(static_cast<unsigned int>(regionID));
            if (region)
            {
                BSTScatterTableBase_ForEachImpl_lambda_1ff4ca40(region->boneTransforms, FindTintBones(pBones, count, root));
                BSVisit_TraverseScenegraphGeometries_lambda_85f794f5(root, ApplyBoneTint(count, pBones));
            }
        }
    }
}
}
}   // namespace ns_BSFaceGenUtils_AddBoneTint

// @f4 0x14068e000  shared/facegen/BSFaceGenUtils.cpp:2690
namespace ns_BSFaceGenUtils_HighlightHair_BSTriShape {
// MemoryManager singleton storage (cbuffer, initialized data) and its init fence (uiinitFence, bss).
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};



class NiExtraData : public NiRefObject {
public:
    BSFixedString m_kName;

    void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    void operator delete(void* p);
};

class NiIntegersExtraData : public NiExtraData {
public:
    NiIntegersExtraData(unsigned int uiSize, const int* piValue);

    unsigned int m_uiSize;
    int* m_piValue;
};

class NiObjectNET : public NiRefObject {
public:
    bool AddExtraData(const BSFixedString& kKey, NiExtraData* pkExtra);
    bool RemoveExtraData(const BSFixedString& kKey);
};

class NiTimeController;
class BSShaderProperty {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    int iUnknown28;
    int iLastRenderPassState;
    uint64_t uiFlags;
};

class NiSkinData;
class NiSkinPartition;
class NiSkinInstance {
public:
    void* pUnknown00;
    void* pUnknown08;
    NiSkinData* pUnknown10;
    NiSkinPartition* pUnknown18;
    unsigned int uiBoneCount;
};

class BSGeometry : public NiObjectNET {
public:
    void* pUnknown10;
    NiTimeController* pUnknown18;
    NiExtraDataContainer* pUnknown20;
    NiNode* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
    NiCollisionObject* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    BSShaderProperty* pShaderProperty;
    NiSkinInstance* pSkinInstance;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
};

class BSTriShape : public BSGeometry {
public:
    unsigned int TriangleCount;
    unsigned short VertexCount;
};

namespace BSFaceGenUtils {
    void HighlightHair(BSTriShape* phair);
}

// Extra data key the highlight indices are stored under.
extern BSFixedString bted;

// src: PC_PDB_2019 0x14068e000
void BSFaceGenUtils::HighlightHair(BSTriShape* phair)
{
    if (phair) {
        BSShaderProperty* pProperty = phair->pShaderProperty;
        if (pProperty && (pProperty->uiFlags & 2) > 0) {
            phair->RemoveExtraData(bted);
            pProperty->iLastRenderPassState = 0x7FFFFFFF;
            int pindices[128];
            unsigned int uiCount = 0;
            const unsigned int uiBones = phair->pSkinInstance->uiBoneCount;
            for (unsigned int i = 0; i < uiBones; ++i) {
                pindices[uiCount++] = i;
            }
            if (uiCount) {
                NiPointer<NiIntegersExtraData> spData(new NiIntegersExtraData(uiCount, pindices));
                phair->AddExtraData(bted, spData);
                pProperty->iLastRenderPassState = 0x7FFFFFFF;
            }
        }
    }
}
}   // namespace ns_BSFaceGenUtils_HighlightHair_BSTriShape

// @f4 0x14068e600  shared/facegen/BSFaceGenUtils.cpp:148
namespace ns_GetFaceGenModel {






extern const BSFixedString BSFaceGenModelExtraData_sTag;   // the name of the face-gen model extra data

namespace
{
    // The face-gen model attached to the geometry, or null.
    // src: PC_PDB_2019 0x14068e600
    BSFaceGenModel* GetFaceGenModel(BSTriShape* apGeom)
    {
        BSFaceGenModelExtraData* pModelData = apGeom ? static_cast<BSFaceGenModelExtraData*>(apGeom->GetExtraData(BSFaceGenModelExtraData_sTag)) : 0;
        return pModelData ? pModelData->spModel : NiPointer<BSFaceGenModel>();
    }
}
}   // namespace ns_GetFaceGenModel

// @f4 0x14068e6f0  shared/facegen/BSFaceGenUtils.cpp:1299
namespace ns_BSFaceGenUtils_lambda_8fbaf7f8_operator_call {
class BGSHeadPart;
class TESNPC;
class NiCloningProcess;

class NiObject;
struct NiMethods {
  void (*destructor)(NiObject *);
  void (*deleteThis)(NiObject *);
  void (*basePad[8])();
  void *(*isTriShape)(NiObject *);
  void (*nodePad[47])();
  void (*attachChild)(NiObject *, NiObject *, bool);
};

class NiObject {
public:
  NiObject *Clone(NiCloningProcess &process);
  const NiMethods *methods;
  volatile long refCount;
};

template <class T> struct NiPointer {
  T *ptr;
  NiPointer(const NiPointer &other) {
    T *p = other.ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~NiPointer() {
    if (ptr) {
      long count = _InterlockedDecrement(&ptr->refCount);
      if (count == 0)
        ptr->methods->deleteThis(ptr);
    }
  }
  NiPointer &operator=(const NiPointer &other) {
    if (ptr != other.ptr) {
      T *p = other.ptr;
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->methods->deleteThis(old);
    }
    return *this;
  }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old && !_InterlockedDecrement(&old->refCount))
        old->methods->deleteThis(old);
    }
    return *this;
  }
};

struct Instance {
  char skinState[0x48];
  NiObject *pRootParent;
};

struct BSTriShape : NiObject {
  char geometryState[0x130];
  Instance *skin;
};

struct NiNode : NiObject {
  char nodeState[0x118];
  NiObject **children;
  unsigned short maxSize, eSize, numObjs;
};

struct ModelEntry {
  char entryState[0x20];
  NiPointer<NiNode> model;
};

struct ModelQueue {
  unsigned lock;
  ModelEntry *head, **tail;
};
extern void BSResource_EntryQueue_Push_NiNode(void *, void *);
struct ReleaseQueue {
  ModelQueue buckets[512];
  volatile unsigned step;
  void PushAbsolute(ModelEntry *entry, unsigned n) {
    BSResource_EntryQueue_Push_NiNode(&buckets[n % 512], entry);
  }
  void Push(ModelEntry *entry, unsigned delay) {
    PushAbsolute(entry, step + delay);
  }
};

struct ModelDatabase {
  char cacheAndStreamer[0x88700];
  ReleaseQueue queue;
};
extern ModelDatabase *BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void *);

struct ModelHandle {
  ModelEntry *entry;
  ModelHandle() : entry(0) {}
  static void Release(ModelEntry *current) {
    if (current) {
      ModelDatabase *db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(current))
        db->queue.Push(current, 511);
    }
  }
  ~ModelHandle() { Release(entry); }
  void Take(ModelHandle &other) {
    ModelEntry *incoming = other.entry;
    ModelEntry *old = entry;
    if (incoming != old) {
      other.entry = 0;
      entry = incoming;
      Release(old);
    }
  }
};

struct ModelArgs {
  unsigned lod, priority;
  unsigned char useLOD : 1, forceLoad : 1, loadTextures : 1, loadCollision : 1,
      background : 1, postProcess : 1;
  ModelArgs() : lod(0), priority(3) {
    useLOD = 0;
    forceLoad = 1;
    loadTextures = 0;
    loadCollision = 1;
    background = 0;
    postProcess = 1;
  }
};

class BSFaceGenNiNode : public NiNode {
public:
  void SetAnimationData(BSFaceGenAnimationData *data);
  char faceState[0x17c - sizeof(NiNode)];
  unsigned short flags;
  ModelHandle model;
  char tail[0x190 - 0x188];
};

class TESNPC {
public:
  bool QUsingAlternateHeadPartList() const;
  static BGSHeadPart **GetAlternateHeadPartList(const TESNPC *npc);
  static unsigned GetAlternateHeadPartListSize(const TESNPC *npc);

  char npcState[0x70];
  unsigned flags;
  bool IsPreprocessed() const { return (flags >> 20) & 1; }
  char npcState2[0x2d0 - 0x74];
  BGSHeadPart **headParts;
  char npcState3[0x2e8 - 0x2d8];
  unsigned char numHeadParts;
};

extern char BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256[], BSTScatterTableKernel_deadbeef_NiObject_bool_256[];
extern unsigned NiObjectNET_ms_eCopyType;
extern unsigned char NiObjectNET_ms_cAppendCharacter;
struct CloneMap {
  unsigned pad, size, freeCount, freeIndex;
  void *sentinel;
  void *allocPad;
  void *entries;
  unsigned tail[2];
};

struct CopyMap {
  unsigned pad, size, freeCount, freeIndex;
  void *sentinel;
  void *allocPad;
  void *entries;
  unsigned copyType;
  unsigned char flag;
  float scale[3];
};

class NiCloningProcess {
public:
  void *header;
  CloneMap clones;
  CopyMap copies;
  NiCloningProcess() {
    clones.sentinel = BSTScatterTableKernel_deadbeef_NiObject_BSTScatterTableHeapAllocator_256;
    copies.sentinel = BSTScatterTableKernel_deadbeef_NiObject_bool_256;
    copies.copyType = NiObjectNET_ms_eCopyType;
    copies.flag = NiObjectNET_ms_cAppendCharacter;
    clones.size = 0;
    clones.freeCount = 0;
    clones.freeIndex = 0;
    clones.entries = 0;
    copies.size = 0;
    copies.freeCount = 0;
    copies.freeIndex = 0;
    copies.entries = 0;
    copies.scale[2] = 1.0f;
    copies.scale[1] = 1.0f;
    copies.scale[0] = 1.0f;
  }
};
extern void BSTScatterTableBase_dtor_NiObject_bool_256(CopyMap *);
extern void BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(CloneMap *);
// Demand receives the handle and options by address and tests the integer error code.
extern int BSModelDB_Demand_BSResource(const char *, ModelHandle &, const ModelArgs &);
extern BSFaceGenNiNode *BSFaceGenNiNode_ctor(void *);
// The name setter receives the face node directly at the base object address.
extern void NiObjectNET_SetName(BSFaceGenNiNode *, BSFixedString &&);
extern BSFixedString HeadNodeNameC;
extern BSFaceGenAnimationData *BSFaceGenAnimationData_ctor(void *);
namespace BSFaceGenUtils {
bool PreparePreprocessedHeadPart(const TESNPC *, BSFaceGenNiNode *, const BGSHeadPart *);
}
struct CacheBoneNamesFunctor {};
// Traversal takes the unadjusted scene object and the address of its visitor.
extern int BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor(NiObject *, const CacheBoneNamesFunctor &);
extern bool BSFaceGenManager_bUseRaceMorph_uValue_str, BSFaceGenManager_bUseCustomizationMorphs_uValue_str;

struct PrepareHeadPart {
  TESNPC *npc;
  NiPointer<BSFaceGenNiNode> face;
  void operator()(BGSHeadPart *part) const {
    BSFaceGenUtils::PreparePreprocessedHeadPart(npc, face.ptr, part);
  }
};

struct HeadPartSource {
  NiPointer<BSFaceGenNiNode> &node;
  TESNPC *&actor;
};

class lambda_8fbaf7f885c1949773373430ed7e9b2c {
public:
  const char *path;
  NiPointer<NiNode> &model;
  HeadPartSource source;
  bool &out;
  bool &flag;
  void operator()() const;
};
// src: PC_PDB_2019 0x14068e6f0
void lambda_8fbaf7f885c1949773373430ed7e9b2c::operator()() const {
  ModelHandle hfacegeom;
  ModelArgs args;
  if (!BSModelDB_Demand_BSResource(path, hfacegeom, args)) {
    model = hfacegeom.entry->model;
    if (model.ptr->eSize > 0) {
      if (!source.node.ptr) {
        void *memory = MemoryManager::Instance().Allocate(sizeof(BSFaceGenNiNode), 16, true);
        source.node = memory ? BSFaceGenNiNode_ctor(memory) : 0;
        NiObjectNET_SetName(source.node.ptr, static_cast<BSFixedString &&>(HeadNodeNameC));
        source.node.ptr->flags |= 0x10;
        source.node.ptr->model.Take(hfacegeom);
      }
      NiNode *root = static_cast<NiNode *>(
          model.ptr->children[model.ptr->numObjs - 1u]);
      for (int i = root->eSize - 1; i >= 0; --i) {
        NiObject *clone = 0;
        NiObject *child = root->children[i];
        if (child) {
          BSTriShape *geometry =
              static_cast<BSTriShape *>(child->methods->isTriShape(child));
          if (geometry && geometry->skin) {
            Instance *skin = geometry->skin;
            NiObject *oldRoot = skin->pRootParent;
            skin->pRootParent = child;
            NiCloningProcess cloneData;
            clone = child->Clone(cloneData);
            skin->pRootParent = oldRoot;
            BSTScatterTableBase_dtor_NiObject_bool_256(&cloneData.copies);
            BSTScatterTableBase_dtor_NiObject_BSTScatterTableHeapAllocator_256(&cloneData.clones);
          }
          source.node.ptr->methods->attachChild(source.node.ptr, clone, true);
        }
      }
      if (source.node.ptr && !source.actor->IsPreprocessed()) {
        void *memory = MemoryManager::Instance().Allocate(0x2e8, 0, false);
        BSFaceGenAnimationData *animation =
            memory ? BSFaceGenAnimationData_ctor(memory) : 0;
        source.node.ptr->SetAnimationData(animation);
        source.node.ptr->flags |= 4;
      }
      if (BSFaceGenManager_bUseRaceMorph_uValue_str || BSFaceGenManager_bUseCustomizationMorphs_uValue_str) {
        {
          const HeadPartSource captured = source;
          PrepareHeadPart prepare = {captured.actor, captured.node};
          TESNPC *current = source.actor;
          BGSHeadPart **parts = current->headParts;
          unsigned count = current->numHeadParts;
          if (current->QUsingAlternateHeadPartList()) {
            parts = TESNPC::GetAlternateHeadPartList(current);
            count = TESNPC::GetAlternateHeadPartListSize(current);
          }
          for (unsigned i = 0; i < count; ++i)
            prepare(parts[i]);
        }
        CacheBoneNamesFunctor functor;
        BSVisit_TraverseScenegraphGeometries_CacheBoneNamesFunctor(source.node.ptr, functor);
      }
    }
    out = !flag;
  }
}
}   // namespace ns_BSFaceGenUtils_lambda_8fbaf7f8_operator_call

// @f4 0x14068fe40  shared/facegen/BSFaceGenUtils.cpp:3196
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenUtils_GetBlendedSkinTone {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiColor: r, g, b)
class NiColor
{
public:
    NiColor(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f) { r = fR; g = fG; b = fB; }
    NiColor operator*(float fScalar) const
    {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
    NiColor operator+(const NiColor& c) const
    {
        NiColor result = *this;
        result.r += c.r;
        result.g += c.g;
        result.b += c.b;
        return result;
    }

    float r;
    float g;
    float b;
};

class TESNPC;

namespace BGSCharacterTint
{
    enum EntrySlot { kSlot_SkinTone = 12 };

    namespace Template { class Groups; }

    // src: reasoned (a tint layer; the colour sits at +0x18)
    class Entry
    {
    public:
        virtual ~Entry();
        char cPad08[0x10];
        uint32_t uiColor;   // 0x18
    };

    // src: PC_PDB_2019 (Entries: the array of tint layers)
    class Entries : public BSTArray<Entry*, BSTArrayHeapAllocator>
    {
    public:
        Entries() { size = 0; }
        ~Entries()
        {
            Clear();
            // the base array's own release
            if (data)
            {
                Deallocate();
                size = 0;
            }
        }
        // @f4-second-body 0x1402aa9c0
        void Clear()
        {
            Entry** ppBegin = static_cast<Entry**>(data);
            if (!size)
                ppBegin = 0;
            Entry** ppEnd = 0;
            if (size)
                ppEnd = static_cast<Entry**>(data) + size;
            for (Entry** pp = ppBegin; pp != ppEnd; ++pp)
                delete *pp;
            if (data)
            {
                Deallocate();
                size = 0;
            }
        }
        void CopyFrom(const Entries& arSource);
        void MakeContiguous(const Template::Groups* apGroups);
        Entry* GetFirstEntryForSlot(const Template::Groups* apGroups, EntrySlot aeSlot) const;
    };
}

class TESNPC
{
public:
    const BGSCharacterTint::Template::Groups* GetTintingTemplate() const;
    char cPad[0x300];
    BGSCharacterTint::Entries* pTintingData;   // 0x300
};

class Actor
{
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor
{
public:
    char cPad[0xd00];
    BGSCharacterTint::Entries* pTintingData;   // 0xd00
};

extern PlayerCharacter* pPlayer_2;   // the player
extern float BSFaceGenUtils_fGeneticBlendFactorSkinTone_uValue_str;    // the share of the first NPC's skin tone (0.5)

namespace BSFaceGenUtils
{
    NiColor GetBlendedSkinTone(const TESNPC& arNPC1, const TESNPC& arNPC2);
}

// src: PC_PDB_2019 0x14068fe40
NiColor BSFaceGenUtils::GetBlendedSkinTone(const TESNPC& arNPC1, const TESNPC& arNPC2)
{
    BGSCharacterTint::Entries ktintEntries1;
    if (&arNPC1 == pPlayer_2->GetNPC())
        ktintEntries1.CopyFrom(*pPlayer_2->pTintingData);
    else if (arNPC1.pTintingData)
        ktintEntries1.CopyFrom(*arNPC1.pTintingData);
    ktintEntries1.MakeContiguous(arNPC1.GetTintingTemplate());

    BGSCharacterTint::Entries ktintEntries2;
    if (&arNPC2 == pPlayer_2->GetNPC())
        ktintEntries2.CopyFrom(*pPlayer_2->pTintingData);
    else if (arNPC2.pTintingData)
        ktintEntries2.CopyFrom(*arNPC2.pTintingData);
    ktintEntries2.MakeContiguous(arNPC2.GetTintingTemplate());

    BGSCharacterTint::Entry* pEntry1 = ktintEntries1.GetFirstEntryForSlot(arNPC1.GetTintingTemplate(), BGSCharacterTint::kSlot_SkinTone);
    BGSCharacterTint::Entry* pEntry2 = ktintEntries2.GetFirstEntryForSlot(arNPC2.GetTintingTemplate(), BGSCharacterTint::kSlot_SkinTone);

    uint32_t uiColor1 = pEntry1 ? pEntry1->uiColor : pEntry2 ? pEntry2->uiColor : 0xFFFFFFFF;
    uint32_t uiColor2 = 0xFFFFFFFF;
    if (pEntry2)
        uiColor2 = pEntry2->uiColor;
    else if (pEntry1)
        uiColor2 = pEntry1->uiColor;
    NiColor kColor1((uiColor1 & 0xff) * (1.0f / 255.0f), ((uiColor1 >> 8) & 0xff) * (1.0f / 255.0f), ((uiColor1 >> 16) & 0xff) * (1.0f / 255.0f));
    NiColor kColor2((uiColor2 & 0xff) * (1.0f / 255.0f), ((uiColor2 >> 8) & 0xff) * (1.0f / 255.0f), ((uiColor2 >> 16) & 0xff) * (1.0f / 255.0f));
    return kColor1 * BSFaceGenUtils_fGeneticBlendFactorSkinTone_uValue_str + kColor2 * (1.0f - BSFaceGenUtils_fGeneticBlendFactorSkinTone_uValue_str);
}
}   // namespace ns_BSFaceGenUtils_GetBlendedSkinTone
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140692d30  facegen/matrixvt.hpp:83
namespace ns_FR2MatrixVTC_float_ctor_BSFaceGenUtils {
extern __declspec(thread) uint32_t etMemContextS;
void std_vector_float_std_allocator_float_resize(uint8_t *, uint64_t);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FR2MatrixVTC_float_ctor_BSFaceGenUtils(uint8_t *self,uint8_t *m)
{

    *(uint64_t *)self = 0;
    *(uint64_t *)(self + 8) = 0;
    *(uint64_t *)(self + 0x10) = 0;
    *(uint32_t *)(self + 0x18) = *(uint32_t *)(m + 0x18);
    *(uint32_t *)(self + 0x1c) = *(uint32_t *)(m + 0x1c);
    MemoryContextScope ctx0(0x4d);
    std_vector_float_std_allocator_float_resize(self, (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)));
    if (((*(int64_t *)(self + 8) - *(int64_t *)self & 0xfffffffffffffffcU) != 0) && ((*(int64_t *)(m + 8) - *(int64_t *)m & 0xfffffffffffffffcU) != 0)) {
        memcpy((void *)(*(int64_t *)self),(const void *)(*(int64_t *)m), (uint64_t)(uint32_t)(*(int *)(self + 0x1c) * *(int *)(self + 0x18)) << 2);
    }
    return self;
}
}   // namespace ns_FR2MatrixVTC_float_ctor_BSFaceGenUtils

// @f4 0x140692df0  facegen/matrixvt.hpp:90
namespace ns_FR2MatrixVTC_float_ctor_int {
struct GridStorage {
  GridStorage(uint32_t columns, uint32_t rows);
  std::vector<uint32_t> cells;
  uint32_t columns;
  uint32_t rows;
};
extern void std_vector_float_std_allocator_float_resize(GridStorage *grid, uint64_t count);
// src: reasoned construction of a rectangular grid and its cell storage.
GridStorage::GridStorage(uint32_t nr, uint32_t nc)
    : columns(nr), rows(nc) {
  std_vector_float_std_allocator_float_resize(this, nr * nc);
}
}   // namespace ns_FR2MatrixVTC_float_ctor_int

// @f4 0x1406933c0  facegen/matrixvt.hpp:371
namespace ns_FR2MatrixVTC_float_operator_add {
namespace std {
struct _Container_base0 {
    __declspec(dllimport) void _Orphan_all();
};
}

extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

inline void FreeMemory(void* apMem)
{
    GetMemoryManager().Deallocate(apMem, false);
}

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

extern void fr2Assert(const char* apFile, int aiLine);

// std::vector<float> stand-in: _Vector_val holds the pointers.
struct FloatVectorVal : std::_Container_base0 {
    float *_Myfirst, *_Mylast, *_Myend;
};

struct FloatVector : FloatVectorVal {
    FloatVector() { _Myfirst = 0; _Mylast = 0; _Myend = 0; }
    ~FloatVector() {
        if (_Myfirst != 0) {
            _Orphan_all();
            FreeMemory(_Myfirst);
        }
    }
    void std_vector_float_std_allocator_float_resize(size_t newSize);  // resize
    size_t size() const { return _Mylast - _Myfirst; }
};

template <class T>
class FR2MatrixVTC {
public:
    FR2MatrixVTC(unsigned int r, unsigned int c) : nrows(r), ncols(c) { data.std_vector_float_std_allocator_float_resize(nrows * ncols); }
    FR2MatrixVTC(const FR2MatrixVTC& m) : nrows(m.nrows), ncols(m.ncols)
    {
        ScopedMemoryContext context(0x4d);
        data.std_vector_float_std_allocator_float_resize(ncols * nrows);
        if (data.size() && m.data.size())
            memcpy(data._Myfirst, m.data._Myfirst, sizeof(T) * (ncols * nrows));
    }
    FR2MatrixVTC operator+(const FR2MatrixVTC& m) const;

    FloatVector data;
    unsigned int nrows;
    unsigned int ncols;
};

// src: PC_PDB_2019 0x1406933c0
template <>
FR2MatrixVTC<float> FR2MatrixVTC<float>::operator+(const FR2MatrixVTC<float>& m) const
{
    if (nrows != m.nrows || ncols != m.ncols)
        fr2Assert("g:\\_f4\\code\\gamesln\\facegen\\matrixVT.hpp", 0x174);
    FR2MatrixVTC<float> newMat(nrows, ncols);
    float* k = newMat.data._Myfirst;
    const float* j = m.data._Myfirst;
    const float* i = data._Myfirst;
    for (; i != data._Mylast; ++i, ++k, ++j)
        *k = *j + *i;
    return newMat;
}
}   // namespace ns_FR2MatrixVTC_float_operator_add

// @f4 0x1406938a0  shared/facegen/BSFaceGenUtils.cpp:958
namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_operator_call {
class BSRenderData;
class NiTexture {
public:
  char pad[0x38];
  BSRenderData *rendererData;
  static NiTexture *CreateEmpty(const BSFixedString &kFileName, bool abIsSRGB, bool formal);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *t);
};
typedef NiPointer<NiTexture> NiTexturePtr;
class BSTextureSet {
public:
  virtual void Pad0();
  virtual void Pad1();
  virtual void Pad2();
  virtual void Pad3();
  virtual void Pad4();
  virtual void Pad5();
  virtual void Pad6();
  virtual void Pad7();
  virtual void Pad8();
  virtual void Pad9();
  virtual void Pad10();
  virtual void Pad11();
  virtual void Pad12();
  virtual void Pad13();
  virtual void Pad14();
  virtual void Pad15();
  virtual void Pad16();
  virtual void Pad17();
  virtual void Pad18();
  virtual void Pad19();
  virtual void Pad20();
  virtual void Pad21();
  virtual void Pad22();
  virtual void Pad23();
  virtual void Pad24();
  virtual void Pad25();
  virtual void Pad26();
  virtual void Pad27();
  virtual void Pad28();
  virtual void Pad29();
  virtual void Pad30();
  virtual void Pad31();
  virtual void Pad32();
  virtual void Pad33();
  virtual void Pad34();
  virtual void Pad35();
  virtual void Pad36();
  virtual void Pad37();
  virtual void Pad38();
  virtual void Pad39();
  virtual void Pad40();
  virtual void Pad41();
  virtual void Pad42();
  virtual void Pad43();
  virtual void SetTextureFilename(unsigned index, const char *name);
};
class BSShaderMaterial {
public:
  virtual void Pad0();
  virtual void Pad1();
  virtual void Pad2();
  virtual void Pad3();
  virtual void Pad4();
  virtual int GetType();
  char pad[0x40];
  NiTexturePtr diffuse;
  NiTexturePtr normal;
  char pad2[8];
  NiTexturePtr smoothSpec;
  char pad3[0x10];
  BSTextureSet *textureSet;
};
class BSShaderProperty {
public:
  void ClearRenderPasses();
  virtual void Pad0();
  virtual void Pad1();
  virtual const NiRTTI *GetRTTI();
  char pad[0x50];
  BSShaderMaterial *material;
};
class BSGeometry {
public:
  char pad[0x138];
  BSShaderProperty *shaderProperty;
};
class TESFile {
public:
  bool GetSmallFile() const;
  char pad[0x70];
  char fileName[260];
};
class TESForm {
public:
  char pad[0x14];
  unsigned formID;
  TESFile *GetFile(int aiIndex) const;
};
class TESNPC : public TESForm {};
extern const NiRTTI BSLightingShaderProperty_ms_RTTI;
class BSRenderTargetManager;
extern BSRenderTargetManager BSGraphics_gRenderTargetManager;
extern void BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(BSRenderTargetManager *self, int aTarget);
extern BSRenderData *BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(BSRenderTargetManager *self, int aTarget, bool aForceSRGB, bool aMipMaps, int aeUsage);
extern void BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(BSRenderTargetManager *self, int aTarget, BSRenderData *apTexture, bool aMipMaps, bool acceptSrgbConversion);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSRenderTargetManager *self, int aRenderTarget);
int FormatTextBuffer(char *buffer, size_t size, const char *format, ...);
extern const char str_Data_Textures_Actors_Character_FaceCusto[], str_Data_Textures_Actors_Character_FaceCusto_2[], str_Data_Textures_Actors_Character_FaceCusto_3[];


namespace BSFaceGenUtils {
struct UpdateFaceCustomizationTexturesFunctor {
  TESNPC *pNPC;
  const bool bForceNewTextures;
  const bool bUpdateTextureFilenamesOnly;
  int operator()(BSGeometry *apGeometry);
};
// src: PC_PDB_2019 0x1406938a0
int UpdateFaceCustomizationTexturesFunctor::operator()(BSGeometry *apGeometry) {
  int result = 0;
  BSShaderProperty *prop = apGeometry->shaderProperty;
  if (prop && prop->GetRTTI() == &BSLightingShaderProperty_ms_RTTI) {
    BSShaderMaterial *mat = prop->material;
    if (mat && mat->GetType() == 4) {
      if (!bUpdateTextureFilenamesOnly) {
        prop->ClearRenderPasses();
        BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(&BSGraphics_gRenderTargetManager, 0x10);
        BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(&BSGraphics_gRenderTargetManager, 0x11);
        BSGraphics_RenderTargetManager_GenerateMipsForRenderTarget(&BSGraphics_gRenderTargetManager, 0x12);
        if (bForceNewTextures) {
          mat->diffuse = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationDiffuse"), true, false);
          mat->diffuse.ptr->rendererData = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x10, true, true, BSGraphics::USAGE_DEFAULT);
          mat->normal = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationNormals"), false, false);
          mat->normal.ptr->rendererData = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x11, false, true, BSGraphics::USAGE_DEFAULT);
          mat->smoothSpec = NiTexture::CreateEmpty(BSFixedString("FaceCustomizationSmoothSpec"), false, false);
          mat->smoothSpec.ptr->rendererData = BSGraphics_RenderTargetManager_SaveRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x12, false, true, BSGraphics::USAGE_DEFAULT);
        } else {
          if (mat->diffuse.ptr)
            BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x10, mat->diffuse.ptr->rendererData, true, true);
          if (mat->normal.ptr)
            BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x11, mat->normal.ptr->rendererData, true, false);
          if (mat->smoothSpec.ptr)
            BSGraphics_RenderTargetManager_CopyRenderTargetToTexture(&BSGraphics_gRenderTargetManager, 0x12, mat->smoothSpec.ptr->rendererData, true, false);
        }
      }
      TESFile *file = pNPC->GetFile(0);
      if (file) {
        char filenameDDS[260];
        unsigned mask = file->GetSmallFile() ? 0xfff : 0xffffff;
        FormatTextBuffer(filenameDDS, 260, str_Data_Textures_Actors_Character_FaceCusto, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(0, filenameDDS);
        FormatTextBuffer(filenameDDS, 260, str_Data_Textures_Actors_Character_FaceCusto_2, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(1, filenameDDS);
        FormatTextBuffer(filenameDDS, 260, str_Data_Textures_Actors_Character_FaceCusto_3, file->fileName, pNPC->formID & mask);
        mat->textureSet->SetTextureFilename(7, filenameDDS);
      }
      BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 0x10);
      BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 0x11);
      BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 0x12);
      result = 1;
    }
  }
  return result;
}
}
}   // namespace ns_BSFaceGenUtils_UpdateFaceCustomizationTexturesFunctor_operator_call
