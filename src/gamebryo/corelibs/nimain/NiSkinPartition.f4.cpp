// Functions of gamebryo/corelibs/nimain/NiSkinPartition in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "shared/NiBinaryStream.h"
#include "types/ScrapHeap.h"

// @f4 0x141bca550  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2474
namespace ns_NiSkinPartition_LoadBinary {
// src: PC_PDB_2019 0x141bca550

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    virtual size_t DoWrite(const void* buffer, size_t bytes);
    template<class T> void Read(T& value) { absoluteCurrentPos += DoRead(&value, sizeof(T)); }
    void ReadBytes(void* data, unsigned int size) { absoluteCurrentPos += DoRead(data, size); }
    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char prefix[8];
    struct { unsigned int version; } m_BSStreamHeader;
    unsigned char state[0x38c];
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
    unsigned char remaining[0x350];
};

class NiObject
{
public:
    virtual ~NiObject();
    virtual void LoadBinary(NiStream& stream);
    // PC_PDB_2019 identifies this folded base routine as NiObject::LinkObject.
    void NiObject_LoadBinary(NiStream&);
    unsigned int refCount;
};
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t, unsigned int, bool);
    ScrapHeap* GetThreadScrapHeap();
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};

class GeometryDataLoader;
struct GeometryDataLoaderVTable
{
    void* other[40];
    void* (*Acquire)(GeometryDataLoader*, unsigned int&, void*, unsigned int, unsigned __int64);
    void (*Release)(GeometryDataLoader*, void*);
};
class GeometryDataLoader { public: GeometryDataLoaderVTable* table; };
extern "C" GeometryDataLoader* IRendererResourceManager_pInstance;

namespace BSGraphics { class TriShape; }

class NiSkinPartition : public NiObject
{
public:
    class Partition
    {
    public:
        static void* operator new[](size_t size) throw() { return MemoryManager::GetSingleton()->Allocate(size, 0, false); }
        BSGraphics::TriShape* shape;
        unsigned __int64 vertexDesc;
        void* buffers[8];
        unsigned int counts;
        Partition() : shape(0), vertexDesc(0)
        {
            buffers[0] = 0;
            buffers[1] = 0;
            buffers[2] = 0;
            buffers[3] = 0;
            buffers[4] = 0;
            buffers[5] = 0;
            buffers[6] = 0;
            buffers[7] = 0;
            counts = 0;
        }
        ~Partition();
        void LoadBinary(NiStream&, void*, bool);
    };
    virtual void LoadBinary(NiStream& kStream);
    unsigned int m_uiPartitions;
    Partition* m_pkPartitions;
    void* pPositions;
    unsigned int uiVertexCount;
};
static_assert(sizeof(NiSkinPartition::Partition) == 88, "partition layout");

void NiSkinPartition::LoadBinary(NiStream& kStream)
{
    NiObject::NiObject_LoadBinary(kStream);
    kStream.m_pkIstr->Read(m_uiPartitions);
    if (m_uiPartitions)
    {
        m_pkPartitions = new Partition[m_uiPartitions];
        bool keepPositions = false;
        void* geometry = 0;
        if (kStream.m_BSStreamHeader.version >= 101)
        {
            unsigned int uivertexDataSize, uivertexStride;
            unsigned __int64 uivertexDesc;
            kStream.m_pkIstr->Read(uivertexDataSize);
            kStream.m_pkIstr->Read(uivertexStride);
            kStream.m_pkIstr->Read(uivertexDesc);
            uiVertexCount = uivertexDataSize / uivertexStride;
            void* buffer = MemoryManager::GetSingleton()->GetThreadScrapHeap()->Allocate(2 * uivertexDataSize, 8);
            kStream.m_pkIstr->ReadBytes(buffer, uivertexDataSize);
            geometry = IRendererResourceManager_pInstance->table->Acquire(IRendererResourceManager_pInstance, uivertexDataSize, buffer, uivertexStride, uivertexDesc);
            if (uivertexDataSize)
            {
                keepPositions = true;
                pPositions = buffer;
            }
            else
            {
                MemoryManager::GetSingleton()->GetThreadScrapHeap()->Deallocate(buffer);
            }
        }
        for (unsigned int i = 0; i < m_uiPartitions; ++i)
            m_pkPartitions[i].LoadBinary(kStream, geometry, keepPositions);
        if (geometry)
            IRendererResourceManager_pInstance->table->Release(IRendererResourceManager_pInstance, geometry);
    }
}
}   // namespace ns_NiSkinPartition_LoadBinary

// @f4 0x141bcab50  gamebryo/corelibs/nimain/NiSkinPartition.cpp:2471
namespace ns_NiSkinPartition_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    // NiObject::NiObject  // src: PC_PDB_2019 0x141b94ee0
    NiObject();
    uint32_t refCount;
};

// src: RTTI
class NiSkinPartition : public NiObject {
public:
    NiSkinPartition() { m_pkPartitions = 0; m_uiPartitions = 0; pPositions = 0; }
    static NiObject* CreateObject();

    uint32_t m_uiPartitions;  // src: reasoned (+0x10)
    uint32_t unk014;  // src: reasoned (not set by the constructor)
    void* m_pkPartitions;  // src: reasoned (+0x18)
    void* pPositions;  // src: reasoned (+0x20)
    uint64_t unk028;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141bcab50
NiObject* NiSkinPartition::CreateObject()
{
    MemoryContextScope context(0x3D);
    void* memory = GetMemoryManager().MemoryManager_Allocate(sizeof(NiSkinPartition), 0, false);
    if (memory) {
        return new (memory) NiSkinPartition;
    }
    return 0;
}
}   // namespace ns_NiSkinPartition_CreateObject

// @f4 0x141bcad50  gamebryo/corelibs/nimain/NiSkinPartition.cpp:816
namespace ns_NiSkinPartition_Partition_LoadBinary {

class NiStream {
public:
    char streamHeader[8];
    unsigned m_uiNifFileVersion;
    char streamState[0x398 - 12];
    NiBinaryStream* m_pkIstr;
    void Read(void* dest, size_t bytes) { m_pkIstr->Read(dest, bytes); }
    template<class T> void Read(T& value) { m_pkIstr->Read(&value, sizeof(T)); }
};

class ScrapHeap;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void* NiMalloc_uint64(size_t stSizeInBytes);
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned* apuiInitFence);
extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* self);
extern void* ScrapHeap_Allocate(ScrapHeap* self, size_t aSize, size_t aAlignment);
extern void ScrapHeap_Deallocate(ScrapHeap* self, void* apMem);
extern void* MemoryManager_Allocate(MemoryManager* self, size_t aSize, unsigned auiAlignment, bool abAlignmentRequired);

struct BSGeometrySegmentData;
struct NiObjectMethods {
    void* destructor;
    void (*deleteThis)(BSGeometrySegmentData*);
    void* inherited[25];
    void (*loadBinary)(BSGeometrySegmentData*, NiStream&);
};
struct BSGeometrySegmentData {
    const NiObjectMethods* methods;
    int refCount;
    char data[0x40 - 12];
    BSGeometrySegmentData();
    void EnableAllSegments();
    static void* operator new(size_t size) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
    }
};

struct BSRendererMethods {
    void* destructor;
    void* inherited[3];
    void* (*createGeometry)(void*, void*, unsigned __int64, void*, int);
};
struct BSRenderer { const BSRendererMethods* methods; };
extern BSRenderer* IRendererResourceManager_pInstance;

class NiSkinPartition {
public:
    class Partition {
    public:
        void* pRendererData;
        unsigned __int64 uiVertexDesc;
        BSGeometrySegmentData* spSegmentData;
        unsigned short* m_pusBones;
        float* m_pfWeights;
        unsigned short* m_pusVertexMap;
        unsigned char* m_pucBonePalette;
        unsigned short* m_pusTriList;
        unsigned short* m_pusStripLengths;
        unsigned short m_usVertices;
        unsigned short m_usTriangles;
        unsigned short m_usBones;
        unsigned short m_usStrips;
        unsigned short m_usBonesPerVertex;
        unsigned char m_ucLODLevel;
        bool m_bGlobalVB;

        __forceinline void AdjustOffset(unsigned attr) {
            unsigned off = (unsigned)(uiVertexDesc >> (4 * attr - 2)) & 0x3c;
            if (off >= 8) {
                off -= 8;
                uiVertexDesc = (uiVertexDesc & ~(0xfULL << (4 * attr))) | ((unsigned __int64)off << (4 * attr - 2));
            }
        }
        void LoadBinary(NiStream& kStream, void* apVB, bool abDynamicPos);
        unsigned GetStripLengthSum() const;
    };
};

// src: PC_PDB_2019 0x141bcad50
void NiSkinPartition::Partition::LoadBinary(NiStream& kStream, void* apVB, bool abDynamicPos) {
    kStream.Read(m_usVertices);
    kStream.Read(m_usTriangles);
    kStream.Read(m_usBones);
    kStream.Read(m_usStrips);
    kStream.Read(m_usBonesPerVertex);

    m_pusBones = static_cast<unsigned short*>(NiMalloc_uint64(m_usBones * sizeof(unsigned short)));
    kStream.Read(m_pusBones, m_usBones * sizeof(unsigned short));

    bool bHasMap;
    kStream.Read(bHasMap);
    if (bHasMap) {
        m_pusVertexMap = static_cast<unsigned short*>(NiMalloc_uint64(m_usVertices * sizeof(unsigned short)));
        kStream.Read(m_pusVertexMap, m_usVertices * sizeof(unsigned short));
    }

    unsigned uiNumWeights = m_usVertices * m_usBonesPerVertex;
    bool bHasWeights;
    kStream.Read(bHasWeights);
    if (bHasWeights) {
        m_pfWeights = static_cast<float*>(NiMalloc_uint64(uiNumWeights * sizeof(float)));
        kStream.Read(m_pfWeights, uiNumWeights * sizeof(float));
    }

    unsigned uiNumIndices;
    if (m_usStrips == 0) {
        uiNumIndices = m_usTriangles * 3;
    } else {
        m_pusStripLengths = static_cast<unsigned short*>(NiMalloc_uint64(m_usStrips * sizeof(unsigned short)));
        kStream.Read(m_pusStripLengths, m_usStrips * sizeof(unsigned short));
        uiNumIndices = GetStripLengthSum();
    }

    bool bHasList;
    kStream.Read(bHasList);
    if (bHasList) {
        m_pusTriList = static_cast<unsigned short*>(NiMalloc_uint64(uiNumIndices * sizeof(unsigned short)));
        kStream.Read(m_pusTriList, uiNumIndices * sizeof(unsigned short));
    }

    bool bHasPalette;
    kStream.Read(bHasPalette);
    if (bHasPalette) {
        m_pucBonePalette = static_cast<unsigned char*>(NiMalloc_uint64(uiNumWeights));
        kStream.Read(m_pucBonePalette, uiNumWeights);
    }

    kStream.Read(m_ucLODLevel);
    if (kStream.m_uiNifFileVersion >= 0x4f)
        kStream.Read(m_bGlobalVB);

    if (kStream.m_uiNifFileVersion >= 0x65) {
        kStream.Read(uiVertexDesc);
        if (abDynamicPos) {
            unsigned __int64* pDesc = &uiVertexDesc;
            *pDesc &= ~(1ULL << 44);
            *pDesc |= (1ULL << 62) | (1ULL << 54);
            unsigned size = (unsigned)(uiVertexDesc << 2) & 0x3c;
            uiVertexDesc = (uiVertexDesc & ~0xcfULL) | ((((size - 8) & ~0x300ULL) | 0xc0ULL) >> 2);
            AdjustOffset(2); AdjustOffset(3); AdjustOffset(4); AdjustOffset(5); AdjustOffset(6);
            AdjustOffset(7); AdjustOffset(8); AdjustOffset(9); AdjustOffset(10);
            uiVertexDesc &= 0xffffff2fffffffffULL;
            uiVertexDesc |= 0x2000000000ULL;
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        unsigned short* pusIndices = static_cast<unsigned short*>(
            ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)),
                          (int)(m_usTriangles * 3) * sizeof(unsigned short), 8));
        unsigned uiNumTriIndices = m_usTriangles * 3;
        kStream.Read(pusIndices, uiNumTriIndices * sizeof(unsigned short));
        pRendererData = IRendererResourceManager_pInstance->methods->createGeometry(IRendererResourceManager_pInstance, apVB, uiVertexDesc, pusIndices,
                                                              m_usTriangles * 3);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)), pusIndices);
    }

    if (kStream.m_uiNifFileVersion >= 0x66) {
        bool bhassegdata;
        kStream.Read(bhassegdata);
        if (bhassegdata) {
            BSGeometrySegmentData* pSegData = new BSGeometrySegmentData();
            BSGeometrySegmentData* old = spSegmentData;
            if (old != pSegData) {
                if (pSegData)
                    _InterlockedIncrement((long*)&pSegData->refCount);
                spSegmentData = pSegData;
                if (old && _InterlockedDecrement((long*)&old->refCount) == 0)
                    old->methods->deleteThis(old);
            }
            spSegmentData->methods->loadBinary(spSegmentData, kStream);
            spSegmentData->EnableAllSegments();
        }
    }
}
}   // namespace ns_NiSkinPartition_Partition_LoadBinary
