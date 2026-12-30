#include "f4_common.h"
#include <string.h>
#include "NiPointer.h"

class NiNode;
class BGSStaticCollection;

namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::FileID)
    struct FileID
    {
        FileID() : uiFile(0)
        {
            memset(cExt, 0, sizeof(cExt));
        }

        unsigned int uiFile;
        char cExt[4];
    };

    // src: PC_PDB_2019 (BSResource::ID, 12 bytes)
    struct ID : public FileID
    {
        ID()
        {
            char* pDir = reinterpret_cast<char*>(&uiDir); // Q14: uiDir cleared a byte at a time
            pDir[0] = 0;
            pDir[1] = 0;
            pDir[2] = 0;
            pDir[3] = 0;
        }

        unsigned int uiDir;
    };

    enum ErrorCode
    {
        EC_NONE = 0,
        EC_UNSUPPORTED = 8
    };

    struct EntryBase;
    struct DAP;

    class EntryDBBaseUtil
    {
    public:
        static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
    };

    template <class T_DBTraits> class EntryDB;

    template <class T_DBTraits, class T_EntryDB> struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T_Data, class T_CArgs> class Entry;

    template <class T_Entry, class T_EntryDB> class RHandleType
    {
    public:
        RHandleType& operator=(T_Entry* apEntry);

        T_Entry* pEntry;
    };

    template <class T_Data, class T_CArgs, class T_AP, unsigned int SIZE> struct EntryCacheTraits
    {
    };

    template <class T_Traits> class REntryCache;

    template <class T_Data, class T_CArgs, class T_AP, unsigned int SIZE>
    class REntryCache<EntryCacheTraits<T_Data, T_CArgs, T_AP, SIZE> >
    {
    public:
        typedef Entry<T_Data, T_CArgs> EntryType;

        template <class F> EntryType* Acquire(const ID& aID, F& aFunctor);

    private:
        static void NoOpFunctor(const EntryType& aEntry);

        friend class ::BGSStaticCollection;
    };
}

typedef BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs ModelCArgs;
typedef BSResource::Entry<NiPointer<NiNode>, ModelCArgs> ModelEntry;
typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;
typedef BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiNode>, ModelCArgs, BSResource::DAP, 64> > ModelCache;

namespace BSResource
{
    template <> class EntryDB<BSModelDB::DBTraits>
    {
    public:
        char pad00[0x180];
        ModelCache kCache;
    };
}

struct ModelCreateParams
{
    const BGSStaticCollection* pCollection;
    bool bMergeShapes;
    bool bLOD;
};

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

bool BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd(BSResource::EntryDB<BSModelDB::DBTraits>* apDB, ModelHandle& aHandle, ModelCreateParams& aParams);

class BGSStaticCollection
{
protected:
    void GenerateNIFID(BSResource::ID& aID, bool abMergeShapes) const;
    bool GetOrCreateBaseModel(ModelHandle& aHandle, bool abMergeShapes, bool abLOD) const;
};

// src: PC_PDB_2019 0x1402fdfa0
bool BGSStaticCollection::GetOrCreateBaseModel(ModelHandle& aHandle, bool abMergeShapes, bool abLOD) const
{
    BSResource::ID id;
    GenerateNIFID(id, abMergeShapes);

    BSResource::ErrorCode eResult = BSResource::EC_UNSUPPORTED;
    ModelEntry* pEntry = BSTSingletonSDMBase_pinstanceS_BSModelDB->kCache.Acquire(id, ModelCache::NoOpFunctor);
    if (pEntry)
    {
        if (aHandle.pEntry == pEntry)
            aHandle = 0;
        eResult = BSResource::EntryDBBaseUtil::RequestUserCreateAction((BSResource::EntryBase*)pEntry);
    }
    aHandle = pEntry;

    if (eResult != BSResource::EC_NONE)
    {
        ModelCreateParams kParams = { this, abMergeShapes, abLOD };
        if (BSResource_EntryDB_BSModelDB_DBTraits_DemandUserCreate_lambda_fc72efbd(BSTSingletonSDMBase_pinstanceS_BSModelDB, aHandle, kParams))
            return true;
    }
    return false;
}
