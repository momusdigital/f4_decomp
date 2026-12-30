// src: Scaleform GFx 4.3.28, Src/Render/Render_GlyphQueue.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1424735d0
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   ;
inline void    operator delete     (void *ptr, void *ptr2)           ;
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
    void PushBack(ValueType* p)
    {
        p->pPrev          =  Root.pPrev;
        p->pNext          = (ValueType*)&Root;
        Root.pPrev->pNext =  p;
        Root.pPrev        =  p;
    }
    static void Remove(ValueType* p)
    {
        p->pPrev->pNext = p->pNext;
        p->pNext->pPrev = p->pPrev;
    }
    void SendToBack(ValueType* p)
    {
        Remove(p);
        PushBack(p);
    }
private:
    ListNode<B> Root;
};
template<class T, class Accessor> class List2
{
public:
    typedef T ValueType;
private:
    ValueType Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
template<class C>
class Ptr
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
template<class T, class Allocator> class ArrayUnsafeBase
{
private:
    T*    Data;
    UPInt Size;
    UPInt Capacity;
};
template<class T, int SID=Stat_Default_Mem>
class ArrayUnsafeLH_POD :
    public ArrayUnsafeBase<T, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
public:
    template<class CRef>
    inline void Add(void* pmemAddr, const CRef& key)
    {
        UPInt hashValue = HashF()(key);
        add(pmemAddr, key, hashValue);
    }
    template<class K>
    const C* GetAlt(const K& key) const
    {
        SPInt   index = findIndexAlt(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }
    void CheckExpand(void* pmemAddr);
private:
    template<class K>
    SPInt findIndexAlt(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = AltHashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }
    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt           index = hashValue;
        const Entry*    e     = &E(index);
        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;
        while(1)
        {
            if (e->GetCachedHash(pTable->SizeMask) == hashValue && e->Value == key)
            {
                return index;
            }
            index = e->NextInChain;
            if (index == (UPInt)-1)
                break;
            e = &E(index);
        }
        return -1;
    }
    template<class CRef>
    void add(void* pmemAddr, const CRef& key, UPInt hashValue)
    {
        CheckExpand(pmemAddr);
        hashValue &= pTable->SizeMask;
        pTable->EntryCount++;
        SPInt   index        = hashValue;
        Entry*  naturalEntry = &(E(index));
        if (naturalEntry->IsEmpty())
        {
            new (naturalEntry) Entry(key, -1);
        }
        else
        {
            SPInt blankIndex = index;
            do {
                blankIndex = (blankIndex + 1) & pTable->SizeMask;
            } while(!E(blankIndex).IsEmpty());
            Entry*  blankEntry = &E(blankIndex);
            if (naturalEntry->GetCachedHash(pTable->SizeMask) == (UPInt)index)
            {
                new (blankEntry) Entry(*naturalEntry);
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = blankIndex;
            }
            else
            {
                SPInt collidedIndex = naturalEntry->GetCachedHash(pTable->SizeMask);
                for (;;)
                {
                    Entry*  e = &E(collidedIndex);
                    if (e->NextInChain == index)
                    {
                        new (blankEntry) Entry(*naturalEntry);
                        e->NextInChain = blankIndex;
                        break;
                    }
                    collidedIndex = e->NextInChain;
                }
                naturalEntry->Value       = key;
                naturalEntry->NextInChain = -1;
            }
        }
        naturalEntry->SetCachedHash(hashValue);
    }
    Entry& E(UPInt index);
    const Entry& E(UPInt index) const
    {
        return *(((Entry*) (pTable + 1)) + index);
    }
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType*  pTable;
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;
    template<class CRef>
    inline void Add(const CRef& key)
    {
        BaseType::Add(this, key);
    }
};
template<class C, class U, class HashF>
struct HashNode
{
    C   First;
    U   Second;
    struct NodeRef
    {
        const C*   pFirst;
        const U*   pSecond;
        NodeRef(const C& f, const U& s) : pFirst(&f), pSecond(&s) { }
        inline UPInt GetHash() const            { return HashF()(*pFirst); }
    };
     HashNode(const NodeRef& src) : First(*src.pFirst), Second(*src.pSecond)  { }
    template<class K>
    bool operator == (const K& src) const   { return (First == src); }
    template<class K>
    static UPInt CalcHash(const K& data)   { return HashF()(data); }
    struct NodeHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return data.GetHash(); }
    };
    struct NodeAltHashF
    {
        template<class K>
        UPInt operator()(const K& data) const { return HashNode<C,U,HashF>::CalcHash(data); }
    };
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    HashsetCachedNodeEntry(const C& key, SPInt next);
    bool    IsEmpty() const            { return NextInChain == -2;  }
    UPInt   GetCachedHash(UPInt maskValue) const  { (maskValue); return HashValue; }
    void    SetCachedHash(UPInt hashValue)        ;
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
public:
    Container   mHash;
public:
    inline void    Add(const C& key, const U& value)
    {
        typename HashNode::NodeRef e(key, value);
        mHash.Add(e);
    }
    inline const U* Get(const C& key) const
    {
        const HashNode* p = mHash.GetAlt(key);
        return p ? &p->Second : 0;
    }
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
}
namespace Scaleform {
template<class T, int PageSize, class Allocator> class ListAllocBase
{
private:
    struct PageType
    {
    };
    struct NodeType
    {
    };
private:
    PageType*   FirstPage;
    PageType*   LastPage;
    unsigned    NumElementsInPage;
    NodeType*   FirstEmptySlot;
    void*       pHeapOrPtr;
};
template<class T, int PageSize=127, int SID=Stat_Default_Mem>
class ListAllocLH_POD :
    public ListAllocBase<T, PageSize, AllocatorLH_POD<T, SID> >
{
};
}
namespace Scaleform { namespace Render {
template <class T>
class Point
{
public:
    T   x;
    T   y;
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
class FontCacheHandle;
struct GlyphParam
{
    FontCacheHandle*    pFont;
    UInt16              GlyphIndex;
    UInt16              FontSize;
    UInt16              Flags;
    UInt16              BlurX;
    UInt16              BlurY;
    UInt16              BlurStrength;
};
}}
namespace Scaleform { namespace Render {
enum FenceType
{
    FenceType_Vertex,
    FenceType_Fragment
};
class FenceImpl
{
};
class Fence
{
};
}}
namespace Scaleform { namespace Render {
struct GlyphRect
{
    UInt16 x,y,w,h;
};
struct GlyphNode;
struct GlyphBand;
struct TextNotifier : public ListNode<TextNotifier>
{
};
struct GlyphSlot : ListNode<GlyphSlot>
{
    GlyphNode*          pRoot;
    GlyphSlot*          pPrevInBand;
    GlyphSlot*          pNextInBand;
    GlyphSlot*          pPrevActive;
    GlyphSlot*          pNextActive;
    GlyphBand*          pBand;
    UInt16              TextureId;
    UInt16              x,w;
    unsigned            PinCount;
    List<TextNotifier>  TextFields;
    Ptr<Fence>          SlotFence;
};
struct GlyphSlot_Active
{
};
struct GlyphNode
{
    GlyphParam     Param;
    GlyphSlot*     pSlot;
    GlyphNode*     pNext;
    GlyphNode*     pNex2;
    GlyphRect      mRect;
    Point<SInt16>  Origin;
};
struct GlyphParamHash
{
    const GlyphParam* Param;
    GlyphParamHash() : Param(0) {}
    GlyphParamHash(const GlyphParam* p) : Param(p) {}
    UPInt operator()(const GlyphParamHash& key) const
    {
        return (((UPInt)key.Param->pFont) >> 6) ^ (UPInt)key.Param->pFont ^
                 (UPInt)key.Param->GlyphIndex ^
                 (UPInt)key.Param->FontSize ^
                 (UPInt)key.Param->Flags ^
                 (UPInt)key.Param->BlurX ^
                ((UPInt)key.Param->BlurY << 1) ^
                 (UPInt)key.Param->BlurStrength;
    }
    bool operator == (const GlyphParamHash& key) const
    {
        return  Param->pFont        == key.Param->pFont &&
                Param->GlyphIndex   == key.Param->GlyphIndex &&
                Param->FontSize     == key.Param->FontSize &&
                Param->Flags        == key.Param->Flags &&
                Param->BlurX        == key.Param->BlurX &&
                Param->BlurY        == key.Param->BlurY &&
                Param->BlurStrength == key.Param->BlurStrength;
    }
};
class GlyphQueue
{
public:
    enum { SID = StatRender_Font_Mem };
    GlyphNode* AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h);
private:
    typedef HashLH<GlyphParamHash, GlyphNode*, GlyphParamHash, SID> CachedGlyphsType;
    typedef List2<GlyphSlot, GlyphSlot_Active>                      ActiveSlotsType;
    GlyphNode*          findSpaceInSlots(unsigned w, unsigned h);
    GlyphNode*          allocateNewSlot(unsigned w, unsigned h);
    GlyphNode*          evictOldSlot(unsigned w, unsigned h);
    unsigned                                    MinSlotSpace;
    unsigned                                    FirstTexture;
    unsigned                                    NumTextures;
    unsigned                                    TextureWidth;
    unsigned                                    TextureHeight;
    unsigned                                    MaxSlotHeight;
    unsigned                                    NumBandsInTexture;
    ListAllocLH_POD<GlyphSlot, 127, SID>        Slots;
    List<GlyphSlot>                             SlotQueue;
    unsigned                                    SlotQueueSize;
    ActiveSlotsType                             ActiveSlots;
    ListAllocLH_POD<GlyphNode, 127, SID>        Glyphs;
    ArrayUnsafeLH_POD<GlyphBand, SID>           Bands;
    CachedGlyphsType                            GlyphHTable;
};
}}
namespace Scaleform { namespace Render {
GlyphNode* GlyphQueue::AllocateGlyph(const GlyphParam& gp, unsigned w, unsigned h)
{
    if (h < MinSlotSpace) MinSlotSpace = h;
    if (w < MinSlotSpace) MinSlotSpace = w;
    GlyphNode* glyph = findSpaceInSlots(w, h);
    if (glyph == 0)
    {
        glyph = allocateNewSlot(w, h);
        if (glyph == 0)
            glyph = evictOldSlot(w, h);
    }
    if (glyph)
    {
        glyph->Param      = gp;
        glyph->Origin.x   = 0;
        glyph->Origin.y   = 0;
        SlotQueue.SendToBack(glyph->pSlot);
        GlyphParamHash h(&glyph->Param);
        if(!GlyphHTable.Get(h))
        {
            GlyphHTable.Add(h, glyph);
        }
        return glyph;
    }
    return 0;
}
}}
