// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string>
#include <vector>
#include <ostream>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include <new>
#include "BSSpinLock.h"
#include <cstring>
#include <stdlib.h>
#include "shared/BSAnimationDBData.h"
#include "shared/BSTAtomicValue.h"
#include "shared/BucketNode.h"
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/GameObject.h"
#include "shared/Group.h"
#include "shared/HandleOwner.h"
#include "shared/Handler.h"
#include "shared/HashEntry.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/IBSTCreator.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/MapEntry.h"
#include "shared/QueuedFile.h"
#include "shared/SlotBlock.h"
#include "shared/ThreadData.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "BSTSingletonImplicit.h"
#include "BSTArray_inst.h"
#include "shared/TableEntry.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "enums/BSResource.h"

// @f4 0x1414a5c00  bsanimation/BShkbHkxDB.cpp:74
struct Obj {
    void* m_value;
};

extern "C" char BShkbGlobalTransitionData_vftable;
extern "C" void hkbBehaviorGraph_GlobalTransitionData_dtor(Obj*);
void BShkbGlobalTransitionData_dtor(Obj* self) { self->m_value = &BShkbGlobalTransitionData_vftable; hkbBehaviorGraph_GlobalTransitionData_dtor(self); }

// @f4 0x1414a5c20  bsanimation/BShkbHkxDB.cpp:77
namespace ns_BSAnimationDBData_dtor {
// The destructor of BSAnimationDBData: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSAnimationDBData {
public:
    virtual ~BSAnimationDBData();
};

BSAnimationDBData::~BSAnimationDBData()
{
}
}   // namespace ns_BSAnimationDBData_dtor

// @f4 0x1414a5c40  bsanimation/BShkbHkxDB.cpp:81
namespace ns_BShkbHkxDBUtils_QHKXExtension {
extern char HkxExtensionSC;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QHKXExtension() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QHKXExtension() const
{
    return &HkxExtensionSC;
}
}   // namespace ns_BShkbHkxDBUtils_QHKXExtension

// @f4 0x1414a5c50  bsanimation/BShkbHkxDB.cpp:83
namespace ns_BShkbHkxDBUtils_QHKTExtension {
extern char HktExtensionSC;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QHKTExtension() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QHKTExtension() const
{
    return &HktExtensionSC;
}
}   // namespace ns_BShkbHkxDBUtils_QHKTExtension

// @f4 0x1414a5c60  bsanimation/BShkbHkxDB.cpp:85
namespace ns_BShkbHkxDBUtils_QTXTExtension {
extern char TxtExtensionSC;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QTXTExtension() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QTXTExtension() const
{
    return &TxtExtensionSC;
}
}   // namespace ns_BShkbHkxDBUtils_QTXTExtension

// @f4 0x1414a5c70  bsanimation/BShkbHkxDB.cpp:88
namespace ns_BShkbHkxDBUtils_QhkxDBDataName {
extern char hkxDBDataName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QhkxDBDataName() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QhkxDBDataName() const
{
    return &hkxDBDataName;
}
}   // namespace ns_BShkbHkxDBUtils_QhkxDBDataName

// @f4 0x1414a5c80  bsanimation/BShkbHkxDB.cpp:90
namespace ns_BShkbHkxDBUtils_QProjecthkxDBDataName {
extern char ProjecthkxDBDataName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDBUtils_QProjecthkxDBDataName() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDBUtils_QProjecthkxDBDataName() const
{
    return &ProjecthkxDBDataName;
}
}   // namespace ns_BShkbHkxDBUtils_QProjecthkxDBDataName

// @f4 0x1414a5c90  bsanimation/BShkbHkxDB.cpp:95
namespace ns_BShkbHkxDBUtils_IsHkxDerivativeDBData {
// The table's second slot resolves the stored value.  src: reasoned name
struct ResolverVTable {
    void* unknown00;
    void* (*Resolve)(void* self);  // 0x08
};

// The object that resolves a value.  src: reasoned name
struct Resolver {
    ResolverVTable* vtable;  // 0x00
};

// The first accepted value.  src: reasoned name
extern "C" void* hkxDBDataName;

// The second accepted value.  src: reasoned name
extern "C" void* ProjecthkxDBDataName;

// Tells whether the resolved value is one of the two accepted ones.
// src: reasoned name
bool Resolver_IsAccepted(Resolver* arDBData)
{
    void* value = arDBData->vtable->Resolve(arDBData);
    return *(void**)value == hkxDBDataName
        || *(void**)value == ProjecthkxDBDataName;
}
}   // namespace ns_BShkbHkxDBUtils_IsHkxDerivativeDBData

// @f4 0x1414a5d60  bsanimation/BShkbHkxDB.cpp:274
namespace ns_BShkbHkxDB_hkxDBData_QProjectData {
namespace BShkbHkxDB {

// src: PC_PDB_2019 (BShkbHkxDB::ProjectDBData), 408 bytes
class ProjectDBData {
public:
    uint8_t m_data[408];
};

// src: PC_PDB_2019 (BShkbHkxDB::hkxDBData), 48 bytes
class hkxDBData {
public:
    virtual ProjectDBData* QProjectData();
};

// No project data is loaded at this point.
// src: PC_PDB_2019 0x1414a5d60
ProjectDBData* hkxDBData::QProjectData()
{
    return NULL;
}

}
}   // namespace ns_BShkbHkxDB_hkxDBData_QProjectData

// @f4 0x1414a5d70  bsanimation/BShkbHkxDB.cpp:249
namespace ns_BShkbHkxDB_hkxDBData_Load_hkStreamReader {
struct hkxDBData;

struct hkxDBData
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void* vf10();
    uint8_t pad8[0x20];
    void* m28; // +0x28
    void Load();
};


void hkxDBData::Load()
{
    m28 = vf10();
}
}   // namespace ns_BShkbHkxDB_hkxDBData_Load_hkStreamReader

// @f4 0x1414a5e70  bsanimation/BShkbHkxDB.cpp:267
namespace ns_BShkbHkxDB_hkxDBData_GetDBDataTypeImpl {
extern unsigned char hkxDBDataName[];

void* BShkbHkxDB_hkxDBData_GetDBDataTypeImpl()
{
    return hkxDBDataName;
}
}   // namespace ns_BShkbHkxDB_hkxDBData_GetDBDataTypeImpl

// @f4 0x1414a61c0  bsanimation/BShkbHkxDB.cpp:469
// Always true (a trivial override).
bool BShkbHkxDB_DBTraits_IsReleasable()
{
    return true;
}

// @f4 0x1414a61d0  bsanimation/BShkbHkxDB.cpp:282
namespace ns_BShkbHkxDB_ProjectDBData_ctor {
// src: PC_PDB_2019 0x1414a61d0
// BShkbHkxDB::ProjectDBData::ProjectDBData()

extern void* BShkbHkxDB_ProjectDBData_vftable_hkLoader[]; // ProjectDBData vtable (hkLoader)
extern void* BShkbHkxDB_ProjectDBData_vftable_BSAnimationDBData[]; // ProjectDBData vtable (BSAnimationDBData)
extern char BSTScatterTableKernel_deadbeef_hkbStateMachine;    // empty-table sentinel, unsigned short keys
extern char BSTScatterTableKernel_deadbeef_BSFixedString_int;    // empty-table sentinel, BSFixedString keys
extern char BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy;    // empty-table sentinel, BSFixedString set

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // BSTArrayHeapAllocator::BSTArrayHeapAllocator
void BSTArrayBase_ctor(BSTArrayBase* base);               // BSTArrayBase::BSTArrayBase

struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Construct()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct BSTScatterTable
{
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;   // +0x0c
    uint32_t free;       // +0x10
    uint32_t lastFree;   // +0x14
    const void* sentinel; // +0x18
    uint64_t allocatorPad;
    void* entries;       // +0x28

    void Construct(const void* emptySentinel)
    {
        capacity = 0;
        free = 0;
        lastFree = 0;
        sentinel = emptySentinel;
        entries = 0;
    }
};

// BSTSmallArray<LoadedBehavior, 1>: inline storage flag in the top bit of the capacity.
struct LoadedBehaviorSmallArray
{
    uint32_t capacityAndLocalFlag; // +0x00
    void* storage;                 // +0x08
    BSTArrayBase base;             // +0x10

    void Construct()
    {
        capacityAndLocalFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }
};

// hkArray: the top bit of the capacity marks storage the array does not own.
struct hkArray
{
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void Construct()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

// A Havok reference-counted pointer; starts out empty.
struct hkRefPtr
{
    void* m_pntr;

    void Construct() { m_pntr = 0; }
};

struct SubgraphIdentifier
{
    uint64_t identifier;

    void SubgraphIdentifier_ctor_BSSubGraphDataTypes(); // SubgraphIdentifier::SubgraphIdentifier
};

struct ProjectDBData
{
    void** hkLoaderVtable;            // +0x00
    int32_t memSizeAndRefCount;       // +0x08
    hkArray loadedData;               // +0x10
    void** animationDBDataVtable;     // +0x20
    void* animationDBDataEntry;       // +0x28
    BSTScatterTable StateMachineTemplateMap; // +0x30
    HeapArray HandleA;                 // +0x60
    BSTScatterTable mNameToVariableID; // +0x78
    BSTScatterTable mNameToEventID;   // +0xa8
    HeapArray EventNamesA;             // +0xd8
    HeapArray PossibleStatesA;         // +0xf0
    BSTScatterTable SyncAnimEvents;   // +0x108
    SubgraphIdentifier Identifier;    // +0x138
    hkRefPtr spAnimationBindingSet;   // +0x140
    hkRefPtr spCharacterPropertyIdMap; // +0x148
    void* phkbProjectData;            // +0x150
    uint32_t uiLoadedState;           // +0x158
    hkRefPtr spLockedSetup;           // +0x160
    hkRefPtr spUnlockedSetup;         // +0x168
    hkRefPtr spGlobalTransitionData;  // +0x170
    LoadedBehaviorSmallArray UniqueBehaviorA; // +0x178
    bool bHasUserControlledClipGenerators; // +0x190

    ProjectDBData* BShkbHkxDB_ProjectDBData_ctor();
};

ProjectDBData* ProjectDBData::BShkbHkxDB_ProjectDBData_ctor()
{
    memSizeAndRefCount = 0xffff0001;
    loadedData.Construct();
    animationDBDataEntry = 0;
    hkLoaderVtable = BShkbHkxDB_ProjectDBData_vftable_hkLoader;
    animationDBDataVtable = BShkbHkxDB_ProjectDBData_vftable_BSAnimationDBData;
    StateMachineTemplateMap.Construct(&BSTScatterTableKernel_deadbeef_hkbStateMachine);
    HandleA.Construct();
    mNameToVariableID.Construct(&BSTScatterTableKernel_deadbeef_BSFixedString_int);
    mNameToEventID.Construct(&BSTScatterTableKernel_deadbeef_BSFixedString_int);
    EventNamesA.Construct();
    PossibleStatesA.Construct();
    SyncAnimEvents.Construct(&BSTScatterTableKernel_deadbeef_BSFixedString_BSTSetKeyValuePolicy);
    Identifier.SubgraphIdentifier_ctor_BSSubGraphDataTypes();
    spAnimationBindingSet.Construct();
    spCharacterPropertyIdMap.Construct();
    phkbProjectData = 0;
    uiLoadedState = 0;
    spLockedSetup.Construct();
    spUnlockedSetup.Construct();
    spGlobalTransitionData.Construct();
    UniqueBehaviorA.Construct();
    bHasUserControlledClipGenerators = false;
    return this;
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_ctor

// @f4 0x1414a6680  bsanimation/BShkbHkxDB.cpp:394
void* BShkbHkxDB_ProjectDBData_QProjectData(void* value)
{
    return value;
}

// @f4 0x1414a6690  bsanimation/BShkbHkxDB.cpp:298
namespace ns_BShkbHkxDB_ProjectDBData_BeginPopulateHandles {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);



namespace BSResource
{
template <class T>
class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class E, class DB>
class RHandleType
{
public:
    E* pEntry;
};
}

namespace BShkbHkxDB
{
struct DBTraits;

typedef BSResource::RHandleType<BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>, BSResource::EntryDB<DBTraits> > HandleT;
typedef BSTArray<HandleT, BSTArrayHeapAllocator> HandleArrayT;

class ProjectDBData
{
public:
    uint8_t pad0[0x60];
    HandleArrayT HandleA;
    uint8_t pad78[0x158 - 0x78];
    volatile long uiLoadedState;

    bool BeginPopulateHandles(HandleArrayT*& arpHandleA);
};

// src: PC_PDB_2019 0x1414a6690
bool ProjectDBData::BeginPopulateHandles(HandleArrayT*& arpHandleA)
{
    bool bResult = _InterlockedCompareExchange(&uiLoadedState, 1, 0) == 0;
    if (bResult)
    {
        arpHandleA = &HandleA;
    }
    else
    {
        arpHandleA = 0;
        unsigned int uiSpin = 0;
        while ((unsigned int)uiLoadedState < 2)
        {
            if (uiSpin < 10000)
            {
                ++uiSpin;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
    }
    return bResult;
}
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_BeginPopulateHandles

// @f4 0x1414a6730  bsanimation/BShkbHkxDB.cpp:318
uint32_t BShkbHkxDB_ProjectDBData_EndPopulateHandles(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x158);
    if (value1 != 1) {
        return value1;
    }
    _mm_mfence();
    *reinterpret_cast<uint32_t*>(self + 0x158) = 2;
    return value1;
}

// @f4 0x1414a6750  bsanimation/BShkbHkxDB.cpp:335
namespace ns_BShkbHkxDB_ProjectDBData_BeginInit {
extern void (__stdcall *imp_Sleep)(unsigned long ms);

// src: PC_PDB_2019 0x1414a6750
namespace BShkbHkxDB {
struct hkxDBData { char pad[0x30]; };
struct ProjectDBData : hkxDBData {
    struct InitData {
        void* pStateMachineTemplateMap; void* pHandleA; void* pNameToVariableID; void* pNameToEventID;
        void* pEventNamesA; void* pPossibleStatesA; void* pSyncAnimEvents; void* pIdentifier;
        void* pspAnimationBindingSet; void* pspCharacterPropertyIdMap; void* pspLockedSetup;
        void* pspUnlockedSetup; void* pspGlobalTransitionData; void* pUniqueBehaviorA;
        void* pbHasUserControlledClipGenerators;
    };
    char StateMachineTemplateMap[0x30];
    char HandleA[0x18];
    char mNameToVariableID[0x30];
    char mNameToEventID[0x30];
    char EventNamesA[0x18];
    char PossibleStatesA[0x18];
    char SyncAnimEvents[0x30];
    char Identifier[8];
    char spAnimationBindingSet[8];
    char spCharacterPropertyIdMap[8];
    void* phkbProjectData;
    volatile unsigned int uiLoadedState;
    char pad2[4];
    char spLockedSetup[8];
    char spUnlockedSetup[8];
    char spGlobalTransitionData[8];
    char UniqueBehaviorA[0x18];
    bool bHasUserControlledClipGenerators;
    bool BeginInit(InitData& arInitData);
};

bool ProjectDBData::BeginInit(InitData& arInitData)
{
    bool won = _InterlockedCompareExchange((long*)&uiLoadedState, 3, 2) == 2;
    if (won) {
        arInitData.pStateMachineTemplateMap = StateMachineTemplateMap;
        arInitData.pHandleA = HandleA;
        arInitData.pNameToVariableID = mNameToVariableID;
        arInitData.pNameToEventID = mNameToEventID;
        arInitData.pEventNamesA = EventNamesA;
        arInitData.pPossibleStatesA = PossibleStatesA;
        arInitData.pSyncAnimEvents = SyncAnimEvents;
        arInitData.pIdentifier = Identifier;
        arInitData.pspAnimationBindingSet = spAnimationBindingSet;
        arInitData.pspCharacterPropertyIdMap = spCharacterPropertyIdMap;
        arInitData.pspLockedSetup = spLockedSetup;
        arInitData.pspUnlockedSetup = spUnlockedSetup;
        arInitData.pspGlobalTransitionData = spGlobalTransitionData;
        arInitData.pUniqueBehaviorA = UniqueBehaviorA;
        arInitData.pbHasUserControlledClipGenerators = &bHasUserControlledClipGenerators;
    } else {
        arInitData.pStateMachineTemplateMap = 0; arInitData.pHandleA = 0; arInitData.pNameToVariableID = 0;
        arInitData.pNameToEventID = 0; arInitData.pEventNamesA = 0; arInitData.pPossibleStatesA = 0;
        arInitData.pSyncAnimEvents = 0; arInitData.pIdentifier = 0; arInitData.pspAnimationBindingSet = 0;
        arInitData.pspCharacterPropertyIdMap = 0; arInitData.pspLockedSetup = 0; arInitData.pspUnlockedSetup = 0;
        arInitData.pspGlobalTransitionData = 0; arInitData.pUniqueBehaviorA = 0;
        arInitData.pbHasUserControlledClipGenerators = 0;
        unsigned int spins = 0;
        while (uiLoadedState < 4) {
            if (spins < 10000) {
                ++spins;
                imp_Sleep(0);
            } else {
                imp_Sleep(1);
            }
        }
    }
    return won;
}
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_BeginInit

// @f4 0x1414a68c0  bsanimation/BShkbHkxDB.cpp:383
uint32_t BShkbHkxDB_ProjectDBData_EndInit(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x158);
    if (value1 != 3) {
        return value1;
    }
    _mm_mfence();
    *reinterpret_cast<uint32_t*>(self + 0x158) = 4;
    return value1;
}

// @f4 0x1414a68e0  bsanimation/BShkbHkxDB.cpp:400
namespace ns_BShkbHkxDB_ProjectDBData_GetDBDataTypeImpl {
extern char ProjecthkxDBDataName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbHkxDB_ProjectDBData_GetDBDataTypeImpl() const;
};

const void* BGSProcedureRangeExecState::BShkbHkxDB_ProjectDBData_GetDBDataTypeImpl() const
{
    return &ProjecthkxDBDataName;
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_GetDBDataTypeImpl

// @f4 0x1414a68f0  bsanimation/BShkbHkxDB.cpp:408
namespace ns_BShkbHkxDB_ProjectDBData_LoadImpl {
extern "C" bool BShkbHkxDB_hkxDBData_LoadImpl(void* self);
extern "C" void* hkClass_getName(void* global);
extern "C" void* hkRootLevelContainer_findObjectByType(void* source, void* type, uint32_t flags);

extern "C" uint8_t hkbProjectDataClass[];

// The reference-counted object stored at 0x130.  src: reasoned name
union RefWord
{
    volatile long m_iWord;              // 0x08
    struct
    {
        unsigned short m_uRefCount;    // 0x08
        unsigned short m_uFlags;       // 0x0a
    };
};

struct RefTarget
{
    uint8_t m_auGap00[8];
    RefWord m_uRefWord;           // 0x08
    uint8_t m_auGap0c[0x1c];
    uint8_t m_uState28;           // 0x28
};

// src: reasoned name — atomically increments the low 16 bits, preserving the high 16.
inline void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do
    {
        old = *word;
        next = (old & ~0xFFFF) | ((old + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// The object being resolved.  src: reasoned name
struct ProjectDBData
{
    uint8_t m_auGap00[8];
    void* m_pField08;       // 0x08
    uint8_t m_auGap10[0x120];
    RefTarget* SyncAnimEvents_pTable; // 0x130
};

// src: reasoned name — resolves and references the target of the resolver.
bool BShkbHkxDB_ProjectDBData_LoadImpl(ProjectDBData* self)
{
    bool ok = BShkbHkxDB_hkxDBData_LoadImpl(self);
    if (ok)
    {
        void* source = self->m_pField08;
        RefTarget* target;
        if (source)
            target = (RefTarget*)hkRootLevelContainer_findObjectByType(source,
                                                hkClass_getName(hkbProjectDataClass), 0);
        else
            target = NULL;

        self->SyncAnimEvents_pTable = target;
        if (target)
        {
            if (target->m_uRefWord.m_uFlags != 0)
                IncrementRef(&target->m_uRefWord.m_iWord);

            self->SyncAnimEvents_pTable->m_uState28 = 2;
            return true;
        }
    }
    return ok;
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_LoadImpl

// @f4 0x1414a69b0  bsanimation/BShkbHkxDB.cpp:130
namespace ns_BShkbHkxDB_NameContext_ctor {
struct NameContext;

struct NameContext
{
	char pad00[0x108];
	unsigned __int64 pName;
};

extern unsigned __int64 sHkxDBNameContextPrefixS_uValue_str;
unsigned __int64 BSResource_PrepareName(NameContext*, unsigned int, unsigned __int64, unsigned __int64);

NameContext* BShkbHkxDB_NameContext_ctor(NameContext* apThis, unsigned __int64 apNameText)
{
	unsigned __int64 prepareName = BSResource_PrepareName(apThis, 0x104, apNameText, sHkxDBNameContextPrefixS_uValue_str);
	apThis->pName = prepareName;
	return apThis;
}
}   // namespace ns_BShkbHkxDB_NameContext_ctor

// @f4 0x1414a69f0  bsanimation/BShkbHkxDB.cpp:476
namespace ns_BShkbHkxDB_InitSDM {
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

namespace BSResource
{
    class Location;

    class IEntryDB
    {
    public:
        uint8_t unk00[0x100];
        Location* locationRoot; // 0x100
    };

    void GetLocationRoot(Location*& root, bool allowCreate);
    void RegisterDBForExtension(uint32_t ext, IEntryDB* db);
}

namespace AnimationSystemUtils
{
    void BSAnimationInitSDM();
}

extern BSResource::IEntryDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BShkbHkxDB[];
extern uint32_t HkxID_uiExt;
extern uint32_t TxtID_uiExt;
extern uint32_t HktID_uiExt;

BSResource::IEntryDB* BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor(void* buffer);

namespace BShkbHkxDB
{
    // src: PC_PDB_2019 0x1414a69f0
    void InitSDM()
    {
        AllocationContextScope scope;
        scope.Enter(0x73);

        BSResource::Location* proot = 0;
        BSResource::GetLocationRoot(proot, false);

        BSResource::IEntryDB* db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (!db)
        {
            db = BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BShkbHkxDB);
            BSTSingletonSDMBase_pinstanceS_BShkbHkxDB = db;
        }
        db->locationRoot = proot;

        BSResource::RegisterDBForExtension(HkxID_uiExt, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
        BSResource::RegisterDBForExtension(TxtID_uiExt, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
        BSResource::RegisterDBForExtension(HktID_uiExt, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
        AnimationSystemUtils::BSAnimationInitSDM();

        scope.Leave();
    }
}
}   // namespace ns_BShkbHkxDB_InitSDM

// @f4 0x1414a6ab0  bsanimation/BShkbHkxDB.cpp:500
namespace ns_BShkbHkxDB_KillSDM {
struct HandleEntry;

extern int HkxID_uiExt;
extern int HktID_uiExt;

struct Manager
{
    virtual void unk00(int arg);
};

extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_UnregisterDBExtension(int key, uint64_t* value);
void BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(void*, void*);
void AnimationSystemUtils_BSAnimationKillSDM();

void BShkbHkxDB_KillSDM()
{
    uint64_t pDB;
    char* ptr;
    BSResource_UnregisterDBExtension(HkxID_uiExt, &pDB);
    BSResource_UnregisterDBExtension(HktID_uiExt, &pDB);

    uint64_t count = 0x20;
    ptr = (char*)(*&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x100;
    void* object = ptr + 0x22600;

    for (; count != 0; --count)
        BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(object, &ptr);

    Manager* manager = (*reinterpret_cast<Manager**>(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB));
    if (manager != 0)
    {
        manager->unk00(0);
        (*&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) = 0;
    }
    AnimationSystemUtils_BSAnimationKillSDM();
}
}   // namespace ns_BShkbHkxDB_KillSDM

// @f4 0x1414a6b80  bsanimation/BShkbHkxDB.cpp:540
namespace ns_BShkbHkxDB_Request_char {
// src: PC_PDB_2019 0x1414a6b80

class BSAnimationDBData;

namespace BSResource {
enum ErrorCode { RC_OK = 0, RC_NOT_FOUND = 1, RC_PENDING = 6 };

const char* PrepareName(char* apBuffer, unsigned int auiSize, const char* apName, const char* apExtension);

template <class Traits> class EntryDB;

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs;
};

template <class T, class Args>
class Entry;

template <class E, class DB>
class RHandleType {
public:
    RHandleType& operator=(E* apEntry);
    E* pEntry;
};
}

namespace BShkbHkxDB {
struct DBTraits {
    class ArgsType;
};

typedef BSResource::EntryDB<DBTraits> DB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs> EntryType;
typedef BSResource::RHandleType<EntryType, DB> HandleType;

BSResource::ErrorCode Request(const char* apNameText, HandleType& arResult, bool abCreateIfNotExist,
                              unsigned int auiPriority, const DBTraits::ArgsType& arArgs);
}

namespace BSResource {
template <>
class EntryDB<BShkbHkxDB::DBTraits> {
public:
    ErrorCode Request(const char* apName, BShkbHkxDB::HandleType& arResult, bool abCreateIfNotExist,
                      unsigned int auiPriority, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
};
}

extern BShkbHkxDB::DB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern const char* sHkxDBNameContextPrefixS_uValue_str;

// A name buffer and the prepared name in it.
struct PreparedName {
    char acBuffer[0x104];
    const char* pName;
};

// Requests an animation file: first under its prepared name, then as given; failures clear the handle.
BSResource::ErrorCode BShkbHkxDB::Request(const char* apNameText, HandleType& arResult, bool abCreateIfNotExist,
                                          unsigned int auiPriority, const DBTraits::ArgsType& arArgs)
{
    BSResource::ErrorCode eResult = BSResource::RC_NOT_FOUND;
    if (apNameText && *apNameText) {
        PreparedName ctx;
        ctx.pName = BSResource::PrepareName(ctx.acBuffer, 0x104, apNameText, sHkxDBNameContextPrefixS_uValue_str);
        eResult = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->Request(ctx.pName, arResult, abCreateIfNotExist, auiPriority, arArgs);
        if (eResult == BSResource::RC_NOT_FOUND)
            eResult = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->Request(apNameText, arResult, abCreateIfNotExist, auiPriority, arArgs);
        if (eResult != BSResource::RC_OK && eResult != BSResource::RC_PENDING)
            arResult = 0;
    }
    return eResult;
}
}   // namespace ns_BShkbHkxDB_Request_char

// @f4 0x1414a6c70  bsanimation/BShkbHkxDB.cpp:585
namespace ns_BShkbHkxDB_Request_ID {
class BSAnimationDBData;
namespace BShkbHkxDB
{
    struct DBTraits
    {
        // src: PC_PDB_2019 (BShkbHkxDB::DBTraits::ArgsType, 16 bytes)
        class ArgsType
        {
        public:
            bool* pLoadedToken;
            BSFixedString DBDataType;
        };
    };
}

namespace BSResource
{
    // Result of a resource request. // src: PC_PDB_2019 (enum name); the values are reasoned from the callers.
    enum ErrorCode
    {
        RC_OK = 0,
        RC_INVALID_ID = 1,
        RC_FAILED = 6
    };

    // A file name and extension, as two 32-bit keys. // src: PC_PDB_2019 (BSResource::FileID)
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    // A file and its directory. // src: PC_PDB_2019 (BSResource::ID, 12 bytes)
    struct ID : public FileID
    {
        unsigned int uiDir;
    };

    struct EntryBase
    {
    };

    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        RHandleType& operator=(T_Entry* apEntry);

        T_Entry* pEntry;
    };

    typedef RHandleType<HkxEntry, EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
}

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();
namespace BShkbHkxDB
{
    BSResource::ErrorCode Request(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
        unsigned int auiPriority, const DBTraits::ArgsType& arArgs);
}

namespace BSResource
{
    template <class T_Traits>
    struct EntryDBBase
    {
    private:
        friend ErrorCode BShkbHkxDB::Request(const ID&, HkxHandle&, bool, unsigned int, const BShkbHkxDB::DBTraits::ArgsType&);
        ErrorCode Request(const char* apName, const ID& arID, HkxHandle& arResult, bool abAllowSearch,
            unsigned int auiPriority, const BShkbHkxDB::DBTraits::ArgsType& arArgs);
    public:
        ErrorCode Request(const ID& arID, HkxHandle& arResult, bool abAllowSearch, unsigned int auiPriority,
            const BShkbHkxDB::DBTraits::ArgsType& arArgs)
        {
            ErrorCode eResult = Request(0, arID, arResult, abAllowSearch, auiPriority, arArgs);
            if (eResult == RC_FAILED)
                BSResource_IEntryDB_QRequestQueuedCB_instance();
            return eResult;
        }
    };

    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// void (*instance)(): hook called when a request fails
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    }
}

// src: PC_PDB_2019 0x1414a6c70
BSResource::ErrorCode BShkbHkxDB::Request(const BSResource::ID& arID, BSResource::HkxHandle& arResult, bool abAllowSearch,
    unsigned int auiPriority, const DBTraits::ArgsType& arArgs)
{
    BSResource::ErrorCode eResult = BSResource::RC_INVALID_ID;
    if (!((((unsigned __int64)arID.uiExt << 32) | arID.uiFile) == 0 && arID.uiDir == 0))
    {
        eResult = BSResource::EntryDB<DBTraits>::QInstance()->Request(arID, arResult, abAllowSearch, auiPriority, arArgs);
        if (eResult != BSResource::RC_OK && eResult != BSResource::RC_FAILED)
            arResult = 0;
    }
    return eResult;
}
}   // namespace ns_BShkbHkxDB_Request_ID

// @f4 0x1414a6f00  bsanimation/BShkbHkxDB.cpp:663
namespace ns_BShkbHkxDB_PurgeCache {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases_bool(void*, uint32_t);

void BShkbHkxDB_PurgeCache(bool abMemoryPass)
{
    BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases_bool(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB, abMemoryPass);
}
}   // namespace ns_BShkbHkxDB_PurgeCache

// @f4 0x1414a6f20  bsanimation/BShkbHkxDB.cpp:672
namespace ns_BShkbHkxDB_QueuedHandles_ctor {
enum IO_TASK_PRIORITY {
    IO_TASK_PRIORITY_LOW = 0
};

struct QueuedFile;

struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
    void* pArg;
    void* pCallback;
};

extern const void* const BSQueuedResourceCollection_vftable_BShkbHkxDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BShkbHkxDB_IEntryDB[];
extern const void* const BShkbHkxDB_QueuedHandles_vftable_QueuedFile[];
extern const void* const BShkbHkxDB_QueuedHandles_vftable_BSResource[];

void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, IO_TASK_PRIORITY priority, QueuedFile* parent, bool arg3);

void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: PC_PDB_2019 0x1414a6f20
QueuedHandles* BShkbHkxDB_QueuedHandles_QueuedHandles(QueuedHandles* handles, IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, false);
    handles->vtable = BSQueuedResourceCollection_vftable_BShkbHkxDB_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BShkbHkxDB_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = BShkbHkxDB_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BShkbHkxDB_QueuedHandles_vftable_BSResource;
    handles->pArg = nullptr;
    handles->pCallback = nullptr;
    return handles;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_ctor

// @f4 0x1414a7010  bsanimation/BShkbHkxDB.cpp:699
namespace ns_BShkbHkxDB_QueuedHandles_AddRequest_BSResource {
namespace BSResource {
enum ErrorCode { Success, NotFound, Busy = 6 };
struct ID {
  unsigned file, extension, directory;

  unsigned __int64 fileKey() const {
    return (static_cast<unsigned __int64>(extension) << 32) | file;
  }
};
struct EntryBase;
struct Cursor;
} // namespace BSResource
using namespace BSResource;
extern BSFixedString *BSFixedString_ctor(BSFixedString *) throw();
extern BSFixedString *BSFixedString_ctor_3(BSFixedString *, BSFixedString *) throw();
extern BSFixedString *BSFixedString_ctor_2(BSFixedString *,
                                    const BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
struct OwnedFixedString {
  BSFixedString value;
  explicit OwnedFixedString(const BSFixedString &src) {
    BSFixedString_ctor_2(&value, &src);
  }
  explicit OwnedFixedString(BSFixedString &&other) {
    BSFixedString_ctor_3(&value, &other);
  }
  ~OwnedFixedString() { BSFixedString_dtor(&value); }
};
struct EntryQueue {
  char queue[24];
};
extern void BSResource_EntryQueue_Push_BSAnimationDBData(EntryQueue *, EntryBase *) throw();

namespace BShkbHkxDB {
struct DBTraits {
  struct ArgsType {
    bool *pLoadedToken;
    OwnedFixedString DBDataType;
    ArgsType(const BSFixedString &kind) : pLoadedToken(0), DBDataType(kind) {
      if (pLoadedToken)
        *pLoadedToken = false;
    }
  };
};
} // namespace BShkbHkxDB
typedef BShkbHkxDB::DBTraits::ArgsType RequestArgs;
struct Cache {
  char table[24];
};
struct EntryDBBase {
  char entryDB[0x80];
  Cache ECache;
  char cacheStorage[0x22600 - 0x80 - sizeof(Cache)];
  struct {
    EntryQueue Buckets[32];
    volatile unsigned uiStep;
    void Push(EntryBase *entry, unsigned delay) {
      delay += uiStep;
      delay &= 31;
      BSResource_EntryQueue_Push_BSAnimationDBData(&Buckets[delay], entry);
    }
  } ReleaseQueue;
};
struct EntryDB {
  char database[0x100];
  EntryDBBase base;
};
extern EntryDB *BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase *) throw();

struct Handle {
  EntryBase *pEntry;
  Handle() : pEntry(0) {}
  Handle(Handle &&other) throw() : pEntry(other.pEntry) { other.pEntry = 0; }
  static void Release(EntryBase *pEntry) {
    if (pEntry) {
      EntryDB *db = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
      if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
        db->base.ReleaseQueue.Push(pEntry, 31);
    }
  }
  ~Handle() throw() { Release(pEntry); }
  void adopt(EntryBase *next) {
    EntryBase *old = pEntry;
    pEntry = next;
    Release(old);
  }
  void reset(EntryBase *value) {
    if (value != pEntry) {
      EntryBase *old = pEntry;
      pEntry = value;
      Release(old);
    }
  }
};
struct HandleEntry {
  Handle handle;
  OwnedFixedString name;
  unsigned nextBusy;
  HandleEntry(Handle &&h, BSFixedString &&n) throw()
      : handle(static_cast<Handle &&>(h)),
        name(static_cast<BSFixedString &&>(n)), nextBusy(~0u) {}
  HandleEntry(HandleEntry &&other) throw()
      : handle(static_cast<Handle &&>(other.handle)),
        name(other.name.value),
        nextBusy(other.nextBusy) {
    other.nextBusy = ~0u;
  }
};

struct HandleArray {
  unsigned capacity;
  union {
    char local[48];
    HandleEntry *heap;
  } storage;
  BSTArrayBase count;
  HandleEntry *data() {
    return capacity & 0x80000000
               ? reinterpret_cast<HandleEntry *>(storage.local)
               : storage.heap;
  }
};
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor *) throw();
struct Reader {
  Cursor *cursor;
  ~Reader() throw() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(cursor); }
};

extern Reader BSResource_SDirectory2_GetReader() throw();
extern bool BSResource_SDirectory2_Exists(Cursor *, const ID &) throw();
struct CursorInitializer {
  Reader &reader;
  explicit CursorInitializer(Reader &r) : reader(r) {}
};
extern EntryBase *BSResource_REntryCache_Acquire_lambda_4bc9d576(void *, const ID &,
                                const CursorInitializer &) throw();
extern ErrorCode BSResource_EntryDBBaseUtil_RequestEntryAction(void *, EntryBase *, int &, unsigned) throw();
extern ErrorCode BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(void *, const char *, EntryBase *, unsigned,
                               const RequestArgs &) throw();

extern unsigned BSTArray_Add_BShkbHkxDB_48(HandleArray *, HandleEntry &&) throw();
extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

extern EntryBase *BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(Cache *, const ID &,
                                void (*)(const EntryBase &)) throw();
extern EntryBase *BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(Cache *, const ID &) throw();
extern void BSResource_REntryCache_NoOpFunctor_BSAnimationDBData(const EntryBase &);
extern __declspec(thread) unsigned etMemContextS;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x73; }
  ~MemoryContext() { etMemContextS = previous; }
};
namespace BShkbHkxDB {
class QueuedHandles {
  char taskHeader[15];
  unsigned char priority;
  char collection[0x78 - 16];
  unsigned uiBusyCount;
  int ePreviousPriority;
  bool bWarnOnError;
  HandleArray HandlesA;
  unsigned BusyList;
  static __forceinline ErrorCode
  RequestEntry(EntryDBBase *db, const char *name, EntryBase *entry,
               const RequestArgs &arArgs, Handle &h, unsigned requestPriority) {
    int action = 0;
    ErrorCode requested = BSResource_EntryDBBaseUtil_RequestEntryAction(db, entry, action, requestPriority);
    h.adopt(entry);
    if (action == 1)
      requested = BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(db, name, entry, requestPriority, arArgs);
    return requested;
  }
  static __forceinline ErrorCode request(EntryDBBase *db, const char *name,
                                         const RequestArgs &arArgs, Handle &h,
                                         unsigned requestPriority,
                                         bool allowSearch,
                                         const ID &aID) throw() {
    ErrorCode result = NotFound;
    EntryBase *entry;
    if (allowSearch)
      entry = BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(&db->ECache, aID, BSResource_REntryCache_NoOpFunctor_BSAnimationDBData);
    else if (!(entry = BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(&db->ECache, aID))) {
      Reader reader = BSResource_SDirectory2_GetReader();
      if (BSResource_SDirectory2_Exists(reader.cursor, aID))
        entry = BSResource_REntryCache_Acquire_lambda_4bc9d576(&db->ECache, aID, CursorInitializer(reader));
    }
    if (entry) {
      if (entry == h.pEntry)
        h.reset(0);
      result = RequestEntry(db, name, entry, arArgs, h, requestPriority);
      if (result == Busy)
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
  }
  __forceinline unsigned addHandle(Handle &h, BSFixedString &&name) throw() {
    return BSTArray_Add_BShkbHkxDB_48(&HandlesA,
                         HandleEntry(static_cast<Handle &&>(h),
                                     static_cast<BSFixedString &&>(name)));
  }
  __forceinline void addReady(Handle &h, BSFixedString &&name) throw() {
    if (h.pEntry)
      addHandle(h, static_cast<BSFixedString &&>(name));
  }
  __forceinline void addBusy(Handle &h, BSFixedString &&name) throw() {
    if (h.pEntry) {
      unsigned index = BSTArray_Add_BShkbHkxDB_48(
          &HandlesA, HandleEntry(static_cast<Handle &&>(h),
                                 static_cast<BSFixedString &&>(name)));
      ++uiBusyCount;
      HandlesA.data()[index].nextBusy = BusyList;
      BusyList = index;
    }
  }

public:
  bool AddRequest(const ID &arID, bool abAllowSearch,
                  const BSFixedString &arDBDataType);
};

} // namespace BShkbHkxDB
// src: PC_PDB_2019 0x1414a7010
bool BShkbHkxDB::QueuedHandles::AddRequest(const ID &arID, bool abAllowSearch,
                                           const BSFixedString &arDBDataType) {
  MemoryContext context;
  bool accepted = true;
  Handle h;
  RequestArgs args(arDBDataType);
  unsigned requestPriority = priority;
  ErrorCode result = NotFound;
  if (arID.fileKey() || arID.directory)
    result = request(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->base, 0, args, h, requestPriority,
                     abAllowSearch, arID);
  if (result != Success && result != Busy)
    h.reset(0);
  switch (result) {
  case Success: {
    BSFixedString storage;
    addReady(h, static_cast<BSFixedString &&>(*BSFixedString_ctor(&storage)));
    BSFixedString_dtor(&storage);
    break;
  }
  case Busy: {
    BSFixedString storage;
    addBusy(h, static_cast<BSFixedString &&>(*BSFixedString_ctor(&storage)));
    BSFixedString_dtor(&storage);
    break;
  }
  default:
    accepted = false;
  }
  return accepted;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_AddRequest_BSResource

// @f4 0x1414a7990  bsanimation/BShkbHkxDB.cpp:759
namespace ns_BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed {
class BSFixedString;
class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy> class BSStringT {
    T buffer[N];
    T *pString;
    unsigned short sLen, sMaxLen;

public:
    BSStringT(const char *apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    bool Set(const char *apString, unsigned __int64 auiMaxLen);
    const char *c_str() const { return pString ? pString : ""; }
    unsigned int Length() const {
        return sLen == 65535 ? unsigned(strlen(pString)) : sLen;
    }
    void SetAt(unsigned __int64 auiIndex, T aChar) {
        if (pString && auiIndex < Length())
            pString[auiIndex] = aChar;
    }
};

extern const BSFixedString hkxDBDataName;

class BShkbHkxDB {
public:
    class QueuedHandles {
    public:
        bool AddRequest(const char *apNameText, bool abAllowSearch, const BSFixedString &arDBDataType);
        bool AddhkxRequestExtensionFixed(const char *apFilename);
    };
};

// src: PC_PDB_2019 0x1414a7990
bool BShkbHkxDB::QueuedHandles::AddhkxRequestExtensionFixed(const char *apFilename) {
    BSStringT<char, 260, FixedLengthMemoryManagementPol> filenameToRequest(apFilename);
    if (filenameToRequest.Length())
        filenameToRequest.SetAt((unsigned __int64)filenameToRequest.Length() - 1, 't');
    bool result = AddRequest(filenameToRequest.c_str(), false, hkxDBDataName);
    if (filenameToRequest.Length())
        filenameToRequest.SetAt((unsigned __int64)filenameToRequest.Length() - 1, 'x');
    if (!result)
        result = AddRequest(filenameToRequest.c_str(), false, hkxDBDataName);
    return result;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_AddhkxRequestExtensionFixed

// @f4 0x1414a7b30  bsanimation/BShkbHkxDB.cpp:679
namespace ns_BShkbHkxDB_QueuedHandles_GenerateKey {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BShkbHkxDB {
class QueuedHandles {
public:
    virtual void GenerateKey();
    QueueKey key;
};
}

// src: PC_PDB_2019 0x1414a7b30
void BShkbHkxDB::QueuedHandles::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(2) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_GenerateKey

// @f4 0x1414a7b80  bsanimation/BShkbHkxDB.cpp:686
namespace ns_BShkbHkxDB_QueuedHandles_SetCallback {
struct QueuedHandles;

struct QueuedHandles
{
	char pad00[0xd0];
	unsigned __int64 pArg;
	unsigned __int64 pCallback;
    void SetCallback(unsigned __int64 auiArg1, unsigned __int64 auiArg2);
};

void QueuedHandles::SetCallback(unsigned __int64 apArg, unsigned __int64 apCallback)
{
	pArg = apArg;
	pCallback = apCallback;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_SetCallback

// @f4 0x1414a7ba0  bsanimation/BShkbHkxDB.cpp:783
class IAnimationGraphManagerLoadingTask;

void BShkbHkxDB_QueuedHandles_OnErrorImpl(IAnimationGraphManagerLoadingTask*)
{
}

// @f4 0x1414a7bb0  bsanimation/BShkbHkxDB.cpp:790
namespace ns_BShkbHkxDB_QueuedHandles_DoOnCollectionFinished {
struct Callable
{
    virtual void unknown000();
};

struct QueuedHandles
{
    uint8_t unknown000[0xd0];
    Callable* pArg;
    void (*callback)(Callable*);
};

void BShkbHkxDB_QueuedHandles_DoOnCollectionFinished(QueuedHandles* owner)
{
    void (*callback)(Callable*) = owner->callback;
    if (callback != NULL)
        callback(owner->pArg);
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_DoOnCollectionFinished

// @f4 0x1414a7bd0  bsanimation/BShkbHkxDB.cpp:796
namespace ns_BShkbHkxDB_QueuedHandles_TryCompleteTask {
struct QueuedHandles {
    uint8_t unk00[0x78];
    uint32_t uiBusyCount;
};

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_3c21e231(QueuedHandles* self, void* arg);

bool BShkbHkxDB_QueuedHandles_TryCompleteTask(QueuedHandles* self)
{
    void* local;
    BSQueuedResourceCollection_ProcessBusyHandles_lambda_3c21e231(self, &local);
    self->uiBusyCount = 0;
    return true;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_TryCompleteTask

// @f4 0x1414a7c10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BShkbHkxDB_lambda_b8fc041b_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BShkbHkxDB_lambda_b8fc041b_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BShkbHkxDB_lambda_b8fc041b_operator_call

// @f4 0x1414a7c80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbHkxDB_lambda_3c21e231_operator_call {
struct ManagedObject
{
    void* dispatch;
    uint32_t references;
    volatile uint32_t state;
};

struct ObjectRegistry;
struct ObjectManager
{
    ObjectRegistry* GetRegistry()
    {
        const size_t registryOffset = 0x100;
        return reinterpret_cast<ObjectRegistry*>(reinterpret_cast<char*>(this) + registryOffset);
    }
};

extern ObjectManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(ObjectRegistry* registry, ManagedObject* object);

bool BShkbHkxDB_lambda_3c21e231_operator_call(void* visitor, ManagedObject* const& aHandle)
{
    ManagedObject* object = aHandle;
    ObjectManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    const uint32_t state = object->state & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->GetRegistry(), object);
        (void)object->state;
    }
    return true;
}
}   // namespace ns_BShkbHkxDB_lambda_3c21e231_operator_call

// @f4 0x1414a7cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbHkxDB_lambda_3c21e231_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbHkxDB_lambda_3c21e231_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BShkbHkxDB_lambda_3c21e231_helper_func_cdecl

// @f4 0x1414a7d70  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class MemoryManager {
public:
  void *Allocate(size_t, unsigned, bool);
};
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
struct EntryBase;
void BSResource_EntryBase_ctor_BSResourceEntryDB(EntryBase *, const ID &);
struct EntryBase {
  explicit EntryBase(const ID &arID) throw() { BSResource_EntryBase_ctor_BSResourceEntryDB(this, arID); }

  ID NameID;
  BSTAtomicValue<volatile unsigned> Ctrl;
  StreamPtr pStream;
};

template <class Storage, class Args> struct Entry : EntryBase {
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
template <class T> struct EntryDB;
template <class D, class T> struct EntryDBTraits {
  struct CArgs;
};
template <class Traits> struct REntryCache {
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
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
namespace BShkbHkxDB {
struct DBTraits;
}
namespace BSResource {
typedef EntryCacheTraits<
    NiPointer<BSAnimationDBData>,
    EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
extern ResourceEntry BSResource_REntryCache_deadbeef_BSAnimationDBData;
ResourceEntry **BSResource_REntryCache_Search_BSAnimationDBData(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BSAnimationDBData(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BSAnimationDBData(Cache *);

// src: PC_PDB_2019 0x1414a7d70
template <>
template <>
ResourceEntry *Cache::Acquire<void(const ResourceEntry &)>(
    const ID &arID, void (&arFunctor)(const ResourceEntry &)) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BSAnimationDBData(this, arID, &BSResource_REntryCache_deadbeef_BSAnimationDBData);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_BSAnimationDBData;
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
      result = BSResource_REntryCache_Create_BSAnimationDBData(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BSAnimationDBData(this);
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
        ResourceEntry *old = ppTable[i];
        if (old && old != &BSResource_REntryCache_deadbeef_BSAnimationDBData)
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
}   // namespace ns_BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB

// @f4 0x1414a8100  bsresource/bsresourceentrycache.h:415
namespace ns_BSResource_REntryCache_Acquire_lambda_4bc9d576 {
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
    BSAnimationDBData *,
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits>>::CArgs,
    DAP, 64>
    Traits;
typedef Traits::ResourceEntry ResourceEntry;
typedef REntryCache<Traits> Cache;
} // namespace BSResource
class lambda_4bc9d576278549ebf2537419c9bbb321 {
public:
  BSResource::SDirectory2::Cursor *&cursor;
  void operator()(BSResource::ResourceEntry &entry) const {
    BSResource::SDirectory2::Retrieve(*cursor, entry.pStream);
  }
};
namespace BSResource {

extern ResourceEntry BSResource_REntryCache_deadbeef_BSAnimationDBData;
ResourceEntry **BSResource_REntryCache_Search_BSAnimationDBData(Cache *, const ID &, ResourceEntry *);
ResourceEntry *BSResource_REntryCache_Create_BSAnimationDBData(Cache *, const ID &);
void BSResource_REntryCache_RemoveTombstones_BSAnimationDBData(Cache *);

// src: PC_PDB_2019 0x1414a8100
template <>
template <>
ResourceEntry *Cache::Acquire<lambda_4bc9d576278549ebf2537419c9bbb321>(
    const ID &arID, const lambda_4bc9d576278549ebf2537419c9bbb321 &arFunctor) {
  ResourceEntry *result = 0;
  BSSafeSleep spins;
  do {
    AcquireReadCtrl(spins);
    ResourceEntry **slot = BSResource_REntryCache_Search_BSAnimationDBData(this, arID, &BSResource_REntryCache_deadbeef_BSAnimationDBData);
    ResourceEntry *old = 0;
    unsigned reused = 0;
    if (slot) {
      old = *slot;
      reused = old == &BSResource_REntryCache_deadbeef_BSAnimationDBData;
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
      result = BSResource_REntryCache_Create_BSAnimationDBData(this, arID);
      arFunctor(*result);
      if (TableSize > 32 && TombstoneCount > TableSize / 2) {
        BSResource_REntryCache_RemoveTombstones_BSAnimationDBData(this);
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
        if (old && old != &BSResource_REntryCache_deadbeef_BSAnimationDBData)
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
}   // namespace ns_BSResource_REntryCache_Acquire_lambda_4bc9d576

// @f4 0x1414a84b0  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x1414a8520  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hkbStateMachine {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_hkbStateMachine(void (*destroy)(uint64_t* key, uint64_t* value), bool releaseStorage);
};

// Destroys every used slot with the given routine and empties the table, freeing the slot storage when asked to.
void HeapHashMap::BSTScatterTableBase_KillTable_hkbStateMachine(void (*aFunctor)(uint64_t* key, uint64_t* value), bool abFreeMemory)
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                aFunctor(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            GameHeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_hkbStateMachine

// @f4 0x1414a85e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_int {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_int(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_int

// @f4 0x1414a86a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSAnimationDBData {

// src: reasoned
extern void BSFixedString_dtor(void* keyPtr);

// src: reasoned
struct EntryTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t activeCount;
    uint64_t inlineStorage[97];
    TableEntry* entries;

    // src: reasoned
    void ClearEntries(void (*onEntry)(TableEntry*, uint64_t*), bool releaseTable);
};

// ScatterTable::ClearWithCallback  // src: reasoned
void EntryTable::ClearEntries(void (*aFunctor)(TableEntry*, uint64_t*), bool abFreeMemory) {
    TableEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != 0) {
                aFunctor(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        if (abFreeMemory) {
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }

    freeCount = capacity;
    activeCount = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSAnimationDBData

// @f4 0x1414a8740  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_f56b1bd9 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_f56b1bd9

// @f4 0x1414a8a40  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_b8fc041b {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_b8fc041b(Group* self, uint32_t* aFunctor)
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
                    BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, item2, *aFunctor);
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
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_b8fc041b

// @f4 0x1414a8b60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntrya8b60
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntrya8b60* m_next;     // 10

	ScatterEntrya8b60(const BSFixedString& a_key, void* const& a_value, ScatterEntrya8b60* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSAnimationDBData(ScatterEntrya8b60* a_entry, ScatterEntrya8b60* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablea8b60
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntrya8b60* m_eolPtr;   // 10

	ScatterEntrya8b60* BSTScatterTableKernel_GetNewEntry_BSAnimationDBData(ScatterEntrya8b60* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntrya8b60* Find(ScatterEntrya8b60* a_start, const BSFixedString& a_key) const
	{
		ScatterEntrya8b60* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(ScatterEntrya8b60* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTablea8b60::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(ScatterEntrya8b60* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntrya8b60* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntrya8b60(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntrya8b60* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntrya8b60* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAnimationDBData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntrya8b60* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSAnimationDBData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntrya8b60* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntrya8b60), entry, sizeof(ScatterEntrya8b60));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSAnimationDBData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB

// @f4 0x1414a8cd0  bscore/BSTScatterTable.h:1058
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BSAnimationDBData(void* self);
}

struct EntryOwner
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(self, self->entryList_318, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BSAnimationDBData(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB(self, self->entryList_318, index, item, arg3, arg4);
    }
    return result;
}

// @f4 0x1414a8df0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_ProjectDBData {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_ProjectDBData[];
extern const void* const AutoRegisterCreator_vftable_ProjectDBData[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_ProjectDBData(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_ProjectDBData(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_ProjectDBData;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_ProjectDBData;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_ProjectDBData

// @f4 0x1414a8e40  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_hkxDBData {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_hkxDBData[];
extern const void* const AutoRegisterCreator_vftable_hkxDBData[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_hkxDBData(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_hkxDBData(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_hkxDBData;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_hkxDBData;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_hkxDBData

// @f4 0x1414a8e90  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_ProjectDBData {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_ProjectDBData;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_BSAnimationDBData();
void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_ProjectDBData(RegisterObject *self, void *aIdentifier)
{
    self->vtable = &AutoRegisterFactory_vftable_ProjectDBData;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_BSAnimationDBData(&BSTSingletonImplicit_QInstance_BSAnimationDBData()->unk008, aIdentifier, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_ProjectDBData

// @f4 0x1414a8ee0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_hkxDBData {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_hkxDBData[];


struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(void* factories, const BSFixedString& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_hkxDBData(const BSFixedString& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_hkxDBData(const BSFixedString& aIdentifier)
{
    vftable = AutoRegisterFactory_vftable_hkxDBData;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData()->factories, aIdentifier, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_hkxDBData

// @f4 0x1414a8f30  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_ctor {
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BShkbHkxDB {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BShkbHkxDB_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BShkbHkxDB_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BShkbHkxDB* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>
BSQueuedResourceCollection_BShkbHkxDB* ConstructBSQueuedResourceCollection_BShkbHkxDB(BSQueuedResourceCollection_BShkbHkxDB* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BShkbHkxDB_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BShkbHkxDB_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_ctor

// @f4 0x1414a8f80  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BShkbHkxDB_48 {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BShkbHkxDB_48(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BShkbHkxDB_48

// @f4 0x1414a8fb0  bscore/BSTArray.inl:43
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x1414a8fe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSAnimationDBData {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSAnimationDBData(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSAnimationDBData

// @f4 0x1414a9140  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSAnimationDBData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSAnimationDBData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSAnimationDBData

// @f4 0x1414a9240  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSAnimationDBData {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSAnimationDBData(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSAnimationDBData

// @f4 0x1414a9270  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSAnimationDBData {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_BSAnimationDBData
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_BSAnimationDBData(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_BSAnimationDBData::BSTScatterTableEntry_ctor_BSAnimationDBData(void* apNext, const BSFixedString& aKey, void* const& aValue) :
	kName(aKey),
	pB(aValue),
	pA(apNext)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSAnimationDBData

// @f4 0x1414a93b0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BShkbHkxDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BShkbHkxDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BShkbHkxDB

// @f4 0x1414a93e0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_LoadedBehavior_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_LoadedBehavior_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_LoadedBehavior_1_ctor

// @f4 0x1414a9440  bsresource/bsresourceentry.h:140
namespace ns_BSResource_Entry_ctor_BSAnimationDBData {
void BSResource_EntryBase_ctor_BSResourceEntryDB(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor_BSAnimationDBData(void* apArg1)
{
    BSResource_EntryBase_ctor_BSResourceEntryDB(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace ns_BSResource_Entry_ctor_BSAnimationDBData

// @f4 0x1414a94a0  bsresource/BSResourceEntryDB.h:1385
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor {
extern "C" void __fastcall BSResource_IEntryDB_ctor(void* p);
extern "C" void __fastcall BSResource_EntryDBBase_ctor_BShkbHkxDB(void* p);
extern "C" uint8_t BSResource_EntryDB_BShkbHkxDB_DBTraits_vftable[];

struct Derived;
extern "C" Derived* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

struct Base0 {
    void* vtbl;
    uint8_t pad[0xf8];
    Base0() { BSResource_IEntryDB_ctor(this); }
};

struct Base1 {
    uint8_t pad[0x22980];
    Base1() { BSResource_EntryDBBase_ctor_BShkbHkxDB(this); }
};

struct Base2 {
    uint64_t val;
};

struct Derived : public Base0, public Base1, public Base2 {
    // src: reasoned name
    Derived();
};

Derived::Derived() {
    Base2* b = (Base2*)((char*)this + 0x22a80);
    BSTSingletonSDMBase_pinstanceS_BShkbHkxDB = b ? (Derived*)((char*)b - 0x22a80) : 0;
    vtbl = BSResource_EntryDB_BShkbHkxDB_DBTraits_vftable;
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor

// @f4 0x1414a9510  bsresource/BSResourceEntryDB.h:486
namespace ns_BSResource_EntryDBBase_ctor_BShkbHkxDB {
class BSAnimationDBData;
class BShkbHkxDB {public:struct DBTraits {class ArgsType {public:bool* pLoadedToken;BSFixedString DBDataType;};};};
template<class T>struct BSTAtomicValue {T Value;BSTAtomicValue(T value):Value(value){}operator T()const{return Value;}};
struct BSNonReentrantSpinLock {unsigned int value;BSNonReentrantSpinLock():value(0){}};
namespace BSTLocklessQueue {
template<class T,unsigned int N,unsigned int Flag>class __declspec(align(128)) PtrMultiProdCons {
 T* QueueA[N];
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueStart;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueFetched;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueEnd;
 // bscore/bstlocklessqueue.h:191 PC_PDB_2019 measured volatile queue counter.
 __declspec(align(128)) volatile unsigned int uiQueueAlloced;
};
template<class Queue,class T,unsigned int N,unsigned int Flag>class ObjQueueBase {T ObjectA[N];Queue Queued,Free;};
template<class T,unsigned int N,unsigned int Flag>class ObjMultiProdCons:public ObjQueueBase<PtrMultiProdCons<T,N*2,Flag>,T,N,Flag> {};
}
namespace BSResource {
class Location;
struct EntryDBBaseUtil {Location* pRootLocation;unsigned int ResourcePriorityBase;bool bAllowDeadLoadSkipping;EntryDBBaseUtil():pRootLocation(0),ResourcePriorityBase(8),bAllowDeadLoadSkipping(false){}};
template<class T>class EntryDB;
template<class T,class DB>struct EntryDBTraits {struct CArgs {typename T::ArgsType UserArgs;BSFixedString NameText;};};
template<class T,class Args>class Entry;
template<class E,class DB>class RHandleType;
struct DAP {static void* Allocate(unsigned int);};
template<class T,class Args,class Alloc,unsigned int Count>struct EntryCacheTraits {typedef Entry<T,Args> EntryType;};
template<class Traits>class __declspec(align(128)) REntryCache {
public:
 // bsresource/bsresourceentrycache.h:64 PC_PDB_2019 measured Ctrl type.
 BSTAtomicValue<volatile unsigned int> Ctrl;typename Traits::EntryType** ppTable;unsigned int TableSize,TombstoneCount,Active,MaxActive,Misses;
 REntryCache():Ctrl(0){ppTable=static_cast<typename Traits::EntryType**>(DAP::Allocate(64*sizeof(void*)));TableSize=64;TombstoneCount=0;Active=0;MaxActive=16;Misses=0;std::memset(ppTable,0,64*sizeof(void*));}
};
template<class Handle,unsigned int N>struct StreamerTraits;
template<class T,class Args,class DB,unsigned int N>struct StreamerTraits<RHandleType<Entry<T,Args>,DB>,N> {
 struct StreamRequest {unsigned __int64 KeyHigh,KeyLow;StreamRequest* pLeft;StreamRequest* pRight;StreamRequest** ppRoot;unsigned __int64 ParentAndBlack;StreamRequest** ppTableSlot;Entry<T,Args>* pEntry;};
};
template<class Handle,unsigned int N>class Streamer;
template<class T,class Args,class DB,unsigned int N>class __declspec(align(128)) Streamer<RHandleType<Entry<T,Args>,DB>,N> {
 typedef typename StreamerTraits<RHandleType<Entry<T,Args>,DB>,N>::StreamRequest Request;
 Request* pTableA[N*2];
 BSTLocklessQueue::ObjMultiProdCons<Request,N,0> Queue;
 Args CArgsA[N];
 BSNonReentrantSpinLock SchedProtect;
 __declspec(align(64)) Request RescheduleSearchRequest;
 __declspec(align(128)) BSTAtomicValue<unsigned int> IDGen;
 Request* pRoot;Request* pLowest;Request* pTombstone;unsigned int TableActive;
public:Streamer();
};
template<class E>struct EntryQueue {BSNonReentrantSpinLock Lock;E* pHead;E** ppTail;EntryQueue():pHead(0),ppTail(&pHead){}};
template<class E,unsigned int N>struct EntryBucketQueue {EntryQueue<E> Buckets[N];volatile unsigned int uiStep;EntryBucketQueue(){uiStep=0;}~EntryBucketQueue();};
template<class Traits>struct EntryDBBase;
template<class T,class DB>struct __declspec(align(128)) EntryDBBase<EntryDBTraits<T,DB>>:EntryDBBaseUtil,T {
 typedef typename EntryDBTraits<T,DB>::CArgs Args;
 REntryCache<EntryCacheTraits<BSAnimationDBData*,Args,DAP,64>> ECache;
 Streamer<RHandleType<Entry<BSAnimationDBData*,Args>,DB>,1024> EStreamer;
 EntryBucketQueue<Entry<BSAnimationDBData*,Args>,32> ReleaseQueue;
protected:EntryDBBase();
};
// src: PC_PDB_2019 0x1414a9510
template<>EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>::EntryDBBase() {}
static_assert(sizeof(Streamer<RHandleType<Entry<BSAnimationDBData*,EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>::CArgs>,EntryDB<BShkbHkxDB::DBTraits>>,1024>)==140544,"Streamer layout");
static_assert(sizeof(EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits,EntryDB<BShkbHkxDB::DBTraits>>>)==141696,"Entry database layout");
}
}   // namespace ns_BSResource_EntryDBBase_ctor_BShkbHkxDB

// @f4 0x1414a9600
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSAnimationDBData {
void BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationDBData(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSAnimationDBData(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationDBData(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSAnimationDBData

// @f4 0x1414a9620  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationDBData {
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
    void* buf[2048];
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

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationDBData(Ring* r, Entry* e);

struct LockFreeEntryMap {
    Entry entries[1024];
    Ring ring1;
    Ring ring2;

    LockFreeEntryMap();
};

// Initializes the lock-free entry map and enqueues all 1024 free entries.
// src: reasoned name
LockFreeEntryMap::LockFreeEntryMap() {
    for (int i = 0; i < 1024; ++i) {
        BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationDBData(&ring2, &entries[i]);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationDBData

// @f4 0x1414a9800  bscore/bstlocklessqueue.h:193
// A 16 KB byte ring with its counters kept on separate 128-byte lines.
struct PaddedByteRing {
    PaddedByteRing();

    uint8_t buffer[0x4000];
    uint32_t writeHead;
    uint8_t pad4004[0x7c];
    uint32_t readHead;
    uint8_t pad4084[0x7c];
    uint32_t writeTail;
    uint8_t pad4104[0x7c];
    uint32_t readTail;
    uint8_t pad4184[0x7c];
};

// src: reasoned name (clears the ring buffer and its four cache-line padded counters)
PaddedByteRing::PaddedByteRing()
{
    memset(buffer, 0, sizeof(buffer));
    writeHead = 0;
    writeTail = 0;
    readHead = 0;
    readTail = 0;
}

// @f4 0x1414a9840  bsresource/bsresourceentrycache.h:341
namespace ns_BSResource_REntryCache_ctor_BSAnimationDBData {
struct Bucket;

struct TableLock
{
    volatile uint32_t state;

    TableLock() : state(0) {}

    TableLock& operator=(const TableLock& other)
    {
        state = other.state;

        return *this;
    }
};

struct BucketTable
{
    TableLock lock;
    Bucket** buckets;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint32_t growth;
    uint32_t generation;
};

void* BSResource_DAP_Allocate(size_t size);

BucketTable* BSResource_REntryCache_ctor_BSAnimationDBData(BucketTable* table)
{
    table->lock = TableLock();
    const uint32_t initialCapacity = 64;
    Bucket** buckets = static_cast<Bucket**>(BSResource_DAP_Allocate(initialCapacity * sizeof(Bucket*)));
    table->capacity = initialCapacity;
    table->count = 0;
    table->freeCount = 0;
    table->buckets = buckets;
    table->growth = 16;
    table->generation = 0;
    memset(buckets, 0, initialCapacity * sizeof(Bucket*));
    return table;
}
}   // namespace ns_BSResource_REntryCache_ctor_BSAnimationDBData

// @f4 0x1414a98e0  bsresource/bsresourcestreamer.h:441
namespace ns_BSResource_Streamer_ctor_BSAnimationDBData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4000];
    unsigned char m4000;
    uint8_t pad4001[0x1840f];
    unsigned char m1c410;
    uint8_t pad1c411[0x5fef];
    int m22400;
    uint8_t pad22404[0x3c];
    __int64 m22440;
    __int64 m22448;
    void* m22450;
    void* m22458;
    void* m22460;
    void* m22468;
    void* m22470;
    void* m22478;
    int m22480;
    uint8_t pad22484[0x4];
    void* m22488;
    void* m22490;
    void* m22498;
    int m224a0;
};

struct Object2
{
    void* m0;
};

extern "C" {
    extern unsigned char hkxDBDataName[];
    extern unsigned char BSResource_Streamer_deadbeef_BSAnimationDBData[];
    void* memset(void*, int, uint64_t);
}

void BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationDBData(void*);
void BSFixedString_ctor(void*);
void BSFixedString_ctor_2(void*, void*);

void* BSResource_Streamer_ctor_BSAnimationDBData(Object* apArg1)
{
    BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationDBData((uint8_t*)apArg1 + 0x4000);
    int count = 0x3ff;
    Object2* cur = (Object2*)((uint8_t*)apArg1 + 0x1c410);
    uint64_t zero = 0;
    do
    {
        ((Object2*)((uint8_t*)cur - 0x10))->m0 = (void*)zero;
        BSFixedString_ctor_2((uint8_t*)cur - 8, hkxDBDataName);
        BSFixedString_ctor(cur);
        cur = (Object2*)((uint8_t*)cur + 0x18);
        --count;
    } while (count >= 0);

    apArg1->m22400 = (int)zero;
    (&apArg1->m22440)[0] = -1;
    (&apArg1->m22448)[0] = -1;
    apArg1->m22450 = (void*)zero;
    apArg1->m22458 = (void*)zero;
    apArg1->m22460 = (void*)zero;
    apArg1->m22468 = (void*)zero;
    apArg1->m22470 = (void*)zero;
    (&apArg1->m22478)[0] = (void*)zero;
    (&apArg1->m22480)[0] = (int)zero;
    apArg1->m22488 = (void*)zero;
    apArg1->m22498 = BSResource_Streamer_deadbeef_BSAnimationDBData;
    apArg1->m22490 = (void*)zero;
    apArg1->m224a0 = (int)zero;
    (*(void**)&apArg1->m22440) = (void*)zero;
    (*(void**)&apArg1->m22448) = (void*)zero;
    memset(apArg1, 0, 0x4000);
    return apArg1;
}
}   // namespace ns_BSResource_Streamer_ctor_BSAnimationDBData

// @f4 0x1414a9a50
namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct BSFixedString {
    void* pData;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* rhs);

struct ArgsType {
    int64_t unk00;
    BSFixedString unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
ArgsType* BShkbHkxDB_DBTraits_ArgsType_ctor(ArgsType* self, const ArgsType* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_ctor_2(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace ns_BShkbHkxDB_DBTraits_ArgsType_ctor

// @f4 0x1414a9a90  bsresource/BSResourceEntryDB.h:436
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BShkbHkxDB_ArgsType {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSResource_EntryDBTraits_CArgs_ctor_BShkbHkxDB_ArgsType(uint64_t self, uint64_t aNameText, uint64_t arUserArgs)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arUserArgs);
    *reinterpret_cast<uint64_t*>(self) = value1;
    BSFixedString_ctor_2((self + 8), arUserArgs + 0x8);
    BSFixedString_ctor_2(self + 0x10, aNameText);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BShkbHkxDB_ArgsType

// @f4 0x1414a9ad0  bsresource/BSResourceEntryDB.h:440
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BShkbHkxDB {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_ctor_2;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* BSResource_EntryDBTraits_CArgs_ctor_BShkbHkxDB(RefPair* self, const RefPair* arRhs)
{
    self->unk00 = arRhs->unk00;
    BSFixedString_ctor_2((RefPtr*)&self->unk08, (const RefPtr*)&arRhs->unk08);
    BSFixedString_ctor_2((RefPtr*)&self->unk10, (const RefPtr*)&arRhs->unk10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BShkbHkxDB

// @f4 0x1414a9b10  bsmain/BSQueuedResourceCollection.h:109
namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BShkbHkxDB_2 {
struct MoveNode {
    void* data;
    void* handle;
    uint32_t size;
};

void BSFixedString_ctor_3(void* dst, void* src);

MoveNode* BSQueuedResourceCollection_HandleEntry_ctor_BShkbHkxDB_2(MoveNode* dst, MoveNode* aRhs) {
    dst->data = aRhs->data;
    aRhs->data = nullptr;
    BSFixedString_ctor_3(&dst->handle, &aRhs->handle);
    dst->size = aRhs->size;
    aRhs->size = 0xFFFFFFFFu;
    return dst;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_ctor_BShkbHkxDB_2

// @f4 0x1414a9b60  bsmain/BSQueuedResourceCollection.h:104
void BSFixedString_ctor_3(void* apThis, void* apArg);

void** BSQueuedResourceCollection_HandleEntry_ctor_BSAnimationDBData(void** apThis, void** apOther, void* apArg)
{
	apThis[0] = *apOther;
	*apOther = 0;
	BSFixedString_ctor_3(apThis + 1, apArg);
	*reinterpret_cast<int*>(apThis + 2) = -1;
	return apThis;
}

// @f4 0x1414a9bf0  bsanimation/BShkbHkxDB.cpp:143
namespace ns_BShkbHkxDB_StreamAdaptor_ctor {
extern void* BShkbHkxDB_StreamAdaptor_vftable;

struct RefCountedStream
{
    virtual void unk00() = 0;
    virtual void DoOpen() = 0;
    uint32_t unk08Data;
    uint32_t refCount;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct StreamAdaptor
{
    void* vtable;
    uint32_t state;
    uint32_t unk0c;
    RefCountedStream* stream;
    uint64_t uiStreamPos;
};

StreamAdaptor* BShkbHkxDB_StreamAdaptor_ctor(StreamAdaptor* object, RefCountedStream** arpStream)
{
    object->state = 0xffff0001;
    (&object->vtable)[0] = &BShkbHkxDB_StreamAdaptor_vftable;

    object->stream = *arpStream;
    RefCountedStream* stream = *arpStream;

    if (stream != 0)
    {
        uint32_t observed = stream->refCount;
        uint32_t previous;
        uint32_t desired;
        do
        {
            previous = observed;
            desired = previous + 0x1000;
            observed = _InterlockedCompareExchange((long*)&stream->refCount, desired, previous);
        } while (observed != previous);
    }

    object->uiStreamPos = 0;

    RefCountedStream* target = object->stream;
    for (;;)
    {
        uint32_t observed = target->refCount;
        uint32_t desired = observed | 0xe;
        if (_InterlockedCompareExchange((long*)&target->refCount, desired, observed) == observed)
            break;
    }

    target->DoOpen();

    return object;
}
}   // namespace ns_BShkbHkxDB_StreamAdaptor_ctor

// @f4 0x1414a9ce0
namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_dtor {
void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by BSResource_IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear_BShkbHkxDB_48.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear_BShkbHkxDB_48(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void BSResource_IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear_BShkbHkxDB_48(&m_member88, true);
		BSTArrayBase_dtor(&m_memberC0);
		BSResource_IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class LocalQueuedFile : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_dtor();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void LocalQueuedFile::BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_dtor()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace ns_BSQueuedResourceCollection_BSResource_EntryDB_BShkbHkxDB_DBTraits_2_dtor

// @f4 0x1414a9d30  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BShkbHkxDB_48 {
void BSTArray_Clear_BShkbHkxDB_48(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BShkbHkxDB_48(void* apArg1)
{
    BSTArray_Clear_BShkbHkxDB_48(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTArray_dtor_BShkbHkxDB_48

// @f4 0x1414a9d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_dtor {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_dtor(Object* object)
{
    BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(object, true);
    BSTArrayBase_dtor(&object->unknown010);
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x1414a9d70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSAnimationDBData {
void BSTArray_Clear_BSAnimationDBData(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BSAnimationDBData(void* apArg1)
{
    BSTArray_Clear_BSAnimationDBData(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BSAnimationDBData

// @f4 0x1414a9e50  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSAnimationDBData {
struct QueueBlock {
    void* items[128];
    QueueBlock* next; // +0x400
};

struct BlockQueue;
void BSTObjectArenaScrapAlloc_Deallocate(BlockQueue* queue, QueueBlock* block);
void BSTObjectArenaScrapAllocBase_dtor(BlockQueue* queue);

struct BlockQueue {
    void ReleaseBlock(QueueBlock* block)
    {
        QueueBlock* next = block->next;
        if (block == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, block);
        head = next;
    }

    void ReleaseHead()
    {
        QueueBlock* next = head->next;
        if (head == tail) {
            readBlock = 0;
            cursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            cursor = (char*)next;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }

    void* allocator;        // +0x00
    QueueBlock* head;       // +0x08
    QueueBlock** tailLink;  // +0x10
    QueueBlock* tail;       // +0x18
    QueueBlock* freeBlocks; // +0x20
    void* readBlock;        // +0x28
    char* cursor;           // +0x30
    uint32_t count;         // +0x38
};

void BSTObjectArena_dtor_BSAnimationDBData(BlockQueue* queue)
{
    while (queue->count) {
        QueueBlock* block = queue->head;
        queue->cursor += 8;
        if (queue->cursor >= (char*)&block->next)
            queue->ReleaseBlock(block);
        --queue->count;
    }
    while (queue->head)
        queue->ReleaseHead();
    queue->tail = 0;
    queue->readBlock = 0;
    queue->cursor = 0;
    queue->tailLink = &queue->head;
    while (queue->freeBlocks) {
        QueueBlock* next = queue->freeBlocks->next;
        BSTObjectArenaScrapAlloc_Deallocate(queue, queue->freeBlocks);
        queue->freeBlocks = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(queue);
}
}   // namespace ns_BSTObjectArena_dtor_BSAnimationDBData

// @f4 0x1414a9fa0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_hkbStateMachine {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_hkbStateMachine(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_hkbStateMachine(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_hkbStateMachine(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_hkbStateMachine

// @f4 0x1414aa060  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_int {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_int(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BSFixedString_int(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_int(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_int

// @f4 0x1414aa130  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSAnimationDBData {
struct NamedScatterEntry;

// One slot of the table: a BSFixedString key, its value and the chain link.
struct NamedScatterEntry {
    const char* key;
    void* value;
    NamedScatterEntry* next;
};

// A scatter table keyed by BSFixedString whose slots live in a fixed inline buffer.
struct NamedScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    char storage[0x308];
    NamedScatterEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSAnimationDBData(NamedScatterEntry* entry, void** value);
void BSFixedString_dtor(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void BSTScatterTableBase_dtor_BSAnimationDBData(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BSAnimationDBData(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }
        table->capacity = 0;
        table->free = 0;
        table->entries = 0;
        table->lastFree = 0;
    } else {
        table->capacity = 0;
        table->free = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSAnimationDBData

// @f4 0x1414aa2b0
namespace ns_BSTSmallArray_dtor_BShkbHkxDB {
void BSTArray_Clear_BShkbHkxDB_48(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BShkbHkxDB(void* apArg1)
{
    BSTArray_Clear_BShkbHkxDB_48(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BShkbHkxDB

// @f4 0x1414aa2d0
namespace ns_BSTSmallArray_LoadedBehavior_1_dtor {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(uint8_t* field);

void BSTSmallArray_LoadedBehavior_1_dtor(Object* object)
{
    BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(object, true);
    BSTArrayBase_dtor(&object->unknown010);
}
}   // namespace ns_BSTSmallArray_LoadedBehavior_1_dtor

// @f4 0x1414aa470  bsresource/BSResourceEntryDB.h:488
namespace ns_BSResource_EntryDBBase_dtor_BShkbHkxDB {
void BSResource_REntryCache_Clear_BSAnimationDBData(uint64_t);
void BSFixedString_dtor(uint64_t);
void BSResource_DAP_Deallocate(uint64_t);

void BSResource_EntryDBBase_dtor_BShkbHkxDB(int64_t self)
{
    int count = 0x3ff;
    uint64_t* entry = (uint64_t*)(self + 0x22508);
    do {
        entry -= 3;
        BSFixedString_dtor((uint64_t)&entry[1]);
        BSFixedString_dtor((uint64_t)&entry[0]);
        --count;
    } while (count >= 0);
    BSResource_REntryCache_Clear_BSAnimationDBData((uint64_t)(self + 0x80));
    BSResource_DAP_Deallocate((uint64_t)(*(uint64_t *)(self + 0x88)));
}
}   // namespace ns_BSResource_EntryDBBase_dtor_BShkbHkxDB

// @f4 0x1414aa510  bsresource/bsresourceentrycache.h:346
namespace ns_BSResource_REntryCache_dtor_BSAnimationDBData {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk8;
};

void BSResource_REntryCache_Clear_BSAnimationDBData(NiAVObject* object);
void BSResource_DAP_Deallocate(void* unk8);

void BSResource_REntryCache_dtor_BSAnimationDBData(NiAVObject* object)
{
    BSResource_REntryCache_Clear_BSAnimationDBData(object);
    BSResource_DAP_Deallocate(object->unk8);
}
}   // namespace ns_BSResource_REntryCache_dtor_BSAnimationDBData

// @f4 0x1414aa540  bsresource/bsresourcestreamer.h:449
namespace ns_BSResource_Streamer_dtor_BSAnimationDBData {
void BSFixedString_dtor(void* fixedString);

struct Table {
    uint8_t unk00[0x22408];
};

void BSResource_Streamer_dtor_BSAnimationDBData(Table* table)
{
    int i = 0x3ff;
    char* cursor = (char*)table + 0x22408;
    do {
        cursor -= 0x18;
        BSFixedString_dtor(cursor + 8);
        BSFixedString_dtor(cursor);
        --i;
    } while (i >= 0);
}
}   // namespace ns_BSResource_Streamer_dtor_BSAnimationDBData

// @f4 0x1414aa590  Havok/common/base/container/array/hkarray.inl:533
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hkResource_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hkResource_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}

// @f4 0x1414aa600  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbCharacterSetup_dtor_BShkbHkxDB {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbCharacterSetup_dtor_BShkbHkxDB

// @f4 0x1414aa660  Havok/common/base/types/hkrefptr.inl:61
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;
};

// Releases the pointer: drops one reference (deleting the object on the last) and clears it.
void hkRefPtr_hkbAnimationBindingSet_dtor(PackedRefPointer* pointer)
{
    PackedRefObject* object = pointer->object;
    if (object && object->ownerCount)
    {
        long* word = reinterpret_cast<long*>(&object->refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            object->DeleteThis();
    }
    pointer->object = 0;
}

// @f4 0x1414aa6c0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hkbSymbolIdMap_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbSymbolIdMap_dtor

// @f4 0x1414aa770  bsanimation/BShkbHkxDB.cpp:150
namespace ns_BShkbHkxDB_StreamAdaptor_dtor {
// A Havok reference-counted object: the refcount sits at +0x0C and its low bits
// carry the access lock.  src: modding community (Havok)
struct Stream
{
    virtual void DeleteThis(int flag);
    virtual void Lock();
    virtual void Unlock();

    uint32_t m_uFlags08;          // 0x08
    volatile long m_iRefCount;    // 0x0C
};

// The adaptor's reference to one such object.  src: modding community (Havok)
struct HkRefPtr
{
    Stream* m_pObject;  // 0x00

    ~HkRefPtr() throw()
    {
        Stream* object = m_pObject;
        if (object != NULL)
        {
            long oldValue = object->m_iRefCount;
            long expected;
            long newValue;
            do
            {
                expected = oldValue;
                newValue = oldValue - 0x1000;
            } while ((oldValue = _InterlockedCompareExchange(&object->m_iRefCount, newValue, oldValue)) != expected);

            if ((newValue & 0xfffff000) == 0)
                object->DeleteThis(1);
        }
    }
};

extern "C" uint8_t BShkbHkxDB_StreamAdaptor_vftable[];  // src: RTTI - ??_7StreamAdaptor@BShkbHkxDB@@6B@
extern "C" uint8_t hkBaseObject_vftable[];  // src: RTTI - ??_7hkBaseObject@@6B@

// The base object whose destructor restores the base vtable.  src: modding community (Havok)
struct HkBaseObject
{
    void* m_pVtable;  // 0x00

    ~HkBaseObject() throw()
    {
        m_pVtable = hkBaseObject_vftable;
    }
};

// The animation database stream adaptor.  src: RTTI (??_7StreamAdaptor@BShkbHkxDB@@6B@)
struct StreamAdaptor : HkBaseObject
{
    uint32_t m_uFlags08;      // 0x08
    uint32_t m_uGap0C;        // 0x0C
    HkRefPtr m_kObject;       // 0x10
    void* m_pField18;         // 0x18

    ~StreamAdaptor() throw();
};

// Unlocks the referenced object and releases it.  src: RTTI (StreamAdaptor)
StreamAdaptor::~StreamAdaptor() throw()
{
    this->m_pVtable = BShkbHkxDB_StreamAdaptor_vftable;

    Stream* object = this->m_kObject.m_pObject;
    long oldValue;
    do
    {
        oldValue = object->m_iRefCount;
    } while (_InterlockedCompareExchange(&object->m_iRefCount, oldValue & 0xfffffff1, oldValue) != oldValue);

    object->Unlock();
}
}   // namespace ns_BShkbHkxDB_StreamAdaptor_dtor

// @f4 0x1414aa7f0  Havok/common/serialize/util/hkLoader.h:28
namespace ns_hkLoader_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};


class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};


class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkLoader_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkLoader_operator_new

// @f4 0x1414aa820  Havok/behavior/behavior/behaviorgraph/hkbBehaviorGraph.h:248
namespace ns_hkbBehaviorGraph_GlobalTransitionData_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBehaviorGraph_GlobalTransitionData_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbBehaviorGraph_GlobalTransitionData_operator_delete

// @f4 0x1414aa870  Havok/common/serialize/util/hkLoader.h:28
namespace ns_hkLoader_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkLoader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkLoader_operator_delete

// @f4 0x1414aa8c0  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BShkbHkxDB {
class BSAnimationDBData;

namespace BShkbHkxDB {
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
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<HkxEntry> aQueues[32];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: PC_PDB_2019 0x1414aa8c0
template <>
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >&
BSResource::RHandleType<HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::operator=(HkxEntry* apRhs) {
    HkxEntry* pOld = this->pEntry;
    if (apRhs != pOld) {
        this->pEntry = apRhs;
        if (pOld) {
            BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld)) {
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 31;
                pDB->aQueues[ruiPrev & 31].Push(pOld);
            }
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BShkbHkxDB

// @f4 0x1414aaab0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_ProjectDBData {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BShkbHkxDB::ProjectDBData, BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* AutoRegisterCreator_BShkbHkxDBProjectDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_ProjectDBData

// @f4 0x1414aab00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_hkxDBData {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_BShkbHkxDB(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterCreator_scalar_deleting_dtor_BShkbHkxDB(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_hkxDBData

// @f4 0x1414aab50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_ProjectDBData {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_ProjectDBData(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_dtor_ProjectDBData(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_ProjectDBData

// @f4 0x1414aaba0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_hkxDBData {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class BSAnimationDBData;

// src: RTTI (IBSTCreator<BSAnimationDBData>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_hkxDBData(unsigned int flags);
};

template <>
void* IBSTCreator<BSAnimationDBData>::AutoRegisterFactory_scalar_deleting_dtor_hkxDBData(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_hkxDBData

// @f4 0x1414aabf0
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BShkbHkxDB {
// src: PC_PDB_2019 0x1414aabf0
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::scalar deleting destructor

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BShkbHkxDB_48(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a two-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BShkbHkxDB_48(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>
struct BehaviorQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~BehaviorQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued behavior collection and, when asked, returns its memory to the heap.
BehaviorQueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BShkbHkxDB(BehaviorQueuedCollection* self, unsigned int flags) {
    self->~BehaviorQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BShkbHkxDB

// @f4 0x1414aac80
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ProjectDBData {
class BSAnimationDBData;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Object>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_BShkbHkxDB(uint32_t flags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (flags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<BSAnimationDBData>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_ProjectDBData

// @f4 0x1414aacd0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_hkxDBData {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BShkbHkxDB::hkxDBData, BSAnimationDBData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSAnimationDBData>* BSTDerivedCreator_BShkbHkxDBhkxDBData_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_hkxDBData

// @f4 0x1414aad20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbStateMachine {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<ushort, hkbStateMachine*>: one slot of the hash table.
struct UshortHkbStateMachineEntry {
    uint16_t key;
    void* value;
    UshortHkbStateMachineEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UshortHkbStateMachineEntry* BSTScatterTableEntry_scalar_deleting_dtor_hkbStateMachine(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UshortHkbStateMachineEntry* UshortHkbStateMachineEntry::BSTScatterTableEntry_scalar_deleting_dtor_hkbStateMachine(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hkbStateMachine

// @f4 0x1414aad70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_int(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSFixedString_int

// @f4 0x1414aadd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAnimationDBData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSAnimationDBData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSAnimationDBData

// @f4 0x1414aae30
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSResource_EntryDB_BShkbHkxDB_DBTraits_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSResource_EntryDB_BShkbHkxDB_DBTraits_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSResource_EntryDB_BShkbHkxDB_DBTraits_dtor(apArg1, apArg2);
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
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_scalar_deleting_dtor

// @f4 0x1414aae90
namespace ns_IBSTCreator_BSAnimationDBData_scalar_deleting_dtor {

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<BSAnimationDBData> vtable slot 0, the
// scalar deleting destructor)
IBSTCreator<BSAnimationDBData>* BSAnimationDBDataCreator_ScalarDeletingDestructor(IBSTCreator<BSAnimationDBData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSAnimationDBData>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_BSAnimationDBData_scalar_deleting_dtor

// @f4 0x1414aaee0
namespace ns_BSResource_RHandleType_scalar_deleting_dtor_BSAnimationDBData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
void BSResource_EntryQueue_Push_BSAnimationDBData(void*, void*);

struct Tuple {
    void* entry;
};

struct DB {
    uint8_t pad0[0x22700];
    uint8_t queues[1];
    uint8_t pad22701[0x2ff];
    uint32_t counter;
};

void* BSResource_RHandleType_scalar_deleting_dtor(Tuple* apArg1, uint32_t apArg2)
{
    void* entry = apArg1->entry;
    if (entry != 0)
    {
        DB* db = (DB*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry) != 0)
        {
            uint32_t c = db->counter;
            const uint32_t& q = c + 0x1f;
            uint64_t idx = q % 32;
            uint64_t offset = (idx + idx * 2) * 8;
            BSResource_EntryQueue_Push_BSAnimationDBData((uint8_t*)db + 0x22700 + offset, entry);
        }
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
}   // namespace ns_BSResource_RHandleType_scalar_deleting_dtor_BSAnimationDBData

// @f4 0x1414aaf90
namespace ns_BSAnimationDBData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationDBData, vtable slot 0 is its scalar deleting destructor)
class BSAnimationDBData
{
public:
	virtual ~BSAnimationDBData() {}

	void* BSAnimationDBData_scalar_deleting_dtor(unsigned int flags);
};

void* BSAnimationDBData::BSAnimationDBData_scalar_deleting_dtor(unsigned int flags)
{
	this->BSAnimationDBData::~BSAnimationDBData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSAnimationDBData_scalar_deleting_dtor

// @f4 0x1414aafe0
namespace ns_BShkbGlobalTransitionData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// Stand-in base whose destructor is hkbBehaviorGraph_GlobalTransitionData_dtor.
class hkReferencedObject_hkbBehaviorGraph_GlobalTransitionData_dtor
{
public:
    virtual ~hkReferencedObject_hkbBehaviorGraph_GlobalTransitionData_dtor();

    uint16_t m_memSizeAndFlags_pad;     // 0x08
    uint16_t m_referenceCount;          // 0x0a
};

class BShkbGlobalTransitionData : public hkReferencedObject_hkbBehaviorGraph_GlobalTransitionData_dtor
{
public:
    virtual ~BShkbGlobalTransitionData() throw() {}

    // HK_DECLARE_CLASS_ALLOCATOR: frees through the thread's Havok heap.
    void operator delete(void* p, size_t nbytes)
    {
        BShkbGlobalTransitionData* object = static_cast<BShkbGlobalTransitionData*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_referenceCount == 0xFFFF ? (int)nbytes : object->m_referenceCount);
    }

    void* BShkbGlobalTransitionData_scalar_deleting_dtor(uint32_t flags);

    char pad10[0x60 - 0x10];
};

void* BShkbGlobalTransitionData::BShkbGlobalTransitionData_scalar_deleting_dtor(uint32_t flags)
{
    this->BShkbGlobalTransitionData::~BShkbGlobalTransitionData();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_BShkbGlobalTransitionData_scalar_deleting_dtor

// @f4 0x1414ac010  bsresource/BSResourceEntryDB.h:1078
namespace ns_BSResource_EntryDBBase_Demand_BShkbHkxDB_ID_BSAnimationDBData_ArgsType {
class ResourceID;
class ResourceHandle;
class DemandArgs;
class EntryDatabase;

void BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(EntryDatabase* database, void* entry, ResourceID& id, ResourceHandle& handle, bool wait, DemandArgs& args);

class EntryDatabase
{
public:
    void BSResource_EntryDBBase_Demand_BShkbHkxDB_ID_BSAnimationDBData_ArgsType(ResourceID& id, ResourceHandle& handle, bool wait, DemandArgs& args);
};

void EntryDatabase::BSResource_EntryDBBase_Demand_BShkbHkxDB_ID_BSAnimationDBData_ArgsType(ResourceID& arNameID, ResourceHandle& arResult, bool abCreateIfNotExist, DemandArgs& arUserArgs)
{
    BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(this, NULL, arNameID, arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BShkbHkxDB_ID_BSAnimationDBData_ArgsType

// @f4 0x1414ac040  bsresource/BSResourceEntryDB.h:1099
namespace ns_BSResource_EntryDBBase_Demand_BShkbHkxDB_char_BSAnimationDBData {
struct TempBuffer {
    uint8_t data[0x10];
};

void* BSResource_ID_ctor_char_BSResourceID(TempBuffer* buffer);
void BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(void* target, void* a, void* b, void* c, bool flag, void* extra);

void BSResource_EntryDBBase_Demand_BShkbHkxDB_char_BSAnimationDBData(void* target, void* apNameNext, void* arResult, bool abCreateIfNotExist, void* arUserArgs)
{
    TempBuffer buffer;
    BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(target, apNameNext, BSResource_ID_ctor_char_BSResourceID(&buffer), arResult, abCreateIfNotExist, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BShkbHkxDB_char_BSAnimationDBData

// @f4 0x1414ac0a0  bsresource/BSResourceEntryDB.h:723
namespace ns_BSResource_EntryDBBase_DemandEntry_BShkbHkxDB {
extern "C" int BSResource_EntryDBBaseUtil_DemandEntryAction(void*, void*, void*, void*, void*, bool) throw();
extern "C" void BSResource_RHandleType_operator_assign_BShkbHkxDB(void*, void*) throw();
extern "C" void BSFixedString_ctor(void*) throw();
extern "C" void* BSFixedString_QString(void const*) throw();
extern "C" void BShkbHkxDB_DBTraits_Create(void*, void*, void*, void*, void*) throw();
extern "C" void BSResource_EntryDBBaseUtil_PostDemandEntryAction(void*) throw();
extern "C" void BSFixedString_dtor(void*) throw();

// src: PC_PDB_2019 0x1414ac0a0
class BSAnimationDBData;
struct BSFixedString;
namespace BSResource { class Stream {
public:
    virtual void Release(unsigned int) throw() = 0;
    virtual void V1() throw() = 0;
    virtual void V2() throw() = 0;
    virtual void V3() throw() = 0;
    virtual void V4() throw() = 0;
    virtual void V5() throw() = 0;
    virtual void V6() throw() = 0;
    virtual void V7() throw() = 0;
    virtual void V8() throw() = 0;
    virtual void V9() throw() = 0;
    virtual void V10() throw() = 0;
    virtual void V11() throw() = 0;
    virtual void V12() throw() = 0;
    virtual void V13() throw() = 0;
    virtual void V14() throw() = 0;
    virtual bool GetName(BSFixedString*) throw() = 0;
    char pad[4]; long refCount;
}; }
struct BSFixedString {
    char const* data;
    BSFixedString() throw() { BSFixedString_ctor(this); }
    ~BSFixedString() throw() { BSFixedString_dtor(this); }
    char const* QString() const throw() { return (char const*)BSFixedString_QString(this); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P> class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw() {
        T* p = ptr;
        if (p) {
            long oldVal = p->refCount;
            long newVal;
            long expected;
            do {
                expected = oldVal;
                newVal = expected - 0x1000;
                oldVal = _InterlockedCompareExchange(&p->refCount, newVal, expected);
            } while (oldVal != expected);
            if ((newVal & 0xfffff000) == 0)
                p->Release(1);
        }
    }
};
namespace BShkbHkxDB {
struct DBTraits {
    class ArgsType { public: bool* pLoadedToken; BSFixedString DBDataType; };
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, char const*, ArgsType const&, BSAnimationDBData*&, unsigned int&) throw();
};
}
namespace BSResource {
class Stream;
struct EntryBase;
class CArgs {};
template <class T> class EntryDB {};
template <class T, class A> struct EntryDBTraits { public: struct CArgs {}; };
template <class T, class A> class Entry { public: char pad[0x20]; T data; unsigned int flags; };
enum ErrorCode { ERROR_OK = 0 };

class EntryDBBaseUtil {
public:
    enum RequestAction { REQUEST_NONE = 0, REQUEST_ONE = 1 };
public:
    ErrorCode DemandEntryAction(char const*, EntryBase*, BSTSmartPointer<Stream, BSTSmartPointerIntrusiveRefCount>&, RequestAction&, bool) const throw();
    static void PostDemandEntryAction(EntryBase*) throw();
};
template <class E, class DB> class RHandleType {
public:
    E* m_pEntry;
    RHandleType& operator=(E* p) throw();
};
}
namespace BShkbHkxDB {
struct TraitsOps {
public:
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>&, char const*, DBTraits::ArgsType const&, void**&, unsigned int&) throw();
};
}
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> MyEntry;
typedef BSResource::RHandleType<MyEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > MyHandle;
namespace BSResource {
template <class T> struct EntryDBBase {
public:
    ErrorCode DemandEntry(char const*, MyEntry*, MyHandle&, BShkbHkxDB::DBTraits::ArgsType const&, bool) throw();
};
}
BSResource::ErrorCode BSResource::EntryDBBase<BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> > >::DemandEntry(char const* apNameText, MyEntry* apEntry, MyHandle& arResult, BShkbHkxDB::DBTraits::ArgsType const& arUserArgs, bool abSearchIfNoStream) throw()
{
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;
    BSResource::EntryDBBaseUtil::RequestAction eaction = BSResource::EntryDBBaseUtil::REQUEST_NONE;
    BSResource::ErrorCode e = (BSResource::ErrorCode)BSResource_EntryDBBaseUtil_DemandEntryAction(this, (void*)apNameText, apEntry, (void*)&spStream, (void*)&eaction, (int)abSearchIfNoStream);
    BSResource_RHandleType_operator_assign_BShkbHkxDB(&arResult, apEntry);
    if (eaction == BSResource::EntryDBBaseUtil::REQUEST_ONE)
    {
        BSFixedString streamName;
        char const* pcurr = apNameText;
        if (!apNameText || !apNameText[0])
        {
            if (spStream.ptr->GetName(&streamName))
                pcurr = streamName.QString();
        }
        BShkbHkxDB_DBTraits_Create(&spStream, (void*)pcurr, (void*)&arUserArgs, (void*)&apEntry->data, (void*)&apEntry->flags);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(apEntry);
    }
    return e;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BShkbHkxDB

// @f4 0x1414ac1b0  bssystem/bstcreatefactory.h:92
namespace ns_BSTCreateFactoryManager_BSFixedString_BSAnimationDBData_32_Destroy {
// src: RTTI (class key)

// class key unknown (no RTTI)

// Makes and destroys objects of type T.  src: modding community (Buffout 4 PDB)
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    // src: reasoned (creator slot 1)
    virtual T* CreateImpl() const = 0;
    // src: reasoned (creator slot 2)
    virtual void DestroyImpl(T* object) const = 0;
};

// src: modding community (Buffout 4 PDB)

// The creators registered for each key.  src: modding community (Buffout 4 PDB)
template <class Key, class Factory, uint32_t Size, template <class> class Singleton>
class BSTFactoryManager;

typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> BSAnimationDBDataFactoryManager;

template <>
class BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> {
public:
    // BSTFactoryManager::GetFactory  // src: modding community (Buffout 4 PDB)
    IBSTCreator<BSAnimationDBData>* GetFactory(BSFixedString& key);
};

template <>
class BSTSingletonImplicit<BSAnimationDBDataFactoryManager> {
public:
    // BSTSingletonImplicit::QInstance  // src: modding community (Buffout 4 PDB)
    static BSAnimationDBDataFactoryManager* QInstance();
};

// Creates and destroys objects through the creator registered for a key.  src: modding community (Buffout 4 PDB)
template <class Key, class T, uint32_t Size>
class BSTCreateFactoryManager {
public:
    static T* Create(Key& key);
    static void Destroy(Key& key, T* object);
};

// Destroys a BSAnimationDBData with the creator registered for key.  src: modding community (Buffout 4 PDB)
template <>
void BSTCreateFactoryManager<BSFixedString, BSAnimationDBData, 32>::Destroy(BSFixedString& arIdentifier, BSAnimationDBData* apCreatedObject)
{
    IBSTCreator<BSAnimationDBData>* factory = BSTSingletonImplicit<BSAnimationDBDataFactoryManager>::QInstance()->GetFactory(arIdentifier);
    if (factory) {
        factory->DestroyImpl(apCreatedObject);
    }
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_BSAnimationDBData_32_Destroy

// @f4 0x1414ac1f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BShkbHkxDB_ProjectDBData_BSAnimationDBData_Destroy(void*, BSAnimationDBData* product)
{
    delete product;
}
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1414ac210  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSAnimationDBData_DESTRUCTOR_DECLARED
#define BSAnimationDBData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BShkbHkxDB_hkxDBData_BSAnimationDBData_Destroy(void*, BSAnimationDBData* product)
{
    delete product;
}
#pragma pop_macro("BSAnimationDBData_DESTRUCTOR_DECLARED")

// @f4 0x1414ac230  bscore/bstsingleton.h:225
namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSResource {
// BSTSingletonSDMOpStaticBuffer_Destroy_BSResource: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object {
public:
    virtual void Unk00(uint32_t a_arg);

    void BSTSingletonSDMOpStaticBuffer_Destroy_BSResource();
};

void Object::BSTSingletonSDMOpStaticBuffer_Destroy_BSResource()
{
    Unk00(0);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Destroy_BSResource

// @f4 0x1414ac240  bscore/BSTScatterTable.h:211
struct Self {
    void* f0;
    void* f1;
    void* value;
};

void BSTScatterTableKernel_DestructEntry_ushort(Self* self)
{
    self->value = nullptr;
}

// @f4 0x1414ac250  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_int {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_int();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_int()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_int

// @f4 0x1414ac260  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSAnimationDBData {
void BSFixedString_dtor(void*);

class TESObjectREFR {
public:
    void BSTScatterTableKernel_DestructEntry_BSAnimationDBData();
};

void TESObjectREFR::BSTScatterTableKernel_DestructEntry_BSAnimationDBData()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSAnimationDBData

// @f4 0x1414ac270  bscore/BSTArray.inl:1452
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_DestructItems {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An array of hkRefPtr<T> whose elements live inline at +8 while bit 31 of the first word is set, else behind the
// pointer at +8.  src: reasoned
struct HavokReferenceSmallArray {
    hkReferencedObject** Data()
    {
        return (sizeAndFlags & 0x80000000) ? inlineData : data;
    }

    uint32_t sizeAndFlags;
    union {
        hkReferencedObject** data;
        hkReferencedObject* inlineData[1];
    };
};

// src: reasoned name (drops the references of count pointers from start, as their destructors do)
void DestructReferences(HavokReferenceSmallArray* array, unsigned int aiStartIndex, unsigned int aiCount)
{
    hkReferencedObject** pointers = array->Data() + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
    }
}
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_DestructItems

// @f4 0x1414ac300  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSAnimationDBData {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    // Common base of the entries a resource database hands out. // src: PC_PDB_2019
    struct EntryBase
    {
    };

    // Helpers shared by every resource database. // src: PC_PDB_2019
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    // Per-database traits; CArgs carries the request arguments into the entry. // src: PC_PDB_2019
    template <class T_DBTraits, class T_EntryDB>
    struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    // One loaded resource of type T. // src: PC_PDB_2019
    template <class T, class T_CArgs>
    class Entry : public EntryBase
    {
    };

    // A locked queue of entries. // src: PC_PDB_2019
    template <class T_Entry>
    class EntryQueue
    {
    public:
        void Push(T_Entry* apEntry);

        // Field names reasoned: a lock word, then the head and the tail link of the list.
        uint32_t uiLock;
        T_Entry* pHead;
        T_Entry** ppTail;
    };

    // N rotating queues; an entry pushed with offset k lands k buckets after the current one.
    // src: PC_PDB_2019 (EntryBucketQueue<T,N>::Push)
    template <class T_Entry, uint32_t N>
    class EntryBucketQueue
    {
    public:
        void Push(T_Entry* apEntry, uint32_t auiOffset)
        {
            uint32_t uiBucket = auiOffset;
            uiBucket += uiCurrentBucket;
            Buckets[uiBucket % N].Push(apEntry);
        }

        EntryQueue<T_Entry> Buckets[N];
        volatile uint32_t uiCurrentBucket;
    };

    template <class T_DBTraits>
    class EntryDB;

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> HkxEntry;

    // State shared by the databases of one entry type. // src: PC_PDB_2019
    template <class T_Traits>
    struct EntryDBBase : public EntryDBBaseUtil
    {
        // An entry whose last handle went away waits a full turn of the release queue.
        void Release(HkxEntry* apEntry)
        {
            if (ReleaseEntryAction(apEntry))
            {
                ReleaseQueue.Push(apEntry, 31);
            }
        }

        uint8_t pad0[0x22600];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    // src: RTTI (the first base of EntryDB)
    class IEntryDB
    {
    public:
        uint8_t pad0[0x100];
    };

    // A resource database. // src: PC_PDB_2019
    template <class T_DBTraits>
    class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<T_DBTraits, EntryDB<T_DBTraits> > >
    {
    public:
        static EntryDB* QInstance();
    };
}

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::pinstanceS
extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource
{
    template <class T_DBTraits>
    EntryDB<T_DBTraits>* EntryDB<T_DBTraits>::QInstance()
    {
        return BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    }

    // Handle that keeps an entry of a resource database alive. // src: PC_PDB_2019
    template <class T_Entry, class T_EntryDB>
    class RHandleType
    {
    public:
        ~RHandleType()
        {
            Release(pEntry);
        }

        T_Entry* pEntry;

    private:
        static void Release(T_Entry* apEntry)
        {
            if (apEntry)
            {
                T_EntryDB::QInstance()->Release(apEntry);
            }
        }
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1414ac300
template <class T, class Allocator>
void BSTArray<T, Allocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    T* pItems = static_cast<T*>(Allocator::data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        pItems[i].~T();
}

typedef BSResource::RHandleType<BSResource::HkxEntry, BSResource::EntryDB<BShkbHkxDB::DBTraits> > HkxHandle;
template void BSTArray<HkxHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
}   // namespace ns_BSTArray_DestructItems_BSAnimationDBData

// @f4 0x1414ac390  bsresource/BSResourceEntryDB.h:1371
extern "C" void BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(char*, int, unsigned char);
void BSResource_EntryDB_BShkbHkxDB_DBTraits_DoLoadIfSameOrBetter(char* self, int a) { BSResource_EntryDBBase_PopIfSameOrBetter_BShkbHkxDB(self + 0x100, a, 1); }

// @f4 0x1414ac3a0  bsresource/BSResourceEntryDB.h:1369
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BSAnimationDBData(void*);

void BSResource_EntryDB_BShkbHkxDB_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BSAnimationDBData(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_DoMergeLoadsFromTo

// @f4 0x1414ac4b0  bsresource/BSResourceEntryDB.h:1691
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases {
void BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(void* arg, void* local);

void BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases(void* base)
{
    char* p = (char*)base;
    p += 0x100;
    void* local = p;
    p += 0x22600;
    BSResource_EntryBucketQueue_Process_lambda_f56b1bd9(p, &local);
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_FlushReleases

// @f4 0x1414ac4e0  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BShkbHkxDB {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BShkbHkxDB { struct DBTraits; }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x1414ac4e0
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BShkbHkxDB

// @f4 0x1414ac530  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSAnimationDBData {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSAnimationDBData(void*);

void BSTHashMapBase_GetAt_BSAnimationDBData(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSAnimationDBData(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSAnimationDBData

// @f4 0x1414ac540  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
{
    HashNode* found = NULL;
    if (apTable != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & aHashValue;
        HashNode* node = &apTable[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = aKey->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2

// @f4 0x1414ac5a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSAnimationDBData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x300];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table get: copies the mapped value out when the key is present)
bool ScatterTableGet(Table* table, const uint64_t& aKey, void*& aValue)
{
    Entry* entry = table->find(aKey);
    bool found = entry != 0;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSAnimationDBData

// @f4 0x1414ac650  bsresource/BSResourceEntryDB.h:795
namespace ns_BSResource_EntryDBBase_GetEntry_BShkbHkxDB {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor_BSAnimationDBData();
extern void* BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_lambda_4bc9d576(char* table, void* key, Handle** handle);
extern void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry_BShkbHkxDB(Owner* owner, void* arNameID, void** output, bool abCreateIfNotExist)
{
    void* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(&owner->table, arNameID, BSResource_REntryCache_NoOpFunctor_BSAnimationDBData);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(&owner->table, arNameID);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, arNameID)) {
                Handle* createStream = &handle;
                entry = BSResource_REntryCache_Acquire_lambda_4bc9d576(&owner->table, arNameID, &createStream);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace ns_BSResource_EntryDBBase_GetEntry_BShkbHkxDB

// @f4 0x1414ac700  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSAnimationDBData {
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x300];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& arName)
{
    void* value = 0;
    Entry* e = table->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSAnimationDBData

// @f4 0x1414ac790  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<BSAnimationDBData>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorBSAnimationDBDataEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorBSAnimationDBDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<BSAnimationDBData>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorBSAnimationDBDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorBSAnimationDBDataEntry* GetNewEntry(BSFixedStringIBSTCreatorBSAnimationDBDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorBSAnimationDBDataEntry* BSFixedStringIBSTCreatorBSAnimationDBDataEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorBSAnimationDBDataEntry* entries)
{
    BSFixedStringIBSTCreatorBSAnimationDBDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1414ac840  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BShkbHkxDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BShkbHkxDB;
Singleton* BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BShkbHkxDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BShkbHkxDB)
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB = BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BShkbHkxDB);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BShkbHkxDB

// @f4 0x1414ac870  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BShkbHkxDB {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BShkbHkxDB;
Singleton* BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BShkbHkxDB()
{
    if (!BSTSingletonSDMBase_pinstanceS_BShkbHkxDB)
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB = BSResource_EntryDB_BShkbHkxDB_DBTraits_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BShkbHkxDB);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BShkbHkxDB

// @f4 0x1414ac8c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BShkbHkxDB {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BShkbHkxDB() {
    if (BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) {
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BShkbHkxDB

// @f4 0x1414ac8f0  bscore/bstsingleton.h:128
// BSResource::EntryDB<BShkbHkxDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBShkbHkxDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBShkbHkxDB_DBTraits();
};

extern BSResource_EntryDBBShkbHkxDB_DBTraits* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BShkbHkxDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BShkbHkxDB::DBTraits>>>>
struct BSResource_EntryDBBShkbHkxDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBShkbHkxDB_DBTraitsSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BShkbHkxDB_global) {
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB_global->~BSResource_EntryDBBShkbHkxDB_DBTraits();
        BSTSingletonSDMBase_pinstanceS_BShkbHkxDB_global = nullptr;
    }
}

// @f4 0x1414ac940  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbStateMachine {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hkbStateMachine()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hkbStateMachine

// @f4 0x1414ac950  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_int()
{
}

// @f4 0x1414ac960  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSAnimationDBData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSAnimationDBData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSAnimationDBData

// @f4 0x1414ac970  bsresource/bsresourceentrycache.h:69
namespace ns_BSResource_REntryCache_NoOpFunctor_BSAnimationDBData {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor_BSAnimationDBData()
{
}
}   // namespace ns_BSResource_REntryCache_NoOpFunctor_BSAnimationDBData

// @f4 0x1414ac980  bsmain/BSQueuedResourceCollection.h:244
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BShkbHkxDB()
{
}

// @f4 0x1414ac990  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSAnimationDBData(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1414ac9a0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSAnimationDBData(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}

// @f4 0x1414acea0  bsresource/bsresourcestreamer.h:273
namespace ns_BSResource_Streamer_PruneHeadProcessed_BSAnimationDBData {
struct TrackedTreeObj {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode {
    uint64_t fields0[2];
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj* obj;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner {
    uint8_t headerData[0x22490];
    TaggedRBNode* minNode;
    void* sentinel;
    uint32_t count;
};

extern void BSTIntrusiveRBTree_Remove_BSAnimationDBData(TaggedRBNode* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode* PruneExpiredTreeNodes(RBTreeOwner* owner, TaggedRBNode** appDeadHead) {
    TaggedRBNode* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode* child = cur;
        TaggedRBNode* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        BSTIntrusiveRBTree_Remove_BSAnimationDBData(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *appDeadHead;
        *appDeadHead = cur;
        cur = next;
    }
    return cur;
}
}   // namespace ns_BSResource_Streamer_PruneHeadProcessed_BSAnimationDBData

// @f4 0x1414ad010  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x1414ad010
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSAnimationDBData>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_BSAnimationDBData;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_BSAnimationDBData), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<BSFixedString, IBSTCreator<BSAnimationDBData>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_BSAnimationDBData;
extern uint32_t BSTSingletonImplicit_local_static_guard_BSAnimationDBData;
extern FactoryInstance BSTSingletonImplicit_instance_BSAnimationDBData;
void atexit_BSTSingletonImplicit_instance_BSAnimationDBData();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_BSAnimationDBData;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_BSAnimationDBData, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_BSAnimationDBData;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_BSAnimationDBData & 1))
    {
        BSTSingletonImplicit_local_static_guard_BSAnimationDBData |= 1;
        new (&BSTSingletonImplicit_instance_BSAnimationDBData) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_BSAnimationDBData);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_BSAnimationDBData = 2;
    }
    return BSTSingletonImplicit_instance_BSAnimationDBData;
}

// @f4 0x1414ad300  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_BSAnimationDBData {
void BSTScatterTableBase_SetAtImpl_BSAnimationDBData(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_BSAnimationDBData(uint64_t* object, uint64_t arName, uint64_t apFactory)
{
    BSTScatterTableBase_SetAtImpl_BSAnimationDBData(object + 1, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSAnimationDBData

// @f4 0x1414ad320  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSAnimationDBData {
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint64_t m_meta;
    HashEntry buffer[32];
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void BSTScatterTableBase_Rehash_BSAnimationDBData(HashTable* table)
{
    uint32_t oldCapacity = table->capacity;
    HashEntry* oldEntries = table->entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 32;
    HashEntry* entries = table->buffer;
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;
    if (entries && newCapacity) {
        for (uint32_t i = newCapacity; i; --i) {
            entries->next = 0;
            ++entries;
        }
    }
    if (oldEntries) {
        HashEntry* entry = oldEntries;
        uint32_t i = oldCapacity;
        while (i) {
            --i;
            if (entry->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BShkbHkxDB_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSAnimationDBData

// @f4 0x1414ad460  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSAnimationDBData {
struct Node
{
    char pad000[0x400];
    Node* next;               // 0x400
};

struct List
{
    void BSTObjectArena_RemoveHeadPage_BSAnimationDBData(bool release);

    char pad00[8];
    Node* head;               // 0x08
    Node** headSlot;          // 0x10
    Node* tail;               // 0x18
    Node* freeList;           // 0x20
    Node* pad28;              // 0x28
    Node* cursor;             // 0x30
};

void BSTObjectArenaScrapAlloc_Deallocate(List* self, Node* node);

void List::BSTObjectArena_RemoveHeadPage_BSAnimationDBData(bool abFreeMemory)
{
    Node* node = head;
    Node* next = node->next;
    if (node == tail)
    {
        headSlot = &head;
        pad28 = 0;
        cursor = 0;
        tail = 0;
    }
    else
    {
        cursor = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, node);
        head = next;
    }
    else
    {
        node->next = freeList;
        Node* old = head;
        head = next;
        freeList = old;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSAnimationDBData

// @f4 0x1414ad4e0  bsresource/bsresourceentrycache.h:881
namespace ns_BSResource_REntryCache_RemoveTombstones_BSAnimationDBData {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor_BSAnimationDBData(void* q);
extern "C" uint8_t BSResource_REntryCache_deadbeef_BSAnimationDBData;

struct Entry {
    uint32_t hash;
};

struct BSTScatterTable {
    uint64_t f00;
    Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct Page {
    Entry* items[128];
    Page* next;
};

struct Iter {
    Entry** cur;
    Page* page;

    Iter(Entry** c, Page* p) : cur(c), page(p) {}
    bool operator!=(const Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct Alloc {
    uint64_t m_addr;
    Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct ChunkQueue {
    Alloc alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Entry** tailEnd;
    Entry** headPtr;
    uint32_t count;

    ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~ChunkQueue() {
        BSTObjectArena_dtor_BSAnimationDBData(this);
    }

    Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    Entry** EndPtr() const {
        Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    Iter Begin() const {
        return (headPtr == tailEnd)
            ? Iter(EndPtr(), NULL)
            : Iter(head ? headPtr : NULL, head);
    }

    Iter End() const {
        return Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable::RehashClearTombstones() {
    if (count != 0) {
        ChunkQueue arena;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            Entry* const* slot = &buckets[i];
            Entry* e = *slot;
            if (e && e != (Entry*)&BSResource_REntryCache_deadbeef_BSAnimationDBData) {
                Entry** dst = arena.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        Iter it = arena.Begin();
        Iter end = arena.End();
        while (it != end) {
            Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace ns_BSResource_REntryCache_RemoveTombstones_BSAnimationDBData

// @f4 0x1414ad760  bsresource/BSResourceEntryDB.h:1429
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Request_ID {
struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100;
};

extern void (*BSResource_IEntryDB_QRequestQueuedCB_instance)();

uint32_t BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(uint8_t* object, int mode, uint64_t source, uint64_t context, uint8_t flags, uint32_t count, uint64_t value);

uint32_t BSResource_EntryDB_BShkbHkxDB_DBTraits_Request_ID(Object* object, uint64_t arNameID, uint64_t arResult, uint8_t abCreateIfNotExist, uint32_t aPriority, uint64_t aArgs)
{
    uint32_t result = BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(&object->unknown100, 0, arNameID, arResult, abCreateIfNotExist, aPriority, aArgs);
    if (result == 6)
    {
        BSResource_IEntryDB_QRequestQueuedCB_instance();
    }
    return result;
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Request_ID

// @f4 0x1414ad7b0  bsresource/BSResourceEntryDB.h:1457
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Request_char {
extern unsigned __int64 BSResource_IEntryDB_QRequestQueuedCB_instance;

// BSResource::ID: file + extension + directory identifiers. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* id, const char* name) returns `id`. // src: PDB 1.10.155
BSResourceID* BSResource_ID_ctor_char_BSResourceID(BSResourceID* id, const char* name);

struct EntryDBBase
{
};

struct EntryDB
{
    char pad[0x100];
    EntryDBBase base;
};

// BSResource::EntryDBBase<...>::Request // src: PDB 1.10.155
int BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(EntryDBBase* self, const char* name, BSResourceID* id,
                  void* result, bool createIfNotExist, unsigned int priority,
                  const void* args);

// BSResource::EntryDB<BShkbHkxDB::DBTraits>::Request // src: PDB 1.10.155
int BSResource_EntryDB_BShkbHkxDB_DBTraits_Request_char(EntryDB* self, const char* apNameText, void* arResult,
                  bool abCreateIfNotExist, unsigned int aPriority,
                  const void* aArgs)
{
    BSResourceID id;
    int code = BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(&self->base, apNameText, BSResource_ID_ctor_char_BSResourceID(&id, apNameText),
                             arResult, abCreateIfNotExist, aPriority, aArgs);
    if (code == 6) // EC_BUSY // src: PDB 1.10.155
        ((void (*)())BSResource_IEntryDB_QRequestQueuedCB_instance)();
    return code;
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Request_char

// @f4 0x1414ad840  bsresource/BSResourceEntryDB.h:877
namespace ns_BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(void* table, void* key, void* callback);
void* BSResource_REntryCache_Acquire_lambda_4bc9d576(void* table, void* key, void*** ref);
void BSResource_RHandleType_operator_assign_BShkbHkxDB(void* slot, int value);
void* BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(void* table, void* key);
int BSResource_EntryDBBase_RequestEntry_BShkbHkxDB(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void BSResource_SDirectory2_GetReader(void** handle);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* handle);
bool BSResource_SDirectory2_Exists(void* handle, void* key);
void BSResource_REntryCache_NoOpFunctor_BSAnimationDBData();

// Finds or creates an entry for a key, then hands it on.
int BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(Container* container, void* apNameText, void* arNameID, void** arResult, bool abCreateIfNotExist, int aPriority, void* arUserArgs)
{
    void* item;
    if (abCreateIfNotExist) {
        item = BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(container->sub_80, arNameID, &BSResource_REntryCache_NoOpFunctor_BSAnimationDBData);
    } else {
        item = BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(container->sub_80, arNameID);
        if (!item) {
            void* handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle, arNameID)) {
                void** handleRef = &handle;
                item = BSResource_REntryCache_Acquire_lambda_4bc9d576(container->sub_80, arNameID, &handleRef);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(handle);
        }
    }
    if (!item)
        return BSResource::EC_NOT_EXIST;
    if (*arResult == item)
        BSResource_RHandleType_operator_assign_BShkbHkxDB(arResult, 0);
    return BSResource_EntryDBBase_RequestEntry_BShkbHkxDB(container, apNameText, item, arResult, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData

// @f4 0x1414ad940  bsresource/BSResourceEntryDB.h:1001
namespace ns_BSResource_EntryDBBase_Request_BShkbHkxDB_ID_BSAnimationDBData_ArgsType {
void BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned int, unsigned __int64);

void BSResource_EntryDBBase_Request_BShkbHkxDB_ID_BSAnimationDBData_ArgsType(unsigned __int64 auiArg0, unsigned __int64 arNameID, unsigned __int64 arResult, unsigned char abCreateIfNotExist, unsigned int aPriority, unsigned __int64 arUserArgs)
{
	BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(auiArg0, 0, arNameID, arResult, (unsigned char)abCreateIfNotExist, (unsigned int)aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BShkbHkxDB_ID_BSAnimationDBData_ArgsType

// @f4 0x1414ad970  bsresource/BSResourceEntryDB.h:1020
namespace ns_BSResource_EntryDBBase_Request_BShkbHkxDB_char_BSAnimationDBData {
struct Object;

struct Local
{
    uint8_t unknown000[0x10];
};

Local* BSResource_ID_ctor_char_BSResourceID(Local* local);

void BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(Object* object, void* source, Local* local, void* context, bool flag, uint32_t value, uint64_t extra);

void BSResource_EntryDBBase_Request_BShkbHkxDB_char_BSAnimationDBData(Object* object, void* apNameText, void* arResult, bool abCreateIfNotExist, uint32_t aPriority, uint64_t arUserArgs)
{
    Local local;
    BSResource_EntryDBBase_Request_BShkbHkxDB_char_ID_BSAnimationDBData(object, apNameText, BSResource_ID_ctor_char_BSResourceID(&local), arResult, abCreateIfNotExist, aPriority, arUserArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Request_BShkbHkxDB_char_BSAnimationDBData

// @f4 0x1414adae0  bsresource/BSResourceEntryDB.h:696
namespace ns_BSResource_EntryDBBase_RequestEntry_BShkbHkxDB {
int BSResource_EntryDBBaseUtil_RequestEntryAction(void* object, uint64_t key, int* status, int value);
void BSResource_RHandleType_operator_assign_BShkbHkxDB(void* other, uint64_t key);
int BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int BSResource_EntryDBBase_RequestEntry_BShkbHkxDB(void* object, void* apNameText, uint64_t apEntry, void* arResult, int aPriority, void* arUserArgs) {
    int eaction = 0;
    int result = BSResource_EntryDBBaseUtil_RequestEntryAction(object, apEntry, &eaction, aPriority);
    BSResource_RHandleType_operator_assign_BShkbHkxDB(arResult, apEntry);
    if (eaction == 1) {
        return BSResource_EntryDBBase_QueueToStreamer_BShkbHkxDB(object, apNameText, apEntry, aPriority, arUserArgs);
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_RequestEntry_BShkbHkxDB

// @f4 0x1414adb70  bsresource/bsresourcestreamer.h:478
namespace ns_BSResource_Streamer_Reschedule_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

namespace BttStreaming {

enum { RequestCapacity = 1024, TableCapacity = 2 * RequestCapacity };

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
struct Streamer;
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData;
extern StreamRequest* BSTIntrusiveRBTree_Search_BSAnimationDBData(StreamRequest*, const StreamRequestKey&);
extern void BSTIntrusiveRBTree_Remove_BSAnimationDBData(StreamRequest*);
extern void BSTIntrusiveRBTree_Insert_BSAnimationDBData(StreamRequest**, StreamRequest*, StreamRequest**);
extern StreamRequest* BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationDBData(IncomingQueue*);
extern void BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(Streamer*, StreamRequest**);

struct Streamer {
    StreamRequest* slots[TableCapacity];
    StreamRequest requestPool[RequestCapacity];
    IncomingQueue incoming, freeRequests;
    unsigned char arguments[RequestCapacity][24];
    BSNonReentrantSpinLock lock;
    __declspec(align(64)) StreamRequest searchRequest;
    unsigned idGen;
    StreamRequest *root, *first, *removed;
    unsigned count;

    static StreamRequestKey keyFor(const StreamRequest* node) {
        return node ? StreamRequestKey(node) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData);
    }
    void insert(StreamRequest* item) {
        if (keyFor(item) < keyFor(first)) {
            first = item;
        }
        StreamRequest* result;
        BSTIntrusiveRBTree_Insert_BSAnimationDBData(&root, item, &result);
    }
    void retire(StreamRequest* item, RequestList& discard) {
        StreamRequest* const& tombstone = removed;
        StreamRequest** slot = item->slot;
        *slot = tombstone;
        StreamRequest* previous = discard.head;
        item->slot = 0;
        --count;
        discard.head = item;
        item->right = previous;
    }
    unsigned findFreeSlot(unsigned probe) const {
        unsigned slot = TableCapacity;
        unsigned remaining = TableCapacity;
        while (slot == TableCapacity) {
            if (!remaining) {
                break;
            }
            if (!slots[probe] || slots[probe] == removed) {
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
        item->slot = &slots[slot];
        *item->slot = item;
        ++count;
    }
};

// src: RTTI and modding community. The BGSBttDB entry database forwards its load-priority merge to
// this streamer.
void BSResource_Streamer_Reschedule_BSAnimationDBData(Streamer* queue, unsigned aOld, unsigned aNew) {
    RequestList discard;
    {
        QueueGuard guard(queue->lock);
        queue->searchRequest.setPriority(aNew + 1);
        StreamRequest* pending = 0;
        StreamRequest* item = BSTIntrusiveRBTree_Search_BSAnimationDBData(queue->root, &queue->searchRequest);
        while (item && item->priority() <= aOld) {
            StreamRequest* next = item->successor();
            if (item == queue->first) {
                queue->first = next;
            }
            BSTIntrusiveRBTree_Remove_BSAnimationDBData(item);
            if (item->active()) {
                item->setPriority(aNew);
                item->right = pending;
                pending = item;
            } else {
                queue->retire(item, discard);
            }
            item = next;
        }
        StreamRequest* node = pending;
        while (node) {
            StreamRequest* next = node->right;
            queue->insert(node);
            node = next;
        }
        while (StreamRequest* entry = BSTLocklessQueue_PtrMultiProdCons_Next_BSAnimationDBData(&queue->incoming)) {
            _mm_mfence();
            if (entry->active()) {
                unsigned priority = entry->priority();
                if (priority > aNew && priority <= aOld) {
                    entry->setPriority(aNew);
                }
                queue->insert(entry);
                queue->indexRequest(entry);
            } else {
                discard.push(entry);
            }
        }
        guard.release();
    }
    BSResource_Streamer_ReleaseRequestList_BSAnimationDBData(queue, &discard.head);
}

} // namespace BttStreaming
}   // namespace ns_BSResource_Streamer_Reschedule_BSAnimationDBData

// @f4 0x1414adf60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSAnimationDBData {
struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve_BSAnimationDBData(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSAnimationDBData

// @f4 0x1414adff0  bsresource/bsresourcestreamer.h:311
namespace ns_BSResource_Streamer_ScheduleRequestList_BSAnimationDBData {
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

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData;
extern "C" void BSTIntrusiveRBTree_Insert_BSAnimationDBData(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x22488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree(Owner* owner, TreeNode** apHead) {
    TreeNode* node = *apHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_BSAnimationDBData(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *apHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_BSAnimationDBData
