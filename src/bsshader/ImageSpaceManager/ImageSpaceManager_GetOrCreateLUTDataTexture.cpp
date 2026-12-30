#include "BSFixedString.h"
#include "NiPointer_NiTexture.h"
#include "NiRefObject.h"
namespace BSGraphics {
class Texture;
}
class NiTexture : public NiRefObject {
  public:
    static NiTexture *CreateEmpty(const BSFixedString &, bool, bool);
    char textureState[0x28];
    BSGraphics::Texture *pRendererTexture;
};
typedef NiPointer<NiTexture> TexturePtr;
static inline void Assign(TexturePtr &dest, NiTexture *texture) {
    NiTexture *old = dest.m_pObject;
    if (old != texture) {
        if (texture)
            texture->IncRefCount();
        dest.m_pObject = texture;
        if (old)
            old->DecRefCount();
    }
}

static inline void Assign(TexturePtr &dest, const TexturePtr &src) {
    NiTexture *old = dest.m_pObject;
    if (old != src.m_pObject) {
        if (src.m_pObject)
            src.m_pObject->IncRefCount();
        dest.m_pObject = src.m_pObject;
        if (old)
            old->DecRefCount();
    }
}

struct OwnedTexture : TexturePtr {
    OwnedTexture() { m_pObject = 0; }
    OwnedTexture(const TexturePtr &src) {
        NiTexture *texture = src.m_pObject;
        if (texture)
            texture->IncRefCount();
        m_pObject = texture;
    }
    ~OwnedTexture() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
namespace BSResource {
enum ErrorCode {};
}

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
namespace BSTextureDB {
struct NameContext {
    char buffer[264];
    const char *name;
    NameContext(const char *);
    ~NameContext();
};
} // namespace BSTextureDB
namespace BSResource {
struct ID {
    unsigned directory, file, extension;
    ID(const char *);
};
} // namespace BSResource
struct TextureEntry {
    BSResource::ID id;
    volatile unsigned state;
    char entryState[16];
    TexturePtr texture;
    __forceinline bool loading() const {
        unsigned s = state & 0x70000000;
        return s == 0x10000000 || s == 0x20000000;
    }
    __forceinline bool ready() const {
        unsigned s = state & 0x70000000;
        return s == 0x30000000 || s == 0x40000000;
    }
};
// The cache and its queues pass their entry directly to these routines.
extern void BSResource_REntryCache_NoOpFunctor_NiTexture(const TextureEntry &);
extern TextureEntry *BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(void *, const BSResource::ID &, void (&)(const TextureEntry &));
extern BSResource::ErrorCode BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(TextureEntry *);
// The demand decision is compared as a 32-bit action code.
extern int BSResource_EntryDBBaseUtil_DemandUserCreateAction(TextureEntry *);
extern void BSResource_EntryDBBaseUtil_PostDemandEntryAction(TextureEntry *);
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(TextureEntry *);
extern void BSResource_EntryQueue_Push_NiTexture(void *, TextureEntry *);
struct CreateTexture {
    BSResource::ErrorCode &ec;
    const BSFixedString &filename;
    const BSResource::ID &id;
};
namespace BSResource {
class Stream {
  public:
    virtual ~Stream();
    unsigned fileSize;
    long flags;
};
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    typedef BSResource::Stream Stream;
    Stream *ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        if (ptr) {
            Stream *stream = ptr;
            long previous, next, flags = stream->flags;
            do {
                previous = flags;
                next = flags - 0x1000;
                flags = _InterlockedCompareExchange(&stream->flags, next, previous);
            } while (flags != previous);
            if (!(next & 0xfffff000))
                delete stream;
        }
    }
};
namespace BSResource {
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamHandle;
}
extern BSResource::ErrorCode BSResource_GetOrCreateStream(const char *, BSResource::StreamHandle &, bool, void *);
class BSResourceNiBinaryStream {
  public:
    BSResourceNiBinaryStream(const BSResource::StreamHandle &, bool, bool);
    virtual ~BSResourceNiBinaryStream();
    char streamState[0x28];
};
namespace BSGraphics {
class Renderer {
  public:
    Texture *Create3DTextureFrom2D(BSResourceNiBinaryStream &);
    void IncRef(Texture *);
};
extern Renderer gRenderer;
}
extern BSGraphics::Texture *BSGraphics_gState_pDefaultImagespaceLUT;
// The closure passes the three captured references through its first argument.
// @f4-second-body 0x1427e16d0
void ImageSpaceManager_lambda_f7114b51_operator_call(CreateTexture *create, TexturePtr &arspTexture) {
    Assign(arspTexture, NiTexture::CreateEmpty(create->filename, false, false));
    BSResource::StreamHandle spstream;
    create->ec = BSResource_GetOrCreateStream(create->filename.QString(), spstream, false, 0);
    if (!create->ec) {
        BSResourceNiBinaryStream stream(spstream, false, false);
        NiTexture *texture = arspTexture.m_pObject;
        texture->pRendererTexture = BSGraphics::gRenderer.Create3DTextureFrom2D(stream);
    }
    if (!arspTexture.m_pObject->pRendererTexture) {
        BSGraphics::gRenderer.IncRef(BSGraphics_gState_pDefaultImagespaceLUT);
        arspTexture.m_pObject->pRendererTexture = BSGraphics_gState_pDefaultImagespaceLUT;
    }
}
struct TextureDB {
    char header[0x180];
    char cache[0x22700 - 0x180];
    struct Queue {
        size_t lock;
        TextureEntry *head;
        TextureEntry **tail;
    };
    struct ReleaseQueueSet {
        Queue Buckets[64];
        volatile unsigned uiStep;
        void Push(TextureEntry *entry, unsigned delay) {
            delay += uiStep;
            delay &= 63;
            BSResource_EntryQueue_Push_NiTexture(&Buckets[delay], entry);
        }
    } ReleaseQueueData;
};
extern TextureDB *BSTSingletonSDMBase_pinstanceS_BSTextureDB;
struct TextureHandle {
    TextureEntry *entry;
    TextureHandle() : entry(0) {}
    __forceinline bool loading() const { return entry && entry->loading(); }
    __forceinline bool ready() const { return entry && entry->ready(); }
    ~TextureHandle() {
        if (!entry)
            return;
        TextureDB *db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
            db->ReleaseQueueData.Push(entry, 63);
    }
};
class ImageSpaceManager {
  public:
    static BSResource::ErrorCode GetOrCreateLUTDataTexture(TexturePtr &, const BSFixedString &);
};
// src: PC_PDB_2019 0x1427db200
BSResource::ErrorCode ImageSpaceManager::GetOrCreateLUTDataTexture(TexturePtr &arspOutTexture,
                                                                   const BSFixedString &arFilename) {
    BSResource::ErrorCode ec;
    BSTextureDB::NameContext ctx(arFilename.QString());
    BSResource::ID id(ctx.name);
    TextureHandle handle;
    int result = 8;
    TextureEntry *entry = BSResource_REntryCache_Acquire_NiTexture_BSTextureDB(BSTSingletonSDMBase_pinstanceS_BSTextureDB->cache, id, BSResource_REntryCache_NoOpFunctor_NiTexture);
    if (entry) {
        result = BSResource_EntryDBBaseUtil_RequestUserCreateAction_BSResourceEntryDB(entry);
        handle.entry = entry;
    }
    ec = BSResource::ErrorCode(result);
    if (result == 1) {
        CreateTexture create = {ec, arFilename, id};
        if (handle.entry && BSResource_EntryDBBaseUtil_DemandUserCreateAction(handle.entry) == 1) {
            OwnedTexture texture;
            ImageSpaceManager_lambda_f7114b51_operator_call(&create, texture);
            Assign(handle.entry->texture, texture);
            BSResource_EntryDBBaseUtil_PostDemandEntryAction(handle.entry);
        }
        Assign(arspOutTexture, handle.entry->texture.m_pObject);
    } else if (result == 6) {
        unsigned spins = 0;
        do {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else
                Sleep(1);
        } while (handle.loading());
        Assign(arspOutTexture, handle.ready() ? OwnedTexture(handle.entry->texture) : OwnedTexture());
    } else if (result == 0) {
        Assign(arspOutTexture, handle.entry->texture.m_pObject);
    }
    return ec;
}
