// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, Allocator::AllocateParagraphFormat
// src: PC_PDB_2019 0x14226ede0
typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

inline void* operator new(UPInt, void* p, int) { return p; }
inline void operator delete(void*, void*, int) {}

namespace Scaleform {

class MemoryHeap {
public:
    virtual void* v00(); virtual void* v01(); virtual void* v02(); virtual void* v03();
    virtual void* v04(); virtual void* v05(); virtual void* v06(); virtual void* v07();
    virtual void* v08(); virtual void* v09();
    virtual void* Alloc(UPInt size, void* info);
};

class RefCountNTSImplCore {
protected:
    int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) {}
    virtual ~RefCountNTSImplCore();
};

template<class C, int Stat> class RefCountBaseNTS : public RefCountNTSImplCore {
};

template<class T, int SID> struct AllocatorLH {};

template<class C, class HashF>
class HashsetCachedEntry
{
public:
    SPInt NextInChain;
    UPInt HashValue;
    C     Value;
    bool  IsEmpty() const { return NextInChain == -2; }
    bool  IsEndOfChain() const { return NextInChain == -1; }
    UPInt GetCachedHash(UPInt maskValue) const { return HashValue; }
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
    enum { HashMinSize = 8 };
public:
    struct TableType
    {
        UPInt EntryCount;
        UPInt SizeMask;
    };
    TableType* pTable;

    Entry& E(UPInt index) { return *(((Entry*)(pTable + 1)) + index); }
    const Entry& E(UPInt index) const { return *(((const Entry*)(pTable + 1)) + index); }

    template<class K>
    C* Get(const K& key)
    {
        SPInt index = findIndex(key);
        if (index >= 0)
            return &E(index).Value;
        return 0;
    }

    UPInt GetSize() const
    {
        UPInt n = 0;
        if (pTable)
            n = (UPInt)pTable->EntryCount;
        return n;
    }

    void SetCapacity(void* pmemAddr, UPInt newSize)
    {
        UPInt newRawSize = (newSize * 5) / 4;
        if (newRawSize <= GetSize())
            return;
        setRawCapacity(pmemAddr, newRawSize);
    }

    template<class CRef>
    void Set(void* pmemAddr, const CRef& key);

private:
    void setRawCapacity(void* pmemAddr, UPInt newSize);

    template<class K>
    SPInt findIndex(const K& key) const
    {
        if (pTable == 0)
            return -1;
        UPInt hashValue = HashF()(key) & pTable->SizeMask;
        return findIndexCore(key, hashValue);
    }

    template<class K>
    SPInt findIndexCore(const K& key, UPInt hashValue) const
    {
        UPInt index = hashValue;
        const Entry* e = &E(index);

        if (e->IsEmpty() || (e->GetCachedHash(pTable->SizeMask) != index))
            return -1;

        while (1)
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
};

template<class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    typedef HashSetBase<C, HashF, AltHashF, Allocator, Entry> BaseType;

    template<class CRef>
    void Set(const CRef& key) { BaseType::Set(this, key); }

    void SetCapacity(UPInt newSize) { BaseType::SetCapacity(this, newSize); }
};

template<class C, class HashF, class AltHashF, int SID, class Entry>
class HashSetLH : public HashSet<C, HashF, AltHashF, AllocatorLH<C, SID>, Entry>
{
};

namespace Render { namespace Text {

class Allocator;

class ParagraphFormat
{
    Allocator* pAllocator;
    unsigned RefCount;
    unsigned* pTabStops;
    unsigned short BlockIndent;
    short Indent;
    short Leading;
    unsigned short LeftMargin;
    unsigned short RightMargin;
    unsigned short PresentMask;
public:
    struct HashFunctor
    {
        UPInt operator()(const ParagraphFormat* pfmt) const { return CalcHash(*pfmt); }
        static UPInt CalcHash(const ParagraphFormat& fmt);
    };
    ParagraphFormat(const ParagraphFormat& src, Allocator* allocator = 0);
    void AddRef() { ++RefCount; }

    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,

        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    bool IsAlignmentSet() const   { return (PresentMask & PresentMask_Alignment) != 0; }
    unsigned GetAlignment() const { return (PresentMask & Mask_Align) >> Shift_Align; }
    bool IsBulletSet() const      { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const         { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
    bool IsBlockIndentSet() const { return (PresentMask & PresentMask_BlockIndent) != 0; }
    unsigned GetBlockIndent() const { return BlockIndent; }
    bool IsIndentSet() const      { return (PresentMask & PresentMask_Indent) != 0; }
    int GetIndent() const         { return Indent; }
    bool IsLeadingSet() const     { return (PresentMask & PresentMask_Leading) != 0; }
    int GetLeading() const        { return Leading; }
    bool IsLeftMarginSet() const  { return (PresentMask & PresentMask_LeftMargin) != 0; }
    unsigned GetLeftMargin() const { return LeftMargin; }
    bool IsRightMarginSet() const { return (PresentMask & PresentMask_RightMargin) != 0; }
    unsigned GetRightMargin() const { return RightMargin; }
    bool IsTabStopsSet() const    { return (PresentMask & PresentMask_TabStops) != 0; }
    bool IsDisplaySet() const     { return (PresentMask & PresentMask_Display) != 0; }
    unsigned GetDisplay() const   { return (PresentMask & Mask_Display) >> Shift_Display; }
};

inline UPInt SDBM_Hash(const void* data_in, UPInt size, UPInt seed = 5381)
{
    const unsigned char* data = (const unsigned char*)data_in;
    UPInt h = seed;
    while (size > 0)
    {
        --size;
        h = (h << 16) + (h << 6) - h + (UPInt)data[size];
    }
    return h;
}

UPInt ParagraphFormat::HashFunctor::CalcHash(const ParagraphFormat& data)
{
    UPInt hash = 0;
    if (data.IsTabStopsSet() && data.pTabStops)
        hash ^= SDBM_Hash(data.pTabStops, (data.pTabStops[0] + 1) * sizeof(unsigned));
    if (data.IsBlockIndentSet())
        hash ^= data.GetBlockIndent();
    if (data.IsIndentSet())
        hash ^= ((UPInt)data.GetIndent()) << 8;
    if (data.IsLeadingSet())
        hash ^= ((UPInt)data.GetLeading()) << 12;
    if (data.IsLeftMarginSet())
        hash ^= ((UPInt)data.GetLeftMargin()) << 16;
    if (data.IsRightMarginSet())
        hash ^= ((UPInt)data.GetRightMargin()) << 18;
    hash ^= ((((UPInt)data.PresentMask) << 9) | (((UPInt)data.GetAlignment()) << 1) | (UPInt)data.IsBullet());
    hash ^= (((UPInt)data.GetDisplay()) << 10);
    return hash;
}

class TextAllocatorImpl : public RefCountBaseNTS<Allocator, 74>
{
public:
    typedef HashSetLH<ParagraphFormat*, ParagraphFormat::HashFunctor, ParagraphFormat::HashFunctor, 74,
        HashsetCachedEntry<ParagraphFormat*, ParagraphFormat::HashFunctor> > ParagraphFormatStorageType;

    enum { InitialFormatCacheCap = 100, FormatCacheCapacityDelta = 10 };

    ParagraphFormat* Scaleform_Render_Text_Allocator_AllocateParagraphFormat(const ParagraphFormat& srcfmt);

protected:
    bool FlushParagraphFormatCache(bool noAllocationsAllowed = false)
    {
        UPInt pfSize = ParagraphFormatStorage.GetSize();
        if (!noAllocationsAllowed)
            ParagraphFormatStorage.SetCapacity(ParagraphFormatStorage.GetSize());
        if (ParagraphFormatStorage.GetSize() >= ParagraphFormatStorageCap)
            ParagraphFormatStorageCap = unsigned(ParagraphFormatStorage.GetSize() + FormatCacheCapacityDelta);
        else if (ParagraphFormatStorage.GetSize() <= InitialFormatCacheCap)
            ParagraphFormatStorageCap = InitialFormatCacheCap;
        return (pfSize != ParagraphFormatStorage.GetSize());
    }

    void* TextFormatStorage;
    ParagraphFormatStorageType ParagraphFormatStorage;
    unsigned TextFormatStorageCap;
    unsigned ParagraphFormatStorageCap;
    unsigned long NewParagraphId;
    MemoryHeap* pHeap;
    unsigned char EntryTextFormat[0x50];
    unsigned char Flags;
};

ParagraphFormat* TextAllocatorImpl::Scaleform_Render_Text_Allocator_AllocateParagraphFormat(const ParagraphFormat& srcfmt)
{
    ParagraphFormat** ppfmt = ParagraphFormatStorage.Get(&srcfmt);
    if (ppfmt)
    {
        (*ppfmt)->AddRef();
        return (*ppfmt);
    }
    if (ParagraphFormatStorage.GetSize() >= ParagraphFormatStorageCap)
        FlushParagraphFormatCache();

    void* mem = pHeap->Alloc(sizeof(ParagraphFormat), 0);
    ParagraphFormat* const key = mem ? new(mem, 0) ParagraphFormat(srcfmt, reinterpret_cast<Allocator*>(this)) : 0;
    ParagraphFormat* pfmt = key;
    ParagraphFormatStorage.Set(key);
    return pfmt;
}

}}}
