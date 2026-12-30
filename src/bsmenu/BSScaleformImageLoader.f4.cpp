// Functions of bsmenu/BSScaleformImageLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <new>
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "NiPointer.h"
#include "BSScaleformExternalTexture.h"

// @f4 0x1422e58f0  bsmenu/BSScaleformImageLoader.cpp:75
namespace ns_BSScaleformImageLoader_LoadProtocolImage {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
enum ForceCaseMode {
    kNoForce,
    kForceLower,
};

void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict str, ForceCaseMode mode, unsigned int seed);
}


template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace Scaleform {

class MemoryHeap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(size_t size, const void* info);
    virtual void Unk0B();
    virtual void Free(void* memory);
};

}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

class RefCountVImpl {
public:
    void AddRef();
    void Release();

    virtual ~RefCountVImpl();
    volatile int RefCount;
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

class String {
public:
    struct DataDesc {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        size_t Size;
        volatile long RefCount;
        char Data[1];
    };

    String(const String& src);
    ~String() { GetData()->Release(); }

    String& StripProtocol();
    DataDesc* GetData() const { return reinterpret_cast<DataDesc*>(HeapTypeBits & ~static_cast<size_t>(3)); }
    const char* ToCStr() const { return GetData()->Data; }

    union {
        DataDesc* pData;
        size_t HeapTypeBits;
    };
};

namespace Render {

enum ImageFormat {
    Image_None,
};

template <class T>
class Size {
public:
    Size(T w, T h) : Width(w), Height(h) {}
    Size(const Size& sz) : Width(sz.Width), Height(sz.Height) {}

    T Width;
    T Height;
};

typedef Size<unsigned long> ImageSize;

class ImageUpdateSync {
public:
    virtual ~ImageUpdateSync();
};

class TextureManagerBase {
public:
    virtual ~TextureManagerBase();

    uint64_t unk08;
};

class TextureManager : public TextureManagerBase, public ImageUpdateSync {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool CanCreateTextureCurrentThread();
};

class Texture : public RefCountVImpl {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual ImageFormat GetFormat() const;

    ImageSize GetSize() const { return ImgSize; }

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ImageSize ImgSize;
};

class Image : public RefCountVImpl {
};

class TextureImage : public Image {
public:
    TextureImage(ImageFormat format, const ImageSize& size, unsigned int use, Texture* ptexture, ImageUpdateSync* pupdateSync);

    static void* operator new(size_t size) { return Scaleform_Memory_pGlobalHeap->Alloc(size, 0); }
    static void operator delete(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

}

namespace GFx {

class ImageCreateInfo {
public:
    uint64_t unk00;
    uint64_t unk08;
    unsigned int Use;
};

class ImageCreator {
public:
    virtual ~ImageCreator();

    volatile int RefCount;
    uint64_t unk10;
    Render::TextureManager* pTextureManager;
};

}

}

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator {
public:
    class TextureEntry {
    public:
        TextureEntry() : unk08(0), uiRefCount(0) {}

        Scaleform::Ptr<Scaleform::Render::Texture> spTexture;
        uint64_t unk08;
        unsigned int uiRefCount;
    };

    virtual Scaleform::Render::Image* LoadProtocolImage(const Scaleform::GFx::ImageCreateInfo& info, const Scaleform::String& url);

    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
    uint64_t unk48;
};

// src: PC_PDB_2019 0x1422e58f0
Scaleform::Render::Image* BSScaleformImageLoader::LoadProtocolImage(const Scaleform::GFx::ImageCreateInfo& info, const Scaleform::String& url)
{
    Scaleform::Render::Image* pimage = 0;
    if (pTextureManager && pTextureManager->CanCreateTextureCurrentThread()) {
        Scaleform::String texURL(url);
        unsigned int uicrc = 0;
        texURL.StripProtocol();
        BSCRC32::GenerateCRC(uicrc, texURL.ToCStr(), BSCRC32::kForceLower, 0);
        TextureEntry textureData;
        if (TextureDataMap.GetAt(uicrc, textureData)) {
            Scaleform::Render::Texture* ptexture = textureData.spTexture.pObject;
            pimage = new Scaleform::Render::TextureImage(ptexture->GetFormat(), ptexture->GetSize(), info.Use | 0x100, ptexture, pTextureManager);
        }
    }
    return pimage;
}
}   // namespace ns_BSScaleformImageLoader_LoadProtocolImage

// @f4 0x1422e5de0  bsmenu/BSScaleformImageLoader.cpp:216
namespace ns_BSScaleformImageLoader_RemoveTexture {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
enum ForceCaseMode {
    kNoForce,
    kForceLower,
};

void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
unsigned int GenerateCRC(unsigned int& crc, const char* __restrict str, ForceCaseMode mode, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1422e6240
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    bool RemoveAt(const K& key) { return table.RemoveAt(key); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace Scaleform {

class RefCountVImpl {
public:
    void AddRef();
    void Release();
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr& operator=(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }

    C* pObject;
};

namespace Render {
class Image : public RefCountVImpl {
};
}

namespace GFx {
class ImageCreator {
public:
    virtual ~ImageCreator();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};
}

}

class NiTexture;



class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator {
public:
    class TextureEntry {
    public:
        TextureEntry() : unk08(0), uiRefCount(0) {}
        Scaleform::Ptr<Scaleform::Render::Image> spImage;
        uint64_t unk08;
        unsigned int uiRefCount;
    };

    void RemoveTexture(BSScaleformExternalTexture& arTexture);

    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
    uint64_t unk48;
};

// src: PC_PDB_2019 0x1422e5de0
void BSScaleformImageLoader::RemoveTexture(BSScaleformExternalTexture& arTexture)
{
    const char* pname = arTexture.GetTextureName();
    if (pname) {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, pname, BSCRC32::kForceLower, 0);
        TextureEntry textureData;
        if (TextureDataMap.GetAt(uicrc, textureData)) {
            if (--textureData.uiRefCount == 0)
                TextureDataMap.RemoveAt(uicrc);
            else
                TextureDataMap.SetAt(uicrc, textureData);
        }
    }
}
}   // namespace ns_BSScaleformImageLoader_RemoveTexture
