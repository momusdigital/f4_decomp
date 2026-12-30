#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <string.h>
#include "NiPointer.h"

class NiTexture;

// Minimal stand-in for the texture type: the reference-counted base only.
// src: PDB 1.10.155 (the reference-counted base the code needs)
class NiTexture : public NiRefObject
{
};


namespace BSTextureDB
{
    // src: PDB 1.10.155 (struct and its arguments type)
    struct DBTraits
    {
        class ArgsType
        {
        public:
            ArgsType(unsigned int auiLoadLevel, bool abIsCubeMap, bool abReplicateCubeMap, bool abIsDDX, bool abIsSRGB,
                     bool aAllowDegrade)
                : uiLoadLevel(auiLoadLevel), bIsCubeMap(abIsCubeMap), bReplicateCubeMap(abReplicateCubeMap),
                  bIsDDX(abIsDDX), bIsSRGB(abIsSRGB), AllowDegrade(aAllowDegrade)
            {
            }

            unsigned int uiLoadLevel;   // 00
            bool bIsCubeMap;            // 04
            bool bReplicateCubeMap;     // 05
            bool bIsDDX;                // 06
            bool bIsSRGB;               // 07
            bool AllowDegrade;          // 08
            unsigned char unknown009[0x3];
        };
    };
}

namespace BSResource
{
    class Stream;
}

// src: PDB 1.10.155 (the intrusive reference-count policy)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template and member)
template <class T, class TPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;    // 00
};

namespace BSResource
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_FILE_ERROR = 3,
        EC_BUSY = 6,
        EC_UNSUPPORTED = 8
    };
}

namespace BSTextureDB
{
    BSResource::ErrorCode Demand(const char*, NiPointer<NiTexture>&, bool, bool, unsigned int, bool, bool, bool);
}

namespace BSResource
{

    // src: PDB 1.10.155 (struct, members and the constructors)
    struct FileID
    {
        FileID(const char* apPath);
        FileID(const FileID& aRhs);
        FileID(unsigned int auiFile, unsigned int auiExt);
        FileID();
        const FileID& operator=(const FileID& aRhs);

        unsigned int uiFile;    // 00
        unsigned int uiExt;     // 04
    };

    // src: PDB 1.10.155 (the resource identifier)
    struct ID : public FileID
    {
        ID(const char* apDir, const char* apFile);
        ID(const char* apPath);
        ID(const ID& aRhs);
        ID(unsigned int auiDir, unsigned int auiFile, unsigned int auiExt);
        ID();
        const ID& operator=(const ID& aRhs);

        unsigned int uiDir;     // 08
    };

    // src: PDB 1.10.155 (struct and members)
    struct DAP
    {
    };

    // src: PDB 1.10.155 (the atomic value: its volatile member)
    template <class TStoredData>
    struct BSTAtomicValue
    {
        TStoredData Value;   // 00
    };

    // src: PDB 1.10.155 (class, members and QName)
    class NameContext
    {
    public:
        const char* QName() const { return pName; }

        char cBuff[260];        // 000
        const char* pName;      // 108
    };

    const char* PrepareName(char* apBuffer, unsigned int auiBufferSize, const char* apName, const char* apPrefix);

    // src: PDB 1.10.155 (the entry base fields)
    struct EntryBase
    {
        ID NameID;                                              // 00
        BSTAtomicValue<unsigned int> Ctrl;                      // 0c
        ::BSTSmartPointer<Stream, ::BSTSmartPointerIntrusiveRefCount> pStream;    // 10
    };

    struct Location;

    // src: PDB 1.10.155 (struct, members and the static actions)
    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
        static bool ReleaseEntryAction(EntryBase* apEntry);
        ErrorCode RequestEntryAction(EntryBase* apEntry, RequestAction& arResult, unsigned int aPriority) const;

        Location* pRootLocation;                    // 00
        unsigned int ResourcePriorityBase;          // 08
        bool bAllowDeadLoadSkipping;                // 0c
        unsigned char unknown00d[0x3];
    };

    template <class TDBTraits> class EntryDB;

    // src: PDB 1.10.155 (the entry database traits)
    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            typename TTraits::ArgsType UserArgs;     // 00
            BSFixedString NameText;             // 10
        };
    };

    // src: PDB 1.10.155 (the entry: its members and the data member)
    template <class TStoredData, class TArgs>
    class Entry : public EntryBase
    {
    public:
        Entry<TStoredData, TArgs>* pNext;   // 18
        TStoredData Data;                // 20
        unsigned int UserFlags; // 28
    };

    template <class TEntry, class TDB> class RHandleType;

    // src: PDB 1.10.155 (the cache traits)
    template <class TStoredData, class TArgs, class TAllocator, unsigned int BucketCount>
    struct EntryCacheTraits
    {
        typedef Entry<TStoredData, TArgs> EntryType;
    };

    // src: PDB 1.10.155 (the cache and its Acquire)
    template <class TTraits>
    class REntryCache
    {
    public:
        template <class TFunctor>
        typename TTraits::EntryType* Acquire(const ID& arID, const TFunctor& arFunctor);

        unsigned char unknown000[0x80];
    };

    // src: PDB 1.10.155 (the release queue and its push)
    template <class TEntry>
    struct EntryQueue
    {
        void Push(TEntry* apEntry);

        unsigned char unknown000[0x8];  // 00 (the lock)
        TEntry* pHead;                  // 08
        TEntry** ppTail;                // 10
    };

    // src: PDB 1.10.155 (the bucket queue: the buckets and the volatile step member at 0x600)
    template <class TEntry, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        void Push(TEntry* apEntry, unsigned int auiOffset)
        {
            unsigned int uiBucket = auiOffset;
            uiBucket += uiStep;
            Buckets[uiBucket % BucketCount].Push(apEntry);
        }

        EntryQueue<TEntry> Buckets[BucketCount];     // 000
        volatile unsigned int uiStep;       // 600 (the volatile step count)
    };

    template <class TTraits>
    struct EntryDBBase;

    // The texture entry database base, with Demand and Release over the cache and the release queue.
    // src: PDB 1.10.155 (the database base for the texture traits: the release and the demand entry points)
    template <>
    struct EntryDBBase<EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> > >
        : public EntryDBBaseUtil
    {
    private:
        ErrorCode Demand(const char* apNameText, const ID& arNameID,
                         RHandleType<Entry<NiPointer<NiTexture>,
                                           typename EntryDBTraits<BSTextureDB::DBTraits,
                                                                  EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                                     EntryDB<BSTextureDB::DBTraits> >& arResult, bool abCreateIfNotExist,
                         const BSTextureDB::DBTraits::ArgsType& arUserArgs);

        friend ErrorCode BSTextureDB::Demand(const char*, NiPointer<NiTexture>&, bool, bool, unsigned int, bool, bool, bool);

    public:
        void Release(Entry<NiPointer<NiTexture>,
                             typename EntryDBTraits<BSTextureDB::DBTraits,
                                                    EntryDB<BSTextureDB::DBTraits> >::CArgs>* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
                ReleaseQueue.Push(apEntry, 63);
        }

        unsigned char unknown010[0x70];
        REntryCache<EntryCacheTraits<NiPointer<NiTexture>,
                                     typename EntryDBTraits<BSTextureDB::DBTraits,
                                                            EntryDB<BSTextureDB::DBTraits> >::CArgs,
                                     DAP, 64> > ECache; // 80
        unsigned char unknown100[0x22500];
        EntryBucketQueue<Entry<NiPointer<NiTexture>,
                               typename EntryDBTraits<BSTextureDB::DBTraits,
                                                      EntryDB<BSTextureDB::DBTraits> >::CArgs>,
                         64> ReleaseQueue;  // 22600
        unsigned char unknown22c08[0x78];
    };

    // Our stand-in for the unproven range between the database base and the database (named by its offset).
    struct EntryDBBaseGap
    {
        unsigned char unknown000[0x100];
    };

    // src: PDB 1.10.155 (the database: its layout up to the members used)
    template <class TDBTraits>
    class EntryDB : public EntryDBBaseGap,
                    public EntryDBBase<EntryDBTraits<TDBTraits, EntryDB<TDBTraits> > >
    {
        unsigned char unknown22d80[0x80];
    };

    typedef Entry<NiPointer<NiTexture>,
                  typename EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
    typedef RHandleType<TextureEntry, EntryDB<BSTextureDB::DBTraits> > TextureHandle;
}

// The texture database instance pointer the code loads the database through (the shared map has no name
// for it, so it is read through its placeholder)
extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

// src: PDB 1.10.155 (class template, member, the default constructor, the destructor, the assignment
// and the static Release and Acquire declarations)
template <class TEntry, class TDB>
class BSResource::RHandleType
{
public:
    RHandleType() : pEntry(0) {}
    ~RHandleType() { Release(pEntry); }

    __forceinline RHandleType& operator=(TEntry* apEntry) // __forceinline: without it the conditional-clear assignment stays a call (872 B); exact with it
    {
        if (apEntry != pEntry)
        {
            TEntry* pOldEntry = pEntry;
            pEntry = apEntry;
            Release(pOldEntry);
        }
        return *this;
    }

    TEntry* GetPtr() const { return pEntry; }

    static TEntry* Acquire(TEntry* const&);
    static void Release(TEntry* apEntry)
    {
        if (apEntry)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(apEntry);
    }

    TEntry* pEntry;         // 00
};

namespace BSGraphics
{
    // src: PDB 1.10.155 (struct and members)
    struct TextureHeader
    {
        TextureHeader() : ui64(0) {}

        union
        {
            unsigned __int64 ui64;

            struct
            {
                unsigned short uiHeight;    // 00
                unsigned short uiWidth;     // 02
                unsigned char uiMipCount;   // 04
                unsigned char uiFormat;     // 05
                unsigned char uiFlags;      // 06
                unsigned char uiTilemode;   // 07
            };
        };
    };
}

namespace BSTextureStreamer
{
    // src: PDB 1.10.155 (struct, members and the constructor and destructor declarations)
    struct TextureDescHeader
    {
        TextureDescHeader(unsigned short ausChunkOffset);
        ~TextureDescHeader();

        BSResource::ID ID;                  // 00
        unsigned char ucDataFileIndex;      // 0c
        unsigned char ucChunkCount;         // 0d
        unsigned short usChunkOffset;       // 0e
    };

    // src: PDB 1.10.155 (the chunk description)
    struct ChunkDesc
    {
        ChunkDesc();
        ~ChunkDesc();

        unsigned __int64 uiDataFileOffset;  // 00
        unsigned int uiSize;                // 08
        unsigned int uiUncompressedSize;    // 0c
        unsigned short usMipFirst;          // 10
        unsigned short usMipLast;           // 12
        unsigned int uiPadding;             // 14
    };

    // src: PDB 1.10.155 (struct, members and the constructor)
    template <class TInfo>
    struct NativeDesc : public TextureDescHeader
    {
        NativeDesc() : TextureDescHeader(0)
        {
            usChunkOffset = 0x18;
        }

        const BSResource::ID& QKey() const { return ID; }

        TInfo Info;                    // 10
        ChunkDesc ChunkA[4];        // 18
        BSFixedString StreamName;   // 78
    };

    bool GetDesc(const BSResource::ID& arID, NativeDesc<BSGraphics::TextureHeader>& arDesc);
    bool DemandLoadForHandle(const BSResource::TextureHandle& arHandle, const char* apName,
                             const NativeDesc<BSGraphics::TextureHeader>& arDesc, bool abForceSRGB,
                             unsigned int auiMinLOD, bool aAllowDegrade);
}

// BSTextureStreamer_WaitForStreamedHandle (BSTextureStreamer::WaitForStreamedHandle in the PDB; the shared map has no name for
// this callee, so it is called through its placeholder)
BSResource::ErrorCode BSTextureStreamer_WaitForStreamedHandle(const BSResource::TextureHandle& arHandle);

// BSResource_REntryCache_NoOpFunctor_NiTexture (the cache functor in the PDB; the shared map has no name for it): the functor passed
// to Acquire
void BSResource_REntryCache_NoOpFunctor_NiTexture(const BSResource::TextureEntry& arEntry);

namespace BSTextureDB
{
    // src: PDB 1.10.155 (class and its constructor): the supplied name is prepared into the buffer at
    // construction
    class NameContext : public BSResource::NameContext
    {
    public:
        NameContext(const char* apNameText)
        {
            pName = BSResource::PrepareName(cBuff, 0x104, apNameText, "textures\\");
        }
    };
}

// src: PC_PDB_2019 0x141c963b0
namespace BSTextureDB
{
BSResource::ErrorCode Demand(const char* apNameText, NiPointer<NiTexture>& arResult, bool abAllowSearch, bool abIsCubeMap,
                             unsigned int auiLoadLevel, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade)
{
    BSResource::ErrorCode eResult = BSResource::EC_NOT_EXIST;
    BSResource::TextureHandle handle;
    arResult = 0;

    if (apNameText && apNameText[0])
    {
        NameContext ctx(apNameText);
        if (!abIsCubeMap)
            abIsCubeMap = strstr(ctx.QName(), "_e.dd") != 0;

        BSTextureStreamer::NativeDesc<BSGraphics::TextureHeader> desc;
        BSResource::ID id(ctx.QName());

        if (BSTextureStreamer::GetDesc(id, desc))
        {
            eResult = BSResource::EC_UNSUPPORTED;
            BSResource::TextureEntry* pEntry = BSTSingletonSDMBase_pinstanceS_BSTextureDB->ECache.Acquire(id, BSResource_REntryCache_NoOpFunctor_NiTexture);
            if (pEntry)
            {
                if (handle.GetPtr() == pEntry)
                    handle = 0;
                eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction(pEntry);
            }
            handle = pEntry;
            if (eResult == BSResource::EC_NOT_EXIST)
                eResult = BSTextureStreamer::DemandLoadForHandle(handle, apNameText, desc, abIsSRGB, auiLoadLevel, aAllowDegrade) ? BSResource::EC_NONE : BSResource::EC_FILE_ERROR;
            else if (eResult == BSResource::EC_BUSY)
                eResult = BSTextureStreamer_WaitForStreamedHandle(handle);
        }
        else
        {
            DBTraits::ArgsType userArgs(auiLoadLevel, abIsCubeMap, abReplicateCubeMap, false, abIsSRGB, aAllowDegrade);
            BSResource::EntryDB<BSTextureDB::DBTraits>* pDatabase = BSTSingletonSDMBase_pinstanceS_BSTextureDB; // Q14: kept for the bytes (the PDB lists no such local); 935 B with it (exact), 935 B without it with 74 bytes differing
            eResult = pDatabase->Demand(ctx.QName(), BSResource::ID(ctx.QName()), handle, abAllowSearch, userArgs);
        }
    }

    if (eResult == BSResource::EC_NONE)
        arResult = handle.GetPtr()->Data;
    return eResult;
}
}
