// Functions of bsmenu/BSScaleformImageLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdarg.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include <d3d11.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>
#include "shared/HashMap.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"

// @f4 0x1422e5860  bsmenu/BSScaleformImageLoader.cpp:65
namespace ns_BSScaleformImageLoader_ctor {
// src: PC_PDB_2019 0x1422e5860 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { namespace Render { class TextureManager; } }

extern char BSTScatterTableKernel_deadbeef_BSScaleformImageLoader[];

namespace Scaleform {
namespace GFx {
class ImageCreator
{
public:
    ImageCreator(Scaleform::Render::TextureManager*);
    virtual ~ImageCreator();
    uint8_t pad08[0x18];
};
}
}


struct BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852
{
    BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
public:
    BSScaleformImageLoader(Scaleform::Render::TextureManager*);

    BSTHashMap_unsigned_int_BSScaleformImageLoader_T_3852 TextureDataMap;   // 20 BSTHashMap<unsigned int,BSScaleformImageLoader::TextureEntry,BSTDefaultScatterTable>
};

BSScaleformImageLoader::BSScaleformImageLoader(Scaleform::Render::TextureManager* apTextureManager)
    : Scaleform::GFx::ImageCreator(apTextureManager), TextureDataMap(BSTScatterTableKernel_deadbeef_BSScaleformImageLoader)
{
}
}   // namespace ns_BSScaleformImageLoader_ctor

// @f4 0x1422e58a0  bsmenu/BSScaleformImageLoader.cpp:70
namespace ns_BSScaleformImageLoader_dtor {
extern void* BSScaleformImageLoader_vftable;
extern void* Scaleform_GFx_State_vftable;

void BSTScatterTableBase_dtor_BSScaleformImageLoader(void* subobject);
void* Scaleform_RefCountImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void* object);

struct SubObject {
    uint64_t unk00;
};

struct BSScaleformImageLoader {
    void* vftable;
    uint8_t unk08[0x10];
    void* pTextureManager;
    uint8_t unk20[0x08];
    SubObject unk28;
};

void BSScaleformImageLoader_dtor(BSScaleformImageLoader* object)
{
    object->vftable = &BSScaleformImageLoader_vftable;
    BSTScatterTableBase_dtor_BSScaleformImageLoader(&object->unk28);
    if (object->pTextureManager != 0)
        Scaleform_RefCountImpl_Release(object->pTextureManager);
    object->vftable = &Scaleform_GFx_State_vftable;
    return Scaleform_RefCountImplCore_dtor(object);
}
}   // namespace ns_BSScaleformImageLoader_dtor

// @f4 0x1422e5ab0  bsmenu/BSScaleformImageLoader.cpp:98
struct GlobalState {
    uint8_t unk000[0x1e0];
    uint32_t unk1e0;
};

extern GlobalState* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

uint32_t Scaleform_GFx_ImageCreator_CreateImage();

uint32_t BSScaleformImageLoader_CreateImage()
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk1e0 > 0)
        return Scaleform_GFx_ImageCreator_CreateImage();
    return 0;
}

// @f4 0x1422e5ad0  bsmenu/BSScaleformImageLoader.cpp:115
namespace ns_BSScaleformImageLoader_AddTexture {
class NiObjectNET : public NiObject
{
public:
    BSFixedString name; // src: modding community
    NiTimeController* controllers; // src: modding community
    NiExtraDataContainer* extraData; // src: modding community
    unsigned short extraDataCount; // src: modding community
    unsigned short extraDataCapacity; // src: modding community
};

namespace BSGraphics
{
class Texture;

class Renderer
{
public:
    ID3D11Texture2D* GetScaleformTextureType(Texture* texture);
    ID3D11Texture2D* GetScaleformTextureTypeFromRenderTarget(int target);
    void GetTextureDimensions(Texture* texture, unsigned int& width, unsigned int& height);
};

// src: reasoned names for the depth-stencil target description
struct DepthStencilTargetProperties
{
    unsigned int width;
    unsigned int height;
    unsigned int arraySize;
    unsigned int sampleCount;
    unsigned int format;
    unsigned int flags;
    void* resource;
};

class RenderTargetManager
{
public:
    int GetPlatformTargetFromRenderTarget(unsigned int target);

    DepthStencilTargetProperties depthStencilTargets[1];
};
}

extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class NiTexture : public NiObjectNET
{
public:
    BSFixedString fileName; // src: modding community
    BSGraphics::Texture* rendererTexture; // src: modding community
};


class BSScaleformExternalTexture
{
public:
    NiTexture* QGamebryoTexture() const;
    const char* GetTextureName() const;

    // src: PC_PDB_2019 0x1422e5ad0
    NiPointer<NiTexture> spGamebryoTexture;
    unsigned int uiRenderTarget;
    BSFixedString TexturePath;
};

namespace BSCRC32
{
// src: reasoned name for the case conversion mode used for texture paths
enum ForceCaseMode
{
    PreserveCase,
    ForceLowerCase
};

unsigned int GenerateCRC(unsigned int& crc, const char* __restrict data, ForceCaseMode forceCase, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace Scaleform
{
class RefCountVImpl
{
public:
    void AddRef();
    void Release();
};

namespace Render
{
class Texture : public RefCountVImpl
{
};

class Image;
class ImageBase;
class ImageSource;
class ImageUpdate;
class ImageSwizzler;
class MappedTextureBase;
class DepthStencilSurface;
class MemoryManager;
struct TextureFormat;
enum ImageFormat : int;

template <class T>
class Size
{
public:
    Size(T width, T height) : Width(width), Height(height) {}
    Size(const Size& other) : Width(other.Width), Height(other.Height) {}

    T Width;
    T Height;
};

// src: PC_PDB_2019 0x142143800
class TextureManager
{
public:
    virtual ~TextureManager();
    virtual void BeginFrame();
    virtual void EndFrame();
    virtual void BeginScene();
    virtual void EndScene();
    virtual void ProcessQueues();
    virtual bool CanCreateTextureCurrentThread() const;
    virtual ImageFormat GetDrawableImageFormat() const;
    virtual bool IsDrawableImageFormat(ImageFormat format) const;
    virtual ImageSwizzler& GetImageSwizzler() const;
    virtual void UpdateImage(Image* image);
    virtual void UpdateImage(ImageUpdate* update);
    virtual MappedTextureBase* mapTexture(Texture* texture);
    virtual MappedTextureBase* mapTexture(Texture* texture, unsigned int level, unsigned int count);
    virtual void unmapTexture(Texture* texture, bool applyUpdate);
    virtual MappedTextureBase* createMappedTexture();
    virtual MappedTextureBase& getDefaultMappedTexture();
    virtual bool isScanlineCompatible(const TextureFormat* format);
    virtual const TextureFormat* getTextureFormat(ImageFormat format) const;
    virtual void processInitTextures();
    virtual void processTextureKillList();
    virtual unsigned int GetTextureUseCaps(ImageFormat format);
    virtual DepthStencilSurface* CreateDepthStencilSurface(const Size<unsigned long>& size, MemoryManager* memory);
    virtual Texture* CreateTexture(ImageFormat format, unsigned int levels, const Size<unsigned long>& size,
                                   unsigned int use, ImageBase* image, MemoryManager* memory);
};

namespace D3D1x
{
class TextureManager : public Render::TextureManager
{
public:
    virtual DepthStencilSurface* CreateDepthStencilSurface(ID3D11Texture2D* surface);
    virtual Texture* CreateTexture(ID3D11Texture2D* surface, Size<unsigned long> size, ImageBase* image);
};
}
}

namespace GFx
{
// src: PC_PDB_2019 0x1422e5860
class ImageCreator
{
public:
    virtual ~ImageCreator();

protected:
    unsigned int refCount;
    void* heap;
    Render::TextureManager* pTextureManager;
};
}
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage = BSTScatterTableDefaultKVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned int MinimumCapacity>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

// src: PC_PDB_2019 0x1422e6240
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key, const Value& value,
               PreviousValueFunctor& previousValue);

protected:
    const Entry* FindEntry(const Entry* entries, unsigned int hash, Key key) const
    {
        const Entry* match = 0;
        if (entries)
        {
            const Entry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return match;
    }

    // src: reasoned names for the scatter table state
    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    Entry* endOfChain;
    const Entry* freeEntry;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::Entry Entry;

    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const Entry* entry = this->FindEntry(entries, hash, key);
        const bool found = entry != 0;
        if (found)
            value.AcquireFrom(entry->value);
        return found;
    }

    void SetAt(const Key& key, const Value& value)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const unsigned int keyHash = hash;
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(entries, keyHash, key, value, previousValue))
            Rehash();
    }

protected:
    Entry* entries;

private:
    void Rehash();
};

template <class Key, class Value>
class BSTDefaultScatterTable
    : public BSTScatterTableBase<
          BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
                                BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >, 8> >
{
};

template <class Key, class Value, template <class, class> class ScatterTable>
class BSTHashMap : public ScatterTable<Key, Value>
{
};

class BSScaleformImageLoader : public Scaleform::GFx::ImageCreator
{
public:
    bool AddTexture(BSScaleformExternalTexture& arTexture);

    // src: PC_PDB_2019 0x1422e5ad0
    class TextureEntry
    {
    public:
        TextureEntry() : pTexture(0), pGamebryoTexture(0), refCount(0) {}

        void AcquireFrom(const TextureEntry& other)
        {
            if (other.pTexture)
                other.pTexture->AddRef();
            NiTexture* gamebryoTexture = other.pGamebryoTexture;
            Scaleform::Render::Texture* scaleformTexture = other.pTexture;
            pGamebryoTexture = gamebryoTexture;
            const unsigned int registrationCount = other.refCount;
            pTexture = scaleformTexture;
            refCount = registrationCount;
        }

        // src: reasoned names for the stored textures and registration count
        Scaleform::Render::Texture* pTexture;
        NiTexture* pGamebryoTexture;
        unsigned int refCount;
    };

private:
    // src: reasoned name for the map's entry limit
    size_t textureDataLimit;
    BSTHashMap<unsigned int, TextureEntry, BSTDefaultScatterTable> TextureDataMap;
};

// src: PC_PDB_2019 0x1422e5ad0
bool BSScaleformImageLoader::AddTexture(BSScaleformExternalTexture& arTexture)
{
    bool added = false;
    const char* textureName = arTexture.GetTextureName();
    if (textureName && textureName[0])
    {
        unsigned int uicrc = 0;
        BSCRC32::GenerateCRC(uicrc, textureName, BSCRC32::ForceLowerCase, 0);

        TextureEntry textureData;
        Scaleform::Render::Texture* texture = 0;
        if (TextureDataMap.GetAt(uicrc, textureData))
        {
            added = true;
            ++textureData.refCount;
            texture = textureData.pTexture;
        }
        else
        {
            unsigned int uitexWidth = 2048;
            unsigned int uitexHeight = 2048;
            ID3D11Texture2D* surface = 0;
            if (arTexture.QGamebryoTexture())
            {
                BSGraphics::Texture* rendererTexture = arTexture.QGamebryoTexture()->rendererTexture;
                if (rendererTexture)
                    surface = BSGraphics_gRenderer.GetScaleformTextureType(rendererTexture);
            }
            else if (arTexture.uiRenderTarget)
            {
                surface = BSGraphics_gRenderer.GetScaleformTextureTypeFromRenderTarget(BSGraphics_gRenderTargetManager.GetPlatformTargetFromRenderTarget(arTexture.uiRenderTarget));
                const BSGraphics::DepthStencilTargetProperties& properties =
                    BSGraphics_gRenderTargetManager.depthStencilTargets[static_cast<int>(arTexture.uiRenderTarget)];
                uitexWidth = properties.width;
                uitexHeight = properties.height;
            }

            if (surface)
            {
                if (arTexture.QGamebryoTexture())
                    BSGraphics_gRenderer.GetTextureDimensions(arTexture.QGamebryoTexture()->rendererTexture, uitexWidth, uitexHeight);

                Scaleform::Render::Size<unsigned long> size(uitexWidth, uitexHeight);
                Scaleform::Render::Texture* createdTexture = static_cast<Scaleform::Render::D3D1x::TextureManager*>(pTextureManager)->CreateTexture(surface, size, 0);
                if (createdTexture)
                    createdTexture->AddRef();
                texture = createdTexture;
                if (createdTexture)
                    createdTexture->Release();
                if (arTexture.QGamebryoTexture())
                    surface->Release();
                if (texture)
                    texture->AddRef();
            }
            textureData.pTexture = texture;
            textureData.pGamebryoTexture = arTexture.QGamebryoTexture();
            textureData.refCount = 1;
            if (texture)
                texture->Release();
        }

        if (texture)
        {
            TextureDataMap.SetAt(uicrc, textureData);
            if (textureData.pTexture)
                textureData.pTexture->Release();
            added = true;
        }
    }
    return added;
}
}   // namespace ns_BSScaleformImageLoader_AddTexture

// @f4 0x1422e5fb0  bscore/BSTScatterTable.h:606
extern "C" {
void __fastcall Scaleform_RefCountImpl_Release(void*);
}

struct RmVal {
    void* valPtr;
    uint8_t valTail[16];
    ~RmVal() {
        if (valPtr) {
            Scaleform_RefCountImpl_Release(valPtr);
        }
    }
};
struct RmEntry {
    uint32_t key;
    uint32_t pad04;
    RmVal val;
    RmEntry* next;
    __forceinline void DestroyEntry() {
        next = 0;
        val.~RmVal();
    }
};

struct RmScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    RmEntry* sentinel;

    // src: PC_PDB_2019 0x1422e5fb0
    bool ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, void* matchFn);
};

bool RmScatterTable::ConditionalRemoveAt(RmEntry* entries, uint32_t hash, const uint32_t& key, void* matchFn) {
    (void)matchFn;
    bool removed = false;
    if (entries) {
        RmEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            RmEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    RmEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->DestroyEntry();
                    } else {
                        cur->DestroyEntry();
                        memcpy_s(cur, sizeof(RmEntry), next, sizeof(RmEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}

// @f4 0x1422e60b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader {
namespace Scaleform { namespace Render { class Texture; } }
class NiTexture;

void Scaleform_RefCountImpl_AddRef(Scaleform::Render::Texture* p);
void Scaleform_RefCountImpl_Release(Scaleform::Render::Texture* p);

namespace Scaleform
{
    template <class T>
    class Ptr
    {
    public:
        Ptr& operator=(const Ptr& other)
        {
            if (other.pObject)
                Scaleform_RefCountImpl_AddRef(other.pObject);
            if (pObject)
                Scaleform_RefCountImpl_Release(pObject);
            pObject = other.pObject;
            return *this;
        }

        T* pObject;
    };
}

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        Scaleform::Ptr<Scaleform::Render::Texture> spScaleformTexture;  // 0x00
        NiTexture* pGamebryoTexture;                                    // 0x08
        unsigned int uiUseCount;                                        // 0x10
    };
}


template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};


template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableKernel;

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, Storage, Hash, Alloc, N> >
{
public:
    template <class Value>
    bool GetAt(const BSTScatterTableEntry<K, V, Storage>* apTable, unsigned int auiHashValue, const K& aKey, Value& aValue) const;

    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry<K, V, Storage>* pTerminator;
};

typedef BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> TextureEntrySlot;
typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<TextureEntrySlot>, 8> TextureTraits;

// src: PC_PDB_2019 0x1422e60b0
template <>
template <>
bool BSTScatterTableKernel<TextureTraits>::GetAt<BSScaleformImageLoader::TextureEntry>(const TextureEntrySlot* apTable, unsigned int auiHashValue, const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const TextureEntrySlot* found = 0;
    if (apTable)
    {
        const TextureEntrySlot* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader

// @f4 0x1422e6160  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSScaleformImageLoader {
struct Entry {
    unsigned int key;       // +0
    void* value;            // +8
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    void* link;             // +0x20
};

struct Table {
    unsigned int reserved0; // +0
    unsigned int count;     // +4
    unsigned int field8;    // +8
    unsigned int fieldC;    // +0xc
    uint64_t reserved10;    // +0x10
    uint64_t reserved18;    // +0x18
    Entry* table;           // +0x20
};

extern char MemoryManager_Instance_cbuffer;
extern char MemoryManager_Instance_uiinitFence;

extern "C" void Scaleform_RefCountImpl_Release(void* obj);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, bool c);

// src: PC_PDB_2019 0x1422e6160
void BSTScatterTableBase_KillTable_BSScaleformImageLoader(Table* self, void (*aFunctor)(unsigned int&, void*&), unsigned char abFreeMemory)
{
    Entry* p = self->table;
    unsigned int zero = 0;
    unsigned char doFree = abFreeMemory;
    if (p) {
        unsigned int n = self->count;
        if (n) {
            do {
                --n;
                if (p->link) {
                    aFunctor(p->key, p->value);
                    void** pl = &p->link;
                    void** pv = &p->value;
                    *pl = 0;
                    if (*pv)
                        Scaleform_RefCountImpl_Release(*pv);
                }
                p = (Entry*)((char*)p + 0x28);
            } while (n);
        }
        if (doFree) {
            Entry* table = self->table;
            if (*(unsigned int*)&MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, table, false);
            self->count = zero;
            self->table = 0;
        }
    } else {
        self->count = zero;
    }
    unsigned int v = self->count;
    self->field8 = v;
    self->fieldC = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScaleformImageLoader

// @f4 0x1422e6240  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_NoOpPreviousValueFunctor {
extern "C" {
void Scaleform_RefCountImpl_AddRef(void* obj);
void Scaleform_RefCountImpl_Release(void* obj);
}
struct TextureEntry {
    void* obj;
    uint64_t b;
    uint32_t c;
    __forceinline void InitFrom(const TextureEntry& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
    __forceinline void Assign(const TextureEntry& o) {
        if (o.obj) { Scaleform_RefCountImpl_AddRef(o.obj); }
        if (obj) { Scaleform_RefCountImpl_Release(obj); }
        obj = o.obj;
        b = o.b;
        c = o.c;
    }
};
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const TextureEntry* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    TextureEntry value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const TextureEntry& newValue) {
        key = newKey; value.InitFrom(newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const TextureEntry* value);
};

// src: PC_PDB_2019 0x1422e6240
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const TextureEntry* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_NoOpPreviousValueFunctor

// @f4 0x1422e63e0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSScaleformImageLoader_TextureEntry_BSTScatterTableKernel {
struct Context {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct Request {
    uint32_t unk00;
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t value, uint32_t flags);
bool BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_NoOpPreviousValueFunctor(Context* context, void* table, uint32_t hash, Request* request, void* extra1, void* extra2);
void BSTScatterTableBase_Rehash_BSScaleformImageLoader(Context* context);

void BSTScatterTableBase_SetAtImpl_uint_BSScaleformImageLoader_TextureEntry_BSTScatterTableKernel(Context* context, Request* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_2(&scratch, aKey->unk00, 0);
    uint32_t hash = scratch;

    while (!BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_NoOpPreviousValueFunctor(context, context->unk20, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSScaleformImageLoader(context);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BSScaleformImageLoader_TextureEntry_BSTScatterTableKernel

// @f4 0x1422e6510  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScaleformImageLoader {
struct Object;
struct Object2;
struct TextureEntry;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
};

struct TextureEntry
{
    void* spScaleformTexture; // +0x0
    void* pGamebryoTexture; // +0x8
    int uiUseCount; // +0x10
};

void Scaleform_RefCountImpl_AddRef(void*, Object*, TextureEntry*);

void* BSTScatterTableDefaultKVStorage_ctor_BSScaleformImageLoader(Object2* apArg1, Object* aKey, TextureEntry* aValue)
{
    apArg1->m0 = aKey->m0;
    if (aValue->spScaleformTexture != 0)
    {
        Scaleform_RefCountImpl_AddRef(aValue->spScaleformTexture, aKey, aValue);
    }
    apArg1->m8 = aValue->spScaleformTexture;
    apArg1->m10 = aValue->pGamebryoTexture;
    apArg1->m18 = aValue->uiUseCount;
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScaleformImageLoader

// @f4 0x1422e6560  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSScaleformImageLoader {
// src: PC_PDB_2019 0x1422e6560
// BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments. TextureEntry's own copy constructor is bound to its own
// address in the shared symbols, so the stand-in that gets inlined here carries a local name and
// is written inline.

namespace Scaleform
{
	namespace Render
	{
		class Texture;
	}
}

// The shared symbols do not bind Scaleform::RefCountVImpl::AddRef, so it is called through its
// placeholder, as the shared header convention allows.
extern "C" void Scaleform_RefCountImpl_AddRef(void* pTexture);

class TextureEntry
{
public:
	TextureEntry(const TextureEntry& aCopy)
	{
		if (aCopy.spScaleformTexture) {
			Scaleform_RefCountImpl_AddRef(aCopy.spScaleformTexture);
		}
		spScaleformTexture = aCopy.spScaleformTexture;
		pGamebryoTexture = aCopy.pGamebryoTexture;
		uiUseCount = aCopy.uiUseCount;
	}

	Scaleform::Render::Texture* spScaleformTexture;
	void*                       pGamebryoTexture;
	unsigned int                uiUseCount;
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<unsigned int, TextureEntry, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, TextureEntry, BSTScatterTableDefaultKVStorage>*,
	                     const unsigned int&, const TextureEntry&);
}   // namespace ns_BSTScatterTableEntry_ctor_BSScaleformImageLoader

// @f4 0x1422e65f0  Scaleform/src/kernel/SF_RefCount.h:402
namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_ctor {
extern void Scaleform_RefCountImpl_AddRef(void* obj);

namespace Scaleform {
namespace Render {

class Texture {
};

}  // namespace Render

template <typename T>
class Ptr {
public:
    T* pObject;

    Ptr(const Ptr<T>& src);
};

// src: PC_PDB_2019 0x1422e65f0
template <typename T>
Ptr<T>::Ptr(const Ptr<T>& src) {
    if (src.pObject) {
        Scaleform_RefCountImpl_AddRef(src.pObject);
    }
    pObject = src.pObject;
}

template Ptr<Render::Texture>::Ptr(const Ptr<Render::Texture>& src);

}  // namespace Scaleform
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_ctor

// @f4 0x1422e6640
namespace ns_BSScaleformImageLoader_TextureEntry_ctor {
struct TextureEntry;
struct Object2;

struct TextureEntry
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void Scaleform_RefCountImpl_AddRef(void*, TextureEntry*);

void* BSScaleformImageLoader_TextureEntry_ctor(Object2* apArg1, TextureEntry* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_BSScaleformImageLoader_TextureEntry_ctor

// @f4 0x1422e66c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSScaleformImageLoader {
extern char MemoryManager_Instance_cbuffer[];      // cbuffer
extern uint32_t MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager {
public:
    void Deallocate(void*, bool) throw();
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

void Scaleform_RefCountImpl_Release(void* p) throw();

namespace BSScaleformImageLoader
{
    class TextureEntry
    {
    public:
        ~TextureEntry() throw()
        {
            if (pImage)
                Scaleform_RefCountImpl_Release(pImage);
        }
        void* pImage;
        char pad08[0x10];
    };
}

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    static void NoOpFunctor(const key_type&, const mapped_type&);
    uint32_t pad00;
    uint32_t uiCapacity;     // 0x04
    uint32_t uiFreeCount;    // 0x08
    uint32_t uiLastFree;     // 0x0c
    entry_type* pSentinel;   // 0x10
    char pad18[8];
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef typename Traits::entry_type entry_type;
    entry_type* pTable;      // 0x20
protected:
    ~BSTScatterTableBase();
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TextureEntryTraits;

// src: PC_PDB_2019 0x1422e66c0
template <>
BSTScatterTableBase<TextureEntryTraits>::~BSTScatterTableBase()
{
    entry_type* e = pTable;
    if (e)
    {
        uint32_t n = this->uiCapacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                BSTScatterTableKernel<TextureEntryTraits>::NoOpFunctor(e->key, e->value);
                e->next = 0;
                e->value.~TextureEntry();
            }
            ++e;
        }
        entry_type* table = pTable;
        MemoryManager::GetSingleton().Deallocate(table, false);
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        pTable = 0;
        this->uiLastFree = 0;
    }
    else
    {
        this->uiCapacity = 0;
        this->uiFreeCount = 0;
        this->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScaleformImageLoader

// @f4 0x1422e67f0  Scaleform/src/kernel/SF_RefCount.h:447
namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_BSScaleformImageLoader {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_BSScaleformImageLoader(Object2* apArg1, Object* src)
{
    if (src->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(src->m0, src);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = src->m0;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_BSScaleformImageLoader

// @f4 0x1422e6830  Scaleform/src/kernel/SF_RefCount.h:455
namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_BSScaleformImageLoader_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void Scaleform_RefCountImpl_AddRef(void*, void*);
void Scaleform_RefCountImpl_Release(void*);

void* Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_BSScaleformImageLoader_2(Object* apArg1, void* psrc)
{
    if (psrc != 0)
    {
        Scaleform_RefCountImpl_AddRef(psrc, psrc);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = psrc;
    return apArg1;
}
}   // namespace ns_Scaleform_Ptr_Scaleform_Render_Texture_operator_assign_BSScaleformImageLoader_2

// @f4 0x1422e6880
namespace ns_BSScaleformImageLoader_TextureEntry_operator_assign {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void Scaleform_RefCountImpl_AddRef(void*, Object*);
void Scaleform_RefCountImpl_Release(void*);

void* BSScaleformImageLoader_TextureEntry_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m0 != 0)
    {
        Scaleform_RefCountImpl_AddRef(apArg2->m0, apArg2);
    }
    if (apArg1->m0 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m0);
    }
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    return apArg1;
}
}   // namespace ns_BSScaleformImageLoader_TextureEntry_operator_assign

// @f4 0x1422e68e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformImageLoader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    void* m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void Scaleform_RefCountImpl_Release(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformImageLoader(Object* apArg1, int apArg2)
{
    apArg1->m20 = 0;
    if (apArg1->m8 != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->m8, apArg2);
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScaleformImageLoader

// @f4 0x1422e6950
namespace ns_BSScaleformImageLoader_scalar_deleting_dtor {
struct BSScaleformImageLoader;
struct MemoryHeap;

struct BSScaleformImageLoader
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* pTextureManager; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct MemoryHeap
{
    virtual void vf0();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void vf9();
    virtual void vf10();
    virtual void Realloc();
    virtual void Free(void*);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
extern unsigned char BSScaleformImageLoader_vftable[];
void Scaleform_RefCountImplCore_dtor(void*);
void Scaleform_RefCountImpl_Release(void*);
void BSTScatterTableBase_dtor_BSScaleformImageLoader(void*, int);

void* BSScaleformImageLoader_scalar_deleting_dtor(BSScaleformImageLoader* apArg1, int apArg2)
{
    apArg1->m0 = BSScaleformImageLoader_vftable;
    BSTScatterTableBase_dtor_BSScaleformImageLoader(&apArg1->m28, apArg2);
    if (apArg1->pTextureManager != 0)
    {
        Scaleform_RefCountImpl_Release(apArg1->pTextureManager);
    }
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->Free(apArg1);
    }
    return apArg1;
}
}   // namespace ns_BSScaleformImageLoader_scalar_deleting_dtor

// @f4 0x1422e69c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScaleformImageLoader {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_BSScaleformImageLoader(uint64_t self,uint32_t auiCount)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)auiCount * 0x28), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScaleformImageLoader

// @f4 0x1422e6a10  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader {
struct RefCounted;

struct TextureEntry
{
    RefCounted* pTexture;
    void* pData;
    volatile uint32_t uiFlags;
};

struct Entry
{
    uint32_t Key;
    TextureEntry Value;
    Entry* volatile pNext;
};

void Scaleform_RefCountImpl_AddRef(RefCounted*);

void BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader(Entry* apEntry, Entry* apNext, const uint32_t& aKey, const TextureEntry& aValue)
{
    if (apEntry == 0)
        return;
    apEntry->Key = aKey;
    if (aValue.pTexture != 0)
        Scaleform_RefCountImpl_AddRef(aValue.pTexture);
    apEntry->Value.pTexture = aValue.pTexture;
    apEntry->Value.pData = aValue.pData;
    apEntry->Value.uiFlags = aValue.uiFlags;
    apEntry->pNext = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScaleformImageLoader

// @f4 0x1422e6a70  bscore/BSTScatterTable.h:1666
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_BSScaleformImageLoader(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}

// @f4 0x1422e6ad0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSScaleformImageLoader {
// bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTDefaultScatterTable<...> > >::GetAt(
//     unsigned int const& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
// src: PC_PDB_2019 0x1422e6ad0
namespace BSCRC32 { void GenerateCRC(unsigned int& result, unsigned int data, unsigned int seed); }

namespace BSScaleformImageLoader { struct TextureEntry; }

// BSTScatterTableKernel<...>
struct Kernel
{
    char pad[0x20];
    void* pTable;
    bool BSTScatterTableKernel_GetAt_BSScaleformImageLoader(void* table, unsigned int hash, const unsigned int& key, BSScaleformImageLoader::TextureEntry& value) const; // GetAt<TextureEntry>
};

struct HashMap
{
    void* vtable;
    Kernel kernel;
    bool BSTHashMapBase_GetAt_BSScaleformImageLoader(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const;
};

bool HashMap::BSTHashMapBase_GetAt_BSScaleformImageLoader(const unsigned int& aKey, BSScaleformImageLoader::TextureEntry& aValue) const
{
    const Kernel& k = kernel;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, aKey, 0);
    return k.BSTScatterTableKernel_GetAt_BSScaleformImageLoader(k.pTable, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScaleformImageLoader

// @f4 0x1422e6b30  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader_2 {
class BSScaleformImageLoader
{
public:
	struct TextureEntry { uint8_t raw[0x18]; };
};


template <class K, class V, class S>
struct BSTScatterTableEntry
{
	K key;
	V value;
	BSTScatterTableEntry* next;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S, class H, class A, int N>
struct BSTScatterTableTraits
{
	typedef K KeyType;
	typedef BSTScatterTableEntry<K, V, S> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
	typedef typename Traits::KeyType K;
	typedef typename Traits::EntryType Entry;

	const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const K& aKey) const;

	uint32_t pad00;
	uint32_t uiCapacity;    // 04
	uint32_t uiFree;        // 08
	uint32_t uiLastFree;    // 0C
	Entry* pSentinel;       // 10
};

typedef BSTScatterTableTraits<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSScaleformImageLoader::TextureEntry, BSTScatterTableDefaultKVStorage> >, 8> TexTraits;

// src: PC_PDB_2019 0x1422e6b30
template <>
const BSTScatterTableKernel<TexTraits>::Entry* BSTScatterTableKernel<TexTraits>::GetAt(const Entry* apTable, unsigned int aHashValue, const unsigned int& aKey) const
{
	const Entry* pResult = 0;
	if (apTable) {
		const Entry* pEntry = apTable + ((uiCapacity - 1) & aHashValue);
		if (pEntry && pEntry->next) {
			do {
				if (pEntry->key == aKey) {
					pResult = pEntry;
					break;
				}
				pEntry = pEntry->next;
			} while (pEntry && pEntry != pSentinel);
		}
	}
	return pResult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScaleformImageLoader_2

// @f4 0x1422e6b90  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSScaleformImageLoader {
extern void BSCRC32_GenerateCRC_2(uint64_t, uint64_t, uint64_t);
extern void BSTScatterTableKernel_GetAt_BSScaleformImageLoader(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_BSScaleformImageLoader(int64_t self,uint32_t *aKey,uint64_t aValue)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC_2((uint64_t)(buffer8), (uint64_t)(*aKey), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_BSScaleformImageLoader((uint64_t)(self), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(aKey), (uint64_t)(aValue));
  return;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScaleformImageLoader

// @f4 0x1422e6be0  Scaleform/src/gfx/GFx_ImageCreator.h:161
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_GFx_ImageCreator_GetBindKey();
};

int BGSActionData::Scaleform_GFx_ImageCreator_GetBindKey() {
    return 0;
}

// @f4 0x1422e6bf0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(Entry* apTable)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &apTable[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader

// @f4 0x1422e6cd0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScaleformImageLoader()
{
}

// @f4 0x1422e6ce0  bscore/BSTScatterTable.h:1615
// Returns its argument unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSScaleformImageLoader(void* object)
{
    return object;
}

// @f4 0x1422e6cf0  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSScaleformImageLoader(void* object)
{
    return object;
}

// @f4 0x1422e6d00  bsmenu/BSScaleformExternalTexture.h:47
struct BSScaleformExternalTexture
{
    uint8_t unk00[0x8];
    uint32_t uiRenderTarget; // 0x08
    uint32_t QRenderTarget() const;
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSScaleformExternalTexture::QRenderTarget() const
{
    return uiRenderTarget;
}

// @f4 0x1422e6d10  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader {
extern char BSTScatterTableKernel_deadbeef_BSScaleformImageLoader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader() const
{
    return &BSTScatterTableKernel_deadbeef_BSScaleformImageLoader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScaleformImageLoader

// @f4 0x1422e6d20  bscore/BSTScatterTable.h:1616
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableDefaultKVStorage_QValue_BSScaleformImageLoader(void* self)
{
    return (char*)self + 8;
}

// @f4 0x1422e6d30  bscore/BSTScatterTable.h:78
// lea rax, [rcx + 8]. // src: reasoned name

void* BSTScatterTableEntry_QValue_BSScaleformImageLoader(void* self)
{
    return (char*)self + 8;
}

// @f4 0x1422e6d40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSScaleformImageLoader {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader
{
    unsigned int key;
    unsigned int pad04;
    void* value[3];
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* next;
};

struct Table_BSTScatterTableBase_Rehash_BSScaleformImageLoader
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* entries;
};

void BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSScaleformImageLoader* table, Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* source);

void BSTScatterTableBase_Rehash_BSScaleformImageLoader(Table_BSTScatterTableBase_Rehash_BSScaleformImageLoader* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* entries = (Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSScaleformImageLoader* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScaleformImageLoader

// @f4 0x1422e6e50  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSScaleformImageLoader {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSScaleformImageLoader(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSScaleformImageLoader

// @f4 0x1422e6ea0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSScaleformImageLoader {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSScaleformImageLoader(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSScaleformImageLoader

// @f4 0x1422e6ec0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader {
struct TableEntry;
struct KeyTable {
    unsigned char state[0x20];
    TableEntry* entries;

    bool BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader(const uint32_t& key);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(KeyTable* table, TableEntry* entries, uint32_t hash,
                   const uint32_t& key, bool* removed);

bool KeyTable::BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader(const uint32_t& aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScaleformImageLoader(this, entries, hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSScaleformImageLoader

// @f4 0x1422e6f20  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_BSTScatterTableHeapAllocator {
struct ScatterEntry {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_BSScaleformImageLoader(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), apEntry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_BSTScatterTableHeapAllocator

// @f4 0x1422e7070  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSScaleformImageLoader(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BSScaleformImageLoader_TextureEntry_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSScaleformImageLoader_TextureEntry_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSScaleformImageLoader(map);
    }
}

// @f4 0x1422e7110  bscore/BSTScatterTable.h:1617
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSScaleformImageLoader {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint32_t val18;
};

struct TextureEntry {
    void* spScaleformTexture;
    void* pGamebryoTexture;
    uint32_t uiUseCount;
};

extern "C" void BSTScatterTableDefaultKVStorage_SetValue_BSScaleformImageLoader(Cls* self, TextureEntry* aValue)
{
    void* p = aValue->spScaleformTexture;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = aValue->spScaleformTexture;
    self->ptr10 = aValue->pGamebryoTexture;
    self->val18 = aValue->uiUseCount;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_BSScaleformImageLoader

// @f4 0x1422e7160  bscore/BSTScatterTable.h:79
namespace ns_BSTScatterTableEntry_SetValue_BSScaleformImageLoader {
extern "C" void Scaleform_RefCountImpl_AddRef(void* p);
extern "C" void Scaleform_RefCountImpl_Release(void* p);

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
    uint32_t val18;
};

struct TextureEntry {
    void* spScaleformTexture;
    void* pGamebryoTexture;
    uint32_t uiUseCount;
};

extern "C" void BSTScatterTableEntry_SetValue_BSScaleformImageLoader(Cls* self, TextureEntry* aValue)
{
    void* p = aValue->spScaleformTexture;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
    }
    void* q = self->ptr08;
    if (q != nullptr) {
        Scaleform_RefCountImpl_Release(q);
    }
    self->ptr08 = aValue->spScaleformTexture;
    self->ptr10 = aValue->pGamebryoTexture;
    self->val18 = aValue->uiUseCount;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_BSScaleformImageLoader
