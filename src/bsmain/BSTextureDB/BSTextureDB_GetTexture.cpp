#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPointer_NiTexture.h"

#include "BSSpinLock.h"
#include <type_traits>

// src: NiTexture uses the inherited NiRefObject reference count.
class NiTexture : public NiRefObject
{
};

// src: Owns the temporary texture reference during assignment.
class TextureReference : public NiPointer<NiTexture>
{
public:
    TextureReference() { m_pObject = 0; }

    explicit TextureReference(const NiPointer<NiTexture>& arOther) throw() // Q14: Reference and cache operations do not propagate exceptions.
    {
        NiTexture* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~TextureReference() throw() // Q14: Reference and cache operations do not propagate exceptions.
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    void CopyTo(NiPointer<NiTexture>& arTexture) const throw() // Q14: Reference and cache operations do not propagate exceptions.
    {
        NiTexture* pOld = arTexture.m_pObject;
        NiTexture* pNew = m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            arTexture.m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
    }
};

namespace BSTextureDB
{
    // src: PC_PDB_2019 resource database template arguments.
    struct DBTraits
    {
    };

    bool GetTexture(const char* apName, NiPointer<NiTexture>& arTexture);
}

namespace BSResource
{
    // src: PC_PDB_2019 resource ID constructor.
    struct ID
    {
        uint32_t uiFile;
        uint32_t uiExt;
        uint32_t uiDir;

        explicit ID(const char* apName) throw(); // Q14: Resource IDs are built without exceptions.
    };

    const char* PrepareName(char* apOut, uint32_t auiSize, const char* apIn, const char* apPrefix);

    // src: Provides storage for the prepared resource path.
    struct PreparedName
    {
        char cBuffer[260];
        const char* pName;

        PreparedName(const char* apIn, const char* apPrefix)
        {
            pName = PrepareName(cBuffer, sizeof(cBuffer), apIn, apPrefix);
        }

        operator const char*() const
        {
            return pName;
        }
    };

    // src: PC_PDB_2019 release action parameter.
    struct EntryBase
    {
        std::aligned_storage<0x20, 8>::type kEntryMetadata;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <typename T>
    class EntryDB;

    template <typename Traits, typename DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <typename Data, typename Args>
    class Entry : public EntryBase
    {
    public:
        Data kData;
    };

    template <typename EntryType>
    class EntryQueue
    {
    public:
        void Push(EntryType* apEntry);

        BSSpinLock kLock;
        EntryType* pFirst;
        EntryType** ppTail;
    };

    typedef Entry<
        NiPointer<NiTexture>,
        EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>
        TextureEntry;

    // src: Opaque cache owned by the texture database.
    struct TextureEntryCache
    {
        std::aligned_storage<0x22580, 8>::type kCacheStorage;

        TextureEntry* AcquireIfAvail(const ID& arID);
    };

    template <>
    class EntryDB<BSTextureDB::DBTraits>
    {
    public:
        std::aligned_storage<0x180, 8>::type kDatabaseState;
        TextureEntryCache kCache;
        EntryQueue<TextureEntry> kReleaseQueues[64];   // 0x22700
        unsigned int uiReleaseQueue;                   // 0x22d00

        void PushToReleaseQueue(TextureEntry* apEntry)
        {
            // The queue before the current one, wrapping round the ring of 64.
            // Q14: the mask is written in this form on purpose: as a plain `t & 63` the compiler folds the + 63 into a
            // decrement (`dec`, then `and`), where the game's code keeps `add 63`, then `and 63`.
            unsigned int t = (unsigned int)(uiReleaseQueue + 0x3f);
            unsigned long long idx = t ^ (t & 0xffffffc0u);
            kReleaseQueues[idx].Push(apEntry);
        }

        void Release(TextureEntry* apEntry)
        {
            if (EntryDBBaseUtil::ReleaseEntryAction(apEntry))
                PushToReleaseQueue(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

extern "C"
{
    const char* BSResource_PrepareName(char* apOut, uint32_t auiSize, const char* apIn, const char* apPrefix);
    BSResource::TextureEntry* BSResource_REntryCache_AcquireIfAvail_NiTexture(BSResource::TextureEntryCache* apCache, const BSResource::ID* apID);
}

inline const char* BSResource::PrepareName(char* apOut, uint32_t auiSize, const char* apIn, const char* apPrefix)
{
    return BSResource_PrepareName(apOut, auiSize, apIn, apPrefix);
}

inline BSResource::TextureEntry* BSResource::TextureEntryCache::AcquireIfAvail(const ID& arID)
{
    return BSResource_REntryCache_AcquireIfAvail_NiTexture(this, &arID);
}

// src: Holds the acquired cache entry until the lookup completes.
struct TextureHandle
{
    BSResource::TextureEntry* pEntry;

    TextureHandle() : pEntry(0) {}

    ~TextureHandle() throw() // Q14: Reference and cache operations do not propagate exceptions.
    {
        if (pEntry)
            BSTSingletonSDMBase_pinstanceS_BSTextureDB->Release(pEntry);
    }

    bool AcquireIfAvail(BSResource::EntryDB<BSTextureDB::DBTraits>* apDB, const BSResource::ID& arID) throw() // Q14: Reference and cache operations do not propagate exceptions.
    {
        BSResource::TextureEntry* pAcquired = apDB->kCache.AcquireIfAvail(arID);
        bool bFound = (pAcquired != 0);
        if (pAcquired)
            pEntry = pAcquired;
        return bFound;
    }
};

// src: PC_PDB_2019 0x141c97610
bool BSTextureDB::GetTexture(const char* apName, NiPointer<NiTexture>& arTexture)
{
    bool bFound = false;
    if (apName && *apName)
    {
        BSResource::PreparedName kName(apName, "textures\\");
        BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
        TextureHandle kHandle;
        bFound = kHandle.AcquireIfAvail(pDB, BSResource::ID(kName));
        (bFound ? TextureReference(kHandle.pEntry->kData) : TextureReference()).CopyTo(arTexture);
    }
    return bFound;
}
