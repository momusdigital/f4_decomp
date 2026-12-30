#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "NiPointer_NiTexture.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
namespace BSResource {
struct ID {
    unsigned uiFile, uiExt, uiDir;
    ID(const char *);
};
enum ErrorCode { Success, NotExist, InvalidPath, FileError };
}
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;
class BSEventFlag;
namespace BSResource {
struct Info;
enum SeekMode {};
class Stream;
typedef BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount> StreamHandle;
class Stream {
  public:
    virtual ~Stream();
    virtual ErrorCode DoOpen() = 0;
    virtual void DoClose() = 0;
    virtual unsigned long long DoGetKey() const;
    virtual ErrorCode DoGetInfo(Info &);
    virtual void DoClone(StreamHandle &) const = 0;
    virtual ErrorCode DoRead(void *, unsigned long long, unsigned long long &) const = 0;
    virtual ErrorCode DoReadAt(void *, unsigned long long, unsigned long long, unsigned long long &) const;
    virtual ErrorCode DoWrite(const void *, unsigned long long, unsigned long long &) const = 0;
    virtual ErrorCode DoSeek(long long, SeekMode, unsigned long long &) const = 0;
    virtual ErrorCode DoSetEndOfStream();
    virtual ErrorCode DoPrefetchAt(unsigned long long, unsigned long long, unsigned) const;
    virtual ErrorCode DoStartTaggedPrioritizedRead(void *, unsigned long long, unsigned long long, unsigned,
                                                   volatile unsigned *, unsigned &, BSEventFlag *) const;
    virtual ErrorCode DoWaitTags(volatile unsigned *, unsigned, BSEventFlag *) const;
    virtual ErrorCode DoPrefetchAll(unsigned) const;
    virtual bool DoGetName(BSFixedString &) const;
    unsigned totalSize;
    volatile long flags;
};
}
template <> class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> {
  public:
    typedef BSResource::Stream Stream;
    Stream *pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        if (pPtr) {
            Stream *stream = pPtr;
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

typedef BSResource::StreamHandle StreamPtr;
namespace BSGraphics {
struct TextureHeader {
    union {
        unsigned __int64 ui64;
        struct {
            unsigned short uiHeight, uiWidth;
            unsigned char uiMipCount, uiFormat, uiFlags, uiTilemode;
        };
    };
    TextureHeader() : ui64(0) {}
};
class Texture;
} // namespace BSGraphics
class NiTexture : public NiRefObject {
  public:
    static NiTexture *Create(const StreamPtr &, const char *, bool, bool, bool);
    bool TestFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    static unsigned QLoadLevel();
    static void SetLoadLevel(unsigned);
    BSFixedString m_kName;
    union {
        unsigned uiFlags;
        struct {
            unsigned filterMode : 3, otherModes : 3, keepData : 1;
        };
    };
    NiTexture *m_pkPrev, *m_pkNext;
    StreamPtr spStream;
    BSGraphics::Texture *pRendererTexture;
    unsigned char DesiredDegradeLevel, SavedDegradeLevel;
    bool m_bIsDDX : 1, m_bIsSRGB : 1;
};
namespace BSTextureStreamer {
struct TextureDescHeader {
    TextureDescHeader(unsigned short);
    ~TextureDescHeader();
    BSResource::ID ID;
    unsigned char ucDataFileIndex, ucChunkCount;
    unsigned short usChunkOffset;
};
struct ChunkDesc {
    ChunkDesc();
    ~ChunkDesc();
    unsigned __int64 uiDataFileOffset;
    unsigned uiSize, uiUncompressedSize;
    unsigned short usMipFirst, usMipLast;
    unsigned uiPadding;
};
template <class H> struct NativeDesc : TextureDescHeader {
    H header;
    ChunkDesc chunks[4];
    BSFixedString name;
    NativeDesc() : TextureDescHeader(0), header() { usChunkOffset = sizeof(TextureDescHeader) + sizeof(H); }
};
typedef NativeDesc<BSGraphics::TextureHeader> Desc;
} // namespace BSTextureStreamer

using namespace BSResource;
namespace BSResource {
struct EntryBase {
    ID NameID;
    volatile unsigned Ctrl;
    Stream *pStream;
};
class LocationTraverser;
const char *PrepareName(char *, unsigned int, const char *, const char *);
class Location {
  public:
    virtual ~Location();
    virtual ErrorCode DoMount();
    virtual void DoUnmount();
    virtual ErrorCode DoCreateStream(const char *, StreamPtr &, Location *&, bool, LocationTraverser *);
};
void GetLocationRoot(Location *&, bool);
}
struct TextureEntry : EntryBase {
    TextureEntry *pNext;
    NiPointer<NiTexture> Data;
};

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *apEntry);
extern TextureEntry *BSResource_REntryCache_AcquireIfAvail_NiTexture(void *self, const ID &arID);
// The queue accepts the base pointer at the start of each texture entry.
extern void BSResource_EntryQueue_Push_NiTexture(void *self, EntryBase *apEntry);

struct EntryQueue {
    size_t lock;
    EntryBase *head;
    EntryBase **tail;
};
struct ReleaseQueueSet {
    EntryQueue Buckets[64];
    volatile unsigned int uiStep;
    void Push(EntryBase *apEntry, unsigned int auiStepDelay) {
        auiStepDelay += uiStep;
        auiStepDelay &= 63;
        BSResource_EntryQueue_Push_NiTexture(&Buckets[auiStepDelay], apEntry);
    }
};
struct TextureEntryDB {
    char dbState[0x180];
    char kCache[0x22700 - 0x180];
    ReleaseQueueSet ReleaseQueueData;
};
extern TextureEntryDB *BSTSingletonSDMBase_pinstanceS_BSTextureDB;

struct HandleType {
    TextureEntry *pEntry;
    HandleType(TextureEntry *apEntry) : pEntry(apEntry) {}
    ~HandleType() {
        if (pEntry) {
            TextureEntry *released = pEntry;
            TextureEntryDB *db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(released))
                db->ReleaseQueueData.Push(released, 63);
        }
    }
};

static __forceinline bool AcquireIfAvail(const ID &arID, HandleType &arHandle) {
    TextureEntry *p = BSResource_REntryCache_AcquireIfAvail_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB->kCache, arID);
    bool b = p != 0;
    arHandle.pEntry = p ? p : arHandle.pEntry;
    return b;
}

struct BSShaderResourceManager {
    struct Methods {
        void (*otherMethods[32])();
        void (*IncRef)(BSShaderResourceManager *, BSGraphics::Texture *);
        void (*DecRef)(BSShaderResourceManager *, BSGraphics::Texture *);
    } *methods;
    void IncRef(BSGraphics::Texture *texture) { methods->IncRef(this, texture); }
    void DecRef(BSGraphics::Texture *texture) { methods->DecRef(this, texture); }
};
extern BSShaderResourceManager *IRendererResourceManager_pInstance;
typedef NiPointer<NiTexture> TexturePtr;
struct TextureOwner : TexturePtr {
    TextureOwner() { m_pObject = 0; }
    ~TextureOwner() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};
extern const char str_textures[]; // Texture prefix
extern const char str_e_dd[]; // Environment map suffix
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};

namespace BSTextureDB {
struct DBTraits {
    class ArgsType {
      public:
        unsigned uiLevel;
        bool bEnvironment, bReplicate, bIsDDX, bIsSRGB, bAllowDegrade;
    };
};
// @f4-second-body 0x141c95ac0
void BSTextureDB_DBTraits_Create(StreamPtr &arpStream, const char *apNameText, const DBTraits::ArgsType &aArgs,
                   TexturePtr &arpTexture) {
    MemoryContextScope context(64);
    unsigned level = NiTexture::QLoadLevel();
    NiTexture::SetLoadLevel(aArgs.uiLevel);
    if (!apNameText || !*apNameText) {
        BSFixedString name;
        if (arpStream.pPtr->DoGetName(name))
            apNameText = name.QString();
    }
    bool ddx = aArgs.bIsDDX;
    bool srgb = aArgs.bIsSRGB;
    bool degrade = aArgs.bAllowDegrade;
    NiTexture *texture = NiTexture::Create(arpStream, apNameText, ddx, srgb, degrade);
    NiTexture *old = arpTexture.m_pObject;
    if (old != texture) {
        if (texture)
            texture->IncRefCount();
        arpTexture.m_pObject = texture;
        if (old)
            old->DecRefCount();
    }
    NiTexture::SetLoadLevel(level);
}
// src: PC_PDB_2019 0x141c96bf0
ErrorCode Reload(const char *apNameText) {
    if (!apNameText || !*apNameText)
        return NotExist;
    struct {
        char buffer[260];
        const char *pName;
    } ctx;
    ctx.pName = PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, str_textures);
    BSTextureStreamer::Desc desc;
    ID id(ctx.pName);
    HandleType handle(0);
    ErrorCode result = Success;
    if (AcquireIfAvail(id, handle) && handle.pEntry->Data.m_pObject) {
        NiTexture *texture = handle.pEntry->Data.m_pObject;
        StreamPtr spstream;
        Location *proot = 0;
        GetLocationRoot(proot, false);
        if (proot) {
            Location *location = 0;
            if (ctx.pName && proot->DoCreateStream(ctx.pName, spstream, location, false, 0) == NotExist)
                result = NotExist;
            else {
                bool environment = strstr(ctx.pName, str_e_dd) != 0;
                bool srgb = texture->m_bIsSRGB;
                BSFixedString streamName;
                if (!*apNameText && spstream.pPtr->DoGetName(streamName))
                    streamName.QString();
                TextureOwner spnewTexture;
                DBTraits::ArgsType Args = {
                    0, environment, false, texture->m_bIsDDX, srgb, (texture->uiFlags & 64) != 0};
                BSTextureDB_DBTraits_Create(spstream, ctx.pName, Args, spnewTexture);
                NiTexture *replacement = spnewTexture.m_pObject;
                if (replacement->pRendererTexture) {
                    if (texture->pRendererTexture)
                        IRendererResourceManager_pInstance->DecRef(texture->pRendererTexture);
                    texture->pRendererTexture = replacement->pRendererTexture;
                    IRendererResourceManager_pInstance->IncRef(replacement->pRendererTexture);
                    if (replacement->TestFlag(6))
                        texture->uiFlags |= 64;
                    else
                        texture->uiFlags &= ~64u;
                    NiTexture::SetLoadLevel(NiTexture::QLoadLevel());
                    texture->filterMode = replacement->filterMode;
                    texture->DesiredDegradeLevel = replacement->DesiredDegradeLevel;
                } else
                    result = FileError;
            }
        } else
            result = NotExist;
    } else
        result = NotExist;
    return result;
}
}
