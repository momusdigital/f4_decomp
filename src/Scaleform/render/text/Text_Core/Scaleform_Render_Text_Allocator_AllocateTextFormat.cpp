// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_Core.cpp, Allocator::AllocateTextFormat
// src: PC_PDB_2019 0x14226ef60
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

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void Scaleform_RefCountImpl_Release();
    void Release() { Scaleform_RefCountImpl_Release(); }
};

template<class C>
class Ptr {
public:
    C* pObject;
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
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
        return pTable == 0 ? 0 : (UPInt)pTable->EntryCount;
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

class FontHandle : public RefCountVImpl {
public:
    void AddRef();
};

class Allocator;

class TextFormat
{
    Allocator* pAllocator;
    unsigned RefCount;
    char pad0[0x38 - 0x0c];
    Ptr<FontHandle> pFontHandle;
    char pad1[0x4a - 0x40];
    unsigned short PresentMask;
public:
    struct HashFunctor
    {
        UPInt operator()(const TextFormat* pfmt) const { return CalcHash(*pfmt); }
        static UPInt Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash(const TextFormat& fmt);
        static UPInt CalcHash(const TextFormat& fmt) { return Scaleform_Render_Text_TextFormat_HashFunctor_CalcHash(fmt); }
    };
    TextFormat(const TextFormat& src, Allocator* allocator = 0);
    void AddRef() { ++RefCount; }

    enum
    {
        PresentMask_FontHandle = 0x800,
        PresentMask_ImageDesc  = 0x200
    };
    bool IsFontHandleSet() const { return (PresentMask & PresentMask_FontHandle) != 0; }
    bool IsImageDescSet() const  { return (PresentMask & PresentMask_ImageDesc) != 0; }
    void ClearFontHandle()
    {
        pFontHandle = 0;
        PresentMask &= ~PresentMask_FontHandle;
    }
};

class TextAllocatorImpl : public RefCountBaseNTS<Allocator, 74>
{
public:
    typedef HashSetLH<TextFormat*, TextFormat::HashFunctor, TextFormat::HashFunctor, 74,
        HashsetCachedEntry<TextFormat*, TextFormat::HashFunctor> > TextFormatStorageType;

    enum { Flags_Global = 1 };

    TextFormat* Scaleform_Render_Text_Allocator_AllocateTextFormat(const TextFormat& srcfmt);
    bool Scaleform_Render_Text_Allocator_FlushTextFormatCache(bool noAllocationsAllowed = false);

protected:
    bool FlushTextFormatCache(bool noAllocationsAllowed = false) { return Scaleform_Render_Text_Allocator_FlushTextFormatCache(noAllocationsAllowed); }

    TextFormatStorageType TextFormatStorage;
    void* ParagraphFormatStorage;
    unsigned TextFormatStorageCap;
    unsigned ParagraphFormatStorageCap;
    unsigned long NewParagraphId;
    MemoryHeap* pHeap;
    unsigned char EntryTextFormat[0x50];
    unsigned char Flags;
};


TextFormat* TextAllocatorImpl::Scaleform_Render_Text_Allocator_AllocateTextFormat(const TextFormat& srcfmt)
{
    if (!srcfmt.IsImageDescSet())
    {
        TextFormat** ppfmt = TextFormatStorage.Get(&srcfmt);
        if (ppfmt)
        {
            (*ppfmt)->AddRef();
            return (*ppfmt);
        }
        if (TextFormatStorage.GetSize() >= TextFormatStorageCap)
            FlushTextFormatCache();
    }
    void* mem = pHeap->Alloc(0x50, 0);
    TextFormat* pfmt;
    TextFormat* const key = mem ? (pfmt = new(mem, 0) TextFormat(srcfmt, reinterpret_cast<Allocator*>(this))) : (pfmt = 0);
    if (Flags & Flags_Global && pfmt->IsFontHandleSet())
    {
        pfmt->ClearFontHandle();
    }
    if (!srcfmt.IsImageDescSet())
        TextFormatStorage.Set(key);
    return pfmt;
}

}}}
