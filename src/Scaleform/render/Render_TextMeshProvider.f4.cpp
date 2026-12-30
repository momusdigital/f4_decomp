// Functions of Scaleform/render/Render_TextMeshProvider in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14246b670  Scaleform/kernel/sf_allocator.h:365
namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray {
namespace Scaleform {
class RefCountVImpl {
public:
    void Scaleform_RefCountImpl_Release();   // RefCountVImpl::Release
};
class RefCountNTSImpl {
public:
    void Release() const;
};
namespace Render {
class Mesh : public RefCountVImpl {
};
class MeshKey {
public:
    void Release();
};
class VertexBase {
public:
    uint64_t pad[2];
};
class VertexRef {
public:
    virtual ~VertexRef();
    virtual void AddRef();
    virtual void Release();
};
struct TextVertexData {
    VertexBase kBase;     // 00
    VertexRef kRef;       // 10
};
struct VertexDataPtr {
    ~VertexDataPtr() { if (pObject) pObject->kRef.Release(); }
    TextVertexData* pObject;
};
class TextFill : public RefCountNTSImpl {
};
class MatrixPoolImpl {
public:
    struct DataHeader {
        void Release();
    };
    struct EntryHandle {
        DataHeader* pHeader;
    };
};
extern MatrixPoolImpl::EntryHandle Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle;   // MatrixPoolImpl::HMatrix::NullHandle

struct HMatrix {
    ~HMatrix() {
        if (pHandle != &Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    MatrixPoolImpl::EntryHandle* pHandle;
};

struct MeshPtr {
    ~MeshPtr() { if (pObject) pObject->Scaleform_RefCountImpl_Release(); }
    Mesh* pObject;
};
template <class T>
struct Ptr {
    ~Ptr() { if (pObject) pObject->Release(); }
    T* pObject;
};

enum TextLayerType {};

struct TextMeshLayer {
    TextLayerType Type;            // 00
    unsigned Start;                // 04
    unsigned Count;                // 08
    MeshPtr pMesh;                 // 10
    Ptr<MeshKey> pMeshKey;         // 18
    VertexDataPtr pData;           // 20
    HMatrix M;                     // 28
    Ptr<TextFill> pFill;           // 30
    uint64_t pad38;
};
}

template <class T>
class ConstructorMov {
public:
    static void DestructArray(T* p, size_t count);
};
}

// src: PC_PDB_2019 0x14246b670
template <>
void Scaleform::ConstructorMov<Scaleform::Render::TextMeshLayer>::DestructArray(Scaleform::Render::TextMeshLayer* p, size_t count) {
    p += count - 1;
    for (size_t i = 0; i < count; ++i, --p)
        p->~TextMeshLayer();
}
}   // namespace ns_Scaleform_ConstructorMov_Scaleform_Render_TextMeshLayer_DestructArray

// @f4 0x14246c5a0  Scaleform/render/Render_TextMeshProvider.cpp:389
namespace ns_Scaleform_Render_TextMeshProvider_GetLatestFence {
// src: PC_PDB_2019 0x14246c5a0 (function name, class names)
// src: PDB 1.10.155 (member names, layouts, base classes, template arguments)
namespace Scaleform
{
    namespace Render
    {
        class FenceImpl
        {
        public:
            bool operator>(const FenceImpl& other) const;
        };

        // src: PDB 1.10.155 (members, AddRef, Release, operator>)
        class Fence
        {
        public:
            void AddRef() { RefCount++; }
            void Release();

            // a fence without data counts as already passed
            bool operator>(const Fence& other)
            {
                if (!Data)
                {
                    return false;
                }
                if (!other.Data)
                {
                    return true;
                }
                return *Data > *other.Data;
            }

            union
            {
                FenceImpl* Data;
                uint8_t unknown000[0x8];
            };
            unsigned short RefCount;
            unsigned char HasData;
        };

        class Mesh;
    }

    template <class Elem> class Ptr;

    // src: PDB 1.10.155 (member, operator=, conversion, dereference, destructor)
    template <>
    class Ptr<Render::Fence>
    {
    public:
        Ptr(Render::Fence* p) : pObject(p) {}
        ~Ptr()
        {
            if (pObject)
            {
                pObject->Release();
            }
        }

        Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
            {
                src.pObject->AddRef();
            }
            if (pObject)
            {
                pObject->Release();
            }
            pObject = src.pObject;
            return *this;
        }

        operator Render::Fence*() const { return pObject; }
        Render::Fence& operator*() const { return *pObject; }
        Render::Fence* operator->() const { return pObject; }

        Render::Fence* pObject;
    };

    // src: PDB 1.10.155 (member, conversion)
    template <>
    class Ptr<Render::Mesh>
    {
    public:
        operator Render::Mesh*() const { return pObject; }

        Render::Mesh* pObject;
    };

    // src: PDB 1.10.155 (members, GetSize, operator[])
    template <class Elem>
    class ArrayDH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        const Elem& operator[](unsigned __int64 index) const { return Data[index]; }

        Elem* Data;
        unsigned __int64 Size;
        uint8_t unknown010[0x10];
    };

    namespace Render
    {
        // src: PDB 1.10.155 (members, AllocData, GetSize, operator[])
        template <class Elem, int Count>
        class ArrayReserveLH_Mov
        {
        public:
            struct AllocData
            {
                Elem* pData;
                unsigned __int64 Reserve;
            };

            unsigned __int64 GetSize() const { return Size; }
            const Elem& operator[](unsigned __int64 index) const
            {
                // up to Count elements live in the object itself
                return ((Size > Count) ? AD.pData : reinterpret_cast<const Elem*>(Raw))[index];
            }

            unsigned __int64 Size;
            union
            {
                AllocData AD;
                unsigned char Raw[Count * sizeof(Elem)];
                uint8_t unknown008[0x10];
            };
        };

        // src: PDB 1.10.155 (member)
        class MeshCacheItem
        {
        public:
            uint8_t unknown000[0x50];
            Ptr<Fence> GPUFence;
        };

        // src: PDB 1.10.155 (member)
        class Mesh
        {
        public:
            uint8_t unknown000[0xa0];
            ArrayReserveLH_Mov<MeshCacheItem*, 2> CacheItems;
        };

        // src: PDB 1.10.155 (members)
        struct TextMeshLayer
        {
            uint8_t unknown000[0x10];
            Ptr<Mesh> pMesh;
            uint8_t unknown018[0x28];
        };

        // src: PDB 1.10.155 (members, GetLatestFence)
        class TextMeshProvider
        {
        public:
            Fence* GetLatestFence() const;

            uint8_t unknown000[0x68];
            ArrayDH<TextMeshLayer> Layers;
        };

        Fence* TextMeshProvider::GetLatestFence() const
        {
            Ptr<Fence> latest = 0;
            for (unsigned __int64 i = 0; i < Layers.GetSize(); ++i)
            {
                Mesh* mesh = Layers[i].pMesh;
                if (!mesh)
                {
                    continue;
                }
                for (unsigned __int64 j = 0; j < mesh->CacheItems.GetSize(); ++j)
                {
                    if (!mesh->CacheItems[j]->GPUFence)
                    {
                        continue;
                    }
                    if (!latest || *mesh->CacheItems[j]->GPUFence > *latest)
                    {
                        latest = mesh->CacheItems[j]->GPUFence;
                    }
                }
            }
            return latest;
        }
    }
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_GetLatestFence

// @f4 0x142472350  Scaleform/render/Render_TextMeshProvider.cpp:1528
namespace ns_Scaleform_Render_TextMeshProvider_sortEntries {
extern void Scaleform_Render_TextMeshProvider_addLayer(void *self, void *storage, unsigned __int64 start, unsigned __int64 end);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry(void *self, void const *pheapAddr, unsigned __int64 newSize);
extern void Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer(void *self, void const *pheapAddr, unsigned __int64 newSize);
extern void Scaleform_RefCountNTSImpl_Release(void *self);
extern void Scaleform_RefCountImpl_Release(void *self);
extern void Scaleform_Render_MatrixPoolImpl_HMatrix_operator_assign(void *self, void *other);
extern void Scaleform_Render_MatrixPoolImpl_DataHeader_Release(void *self);

namespace Scaleform {
namespace Render {

struct NTSObj {
    void *vtbl;
    unsigned RefCount;
};

extern char Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle[];

struct HMatrix {
    void **pHeader;
    HMatrix() : pHeader((void **)Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) {}
    ~HMatrix() { if (pHeader != (void **)Scaleform_Render_MatrixPoolImpl_HMatrix_NullHandle) Scaleform_Render_MatrixPoolImpl_DataHeader_Release(*pHeader); }
    void assign(const HMatrix &o) { Scaleform_Render_MatrixPoolImpl_HMatrix_operator_assign(this, (void *)&o); }
};

struct TmpTextMeshEntry {
    unsigned short Type;
    unsigned short Flags;
    unsigned pad4;
    unsigned Data;
    unsigned pad12;
    void *pFill;
    unsigned __int64 a;
    unsigned __int64 b;
    unsigned __int64 c;
};

struct TmpTextLayer {
    unsigned a;
    unsigned b;
    unsigned c;
    NTSObj *pObj;
};

struct TextMeshEntry {
    unsigned short Type;
    unsigned short Flags;
    unsigned Data;
    NTSObj *pFill;
    unsigned __int64 x;
    unsigned __int64 y;
    unsigned __int64 z;
    TextMeshEntry() : pFill(0) {}
    static void *operator new(unsigned __int64, void *p) { return p; }
    static void operator delete(void *, void *) {}
};

struct TextMeshLayer {
    unsigned a;
    unsigned b;
    unsigned c;
    void *pTex;
    unsigned __int64 d;
    unsigned __int64 e;
    HMatrix M;
    NTSObj *pObj;
    float Alpha;
    TextMeshLayer() : pTex(0), d(0), e(0), pObj(0) {}
    static void *operator new(unsigned __int64, void *p) { return p; }
    static void operator delete(void *, void *) {}
};

template<class T, int Sh> struct ArrayPaged {
    void *pHeap;
    unsigned __int64 Size;
    unsigned __int64 n1;
    unsigned __int64 n2;
    T **Pages;
    T &operator[](unsigned __int64 i) const { return Pages[i >> Sh][i & ((1 << Sh) - 1)]; }
};

__forceinline void SetP(NTSObj *&slot, NTSObj *np) { if (slot) Scaleform_RefCountNTSImpl_Release(slot); slot = np; }
__forceinline void SetV(void *&slot, void *np) { if (slot) Scaleform_RefCountImpl_Release(slot); slot = np; }
struct TmpTextStorage {
    char pad[0x28];
    ArrayPaged<TmpTextMeshEntry, 6> Entries;
    ArrayPaged<TmpTextLayer, 4> Layers;
};

struct TextMeshProvider;
struct CmpEntries { void *pCache; };
extern void Scaleform_Alg_QuickSortSliced_TmpTextMeshEntry(void *arr, unsigned __int64 start, unsigned __int64 end, CmpEntries less);

struct TextMeshProvider {
    void *vtbl;
    void *prev;
    void *next;
    void *pCache;
    unsigned Flags;
    char pad0[0x2c - 0x24 + 0x0];
    char pad1[0x48 - 0x30];
    struct EntryArray {
        TextMeshEntry *Data; unsigned __int64 Size; unsigned __int64 Pol; void *pHeap;
        void Resize(unsigned __int64 n) {
            unsigned __int64 old = Size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshEntry(this, pHeap, n);
            if (n > old) {
                TextMeshEntry *p = Data + old;
                for (unsigned __int64 c = n - old; c; --c, ++p)
                    new (p) TextMeshEntry;
            }
        }
    } Entries;
    struct LayerArray {
        TextMeshLayer *Data; unsigned __int64 Size; unsigned __int64 Pol; void *pHeap;
        void Resize(unsigned __int64 n) {
            unsigned __int64 old = Size;
            Scaleform_ArrayDataBase_ResizeNoConstruct_TextMeshLayer(this, pHeap, n);
            if (n > old) {
                TextMeshLayer *p = Data + old;
                for (unsigned __int64 c = n - old; c; --c, ++p)
                    new (p) TextMeshLayer;
            }
        }
    } Layers;

    void addLayer(TmpTextStorage &storage, unsigned __int64 start, unsigned __int64 end) {
        Scaleform_Render_TextMeshProvider_addLayer(this, &storage, start, end);
    }
    void sortEntries(TmpTextStorage &storage);
};

// src: PC_PDB_2019 0x142472350
void TextMeshProvider::sortEntries(TmpTextStorage &storage)
{
    ArrayPaged<TmpTextMeshEntry, 6> &ea = storage.Entries;
    storage.Layers.Size = 0;
    CmpEntries cmp = { pCache };
    Scaleform_Alg_QuickSortSliced_TmpTextMeshEntry(&ea, 0, ea.Size, cmp);

    unsigned __int64 start = 0;
    unsigned __int64 i;
    for (i = 0; i < storage.Entries.Size; ++i) {
        if (storage.Entries[start].Type != storage.Entries[i].Type || storage.Entries[start].pFill != storage.Entries[i].pFill) {
            if (i > start) {
                addLayer(storage, start, i);
                start = i;
            }
        }
    }
    if (i > start)
        addLayer(storage, start, i);

    Entries.Resize(storage.Entries.Size);
    Layers.Resize(storage.Layers.Size);

    for (unsigned __int64 j = 0; j < storage.Entries.Size; ++j) {
        const TmpTextMeshEntry &s = storage.Entries[j];
        TextMeshEntry &d = Entries.Data[j];
        d.Type = s.Type;
        d.Flags = s.Flags;
        d.Data = s.Data;
        SetP(d.pFill, (NTSObj *)s.pFill);
        d.x = s.a;
        d.y = s.b;
        d.z = s.c;
    }
    for (unsigned __int64 j = 0; j < storage.Layers.Size; ++j) {
        const TmpTextLayer &s = storage.Layers[j];
        TextMeshLayer &d = Layers.Data[j];
        d.a = s.a;
        d.b = s.b;
        d.c = s.c;
        SetV(d.pTex, 0);
        d.M.assign(HMatrix());
        NTSObj *p = s.pObj;
        if (p) ++p->RefCount;
        if (d.pObj) Scaleform_RefCountNTSImpl_Release(d.pObj);
        d.pObj = p;
        d.Alpha = 1.0f;
    }
}

}
}
}   // namespace ns_Scaleform_Render_TextMeshProvider_sortEntries
