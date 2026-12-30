// Functions of bsanimation/AnimationSpeedInformationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x141883f70  bsanimation/AnimationSpeedInformationUtils.cpp:57
struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

extern unsigned char StateMachineSpeedInformationInitializationFunctor_vftable[];
void hkbContext_ctor_hkbCharacter(void*, void*, int, int);
void hkbContext_dtor(void*);
void BShkbUtils_GraphInspectionFromNode(void*, void*, void*, void*);
void hkbCharacter_ctor(void*, void*);
void hkbCharacter_dtor(void*);
void hkbCharacter_setBehavior(void*, void*);

void AnimationSpeedInformationUtils_SetupGraphForSpeedInformation(void* apArg1, void* apArg2)
{
    unsigned char tmp[224];
    StackObj20 tmp2;
    StackObj30 tmp3;
    unsigned char tmp4[96];
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.m0 = 0.0f;
    tmp3.m0 = StateMachineSpeedInformationInitializationFunctor_vftable;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp3.m8 = apArg2;
    hkbCharacter_ctor(tmp, apArg2);
    hkbCharacter_setBehavior(tmp, apArg1);
    hkbContext_ctor_hkbCharacter(tmp4, tmp, 0, 0);
    BShkbUtils_GraphInspectionFromNode(&tmp2, &tmp3, tmp4, apArg1);
    hkbContext_dtor(tmp4);
    hkbCharacter_dtor(tmp);
}

// @f4 0x141884030  bsanimation/AnimationSpeedInformationUtils.cpp:71
namespace ns_AnimationSpeedInformationUtils_CleanUpSubgraphFromSpeedInformation {
class hkbNode
{
public:
    uint8_t pad00[0x30];
    uint64_t m_flags;
    uint8_t pad38[0xb];
    uint8_t m_type;
};

class hkbGenerator
{
public:
    uint8_t pad00[0x100];
};

class hkbBehaviorGraph : public hkbGenerator
{
};

template <class T> struct BSTScrapSet { struct Entry; };

template <class K, class V, class E, class A, int N, int M> class BSTBTreePolicy
{
public:
    uint64_t data[6];
};

template <class T, class A, int N> class BSTObjectArena
{
public:
    uint64_t data[8];
};

namespace BShkbUtils {
class GraphTraverser
{
public:
    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visited;
};
}

extern "C" void BShkbUtils_GraphTraverser_ctor(BShkbUtils::GraphTraverser* traverser, int flags, hkbNode* root);
extern "C" hkbNode* BShkbUtils_GraphTraverser_Next(BShkbUtils::GraphTraverser* traverser);
extern "C" void BSTBTreePolicy_dtor_hkbNode(BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>* policy);
extern "C" void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32>* arena);

namespace AnimationSpeedInformationUtils {
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot);

// src: PC_PDB_2019 0x141884030
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot)
{
    BShkbUtils::GraphTraverser traverser;
    BShkbUtils_GraphTraverser_ctor(&traverser, 4, (hkbNode*)&arSubGraphRoot);
    for (hkbNode* node = BShkbUtils_GraphTraverser_Next(&traverser); node; node = BShkbUtils_GraphTraverser_Next(&traverser))
    {
        if (node->m_type == 8)
            node->m_flags &= ~4ULL;
    }
    BSTBTreePolicy_dtor_hkbNode(&traverser.visited);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser.arena);
}
}
}   // namespace ns_AnimationSpeedInformationUtils_CleanUpSubgraphFromSpeedInformation

// @f4 0x1418840b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationSpeedInformationUtils_lambda_86f5e395_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AnimationSpeedInformationUtils_lambda_86f5e395_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_AnimationSpeedInformationUtils_lambda_86f5e395_operator_call

// @f4 0x141884140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationSpeedInformationUtils_lambda_a7136321_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AnimationSpeedInformationUtils_lambda_a7136321_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_AnimationSpeedInformationUtils_lambda_a7136321_operator_call

// @f4 0x141884190  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationSpeedInformationUtils_lambda_a7136321_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x141884220  bsanimation/AnimationSpeedInformationUtils.cpp:34
bool AnimationSpeedInformation_GetContourForStateMachine(uint8_t *, uint8_t *, uint8_t *);
void BShkbUtils_CreateBehaviorPrependedName(uint8_t *, uint8_t *, uint8_t *);
bool BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

inline void decref_25(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool StateMachineSpeedInformationInitializationFunctor_operator_call(uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    int *v1;
    bool v2;
    uint8_t *v3;
    char *v4;
    uint64_t *home_8;
    uint64_t home_10;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s138;

    m_s138.f1 = (char *)0x0;
    m_s138.f2 = 0;
    BShkbUtils_CreateBehaviorPrependedName (*(uint8_t **)(a2 + 0x10),(uint8_t *)(a3 + 0x38),m_s138.f0);
    v4 = "";
    if (m_s138.f1 != (char *)0x0) {
        v4 = m_s138.f1;
    }
    home_8 = (uint64_t *)0x0;
    v3 = (uint8_t *)BSFixedString_ctor_char((uint8_t *)(&home_10),v4);
    v2 = AnimationSpeedInformation_GetContourForStateMachine (*(uint8_t **)(a1 + 8),v3, (uint8_t *) &home_8);
    BSFixedString_dtor((uint8_t *)(&home_10));
    if (v2) {
        *(uint64_t *)(a3 + 0x30) = *(uint64_t *)(a3 + 0x30) | 4;
    }
    v2 = BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call(a1,a2,a3,a4,a5);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_25(v1, home_8);
    }
    return v2;
}

// @f4 0x141884310
namespace ns_StateMachineSpeedInformationInitializationFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (.?AVStateMachineSpeedInformationInitializationFunctor@?A0xbf325e0c@@; in an anonymous namespace in the original)
class StateMachineSpeedInformationInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~StateMachineSpeedInformationInitializationFunctor() {}
};

// src: RTTI (slot 0 of StateMachineSpeedInformationInitializationFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StateMachineSpeedInformationInitializationFunctor* object, unsigned int flags)
{
    object->StateMachineSpeedInformationInitializationFunctor::~StateMachineSpeedInformationInitializationFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StateMachineSpeedInformationInitializationFunctor_scalar_deleting_dtor

// @f4 0x142ae1f50  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils);
}

// @f4 0x142ae1f60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationSpeedInformationUtils {
extern float DEG_1_AnimationSpeedInformationUtils;
extern float DEG_15_AnimationSpeedInformationUtils;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformationUtils()
{
    DEG_15_AnimationSpeedInformationUtils = DEG_1_AnimationSpeedInformationUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSpeedInformationUtils

// @f4 0x142ae1f80  bscore/bscoremath.h:44
extern float DEG_TO_RAD_AnimationSpeedInformationUtils;
extern float DEG_1_AnimationSpeedInformationUtils;

void init_DEG_1_AnimationSpeedInformationUtils()
{
    DEG_1_AnimationSpeedInformationUtils = DEG_TO_RAD_AnimationSpeedInformationUtils;
}

// @f4 0x142ae1fa0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationSpeedInformationUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationSpeedInformationUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationSpeedInformationUtils, 0);
}

// @f4 0x142ae1fb0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_AnimationSpeedInformationUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationUtils = DEG_15_AnimationSpeedInformationUtils;
}

// @f4 0x142bfcad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationSpeedInformationUtils
