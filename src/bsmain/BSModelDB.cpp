// Functions of bsmain/BSModelDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <type_traits>
#include <atomic>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include "shared/BSTAtomicValue.h"
#include "shared/Bucket.h"
#include "shared/Ctrl.h"
#include "shared/Group.h"
#include "shared/ManagedObject.h"
#include "shared/VolInt.h"
#include "NiPointer.h"
#include "types/NiNode.h"
#include "enums/BSContainer.h"
#include "enums/BSResource.h"

// @f4 0x141c8d6b0  bsmain/BSModelDB.cpp:41
namespace ns_BSModelDB_NameContext_ctor {
extern "C" {
    void* BSResource_PrepareName(void* param1, uint32_t param2, const char* param3, const char* param4);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    void* unk_field_33;
    uint64_t unk_field_34;
};

TargetObject* BSModelDB_NameContext_ctor(TargetObject* self, void* apNameText) {
    const char* mesh_path = "meshes\\";
    void* result = BSResource_PrepareName(self, 0x104, (const char*)apNameText, mesh_path);
    (self)->unk_field_33 = result;
    return self;
}
}   // namespace ns_BSModelDB_NameContext_ctor

// @f4 0x141c8d6f0  bsmain/BSModelDB.cpp:43
// Does nothing (an empty override or callback).
void BSModelDB_NameContext_dtor()
{
}

// @f4 0x141c8dbf0  bsmain/BSModelDB.cpp:260
class Counted {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    volatile long refCount;  // 08
};

// src: reasoned; releases the held reference (a smart-pointer reset). Name unknown.
void BSModelDB_DBTraits_Destroy(Counted** pointer)
{
    Counted* object = *pointer;
    if (object) {
        *pointer = 0;
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }
}

// @f4 0x141c8dc20  bsmain/BSModelDB.cpp:255
namespace ns_BSModelDB_DBTraits_IsReleasable {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

extern __declspec(thread) unsigned char BSModelDB_bForceRelease;

bool BSModelDB_DBTraits_IsReleasable(void* apArg1, Object* arspNode)
{
    if ((BSModelDB_bForceRelease == 0 && arspNode->m0 != 0) && arspNode->m0->m8 != 1)
    {
        return false;
    }
    return true;
}
}   // namespace ns_BSModelDB_DBTraits_IsReleasable

// @f4 0x141c8dc60  bsmain/BSModelDB.cpp:108
namespace ns_BSModelDB_BSModelProcessor_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS;
extern void* BSModelDB_BSModelProcessor_vftable[];

void BSModelDB_BSModelProcessor_dtor(Object* apThis)
{
	apThis->pVtable = BSModelDB_BSModelProcessor_vftable;
	BSTSingletonExplicit_BSModelDB_BSModelProcessor_QinstancePtr_pInstanceS = 0;
}
}   // namespace ns_BSModelDB_BSModelProcessor_dtor

// @f4 0x141c8dc80  bsmain/BSModelDB.cpp:115
struct Arg4;

struct Arg4
{
	unsigned int u0;
};

Arg4* BSModelDB_BSModelProcessor_PostCreate(void*, void*, void*, void*, Arg4* apArg4)
{
	apArg4->u0 = 0;
	return apArg4;
}

// @f4 0x141c8dca0  bsmain/BSModelDB.cpp:283
namespace ns_BSModelDB_InitSDM {
extern "C" void BSResource_GetLocationRoot(void* self, int32_t value);
extern "C" void* BSResource_EntryDB_BSModelDB_DBTraits_ctor(void* self);
extern "C" void BSResource_RegisterDBForExtension(uint32_t value, void* ptr);

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern "C" uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSModelDB;
extern "C" uint32_t BSModelDB_InitSDM_data;

extern "C" void BSModelDB_InitSDM()
{
    uint64_t proot;
    BSResource_GetLocationRoot(&proot, 0);
    void* ptr = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    if (ptr == nullptr) {
        ptr = BSResource_EntryDB_BSModelDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BSModelDB);
        BSTSingletonSDMBase_pinstanceS_BSModelDB = ptr;
    }
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x100) = proot;
    BSResource_RegisterDBForExtension(BSModelDB_InitSDM_data, BSTSingletonSDMBase_pinstanceS_BSModelDB);
}
}   // namespace ns_BSModelDB_InitSDM

// @f4 0x141c8dd00  bsmain/BSModelDB.cpp:293
namespace ns_BSModelDB_KillSDM {
class NiNode;


namespace BSResource
{
    class IEntryDB
    {
    public:
        virtual ~IEntryDB();
        virtual void Shutdown();
    };

    struct EntryBase
    {
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    bool UnregisterDBExtension(unsigned int auiExt, IEntryDB*& arpDB);

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    };

    template <class TEntry>
    class EntryQueue
    {
    public:
        unsigned char pad00[0x18];
        void Push(TEntry* apEntry);
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class TTraits>
    class EntryDB;

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;

        RHandleType() : pEntry(0) {}
        inline ~RHandleType();
    };
}

namespace BSModelDB
{
    struct DBTraits {};

    typedef BSResource::EntryDB<DBTraits> ModelDBType;
    typedef BSResource::EntryDBTraits<DBTraits, ModelDBType> ModelDBTraits;
    typedef BSResource::Entry<NiPointer<NiNode>, ModelDBTraits::CArgs> ModelEntry;
    typedef BSResource::RHandleType<ModelEntry, ModelDBType> ModelHandle;

    void KillSDM();
}

extern "C" void BSResource_EntryBucketQueue_Process_lambda_5ed23046(void* apBucketQueue, void** appBase);
extern "C" void BSResource_REntryCache_ForEach_lambda_cdbd77e4(void* apCache, void* apVisitor);

namespace BSResource
{
    struct EntryDBBaseImpl
    {
        unsigned char pad00[0x80];
        unsigned char Cache[0x88580];
        EntryQueue<BSModelDB::ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;
    };

    template <>
    class EntryDB<BSModelDB::DBTraits> : public IEntryDB
    {
    public:
        unsigned char pad08[0xF8];
        EntryDBBaseImpl Base;
    };
}

extern unsigned int BSModelDB_InitSDM_data;
extern BSModelDB::ModelDBType* BSTSingletonSDMBase_pinstanceS_BSModelDB;
extern __declspec(thread) bool BSModelDB_bForceRelease;

template <>
inline BSResource::RHandleType<BSModelDB::ModelEntry, BSModelDB::ModelDBType>::~RHandleType()
{
    BSModelDB::ModelEntry* p = pEntry;
    if (p)
    {
        BSModelDB::ModelDBType* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(p))
        {
            unsigned int uiPrev = pDB->Base.uiQueueIndex;
            // Q14: prevent MSVC from folding (uiQueueIndex - 1) & 511 into dec; and
            for (int i = 0; i < 1; ++i)
                uiPrev += 511;
            pDB->Base.aQueues[uiPrev & 511].Push(p);
        }
    }
}

struct BoolWrap { bool v; };
struct ClearCacheVisitor
{
    BoolWrap& rbFound;
    BSModelDB::ModelHandle& rHandle;
    ClearCacheVisitor(BoolWrap& a, BSModelDB::ModelHandle& b) : rbFound(a), rHandle(b) {}
};

// src: PC_PDB_2019 0x141c8dd00
void BSModelDB::KillSDM()
{
    BSResource::IEntryDB* pDB;
    BSResource::UnregisterDBExtension(BSModelDB_InitSDM_data, pDB);
    BSTSingletonSDMBase_pinstanceS_BSModelDB->Shutdown();

    {
        BSModelDB_bForceRelease = true;
        BSResource::EntryDBBaseImpl* pBase = &BSTSingletonSDMBase_pinstanceS_BSModelDB->Base;
        BSResource::EntryQueue<ModelEntry>* pQueues = pBase->aQueues;
        for (int i = 0; i < 512; ++i)
            BSResource_EntryBucketQueue_Process_lambda_5ed23046(pQueues, reinterpret_cast<void**>(&pBase));
        BSModelDB_bForceRelease = false;

        BoolWrap bFound = {};
        ModelHandle hEntry;
        ClearCacheVisitor visitor(bFound, hEntry);
        BSResource_REntryCache_ForEach_lambda_cdbd77e4(BSTSingletonSDMBase_pinstanceS_BSModelDB->Base.Cache, &visitor);
    }

    if (BSTSingletonSDMBase_pinstanceS_BSModelDB)
    {
        BSTSingletonSDMBase_pinstanceS_BSModelDB->~EntryDB();
        BSTSingletonSDMBase_pinstanceS_BSModelDB = 0;
    }
}
}   // namespace ns_BSModelDB_KillSDM

// @f4 0x141c8de20  bsmain/BSModelDB.cpp:360
namespace ns_BSModelDB_Request {
// src: PC_PDB_2019
class NiNode;
template <class T>
class NiPointer;

enum ENUM_LOD_MULT : int;

namespace BSModelDB
{
    // src: PC_PDB_2019
    struct DBTraits
    {
        struct ArgsType
        {
            ENUM_LOD_MULT eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    // src: PC_PDB_2019 type; reasoned names for values
    enum ErrorCode
    {
        kSuccess = 0,
        kNotExist = 1,
        kBusy = 6
    };

    // src: PC_PDB_2019 type; reasoned names for the hashed path components
    struct ID
    {
        explicit ID(const char* name);

        unsigned int file;
        unsigned int extension;
        unsigned int directory;
    };

    // src: PC_PDB_2019
    const char* PrepareName(char* buffer, unsigned int capacity, const char* name, const char* prefix);

    // src: reasoned from the prepared name and its backing storage
    struct NameContext
    {
        char buffer[260];
        const char* name;
    };

    // src: PC_PDB_2019
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class CreationArgs>
    class Entry;

    template <class EntryType, class Database>
    class RHandleType
    {
    public:
        EntryType* pEntry;
    };

    typedef EntryDB<BSModelDB::DBTraits> ModelDatabase;
    typedef EntryDBTraits<BSModelDB::DBTraits, ModelDatabase> ModelEntryTraits;
    typedef Entry<NiPointer<NiNode>, ModelEntryTraits::CArgs> ModelEntry;
    typedef RHandleType<ModelEntry, ModelDatabase> ModelHandle;

}

namespace BSModelDB
{
    BSResource::ErrorCode Request(const char* apNameText, BSResource::ModelHandle& arResult,
                                  const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}

namespace BSResource
{
    // src: PC_PDB_2019
    template <class Traits>
    class EntryDBBase
    {
        ErrorCode Request(const char* name, const ID& id, ModelHandle& result, bool useName,
                          unsigned int priority, const BSModelDB::DBTraits::ArgsType& args);

        friend ErrorCode BSModelDB::Request(const char*, ModelHandle&, const BSModelDB::DBTraits::ArgsType&,
                                            unsigned int);
    };

    // src: reasoned layout of the opaque state preceding the request database
    struct __declspec(align(256)) EntryDBState
    {
    };

    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        EntryDBState state;
        // src: reasoned from the request interface within the singleton
        EntryDBBase<ModelEntryTraits> requests;
    };
}

extern BSResource::ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// src: reasoned name use flag
extern bool BSModelDB_bCreateIfNotExist;
// src: reasoned notification callback
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

namespace BSModelDB
{
    // src: PC_PDB_2019
    void Prepare(BSResource::ModelHandle& result, const DBTraits::ArgsType& args);

    // src: PC_PDB_2019 0x141c8de20
    BSResource::ErrorCode Request(const char* apNameText, BSResource::ModelHandle& arResult,
                                  const DBTraits::ArgsType& arArgs, unsigned int auiPriority)
    {
        BSResource::ErrorCode result = BSResource::kNotExist;
        if (apNameText && *apNameText)
        {
            BSResource::NameContext ctx;
            ctx.name = BSResource::PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
            BSResource::ID id(ctx.name);

            const bool useName = BSModelDB_bCreateIfNotExist;
            if (useName)
            {
                // Q14: Fetch the singleton before constructing the name-based ID.
                BSResource::ModelDatabase* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                const char* name = ctx.name;
                result = database->requests.Request(name, BSResource::ID(name), arResult, useName, auiPriority, arArgs);
                // Q14: Compare the request status with the representation of the busy code.
                const BSResource::ErrorCode busy = BSResource::kBusy;
                if (memcmp(&result, &busy, sizeof(result)) == 0)
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
            }
            else
            {
                result = BSTSingletonSDMBase_pinstanceS_BSModelDB->requests.Request(nullptr, id, arResult, useName, auiPriority, arArgs);
                // Q14: Compare the request status with the representation of the busy code.
                const BSResource::ErrorCode busy = BSResource::kBusy;
                if (memcmp(&result, &busy, sizeof(result)) == 0)
                    BSResource_IEntryDB_QRequestQueuedCB_instance();
            }
        }

        if (result == BSResource::kSuccess)
            Prepare(arResult, arArgs);

        return result;
    }
}
}   // namespace ns_BSModelDB_Request

// @f4 0x141c8e0c0  bsmain/BSModelDB.cpp:473
namespace ns_BSModelDB_Demand {


namespace BSModelDB
{
    struct DBTraits
    {
        struct ArgsType
        {
            unsigned int eLODFadeMult;
            unsigned int uiLoadLevel;
            bool bPrepareAfterLoad : 1;
            bool bFaceGenModel : 1;
            bool bUseErrorMarker : 1;
            bool bPerformProcess : 1;
            bool bCreateFadeNode : 1;
            bool bLoadTextures : 1;
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        EC_NONE = 0
    };

    struct EntryBase
    {
        unsigned long long unk00;
        unsigned long long unk08;
        unsigned long long unk10;
        unsigned long long unk18;
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class D>
    class EntryDB;

    template <class D, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class A>
    class Entry : public EntryBase
    {
    public:
        T Result;
    };

    template <class T, class DB>
    class RHandleType
    {
    public:
        T* pEntry;
    };

    template <class T>
    class EntryQueue
    {
    public:
        void* pHead;
        void* pTail;
        unsigned int uiCount;
        unsigned int uiPad;

        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<
    NiPointer<NiNode>,
    BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs
> ModelEntry;

typedef BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > ModelHandle;

namespace BSResource
{
    template <>
    class EntryDB<BSModelDB::DBTraits>
    {
    public:
        struct Pad64 { unsigned long long q0, q1, q2, q3, q4, q5, q6, q7; };
        struct Pad512 { Pad64 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad4K { Pad512 b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad32K { Pad4K b0, b1, b2, b3, b4, b5, b6, b7; };
        struct Pad256K { Pad32K b0, b1, b2, b3, b4, b5, b6, b7; };

        Pad256K p00000;
        Pad256K p40000;
        Pad32K p80000;
        Pad512 p88000;
        Pad512 p88200;
        Pad512 p88400;
        Pad64 p88600;
        Pad64 p88640;
        Pad64 p88680;
        Pad64 p886c0;
        EntryQueue<ModelEntry> aQueues[512];
        unsigned int uiQueueIndex;

        void QueueRelease(ModelEntry* apEntry)
        {
            const unsigned long long& uiPrev = uiQueueIndex + 511;  // Q14: preserves add ecx, 0x1ff instead of dec eax
            aQueues[uiPrev & 511].Push(apEntry);
        }
    };
}

extern BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSModelDB
{
    BSResource::ErrorCode Demand(const char* apNameText, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs);

    // src: PC_PDB_2019 0x141c8e0c0
    BSResource::ErrorCode Demand(const char* apNameText, NiPointer<NiNode>& arResult, const DBTraits::ArgsType& arArgs)
    {
        ModelHandle handle;
        handle.pEntry = 0;
        BSResource::ErrorCode eResult = Demand(apNameText, handle, arArgs);
        if (eResult == BSResource::EC_NONE)
        {
            arResult = handle.pEntry->Result;
        }
        else
        {
            arResult = 0;
        }
        if (handle.pEntry)
        {
            BSResource::EntryDB<DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(handle.pEntry))
            {
                pDB->QueueRelease(handle.pEntry);
            }
        }
        return eResult;
    }
}
}   // namespace ns_BSModelDB_Demand

// @f4 0x141c8e190  bsmain/BSModelDB.cpp:492
namespace ns_BSModelDB_GetCached {
namespace BSResource
{
    struct ID
    {
        ID(const char* apName);
        uint32_t file;
        uint32_t ext;
        uint32_t dir;
    };

    struct Entry;

    class RHandleType
    {
    public:
        Entry* pEntry;
    };

    const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apPrefix);
}

struct EntryCache
{
    char data[1];
};

BSResource::Entry* BSResource_REntryCache_AcquireIfAvail_NiNode(EntryCache* cache, const BSResource::ID& arID);
BSResource::RHandleType* BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(BSResource::RHandleType* handle, BSResource::Entry* apEntry);

struct LocalEntryDB
{
    char pad00[0x180];
    EntryCache cache;     // 0x180
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;     // BSResource::EntryDB<BSModelDB::DBTraits>::pinstance

struct Ctx
{
    char buffer[0x104];
    const char* pcName;
};

bool BSModelDB_GetCached(const char* apNameText, BSResource::RHandleType& arResult)
{
    if (apNameText && *apNameText)
    {
        Ctx ctx;
        ctx.pcName = BSResource::PrepareName(ctx.buffer, sizeof(ctx.buffer), apNameText, "meshes\\");
        LocalEntryDB* db = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        BSResource::Entry* entry = BSResource_REntryCache_AcquireIfAvail_NiNode(&db->cache, BSResource::ID(ctx.pcName));
        bool found = entry != 0;
        if (arResult.pEntry == entry)
            BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&arResult, 0);
        BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(&arResult, entry);
        return found;
    }
    return false;
}
}   // namespace ns_BSModelDB_GetCached

// @f4 0x141c8e310  bsmain/BSModelDB.cpp:520
namespace ns_BSModelDB_AddModel {
namespace BSResource {
struct EntryBase;
class EntryDBBaseUtil;
}
namespace BSResource { char const * PrepareName(char *, unsigned int, char const *, char const *); }
void BSModelDB_AddModel(const char* a1,uint8_t *a2, uint8_t *a3);
namespace BSResource {
class EntryDBBaseUtil {
public:
    static void PostDemandEntryAction(BSResource::EntryBase *);
};
}

extern int64_t BSTSingletonSDMBase_pinstanceS_BSModelDB;
uint8_t * BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(uint8_t *, uint8_t *);

uint64_t BSResource_ID_ctor_char_BSResourceID(uint8_t *, char *);

uint8_t * BSResource_REntryCache_AcquireFresh_NiNode(uint8_t *, uint8_t *);

inline uint32_t decref_21(int64_t * v1, int64_t * v2, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*v1);
    if (count == 0) {
        (*(void (**)(int64_t *, int64_t *))(*v2 + 8))(v2,v3);
    }
    return count;
}

void BSModelDB_AddModel(const char* apNameText,uint8_t *arModel, uint8_t *arResult)
{
    int64_t *v1;
    int64_t *v2;
    int64_t *v3;
    uint8_t *niNode;
    uint8_t NameID[16];
    struct { char f0 [264]; char *f1; } ctx;

    if ((apNameText != (char *)0x0) && (*apNameText != '\0')) {
        ctx.f1 = ((char *)(BSResource::PrepareName(ctx.f0, 0x104, (char const *)(apNameText), (char const *)("meshes\\"))));
        BSResource_ID_ctor_char_BSResourceID(NameID,ctx.f1);
        niNode = BSResource_REntryCache_AcquireFresh_NiNode((uint8_t *)(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x180),NameID);
        BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arResult,niNode);
        v2 = *(int64_t **)(niNode + 0x20);
        v3 = *(int64_t **)arModel;
        if (v2 != v3) {
            if (v3 != (int64_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v3 + 1));
            }
            *(int64_t **)(niNode + 0x20) = v3;
            if (v2 != (int64_t *)0x0) {
                v1 = v2 + 1;
                decref_21(v1, v2, v3);
            }
        }
        BSResource::EntryDBBaseUtil::PostDemandEntryAction((BSResource::EntryBase *)(niNode));
    }
    return;
}
}   // namespace ns_BSModelDB_AddModel

// @f4 0x141c8e3f0  bsmain/BSModelDB.cpp:533
namespace ns_BSModelDB_OutputCache {
extern unsigned char BSTSingletonSDMBase_pinstanceS_BSModelDB[];
void BSResource_EntryQueue_Push_NiNode(__int64, __int64);
void BSResource_REntryCache_ForEach_lambda_bfaa8ed0(__int64, __int64);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(__int64);

void BSModelDB_OutputCache(__int64 apStream, unsigned int auiMinReferences)
{
    struct { __int64 q[52]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v_lh0;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1029;
    unsigned int v1038;
    __int64 v1039;
    unsigned int v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 t6;
    __int64 t7;
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)((__int64)(apStream));
    v1004 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BSModelDB));
    v1005 = (__int64)((__int64)&lframe + (__int64)16);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1005);
    *(int*)((char*)((__int64)&lframe) + 412) = (int)((unsigned int)(auiMinReferences));
    v1006 = (__int64)((__int64)&v_lh0);
    v1007 = (__int64)((__int64)&lframe);
    v1008 = (__int64)(v1004 + (__int64)384);
    v_lh0 = (__int64)((__int64)0);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1006);
    {
        __int64& v1008_in1 = v1008;
        __int64& v1007_in1 = v1007;
        __int64& v1022_in1 = v1022;
        __int64& v_lh0_in1 = v_lh0;
        __int64& v1023_in1 = v1023;
        __int64& v1024_in1 = v1024;
        unsigned char& v1029_in1 = v1029;
        unsigned int& v1038_in1 = v1038;
        __int64& v1039_in1 = v1039;
        unsigned int& v1040_in1 = v1040;
        __int64& v1041_in1 = v1041;
        __int64& t6_in1 = t6;
        __int64& v1042_in1 = v1042;
        __int64& v1043_in1 = v1043;
        __int64& t7_in1 = t7;
        __int64& v1044_in1 = v1044;
        BSResource_REntryCache_ForEach_lambda_bfaa8ed0((__int64)(v1008_in1), (__int64)(v1007_in1));
        v1022_in1 = (__int64)(v_lh0_in1);
        if (v1022_in1 != (__int64)0) {
            v1023_in1 = (__int64)(v1022_in1);
            v1024_in1 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_BSModelDB));
            v1029_in1 = (unsigned char)BSResource_EntryDBBaseUtil_ReleaseEntryAction((__int64)(v1023_in1));
            if (v1029_in1 != (unsigned char)0) {
                v1038_in1 = (unsigned int)(*(int*)((char*)(v1024_in1) + 571136));
                v1039_in1 = (__int64)(v1022_in1);
                v1040_in1 = (int)(v1038_in1 + (unsigned int)511);
                v1041_in1 = (unsigned int)(v1040_in1 & (unsigned int)511);
                t6_in1 = (__int64)(v1041_in1 << (int)1);
                v1042_in1 = (__int64)(v1041_in1 + t6_in1);
                v1043_in1 = (__int64)(v1042_in1 + (__int64)69856);
                t7_in1 = (__int64)(v1043_in1 << (int)3);
                v1044_in1 = (__int64)(v1024_in1 + t7_in1);
                BSResource_EntryQueue_Push_NiNode((__int64)(v1044_in1), (__int64)(v1039_in1));
            }
        }
    }
    return;
}
}   // namespace ns_BSModelDB_OutputCache

// @f4 0x141c8e4a0  bsmain/BSModelDB.cpp:539
namespace ns_BSModelDB_QueuedHandles_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSModelDB::QueuedHandles
extern void* BSModelDB_QueuedHandles_vftable_QueuedFile[];
extern void* BSModelDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSModelDB_48(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSModelDB_48(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSModelDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSModelDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSModelDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

void BSModelDB_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace ns_BSModelDB_QueuedHandles_dtor

// @f4 0x141c8ea70  bsmain/BSModelDB.cpp:595
namespace ns_BSModelDB_QueuedHandles_AddRequestList {
struct PathNode
{
    const char* path;
    PathNode* next;
};

struct PathResolver;
struct ResolveContext;

void BSModelDB_QueuedHandles_AddRequest(PathResolver* resolver, const char* path, ResolveContext* context);

void BSModelDB_QueuedHandles_AddRequestList(PathResolver* resolver, const PathNode* arModelList, const char* apBasePath,
                  ResolveContext* arArgs)
{
    if (arModelList)
    {
        char pfullName[260];
        do
        {
            const char* path = arModelList->path;
            if (path)
            {
                if (apBasePath)
                {
                    strcpy_s(pfullName, sizeof(pfullName), apBasePath);
                    strcat_s(pfullName, sizeof(pfullName), path);
                    path = pfullName;
                }
                BSModelDB_QueuedHandles_AddRequest(resolver, path, arArgs);
            }
            arModelList = arModelList->next;
        } while (arModelList);
    }
}
}   // namespace ns_BSModelDB_QueuedHandles_AddRequestList

// @f4 0x141c8eb20  bsmain/BSModelDB.cpp:621
class QueuedActor;

void BSModelDB_QueuedHandles_OnErrorImpl(QueuedActor*)
{
}

// @f4 0x141c8eb30  bsmain/BSModelDB.cpp:628
struct ModelAnimationHandles {
    char base[0x78];
    unsigned int pendingRequests;
};

extern void BSQueuedResourceCollection_ProcessBusyHandles_lambda_01b159ed(ModelAnimationHandles*, unsigned int*);

bool BSModelDB_QueuedHandles_TryCompleteTask(ModelAnimationHandles* handles)
{
    unsigned int previousState;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_01b159ed(handles, &previousState);
    handles->pendingRequests = 0;
    return true;
}

// @f4 0x141c8eb60  bsmain/BSModelDB.cpp:100
// Always false (a trivial override).
bool BSModelDB_RegisterErrorStream()
{
    return false;
}

// @f4 0x141c8eb70  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSModelDB_lambda_cd7f0ba8_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x141c8eb90  bsmain/BSModelDB.h:365
namespace ns_BSModelDB_lambda_cd7f0ba8_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

extern "C" bool BSModelDB_lambda_cd7f0ba8_operator_call(void** self, void** arEntry)
{
    void* a = *self;
    void* fn = &BSTSmartPointerPrivate_IfHelperDummy;
    void* r8 = (*reinterpret_cast<void**>(a) == nullptr) ? nullptr : fn;
    void* r9 = (*arEntry == nullptr) ? nullptr : fn;
    if (r9 == r8) {
        void** slot = reinterpret_cast<void**>(self[1]);
        *slot = arEntry;
    }
    void** slot2 = reinterpret_cast<void**>(self[1]);
    return *slot2 == nullptr;
}
}   // namespace ns_BSModelDB_lambda_cd7f0ba8_operator_call

// @f4 0x141c8ebd0  bsmain/BSModelDB.cpp:310
namespace ns_BSModelDB_Prepare {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};


struct ModelEntry
{
    bool IsValid() const
    {
        unsigned int uiState = uiCtrl.value & 0x70000000u;
        return !((uiState + 0xD0000000u) & 0xEFFFFFFFu);
    }

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
    unsigned int unk10;
    unsigned int unk14;
    void* pNext;
    void* pData;
    long lUserFlags;
};

struct ModelHandle
{
    ModelEntry* pEntry;
};

struct ArgsType
{
    unsigned int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char bPrepareAfterLoad : 1;
};

void BSModelDB_Prepare(ModelHandle& arHandle, const ArgsType& arArgs)
{
    if (!arArgs.bPrepareAfterLoad)
        return;
    ModelEntry* pEntry = arHandle.pEntry;
    if (!pEntry->IsValid())
        return;

    BSSafeSleep kSleeper;
    unsigned int uiState = pEntry->lUserFlags;
    for (;;)
    {
        switch (uiState)
        {
        case 0:
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
            {
                uiState = _InterlockedCompareExchange(&pEntry->lUserFlags, 1, 0);
                if (uiState != 0)
                    continue;
            }
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
                _InterlockedCompareExchange(&pEntry->lUserFlags, 2, 1);
            _mm_mfence();
            return;
        case 1:
            kSleeper.DoSleep();
            pEntry = arHandle.pEntry;
            if (pEntry->IsValid())
                uiState = pEntry->lUserFlags;
            else
                uiState = 0;
            break;
        case 2:
            return;
        }
    }
}
}   // namespace ns_BSModelDB_Prepare

// @f4 0x141c8ecd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSModelDB_lambda_632a5948_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSModelDB_lambda_632a5948_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSModelDB_lambda_632a5948_operator_call

// @f4 0x141c8ed40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSModelDB_lambda_01b159ed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSModelDB_lambda_01b159ed_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSModelDB_lambda_01b159ed_operator_call

// @f4 0x141c8ed90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSModelDB_lambda_01b159ed_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSModelDB_lambda_01b159ed_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSModelDB_lambda_01b159ed_helper_func_cdecl

// @f4 0x141c8ee00  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSModelDB_lambda_3089cd02_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x141c8eeb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSModelDB_lambda_1b5e23ef_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSModelDB_lambda_1b5e23ef_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSModelDB_lambda_1b5e23ef_operator_call

// @f4 0x141c8eed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSModelDB_lambda_1b5e23ef_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSModelDB_lambda_1b5e23ef_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSModelDB_lambda_1b5e23ef_helper_func_cdecl

// @f4 0x141c8ef50  bsresource/BSResourceEntryDB.h:1147
namespace ns_BSModelDB_lambda_cdbd77e4_operator_call {
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* first, void* second);

uint32_t BSModelDB_lambda_cdbd77e4_operator_call(void* self, void* aKey, void* apEntry)
{
    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(*(void**)((uint8_t*)self + 8), apEntry);
    return BSContainer::Continue;
}
}   // namespace ns_BSModelDB_lambda_cdbd77e4_operator_call

// @f4 0x141c8ef90  bsresource/BSResourceEntryDB.h:1160
void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* apA, void* apB);
void BSModelDB_OutputModelInfoFunctor_operator_call(void* apA, void* apB, void* apC);

void BSModelDB_lambda_bfaa8ed0_operator_call(void** apThis, void* apA, void* apB)
{
	BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(apThis[1], apB);
	BSModelDB_OutputModelInfoFunctor_operator_call(apThis[0], apA, apThis[1]);
}

// @f4 0x141c8efd0  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_5a6cca69 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager *, int *);
void *BSResource_DAP_Allocate(unsigned);
void BSResource_DAP_Deallocate(void *);

struct BSSafeSleep {
  unsigned attempts;
  BSSafeSleep() : attempts(0) {}
  void wait() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

namespace BSResource {
struct FileID {
  unsigned uiFile, uiExt;
};
struct ID : FileID {
  unsigned uiDir;
};
class Stream;
struct StreamPtr {
  Stream *pPtr;
};
namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor &, StreamPtr &);
} // namespace SDirectory2
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> class Entry : public EntryBase {
public:
  Entry *pNext;
  Storage Data;
  unsigned UserFlags;
  Entry(const ID &arID) throw()
      : EntryBase(arID), pNext(0), Data(), UserFlags(0) {}
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
  }
};
struct DAP {};
template <class S, class A, class Policy, unsigned Count>
struct EntryCacheTraits {
  typedef Entry<S, A> ResourceEntry;
};
template <class T> class EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> class REntryCache {
public:
  typedef typename Traits::ResourceEntry ResourceEntry;
  BSTAtomicValue<volatile unsigned> Ctrl;
  ResourceEntry **ppTable;
  unsigned TableSize, TombstoneCount, Active, MaxActive, Misses;
  void AcquireReadCtrl(BSSafeSleep &arSleeper) {
    unsigned prior = Ctrl.value;
    for (;;) {
      prior &= 0x7fffffffu;
      const unsigned expected = prior;
      const unsigned desired = prior + 1;
      const unsigned observed = Ctrl.compareExchange(expected, desired);
      if (observed == expected)
        break;
      if (observed & 0x80000000u) {
        arSleeper.wait();
        prior = Ctrl.value;
        continue;
      }
      prior = observed;
    }
  }
  bool TryAcquireWriteOrResetCtrl(BSSafeSleep &arSleeper) {
    bool acquired = Ctrl.compareExchange(1, 0x80000000u) == 1;
    if (!acquired) {
      Ctrl.decrement();
      arSleeper.wait();
    } else
      _mm_mfence();
    return acquired;
  }
  static void insert(ResourceEntry **slots, unsigned count,
                     ResourceEntry *entry) {
    unsigned mask = count - 1;
    unsigned index = mask & entry->NameID.uiFile;
    unsigned left = mask;
    do {
      if (!slots[index]) {
        slots[index] = entry;
        left = 1;
      } else
        index = (index * 5 + 1) & mask;
    } while (--left);
  }
  template <class F> ResourceEntry *Acquire(const ID &, const F &);
};
} // namespace BSResource
namespace BSModelDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<NiNode>,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_5a6cca6903e991b2f0c042d7dbd7efc4 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_NiNode;
ResourceEntry **BSResource_REntryCache_Search_NiNode(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_NiNode(Cache *);

// src: PC_PDB_2019 0x141c8efd0
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_5a6cca6903e991b2f0c042d7dbd7efc4>(
    const ID &arID, const lambda_5a6cca6903e991b2f0c042d7dbd7efc4 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_NiNode(this, arID, &BSResource_REntryCache_deadbeef_NiNode);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_NiNode;
    }
    if (!reused && old) {
      old->Ctrl.increment();
      result = old;
      _mm_mfence();
      Ctrl.decrement();
    } else if (slot && Active + 1 < MaxActive) {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      result = BSResource_REntryCache_Create_NiPointer_NiNode_BSModelDB(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_NiNode(this);
        insert(ppTable, TableSize, result);
      } else {
        *slot = result;
        TombstoneCount -= reused;
      }
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    } else {
      if (!TryAcquireWriteOrResetCtrl(spins)) {
        continue;
      }
      const unsigned oldSize = TableSize;
      const unsigned count = oldSize << 1;
      ResourceEntry **slots = static_cast<ResourceEntry **>(
          BSResource_DAP_Allocate(count * unsigned(sizeof(ResourceEntry *))));
      memset(slots, 0, size_t(count) * sizeof(*slots));
      for (unsigned i = 0; i < TableSize; ++i) {
        ResourceEntry *const &old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_NiNode)
          insert(slots, count, old);
      }
      result = new ResourceEntry(arID);
      arFunctor(*result);
      insert(slots, count, result);
      BSResource_DAP_Deallocate(ppTable);
      TableSize = count;
      ppTable = slots;
      TombstoneCount = 0;
      unsigned limit = count * 2 / 3;
      MaxActive = limit < 16 ? 16 : limit;
      ++Active;
      ++Misses;
      Ctrl.releaseWriter(0);
    }
  } while (!result);
  return result;
}
} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_5a6cca69

// @f4 0x141c8f420  bsresource/BSResourceEntryDB.h:1143
namespace ns_BSResource_EntryDBBase_CachedForEach_BSModelDB_OnShutdownFunctor {
// src: PC_PDB_2019 0x141c8f420
//
// Release an entry from inside a read-locked visit: build a {entry, out} query, run it
// under the holder's read lock so the database resolves the entry, then if one came back
// and the release action accepts it, push it onto the tail of the release queue. Buckets
// are 24 bytes each and the live count follows the 512-bucket array, so the bucket is
// chosen from the count and releases cycle through the ring.

struct Entry;
struct Query;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void *apBucket, Entry *apEntry);
extern "C" void BSResource_REntryCache_ForEach_lambda_cdbd77e4(void *apLock, Query *apQuery);

extern "C" void *BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];        // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88700];
    EntryBucketQueue ReleaseQueue;      // +0x88700
};

struct Query
{
    Entry  *m_pEntry;                   // +0x00
    Entry **m_ppOut;                    // +0x08
};

struct Lock
{
    char m_pad[0x80];
};

struct HolderA
{
    char  m_pad00[0x80];
    Lock  m_lock;                       // +0x80

    void Release(Entry *apEntry);
};

void HolderA::Release(Entry *aFunctor)
{
    Entry *h = 0;

    Query query;
    query.m_pEntry = aFunctor;
    query.m_ppOut  = &h;

    BSResource_REntryCache_ForEach_lambda_cdbd77e4(&m_lock, &query);

    if (h)
    {
        Entry *entry = h;
        EntryDBBase *db = (EntryDBBase *)BSTSingletonSDMBase_pinstanceS_BSModelDB;

        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry))
        {
            EntryBucketQueue &queue = db->ReleaseQueue;

            unsigned int a[1];
            a[0] = queue.m_uiCount + 511;

            Bucket *bucket = &queue.m_Buckets[a[0] & 511];
            BSResource_EntryQueue_Push_NiNode(bucket, entry);
        }
    }
}
}   // namespace ns_BSResource_EntryDBBase_CachedForEach_BSModelDB_OnShutdownFunctor

// @f4 0x141c8f4b0  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_bfaa8ed0 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_bfaa8ed0(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_bfaa8ed0(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_bfaa8ed0

// @f4 0x141c8f560  bsresource/bsresourceentrycache.h:388
namespace ns_BSResource_REntryCache_ForEach_lambda_cdbd77e4 {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_ForEachImpl_lambda_cdbd77e4(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock(void* arg);
};

void Lock::WithReadLock(void* arFunctor) {
    LockRead();
    BSResource_REntryCache_ForEachImpl_lambda_cdbd77e4(this, arFunctor);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_ForEach_lambda_cdbd77e4

// @f4 0x141c8f610  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_bfaa8ed0 {
// An object whose flags word holds a reference count in the low bits and a state in bits 28-30.
struct StatefulObject {
    uint8_t unknown00[0xc];
    volatile long flags;
};

struct StatefulObjectArray {
    uint64_t unknown00;
    StatefulObject** data;
    uint32_t size;
};

struct VisitContext {
    void* target;
    void* extra;
};

inline long AtomicCompareExchange(volatile long* dest, volatile long exchange, volatile long comparand)
{
    return _InterlockedCompareExchange(dest, exchange, comparand);
}

inline StatefulObject* TryAcquire(StatefulObject* object)
{
    uint32_t flags = object->flags;
    StatefulObject* acquired = nullptr;
    uint32_t state = flags & 0x70000000;
    while (state == 0x30000000 || state == 0x40000000) {
        uint32_t previous = (uint32_t)AtomicCompareExchange(&object->flags, flags + 1, flags);
        if (previous == flags)
            acquired = object;
        flags = previous;
        state = previous & 0x70000000;
        if (acquired)
            break;
    }
    return acquired;
}

void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void* extra, StatefulObject* object);
uint32_t BSModelDB_OutputModelInfoFunctor_operator_call(void* target, StatefulObject* object, void* extra);
extern StatefulObject BSResource_REntryCache_deadbeef_NiNode;

// src: reasoned name (acquires a reference on each loaded element via its state/refcount word, then hands it to the visitor pair until one returns non-1)
void VisitAcquiredStatefulObjects(StatefulObjectArray* objects, VisitContext* arFunctor)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < objects->size; ++i) {
        if (result != 1)
            break;
        StatefulObject* object = objects->data[i];
        if (object && object != &BSResource_REntryCache_deadbeef_NiNode && TryAcquire(object)) {
            StatefulObject* current = objects->data[i];
            BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arFunctor->extra, current);
            result = BSModelDB_OutputModelInfoFunctor_operator_call(arFunctor->target, current, arFunctor->extra);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_bfaa8ed0

// @f4 0x141c8f700  bsresource/bsresourceentrycache.h:218
namespace ns_BSResource_REntryCache_ForEachImpl_lambda_cdbd77e4 {
struct StreamedResource {
    char pad00[0xc];
    volatile uint32_t stateFlags;
};

struct ResourceSlotTable {
    void* unk00;
    StreamedResource** slots;
    uint32_t slotCount;

    void CopyLoadedResources(ResourceSlotTable* target);
};

inline uint32_t AtomicCompareExchange(volatile uint32_t* dest, volatile uint32_t exchange, volatile uint32_t comparand)
{
    return _InterlockedCompareExchange((long*)dest, exchange, comparand);
}

extern StreamedResource BSResource_REntryCache_deadbeef_NiNode;
extern void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(StreamedResource** dest, StreamedResource* resource);

// src: reasoned name
void ResourceSlotTable::CopyLoadedResources(ResourceSlotTable* arFunctor)
{
    for (uint32_t i = 0; i < slotCount; ++i) {
        StreamedResource* resource = slots[i];
        if (resource && resource != &BSResource_REntryCache_deadbeef_NiNode) {
            StreamedResource* acquired = 0;
            uint32_t flags = resource->stateFlags;
            uint32_t state = flags & 0x70000000;
            while (state == 0x30000000 || state == 0x40000000) {
                uint32_t prev = AtomicCompareExchange(&resource->stateFlags, flags + 1, flags);
                if (prev == flags)
                    acquired = resource;
                flags = prev;
                state = prev & 0x70000000;
                if (acquired)
                    break;
            }
            if (acquired)
                BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(arFunctor->slots, slots[i]);
        }
    }
}
}   // namespace ns_BSResource_REntryCache_ForEachImpl_lambda_cdbd77e4

// @f4 0x141c8f7d0  bsresource/bsresourceentryqueue.h:275
extern "C" void (__stdcall* const imp_Sleep)(unsigned long milliseconds);

struct QueueEntry {  // src: reasoned name from the intrusive next link
    uintptr_t payloadWord0;
    uintptr_t payloadWord1;
    uintptr_t payloadWord2;
    QueueEntry* next;
};

struct WorkQueue {  // src: reasoned name from the lock and linked-list endpoints
    long lock;
    QueueEntry* head;
    QueueEntry** tail;
};

struct WorkQueueRing {  // src: reasoned name from the wrapping queue index
    WorkQueue queues[512];
    unsigned long nextQueue;
};

void BSResource_EntryDBBase_ReleaseEntry_BSModelDB(void* context, QueueEntry* entry, unsigned long queueIndex);

// src: reasoned name from draining the next queue in the rotation
void DrainNextWorkQueue(WorkQueueRing* ring, void** context) {
    unsigned long queueIndex;
    do {
        queueIndex = ring->nextQueue;
    } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&ring->nextQueue),
                                         (queueIndex + 1) & 511, queueIndex) != queueIndex);

    WorkQueue& queue = ring->queues[queueIndex];
    QueueEntry* entry = nullptr;
    for (;;) {
        unsigned int attempts = 0;
        while (_InterlockedCompareExchange(&queue.lock, 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
        }

        _mm_mfence();
        bool removed;
        QueueEntry* head = queue.head;
        if (head) {
            entry = head;
            queue.head = head->next;
            head->next = nullptr;
            removed = true;
            if (!queue.head) {
                queue.tail = &queue.head;
            }
        } else {
            removed = false;
        }
        _mm_mfence();
        _InterlockedExchange(&queue.lock, 0);

        if (!removed) {
            return;
        }
        BSResource_EntryDBBase_ReleaseEntry_BSModelDB(*context, entry, queueIndex);
    }
}

// @f4 0x141c8f8d0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_01b159ed {
// src: reasoned from the reference count and queued load state.
struct ModelResource {
    const void* vtable;
    uint32_t referenceCount;
    volatile uint32_t state;

    bool IsQueued() const
    {
        return IsQueued(state);
    }

    static bool IsQueued(uint32_t state)
    {
        const uint32_t loadState = state & 0x70000000;
        return loadState == 0x10000000 || loadState == 0x20000000;
    }
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollectionBase {
    std::aligned_storage<0x78, 8>::type queuedTaskState;
    volatile uint32_t busyCount;
    uint32_t bucketCount;
    void* buckets;
};

// src: PC_PDB_2019 0x1402e5f40
struct BSQueuedResourceCollection : BSQueuedResourceCollectionBase {
    struct HandleEntry {
        ModelResource* resource;
        uint64_t key;
        uint32_t next;
        uint32_t generation;
    };

    struct HandleArray {
        uint32_t capacity;
        union {
            HandleEntry* allocatedEntries;
            HandleEntry inlineEntry;
        };
        BSTArrayBase count;
        char pad_handle_array[0x18];

        HandleEntry* Entries()
        {
            return capacity & 0x80000000 ? &inlineEntry : allocatedEntries;
        }
    };
    HandleArray HandlesA;
    uint32_t BusyList;

    uint32_t ProcessBusyHandles();
};

// src: PC_PDB_2019 0x1402e5f40
struct CArgs {
    CArgs(void* output, bool read, bool wait, bool cache, bool write, bool track)
        : result(output)
    {
        if (read) {
            this->read = true;
        } else {
            this->read = false;
        }
        if (wait) {
            this->wait = true;
        } else {
            this->wait = false;
        }
        if (cache) {
            cachePolicy = 3;
        } else {
            cachePolicy = 0;
        }
        if (write) {
            this->write = true;
        } else {
            this->write = false;
        }
        if (track) {
            this->track = true;
        } else {
            this->track = false;
        }
    }

    void* result;
    bool read : 1;
    bool wait : 1;
    uint8_t cachePolicy : 2;
    bool write : 1;
    bool track : 1;
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    const char* data;
};

// The options precede the string in the queue arguments.
struct LoadArguments : CArgs {
    LoadArguments() : CArgs(NULL, true, false, true, false, true) {}

    BSFixedString name;
};

struct ModelLoadQueue;

extern "C" ModelResource* BSResource_Streamer_PopMatchingEntry_NiNode(void* streamer, const ModelResource* resource, LoadArguments& args);
extern "C" bool BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(ModelLoadQueue* database, ModelResource* resource, const LoadArguments& args,
                            bool background);

// src: reasoned from the database and streamer calls.
struct ModelLoadQueue {
    __forceinline uint32_t LoadIfQueued(ModelResource* resource)
    {
        const uint32_t state = resource->state;
        if (ModelResource::IsQueued(state)) {
            {
                LoadArguments args;
                if (BSResource_Streamer_PopMatchingEntry_NiNode(&streamer, resource, args)) {
                    BSResource_EntryDBBase_LoadEntryFromQueue_BSModelDB(this, resource, args, false);
                }
            }
            return resource->state;
        }
        return state;
    }

    std::aligned_storage<0x100, 8>::type queueState;
    std::aligned_storage<0x100, 8>::type streamer;
};

// src: reasoned from the database and streamer calls.
struct ModelDatabase {
    std::aligned_storage<0x100, 8>::type registry;
    ModelLoadQueue entryDatabase;
};

extern "C" ModelDatabase* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x1402e5f40
uint32_t BSQueuedResourceCollection::ProcessBusyHandles()
{
    uint32_t index = BusyList;
    if (index != UINT32_MAX) {
        do {
            ModelResource* resource = HandlesA.Entries()[index].resource;
            if (resource && resource->IsQueued()) {
                resource = HandlesA.Entries()[index].resource;
                ModelDatabase* database = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                database->entryDatabase.LoadIfQueued(resource);
            }
            index = BusyList = HandlesA.Entries()[index].next;
            --busyCount;
        } while (index != UINT32_MAX);
    }
    return busyCount;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_01b159ed

// @f4 0x141c8fa40  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_632a5948 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_NiNode(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_632a5948(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_632a5948

// @f4 0x141c8fc70  bsresource/bsresourceentry.h:146
namespace ns_BSResource_Entry_ctor_NiNode_BSModelDB_uint {
void BSResource_EntryBase_ctor_uint(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_NiNode_BSModelDB_uint(void* apArg1)
{
    BSResource_EntryBase_ctor_uint(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_NiNode_BSModelDB_uint

// @f4 0x141c8fcd0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BSModelDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BSModelDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BSModelDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x8b680];
    Base1() { BSResource_EntryDBBase_ctor_BSModelDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x8b780);
    BSTSingletonSDMBase_pinstanceS_BSModelDB = b ? (Derived*)((char*)b - 0x8b780) : 0;
    vtbl = BSResource_EntryDB_BSModelDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_ctor

// @f4 0x141c8fd40  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BSModelDB {
// src: PC_PDB_2019 0x141c8fd40
// BSResource::EntryDBBase<...BSModelDB...>::EntryDBBase(): builds the entry cache, the streamer and the release queue.

class NiNode;


// The cache lock: one volatile 4-byte word, zero when free (reasoned name).
class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock(volatile uint32_t init = 0) : lock(init) {}
    volatile uint32_t lock;
};

namespace BSModelDB {
struct DBTraits {
};
}

namespace BSResource {

struct DAP {
    static void* Allocate(uint32_t size);
};

struct EntryDBBaseUtil {
    EntryDBBaseUtil(bool abFlag) : head(0), maxQueued(8), flag(abFlag) {}
    void* head;           // +0x00
    uint32_t maxQueued;   // +0x08
    bool flag;            // +0x0c (set for the model database)
};

template <class Traits> class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class T, class CArgs>
class Entry {
};

template <class EntryT, class DB>
class RHandleType {
};

template <class HandleT, uint32_t SIZE>
class Streamer {
public:
    Streamer();
    char storage[0x88500];
};

template <class T, class CArgs, class Allocator, uint32_t SIZE>
struct EntryCacheTraits {
};

template <class Traits>
class REntryCache;

template <class T, class CArgs, class Allocator, uint32_t SIZE>
class REntryCache<EntryCacheTraits<T, CArgs, Allocator, SIZE> > {
public:
    REntryCache() : table(static_cast<void**>(Allocator::Allocate(SIZE * sizeof(void*)))), capacity(SIZE), mask(0), count(0), loadFactor(16), used(0)
    {
        memset(table, 0, SIZE * sizeof(void*));
    }
    BSNonReentrantSpinLock lock;   // +0x00
    void** table;                  // +0x08
    uint32_t capacity;             // +0x10
    uint32_t mask;                 // +0x14
    uint32_t count;                // +0x18
    uint32_t loadFactor;           // +0x1c
    uint32_t used;                 // +0x20
};

template <class EntryT, uint32_t SIZE>
class EntryBucketQueue {
public:
    struct Bucket {
        Bucket() : count(0), head(0), tail(&head) {}
        uint32_t count;
        EntryT* head;
        EntryT** tail;
    };
    EntryBucketQueue() : current(0) {}
    Bucket buckets[SIZE];
    uint32_t current;
};

template <class Traits>
class EntryDBBase : public EntryDBBaseUtil, public BSModelDB::DBTraits {
public:
    typedef typename Traits::CArgs CArgs;
    typedef Entry<NiPointer<NiNode>, CArgs> EntryType;
protected:
    EntryDBBase();
public:
    __declspec(align(128)) REntryCache<EntryCacheTraits<NiPointer<NiNode>, CArgs, DAP, 64> > ECache;
    __declspec(align(128)) Streamer<RHandleType<EntryType, EntryDB<BSModelDB::DBTraits> >, 4096> EStreamer;
    __declspec(align(128)) EntryBucketQueue<EntryType, 512> ReleaseQueue;
};

template <class Traits>
EntryDBBase<Traits>::EntryDBBase() : EntryDBBaseUtil(true)
{
}

template class EntryDBBase<EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > >;

}
}   // namespace ns_BSResource_EntryDBBase_ctor_BSModelDB

// @f4 0x141c8fe20
void BSTLocklessQueue_ObjQueueBase_ctor_NiNode(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_NiNode(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_NiNode(apThis);
	return apThis;
}

// @f4 0x141c8fe40  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiNode {
struct Entry {
    int64_t f00;
    int64_t f08;
    uint64_t f10[6];
    Entry() : f00(-1), f08(-1) {
        f10[0] = 0;
        f10[1] = 0;
        f10[2] = 0;
        f10[3] = 0;
        f10[4] = 0;
        f10[5] = 0;
    }
};

struct Ring {
    void* buf[8192];
    volatile long f10000;
    uint8_t pad0[0x7c];
    volatile long f10080;
    uint8_t pad1[0x7c];
    volatile long f10100;
    uint8_t pad2[0x7c];
    volatile long f10180;
    uint8_t pad3[0x7c];

    Ring() {
        memset(buf, 0, sizeof(buf));
        f10000 = 0;
        f10100 = 0;
        f10080 = 0;
        f10180 = 0;
    }
};

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_NiNode(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[4096];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 4096 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 4096; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_NiNode(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiNode

// @f4 0x141c90020  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x10000];
    uint32_t count10000;
    char unknown10004[0x7c];
    uint32_t count10080;
    char unknown10084[0x7c];
    uint32_t count10100;
    char unknown10104[0x7c];
    uint32_t count10180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_NiNode();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_NiNode()
{
    memset(data, 0, sizeof(data));
    count10000 = 0;
    count10100 = 0;
    count10080 = 0;
    count10180 = 0;
    return this;
}

// @f4 0x141c90060  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_NiNode {
// addr: 0x141c90060
// src: RTTI

void* BSResource_DAP_Allocate(uint32_t size);

struct Atomic32
{
    volatile uint32_t v;
    Atomic32& operator=(const Atomic32& o) { v = o.v; return *this; }
};

struct REntryCache
{
    REntryCache* BSResource_REntryCache_ctor_NiPointer();

    Atomic32 lock;        // 0x00
    void* buckets;                  // 0x08
    uint32_t capacity;              // 0x10
    uint32_t tombstones;            // 0x14
    uint32_t count;                 // 0x18
    uint32_t growAt;                // 0x1c
    uint32_t unk20;                 // 0x20
};

REntryCache* REntryCache::BSResource_REntryCache_ctor_NiPointer()
{
    Atomic32 zeroLock;
    zeroLock.v = 0;
    lock = zeroLock;
    void* mem = BSResource_DAP_Allocate(0x200);
    capacity = 0x40;
    tombstones = 0;
    count = 0;
    buckets = mem;
    growAt = 0x10;
    unk20 = 0;
    memset(mem, 0, 0x200);
    return this;
}
}   // namespace ns_BSResource_REntryCache_ctor_NiNode

// @f4 0x141c90210  bsresource/BSResourceEntryDB.h:1388
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_dtor {
extern "C" void BSFixedString_dtor(void* string);
extern "C" void BSResource_IEntryDB_dtor(void* object);
extern "C" void BSResource_DAP_Deallocate(void* object);
extern "C" void BSResource_EntryBucketQueue_Process_lambda_5ed23046(void* buckets, void** key);
extern "C" void BSResource_REntryCache_Clear_NiNode(void* object);
extern "C" void BSResource_EntryDBBase_EmptyLoadQueue_BSModelDB(void* object);

extern "C" uint8_t BSResource_EntryDB_BSModelDB_DBTraits_vftable[];
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BSModelDB;

// One 0x18-byte interned-string slot.  src: reasoned name
struct FixedStringSlot
{
    uint8_t m_auBytes[0x18];
};

// The table payload at +0x100 of the store.  src: reasoned name
struct EntryDBPayload
{
    uint8_t m_kMember00[0x80];           // 0x00000
    uint8_t m_kSub80[8];                 // 0x00080
    void* m_pField88;                    // 0x00088
    uint8_t m_auGap90[0x70510 - 0x90];   // 0x00090
    FixedStringSlot m_auStrings[0x1000]; // 0x70510
    uint8_t m_auGapStrings[0xF0];        // 0x88510
    uint8_t m_kBuckets[1];               // 0x88600
};

// The model-database store.  src: RTTI (class key
// ??_7?$EntryDB@UDBTraits@BSModelDB@@@BSResource@@6B@)
struct ModelEntryDB
{
    void* m_pVtable;             // 0x0000
    uint8_t m_auGap0008[0xF8];   // 0x0008
    EntryDBPayload m_kPayload;   // 0x0100
};

// src: reasoned name — releases the store's buckets and strings.
void BSResource_EntryDB_BSModelDB_DBTraits_dtor(ModelEntryDB* self)
{
    self->m_pVtable = BSResource_EntryDB_BSModelDB_DBTraits_vftable;

    EntryDBPayload* base = &self->m_kPayload;

    BSResource_EntryDBBase_EmptyLoadQueue_BSModelDB(base->m_kMember00);

    {
        void* key = base;
        for (uint32_t i = 0; i < 0x200; ++i)
            BSResource_EntryBucketQueue_Process_lambda_5ed23046(base->m_kBuckets, &key);
    }

    BSTSingletonSDMBase_pinstanceS_BSModelDB = 0;

    FixedStringSlot* slot = &base->m_auStrings[0x1000];
    for (int i = 0x0fff; i >= 0; --i)
    {
        --slot;
        BSFixedString_dtor(slot);
    }

    BSResource_REntryCache_Clear_NiNode(base->m_kSub80);
    BSResource_DAP_Deallocate(base->m_pField88);

    return BSResource_IEntryDB_dtor(self);
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_dtor

// @f4 0x141c902d0  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BSModelDB {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSResource_REntryCache_Clear_NiNode(void* self);
extern "C" void BSResource_DAP_Deallocate(void* self);

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[8];
    void* unk88;
    uint8_t unk90[0x88480];
    uint8_t strings[0x18 * 0x1000];
};

extern "C" void BSResource_EntryDBBase_dtor_BSModelDB(Cls* self)
{
    void* rsi = self;
    int i = 0xfff;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x88510;
    do {
        rbx -= 0x18;
        BSFixedString_dtor(rbx);
        --i;
    } while (i >= 0);
    BSResource_REntryCache_Clear_NiNode(reinterpret_cast<uint8_t*>(rsi) + 0x80);
    BSResource_DAP_Deallocate(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x88));
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BSModelDB

// @f4 0x141c90360  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_NiNode {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_NiNode(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_NiNode(NiAVObject* object)
{
    BSResource_REntryCache_Clear_NiNode(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_NiNode

// @f4 0x141c90380  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_NiNode {
void BSFixedString_dtor(void* string);

struct Entry {
    char name[0x18];
};

struct Table {
    char unk00[0x70410];
    Entry entries[0x1000];  // 70410
};

// src: reasoned; releases the name of every entry, last first (an array destructor). Name unknown.
void BSResource_Streamer_dtor_NiNode(Table* table)
{
    int i = 0xfff;
    Entry* entry = table->entries + 0x1000;
    for (; i >= 0; --i) {
        --entry;
        BSFixedString_dtor(entry);
    }
}
}   // namespace ns_BSResource_Streamer_dtor_NiNode

// @f4 0x141c90470  bsmain/BSModelDB.cpp:68
namespace ns_BSModelDB_OutputModelInfoFunctor_operator_call {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* fixedString) throw();
void NiBinaryStream_PutS(void* callback, char* text);
extern const char str_4u_s_02f[];
extern const char str_unnamed_node[];

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t refCount;           // 0x08
    char pad0c[4];
    char name[8];                     // 0x10 (BSFixedString)
    char pad18[0x6c - 0x18];
    float value;                      // 0x6c
};

struct Owner
{
    NiRefObject* unused00;
    char pad[0x20 - 8];
    NiRefObject* node;      // 0x20
};

struct Reporter
{
    void* callback;                   // 0x00
    char text[0x184];                 // 0x08
    uint32_t threshold;               // 0x18c

    int BSModelDB_OutputModelInfoFunctor_operator_call(void* unused, Owner** ownerPtr);
};

int Reporter::BSModelDB_OutputModelInfoFunctor_operator_call(void* unused, Owner** aHandle)
{
    NiRefObject* node = (*aHandle)->node;
    if (node)
        _InterlockedIncrement((long*)&node->refCount);
    if (node->refCount > threshold) {
        const char* name = BSFixedString_QString(node->name);
        FormatTextBuffer(text, 0x184, str_4u_s_02f, node->refCount, name ? name : str_unnamed_node, (double)node->value);
        if (callback)
            NiBinaryStream_PutS(callback, text);
    }
    if (AtomicDecrement((long*)&node->refCount) == 0)
        node->DeleteThis();
    return BSContainer::Continue;
}
}   // namespace ns_BSModelDB_OutputModelInfoFunctor_operator_call

// @f4 0x141c90520
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_scalar_deleting_dtor {
// Scalar deleting destructor: run the destructor, then free through the game heap.
void BSResource_EntryDB_BSModelDB_DBTraits_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* block, int aligned);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void* BSResource_EntryDB_BSModelDB_DBTraits_scalar_deleting_dtor(void* object, unsigned int flags)
{
	BSResource_EntryDB_BSModelDB_DBTraits_dtor(object);
	if (flags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
	}
	return object;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_scalar_deleting_dtor

// @f4 0x141c908c0  bsresource/bsresourceentrycache.h:534
namespace ns_BSResource_REntryCache_AcquireIfAvail_NiNode {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void* __fastcall BSResource_REntryCache_AcquireIfAvailImpl_NiNode(Lock* self, void* arg);
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvail_NiNode@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailImpl_NiNode(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailImpl_NiNode(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvail_NiNode

// @f4 0x141c90970  bsresource/bsresourceentrycache.h:254
namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_NiNode {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_NiNode[];
Key** BSResource_REntryCache_Search_NiNode(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailable_NiNode(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailable_NiNode(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailImpl_NiNode@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_NiNode(self, key, BSResource_REntryCache_deadbeef_NiNode);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_NiNode) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailable_NiNode(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailImpl_NiNode

// @f4 0x141c909f0  bsresource/bsresourceentrycache.h:548
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode {
static __forceinline long Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}

struct Lock;

extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
#ifdef __clang__
    void* __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode(Lock* self, void* arg);
#else
    void __fastcall BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode(Lock* self, void* arg);
#endif
}

struct Lock {
    VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
#ifdef __clang__
    void* WithReadLock(void*) __asm__("?WithReadLock@Lock@ns_BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode@@QEAAXPEAX@Z");
#else
    void WithReadLock(void* arg);
#endif
};

#ifdef __clang__
void* Lock::WithReadLock(void* arg) {
    LockRead();
    void* entry = BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode(this, arg);
    _InterlockedDecrement(&lock.v);
    return entry;
}
#else
void Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode(this, arg);
    _InterlockedDecrement(&lock.v);
}
#endif
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode

// @f4 0x141c90aa0  bsresource/bsresourceentrycache.h:275
namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode {
struct Key {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    bool operator==(const Key& o) const {
        uint64_t x = ((uint64_t)b << 32) | a;
        uint64_t y = ((uint64_t)o.b << 32) | o.a;
        return (y == x) & (o.c == c);
    }
};

extern "C" {
extern uint8_t BSResource_REntryCache_deadbeef_NiNode[];
Key** BSResource_REntryCache_Search_NiNode(void* self, const Key* key, void* sentinel);
#ifdef __clang__
void* BSResource_Entry_ReplicateIfAvailableOrBusy_NiNode(void* node);
#else
uint32_t BSResource_Entry_ReplicateIfAvailableOrBusy_NiNode(void* node);
#endif
}

// Looks up a 12-byte key in a tree against a sentinel and dispatches an action on exact match.
// src: reasoned name
#ifdef __clang__
void* LookupAndApply(void*, const Key*)
    __asm__("?LookupAndApply@ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode@@YAIPEAXPEBUKey@1@@Z");
void* LookupAndApply(void* self, const Key* key) {
#else
uint32_t LookupAndApply(void* self, const Key* key) {
#endif
    Key** p = BSResource_REntryCache_Search_NiNode(self, key, BSResource_REntryCache_deadbeef_NiNode);
    if (p && *p && *p != (Key*)BSResource_REntryCache_deadbeef_NiNode) {
        if (*key == **p) {
            return BSResource_Entry_ReplicateIfAvailableOrBusy_NiNode(*p);
        }
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfAvailOrBusyImpl_NiNode

// @f4 0x141c90b20  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_NiNode(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_NiNode

// @f4 0x141c90ba0  bsresource/BSResourceEntryDB.h:1664
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_CachedGetAt {
// BSResource_EntryDB_BSModelDB_DBTraits_CachedGetAt: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail_NiNode) and hands it to the given holder (BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2); when the holder already holds that object it is
// cleared first. Returns whether an object was found. The owner, its table, the holder and the object are private
// stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail_NiNode(void* key);

    uint8_t unknown000[0x8];
};

struct ObjectHolder
{
    void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct TableOwner
{
    bool BSResource_EntryDB_BSModelDB_DBTraits_CachedGetAt(void* key, ObjectHolder& holder, bool second);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDB_BSModelDB_DBTraits_CachedGetAt(void* arNameID, ObjectHolder& arResult, bool abAllowFoundIfBusy)
{
    FoundObject* found = abAllowFoundIfBusy ? table.BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode(arNameID) : table.BSResource_REntryCache_AcquireIfAvail_NiNode(arNameID);
    bool result = found != 0;
    if (arResult.object == found)
        arResult.BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(0);
    arResult.BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(found);
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_CachedGetAt

// @f4 0x141c90c10  bsresource/BSResourceEntryDB.h:830
namespace ns_BSResource_EntryDBBase_CachedGetAt_BSModelDB {
// BSResource_EntryDBBase_CachedGetAt_BSModelDB: finds the object for a key in the owner's table (BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode or, when the flag is clear,
// BSResource_REntryCache_AcquireIfAvail_NiNode), stores it through the given pointer and returns whether there is one. The owner, its table and the
// object are private stand-ins in own words.

struct FoundObject;

struct ObjectTable
{
    FoundObject* BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode(void* key);
    FoundObject* BSResource_REntryCache_AcquireIfAvail_NiNode(void* key);

    uint8_t unknown000[0x8];
};

struct TableOwner
{
    bool BSResource_EntryDBBase_CachedGetAt_BSModelDB(void* key, FoundObject*& found, bool second);

    uint8_t unknown000[0x80];
    ObjectTable table;
};

bool TableOwner::BSResource_EntryDBBase_CachedGetAt_BSModelDB(void* arNameID, FoundObject*& arpEntry, bool abAllowFoundIfBusy)
{
    arpEntry = abAllowFoundIfBusy ? table.BSResource_REntryCache_AcquireIfAvailOrBusy_NiNode(arNameID) : table.BSResource_REntryCache_AcquireIfAvail_NiNode(arNameID);
    return arpEntry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_CachedGetAt_BSModelDB

// @f4 0x141c90c50  bsresource/BSResourceEntryDB.h:1227
namespace ns_BSResource_EntryDBBase_CancelEntry_BSModelDB {
// BSResource::EntryDBBase<...>::CancelEntry
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" int  BSResource_EntryDBBaseUtil_TryFailEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88600];
    EntryBucketQueue ReleaseQueue;      // +0x88600

    void CancelEntry(Entry *apEntry);
};

void EntryDBBase::CancelEntry(Entry *apEntry)
{
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) != 1)
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    BSResource_EntryQueue_Push_NiNode(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSModelDB

// @f4 0x141c90cb0  bsresource/BSResourceEntryDB.h:1688
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSModelDB(void*);

void BSResource_EntryDB_BSModelDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSModelDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_CancelLoads

// @f4 0x141c90cc0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_NiNode {
// BSTLocklessQueue_PtrMultiProdCons_Clear_NiNode: clears the object's 0x10000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_NiNode();

    uint64_t       table[0x2000];  // 0
    Bucket buckets[4];    // 10000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_NiNode()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_NiNode

// @f4 0x141c90d00  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_NiNode(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_NiNode

// @f4 0x141c90dd0  bsresource/bsresourceentrycache.h:783
namespace ns_BSResource_REntryCache_Create_NiNode_BSModelDB_uint {
struct Result1;

struct Result1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned int u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BSResource_EntryBase_ctor_uint(Result1*, unsigned __int64, unsigned int);

Result1* BSResource_REntryCache_Create_NiNode_BSModelDB_uint(void*, unsigned __int64 arID, unsigned int aInitialCtrl)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	BSResource_EntryBase_ctor_uint(r1, arID, (unsigned int)aInitialCtrl);
	r1->u18 = 0;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSResource_REntryCache_Create_NiNode_BSModelDB_uint

// @f4 0x141c90e60  bsresource/BSResourceEntryDB.h:1624
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Demand_char {
namespace BSResource
{
  class ID
  {
  public:
    ID(const char* name);
    uint64_t hash;
    uint64_t data;
  };
}

extern void BSResource_EntryDBBase_Demand_BSModelDB_char(uint64_t database, const char* name, const BSResource::ID& id, uint64_t argument3, uint8_t argument4, uint64_t argument5);

void BSResource_EntryDB_BSModelDB_DBTraits_Demand_char(uint64_t database, const char* apNameText, uint64_t arResult, uint8_t abCreateIfNotExist, uint64_t aArgs)
{
  BSResource_EntryDBBase_Demand_BSModelDB_char(database + 0x100, apNameText, BSResource::ID(apNameText), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Demand_char

// @f4 0x141c90ed0  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BSModelDB_char_NiPointer_NiNode {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor_char_BSResourceID(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand_BSModelDB_char(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_BSModelDB_char_NiPointer_NiNode(void* target, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand_BSModelDB_char(target, apNameNext, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSModelDB_char_NiPointer_NiNode

// @f4 0x141c90f40  bsresource/BSResourceEntryDB.h:1371
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DoLoadIfSameOrBetter {
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BSModelDB(char*, int, unsigned char);
void BSResource_EntryDB_BSModelDB_DBTraits_DoLoadIfSameOrBetter(char* self, int aPriority) { BSResource_EntryDBBase_PopIfSameOrBetter_BSModelDB(self + 0x100, aPriority, 1); }
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DoLoadIfSameOrBetter

// @f4 0x141c90f50  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_NiNode(void*);

void BSResource_EntryDB_BSModelDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_NiNode(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x141c91020  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_FlushReleases {
// Stand-in for the model database entry resource; only the fields this
// function reaches are modelled.
struct ModelDBEntryDB {
    char reserved[0x100];
    char entries;                  // offset 0x100
    char reserved2[0x88600 - 1];
    char table;                    // offset 0x88700
};

extern "C" void BSResource_EntryBucketQueue_Process_lambda_5ed23046(void* a, void* b);

void BSResource_EntryDB_BSModelDB_DBTraits_FlushReleases(char* self) {
    char* p = self + 0x100;
    BSResource_EntryBucketQueue_Process_lambda_5ed23046(p + 0x88600, &p);
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_FlushReleases

// @f4 0x141c91050  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BSModelDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSModelDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void* BSResource_EntryDB_BSModelDB_DBTraits_ctor(void*);

void BSTSingletonSDM_InitSDM_BSModelDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSModelDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSModelDB = BSResource_EntryDB_BSModelDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSModelDB);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSModelDB

// @f4 0x141c91080  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BSModelDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BSModelDB[];
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void* BSResource_EntryDB_BSModelDB_DBTraits_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSModelDB()
{
    if (BSTSingletonSDMBase_pinstanceS_BSModelDB == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSModelDB = BSResource_EntryDB_BSModelDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSModelDB);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSModelDB

// @f4 0x141c910b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BSModelDB {
// BSResource::EntryDB<BSModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSModelDB_DBTraits();
};

extern BSResource_EntryDBBSModelDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSModelDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSModelDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSModelDB_DBTraitsSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSModelDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSModelDB_global->~BSResource_EntryDBBSModelDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSModelDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSModelDB

// @f4 0x141c910e0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BSModelDB {
// BSResource::EntryDB<BSModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSModelDB_DBTraits();
};

extern BSResource_EntryDBBSModelDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BSModelDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSModelDB::DBTraits>>>>
struct BSResource_EntryDBBSModelDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSModelDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSModelDB_global) {
        BSTSingletonSDMBase_pinstanceS_BSModelDB_global->~BSResource_EntryDBBSModelDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BSModelDB_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSModelDB

// @f4 0x141c91380  bsresource/BSResourceEntryDB.h:1127
namespace ns_BSResource_EntryDBBase_RegisterAt_BSModelDB {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    uint8_t pad0[0x20];
    Object5* m20; // +0x20
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1(void*);
    int m8; // +0x8
};


void* BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(void*, Object2*);
void* BSResource_EntryDBBaseUtil_PostDemandEntryAction(Object2*);
Object2* BSResource_REntryCache_AcquireFresh_NiNode(void*, void*, void*, void*);

int BSResource_EntryDBBase_RegisterAt_BSModelDB(Object* arNameID, void* arData, Object3* arResult, void* apArg1)
{
    Object2* result = (Object2*)(BSResource_REntryCache_AcquireFresh_NiNode(&arNameID->m80, arData, arResult, apArg1));
    BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager_2(apArg1, result);
    if (result->m20 != (void*)arResult->m0)
    {
        void* value5 = arResult->m0;
        Object5* value6 = result->m20;
        if (arResult->m0 != 0)
        {
            void* value3 = result->m20;
            void* value4 = arResult->m0;
            _InterlockedIncrement((long*)&arResult->m0->m8);
            value5 = value4;
            value6 = (Object5*)value3;
        }
        result->m20 = (Object5*)value5;
        if (value6 != 0)
        {
            long count0 = _InterlockedDecrement((long*)&value6->m8);
            if (count0 == 0)
            {
                value6->vf1(value5);
            }
        }
    }
    BSResource_EntryDBBaseUtil_PostDemandEntryAction(result);
    return ::BSResource::EC_NONE;
}
}   // namespace ns_BSResource_EntryDBBase_RegisterAt_BSModelDB

// @f4 0x141c913f0  bsresource/bsresourceentry.h:207
namespace ns_BSResource_Entry_ReplicateIfAvailable_NiNode {
class NiTexture;

template <class T>
struct BSTAtomicValue
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

struct EntryTexture
{
    enum
    {
        STATE_MASK = 0x70000000
    };

    EntryTexture* BSResource_Entry_ReplicateIfAvailable_NiNode();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue<volatile long> uiCtrl;
};

// src: PC_PDB_2019 0x141c913f0
EntryTexture* EntryTexture::BSResource_Entry_ReplicateIfAvailable_NiNode()
{
    EntryTexture* pResult = 0;
    unsigned int uiOld = uiCtrl.value;
    unsigned int uiState = uiOld & STATE_MASK;
    while (!pResult && !((uiState + 0xD0000000u) & 0xEFFFFFFFu))
    {
        unsigned int uiPrev = uiCtrl.CompareExchange(uiOld, uiOld + 1);
        if (uiPrev == uiOld)
            pResult = this;
        uiOld = uiPrev;
        uiState = uiOld & STATE_MASK;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailable_NiNode

// @f4 0x141c91440  bsresource/bsresourceentry.h:223
namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_NiNode {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace BGSCombinedCellGeometryDB {
    class Data;
    struct DBTraits;
}

namespace BSResource {

    inline unsigned int CompareExchange(volatile long& arDest, volatile unsigned int auiNew, volatile unsigned int auiOld)
    {
        return _InterlockedCompareExchange(&arDest, auiNew, auiOld);
    }

    template <class T_DBTraits>
    class EntryDB;

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits {
        struct CArgs;
    };

    template <class T, class T_CArgs>
    class Entry {
     public:
        enum {
            STATE_MASK = 0x70000000
        };

        Entry* ReplicateIfAvailableOrBusy();

        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        volatile long uiCtrl;
    };

}  // namespace BSResource

// src: PC_PDB_2019 0x141c91440
template <>
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>*
BSResource::Entry<BGSCombinedCellGeometryDB::Data*,
                  BSResource::EntryDBTraits<BGSCombinedCellGeometryDB::DBTraits,
                                            BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits> >::CArgs>::
    ReplicateIfAvailableOrBusy()
{
    Entry* pResult = 0;
    unsigned int uiCtrl = this->uiCtrl;
    unsigned int uiState = uiCtrl & STATE_MASK;
    while (uiState == 0x10000000 || uiState == 0x20000000 || uiState == 0x30000000 || uiState == 0x40000000) {
        unsigned int uiPrev = CompareExchange(this->uiCtrl, uiCtrl + 1, uiCtrl);
        if (uiPrev == uiCtrl)
            pResult = this;
        uiCtrl = uiPrev;
        uiState = uiCtrl & STATE_MASK;
        if (pResult)
            break;
    }
    return pResult;
}
}   // namespace ns_BSResource_Entry_ReplicateIfAvailableOrBusy_NiNode

// @f4 0x141c91490  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Request_char {
// BSResource_EntryDB_BSModelDB_DBTraits_Request_char: forwards a request to BSResource_EntryDBBase_Request_BSModelDB_char on the owner's member, adding a value that BSResource_ID_ctor_char_BSResourceID builds in
// a local buffer; when the answer is 6, also calls the function the global BSResource_IEntryDB_QRequestQueuedCB_instance points to. Returns the answer.
// The owner, its member and the buffer are private stand-ins in own words.

struct Buffer
{
    uint8_t unknown000[0x10];
};

class Value;

struct Member
{
    uint8_t unknown000[0x8];
};

struct Owner
{
    uint8_t unknown000[0x100];
    Member member;
};

Value* BSResource_ID_ctor_char_BSResourceID(Buffer* buffer);
uint32_t BSResource_EntryDBBase_Request_BSModelDB_char(Member* member, void* first, Value* value, void* second, bool flag, uint32_t number, void* third);
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDB_BSModelDB_DBTraits_Request_char(Owner* owner, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, void* aArgs)
{
    Buffer buffer;
    uint32_t result = BSResource_EntryDBBase_Request_BSModelDB_char(&owner->member, apNameText, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    return result;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Request_char

// @f4 0x141c91520  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BSModelDB_char_NiPointer_NiNode {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BSModelDB_char(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BSModelDB_char_NiPointer_NiNode(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BSModelDB_char(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BSModelDB_char_NiPointer_NiNode

// @f4 0x141c91590  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class NiNode;
template<class T> class NiPointer;
namespace BSModelDB { struct DBTraits; }
namespace BSResource {
template<class Traits> class EntryDB;
template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
template<class Payload, class Args> class Entry;
template<class T, class DB> class RHandleType;
template<class Handle, unsigned Capacity> class Streamer;
typedef EntryDB<BSModelDB::DBTraits> ModelDBType;
typedef EntryDBTraits<BSModelDB::DBTraits, ModelDBType>::CArgs ModelArgs;
typedef RHandleType<Entry<NiPointer<NiNode>, ModelArgs>, ModelDBType> ModelHandle;
typedef Streamer<ModelHandle, 4096> ModelStreamer;


enum { RequestCapacity = 4096, TableCapacity = 2 * RequestCapacity };

struct ResourceEntry {
    unsigned file, extension, directory;
    volatile unsigned control;
    bool queued() const {
        unsigned state = control & 0x70000000;
        return state != 0x30000000 && state != 0x40000000 && state != 0x50000000;
    }
};

struct StreamRequest {
    uint64_t keyHigh, keyLow;
    unsigned priority() const { return unsigned(keyHigh >> 32); }
    void setPriority(unsigned value) {
        keyHigh = (keyHigh & 0xffffffffULL) | (uint64_t(value) << 32);
    }

    StreamRequest *left, *right, **root;
    uintptr_t parentAndBlack;
    StreamRequest** slot;
    ResourceEntry* entry;

    StreamRequest* parent() const {
        return reinterpret_cast<StreamRequest*>(parentAndBlack & ~uintptr_t(1));
    }
    StreamRequest* successor() {
        StreamRequest* child = this;
        StreamRequest* result = 0;
        if (right) {
            result = right;
            while (result->left) {
                result = result->left;
            }
        } else {
            for (StreamRequest* up = parent(); up && !result;) {
                if (up->left == child) {
                    result = up;
                } else {
                    child = up;
                    up = up->parent();
                }
            }
        }
        return result;
    }
    bool active() const { return entry && entry->queued(); }
};

struct RequestList {
    StreamRequest* head;
    RequestList() : head(0) {}
    void push(StreamRequest* r) {
        StreamRequest* previous = head;
        head = r;
        r->right = previous;
    }
};

struct SpinWait {
    unsigned count;
    SpinWait() : count(0) {}
    void wait() {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock {
    long value;
    void acquire() {
        SpinWait spin;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            spin.wait();
        }
        _mm_mfence();
    }
    void release() {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }
};

struct QueueGuard {
    BSNonReentrantSpinLock* lock;
    QueueGuard(BSNonReentrantSpinLock& mutex) : lock(&mutex) { lock->acquire(); }
    void release() {
        if (lock) {
            lock->release();
        }
    }
};

struct IncomingQueue {
    StreamRequest* entries[TableCapacity];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;
};

struct StreamRequestKey {
    const StreamRequest* req;
    StreamRequestKey(const StreamRequest* p) : req(p) {}
    bool operator<(const StreamRequestKey& other) const {
        return (req->keyHigh < other.req->keyHigh) |
               ((req->keyHigh == other.req->keyHigh) & (req->keyLow < other.req->keyLow));
    }
};

extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_NiNode;
extern StreamRequest* BSTIntrusiveRBTree_Search_NiNode(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_NiNode(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_NiNode(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_NiNode(ModelStreamer*, StreamRequest**);

template<> class Streamer<ModelHandle, 4096> {
public:
    void Reschedule(unsigned aOld, unsigned aNew);
    StreamRequest* pTableA[TableCapacity];
    struct {
        StreamRequest requestPool[RequestCapacity];
        IncomingQueue incoming, freeRequests;
    } Queue;
    unsigned char CArgsA[RequestCapacity][24];
    BSNonReentrantSpinLock SchedProtect;
    __declspec(align(64)) StreamRequest RescheduleSearchRequest;
    unsigned IDGen;
    StreamRequest *pRoot, *pLowest, *pTombstone;
    unsigned TableActive;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_NiNode);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(pLowest)) {
            pLowest = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_NiNode(&pRoot, item, &result);
    }
    void retire(StreamRequest* item, RequestList& pdead) {
        StreamRequest* const& tombstone = pTombstone;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = pdead.head;
        item->slot = 0;
        --TableActive;
        pdead.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!pTableA[probe] || pTableA[probe] == pTombstone) {
                slot = probe;
            }
            --remaining;
            probe = (5 * probe + 1) & (TableCapacity - 1);
        }
        return slot;
    }
    void indexRequest(StreamRequest* item) {
        unsigned slot =
            findFreeSlot((reinterpret_cast<uintptr_t>(item->entry) >> 4) & (TableCapacity - 1));
        item->slot = &pTableA[slot];
        *item->slot = item;
        ++TableActive;
    }
};

// src: PC_PDB_2019 0x141c91590
void ModelStreamer::Reschedule(unsigned aOld, unsigned aNew) {
    RequestList pdead;
    {
        QueueGuard guard(SchedProtect);
        RescheduleSearchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequestKey keyAtNewPriority(&RescheduleSearchRequest);
        StreamRequest* item = BSTIntrusiveRBTree_Search_NiNode(pRoot, keyAtNewPriority);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == pLowest) {
                pLowest = next;
            }
            BSTIntrusiveRBTree_Remove_NiNode(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                retire(item, pdead);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(&Queue.incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                insert(entry);
                indexRequest(entry);
            } else {
                pdead.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_NiNode(this, &pdead.head);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_Reschedule_NiNode

// @f4 0x141c91980  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_NiNode {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_NiNode;
extern "C" void BSTIntrusiveRBTree_Insert_NiNode(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x88488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x88488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_NiNode);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_NiNode(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_NiNode

// @f4 0x141c91a40  bscore/bstintrusiverbtree.h:349
namespace ns_BSTIntrusiveRBTree_Search_NiNode {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_NiNode;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_NiNode(TreeNode* apTreeRoot, const TreeKey* const& arKey)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_NiNode);
    while (apTreeRoot) {
        const TreeKey& key = *arKey;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = apTreeRoot ? KeyRef(&apTreeRoot->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_NiNode);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = apTreeRoot;
            best = ref;
        }
        if (key < *ref.key)
            apTreeRoot = apTreeRoot->left;
        else if (key > *ref.key)
            apTreeRoot = apTreeRoot->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_NiNode

// @f4 0x141c91bc0  bsresource/BSResourceEntryDB.h:1377
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_UserFlush {
// RTTI names this virtual slot EntryDB of BSResource::UDBTraits<BSModelDB>.
// It is a plain stub: report no entry.
int BSResource_EntryDB_BSModelDB_DBTraits_UserFlush()
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_UserFlush

// @f4 0x142af4280  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB

// @f4 0x142af4290  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB

// @f4 0x142af42a0  bsmain/BSModelDB.cpp:35
namespace ns_init_BSModelDB_ErrorObjectName {
extern unsigned char BSModelDB_ErrorObjectName[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSModelDB_ErrorObjectName();

void init_BSModelDB_ErrorObjectName()
{
    BSFixedString_ctor_char(BSModelDB_ErrorObjectName, "Meshes\\Marker_Error.NIF");
    atexit_atonexit(atexit_BSModelDB_ErrorObjectName);
}
}   // namespace ns_init_BSModelDB_ErrorObjectName

// @f4 0x142af42d0  bsmain/BSModelDB.cpp:32
namespace ns_init_BSModelDB_NifExt {
extern unsigned char BSModelDB_NifExt[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSModelDB_NifExt()
{
    BSResource_ID_ctor_char_BSResourceID(BSModelDB_NifExt, ".nif");
}
}   // namespace ns_init_BSModelDB_NifExt

// @f4 0x142af42f0  bsmain/BSModelDB.cpp:54
namespace ns_init_BSModelDB_NifID {
extern unsigned char BSModelDB_NifID[];
void BSResource_ID_ctor_char_BSResourceID(void*, const char*);

void init_BSModelDB_NifID()
{
    BSResource_ID_ctor_char_BSResourceID(BSModelDB_NifID, ".nif");
}
}   // namespace ns_init_BSModelDB_NifID

// @f4 0x142af4310  bsmain/BSModelDB.cpp:34
namespace ns_init_BSModelDB_bForbidNifErrorMarkers {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSModelDB_bForbidNifErrorMarkers;   // INISetting "bForbidNifErrorMarkers:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSModelDB_bForbidNifErrorMarkers();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bForbidNifErrorMarkers:General": registers it with the INISettingCollection.
// src: STRING "bForbidNifErrorMarkers:General" (the key of the setting at BSModelDB_bForbidNifErrorMarkers)
void InitINISetting_bForbidNifErrorMarkers_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSModelDB_bForbidNifErrorMarkers);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSModelDB_bForbidNifErrorMarkers);
}
}   // namespace ns_init_BSModelDB_bForbidNifErrorMarkers

// @f4 0x142bfe2e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_BSModelDB

// @f4 0x142bfe2f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_BSModelDB

// @f4 0x142bfe300
namespace ns_atexit_BSModelDB_ErrorObjectName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSModelDB_ErrorObjectName;
void BSFixedString_dtor(void *object);

void atexit_BSModelDB_ErrorObjectName() { BSFixedString_dtor(&BSModelDB_ErrorObjectName); }
}   // namespace ns_atexit_BSModelDB_ErrorObjectName

// @f4 0x142bfe310
namespace ns_atexit_BSModelDB_bForbidNifErrorMarkers {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* BSModelDB_bForbidNifErrorMarkers;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bForbidNifErrorMarkers:General" (the key of the setting at BSModelDB_bForbidNifErrorMarkers)
void DestroyINISetting_bForbidNifErrorMarkers_General()
{
	BSModelDB_bForbidNifErrorMarkers = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&BSModelDB_bForbidNifErrorMarkers));
	Setting_dtor(&BSModelDB_bForbidNifErrorMarkers);
}
}   // namespace ns_atexit_BSModelDB_bForbidNifErrorMarkers
