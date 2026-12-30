// Functions of Scaleform/render/d3d1x/D3D1x_MeshCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <malloc.h>
#include <d3d11.h>

// @f4 0x142338790  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:695
namespace ns_Scaleform_Render_D3D1x_MeshCache_GetStats {
// src: PC_PDB_2019 0x142338790 (function name, class names)
// src: PDB 1.10.155 (member and parameter names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (layout, GetFreeSize)
    class AllocAddr
    {
    public:
        unsigned __int64 GetFreeSize() const;

        uint8_t unknown000[0x18];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (slots)
        class CacheBase
        {
        public:
            virtual ~CacheBase();
            virtual void UnlockBuffers() = 0;
        };

        // src: PDB 1.10.155 (slot)
        class MeshCacheConfig
        {
        public:
            virtual ~MeshCacheConfig();
        };

        // src: PDB 1.10.155 (bases, StatType, Stats, slots, layout)
        class MeshCache : public CacheBase, public MeshCacheConfig
        {
        public:
            enum StatType
            {
                MeshBuffer_Common = 0,
                MeshBuffer_Vertex = 1,
                MeshBuffer_Index = 2,
                MeshBuffer_GpuMem = 4,
                MeshBuffer_StatCount = 7
            };

            struct Stats
            {
                Stats()
                {
                    for (int index = 0; index < MeshBuffer_StatCount; index++)
                    {
                        TotalSize[index] = UsedSize[index] = 0;
                    }
                }

                unsigned __int64 TotalSize[MeshBuffer_StatCount];
                unsigned __int64 UsedSize[MeshBuffer_StatCount];
            };

            virtual void unknownVirtual010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void GetStats(Stats* stats) = 0;

            uint8_t unknown010[0x90];
        };

        namespace D3D1x
        {
            class VertexBuffer;
            class IndexBuffer;

            // src: PDB 1.10.155 (slot, members, GetTotalSize)
            class MeshBufferSet
            {
            public:
                virtual ~MeshBufferSet();

                unsigned __int64 GetTotalSize() const { return TotalSize; }

                uint8_t unknown008[0x18];
                AllocAddr Allocator;
                uint8_t unknown038[0x8];
                unsigned __int64 TotalSize;
            };

            template <class Buffer>
            class MeshBufferSetImpl : public MeshBufferSet
            {
            };

            // src: PDB 1.10.155 (base, members, GetStats)
            class MeshCache : public Render::MeshCache
            {
            public:
                virtual void GetStats(Stats* stats);

                uint8_t unknown0a0[0xb0];
                MeshBufferSetImpl<VertexBuffer> VertexBuffers;
                MeshBufferSetImpl<IndexBuffer> IndexBuffers;
            };

            void MeshCache::GetStats(Stats* stats)
            {
                *stats = Stats();
                // the buffers live in driver memory; the allocators count in 16-byte units
                unsigned int memoryType = MeshBuffer_GpuMem;

                stats->TotalSize[memoryType + MeshBuffer_Vertex] = VertexBuffers.GetTotalSize();
                stats->UsedSize[memoryType + MeshBuffer_Vertex] = VertexBuffers.Allocator.GetFreeSize() << 4;

                stats->TotalSize[memoryType + MeshBuffer_Index] = IndexBuffers.GetTotalSize();
                stats->UsedSize[memoryType + MeshBuffer_Index] = IndexBuffers.Allocator.GetFreeSize() << 4;
            }
        }
    }
}
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_GetStats

// @f4 0x142339580  Scaleform/render/d3d1x/D3D1x_MeshCache.h:353
namespace ns_Scaleform_Render_D3D1x_IndexBuffer_allocBuffer {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual int32_t CreateBuffer(void* desc, void* initialData, void** buffer);
};

struct BufferDesc
{
    uint32_t ByteWidth;
    uint32_t Usage;
    uint32_t BindFlags;
    uint32_t CPUAccessFlags;
    uint32_t MiscFlags;
    uint32_t StructureByteStride;
};

struct IndexBuffer
{
    uint8_t QueryInterface[0x20];
    uint32_t count;
    uint8_t unknown024[0x1c];
    void* buffer;
};

bool Scaleform_Render_D3D1x_IndexBuffer_allocBuffer(IndexBuffer* object, ID3D11Device* pdevice)
{
    _alloca(0);
    BufferDesc ibdesc;
    ibdesc.ByteWidth = object->count;
    ibdesc.Usage = 2;
    ibdesc.BindFlags = 2;
    ibdesc.CPUAccessFlags = 0x10000;
    ibdesc.MiscFlags = 0;
    ibdesc.StructureByteStride = 0;
    return pdevice->CreateBuffer(&ibdesc, 0, &object->buffer) >= 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_IndexBuffer_allocBuffer

// @f4 0x142339850  Scaleform/render/d3d1x/D3D1x_MeshCache.h:332
namespace ns_Scaleform_Render_D3D1x_VertexBuffer_allocBuffer {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ID3D11Device
{
    virtual void QueryInterface();
    virtual void AddRef();
    virtual void Release();
    virtual int32_t CreateBuffer(void* desc, void* initialData, void* buffer);
};

struct VertexBuffer
{
    uint8_t QueryInterface[0x20];
    uint32_t size;
    uint8_t unknown024[0x1c];
    uint8_t unknown040;
};

bool Scaleform_Render_D3D1x_VertexBuffer_allocBuffer(VertexBuffer* object, ID3D11Device* pdevice)
{
    struct Data
    {
        uint32_t byteWidth;
        uint32_t usage;
        uint32_t bindFlags;
        uint32_t accessFlags[2];
        uint32_t stride;
    };

    Data vbdesc;
    vbdesc.byteWidth = object->size;
    vbdesc.usage = 2;
    vbdesc.bindFlags = 1;
    vbdesc.accessFlags[0] = 0x10000;
    vbdesc.accessFlags[1] = 0;
    vbdesc.stride = 0;
    return pdevice->CreateBuffer(&vbdesc, 0, &object->unknown040) >= 0;
}
}   // namespace ns_Scaleform_Render_D3D1x_VertexBuffer_allocBuffer

// @f4 0x142339a30  Scaleform/render/d3d1x/D3D1x_MeshCache.cpp:327
namespace ns_Scaleform_Render_D3D1x_MeshCache_createMaskEraseBatchVertexBuffer {
namespace Scaleform {
namespace Render {

struct VertexXY16fAlpha {
    float x;
    float y;
    uint8_t alpha[4];
};

class MeshCache {
protected:
    template <class Vertex>
    static void fillMaskEraseVertexBuffer(Vertex* vertices, unsigned batchCount)
    {
        Vertex* quad = vertices;
        for (unsigned batch = 0; batch < batchCount; ++batch, quad += 6) {
            const unsigned first = batch * 6;
            for (uint8_t corner = 0; corner < 6; ++corner) {
                Vertex& vertex = vertices[first + corner];
                vertex.alpha[0] = static_cast<uint8_t>(batch);
                vertex.alpha[1] = static_cast<uint8_t>(batch);
                vertex.alpha[2] = static_cast<uint8_t>(batch);
                vertex.alpha[3] = static_cast<uint8_t>(batch);
            }
            quad[0].x = 0.0f;
            quad[0].y = 1.0f;
            quad[1].x = quad[1].y = 0.0f;
            quad[2].x = 1.0f;
            quad[2].y = 0.0f;
            quad[3].x = 0.0f;
            quad[3].y = 1.0f;
            quad[4].x = 1.0f;
            quad[4].y = 0.0f;
            quad[5].x = 1.0f;
            quad[5].y = 1.0f;
        }
    }
};

namespace D3D1x {

class MeshCache : public Render::MeshCache {
    bool createMaskEraseBatchVertexBuffer(ID3D11Device* device);

    uint8_t cacheState[0x218];
    ID3D11Buffer* pMaskEraseBatchVertexBuffer;
};

// src: PC_PDB_2019 0x142339a30
bool MeshCache::createMaskEraseBatchVertexBuffer(ID3D11Device* pdevice)
{
    const unsigned batchCount = 24;
    VertexXY16fAlpha pbuffer[batchCount * 6];
    D3D11_BUFFER_DESC vbdesc = {sizeof(pbuffer), D3D11_USAGE_IMMUTABLE, D3D11_BIND_VERTEX_BUFFER, 0, 0, 0};
    fillMaskEraseVertexBuffer(pbuffer, batchCount);

    D3D11_SUBRESOURCE_DATA initData = {pbuffer, 0, 0};
    return SUCCEEDED(pdevice->CreateBuffer(&vbdesc, &initData, &pMaskEraseBatchVertexBuffer));
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_MeshCache_createMaskEraseBatchVertexBuffer
