// Functions of Scaleform/render/d3d1x/D3D1x_Shader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <d3d11.h>
#include <new>

// @f4 0x14233aa30  Scaleform/render/d3d1x/D3D1x_Shader.cpp:138
namespace ns_Scaleform_Render_D3D1x_SysVertexFormat_ctor {
namespace Scaleform {

class RefCountImplCore {
public:
    RefCountImplCore() : RefCount(1) {}
    virtual ~RefCountImplCore();

private:
    volatile int RefCount;
};

namespace Render {

class SystemVertexFormat : public RefCountImplCore {
public:
    virtual ~SystemVertexFormat();
};

struct VertexElement {
    unsigned Offset;
    unsigned Attribute;
};

struct VertexFormat {
    unsigned Size;
    VertexElement* pElements;
    SystemVertexFormat* pSysFormat;
};

namespace D3D1x {

struct UniformVar;
struct BatchVar;

struct VertexShaderDesc {
    // src: reasoned names for the attribute metadata and input semantic
    struct VertexAttrDesc {
        const char* Name;
        unsigned Attribute;
        unsigned Offset;
        const char* SemanticName;
        unsigned SemanticIndex;
        DXGI_FORMAT Format;
    };

    unsigned Type;
    unsigned Version;
    unsigned Flags;
    const unsigned char* pBinary;
    int BinarySize;
    const UniformVar* Uniforms;
    const BatchVar* BatchUniforms;
    char NumAttribs;
    VertexAttrDesc Attributes[4];
};

extern void* Scaleform_Render_D3D1x_SysVertexFormat_vftable[];

class SysVertexFormat : public SystemVertexFormat {
public:
    SysVertexFormat(ID3D11Device* pdevice, const VertexFormat* vf, const VertexShaderDesc* pvdesc);

private:
    __declspec(nothrow) void Initialize(ID3D11Device* pdevice, const VertexFormat* vf,
                                        const VertexShaderDesc* pvdesc);
    ID3D11InputLayout* pVDecl;
    D3D11_INPUT_ELEMENT_DESC VertexElements[8];
    unsigned VertexElementCount;
};

// src: reasoned name for the temporary input layout
struct InputLayoutBuilder {
    D3D11_INPUT_ELEMENT_DESC Elements[8];
    unsigned short Count;
};

// src: PC_PDB_2019 0x14233aa30
SysVertexFormat::SysVertexFormat(ID3D11Device* pdevice, const VertexFormat* vf, const VertexShaderDesc* pvdesc)
    : pVDecl(0)
{
    *(void**)this = Scaleform_Render_D3D1x_SysVertexFormat_vftable;
    Initialize(pdevice, vf, pvdesc);
}

__forceinline void SysVertexFormat::Initialize(ID3D11Device* pdevice, const VertexFormat* vf,
                                        const VertexShaderDesc* pvdesc)
{
    const VertexElement* element = vf->pElements;
    while (element->Attribute && (element->Attribute & 0xf00) != 0x100)
        ++element;

    InputLayoutBuilder builder;
    builder.Count = 0;
    for (int i = 0; i < pvdesc->NumAttribs; ++i) {
        const VertexShaderDesc::VertexAttrDesc& attribute = pvdesc->Attributes[i];
        D3D11_INPUT_ELEMENT_DESC& desc = builder.Elements[builder.Count++];
        desc.SemanticName = attribute.SemanticName;
        desc.SemanticIndex = attribute.SemanticIndex;
        desc.Format = attribute.Format;
        desc.InputSlot = 0;
        desc.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
        desc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        desc.InstanceDataStepRate = 0;
    }

    memcpy(VertexElements, builder.Elements, builder.Count * sizeof(*VertexElements));
    VertexElementCount = builder.Count;
    if (FAILED(pdevice->CreateInputLayout(builder.Elements, builder.Count, pvdesc->pBinary,
                                          pvdesc->BinarySize, &pVDecl))) {
        if (pVDecl)
            pVDecl->Release();
        pVDecl = 0;
    }
    memcpy(VertexElements, builder.Elements, sizeof(VertexElements));
}

} // namespace D3D1x
} // namespace Render
} // namespace Scaleform
}   // namespace ns_Scaleform_Render_D3D1x_SysVertexFormat_ctor

// @f4 0x14233bce0  Scaleform/render/render_shader.h:559
namespace ns_Scaleform_Render_StaticShaderManager_MapVertexFormat {
// src: PC_PDB_2019 0x14233bce0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; unused slots and gaps are named by offset)
// VertexShaderDesc::GetDesc(ShaderType, ShaderVersion) (src: PDB 1.10.155); the shared map names this address LookupTablePointer, so the call binds through that name and its prototype.
void* LookupTablePointer(void* p, int n);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef __int64 SPInt;

    namespace Alg
    {
        template <class T>
        inline const T Max(const T a, const T b)
        {
            return (b < a) ? a : b;
        }

        template <int boundary, class T>
        inline const T Align(const T v)
        {
            return (v + (boundary - 1)) & ~(boundary - 1);
        }
    }


    struct AllocInfo
    {
        AllocInfo(unsigned id, const char*, unsigned) : StatId(id) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class MemoryHeap: the allocation slots; the others are named by their vtable offset; overloaded slots are declared in the library's order)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008() = 0;
        virtual void unknown010() = 0;
        virtual void unknown018() = 0;
        virtual void unknown020() = 0;
        virtual void unknown028() = 0;
        virtual void unknown030() = 0;
        virtual void unknown038() = 0;
        virtual void unknown040() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* p, size_t newSize) = 0;
        virtual void Free(void* p) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, const AllocInfo* info = 0) = 0;
        virtual void* AllocAutoHeap(const void* addr, size_t size, size_t align, const AllocInfo* info = 0) = 0;
    };

    // The library's global heap pointer has no name in the shared map.
    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

    // src: PDB 1.10.155 (class Memory: the global-heap entry point used by the paged buffers)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* addr, size_t size) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size); }
    };

    // src: PDB 1.10.155 (class template Ptr: the reference-counted pointer; only its zeroing constructor matters here)
    template <class T>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        T* pObject;
    };

    // src: PDB 1.10.155 (class template FixedSizeHash: hashes the object's bytes)
    template <class T>
    class FixedSizeHash
    {
    public:
        static inline UPInt SDBM_Hash(const void* data, UPInt size, UPInt seed = 5381)
        {
            const unsigned char* bytes = (const unsigned char*)data;
            UPInt h = seed;
            while (size > 0)
            {
                size--;
                h = (h << 16) + (h << 6) - h + (UPInt)bytes[size];
            }
            return h;
        }

        UPInt operator()(const T& data) const
        {
            const unsigned char* p = (const unsigned char*)&data;
            int size = sizeof(T);
            return SDBM_Hash(p, size);
        }
    };

    // src: PDB 1.10.155 (class template AllocatorLH: only its name takes part here)
    template <class T, int Nn>
    struct AllocatorLH
    {
        static void Free(void* p);
    };

    // src: PDB 1.10.155 (struct template HashNode: a key and a value, the reference form used to pass both into a set)
    template <class Q1, class Q2, class Q3>
    struct HashNode
    {
        Q1 First;
        Q2 Second;

        struct NodeRef
        {
            const Q1* pFirst;
            const Q2* pSecond;

            NodeRef(const Q1& f, const Q2& s) : pFirst(&f), pSecond(&s) {}
            NodeRef(const NodeRef& src) : pFirst(src.pFirst), pSecond(src.pSecond) {}
            inline UPInt GetHash() const { return Q3()(*pFirst); }
        };

        template <class X>
        bool operator==(const X& src) const { return First == src; }

        template <class X>
        static UPInt CalcHash(const X& data) { return Q3()(data); }

        inline UPInt GetHash() const { return Q3()(First); }

        struct NodeHashF
        {
            template <class X>
            UPInt operator()(const X& data) const { return data.GetHash(); }
        };

        struct NodeAltHashF
        {
            template <class X>
            UPInt operator()(const X& data) const { return HashNode<Q1, Q2, Q3>::CalcHash(data); }
        };
    };

    // src: PDB 1.10.155 (class template HashsetCachedNodeEntry: chain link, cached hash and the node)
    template <class Q1, class Q2>
    class HashsetCachedNodeEntry
    {
    public:
        SPInt NextInChain;
        UPInt HashValue;
        Q1 Value;

        bool IsEmpty() const { return NextInChain == -2; }
        UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
    };

    // src: PDB 1.10.155 (class template HashSetBase: the lookup side; the game keeps Set out of line)
    template <class Q1, class Q2, class Q3, class Q4, class Q5>
    class HashSetBase
    {
    public:
        struct TableType
        {
            UPInt EntryCount;
            UPInt SizeMask;
        };

        TableType* pTable;

        template <class X>
        void Set(void* pmemAddr, const X& key);

        template <class X>
        const Q1* GetAlt(const X& key) const
        {
            SPInt index = findIndexAlt(key);
            if (index >= 0)
                return &E(index).Value;
            return 0;
        }

    private:
        Q5& E(UPInt index) const
        {
            return *(((Q5*)(pTable + 1)) + index);
        }

        template <class X>
        SPInt findIndexAlt(const X& key) const
        {
            if (pTable == 0)
                return -1;
            UPInt hashValue = Q3()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class X>
        SPInt findIndexCore(const X& key, UPInt hashValue) const
        {
            UPInt index = hashValue;
            const Q5* e = &E(index);
            if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
                return -1;
            while (1)
            {
                if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
                    return index;
                index = e->NextInChain;
                if (index == (UPInt)-1)
                    break;
                e = &E(index);
            }
            return -1;
        }
    };

    // src: PDB 1.10.155 (class template HashSet)
    template <class Q1, class Q2, class Q3, class Q4, class Q5>
    class HashSet : public HashSetBase<Q1, Q2, Q3, Q4, Q5>
    {
    public:
        typedef HashSetBase<Q1, Q2, Q3, Q4, Q5> BaseType;

        template <class X>
        void Set(const X& key)
        {
            BaseType::Set(this, key);
        }
    };

    // src: PDB 1.10.155 (class template Hash: a key / value map over a set of nodes)
    template <class Q1, class Q2, class Q3, class Q4, class Q5, class Q6, class Q7>
    class Hash
    {
    public:
        Q7 mHash;

        inline void Set(const Q1& key, const Q2& value)
        {
            typename Q5::NodeRef e(key, value);
            mHash.Set(e);
        }

        bool Get(const Q1& key, Q2* pvalue) const
        {
            const Q5* p = mHash.GetAlt(key);
            if (p)
            {
                if (pvalue)
                    *pvalue = p->Second;
                return true;
            }
            return false;
        }
    };

    // src: PDB 1.10.155 (class template HashLH)
    template <class Q1, class Q2, class Q3, int Nn, class Q5, class Q6>
    class HashLH : public Hash<Q1, Q2, Q3, AllocatorLH<Q1, Nn>, Q5, Q6,
                               HashSet<Q5, typename Q5::NodeHashF, typename Q5::NodeAltHashF, AllocatorLH<Q1, Nn>, Q6> >
    {
    };

    namespace Render
    {
        enum PrimitiveFillType
        {
            PrimFill_None = 0,
            PrimFill_Mask = 1,
            PrimFill_SolidColor = 2,
            PrimFill_VColor = 3,
            PrimFill_VColor_EAlpha = 4,
            PrimFill_Texture = 5,
            PrimFill_Texture_EAlpha = 6,
            PrimFill_Texture_VColor = 7,
            PrimFill_Texture_VColor_EAlpha = 8,
            PrimFill_2Texture = 9,
            PrimFill_2Texture_EAlpha = 10,
            PrimFill_UVTexture = 11,
            PrimFill_UVTextureAlpha_VColor = 12,
            PrimFill_UVTextureDFAlpha_VColor = 13,
            PrimFill_Type_Count = 14
        };

        enum PrimitiveFillFlags
        {
            FF_Multiply = 1,
            FF_Invert = 2,
            FF_AlphaWrite = 4,
            FF_Cxform = 8,
            FF_3DProjection = 0x10,
            FF_Blending = 0x20,
            FF_BlendMask = 3
        };

        enum VertexFormatFlags
        {
            MVF_AlignVertexStride = 1,
            MVF_AlignVertexAttrs = 2,
            MVF_Align = 3,
            MVF_ReverseColor = 4,
            MVF_HasInstancing = 8,
            MVF_NoBatching = 0x10,
            MVF_EndianSwapFactors = 0x20
        };

        enum VertexElementType
        {
            VET_Argument_Flag = 0x10000,
            VET_Components_Mask = 15,
            VET_CompType_Mask = 0xf0,
            VET_CompType_Shift = 4,
            VET_Usage_Mask = 0xf00,
            VET_Index_Mask = 0xf000,
            VET_Index_Shift = 12,
            VET_U8N = 0x10,
            VET_U8 = 0x20,
            VET_I8 = 0x70,
            VET_None = 0,
            VET_Color = 0x200,
            VET_Instance = 0x400,
            VET_ColorRGBA8 = 0x214,
            VET_ColorARGB8 = 0x251,
            VET_FactorAlpha8 = 0x1211,
            VET_T0Weight8 = 0x2211,
            VET_Instance8 = 0x10421
        };

        enum VertexElementDataType
        {
            VEDT_None = 0,
            VEDT_U8N = 1,
            VEDT_U8 = 2,
            VEDT_S16 = 3,
            VEDT_U16 = 4,
            VEDT_U32 = 5,
            VEDT_F32 = 6,
            VEDT_I8 = 7,
            VEDT_I16 = 8
        };

        enum VertexElementUsageType
        {
            VEUT_None = 0,
            VETT_Pos = 1,
            VETT_Color = 2,
            VETT_TexCoord = 3,
            VETT_Instance = 4
        };

        enum VertexElementIndexType
        {
            VEIT_None = 0,
            VEIT_Index1 = 1,
            VEIT_Index2 = 2
        };

        // src: PDB 1.10.155 (struct AttributeType: the bit-field view of a vertex attribute word)
        struct AttributeType
        {
            unsigned Components : 4;
            VertexElementDataType DataType : 4;
            VertexElementUsageType UsageType : 4;
            VertexElementIndexType IndexType : 4;
            unsigned Argument : 1;
        };

        // The library's file-static size table of the component types (the game's copy has no map name).
        extern const unsigned VertexTypeSizes_D3D1x_Shader[6];

        // src: PDB 1.10.155 (struct VertexElement: an offset and an attribute word, also readable as bit-fields)
        struct VertexElement
        {
            unsigned Offset;
            union
            {
                unsigned Attribute;
                AttributeType AttributeNice;
            };

            inline unsigned CompSize() const
            {
                return VertexTypeSizes_D3D1x_Shader[((Attribute & VET_CompType_Mask) >> VET_CompType_Shift) - 1];
            }

            inline unsigned Size() const
            {
                return (Attribute & VET_Components_Mask) * CompSize();
            }

            inline bool operator==(const VertexElement& o) const
            {
                return (Offset == o.Offset) && (Attribute == o.Attribute);
            }
        };

        class SystemVertexFormat;

        // src: PDB 1.10.155 (struct VertexFormat)
        struct VertexFormat
        {
            unsigned Size;
            VertexElement* pElements;
            Ptr<SystemVertexFormat> pSysFormat;

            const VertexElement* GetElement(unsigned attrValue, unsigned attrMask) const
            {
                const VertexElement* e = pElements;
                while (e->Attribute != VET_None)
                {
                    if ((e->Attribute & attrMask) == attrValue)
                        return e;
                    e++;
                }
                return 0;
            }
        };

        // src: PDB 1.10.155 (struct SourceFormatHash: the key of the computed-format hash; the members leave no padding)
        struct SourceFormatHash
        {
            SourceFormatHash(PrimitiveFillType fill, const VertexFormat* sourceFormat, unsigned flags)
                : FillType(fill), FormatFlags(flags), SourceFormat(sourceFormat)
            {
            }

            bool operator==(const SourceFormatHash& other) const
            {
                return other.FillType == FillType && other.SourceFormat == SourceFormat && other.FormatFlags == FormatFlags;
            }

            PrimitiveFillType FillType;
            unsigned FormatFlags;
            const VertexFormat* SourceFormat;
        };

        // src: PDB 1.10.155 (struct ResultFormat)
        struct ResultFormat
        {
            const VertexFormat* single;
            const VertexFormat* batch;
            const VertexFormat* instanced;
        };

        // src: PDB 1.10.155 (class ProfileViews: the profiler; the slot used here by name, the others by offset)
        class ProfileViews
        {
        public:
            virtual ~ProfileViews();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual PrimitiveFillType GetFillType(PrimitiveFillType fill) const;

            unsigned char unknown008x[0x100];
        };

        // src: PDB 1.10.155 (class template PagedItemBuffer: items are appended to fixed-size pages chained from the first)
        template <class Q1, int Nn>
        class PagedItemBuffer
        {
        public:
            struct Page
            {
                Page* pNext;
                unsigned Count;
                Q1 Items[Nn];

                Page* GetNextPage() const { return pNext; }
                unsigned GetSize() const { return Count; }
                Q1& GetItem(unsigned index) { return Items[index]; }
            };

        private:
            Page* pPages;
            Page* pLast;

            void ensureCountAvailable(unsigned count)
            {
                if (!pLast)
                {
                    pLast = pPages = (Page*)Memory::AllocAutoHeap(this, sizeof(Page));
                    pLast->pNext = 0;
                    pLast->Count = 0;
                }
                else if ((pLast->Count + count) > Nn)
                {
                    Page* plast = pLast;
                    pLast = (Page*)Memory::AllocAutoHeap(this, sizeof(Page));
                    plast->pNext = pLast;
                    pLast->pNext = 0;
                    pLast->Count = 0;
                }
            }

        public:
            Q1* AddItem()
            {
                ensureCountAvailable(1);
                Q1* pitem = &pLast->Items[pLast->Count];
                ::new (pitem) Q1;
                pLast->Count++;
                return pitem;
            }

            Q1* AddItems(Q1* source, unsigned count)
            {
                ensureCountAvailable(count);
                Q1* pitems = &pLast->Items[pLast->Count];
                for (unsigned i = 0; i < count; i++)
                    ::new (pitems + i) Q1(source[i]);
                pLast->Count += count;
                return pitems;
            }

            Page* GetFirstPage() const { return pPages; }
        };

        // src: PDB 1.10.155 (class template MultiKeyCollection: stores a value under a run of key elements)
        template <class Q1, class Q2, int M1, int M2>
        class MultiKeyCollection
        {
            struct ValueItem
            {
                Q1* pKey;
                unsigned KeyCount;
                Q2 Value;
            };

            typedef PagedItemBuffer<Q1, M1> KeyBufferType;
            typedef PagedItemBuffer<ValueItem, M2> ValueBufferType;

            KeyBufferType KeyBuffer;
            ValueBufferType ValueBuffer;

        public:
            Q2* Find(Q1* keys, unsigned count = 1)
            {
                typename ValueBufferType::Page* pvp = ValueBuffer.GetFirstPage();
                while (pvp)
                {
                    for (unsigned i = 0; i < pvp->GetSize(); i++)
                    {
                        ValueItem& item = pvp->GetItem(i);
                        if (item.KeyCount == count)
                        {
                            unsigned j;
                            for (j = 0; j < count; j++)
                                if (!(item.pKey[j] == keys[j]))
                                    break;
                            if (j == count)
                                return &item.Value;
                        }
                    }
                    pvp = pvp->GetNextPage();
                }
                return 0;
            }

            Q2* Add(Q1** ppnewKeys, Q1* keys, unsigned count = 1)
            {
                *ppnewKeys = KeyBuffer.AddItems(keys, count);
                ValueItem* p = ValueBuffer.AddItem();
                if (!*ppnewKeys || !p)
                    return 0;
                p->pKey = *ppnewKeys;
                p->KeyCount = count;
                return &p->Value;
            }
        };

        namespace D3D1x
        {
            // src: PDB 1.10.155 (struct ShaderDesc: the shader type and version enumerations; only the entries used here)
            struct ShaderDesc
            {
                enum ShaderType
                {
                    ST_None = 0,
                    ST_base_Mul = 1,
                    ST_base_Inv = 0x40,
                    ST_base_Position3d = 8,
                    ST_base_Batch = 2,
                    ST_base_Instanced = 4,
                    ST_base_Cxform = 0x10,
                    ST_base_CxformAc = 0x100,
                    ST_TexTG = 1,
                    ST_TexTGEAlpha = 0x21,
                    ST_TexTGTexTG = 0x201,
                    ST_TexTGTexTGEAlpha = 0x221,
                    ST_TexTGVertex = 0x401,
                    ST_TexTGVertexEAlpha = 0x421,
                    ST_Vertex = 0x8001,
                    ST_VertexEAlpha = 0x8021,
                    ST_Solid = 0x20000,
                    ST_Text = 0x20800,
                    ST_TexUV = 0x21000
                };

                enum ShaderVersion
                {
                    ShaderVersion_D3D1xFL91 = 0,
                    ShaderVersion_D3D1xFL93 = 1,
                    ShaderVersion_D3D1xFL10X = 2,
                    ShaderVersion_D3D1xFL11X = 3,
                    ShaderVersion_Count = 4,
                    ShaderVersion_Default = 0
                };
            };

            // src: PDB 1.10.155 (struct VertexShaderDesc: the compiled vertex shader and its attribute list)
            struct VertexShaderDesc
            {
                struct VertexAttrDesc
                {
                    const char* Name;
                    unsigned Attr;
                    const char* SemanticName;
                    unsigned SemanticIndex;
                    unsigned Format;
                };

                ShaderDesc::ShaderType Type;
                ShaderDesc::ShaderVersion Version;
                unsigned Flags;
                const unsigned char* pBinary;
                int BinarySize;
                const void* Uniforms;
                const void* BatchUniforms;
                char NumAttribs;
                VertexAttrDesc Attributes[4];

                static const VertexShaderDesc* GetDesc(ShaderDesc::ShaderType type, ShaderDesc::ShaderVersion version);
            };

            struct Uniform
            {
            };

            struct ShaderInterface
            {
            };

            struct Texture
            {
            };
        }

        // src: PDB 1.10.155 (class template StaticShaderManager: the vertex format side)
        template <class Q1, class Q2, class Q3, class Q4, class Q5>
        class StaticShaderManager
        {
        public:
            typedef typename Q2::VertexAttrDesc VertexAttrDesc;
            typedef typename Q1::ShaderType ShaderType;
            typedef typename Q1::ShaderVersion ShaderVersion;

            virtual ~StaticShaderManager();
            virtual ShaderVersion GetShaderVersion() const;

        protected:
            MultiKeyCollection<VertexElement, VertexFormat, 32, 8> VFormats;
            ProfileViews* Profiler;

        public:
            ShaderType StaticShaderForFill(PrimitiveFillType fill, unsigned& fillflags, unsigned batchType)
            {
                unsigned shader = Q1::ST_None;

                switch (fill)
                {
                default:
                case PrimFill_None:
                case PrimFill_Mask:
                case PrimFill_SolidColor:
                    shader = Q1::ST_Solid;
                    fillflags &= ~FF_Cxform;
                    break;

                case PrimFill_VColor:
                    shader = Q1::ST_Vertex;
                    break;

                case PrimFill_VColor_EAlpha:
                    shader = Q1::ST_VertexEAlpha;
                    break;

                case PrimFill_Texture:
                    shader = Q1::ST_TexTG;
                    break;

                case PrimFill_Texture_EAlpha:
                    shader = Q1::ST_TexTGEAlpha;
                    break;

                case PrimFill_Texture_VColor:
                    shader = Q1::ST_TexTGVertex;
                    break;

                case PrimFill_Texture_VColor_EAlpha:
                    shader = Q1::ST_TexTGVertexEAlpha;
                    break;

                case PrimFill_2Texture:
                    shader = Q1::ST_TexTGTexTG;
                    break;

                case PrimFill_2Texture_EAlpha:
                    shader = Q1::ST_TexTGTexTGEAlpha;
                    break;

                case PrimFill_UVTexture:
                    shader = Q1::ST_TexUV;
                    break;

                case PrimFill_UVTextureAlpha_VColor:
                    shader = Q1::ST_Text;
                    fillflags |= FF_Cxform;
                    break;
                }

                if (shader != Q1::ST_Text)
                {
                    if ((fillflags & (FF_AlphaWrite | FF_Cxform)) == (FF_AlphaWrite | FF_Cxform))
                        shader += Q1::ST_base_CxformAc;
                    else if ((fillflags & FF_Cxform))
                        shader += Q1::ST_base_Cxform;
                }

                switch (batchType)
                {
                case 1:
                    shader += Q1::ST_base_Batch;
                    break;

                case 2:
                    shader += Q1::ST_base_Instanced;
                    break;

                default:
                    break;
                }

                if (fillflags & FF_Multiply)
                    shader += Q1::ST_base_Mul;
                if (fillflags & FF_Invert)
                    shader += Q1::ST_base_Inv;

                if (fillflags & FF_3DProjection)
                    shader += Q1::ST_base_Position3d;

                return (ShaderType)shader;
            }

            const VertexFormat* GetVertexFormat(VertexElement* pelements, unsigned count, unsigned size, unsigned alignment = 1)
            {
                VertexFormat* pformat = VFormats.Find(pelements, count);
                if (pformat)
                    return pformat;

                pformat = VFormats.Add(&pelements, pelements, count);
                if (!pformat)
                    return 0;

                size = (size + (alignment - 1)) & ~(alignment - 1);

                pformat->Size = size;
                pformat->pElements = pelements;
                return pformat;
            }

            HashLH<SourceFormatHash, ResultFormat, FixedSizeHash<SourceFormatHash>, 2,
                   HashNode<SourceFormatHash, ResultFormat, FixedSizeHash<SourceFormatHash> >,
                   HashsetCachedNodeEntry<HashNode<SourceFormatHash, ResultFormat, FixedSizeHash<SourceFormatHash> >,
                                          typename HashNode<SourceFormatHash, ResultFormat, FixedSizeHash<SourceFormatHash> >::NodeHashF> >
                VertexFormatComputedHash;

            void MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat, const VertexFormat** single,
                                 const VertexFormat** batch, const VertexFormat** instanced, unsigned flags = 0);
        };

        // src: PC_PDB_2019 0x14233bce0
        template <>
        void StaticShaderManager<D3D1x::ShaderDesc, D3D1x::VertexShaderDesc, D3D1x::Uniform, D3D1x::ShaderInterface,
                                 D3D1x::Texture>::MapVertexFormat(PrimitiveFillType fill, const VertexFormat* sourceFormat,
                                                                  const VertexFormat** single, const VertexFormat** batch,
                                                                  const VertexFormat** instanced, unsigned flags)
        {
            fill = Profiler->GetFillType(fill);

            ResultFormat result;
            SourceFormatHash sourceKey(fill, sourceFormat, flags);
            if (VertexFormatComputedHash.Get(sourceKey, &result))
            {
                *single = result.single;
                *batch = result.batch;
                *instanced = result.instanced;
                return;
            }

            unsigned fillflags = 0;
            ShaderType shader = StaticShaderForFill(fill, fillflags, 0);
            const D3D1x::VertexShaderDesc* pshader = (const D3D1x::VertexShaderDesc*)LookupTablePointer((void*)(UPInt)(unsigned)shader, GetShaderVersion());

            if (pshader == 0)
            {
                *batch = *single = *instanced = 0;
                return;
            }

            const D3D1x::VertexShaderDesc::VertexAttrDesc* psvf = pshader->Attributes;
            const unsigned maxVertexElements = 8;
            VertexElement outf[maxVertexElements];
            unsigned size = 0, maxalign = 4;
            int batchOffset = -1, batchElement = -1;
            int j = 0;

            for (int i = 0; i < pshader->NumAttribs; i++)
            {
                if ((psvf[i].Attr & (VET_Usage_Mask | VET_Index_Mask | VET_Components_Mask)) == (VET_Color | (1 << VET_Index_Shift) | 4))
                {
                    if ((flags & MVF_EndianSwapFactors) == 0)
                    {
                        outf[j].Offset = size;
                        outf[j].Attribute = VET_T0Weight8;
                        j++;
                        outf[j].Offset = size + 3;
                        outf[j].Attribute = VET_FactorAlpha8;
                        batchOffset = size + 2;
                        batchElement = j;
                    }
                    else
                    {
                        outf[j].Offset = size;
                        outf[j].Attribute = VET_FactorAlpha8;
                        j++;
                        outf[j].Offset = size + 3;
                        outf[j].Attribute = VET_T0Weight8;
                        batchElement = j;
                        batchOffset = size + 1;
                    }
                    j++;
                    size += 4;
                    continue;
                }

                const VertexElement* pv = sourceFormat->GetElement(psvf[i].Attr & (VET_Usage_Mask | VET_Index_Mask),
                                                                    VET_Usage_Mask | VET_Index_Mask);
                if (!pv)
                {
                    *batch = *single = *instanced = 0;
                    return;
                }
                outf[j] = *pv;
                outf[j].Offset = size;

                if (flags & MVF_ReverseColor)
                {
                    if ((pv->Attribute & (VET_Usage_Mask | VET_CompType_Mask | VET_Components_Mask)) == VET_ColorRGBA8)
                        outf[j].Attribute = VET_ColorARGB8 | (pv->Attribute & ~(VET_Usage_Mask | VET_CompType_Mask | VET_Components_Mask));
                }
                else
                {
                    if ((pv->Attribute & (VET_Usage_Mask | VET_CompType_Mask | VET_Components_Mask)) == VET_ColorARGB8)
                        outf[j].Attribute = VET_ColorRGBA8 | (pv->Attribute & ~(VET_Usage_Mask | VET_CompType_Mask | VET_Components_Mask));
                }

                maxalign = Alg::Max(maxalign, pv->CompSize());
                size += outf[j].Size();
                if (flags & MVF_AlignVertexAttrs)
                    size = (size + 3) & ~3;

                j++;
            }
            outf[j].Attribute = VET_None;
            outf[j].Offset = 0;
            *single = GetVertexFormat(outf, j + 1, size, flags & MVF_AlignVertexStride ? maxalign : 1);

            if (flags & MVF_HasInstancing)
            {
                outf[j].Attribute = VET_Instance | VET_I8 | 1 | VET_Argument_Flag;
                outf[j].Offset = 0;
                outf[j + 1].Attribute = VET_None;
                outf[j + 1].Offset = 0;
                *instanced = GetVertexFormat(outf, j + 2, size, flags & MVF_AlignVertexStride ? maxalign : 1);
            }
            else
            {
                *instanced = 0;
            }

            if ((flags & MVF_NoBatching) == 0)
            {
                if (batchOffset >= 0)
                {
                    for (int i = j - 1; i >= batchElement; i--)
                        outf[i + 1] = outf[i];

                    outf[batchElement].Attribute = VET_Instance8;
                    outf[batchElement].Offset = batchOffset;
                }
                else
                {
                    outf[j].Attribute = VET_Instance8;
                    outf[j].Offset = (flags & MVF_EndianSwapFactors) == 0 ? size : size + 3;
                    size += outf[j].Size();
                    if (flags & MVF_AlignVertexAttrs)
                        size = Alg::Align<4>(size);
                }
                outf[j + 1].Attribute = VET_None;
                outf[j + 1].Offset = 0;
                *batch = GetVertexFormat(outf, j + 2, size, flags & MVF_AlignVertexStride ? maxalign : 1);
            }
            else
            {
                *batch = 0;
            }

            result.single = *single;
            result.batch = *batch;
            result.instanced = *instanced;
            VertexFormatComputedHash.Set(sourceKey, result);
        }
    }
}
}   // namespace ns_Scaleform_Render_StaticShaderManager_MapVertexFormat
