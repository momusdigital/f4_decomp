// Functions of shared/camera/CameraShake in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPointer.h"
#include "types/NiNode.h"

// @f4 0x14082e300  shared/camera/CameraShake.cpp:37
namespace ns_ShakeData_ctor {
// BSFixedString.h declares no members yet; this copy adds the constructor and destructor the function calls.
class BSFixedString
{
public:
    BSFixedString(const char* pString);   // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                     // src: PC_PDB_2019 0x141b41e60

    void* pData;   // 0x0
};

int BSsprintf(char* pBuffer, size_t uiSize, const char* pFormat, ...);   // src: PC_PDB_2019 0x1400431d0

class NiObjectNET : public NiObject
{
public:
    void SetName(const BSFixedString& kName);   // NiObjectNET::SetName (PC_PDB_2019); not bound in the shared map yet
};

class NiAVObject : public NiObjectNET
{
};

class NiNode : public NiAVObject
{
};


namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            ArgsType() : uiLODFadeMult(0), uiTexLoadLevel(0), bSpecialSubIndex(1), bLoadTextures(0), bPostProcess(1), bCreateFadeNode(1), bBuildCollision(0), bFaceGenModel(1) {}

            unsigned int uiLODFadeMult;    // 0x0
            unsigned int uiTexLoadLevel;   // 0x4
            unsigned char bSpecialSubIndex : 1;   // 0x8
            unsigned char bLoadTextures : 1;
            unsigned char bPostProcess : 1;
            unsigned char bCreateFadeNode : 1;
            unsigned char bBuildCollision : 1;
            unsigned char bFaceGenModel : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        RC_OK = 0
    };

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T_Data, class T_CArgs>
    class Entry
    {
    public:
        char pad00[0x20];
        T_Data data;   // 0x20
    };

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        T_Entry* operator->() const { return pEntry; }

        T_Entry* pEntry;   // 0x0
    };
}

namespace BSModelDB
{
    typedef BSResource::EntryDB<DBTraits> DB;
    typedef BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>, DB> HandleType;

    BSResource::ErrorCode Demand(const char* pFilename, HandleType& rHandle, const DBTraits::ArgsType& rArgs);   // src: PC_PDB_2019 0x141c8df60
}

extern const char* sCameraShakeFilename_G_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_ShakeData;

namespace
{
    // Q14: a base at +0x0 that publishes the instance, so the store to BSTSingletonSDMBase_pinstanceS_ShakeData precedes the member
    // initialisers as in the game; the original is likely a BSTSingleton base (pinstance), not yet in the headers.
    struct ShakeDataSingleton
    {
        ShakeDataSingleton() { BSTSingletonSDMBase_pinstanceS_ShakeData = this; }
        char pad00[8];   // 0x0
    };

    class ShakeData : public ShakeDataSingleton
    {
    public:
        ShakeData();

        BSModelDB::HandleType hShake;     // 0x8
        NiPointer<NiNode> spShakeNode;    // 0x10
    };

    // src: PC_PDB_2019 0x14082e300
    ShakeData::ShakeData()
    {
        char filename[260];
        BSsprintf(filename, 260, sCameraShakeFilename_G_uValue_str, "Meshes");
        BSModelDB::DBTraits::ArgsType args;
        if (BSModelDB::Demand(filename, hShake, args) == BSResource::RC_OK)
        {
            spShakeNode = hShake->data;
            NiNode* pNode = spShakeNode;
            if (pNode)
                pNode->SetName(BSFixedString(filename));
        }
    }
}
}   // namespace ns_ShakeData_ctor

// @f4 0x14082e420  shared/camera/CameraShake.cpp:52
namespace ns_ShakeData_dtor {


namespace BSModelDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    class EntryDBBaseUtil
    {
    public:
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T>
    class EntryDB;

    template <class Traits, class DB>
    class EntryDBTraits
    {
    public:
        struct CArgs
        {
            unsigned int uiFlags;
        };
    };

    template <class T, class Args>
    class Entry
    {
    public:
        unsigned char pad00[0x18];
        T Result;
    };

    template <class EntryT>
    class EntryQueue
    {
    public:
        unsigned char pad00[24];
        void Push(EntryT* apEntry);
    };

    template <class EntryT, class DB>
    class RHandleType
    {
    public:
        EntryT* pEntry;

        RHandleType& operator=(EntryT* apEntry);
        ~RHandleType();
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        typedef Entry<NiPointer<NiNode>, EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

        unsigned char pad00[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;

        void QueueRelease(ModelEntry* apEntry)
        {
            const unsigned long long& uiPrev = uiQueueIndex + 511; // Q14: match MSVC ring-index add 0x1ff codegen
            aQueues[uiPrev & 511].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelEntryDB;
typedef ModelEntryDB::ModelEntry ModelEntry;
typedef BSResource::RHandleType<ModelEntry, ModelEntryDB> ModelHandle;

extern ModelEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

template <>
inline BSResource::RHandleType<ModelEntry, ModelEntryDB>::~RHandleType()
{
    ModelEntry* p = pEntry;
    if (p)
    {
        ModelEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(p)))
            pDB->QueueRelease(p);
    }
}

namespace
{
    class ShakeData;
}

extern ShakeData* BSTSingletonSDMBase_pinstanceS_ShakeData;

template <class T>
class BSTSingletonSDM
{
public:
    ~BSTSingletonSDM()
    {
        BSTSingletonSDMBase_pinstanceS_ShakeData = 0;
    }

    unsigned char unk00;
};

namespace
{
    class ShakeData : public BSTSingletonSDM<ShakeData>
    {
    public:
        ModelHandle hModel;
        NiPointer<NiNode> spNode;

        ~ShakeData();
    };

    // src: PC_PDB_2019 0x14082e420
    ShakeData::~ShakeData()
    {
        hModel = 0;
    }
}
}   // namespace ns_ShakeData_dtor

// @f4 0x142a6d0e0  shared/camera/CameraShake.cpp:28
namespace ns_init_sCameraShakeFilename_G {
// src: PC_PDB_2019 0x142a6d0e0: sCameraShakeFilename_G. One definition, two functions: its dynamic initializer 0x142a6d0e0 and its atexit
// destructor 0x142bc2e70.
SettingT<GameSettingCollection> sCameraShakeFilename_G("sCameraShakeFilename_G", "%s\\Actors\\Character\\CameraShake.nif");
}   // namespace ns_init_sCameraShakeFilename_G

// @f4 0x142bc2e70
// src: PC_PDB_2019 0x142a6d0e0: sCameraShakeFilename_G. One definition, two functions: its dynamic initializer 0x142a6d0e0 and its atexit
// destructor 0x142bc2e70.
SettingT<GameSettingCollection> sCameraShakeFilename_G("sCameraShakeFilename_G", "%s\\Actors\\Character\\CameraShake.nif");
