// Functions of shared/distantterrain/BGSTerrainChunk in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiTransform.h"
#include <new>
#include <stdlib.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiObject.h"
#include <intrin.h>
#include "NiPointer.h"
#include "types/BGSTerrainNode.h"
#include "types/BGSTerrainChunk.h"
#include "types/BSMultiBound.h"

// @f4 0x1407b8e10  shared/distantterrain/BGSTerrainChunk.cpp:639
namespace ns_BGSBtrDB_Request {
class BGSTerrainNode;
class BGSTerrainChunk;
class NiTexture;


namespace BSTextureDB {
    struct DBTraits {};
}

namespace BGSBtrDB {
    struct DBTraits;
}

namespace BSResource {
    enum ErrorCode { ERR_NONE = 0, ERR_PENDING = 6 };

    struct EntryBase;

    struct ID {
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
        uint32_t unk00c;
        ID(const char* apName);
    };

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apEntry);
    };

    template <class T> class EntryDBBase;
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;
typedef BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > TextureHandle;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BGSBtrDB {
    typedef BSResource::Entry<BGSTerrainChunk*, BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs> ChunkEntry;
    typedef BSResource::RHandleType<ChunkEntry, BSResource::EntryDB<BGSBtrDB::DBTraits> > ChunkHandle;

    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            int iLevel;
            short sCellX;
            short sCellY;
            TextureHandle DiffuseHandle;
            TextureHandle NormalHandle;

            ArgsType(BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
            ~ArgsType() {
                ReleaseHandle(NormalHandle);
                ReleaseHandle(DiffuseHandle);
            }
            static void ReleaseHandle(TextureHandle& arHandle) {
                TextureEntry* pEntry = arHandle.pEntry;
                if (pEntry) {
                    BSResource::EntryDB<BSTextureDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                    if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry))
                    {
                        const uint32_t& ruiPrev = pDB->uiQueueIndex + 63;
                        pDB->aQueues[ruiPrev & 63].Push(pEntry);
                    }
                }
            }
        };
    };
}

namespace BGSBtrDB {
    BSResource::ErrorCode Request(ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
}

namespace BSResource {
    template <> class EntryDBBase<EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> > > {
        friend ErrorCode BGSBtrDB::Request(BGSBtrDB::ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
        ErrorCode Request(const char* apName, const ID& arID, BGSBtrDB::ChunkHandle& arResult, bool abFlag, uint32_t auiFlags, const BGSBtrDB::DBTraits::ArgsType& arArgs);
    };

    struct EntryDBHeader {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        uint64_t unk98;
        uint64_t unka0;
        uint64_t unka8;
        uint64_t unkb0;
        uint64_t unkb8;
        uint64_t unkc0;
        uint64_t unkc8;
        uint64_t unkd0;
        uint64_t unkd8;
        uint64_t unke0;
        uint64_t unke8;
        uint64_t unkf0;
        uint64_t unkf8;
    };

    template <> class EntryDB<BGSBtrDB::DBTraits> : public EntryDBHeader, public EntryDBBase<EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> > > {};
}

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
extern "C" void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

class TESWorldSpace {
public:
    virtual void vf000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf050();
    virtual void vf051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetEditorName();
};

class BGSTerrainManager {
public:
    void* unk000;
    TESWorldSpace* pWorldSpace;
};

class BGSTerrainNode {
public:
    BGSTerrainManager* pManager;
};

namespace BGSTerrainUtils {
    // Not bound in the symbol map yet.
    void BuildMeshFileName(char* apBuf, uint32_t auiBufLen, const char* apWorldName, short asCellOriginX, short asCellOriginY, uint32_t auiDimension);
}

namespace BGSBtrDB {
    BSResource::ErrorCode Request(ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY);
}

// src: PC_PDB_2019 0x1407b8e10
BSResource::ErrorCode BGSBtrDB::Request(BGSBtrDB::ChunkHandle& arResult, BGSTerrainNode* apNode, int aiLevel, short asCellX, short asCellY) {
    char name[0x104];
    BGSTerrainUtils::BuildMeshFileName(name, 0x104, apNode->pManager->pWorldSpace->GetEditorName(), asCellX, asCellY, aiLevel);
    BSResource::EntryDB<BGSBtrDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
    BSResource::ErrorCode err;
    (err = pDB->Request(name + 5, BSResource::ID(name + 5), arResult, false, 0, BGSBtrDB::DBTraits::ArgsType(apNode, aiLevel, asCellX, asCellY))) == BSResource::ERR_PENDING ? BSResource_IEntryDB_QRequestQueuedCB_instance() : (void)0;
    if (err != BSResource::ERR_NONE && err != BSResource::ERR_PENDING)
        arResult = nullptr;
    return err;
}
}   // namespace ns_BGSBtrDB_Request

// @f4 0x1407b90e0  shared/distantterrain/BGSTerrainChunk.cpp:72
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSTerrainChunk_ctor {
#define NIPOINT3_SPECIAL_MEMBERS

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t BGSTerrainChunk_iChunkCount;

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

extern uint32_t S19_BGSTerrainChunk;
extern BSFixedString chunkname;
extern BSFixedString landname;
extern BSFixedString watername;
void atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname();
void atexit_BGSTerrainChunk_BGSTerrainChunk_landname();
void atexit_BGSTerrainChunk_BGSTerrainChunk_watername();


class NiNode;
class BSGeometry;
class BSMultiBoundNode;

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual NiNode* IsNiNode();
    virtual NiNode* IsSwitchNode();
    virtual NiNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
};

class NiTimeController;
class NiExtraDataContainer;
class NiObjectNET : public NiObject {
public:
    const BSFixedString& GetName() const { return m_kName; }

    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pkExtra;
};


class NiCollisionObject;
class NiAVObject : public NiObjectNET {
public:
    void SetLocalTranslate(const NiPoint3& arTranslate) { m_kLocal.m_Translate.x = arTranslate.x; m_kLocal.m_Translate.y = arTranslate.y; m_kLocal.m_Translate.z = arTranslate.z; }

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiTransform m_kPreviousWorld;
    float m_kWorldBound[4];
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    void* uiUserData;
    void* unk118;
};

class BSGeometry : public NiAVObject {
};

class NiNode : public NiAVObject {
public:
    uint32_t GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }

    void* m_kChildrenVtbl;
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize2;
    uint16_t m_usSize;
    uint16_t m_usGrowBy;
    void* unk138;
};

class BSMultiBoundNode : public NiNode {
public:
    void SetCullingMode(uint32_t auiMode) { uiCullingMode = auiMode; }

    BSMultiBound* spMultiBound;
    uint32_t uiCullingMode;
};

class NiStream {
public:
    NiObject* GetObjectAt(uint32_t auiIndex) const { return m_kTopObjects[auiIndex]; }

    virtual ~NiStream();
    void* unk008[107];
    NiObject** m_kTopObjects;
};

class BSStream : public NiStream {
};


struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

class BGSTerrainChunk {
public:
    BGSTerrainChunk(BGSTerrainNode* apNode, BSStream& arLoadedStream, int aiCellX, int aiCellY);

    BGSTerrainNode* pNode;
    NiPointer<BSGeometry> spLandMesh;
    NiPointer<BSMultiBoundNode> spWaterNode;
    NiPointer<BSMultiBoundNode> spNode;
    bool bDoneLoading;
    bool bAttached;
    bool bWaterAttached;
    bool bPrepared;
};

// src: PC_PDB_2019 0x1407b90e0
BGSTerrainChunk::BGSTerrainChunk(BGSTerrainNode* apNode, BSStream& arLoadedStream, int aiCellX, int aiCellY)
    : pNode(apNode), bDoneLoading(false), bAttached(false), bWaterAttached(false), bPrepared(false)
{
    ++BGSTerrainChunk_iChunkCount;
    MemoryContextScope scope(0x52);
    NiObject* pObject = arLoadedStream.GetObjectAt(0);
    // Q14: the three function-local statics (chunkname, landname, watername) written out by hand, because the shared
    // symbol map has no names for them or their guard yet
    if (!(S19_BGSTerrainChunk & 1)) {
        S19_BGSTerrainChunk |= 1;
        new (&chunkname) BSFixedString("chunk");
        atexit(atexit_BGSTerrainChunk_BGSTerrainChunk_chunkname);
    }
    if (!(S19_BGSTerrainChunk & 2)) {
        S19_BGSTerrainChunk |= 2;
        new (&landname) BSFixedString("land");
        atexit(atexit_BGSTerrainChunk_BGSTerrainChunk_landname);
    }
    if (!(S19_BGSTerrainChunk & 4)) {
        S19_BGSTerrainChunk |= 4;
        new (&watername) BSFixedString("water");
        atexit(atexit_BGSTerrainChunk_BGSTerrainChunk_watername);
    }
    if (pObject->IsNiNode()) {
        spNode = static_cast<BSMultiBoundNode*>(arLoadedStream.GetObjectAt(0));
        spNode->SetLocalTranslate(NiPoint3(static_cast<float>(aiCellX << 12), static_cast<float>(aiCellY << 12), 0.0f));
        spNode->SetCullingMode(1);
        if (spNode->GetName() == chunkname) {
            for (uint32_t i = 0; i < spNode->GetArrayCount(); ++i) {
                BSGeometry* pGeometry = spNode->GetAt(i)->IsGeometry();
                BSMultiBoundNode* pMultiBound = spNode->GetAt(i)->IsMultiBoundNode();
                const BSFixedString& name = pGeometry ? pGeometry->GetName() : pMultiBound->GetName();
                if (name == landname)
                    spLandMesh = pGeometry;
                else if (name == watername)
                    spWaterNode = pMultiBound;
            }
        }
    }
}
}   // namespace ns_BGSTerrainChunk_ctor
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1407b9e30  shared/distantterrain/BGSTerrainChunk.cpp:340
namespace ns_BGSTerrainChunk_QNoiseTexture {
// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (base)
class NiTexture : public NiObject
{
};


// src: PDB 1.10.155 (member, Get); the member is volatile as the PDB declares it
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

// src: PDB 1.10.155 (the texture database's traits, declared only)
namespace BSTextureDB
{
struct DBTraits;
}

namespace BSResource
{
// src: PDB 1.10.155 (enumerators)
enum ResourceState
{
    RS_NON_EXISTENT = 0,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000
};

// src: PDB 1.10.155 (the entry database and its traits' argument type, declared only)
template <class Traits>
class EntryDB;

template <class Traits, class Database>
struct EntryDBTraits
{
    struct CArgs;
};

// src: PDB 1.10.155 (members, QCtrl); a private stand-in until include/ has it
struct EntryBase
{
    unsigned int QCtrl() const { return Ctrl.Get(); }

    uint8_t unknown000[0xC];
    BSTAtomicValue<volatile unsigned int> Ctrl;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, QData); a private stand-in until include/ has it
template <class T, class Arguments>
class Entry : public EntryBase
{
public:
    const T& QData() const { return Data; }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

// src: PDB 1.10.155 (member, GetPtr, the arrow operator); a private stand-in until include/ has it
template <class EntryType, class Database>
class RHandleType
{
public:
    EntryType* GetPtr() const { return pEntry; }
    EntryType* operator->() const { return pEntry; }

    EntryType* pEntry;
};

// src: PDB 1.10.155 (QAvailable and its parameter): whether the handle's entry is loaded (available or being released)
template <class EntryType, class Database>
bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
{
    if (!arHandle.GetPtr())
        return false;
    unsigned int state = arHandle->QCtrl() & RS_MASK;
    return state == RS_AVAILABLE || state == RS_RELEASING;
}
}

// NoiseTextureHandle (src: PDB 1.10.155), the noise texture's resource handle: a file-static global the shared map does
// not name, read through its placeholder
extern BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    NoiseTextureHandle;

// src: PDB 1.10.155 (QNoiseTexture); a private stand-in until include/ has it
class BGSTerrainChunk
{
public:
    static NiTexture* QNoiseTexture();
};

// src: PC_PDB_2019 0x1407b9e30
// The noise texture once its resource is loaded, else none.
NiTexture* BGSTerrainChunk::QNoiseTexture()
{
    return BSResource::QAvailable(NoiseTextureHandle) ? NoiseTextureHandle->QData() : NiPointer<NiTexture>();
}
}   // namespace ns_BGSTerrainChunk_QNoiseTexture

// @f4 0x1407b9ef0  shared/distantterrain/BGSTerrainChunk.cpp:346
namespace ns_BGSTerrainChunk_QDetailNormalTexture {
// src: PDB 1.10.155 (base)
// src: PDB 1.10.155 (base)
class NiTexture : public NiObject
{
};


// src: PDB 1.10.155 (member, Get); the member is volatile as the PDB declares it
template <class T>
class BSTAtomicValue
{
public:
    T Get() const { return Value; }

    T Value;
};

// src: PDB 1.10.155 (the texture database's traits, declared only)
namespace BSTextureDB
{
struct DBTraits;
}

namespace BSResource
{
// src: PDB 1.10.155 (enumerators)
enum ResourceState
{
    RS_NON_EXISTENT = 0,
    RS_SEARCHING = 0x10000000,
    RS_LOADING = 0x20000000,
    RS_AVAILABLE = 0x30000000,
    RS_RELEASING = 0x40000000,
    RS_FAILED = 0x50000000,
    RS_NOT_SEEN = 0x60000000,
    RS_DESTROYING = 0x70000000,
    RS_MASK = 0x70000000
};

// src: PDB 1.10.155 (the entry database and its traits' argument type, declared only)
template <class Traits>
class EntryDB;

template <class Traits, class Database>
struct EntryDBTraits
{
    struct CArgs;
};

// src: PDB 1.10.155 (members, QCtrl); a private stand-in until include/ has it
struct EntryBase
{
    unsigned int QCtrl() const { return Ctrl.Get(); }

    uint8_t unknown000[0xC];
    BSTAtomicValue<volatile unsigned int> Ctrl;
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base, members, QData); a private stand-in until include/ has it
template <class T, class Arguments>
class Entry : public EntryBase
{
public:
    const T& QData() const { return Data; }

    Entry* pNext;
    T Data;
    unsigned int UserFlags;
};

// src: PDB 1.10.155 (member, GetPtr, the arrow operator); a private stand-in until include/ has it
template <class EntryType, class Database>
class RHandleType
{
public:
    EntryType* GetPtr() const { return pEntry; }
    EntryType* operator->() const { return pEntry; }

    EntryType* pEntry;
};

// src: PDB 1.10.155 (QAvailable and its parameter): whether the handle's entry is loaded (available or being released)
template <class EntryType, class Database>
bool QAvailable(const RHandleType<EntryType, Database>& arHandle)
{
    if (!arHandle.GetPtr())
        return false;
    unsigned int state = arHandle->QCtrl() & RS_MASK;
    return state == RS_AVAILABLE || state == RS_RELEASING;
}
}

// DetailNormalTextureHandle (src: PDB 1.10.155), the detail normal texture's resource handle: a file-static global the
// shared map does not name, read through its placeholder
extern BSResource::RHandleType<
    BSResource::Entry<NiPointer<NiTexture>,
                      BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    BSResource::EntryDB<BSTextureDB::DBTraits> >
    DetailNormalTextureHandle;

// src: PDB 1.10.155 (QDetailNormalTexture); a private stand-in until include/ has it
class BGSTerrainChunk
{
public:
    static NiTexture* QDetailNormalTexture();
};

// src: PC_PDB_2019 0x1407b9ef0
// The detail normal texture once its resource is loaded, else none.
NiTexture* BGSTerrainChunk::QDetailNormalTexture()
{
    return BSResource::QAvailable(DetailNormalTextureHandle) ? DetailNormalTextureHandle->QData() : NiPointer<NiTexture>();
}
}   // namespace ns_BGSTerrainChunk_QDetailNormalTexture

// @f4 0x1407bcc70  shared/distantterrain/BGSTerrainChunk.h:47
namespace ns_BGSBtrDB_DBTraits_ArgsType_dtor {
class NiTexture;
class BGSTerrainNode;


namespace BSTextureDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TextureEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TextureEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* pEntry = this->pEntry;
            if (pEntry) {
                DB* pDB = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEntry);
                }
            }
        }
    };
}

namespace BGSBtrDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            int32_t iCellX;
            int32_t iCellY;
            BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Diffuse;
            BSResource::RHandleType<TextureEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Normal;
            ~ArgsType();
        };
    };
}

// src: PC_PDB_2019 0x1407bcc70
BGSBtrDB::DBTraits::ArgsType::~ArgsType() {
}
}   // namespace ns_BGSBtrDB_DBTraits_ArgsType_dtor

// @f4 0x1407bdd20  bsresource/bsresourcestreamer.h:380
namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint8_t pad00[0x18];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern BSResource::StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk(void* queue);
extern void BSResource_Streamer_ScheduleRequest_BGSTerrainChunk(void* streamer, BSResource::StreamRequest* req);

namespace BSResource {

struct Streamer {
    StreamRequest* aTable[0x400];
    uint8_t padTable[0x8000];
    uint8_t kQueue[0x9400];
    LightLock kLock;
    uint8_t padLock[0x94];
    StreamRequest* pSentinel;
    uint32_t uiActiveCount;

    bool ConsumeToSchedule(StreamRequest** appDeadHead);
};

// Drains pending stream requests from the lockless queue and schedules active entries.
// src: PC_PDB_2019 0x1407bdd20
bool Streamer::ConsumeToSchedule(StreamRequest** appDeadHead) {
    AutoLightLock guard(kLock);
    bool bScheduled = false;

    for (StreamRequest* pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk(kQueue); pReq != 0; pReq = BSTLocklessQueue_PtrMultiProdCons_Next_BGSTerrainChunk(kQueue)) {
        _mm_mfence();
        Entry* pEntry = pReq->pEntry;
        if (pEntry) {
            uint32_t state = pEntry->uiState & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000 && state != 0x50000000) {
                BSResource_Streamer_ScheduleRequest_BGSTerrainChunk(this, pReq);
                uint32_t idx = (uint32_t)(((uintptr_t)pReq->pEntry >> 4) & 0x3ff);
                uint32_t slot = 0x400;
                uint32_t probes = 0x400;
                do {
                    if (probes == 0) {
                        break;
                    }
                    StreamRequest* cur = aTable[idx];
                    if (!cur || cur == pSentinel) {
                        slot = idx;
                    }
                    idx = (idx * 5 + 1) & 0x3ff;
                    --probes;
                } while (slot == 0x400);
                bScheduled = true;
                StreamRequest** ppSlot = &aTable[slot];
                pReq->ppSlot = ppSlot;
                *ppSlot = pReq;
                ++uiActiveCount;
                continue;
            }
        }
        pReq->pNextDead = *appDeadHead;
        *appDeadHead = pReq;
    }

    return bScheduled;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk

// @f4 0x1407be240  bsresource/BSResourceEntryDB.h:976
namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSBtrDB {
// src: PDB 1.10.155

class BSFixedString {
public:
    const char* data;
    BSFixedString();
    ~BSFixedString();
};

namespace BGSBtrDB {
struct DBTraits {
    struct ArgsType {
        uint64_t a[4];
        __forceinline ArgsType() { a[0]=0; a[1]=0; a[2]=0; a[3]=0; }
        ~ArgsType();
    };
};
}

namespace BSResource {
struct EntryBase {};

template <class DBTraitsT>
class EntryDB {};

template <class DBTraitsT, class EntryDBT>
struct EntryDBTraits {
    struct CArgs {
        BGSBtrDB::DBTraits::ArgsType userArgs;
        BSFixedString name;
    };
};

template <class DataT, class ArgsT>
class Entry : public EntryBase {};

template <class EntryT, class EntryDBT>
class RHandleType {};

template <class HandleT, unsigned int N>
class Streamer {
public:
    typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits>>::CArgs> EntryT;
    typedef EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits>>::CArgs ArgsT;
    EntryT* PopBestRequest(ArgsT& args);
};

template <class EntryT>
class EntryQueue {
public:
    uint8_t unk00[0x18];
    void Push(EntryT* pEntry);
};

class EntryDBBaseUtil {
public:
    enum TryFailAction {
        kAction0 = 0,
        kAction1 = 1
    };
    static TryFailAction TryFailEntryAction(EntryBase* pEntry);
};

template <class EntryT, unsigned int N>
struct EntryBucketQueue {
    EntryQueue<EntryT> buckets[N];
    volatile uint32_t uiStep;
    __forceinline void Push(EntryT* pEntry) {
        uint32_t s = uiStep + (N - 1U);
        buckets[static_cast<size_t>(s) & (N - 1U)].Push(pEntry);
    }
};

template <class TraitsT>
class EntryDBBase {
public:
    typedef Entry<BGSTerrainChunk*, typename TraitsT::CArgs> EntryT;
    uint8_t unk00[0x100];
    Streamer<RHandleType<EntryT, EntryDB<BGSBtrDB::DBTraits>>, 512> streamer;
    uint8_t unk101[79360 - 0x101];
    EntryBucketQueue<EntryT, 128> loadQueue;

    void EmptyLoadQueue();
};
}

template <>
void BSResource::EntryDBBase<BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits>>>::EmptyLoadQueue() {
    typedef EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits>>::CArgs ArgsT;
    ArgsT cargs;
    while (EntryT* entry = streamer.PopBestRequest(cargs)) {
        if (EntryDBBaseUtil::TryFailEntryAction(entry) == EntryDBBaseUtil::kAction1) {
            loadQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_EmptyLoadQueue_BGSBtrDB

// @f4 0x1407be420  bsresource/BSResourceEntryDB.h:768
namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSBtrDB {
class BSFixedString {
public:
    void* pData;
    BSFixedString();
    ~BSFixedString();
};

namespace BGSBtrDB {
    struct DBTraits {
        class ArgsType {
        public:
            BGSTerrainNode* pNode;
            void* pUnk08;
            void* pUnk10;
            void* pUnk18;
            ArgsType() : pNode(0), pUnk08(0), pUnk10(0), pUnk18(0) {}
            ~ArgsType();
        };
    };
}

namespace BSResource {
    struct EntryBase {};
    class IEntryDB;

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {
            typename D::ArgsType kArgs;
            BSFixedString strName;
        };
    };

    template <class T, class A> class Entry : public EntryBase {};

    struct EntryDBBaseUtil {
        enum TryFailAction { TFA_FAIL = 0, TFA_REQUEUE = 1 };
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> aQueues[N];
        uint32_t uiQueueIndex;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
    };

    template <class H, uint32_t N> class Streamer;

    template <class Traits> class EntryDBBase;
}

typedef BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> > BtrTraits;
typedef BSResource::Entry<BGSTerrainChunk*, BtrTraits::CArgs> BtrEntry;

namespace BSResource {
    template <> class Streamer<RHandleType<BtrEntry, EntryDB<BGSBtrDB::DBTraits> >, 512> {
    public:
        uint8_t unk000[0x13500];
        BtrEntry* PopMatchingEntry(const BtrEntry* apEntry, BtrTraits::CArgs& arArgs);
    };

    template <> class EntryDBBase<BtrTraits> : public EntryDBBaseUtil {
    public:
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        uint64_t unk58;
        uint64_t unk60;
        uint64_t unk68;
        uint64_t unk70;
        uint64_t unk78;
        uint8_t ECache[0x80];
        Streamer<RHandleType<BtrEntry, EntryDB<BGSBtrDB::DBTraits> >, 512> EStreamer;
        EntryBucketQueue<BtrEntry, 128> ReleaseQueue;
    protected:
        void ForceLoadEntry(BtrEntry* apEntry, IEntryDB& arIEntryDB);
    private:
        bool LoadEntryFromQueue(BtrEntry* apEntry, const BtrTraits::CArgs& arArgs, bool abFlag);
    };
}

// src: PC_PDB_2019 0x1407be420
void BSResource::EntryDBBase<BtrTraits>::ForceLoadEntry(BtrEntry* apEntry, IEntryDB& arIEntryDB) {
    BtrTraits::CArgs cargs;
    if (EStreamer.PopMatchingEntry(apEntry, cargs)) {
        LoadEntryFromQueue(apEntry, cargs, false);
    } else if (ForceWaitAction(apEntry, arIEntryDB) == TFA_REQUEUE) {
        // The ring slot before the current one; kept as add/and like the shipped code.
        const uint64_t& ruiPrev = ReleaseQueue.uiQueueIndex + 127;
        ReleaseQueue.aQueues[ruiPrev & 127].Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_ForceLoadEntry_BGSBtrDB

// @f4 0x1407be8c0  bsresource/BSResourceEntryDB.h:653
namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRef() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    ~BSTSmartPointer() {
        if (_p) {
            RefManager::Release(_p);
        }
    }
    T* operator->() const { return _p; }
    T* _p;
};

namespace BSResource {

class StreamBase {
public:
    virtual ~StreamBase();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual bool DoGetName(BSFixedString& arOut) const;

    uint32_t DecRef() {
        uint32_t cur = uiFlags;
        uint32_t prev;
        uint32_t next;
        do {
            prev = cur;
            next = cur - 0x1000;
            cur = static_cast<uint32_t>(_InterlockedCompareExchange(
                &uiFlags,
                static_cast<long>(next),
                static_cast<long>(prev)));
        } while (cur != prev);
        return next & 0xFFFFF000U;
    }

    uint32_t uiTotalSize;
    volatile long uiFlags;
};

class Stream : public StreamBase {};

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct EntryBase {
    ID NameID;
    volatile uint32_t Ctrl;
    BSTSmartPointer<Stream> pStream;
};

template <class DataT, class CArgsT>
class Entry : public EntryBase {
public:
    Entry* pNext;
    DataT Data;
    uint32_t UserFlags;
};

template <class EntryT>
struct EntryQueue {
    void Push(EntryT* apEntry);

    uint32_t Lock;
    EntryT* pHead;
    EntryT** ppTail;
};

template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;

    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};

struct EntryDBBaseUtil {
    enum LoadFromQueueAction : int32_t {
        kNone = 0,
        kRequeue = 1,
        kLoad = 2
    };

    LoadFromQueueAction LoadEntryFromQueueAction(
        const char* apName,
        EntryBase* apEntry,
        BSTSmartPointer<Stream>& aspStream,
        bool abAllowCancel);
    static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);

    void* pRootLocation;
    uint32_t ResourcePriorityBase;
    bool bAllowDeadLoadSkipping;
};

template <class Traits>
class EntryDB;

template <class UTraits, class DB>
struct EntryDBTraits {
    typedef UTraits UDBTraits;
    typedef typename UTraits::DataType DataType;

    struct CArgs {
        typename UTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};

}  // namespace BSResource


namespace BGSBtrDB {
struct DBTraits {
    typedef BGSTerrainChunk* DataType;
    class ArgsType {
    public:
        BGSTerrainNode* pNode;
        int32_t iCellX;
        int32_t iCellY;
        void* hDiffuse;
        void* hNormal;
    };
    static void Create(
        BSTSmartPointer<BSResource::Stream>& aspStream,
        const char* apName,
        const ArgsType& arArgs,
        DataType& arData);
};
}  // namespace BGSBtrDB

namespace BSResource {
template <class Traits>
struct EntryDBBase : public EntryDBBaseUtil, public Traits::UDBTraits {
    typedef Entry<typename Traits::DataType, typename Traits::CArgs> EntryType;

    __declspec(align(128)) uint64_t ECache[16];
    uint64_t EStreamer[9888];
    EntryBucketQueue<EntryType, 128> LoadQueue;

private:
    bool LoadEntryFromQueue(EntryType* apEntry, const typename Traits::CArgs& arArgs, bool abSkipIfBusy);
};
}  // namespace BSResource

// src: PC_PDB_2019 0x1407be8c0
template <>
bool BSResource::EntryDBBase<
    BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> > >::LoadEntryFromQueue(
    EntryType* apEntry,
    const BSResource::EntryDBTraits<BGSBtrDB::DBTraits, BSResource::EntryDB<BGSBtrDB::DBTraits> >::CArgs& arArgs,
    bool abSkipIfBusy) {
    BSTSmartPointer<Stream> pcurr;
    const char* pName = arArgs.NameText.QString();
    bool bLoaded = false;
    LoadFromQueueAction eAction = LoadEntryFromQueueAction(pName, apEntry, pcurr, abSkipIfBusy);
    if (eAction == kRequeue) {
        LoadQueue.Push(apEntry);
    } else if (eAction == kLoad) {
        BSFixedString streamName;
        if (!pName && pcurr->DoGetName(streamName)) {
            pName = streamName.QString();
        }
        BGSBtrDB::DBTraits::Create(pcurr, pName, arArgs.UserArgs, apEntry->Data);
        if (PostLoadEntryFromQueueAction(apEntry) == kRequeue) {
            LoadQueue.Push(apEntry);
        }
        bLoaded = true;
    }
    return bLoaded;
}
}   // namespace ns_BSResource_EntryDBBase_LoadEntryFromQueue_BGSBtrDB

// @f4 0x1407bec40  bsresource/bsresourcestreamer.h:598
namespace ns_BSResource_Streamer_PopBestRequest_BGSTerrainChunk {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;

    inline StreamRequest* GetRight() { return pRight; }
    inline StreamRequest* GetParent() { return (StreamRequest*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest* GetLeft() { return pLeft; }
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::Entry* BSResource_Streamer_AcquireEntry_BGSTerrainChunk(void* streamer, BSResource::StreamRequest* pReq, BSResource::CArgs* apArgs);
extern void BSTIntrusiveRBTree_Remove_BGSTerrainChunk(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(void* streamer, BSResource::StreamRequest*& arpDeadHead) throw();

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x13400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopBestRequest(CArgs* apArgs);
};

// Pops the highest-priority stream request from the streamer queue.
// src: PC_PDB_2019 0x1407bec40
Entry* Streamer::PopBestRequest(CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk(this, &pdead);
            if (pReq) {
                pResult = BSResource_Streamer_AcquireEntry_BGSTerrainChunk(this, pReq, arArgsResult);
                if (pReq == pBestNode) {
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSTerrainChunk(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopBestRequest_BGSTerrainChunk

// @f4 0x1407beff0  bsresource/bsresourcestreamer.h:626
namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainChunk {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint64_t pad08;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    uint64_t pad20;
    uintptr_t uParent;
    StreamRequest** ppSlot;
    Entry* pEntry;

    inline StreamRequest* GetRight() { return pRight; }
    inline StreamRequest* GetParent() { return (StreamRequest*)(uParent & ~uintptr_t(1)); }
    inline bool HasLeft() { return pLeft != 0; }
    inline StreamRequest* GetLeft() { return pLeft; }
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t raw[2];
};

} // namespace BSResource

extern bool BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::StreamRequest* BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk(void* streamer, BSResource::StreamRequest** appDeadHead) throw();
extern BSResource::Entry* BSResource_Streamer_AcquireEntry_BGSTerrainChunk(void* streamer, BSResource::StreamRequest* pReq, BSResource::CArgs* apArgs);
extern void BSTIntrusiveRBTree_Remove_BGSTerrainChunk(BSResource::StreamRequest* pReq);
extern void BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(void* streamer, BSResource::StreamRequest*& arpDeadHead) throw();

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x13400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopRequestIfSameOrBetter(uint32_t auiPriority, CArgs* apArgs);
};

// Pops the highest-priority stream request if its priority is at least as urgent as auiPriority.
// src: PC_PDB_2019 0x1407beff0
Entry* Streamer::PopRequestIfSameOrBetter(uint32_t aPriority, CArgs* arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;

    BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(this, &pdead);
    do {
        {
            AutoLightLock guard(kLock);
            StreamRequest* pReq = BSResource_Streamer_PruneHeadProcessed_BGSTerrainChunk(this, &pdead);
            if (pReq && (uint32_t)(pReq->uiKey >> 32) <= aPriority) {
                pResult = BSResource_Streamer_AcquireEntry_BGSTerrainChunk(this, pReq, arArgsResult);
                if (pReq == pBestNode) {
                    StreamRequest* cur = pReq;
                    StreamRequest* next = 0;
                    if (pReq->GetRight()) {
                        next = pReq->pRight;
                        while (next->HasLeft()) {
                            next = next->pLeft;
                        }
                    } else {
                        StreamRequest* parent = pReq->GetParent();
                        while (parent && !next) {
                            if (parent->pLeft == cur) {
                                next = parent;
                            } else {
                                cur = parent;
                                parent = cur->GetParent();
                            }
                        }
                    }
                    pBestNode = next;
                }
                BSTIntrusiveRBTree_Remove_BGSTerrainChunk(pReq);
                StreamRequest** ppSlot = pReq->ppSlot;
                *ppSlot = pSentinel;
                StreamRequest* oldHead = pdead;
                pReq->ppSlot = 0;
                --uiActiveCount;
                pdead = pReq;
                pReq->pRight = oldHead;
            }
        }
    } while (!pResult && BSResource_Streamer_ConsumeToSchedule_BGSTerrainChunk(this, &pdead));

    BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopRequestIfSameOrBetter_BGSTerrainChunk

// @f4 0x1407bf810  bsresource/bsresourcestreamer.h:298
namespace ns_BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

namespace BGSBtrDB { struct DBTraits { struct ArgsType { uint8_t unk00[0x20]; ~ArgsType(); }; }; }

namespace BSResource {
struct EntryBase { uint64_t unk00; };
struct EntryDBBaseUtil { static bool ReleaseEntryAction(EntryBase* apEntry); };
template <class T, class ArgsT> class Entry : public EntryBase { public: T data; };
template <class TraitsT> class EntryDB;
template <class TraitsT, class DBT> struct EntryDBTraits { struct CArgs {}; };
template <class EntryT> class EntryQueue { public: uint64_t unk00[3]; void Push(EntryT* apEntry); };
template <class EntryT, uint32_t BUCKETS>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[BUCKETS];
    volatile uint32_t uiStep;
    void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (BUCKETS - 1U);
        Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
    }
};
template <class EntryT, class DBT>
class RHandleType {
public:
    EntryT* pEntry;
    __forceinline ~RHandleType();
};
template <class HandleT, uint32_t M>
struct StreamerTraits {
    struct StreamRequest {
        uint8_t unk00[0x18];
        StreamRequest* pNext;
        uint8_t unk20[0x18];
        HandleT hEntry;
    };
};
typedef Entry<BGSTerrainChunk*, EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> >::CArgs> TargetEntry;
typedef RHandleType<TargetEntry, EntryDB<BGSBtrDB::DBTraits> > TargetHandle;
template <>
class EntryDB<BGSBtrDB::DBTraits> {
public:
    uint8_t unk00[0x13700];
    EntryBucketQueue<TargetEntry, 128> ReleaseQueue;
};
}

namespace BSTLocklessQueue {
template <class T, uint32_t M, uint32_t Z>
class PtrMultiProdCons {
public:
    uint8_t unk00[0x2200];
    void Add(T* apItem);
};
}

extern "C" BSResource::EntryDB<BGSBtrDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BGSBtrDB;

namespace BSResource {
template <class EntryT, class DBT>
__forceinline RHandleType<EntryT, DBT>::~RHandleType() {
    EntryT* p = pEntry;
    if (p) {
        DBT* db = BSTSingletonSDMBase_pinstanceS_BGSBtrDB;
        if (EntryDBBaseUtil::ReleaseEntryAction(p)) {
            db->ReleaseQueue.Push(p);
        }
    }
}

template <class HandleT, uint32_t M>
class Streamer {
public:
    typedef typename StreamerTraits<HandleT, M>::StreamRequest ReqT;
    struct RequestArgs {
        BGSBtrDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
    uint8_t unk00[0x2000];
    ReqT aRequests[M];
    uint8_t unkGap1[0x2200];
    BSTLocklessQueue::PtrMultiProdCons<ReqT, M * 2, 0> kFreeQueue;
    RequestArgs aArgs[M];

    __forceinline void ReleaseRequestImpl(ReqT* apReq) {
        BSResource::TargetHandle hTmp;
        hTmp.pEntry = apReq->hEntry.pEntry;
        apReq->hEntry.pEntry = 0;
        uint32_t uiIdx = static_cast<uint32_t>(apReq - aRequests);
        aArgs[uiIdx].~RequestArgs();
        kFreeQueue.Add(apReq);
    }

    void ReleaseRequestList(ReqT*& apHead);
};
}

// src: PC_PDB_2019 0x1407bf810
template <>
void BSResource::Streamer<BSResource::TargetHandle, 512>::ReleaseRequestList(
    BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest*& apHead)
{
    typedef BSResource::StreamerTraits<BSResource::TargetHandle, 512>::StreamRequest ReqT;
    ReqT* pCur = apHead;
    while (pCur) {
        ReqT* pNext = pCur->pNext;
        ReleaseRequestImpl(pCur);
        pCur = pNext;
    }
    apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ReleaseRequestList_BGSTerrainChunk

// @f4 0x1407c0010  bsresource/bsresourcestreamer.h:460
namespace ns_BSResource_Streamer_Request_BGSTerrainChunk {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    BSStringPool::Entry* pData;
};


namespace BGSBtrDB {
    struct DBTraits {
        // Field names are guesses; the layout comes from the copy in the request function.
        // The copy hands the two pointers over and clears them in the source.
        struct ArgsType {
            ArgsType(const ArgsType& arOther) : uiUnknown00(arOther.uiUnknown00), uiUnknown08(arOther.uiUnknown08), uiUnknown0C(arOther.uiUnknown0C)
            {
                void* p10 = arOther.pUnknown10;
                arOther.pUnknown10 = 0;
                pUnknown10 = p10;
                void* p18 = arOther.pUnknown18;
                arOther.pUnknown18 = 0;
                pUnknown18 = p18;
            }

            unsigned long long uiUnknown00;   // meaning unknown
            unsigned int uiUnknown08;         // meaning unknown
            unsigned int uiUnknown0C;         // meaning unknown
            mutable void* pUnknown10;         // meaning unknown
            mutable void* pUnknown18;         // meaning unknown
        };
    };
}

class StreamBase {
public:
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual unsigned long long GetSize();     // guess
};

namespace BSResource {
    template<class Traits> class EntryDB;
    template<class Value, class Args> class Entry;

    template<class Traits, class DB> struct EntryDBTraits {
        struct CArgs {
            CArgs() {}
            CArgs(const CArgs& arOther) : Args(arOther.Args), Name(arOther.Name) {}

            typename Traits::ArgsType Args;
            BSFixedString Name;
        };
    };

    typedef EntryDBTraits<BGSBtrDB::DBTraits, EntryDB<BGSBtrDB::DBTraits> > BtrTraits;

    template<class Value>
    class Entry<Value, BtrTraits::CArgs> {
    public:
        Value pValue;                      // meaning unknown
        unsigned long long uiUnknown08;    // meaning unknown
        StreamBase* pStream;
    };

    template<class EntryType, class DB> class RHandleType {};
}

namespace BSResource {
    template<class Handle, unsigned int N> struct StreamerTraits {
        struct __declspec(align(64)) StreamRequest {
            long long iUnknown00;             // meaning unknown
            long long iUnknown08;             // meaning unknown
            unsigned long long uiUnknown10;   // meaning unknown
            unsigned long long uiUnknown18;   // meaning unknown
            unsigned long long uiUnknown20;   // meaning unknown
            unsigned long long uiUnknown28;   // meaning unknown
            unsigned long long uiUnknown30;   // meaning unknown
            void* pEntry;
        };
    };

    template<class Handle, unsigned int N> class Streamer;
}

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        T* apTable[N];
        __declspec(align(128)) unsigned int uiUnknown0;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown1;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown2;   // meaning unknown
        __declspec(align(128)) unsigned int uiUnknown3;   // meaning unknown

        T* Next();
        void Add(T* apItem);
    };

    template<class Ptr, class T, unsigned int N, unsigned int M> class ObjQueueBase {
    public:
        T aEntries[N];
        Ptr kFree;
        Ptr kUsed;
    };

    template<class T, unsigned int N, unsigned int M>
    class ObjMultiProdCons : public ObjQueueBase<PtrMultiProdCons<T, 2 * N, M>, T, N, M> {};
}

namespace BSResource {
    typedef RHandleType<Entry<BGSTerrainChunk*, BtrTraits::CArgs>, EntryDB<BGSBtrDB::DBTraits> > TerrainHandle;

    template<>
    class __declspec(align(128)) Streamer<TerrainHandle, 512> {
    public:
        typedef StreamerTraits<TerrainHandle, 512>::StreamRequest StreamRequest;
        typedef BtrTraits::CArgs CArgs;

        bool Request(Entry<BGSTerrainChunk*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs);

        StreamRequest* pTableA[1024];
        BSTLocklessQueue::ObjMultiProdCons<StreamRequest, 512, 0> Queue;
        CArgs CArgsA[512];
        unsigned int SchedProtect;
        StreamRequest RescheduleSearchRequest;
        long IDGen;
    };
}

// src: PC_PDB_2019 0x1407c0010
bool BSResource::Streamer<BSResource::TerrainHandle, 512>::Request(Entry<BGSTerrainChunk*, CArgs>* apEntry, unsigned int aPriority, const CArgs& arArgs)
{
    StreamRequest* pRequest = Queue.kUsed.Next();
    bool bResult = false;
    if (pRequest) {
        new (&CArgsA[static_cast<unsigned int>(pRequest - Queue.aEntries)]) CArgs(arArgs);

        unsigned int uiID = _InterlockedIncrement(&IDGen);
        unsigned long long uiSize = apEntry->pStream ? apEntry->pStream->GetSize() : 0;

        pRequest->pEntry = apEntry;
        pRequest->uiUnknown30 = 0;
        pRequest->iUnknown00 = (static_cast<unsigned long long>(aPriority) << 32) | (uiSize >> 32);
        pRequest->iUnknown08 = (uiSize << 32) | uiID;
        Queue.kFree.Add(pRequest);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSResource_Streamer_Request_BGSTerrainChunk
