// Functions of bsanimation/BShkbSaveLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <string.h>
#include <atomic>
#include "havok_base.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/HandleOwner.h"
#include "shared/HashNode.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/SharedObject.h"
#include "shared/hkObj.h"
#include "shared/SubgraphIdentifier.h"
#include "hkbContext.h"
#include "shared/PoolBlock.h"
#include "fields/hkbStateMachine.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"

// @f4 0x14172d000  bsanimation/BShkbSaveLoadUtils.cpp:129
namespace ns_BShkbUtils_SavedStateMachineData_ctor_char {
struct SavedStateMachineData
{
    const char* name;
    void* texture;
    uint32_t flags;
    uint16_t left;
    uint16_t top;
    uint16_t right;
    uint16_t bottom;
};

void BSFixedString_ctor_char(const char** name, const char* text);

SavedStateMachineData* BShkbUtils_SavedStateMachineData_ctor_char(SavedStateMachineData* region, const char* apActiveStateName, void* const* arIdentifierC,
                             int aiActiveStateID, uint16_t auiActiveTransitionInfoArrayIndex, uint16_t auiNumActiveTransitions,
                             uint16_t auiIntervalTransitionInfoArrayIndex, uint16_t auiNumIntervalTransitions)
{
    BSFixedString_ctor_char(&region->name, apActiveStateName);
    region->texture = *arIdentifierC;
    region->flags = aiActiveStateID;
    region->left = auiActiveTransitionInfoArrayIndex;
    region->top = auiNumActiveTransitions;
    region->right = auiIntervalTransitionInfoArrayIndex;
    region->bottom = auiNumIntervalTransitions;
    return region;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_ctor_char

// @f4 0x14172f2f0  bsanimation/BShkbSaveLoadUtils.cpp:929
namespace ns_BShkbUtils_RestoreSaveInformation {
// src: PDB 1.10.155
struct hkbBehaviorGraph;
struct hkRefPtrBehaviorGraph
{
    hkbBehaviorGraph* m_pntr;
};

// src: PDB 1.10.155
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkReferencedObject;
class hkbCharacterSetup;
struct hkbCharacter
{
    char m_base[0x10];
    char m_nearbyCharacters[0x10];
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    char m_pad2c[4];
    hkbGeneratorOutput* m_generatorOutput;
    void* m_name;
    hkbRagdollDriver* m_ragdollDriver;
    hkbRagdollInterface* m_ragdollInterface;
    hkbCharacterControllerDriver* m_characterControllerDriver;
    hkbFootIkDriver* m_footIkDriver;
    hkbHandIkDriver* m_handIkDriver;
    hkbDockingDriver* m_dockingDriver;
    hkReferencedObject* m_aiControlDriver;
    hkbCharacterSetup* m_setup;
    hkRefPtrBehaviorGraph m_behaviorGraph;
};

// src: PDB 1.10.155
struct GraphInspectionConfiguration
{
    float fOffsetTime;
    bool bCheckClips;
    bool bCheckStateMachines;
    bool bUpdateBehavior;
    bool bRecurseAllBlenderChildren;
    bool bCheckModifiers;
    bool bInitiallyInactive;
    bool bCheckAllMSGChildren;
    bool bActivateWhileRecursing;
    bool bRestoring;
};

// src: PDB 1.10.155
struct SaveDataRestoreFunctor
{
    const unsigned char* __vftable;
    const void* rDataToLoadC;
    const void* rEventToIDC;
    unsigned char SaveVersionC;
};

extern const unsigned char SaveDataRestoreFunctor_vftable[];

extern void BShkbUtils_GraphInspection(GraphInspectionConfiguration* aConfig,
                          hkbCharacter* aCharacter,
                          SaveDataRestoreFunctor* aFunctor);

// Restores saved behavior data when the character has a behavior graph.
// src: PDB 1.10.155 BShkbUtils::RestoreSaveInformation
void BShkbUtils_RestoreSaveInformation(hkbCharacter& arCharacter, const void* arLoadData,
                   const void* arEventToID, unsigned char aSaveVersionC)
{
    if (arCharacter.m_behaviorGraph.m_pntr == nullptr)
        return;

    GraphInspectionConfiguration config;
    SaveDataRestoreFunctor setupFunctor;

    setupFunctor.rDataToLoadC = arLoadData;
    config.fOffsetTime = 0.0f;
    config.bCheckClips = true;
    config.bCheckStateMachines = true;
    config.bUpdateBehavior = true;
    config.bRecurseAllBlenderChildren = false;
    config.bInitiallyInactive = false;
    config.bCheckAllMSGChildren = false;
    config.bActivateWhileRecursing = false;
    config.bRestoring = true;
    config.bCheckModifiers = true;
    setupFunctor.__vftable = SaveDataRestoreFunctor_vftable;
    setupFunctor.rEventToIDC = arEventToID;
    setupFunctor.SaveVersionC = aSaveVersionC;

    BShkbUtils_GraphInspection(&config, &arCharacter, &setupFunctor);
}
}   // namespace ns_BShkbUtils_RestoreSaveInformation

// @f4 0x14172f360  bsanimation/BShkbSaveLoadUtils.cpp:943
namespace ns_BShkbUtils_GetActiveDynamicIdlesForCharacter {
// src: PC_PDB_2019 0x14172f360
class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* p;
};
template<class T, class A, unsigned N> class BSTObjectArena { public: char pad[16]; };
template<class T, class A, unsigned N>
unsigned int AddUnique(BSTObjectArena<T, A, N>& arr, const T& v) throw();

struct IdleNode { char pad0[0x30]; unsigned char flags; char pad1[0x43 - 0x31]; unsigned char type; char pad2[0x90 - 0x44]; unsigned long long name; };
struct IdleEntry { void* pad; IdleNode* node; };
struct IdleArray { IdleEntry** data; int size; };
struct hkbCharacter_sub : public hkReferencedObject { char pad[0xe0 - 0x10]; IdleArray* idles; char pad2[0x1aa - 0xe8]; char active; };
class hkbCharacter { public: char pad[0x80]; hkbCharacter_sub* sub; };
bool BShkbUtils_GetActiveDynamicIdlesForCharacter(const hkbCharacter& arCharacterC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arIdleFilenameA)
{
    bool added = false;
    hkbCharacter_sub* s = arCharacterC.sub;
    if (s) {
        s->addReference();
        if (s->active) {
            IdleEntry** it = s->idles->data;
            IdleEntry** end = it + s->idles->size;
            for (; it != end; ++it) {
                IdleEntry* e = *it;
                if (e && e->node) {
                    IdleNode* n = e->node;
                    if (n->type == 4 && (n->flags & 8)) {
                        AddUnique(arIdleFilenameA, BSFixedString((const char*)(n->name & ~1ULL)));
                        added = true;
                    }
                }
            }
        }
        s->removeReference();
    }
    return added;
}
}   // namespace ns_BShkbUtils_GetActiveDynamicIdlesForCharacter

// @f4 0x14172f480  bsanimation/BShkbSaveLoadUtils.cpp:963
namespace ns_GetStateNameByIndex {
// Copies the name of entry index (its tagged text pointer at +0x60, low bit masked off) into the caller's string and
// reports whether the result is non-empty. Real name unknown.

// src: symbol map (BSFixedString(const char*) and ~BSFixedString are bound)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString() throw();

    const char* data;
};

void BSFixedString_operator_assign_2(BSFixedString* string, const BSFixedString& rhs) throw();   // BSFixedString assignment
uint32_t BSFixedString_QLength(const BSFixedString* string);                   // length

struct NamedEntry
{
    char unk00[0x60];
    uintptr_t nameBits;   // 60 (low bit is a flag)
};

struct NamedEntries
{
    bool GetName(int32_t index, BSFixedString& name) const;

    char unk00[0xd0];
    NamedEntry** entries;   // d0
    int32_t count;                   // d8
};

bool NamedEntries::GetName(int32_t aiStateIndex, BSFixedString& arStateName) const
{
    if (aiStateIndex >= 0 && aiStateIndex < count)
        BSFixedString_operator_assign_2(&arStateName, BSFixedString((const char*)(entries[aiStateIndex]->nameBits & ~(uintptr_t)1)));
    return BSFixedString_QLength(&arStateName) != 0;
}
}   // namespace ns_GetStateNameByIndex

// @f4 0x14172f4f0  bsanimation/BShkbSaveLoadUtils.cpp:976
namespace ns_GetStateNameByID {
extern "C" int hkbStateMachine_getStateIndex(void* self);
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_operator_assign_2(void* self, void* other);
extern "C" int BSFixedString_QLength(void* self);

struct Cls {
    uint8_t unk00[0xd0];
    void** unk_d0;
    int unk_d8;
};

extern "C" bool GetStateNameByID(Cls* arStateMachine, void* aiStateID, void* arStateName)
{
    int idx = hkbStateMachine_getStateIndex(arStateMachine);
    if (idx >= 0 && idx < arStateMachine->unk_d8) {
        void* entry = arStateMachine->unk_d0[idx];
        const char* str = reinterpret_cast<const char*>(
            reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x60)) & ~1ULL);
        uint8_t tmp[8];
        void* r = BSFixedString_ctor_char(tmp, str);
        BSFixedString_operator_assign_2(arStateName, r);
        BSFixedString_dtor(tmp);
    }
    return BSFixedString_QLength(arStateName) != 0;
}
}   // namespace ns_GetStateNameByID

// @f4 0x14172f570  bsanimation/BShkbSaveLoadUtils.cpp:984
namespace ns_FindStateIDByName {
struct NameKey;

bool operator_eq_BSFixedString_char(const NameKey* name, uintptr_t other);

// A named entry; bit 0 of the name pointer is a flag.
struct NamedSlot
{
    uint8_t pad00[0x60];
    uintptr_t taggedName;  // 0x60
    int32_t id;            // 0x68
};

struct SlotTable
{
    uint8_t pad00[0xd0];
    NamedSlot** slots;  // 0xd0
    int32_t count;      // 0xd8

    int32_t FindStateIDByName(const NameKey* name);
};

// Returns the ID of the first slot whose name matches, or -1.
int32_t SlotTable::FindStateIDByName(const NameKey* arStateName)
{
    int32_t id = -1;
    for (int32_t i = 0; i < count && id == -1; ++i)
    {
        NamedSlot* slot = slots[i];
        if (operator_eq_BSFixedString_char(arStateName, slot->taggedName & ~(uintptr_t)1))
            id = slot->id;
    }
    return id;
}
}   // namespace ns_FindStateIDByName

// @f4 0x14172f700  bsanimation/BShkbSaveLoadUtils.cpp:1031
namespace ns_GetIDFromIdentifier {
class BSBehaviorGraphSwapSingleton;
class BShkbAnimationGraph;
class hkbBehaviorGraph;
namespace BShkbAnimationGraphHelpers { BShkbAnimationGraph * GetGraphFromRootBehavior(hkbBehaviorGraph const &); }
int GetIDFromIdentifier(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4);
class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph &, unsigned __int64, SubgraphIdentifier &);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
uint8_t SubgraphIdentifier_ctor_BSSubGraphDataTypes(int64_t *);

bool operator_eq_BSFixedString_char(uint8_t *, char *);

int GetIDFromIdentifier(uint8_t *arRootBehavior,int64_t arStateMachine,int64_t *arIdentifierC, uint8_t *arStateName)
{
    int64_t v1;
    bool v2;
    uint8_t *v3;
    int64_t v4;
    int index;
    int v6;
    int v7;
    int64_t index2;
    int64_t identifierToTest;
    int64_t *home_18;
    uint8_t *home_20;

    v7 = -1;
    index = 1;
    v6 = -1;
    if (1 < *(int *)(arStateMachine + 0xd8)) {
        index2 = 8;
        home_18 = arIdentifierC;
        home_20 = arStateName;
        do {
            if (v7 != -1) break;
            v3 = ((uint8_t *)(BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(*(hkbBehaviorGraph const *)(arRootBehavior))));
            v1 = *(int64_t *)(index2 + *(int64_t *)(arStateMachine + 0xd0));
            v4 = *(int64_t *)(v1 + 0x58);
            if ((v4 == 0) || (*(char *)(v4 + 0x43) != '\x01')) {
                v4 = 0;
            }
            SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifierToTest);
            if (!((((v3 == (uint8_t *)0x0) || (v4 == 0)) || (v2 = ((BSBehaviorGraphSwapSingleton *)(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton))->GetSubGraphID(*(BShkbAnimationGraph *)(v3), *(uint64_t *)(v4 + 0x30), *(SubgraphIdentifier *)((uint8_t *)&identifierToTest)), !v2)) || (identifierToTest != *home_18))) {
                v7 = *(int *)(v1 + 0x68);
            }
            else {
                if ((v6 == -1) && (v2 = operator_eq_BSFixedString_char(home_20, (char *)(*(uint64_t *)(v1 + 0x60) & 0xfffffffffffffffe)), v2)) {
                    v6 = *(int *)(v1 + 0x68);
                }
            }
            index = index + 1;
            index2 = index2 + 8;
        } while (index < *(int *)(arStateMachine + 0xd8));
    }
    return (v7 != -1 ? v7 : v6);
}
}   // namespace ns_GetIDFromIdentifier

// @f4 0x14172f840  bsanimation/BShkbSaveLoadUtils.cpp:1052
namespace ns_GetSubgraphNodeIDPrefix {

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* self); // SubgraphIdentifier::SubgraphIdentifier

class BShkbAnimationGraph;
class hkbNode {
public:
    char pad0[0xd0];
};

struct SubgraphExtra {
    char pad0[0x40];
    uint16_t flags;
};

struct SubgraphNode {
    char pad0[0x30];
    uint64_t subgraphKey;
    char pad1[0x0b];
    uint8_t nodeKind;
    char pad2[0x7c];
    SubgraphExtra* extra;
};

struct StateInfo {
    char pad0[0x58];
    SubgraphNode* node;
};

struct StateArray {
    StateInfo** data;
    int size;
    StateInfo* operator[](int index) const { return data[index]; }
};

class hkbStateMachine : public hkbNode {
public:
    StateArray states;
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* templateNode) const;
};

class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& graph, uint64_t key, SubgraphIdentifier& out);
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& root);
}
namespace BSBehaviorGraphSwapUtils {
hkbStateMachine& GetTemplateStateMachine();
}
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;

namespace {
// src: PC_PDB_2019 0x14172f840
unsigned short GetSubgraphNodeIDPrefix(const hkbBehaviorGraph& arRootBehavior, const SubgraphIdentifier& arIdentifierC)
{
    short prefix = 0;
    hkbStateMachine* machine = static_cast<hkbStateMachine*>(arRootBehavior.getNodeClone(&BSBehaviorGraphSwapUtils::GetTemplateStateMachine()));
    int i = 1;
    do {
        if (!machine || i >= machine->states.size)
            break;
        BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        StateInfo* state = machine->states[i];
        SubgraphNode* node = (state->node && state->node->nodeKind == 1) ? state->node : 0;
        SubgraphIdentifier identifierToTest;
        SubgraphIdentifier_ctor_BSSubGraphDataTypes(&identifierToTest);
        if (graph && node && BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton->GetSubGraphID(*graph, node->subgraphKey, identifierToTest)
            && identifierToTest.ulIdentifier == arIdentifierC.ulIdentifier) {
            prefix = node->extra ? (node->extra->flags & ~0x1ff) : 0;
        }
        ++i;
    } while (prefix == 0);
    return prefix;
}
}
}   // namespace ns_GetSubgraphNodeIDPrefix

// @f4 0x14172f950  bsanimation/BShkbSaveLoadUtils.cpp:1071
namespace ns_ValidateFromStateMachineID {
// src: PC_PDB_2019 0x14172f950 `anonymous namespace'::ValidateFromStateMachineID
class BSFixedString;
bool operator==(const BSFixedString& a, const char* b);
bool operator!=(const BSFixedString& a, const char* b);
struct LocalSM { char pad[0x38]; unsigned __int64 name; unsigned short id; }; // src: reasoned
struct SMInfo { LocalSM* sm; char pad[0x28]; }; // src: reasoned
class hkbBehaviorGraph { public:
class GlobalTransitionData : public hkReferencedObject { // src: reasoned
public:
    SMInfo* infos; int count; char pad[0x34];
    hkMapBase<hkUlong, hkUlong> map;
};
    const GlobalTransitionData* getGlobalTransitionData() const; };

void ValidateFromStateMachineID(const hkbBehaviorGraph& arRootBehaviorC, const BSFixedString& arNameC, short& arStateMachineID)
{
    const hkbBehaviorGraph::GlobalTransitionData* data = arRootBehaviorC.getGlobalTransitionData();
    if (data) {
        data->addReference();
        const LocalSM* sm = (const LocalSM*)data->map.getWithDefault((unsigned short)arStateMachineID, 0);
        if (!sm || arNameC != (const char*)(sm->name & ~1ULL)) {
            bool found = false;
            for (short i = 0; i < data->count; ++i) {
                if (found) break;
                const LocalSM* e = data->infos[i].sm;
                if (e && ((e->id ^ (unsigned short)arStateMachineID) & 0xfe00) == 0 && arNameC == (const char*)(e->name & ~1ULL)) {
                    arStateMachineID = e->id;
                    found = true;
                }
            }
        }
        data->removeReference();
    }
}
}   // namespace ns_ValidateFromStateMachineID

// @f4 0x14172fc80  bsanimation/BShkbSaveLoadUtils.cpp:1167
namespace ns_CreateIntervalSaveInformation {
struct Head
{
    char data[0x10];
};

struct Sub
{
    char pad00[8];
    uint32_t count;     // 0x08
};

struct TransitionInfoArray : public Head, public Sub
{
};

struct StateInfo
{
    char pad00[0x50];
    TransitionInfoArray* holder;   // 0x50
};

struct Owner
{
    char pad00[0x68];
    void* handler;              // 0x68
};

struct hkbStateMachine
{
    char pad00[0xc0];
    int m_currentStateId;                    // 0xc0
    char pad0c4[0xc];
    StateInfo** m_states_m_data;  // 0xd0
    char pad0d8[8];
    TransitionInfoArray* m_wildcardTransitions;    // 0xe0
    char pad0e8[0x18];
    char first[0x10];           // 0x100
    char second[0x10];          // 0x110
};

struct Context
{
    char pad00[0xc8];
    Owner* owner;     // 0xc8
};

int hkbStateMachine_getStateIndex(hkbStateMachine* object, int key);
int CreateIntervalSaveInformationHelper(void* handler, hkbStateMachine* object, Sub* list, void* slot, bool flag, void* out);

int CreateIntervalSaveInformation(Context* arLocalBehavior, hkbStateMachine* arStateMachine, void* arIntervalDataA)
{
    int result = 0;
    if (arLocalBehavior->owner && arLocalBehavior->owner->handler)
    {
        void* handler = arLocalBehavior->owner->handler;
        int index = hkbStateMachine_getStateIndex(arStateMachine, arStateMachine->m_currentStateId);
        TransitionInfoArray* holder = arStateMachine->m_states_m_data[index]->holder;
        if (holder && holder->count)
            result = CreateIntervalSaveInformationHelper(handler, arStateMachine, holder, arStateMachine->first, false, arIntervalDataA);
        TransitionInfoArray* extra = arStateMachine->m_wildcardTransitions;
        if (extra)
        {
            Sub* list = extra;
            if (list && list->count)
                result += CreateIntervalSaveInformationHelper(handler, arStateMachine, list, arStateMachine->second, true, arIntervalDataA);
        }
    }
    return result;
}
}   // namespace ns_CreateIntervalSaveInformation

// @f4 0x141730130  bsanimation/BShkbSaveLoadUtils.cpp:1268
namespace ns_ApplyLoadedGamebryoSequenceGenertorData {
// (anonymous namespace)::ApplyLoadedGamebryoSequenceGenertorData (0x141730130): hands a sequence generator the value
// loaded for it, when there is one.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    __forceinline bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
__forceinline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                        public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                           BSTScatterTableDefaultHashPolicy<Key>,
                                                                           BSTScatterTableScrapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                           8> >
{
};


class BGSGamebryoSequenceGenerator
{
public:
    virtual ~BGSGamebryoSequenceGenerator();
    virtual void V08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual void isValid();
    virtual void precompute();
    virtual void cloneNode();
    virtual void createInternalState();
    virtual void getInternalState();
    virtual void getInternalStateUser();
    virtual void setInternalState();
    virtual void setInternalStateUser();
    virtual void getActiveEvents();
    virtual void getActiveVariablesSpecial();
    virtual void generate();
    virtual void canRecycleOutput();
    virtual void updateSync();
    virtual void SetLoadedValue(const hkbContext& arContext, float afValue);    // d0
};

namespace
{
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext, const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceGeneratorData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad);

    // src: PC_PDB_2019 0x141730130
    void ApplyLoadedGamebryoSequenceGenertorData(const hkbContext& arContext, const BSFixedString& arPrependedGeneratorName,
                                                 const BSTScrapHashMap<BSFixedString, float>& arSequenceGeneratorData,
                                                 BGSGamebryoSequenceGenerator& arSequenceGeneratorToLoad)
    {
        const BSFixedString* const& rpName = &arPrependedGeneratorName;
        float fValue;
        if (arSequenceGeneratorData.GetValue(*rpName, fValue))
            arSequenceGeneratorToLoad.SetLoadedValue(arContext, fValue);
    }
}

// Keeps the anonymous-namespace function emitted.
void (*const ApplyLoadedGamebryoSequenceGenertorData_hkbContext_BSFixedString_ref)(const hkbContext&, const BSFixedString&, const BSTScrapHashMap<BSFixedString, float>&,
                                BGSGamebryoSequenceGenerator&) = ApplyLoadedGamebryoSequenceGenertorData;
}   // namespace ns_ApplyLoadedGamebryoSequenceGenertorData

// @f4 0x1417301f0  bsanimation/BShkbSaveLoadUtils.cpp:1311
namespace ns_ApplyLoadedLayerGeneratorData {
extern "C" const float real_3f800000;             // 1.0f // src: PDB 1.10.155
extern "C" int FindAppropriateLayerIndex(void* layers, int index, const void* name); // FindAppropriateLayerIndex // src: PDB 1.10.155

struct SavedLayerGeneratorData
{
    int m_layerStartIndex;          // 0x00
    unsigned int m_numberOfLayers;  // 0x04
};

struct SavedLayerData
{
    char pad0[8];
    float m_onFraction;         // 0x08
    signed char m_fadingState;  // 0x0c
    char padD[3];
};

struct SavedLayerDataArray
{
    char pad0[8];
    SavedLayerData* pBuffer;    // 0x08
};

struct hkbLayer
{
    char pad0[0x48];
    float m_fadeInDuration;     // 0x48
    float m_fadeOutDuration;    // 0x4c
};

struct LayerInternalState
{
    float m_weight;             // 0x00
    float m_timeElapsed;        // 0x04
    float m_onFraction;         // 0x08
    signed char m_fadingState;  // 0x0c
    char padD[3];
};

struct LayerArray
{
    hkbLayer** m_data;          // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

struct InternalStateArray
{
    LayerInternalState* m_data; // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};


struct hkbLayerGenerator
{
    virtual void vf0() {}
    virtual void vf1() {}
    virtual void getClassType() {}
    virtual void deleteThisReferencedObject() {}
    virtual void collectBindables() {}
    virtual void copyVariablesToMembers() {}
    virtual void copyVariableToEnable() {}
    virtual void activate() {}
    virtual int update(const hkbContext* arContext, float arDeltaTime) { return 0; }   // slot 8 // src: PDB 1.10.155

    char pad8[0x80];                            // 0x08
    LayerArray m_layers;                        // 0x88
    short m_indexOfSyncMasterChild;             // 0x98
    unsigned short m_flags;                     // 0x9a
    int m_numActiveLayers;                      // 0x9c
    InternalStateArray m_layerInternalStates;   // 0xa0
};

// ApplyLoadedLayerGeneratorData // src: PDB 1.10.155
void ApplyLoadedLayerGeneratorData(const hkbContext* arContext, hkbLayerGenerator* arLayerGenerator,
                   const SavedLayerGeneratorData* arLayerGeneratorData,
                   const SavedLayerDataArray* arLayerData)
{
    unsigned int i = 0;
    if (i < arLayerGeneratorData->m_numberOfLayers)
    {
        const float one = real_3f800000;
        do
        {
            const SavedLayerData* layerData =
                &arLayerData->pBuffer[arLayerGeneratorData->m_layerStartIndex + i];

            const int index = FindAppropriateLayerIndex(&arLayerGenerator->m_layers, i, layerData);

            hkbLayer* layer;
            if (index != -1)
                layer = arLayerGenerator->m_layers.m_data[index];
            else
                layer = nullptr;

            std::atomic_signal_fence(std::memory_order_seq_cst);

            LayerInternalState* state;
            if (index == -1)
                state = nullptr;
            else if (index < 0 || index >= arLayerGenerator->m_layerInternalStates.m_size)
                state = nullptr;
            else
                state = &arLayerGenerator->m_layerInternalStates.m_data[index];

            if (layer != nullptr && state != nullptr)
            {
                const signed char fadeState = layerData->m_fadingState;
                state->m_fadingState = fadeState;
                const float onFraction = layerData->m_onFraction;
                state->m_onFraction = onFraction;

                switch (fadeState)
                {
                case 1: // FADING_STATE_IN // src: PDB 1.10.155
                    state->m_timeElapsed = onFraction * layer->m_fadeInDuration;
                    break;
                case 2: // FADING_STATE_OUT // src: PDB 1.10.155
                    state->m_timeElapsed = (one - onFraction) * layer->m_fadeOutDuration;
                    break;
                }
            }
            ++i;
        } while (i < arLayerGeneratorData->m_numberOfLayers);
    }

    if (arLayerGeneratorData->m_numberOfLayers > 0)
        arLayerGenerator->update(arContext, 0.0f);
}
}   // namespace ns_ApplyLoadedLayerGeneratorData

// @f4 0x141730330  bsanimation/BShkbSaveLoadUtils.cpp:1344
namespace ns_ApplyManualSelectorGeneratorData {
class hkbBehaviorGraph;
class hkbNode;
class hkbGenerator;
class hkbTransitionEffect;

struct hkbCharacter {
    hkUint8 m_pad0[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;

    __forceinline hkbBehaviorGraph* getBehavior() const {
        return m_behavior ? m_behavior : m_character->m_behaviorGraph;
    }
};

class hkbBehaviorGraph {
public:
    hkUint16 getUniqueIdForTransitionEffect();
    void requestUpdateActiveNodes(const hkbContext& ctx, hkbNode* node, bool force);
};

class hkbTransitionEffect {
public:
    virtual ~hkbTransitionEffect();
    virtual void v1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void collectBindables();
    virtual void copyVariablesToMembers();
    virtual void copyVariableToEnable();
    virtual void activate();
    virtual void update();
    virtual void handleEvent();
    virtual void deactivate();
    virtual void getMaxNumChildren();
    virtual void getChildren();
    virtual void isValid();
    virtual void precompute();
    virtual hkbTransitionEffect* clone(hkbBehaviorGraph* behavior);

    hkUint8 m_pad8[0x38];
    hkUint16 m_id;
    hkUint8 m_pad42[0x56];
    hkbGenerator* m_fromGenerator;
    hkbGenerator* m_toGenerator;
};

class hkbStateMachine {
public:
    struct ActiveTransitionInfo {
        struct NestedInfo {
            hkInt16 m_a;
            hkInt16 m_b;
            hkInt16 m_c;
            NestedInfo() : m_a(-2), m_b(-1), m_c(-1) {}
        };
        hkbTransitionEffect* m_transitionEffect;
        void* m_transitionEffectInternalStateInfo;
        NestedInfo m_n1;
        NestedInfo m_n2;
        int m_fromStateIndex;
        int m_toStateIndex;
        int m_pad24;

        ActiveTransitionInfo()
            : m_transitionEffectInternalStateInfo(0)
        {}

        ~ActiveTransitionInfo();
    };

    hkUint8 m_pad0[0x88];
    hkArray<hkbGenerator*> m_states;
    hkUint8 m_pad98[0x10];
    hkBool m_echoNextUpdate;
    hkUint8 m_padA9[7];
    hkbTransitionEffect* m_wildcardTransition;
    hkInt16 m_currentStateIndex;
    hkInt16 m_previousStateIndex;
    hkUint8 m_padBC[4];
    hkArray<ActiveTransitionInfo> m_activeTransitions;
};

struct StateSnapshot {
    hkUint8 m_pad0[8];
    hkInt16 m_currentStateId;
    hkUint16 m_startTransitionIndex;
    hkUint16 m_numTransitions;
};

struct TransitionEntry {
    hkUint8 m_pad0[8];
    hkUint8 m_fromStateInfo[0x10];
    hkUint8 m_toStateInfo[0x20];
    int m_toStateId;
    hkUint8 m_pad3C[8];
    hkInt16 m_fromStateId;
    hkUint8 m_pad46[2];
};

struct TransitionStorage {
    hkUint8 m_pad0[8];
    TransitionEntry* m_data;
    hkUint8 m_pad10[8];
    hkUint32 m_size;
};

extern "C" int GetManualSelectorIndexFromIndexAndName(hkbStateMachine* sm, int stateId, const void* info);

void restoreStateMachineTransitions(
    const hkbContext& arContext,
    hkbStateMachine* arManualSelector,
    const StateSnapshot* arManualSelectorData,
    const TransitionStorage* arSavedTransitionA)
{
    hkUint32 endIdx = (hkUint32)arManualSelectorData->m_startTransitionIndex + (hkUint32)arManualSelectorData->m_numTransitions;
    hkUint32 maxEnd = arSavedTransitionA->m_size;
    if (endIdx < maxEnd) {
        maxEnd = endIdx;
    }

    hkArray<hkbStateMachine::ActiveTransitionInfo>& activeTransitions = arManualSelector->m_activeTransitions;
    bool changed = false;
    if (activeTransitions.getSize() > 0) {
        activeTransitions.clear();
        changed = true;
    }

    int stateIdx = GetManualSelectorIndexFromIndexAndName(arManualSelector, (int)arManualSelectorData->m_currentStateId, arManualSelectorData);
    if ((hkUint32)stateIdx <= (hkUint32)arManualSelector->m_states.getSize()) {
        changed = (arManualSelector->m_currentStateIndex != (hkInt16)stateIdx) || changed;
        arManualSelector->m_currentStateIndex = (hkInt16)stateIdx;
        if (!arManualSelector->m_echoNextUpdate) {
            arManualSelector->m_previousStateIndex = (hkInt16)stateIdx;
        }
    }

    for (hkUint32 i = arManualSelectorData->m_startTransitionIndex; arManualSelector->m_wildcardTransition && arContext.getBehavior() && i < maxEnd; ++i) {
        const TransitionEntry& entry = arSavedTransitionA->m_data[i];
        int toIdx = GetManualSelectorIndexFromIndexAndName(arManualSelector, entry.m_toStateId, &entry.m_toStateInfo);
        int fromIdx = (entry.m_fromStateId >= 0)
            ? GetManualSelectorIndexFromIndexAndName(arManualSelector, entry.m_fromStateId, &entry.m_fromStateInfo)
            : (int)entry.m_fromStateId;

        hkbGenerator* fromGen;
        if (fromIdx >= 0) {
            fromGen = arManualSelector->m_states[fromIdx];
        } else if (activeTransitions.getSize() > 0) {
            fromGen = (hkbGenerator*)activeTransitions.back().m_transitionEffect;
        } else {
            fromGen = 0;
        }

        hkbGenerator* toGen = ((hkUint32)toIdx < (hkUint32)arManualSelector->m_states.getSize()) ? arManualSelector->m_states[toIdx] : 0;
        if (fromGen && toGen) {
            hkbTransitionEffect* te = arManualSelector->m_wildcardTransition->clone(arContext.getBehavior());
            te->m_fromGenerator = fromGen;
            te->m_toGenerator = toGen;
            te->m_id = arContext.getBehavior()->getUniqueIdForTransitionEffect();
            hkbStateMachine::ActiveTransitionInfo& info = activeTransitions.expandOne();
            info.m_fromStateIndex = fromIdx;
            info.m_toStateIndex = toIdx;
            info.m_transitionEffect = te;
        }
    }

    if ((changed || arManualSelectorData->m_numTransitions > 0) && arContext.getBehavior()) {
        arContext.getBehavior()->requestUpdateActiveNodes(arContext, (hkbNode*)arManualSelector, true);
    }
}
}   // namespace ns_ApplyManualSelectorGeneratorData

// @f4 0x141730650  bsanimation/BShkbSaveLoadUtils.cpp:66
// Sixteen and forty-eight bytes of floats, copied whole.
struct FloatBlock16
{
	float m_f00, m_f04, m_f08, m_f0C;
};

struct FloatBlock48
{
	float m_f00, m_f04, m_f08, m_f0C, m_f10, m_f14, m_f18, m_f1C, m_f20, m_f24, m_f28, m_f2C;
};

// The destination: the parts written by CopyToLookAtModifierBoneData at their offsets.
struct StateTarget
{
	uint64_t     unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t     unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t     unk080, unk088;                                                  // 080-08F
	FloatBlock16 m_block090;  // 090
	FloatBlock16 m_block0A0;  // 0A0
	uint32_t     m_value0B0;  // 0B0
	uint32_t     unk0B4;      // 0B4
	uint64_t     unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0;  // 0B8-0F7
	uint64_t     unk0F8, unk100, unk108, unk110, unk118;                          // 0F8-11F
	uint32_t     m_value120;  // 120
	uint32_t     m_value124;  // 124
	uint64_t     unk128;      // 128
	FloatBlock48 m_block130;  // 130
	FloatBlock48 m_block160;  // 160
	uint32_t     m_value190;  // 190
	uint32_t     m_value194;  // 194
	uint64_t     unk198;      // 198
	FloatBlock48 m_block1A0;  // 1A0
	FloatBlock48 m_block1D0;  // 1D0
	uint32_t     m_value200;  // 200
	uint32_t     m_value204;  // 204
};

// The packed source state.
struct PackedState
{
	FloatBlock16 m_block00;  // 00
	FloatBlock16 m_block10;  // 10
	uint32_t     m_value20;  // 20
	uint32_t     m_value24;  // 24
	uint32_t     m_value28;  // 28
	FloatBlock48 m_block2C;  // 2C
	FloatBlock48 m_block5C;  // 5C
	uint32_t     m_value8C;  // 8C
	uint32_t     m_value90;  // 90
	FloatBlock48 m_block94;  // 94
	FloatBlock48 m_blockC4;  // C4
	uint32_t     m_valueF4;  // F4
	uint32_t     m_valueF8;  // F8

	void CopyToLookAtModifierBoneData(StateTarget* a_target);
};

void PackedState::CopyToLookAtModifierBoneData(StateTarget* a_target)
{
	memcpy_s(&a_target->m_block090, sizeof(FloatBlock16), &m_block00, sizeof(FloatBlock16));
	memcpy_s(&a_target->m_block0A0, sizeof(FloatBlock16), &m_block10, sizeof(FloatBlock16));
	a_target->m_value0B0 = m_value20;
	a_target->m_value120 = m_value24;
	a_target->m_value124 = m_value28;
	memcpy_s(&a_target->m_block130, sizeof(FloatBlock48), &m_block2C, sizeof(FloatBlock48));
	memcpy_s(&a_target->m_block160, sizeof(FloatBlock48), &m_block5C, sizeof(FloatBlock48));
	a_target->m_value190 = m_value8C;
	a_target->m_value194 = m_value90;
	memcpy_s(&a_target->m_block1A0, sizeof(FloatBlock48), &m_block94, sizeof(FloatBlock48));
	memcpy_s(&a_target->m_block1D0, sizeof(FloatBlock48), &m_blockC4, sizeof(FloatBlock48));
	a_target->m_value200 = m_valueF4;
	a_target->m_value204 = m_valueF8;
}

// @f4 0x141730760  bsanimation/BShkbSaveLoadUtils.cpp:88
namespace ns_GetIdentifierForStateIndex {
struct Inner {
    char pad0[0x30];
    void* field30;
    char pad38[0x0b];
    uint8_t kind;
};

struct Entry {
    char pad[0x58];
    Inner* inner;
};

struct Owner {
    char pad[0xd0];
    Entry** entries;
    int count;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
void* BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(void* self);
bool BSBehaviorGraphSwapSingleton_GetSubGraphID(void* a, void* b, void* c, void* d);

static Inner* GetInner(Owner* o, int i)
{
    Inner* p = o->entries[i]->inner;
    return p && p->kind == 1 ? p : 0;
}
bool GetIdentifierForStateIndex(void* arRootGenerator, Owner* arStateMachine, int aIndex, void* arIdentifier)
{
    bool result = false;
    if (aIndex > 0 && aIndex < arStateMachine->count) {
        void* target = BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(arRootGenerator);
        Inner* inner = GetInner(arStateMachine, aIndex);
        if (target && inner)
            result = BSBehaviorGraphSwapSingleton_GetSubGraphID(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton, target, inner->field30, arIdentifier);
    }
    return result;
}
}   // namespace ns_GetIdentifierForStateIndex

// @f4 0x1417307f0  bsanimation/BShkbSaveLoadUtils.cpp:106
namespace ns_GetIdentifierForStateID {
extern "C" uint32_t hkbStateMachine_getStateIndex(void* self, uint32_t value);
extern "C" void GetIdentifierForStateIndex(void* self, void* ptr, uint32_t value, void* arg);

extern "C" void GetIdentifierForStateID(void* arRootGenerator, void* arStateMachine, uint32_t aStateID, void* arIdentifier)
{
    uint32_t result = hkbStateMachine_getStateIndex(arStateMachine, aStateID);
    GetIdentifierForStateIndex(arRootGenerator, arStateMachine, result, arIdentifier);
}
}   // namespace ns_GetIdentifierForStateID

// @f4 0x141730840  bsanimation/BShkbSaveLoadUtils.cpp:1135
namespace ns_CreateIntervalSaveInformationHelper {
// CreateIntervalSaveInformationHelper  // src: PC_PDB_2019 0x141730840


extern "C" void BSFixedString_ctor(BSFixedString* self); // BSFixedString::BSFixedString
extern "C" void BSFixedString_ctor_2(BSFixedString* self, const BSFixedString* source); // copy ctor
extern "C" BSFixedString* BSFixedString_operator_shl(BSFixedString* self, const char* text); // operator<<
extern "C" void BSFixedString_dtor(BSFixedString* self); // BSFixedString::~BSFixedString
extern "C" int hkbStateMachine_getStateIndex(const void* stateMachine, int stateId); // hkbStateMachine::getStateIndex
extern "C" void* BSTObjectArena_Reserve_SavedIntervalTransitionInfo(void* arena); // BSTObjectArena::Reserve

// src: PDB 1.10.155
struct hkbStateMachine
{
    struct TransitionInfo
    {
        char pad0[0x30];
        int m_eventId;      // 0x30
        int m_toStateId;    // 0x34
        char pad38[0x0a];
        unsigned short m_flagsStorage; // 0x42
        char pad44[0x04];
    };

    struct StateInfo
    {
        char pad0[0x60];
        hkStringPtr m_name; // 0x60
    };

    char pad0[0xd0];
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states; // 0xd0
};

// src: PDB 1.10.155
struct hkbBehaviorGraphStringData
{
    char pad0[0x10];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames; // 0x10
};

// src: PDB 1.10.155
struct BSTObjectArenaStub
{
    char pad[0x40];
};

namespace BShkbUtils
{
// src: PDB 1.10.155
struct SavedIntervalTransitionInfo
{
    BSFixedString ToStateName;    // 0x00
    BSFixedString EventName;      // 0x08
    bool bWildcardTransition;     // 0x10
    bool bInsideInitiateInterval; // 0x11
    bool bInsideTriggerInterval;  // 0x12
};
} // namespace BShkbUtils

unsigned int CreateIntervalSaveInformationHelper(
    const hkbBehaviorGraphStringData& arStringData,
    const hkbStateMachine& arStateMachine,
    const hkArray<hkbStateMachine::TransitionInfo, hkContainerHeapAllocator>& arTransitionA,
    const hkArray<unsigned char, hkContainerHeapAllocator>& arTransitionFlagA,
    bool abForWildcardC,
    BSTObjectArenaStub& arIntervalDataA)
{
    unsigned int savedCount = 0;

    for (int i = 0; i < arTransitionA.getSize(); ++i)
    {
        const hkbStateMachine::TransitionInfo& transition = arTransitionA[i];
        unsigned short flags = transition.m_flagsStorage;
        if ((flags & 0x20) == 0 && ((flags & 1) != 0 || (flags & 2) != 0))
        {
            int stateIndex = hkbStateMachine_getStateIndex(&arStateMachine, transition.m_toStateId);
            if (stateIndex >= 0 && stateIndex < arStateMachine.m_states.getSize())
            {
                if (transition.m_eventId >= 0 &&
                    transition.m_eventId <= arStringData.m_eventNames.getSize())
                {
                    BShkbUtils::SavedIntervalTransitionInfo intervalTransitionInfo;
                    BSFixedString_ctor(&intervalTransitionInfo.ToStateName);
                    BSFixedString_ctor(&intervalTransitionInfo.EventName);
                    BSFixedString_operator_shl(&intervalTransitionInfo.ToStateName,
                                  arStateMachine.m_states[stateIndex]->m_name.cString());
                    BSFixedString_operator_shl(&intervalTransitionInfo.EventName,
                                  arStringData.m_eventNames[transition.m_eventId].cString());
                    intervalTransitionInfo.bWildcardTransition = abForWildcardC;
                    intervalTransitionInfo.bInsideInitiateInterval = (arTransitionFlagA[i] & 2) != 0;
                    intervalTransitionInfo.bInsideTriggerInterval = (arTransitionFlagA[i] & 1) != 0;

                    void* storage = BSTObjectArena_Reserve_SavedIntervalTransitionInfo(&arIntervalDataA);
                    if (storage != nullptr)
                    {
                        BShkbUtils::SavedIntervalTransitionInfo* saved =
                            static_cast<BShkbUtils::SavedIntervalTransitionInfo*>(storage);
                        BSFixedString_ctor_2(&saved->ToStateName, &intervalTransitionInfo.ToStateName);
                        BSFixedString_ctor_2(&saved->EventName, &intervalTransitionInfo.EventName);
                        saved->bWildcardTransition = intervalTransitionInfo.bWildcardTransition;
                        saved->bInsideInitiateInterval = intervalTransitionInfo.bInsideInitiateInterval;
                        saved->bInsideTriggerInterval = intervalTransitionInfo.bInsideTriggerInterval;
                    }
                    ++savedCount;
                    BSFixedString_dtor(&intervalTransitionInfo.EventName);
                    BSFixedString_dtor(&intervalTransitionInfo.ToStateName);
                }
            }
        }
    }
    return savedCount;
}
}   // namespace ns_CreateIntervalSaveInformationHelper

// @f4 0x141730b90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BShkbSaveLoadUtils_lambda_3007bda6_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BShkbSaveLoadUtils_lambda_3007bda6_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BShkbSaveLoadUtils_lambda_3007bda6_operator_call

// @f4 0x141730c20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbSaveLoadUtils_lambda_b2285848_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbSaveLoadUtils_lambda_b2285848_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BShkbSaveLoadUtils_lambda_b2285848_operator_call

// @f4 0x141730c70  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbSaveLoadUtils_lambda_b2285848_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x141730cd0  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_SavedLayerGeneratorData {
extern "C" void* BSTObjectArena_Reserve_SavedLayerGeneratorData(void* self);
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_SavedLayerGeneratorData(Cls* self, void* aP0, void** aP1)
{
    void* obj = BSTObjectArena_Reserve_SavedLayerGeneratorData(self);
    if (obj != nullptr) {
        BSFixedString_ctor_2(obj, aP0);
        *reinterpret_cast<void**>(static_cast<uint8_t*>(obj) + 8) = *aP1;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_SavedLayerGeneratorData

// @f4 0x141730d30  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_short {
extern "C" void* BSTObjectArena_Reserve_short(void* self);
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_short(Cls* self, void* aP0, uint16_t aP1)
{
    void* node = BSTObjectArena_Reserve_short(self);
    if (node != nullptr) {
        BSFixedString_ctor_2(node, aP0);
        *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(node) + 8) = aP1;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_short

// @f4 0x141730d90  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_SavedManualSelectorGeneratorData {
extern uint64_t BSTObjectArena_Reserve_SavedManualSelectorGeneratorData(void);
extern void BSFixedString_ctor_2(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);

static inline void CopyWords(uint16_t *dst, const uint16_t *src)
{
  uint16_t *d = dst;
  const uint16_t *s = src;
  *d++ = *s++;
  *d++ = *s++;
  *d = *s;
}

int BSTObjectArena_Add_SavedManualSelectorGeneratorData(int64_t self,uint64_t aP0,int64_t aP1)
{
  int value1;
  uint64_t savedManualSelectorGeneratorData;

  savedManualSelectorGeneratorData = BSTObjectArena_Reserve_SavedManualSelectorGeneratorData();
  if (savedManualSelectorGeneratorData != 0) {
    BSFixedString_ctor_2((uint64_t)(savedManualSelectorGeneratorData), (uint64_t)(aP0));
    BSFixedString_ctor_2((uint64_t)(savedManualSelectorGeneratorData + 8), (uint64_t)(aP1));
    CopyWords((uint16_t *)(savedManualSelectorGeneratorData + 0x10), (const uint16_t *)(aP1 + 8));
  }
  value1 = *(int *)(self + 0x38);
  BSFixedString_dtor((uint64_t)(aP1));
  return value1 + -1;
}
}   // namespace ns_BSTObjectArena_Add_SavedManualSelectorGeneratorData

// @f4 0x141730e10  bscore/BSTObjectArena.h:220
namespace ns_BSTObjectArena_Add_SavedLayerData {
extern "C" void* BSTObjectArena_Reserve_SavedLayerData(void* self, void* a, float b);
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Node {
    uint8_t unk00[8];
    float unk08;
    uint8_t unk0c;
};

extern "C" uint32_t BSTObjectArena_Add_SavedLayerData(Cls* self, void* aP0, float aP1, uint8_t aP2)
{
    void* node = BSTObjectArena_Reserve_SavedLayerData(self, aP0, aP1);
    if (node != nullptr) {
        BSFixedString_ctor_2(node, aP0);
        static_cast<Node*>(node)->unk0c = aP2;
        static_cast<Node*>(node)->unk08 = aP1;
    }
    uint32_t count = self->unk38;
    BSFixedString_dtor(aP0);
    return count - 1;
}
}   // namespace ns_BSTObjectArena_Add_SavedLayerData

// @f4 0x141730e80  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    Entry* entries;
    const Entry* chainEnd;

    Entry* Find(Entry* buckets, uint32_t hash, const void* const& key) const
    {
        Entry* found = 0;
        if (buckets)
        {
            const size_t index = size_t(capacity - 1) & size_t(hash);
            Entry* entry = buckets + index;
            if (entry && entry->next)
            {
                const void* searchKey = key;
                do
                {
                    if (entry->key == searchKey)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils(Entry* buckets, uint32_t hash, const void* const& key, void*& value) const;
};

bool LookupTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils(Entry* apTable, uint32_t auiHashValue, const void* const& aKey, void*& aValue) const
{
    Entry* entry = Find(apTable, auiHashValue, aKey);
    const bool found = entry ? true : false;
    if (found)
    {
        aValue = entry->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils

// @f4 0x141730ef0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SavedManualSelectorGeneratorData {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& o) const { return pData == o.pData; }
    const void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;            // 0x00
    short CurrentGeneratorIndex;                   // 0x08
    unsigned short ActiveTransitionInfoArrayIndex; // 0x0a
    unsigned short NumActiveTransitions;           // 0x0c
};
}

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;                                         // 0x00
    V value;                                       // 0x08
    BSTScatterTableEntry* pNext;                   // 0x18
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    template <class T>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, T& aValue) const;

    unsigned int pad00;
    unsigned int uiSize;                           // 0x04
    unsigned int uiFree;                           // 0x08
    unsigned int uiLastFree;                       // 0x0c
    entry_type* pTerminator;                       // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage> >, 8> SelectorTraits;

// src: PC_PDB_2019 0x141730ef0
template <>
template <>
bool BSTScatterTableKernel<SelectorTraits>::GetAt<BShkbUtils::SavedManualSelectorGeneratorData>(const entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey, BShkbUtils::SavedManualSelectorGeneratorData& aValue) const
{
    const entry_type* found = 0;
    if (apTable)
    {
        const entry_type* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
    {
        aValue.CurrentGeneratorName = found->value.CurrentGeneratorName;
        aValue.CurrentGeneratorIndex = found->value.CurrentGeneratorIndex;
        aValue.ActiveTransitionInfoArrayIndex = found->value.ActiveTransitionInfoArrayIndex;
        aValue.NumActiveTransitions = found->value.NumActiveTransitions;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_SavedManualSelectorGeneratorData

// @f4 0x141730fe0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkbStateMachine_ActiveTransitionInfo {
// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ActiveTransitionInfo {
    public:
        // hkbStateMachine::ActiveTransitionInfo::~ActiveTransitionInfo  // src: modding community (Buffout 4 PDB)
        void hkbStateMachine_ActiveTransitionInfo_dtor();

        uint8_t data[0x28];  // src: reasoned (the loop step)
    };
};

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor);
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkbStateMachine::ActiveTransitionInfo>(hkbStateMachine::ActiveTransitionInfo* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].hkbStateMachine_ActiveTransitionInfo_dtor();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkbStateMachine_ActiveTransitionInfo

// @f4 0x141731020  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_uint {
// BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_uint: initialises an empty scrap-heap array and reserves room for a_count
// 252-byte elements.

void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count,
                   uint32_t a_itemSize);

struct ScrapEntryArray
{
    ScrapEntryArray* BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_uint(uint32_t a_count);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

ScrapEntryArray* ScrapEntryArray::BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_uint(uint32_t auiReserveSize)
{
    allocator.heap = 0;
    allocator.data = 0;
    allocator.capacity = 0;
    BSTArrayBase_ctor(&base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, auiReserveSize, 0xfc);
    return this;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_uint

// @f4 0x141731090  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BShkbUtils_SavedLookAtModifierBoneData_BSScrapArrayAllocator_uint {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>
class BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray* BShkbUtils_SavedLookAtModifierBoneDataScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 252  /* sizeof(BShkbUtils::SavedLookAtModifierBoneData) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_BShkbUtils_SavedLookAtModifierBoneData_BSScrapArrayAllocator_uint

// @f4 0x141731100  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_short_ctor {
void BSFixedString_ctor_2(void* object, void* source);

struct Object {
    void* unk00;          // 00
    unsigned short value; // 08
};

// src: reasoned; copies the base part (BSFixedString_ctor_2), then the 16-bit value; returns the object. Name unknown.
Object* BSTTuple_BSFixedString_short_ctor(Object* object, void* arFirst, const unsigned short* arSecond)
{
    BSFixedString_ctor_2(object, arFirst);
    object->value = *arSecond;
    return object;
}
}   // namespace ns_BSTTuple_BSFixedString_short_ctor

// @f4 0x141731130  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_float_ctor_BShkbSaveLoadUtils {
void BSFixedString_ctor_2(void*, void*);

void* BSTTuple_BSFixedString_float_ctor(void* apArg1, void* arOtherPair)
{
    BSFixedString_ctor_2(apArg1, arOtherPair);
    int32_t value = *(int32_t*)((uint8_t*)arOtherPair + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_float_ctor_BShkbSaveLoadUtils

// @f4 0x141731160  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbSaveLoadUtils {
// The engine's fixed-size string handle; only its copy constructor matters here.
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    unsigned char m_pad_0000[8];            // +0x00
};

namespace BShkbUtils
{
struct ClipGeneratorSaveData
{
    BSFixedString m_name;                   // +0x00
    int m_value;                            // +0x08
};
}

template <class A, class B>
struct BSTTuple
{
    A First;                                // +0x00
    B Second;                               // +0x08

    BSTTuple(const BSTTuple& arOtherPair)
        : First(arOtherPair.First), Second(arOtherPair.Second)
    {
    }
};

template struct BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>;
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbSaveLoadUtils

// @f4 0x1417311a0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbSaveLoadUtils_2 {
// Initializes a name/value entry: copies a_name into +0x00, and a_source's string and 32-bit value into +0x08/+0x10.

struct BSFixedString
{
	void BSFixedString_ctor_2(const BSFixedString& a_source);

	const char* data;  // 00
};

struct ClipGeneratorSaveData
{
	void Copy(const ClipGeneratorSaveData& a_source)
	{
		name.BSFixedString_ctor_2(a_source.name);
		value = a_source.value;
	}

	BSFixedString name;  // 00
	uint32_t value;      // 08
};

struct NamedEntry
{
	NamedEntry* BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor(const BSFixedString& a_name, const ClipGeneratorSaveData& a_source);

	BSFixedString name;  // 00
	ClipGeneratorSaveData value;    // 08
};

NamedEntry* NamedEntry::BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor(const BSFixedString& arFirst, const ClipGeneratorSaveData& arSecond)
{
	name.BSFixedString_ctor_2(arFirst);
	value.Copy(arSecond);
	return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbSaveLoadUtils_2

// @f4 0x1417311e0  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BShkbSaveLoadUtils {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther);

    const char* pData;
};

struct NiPoint4
{
    float x;
    float y;
    float z;
    float w;
};

namespace BShkbUtils
{
// Saved direct-at modifier state, copied as a plain 0x88-byte value.
struct SavedDirectAtModifierData
{
    NiPoint4 kTargetPosition;
    NiPoint4 kSourcePosition;
    NiPoint4 kUpAxis;
    NiPoint4 kForwardAxis;
    NiPoint4 kRightAxis;
    NiPoint4 kCurrentHeadDirection;
    NiPoint4 kCurrentEyeDirection;
    NiPoint4 kSmoothedTarget;
    uint32_t uiTargetHandle;
    float fGain;
};
}

template <class T1, class T2>
struct BSTTuple
{
    T1 First;
    T2 Second;

    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x1417311e0
template <>
BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>::BSTTuple(const BSTTuple& arOtherPair)
    : First(arOtherPair.First), Second(arOtherPair.Second)
{
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BShkbSaveLoadUtils

// @f4 0x141731290  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BShkbSaveLoadUtils_2 {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& arString);
	~BSFixedString();

	void* pData;
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float fData[4];
	};

	struct SavedHavokQsTransformData
	{
		SavedHavokVectorData Translation;
		SavedHavokVectorData Rotation;
		SavedHavokVectorData Scale;
	};

	struct SavedDirectAtModifierData
	{
		bool bFirstModify;
		float fHeadingOffset;
		float fPitchOffset;
		bool bUseSourceBonePoseCapture;
		float fSourceBonePoseGain;
		SavedHavokQsTransformData SourceBonePoseCapture;
		SavedHavokQsTransformData SourceBonePose;
		SavedHavokVectorData SourceBoneDirWS;
		bool SnapToTarget;
	};
}

template <class T1, class T2>
class BSTTuple
{
public:
	BSTTuple(const T1& arFirst, const T2& arSecond);

	T1 First;
	T2 Second;
};

// src: PC_PDB_2019 0x141731290
template <class T1, class T2>
BSTTuple<T1, T2>::BSTTuple(const T1& arFirst, const T2& arSecond) :
	First(arFirst),
	Second(arSecond)
{
}

template class BSTTuple<BSFixedString, BShkbUtils::SavedDirectAtModifierData>;
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor_BShkbSaveLoadUtils_2

// @f4 0x141731350  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTTuple_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor(void* apArg1, void* arFirst, void* arSecond)
{
    BSFixedString_ctor_2(apArg1, arFirst, arSecond);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(arSecond);
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor

// @f4 0x141731380  bscore/bsttuple.h:31
uint64_t BSFixedString_ctor_2();
uint64_t BSTArray_ctor_BShkbAnimationGraph(uint64_t, uint64_t);

uint64_t BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils(uint64_t self, uint64_t arOtherPair)
{
    BSFixedString_ctor_2();
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arOtherPair + 0x8);
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(arOtherPair + 0x9);
    *reinterpret_cast<uint8_t*>(self + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arOtherPair + 0xa);
    *reinterpret_cast<uint8_t*>(self + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arOtherPair + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(arOtherPair + 0x10);
    *reinterpret_cast<uint8_t*>(self + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    BSTArray_ctor_BShkbAnimationGraph(self + 0x18, arOtherPair + 0x18);
    BSTArray_ctor_BShkbAnimationGraph(self + 0x38, arOtherPair + 0x38);
    return self;
}

// @f4 0x1417313e0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils_2 {
extern "C" void BSFixedString_ctor_2(void* self);
extern "C" void BSTArray_ctor_BShkbAnimationGraph(void* dst, void* src);

struct Cls {
    uint8_t unk00[8];
    uint8_t b08;
    uint8_t b09;
    uint8_t b0a;
    uint8_t pad0b;
    uint32_t d0c;
    uint8_t b10;
    uint8_t unk_field_1[7];
    uint8_t unk18[0x20];
    uint8_t unk38[0x20];
};

struct SavedLookAtModifierData {
    uint8_t bPrevLookAtTarget;
    uint8_t bTargetOutsideLimitsPrev;
    uint8_t bUseCustomRefPose;
    uint8_t pad03;
    uint32_t fRefPoseGain;
    uint8_t bSnapToTarget;
    uint8_t unk_field_2[7];
    uint8_t unk10[0x20];
    uint8_t unk30[0x20];
};

extern "C" Cls* BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils_2(Cls* self, void* arFirst, SavedLookAtModifierData* arSecond)
{
    BSFixedString_ctor_2(self);
    self->b08 = arSecond->bPrevLookAtTarget;
    self->b09 = arSecond->bTargetOutsideLimitsPrev;
    self->b0a = arSecond->bUseCustomRefPose;
    self->d0c = arSecond->fRefPoseGain;
    self->b10 = arSecond->bSnapToTarget;
    BSTArray_ctor_BShkbAnimationGraph(self->unk18, arSecond->unk10);
    BSTArray_ctor_BShkbAnimationGraph(self->unk38, arSecond->unk30);
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor_BShkbSaveLoadUtils_2

// @f4 0x141731440  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_ctor {
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    uint16_t ActiveTransitionInfoArrayIndex;
    uint16_t NumActiveTransitions;
};
}

template <class T, class U>
struct BSTTuple
{
    BSTTuple(const T& arFirst, const U& arSecond);
    T First;
    U Second;
};

// src: PC_PDB_2019 0x141731440
BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::BSTTuple(
    const BSFixedString& arFirst,
    const BShkbUtils::SavedManualSelectorGeneratorData& arSecond)
    : First(arFirst), Second(arSecond)
{
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedManualSelectorGeneratorData_ctor

// @f4 0x1417314a0  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BShkbSaveLoadUtils {
// src: PDB 1.10.155
struct SavedPoseMatchingGenData
{
    int iCurrentMatch;
    int iBestMatch;
    float fTimeSinceBetterMatch;
    float fError;
    __int16 sMode;
    bool bResetCurrentMatchLocalTime;
};

// src: PDB 1.10.155
struct BSTTuple_BSFixedString_SavedPoseMatchingGenData
{
    BSFixedString First;
    SavedPoseMatchingGenData Second;
};

// src: PDB 1.10.155 (BSFixedString::BSFixedString(const BSFixedString&))
void BSFixedString_ctor_2(BSFixedString* apThis, const BSFixedString* apOther);

typedef BSTTuple_BSFixedString_SavedPoseMatchingGenData Tuple;

Tuple* BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BShkbSaveLoadUtils(Tuple* apThis, const Tuple* arOtherPair)
{
    BSFixedString_ctor_2(&apThis->First, &arOtherPair->First);
    apThis->Second = arOtherPair->Second;
    return apThis;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BShkbSaveLoadUtils

// @f4 0x1417314f0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BShkbSaveLoadUtils_2 {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Struct {
    BSFixedString name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct* BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BShkbSaveLoadUtils_2(Struct* self, const BSFixedString* arFirst, const uint32_t* arSecond)
{
    BSFixedString_ctor_2(&self->name, arFirst);
    self->unk08 = arSecond[0];
    self->unk0c = arSecond[1];
    self->unk10 = arSecond[2];
    self->unk14 = arSecond[3];
    self->unk18 = arSecond[4];
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor_BShkbSaveLoadUtils_2

// @f4 0x141731530  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BShkbSaveLoadUtils {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const BSTTuple& arOtherPair);
};

// src: PC_PDB_2019 0x141731530
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSTTuple&);
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BShkbSaveLoadUtils

// @f4 0x1417315a0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BShkbSaveLoadUtils_2 {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTTuple {
    A First;
    B Second;
    BSTTuple(const A& arFirst, const B& arSecond);
};

// src: PC_PDB_2019 0x1417315a0
template <class A, class B>
BSTTuple<A, B>::BSTTuple(const A& arFirst, const B& arSecond) : First(arFirst), Second(arSecond) {}

template BSTTuple<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTTuple(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor_BShkbSaveLoadUtils_2

// @f4 0x141731610  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils {
struct Object {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_2(Object*);
    Object* BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils(Object*);
};
Object* Object::BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils(Object* arOtherPair) {
    BSFixedString_ctor_2(arOtherPair);
    unk08 = arOtherPair->unk08;
    unk0c = arOtherPair->unk0c;
    unk10 = arOtherPair->unk10;
    unk14 = arOtherPair->unk14;
    unk18 = arOtherPair->unk18;
    unk1c = arOtherPair->unk1c;
    unk20 = arOtherPair->unk20;
    unk24 = arOtherPair->unk24;
    unk28 = arOtherPair->unk28;
    unk2c = arOtherPair->unk2c;
    unk30 = arOtherPair->unk30;
    unk34 = arOtherPair->unk34;
    unk38 = arOtherPair->unk38;
    unk3c = arOtherPair->unk3c;
    unk40 = arOtherPair->unk40;
    unk44 = arOtherPair->unk44;
    unk48 = arOtherPair->unk48;
    unk4c = arOtherPair->unk4c;
    unk50 = arOtherPair->unk50;
    unk54 = arOtherPair->unk54;
    unk58 = arOtherPair->unk58;
    unk5c = arOtherPair->unk5c;
    unk60 = arOtherPair->unk60;
    unk64 = arOtherPair->unk64;
    unk68 = arOtherPair->unk68;
    unk6c = arOtherPair->unk6c;
    return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils

// @f4 0x1417316d0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils_2 {
struct SavedTweenerModifierData {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int fDuration;
    unsigned int fTime;
};
struct Object {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_2(void*);
    Object* BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils_2(void*, SavedTweenerModifierData*);
};
Object* Object::BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils_2(void* arFirst, SavedTweenerModifierData* arSecond) {
    BSFixedString_ctor_2(arFirst);
    unk08 = arSecond->unk00;
    unk0c = arSecond->unk04;
    unk10 = arSecond->unk08;
    unk14 = arSecond->unk0c;
    unk18 = arSecond->unk10;
    unk1c = arSecond->unk14;
    unk20 = arSecond->unk18;
    unk24 = arSecond->unk1c;
    unk28 = arSecond->unk20;
    unk2c = arSecond->unk24;
    unk30 = arSecond->unk28;
    unk34 = arSecond->unk2c;
    unk38 = arSecond->unk30;
    unk3c = arSecond->unk34;
    unk40 = arSecond->unk38;
    unk44 = arSecond->unk3c;
    unk48 = arSecond->unk40;
    unk4c = arSecond->unk44;
    unk50 = arSecond->unk48;
    unk54 = arSecond->unk4c;
    unk58 = arSecond->unk50;
    unk5c = arSecond->unk54;
    unk60 = arSecond->unk58;
    unk64 = arSecond->unk5c;
    unk68 = arSecond->fDuration;
    unk6c = arSecond->fTime;
    return this;
}
}   // namespace ns_BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils_2

// @f4 0x141731810  bsanimation/BShkbSaveLoadUtils.h:81
namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString {
uint64_t BSFixedString_ctor_2();

uint64_t BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString(uint64_t self, uint64_t arAnimationFilename, float afClipLocalTime)
{
    BSFixedString_ctor_2();
    *reinterpret_cast<float*>(self + 0x8) = afClipLocalTime;
    return self;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BSFixedString

// @f4 0x141731a30
namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_BShkbSaveLoadUtils {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BShkbUtils_SavedActiveTransitionInfo_ctor(uint64_t self, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(self) = value1;
    BSFixedString_ctor_2((self + 8), (arg2 + 8));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value4;
    BSFixedString_ctor_2(self + 0x18, arg2 + 0x18);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value7;
    BSFixedString_ctor_2(self + 0x28, arg2 + 0x28);
    BSFixedString_ctor_2(self + 0x30, arg2 + 0x30);
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(self + 0x38) = value11;
    const uint32_t value13 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(self + 0x3c) = value13;
    const uint16_t value15 = *reinterpret_cast<const uint16_t*>(arg2 + 0x40);
    *reinterpret_cast<uint16_t*>(self + 0x40) = static_cast<uint16_t>(static_cast<uint32_t>(value15));
    const uint16_t value17 = *reinterpret_cast<const uint16_t*>(arg2 + 0x42);
    *reinterpret_cast<uint16_t*>(self + 0x42) = static_cast<uint16_t>(static_cast<uint32_t>(value17));
    const uint16_t value19 = *reinterpret_cast<const uint16_t*>(arg2 + 0x44);
    *reinterpret_cast<uint16_t*>(self + 0x44) = static_cast<uint16_t>(static_cast<uint32_t>(value19));
    const uint8_t value21 = *reinterpret_cast<const uint8_t*>(arg2 + 0x46);
    *reinterpret_cast<uint8_t*>(self + 0x46) = static_cast<uint8_t>(static_cast<uint32_t>(value21));
    const uint8_t value23 = *reinterpret_cast<const uint8_t*>(arg2 + 0x47);
    *reinterpret_cast<uint8_t*>(self + 0x47) = static_cast<uint8_t>(static_cast<uint32_t>(value23));
    return self;
}
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_BShkbSaveLoadUtils

// @f4 0x141731ad0  bsanimation/BShkbSaveLoadUtils.h:258
// BShkbUtils_SavedDirectAtModifierData_ctor: constructor-style initializer that copies nine arguments into
// a fixed object layout. The three array blocks are copied with memcpy_s.
struct BShkbUtils_SavedDirectAtModifierData_ctor {
    char flag;
    float first;
    float second;
    char mode;
    float third;
    char blockA[0x30];
    char blockB[0x30];
    char blockC[0x10];
    char tail;

    BShkbUtils_SavedDirectAtModifierData_ctor(char aFlag, float aFirst, float aSecond,
                  char aMode, float aThird,
                  const void* aBlockA, const void* aBlockB,
                  const void* aBlockC, char aTail);
};

BShkbUtils_SavedDirectAtModifierData_ctor::BShkbUtils_SavedDirectAtModifierData_ctor(char aFlag, float aFirst, float aSecond,
                             char aMode, float aThird,
                             const void* aBlockA, const void* aBlockB,
                             const void* aBlockC, char aTail)
{
    flag = aFlag;
    first = aFirst;
    second = aSecond;
    mode = aMode;
    third = aThird;
    memcpy_s(blockA, 0x30, aBlockA, 0x30);
    memcpy_s(blockB, 0x30, aBlockB, 0x30);
    memcpy_s(blockC, 0x10, aBlockC, 0x10);
    tail = aTail;
}

// @f4 0x141731b60  bsanimation/BShkbSaveLoadUtils.h:124
namespace ns_BShkbUtils_SavedHavokQsTransformData_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block {
    char data[48];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block* BShkbUtils_SavedHavokQsTransformData_ctor(Block* destination, const Block* arTransform)
{
    memcpy_s(destination, 48, arTransform, 48);
    return destination;
}
}   // namespace ns_BShkbUtils_SavedHavokQsTransformData_ctor

// @f4 0x141731b90  bsanimation/BShkbSaveLoadUtils.h:106
namespace ns_BShkbUtils_SavedHavokQuaternionData_ctor {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

// src: CRT import (memcpy_s); copies the block (a copy constructor) and returns the destination. Name unknown.
Block* BShkbUtils_SavedHavokQuaternionData_ctor(Block* destination, const Block* arQuaternion)
{
    memcpy_s(destination, 16, arQuaternion, 16);
    return destination;
}
}   // namespace ns_BShkbUtils_SavedHavokQuaternionData_ctor

// @f4 0x141731bc0  bsanimation/BShkbSaveLoadUtils.h:88
// A 16-byte value copied byte for byte (a copy assignment written through memcpy_s).
struct Block16
{
	unsigned int m_word00;
	unsigned int m_word04;
	unsigned int m_word08;
	unsigned int m_word0C;

	Block16* BShkbUtils_SavedHavokVectorData_ctor(const Block16* a_source);
};

Block16* Block16::BShkbUtils_SavedHavokVectorData_ctor(const Block16* a_source)
{
	memcpy_s(this, sizeof(Block16), a_source, sizeof(Block16));
	return this;
}

// @f4 0x141731bf0
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbSaveLoadUtils {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbSaveLoadUtils(uint64_t self, uint64_t arg2)
{
    BSFixedString_ctor_2(self, arg2);
    BSFixedString_ctor_2(self + 0x8, arg2 + 0x8);
    const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(self + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value341));
    const uint8_t value411 = *reinterpret_cast<const uint8_t*>(arg2 + 0x11);
    *reinterpret_cast<uint8_t*>(self + 0x11) = static_cast<uint8_t>(static_cast<uint32_t>(value411));
    const uint8_t value481 = *reinterpret_cast<const uint8_t*>(arg2 + 0x12);
    *reinterpret_cast<uint8_t*>(self + 0x12) = static_cast<uint8_t>(static_cast<uint32_t>(value481));
    return self;
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbSaveLoadUtils

// @f4 0x141731c40  bsanimation/BShkbSaveLoadUtils.h:279
namespace ns_BShkbUtils_SavedLayerData_ctor_BSFixedString {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct SavedLayerData {
    void* unk00;
    float unk08;
    uint8_t unk0c;
};

extern "C" SavedLayerData* BShkbUtils_SavedLayerData_ctor_BSFixedString(SavedLayerData* self, const void* arLayersGeneratorName, float aOnFraction, uint8_t aFadingState)
{
    BSFixedString_ctor_2(self, arLayersGeneratorName);
    self->unk0c = aFadingState;
    self->unk08 = aOnFraction;
    return self;
}
}   // namespace ns_BShkbUtils_SavedLayerData_ctor_BSFixedString

// @f4 0x141731c90  bsanimation/BShkbSaveLoadUtils.h:152
namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_hkVector4f {
struct SavedLookAtModifierBoneData;

struct SavedHavokQuaternionData
{
	char data[0x10];
};

struct SavedHavokQsTransformData
{
	char data[0x30];
};

struct Member5c_Object
{
	char data[0x30];
};

struct Member94_Object
{
	char data[0x30];
};

struct Memberc4_Object
{
	char data[0x30];
};

struct SavedLookAtModifierBoneData
{
	char pad00[0x10];
	SavedHavokQuaternionData CurrentRotMS;
	float fCurrentGain;
	float fDefaultOffsetFwd;
	float fDefaultOffsetVert;
	SavedHavokQsTransformData CustomRefTransformMS;
	Member5c_Object CustomRefTransformLS;
	float fCustomOffsetFwd;
	float fCustomOffsetVert;
	Member94_Object CurrentRefTransformMS;
	Memberc4_Object CurrentRefTransformLS;
	float fCurrentOffsetFwd;
	float fCurrentOffsetVert;
};

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void*, size_t, const void*, size_t);

SavedLookAtModifierBoneData* BShkbUtils_SavedLookAtModifierBoneData_ctor(SavedLookAtModifierBoneData* apThis, unsigned __int64 arCurrentFwdAxisLSC, unsigned __int64 arCurrentRotMSC, float afCurrentGainC, float afDefaultOffsetFwdC, float afDefaultOffsetVertC, unsigned __int64 arCustomRefTransformMSC, unsigned __int64 arCustomRefTransformLSC, float afCustomOffsetFwdC, float afCustomOffsetVertC, unsigned __int64 arCurrentRefTransformMSC, unsigned __int64 arCurrentRefTransformLSC, float afCurrentOffsetFwdC, float afCurrentOffsetVertC)
{
	memcpy_s(apThis, 0x10, (const void*)arCurrentFwdAxisLSC, 0x10);
	memcpy_s(&apThis->CurrentRotMS, 0x10, (const void*)arCurrentRotMSC, 0x10);
	apThis->fCurrentGain = afCurrentGainC;
	apThis->fDefaultOffsetFwd = afDefaultOffsetFwdC;
	apThis->fDefaultOffsetVert = afDefaultOffsetVertC;
	memcpy_s(&apThis->CustomRefTransformMS, 0x30, (const void*)arCustomRefTransformMSC, 0x30);
	memcpy_s(&apThis->CustomRefTransformLS, 0x30, (const void*)arCustomRefTransformLSC, 0x30);
	apThis->fCustomOffsetFwd = afCustomOffsetFwdC;
	apThis->fCustomOffsetVert = afCustomOffsetVertC;
	memcpy_s(&apThis->CurrentRefTransformMS, 0x30, (const void*)arCurrentRefTransformMSC, 0x30);
	memcpy_s(&apThis->CurrentRefTransformLS, 0x30, (const void*)arCurrentRefTransformLSC, 0x30);
	apThis->fCurrentOffsetFwd = afCurrentOffsetFwdC;
	apThis->fCurrentOffsetVert = afCurrentOffsetVertC;
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_hkVector4f

// @f4 0x141731db0  bsanimation/BShkbSaveLoadUtils.h:172
namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_bool {
struct Sub { char data[0x20]; };

struct SavedLookAtModifierData
{
    uint8_t bPrevLookAtTarget;          // 0x00
    uint8_t bTargetOutsideLimitsPrev;          // 0x01
    uint8_t bUseCustomRefPose;          // 0x02
    char pad03;
    float fRefPoseGain;            // 0x04
    uint8_t bSnapToTarget;          // 0x08
    char pad09[7];
    Sub bonesA;   // 0x10
    Sub eyeBonesA;   // 0x30
};

void BSTArray_ctor_BShkbAnimationGraph(Sub* self, void* arg) throw();

SavedLookAtModifierData* BShkbUtils_SavedLookAtModifierData_ctor_bool(SavedLookAtModifierData* self, bool abPrevLookAtTargetC, bool abTargetOutsideLimitsPrevC, bool abUseCustomRefPoseC, float afRefPoseGainC, bool abSnapToTargetC, void* arBonesArray, void* arEyeBonesArray)
{
    self->bPrevLookAtTarget = abPrevLookAtTargetC;
    self->bTargetOutsideLimitsPrev = abTargetOutsideLimitsPrevC;
    self->fRefPoseGain = afRefPoseGainC;
    self->bSnapToTarget = abSnapToTargetC;
    self->bUseCustomRefPose = abUseCustomRefPoseC;
    BSTArray_ctor_BShkbAnimationGraph(&self->bonesA, arBonesArray);
    BSTArray_ctor_BShkbAnimationGraph(&self->eyeBonesA, arEyeBonesArray);
    return self;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_bool

// @f4 0x141731e00  bsanimation/BShkbSaveLoadUtils.h:309
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BSFixedString {
// src: PC_PDB_2019 0x141731e00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSFixedString
{
public:
    BSFixedString(BSFixedString const&);
    ~BSFixedString();

    uint8_t data[0x8];
};

namespace BShkbUtils {
class SavedManualSelectorGeneratorData
{
public:
    SavedManualSelectorGeneratorData(BSFixedString const&, short, unsigned int, unsigned int);

    BSFixedString CurrentGeneratorName;   // 00
    short CurrentGeneratorIndex;   // 08
    unsigned short ActiveTransitionInfoArrayIndex;   // 0A
    unsigned short NumActiveTransitions;   // 0C
};
}


BShkbUtils::SavedManualSelectorGeneratorData::SavedManualSelectorGeneratorData(BSFixedString const& arCurrentGeneratorName, short aCurrentGeneratorIndex, unsigned int aActiveTransitionInfoArrayIndex, unsigned int aNumActiveTransitions)
    : CurrentGeneratorName(arCurrentGeneratorName), CurrentGeneratorIndex((short)aCurrentGeneratorIndex), ActiveTransitionInfoArrayIndex((unsigned short)aActiveTransitionInfoArrayIndex), NumActiveTransitions((unsigned short)aNumActiveTransitions)
{
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BSFixedString

// @f4 0x141731ec0  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbBehaviorGraph_GlobalTransitionData_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141731f40  Havok/behavior/behavior/statemachine/hkbStateMachine.h:370
namespace ns_hkbStateMachine_ActiveTransitionInfo_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkbStateMachine_ActiveTransitionInfo_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x28);
    }
}
}   // namespace ns_hkbStateMachine_ActiveTransitionInfo_operator_delete

// @f4 0x141731f80  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGeneratorInternalState.h:24
namespace ns_hkbPoseMatchingGeneratorInternalState_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbPoseMatchingGeneratorInternalState_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_operator_delete

// @f4 0x141733750
namespace ns_hkbStateMachine_ActiveTransitionInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbStateMachine_ActiveTransitionInfo_dtor(void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hkbStateMachine_ActiveTransitionInfo_scalar_deleting_dtor(void* p, uint32_t flags) {
    hkbStateMachine_ActiveTransitionInfo_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace ns_hkbStateMachine_ActiveTransitionInfo_scalar_deleting_dtor

// @f4 0x1417337a0
namespace ns_SaveDataRestoreFunctor_scalar_deleting_dtor {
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

// src: RTTI (.?AVSaveDataRestoreFunctor@?A0x0be10260@@; in an anonymous namespace in the original)
class SaveDataRestoreFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~SaveDataRestoreFunctor() {}
};

// src: RTTI (slot 0 of SaveDataRestoreFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(SaveDataRestoreFunctor* object, unsigned int flags)
{
    object->SaveDataRestoreFunctor::~SaveDataRestoreFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_SaveDataRestoreFunctor_scalar_deleting_dtor

// @f4 0x1417337f0
namespace ns_hkbPoseMatchingGeneratorInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_scalar_deleting_dtor

// @f4 0x141733900  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_SavedDirectAtModifierData {
extern void BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_SavedDirectAtModifierData(void);

int BSTObjectArena_Add_SavedDirectAtModifierData(int64_t self,uint64_t arElem)
{
  int64_t savedDirectAtModifierData;

  savedDirectAtModifierData = BSTObjectArena_Reserve_SavedDirectAtModifierData();
  if (savedDirectAtModifierData != 0) {
    BSTTuple_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor((uint64_t)(savedDirectAtModifierData), (uint64_t)(arElem));
  }
  return *(int *)(self + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_SavedDirectAtModifierData

// @f4 0x141733a30  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_SavedStateMachineData {
extern void BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_SavedStateMachineData(void);

int BSTObjectArena_Add_SavedStateMachineData(int64_t self,uint64_t arElem)
{
  int64_t savedStateMachineData;

  savedStateMachineData = BSTObjectArena_Reserve_SavedStateMachineData();
  if (savedStateMachineData != 0) {
    BSTTuple_BSFixedString_BShkbUtils_SavedStateMachineData_ctor((uint64_t)(savedStateMachineData), (uint64_t)(arElem));
  }
  return *(int *)(self + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_SavedStateMachineData

// @f4 0x141733a70  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_SavedTweenerModifierData {
extern void BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_SavedTweenerModifierData(void);

int BSTObjectArena_Add_SavedTweenerModifierData(int64_t self,uint64_t arElem)
{
  int64_t savedTweenerModifierData;

  savedTweenerModifierData = BSTObjectArena_Reserve_SavedTweenerModifierData();
  if (savedTweenerModifierData != 0) {
    BSTTuple_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor_BShkbSaveLoadUtils((uint64_t)(savedTweenerModifierData), (uint64_t)(arElem));
  }
  return *(int *)(self + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_SavedTweenerModifierData

// @f4 0x141733b00  bscore/BSTObjectArena.h:176
extern void BShkbUtils_SavedActiveTransitionInfo_ctor(uint64_t, uint64_t);
extern uint64_t BSTObjectArena_Reserve_SavedActiveTransitionInfo(void);

int BSTObjectArena_Add_SavedActiveTransitionInfo(int64_t self,uint64_t arElem)
{
  int64_t savedActiveTransitionInfo;

  savedActiveTransitionInfo = BSTObjectArena_Reserve_SavedActiveTransitionInfo();
  if (savedActiveTransitionInfo != 0) {
    BShkbUtils_SavedActiveTransitionInfo_ctor((uint64_t)(savedActiveTransitionInfo), (uint64_t)(arElem));
  }
  return *(int *)(self + 0x38) + -1;
}

// @f4 0x141733b40  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_SavedIntervalTransitionInfo {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const BSFixedString& other);
};

namespace BShkbUtils {
struct SavedIntervalTransitionInfo {
    BSFixedString ToStateName;
    BSFixedString EventName;
    bool bWildcardTransition;
    bool bInsideInitiateInterval;
    bool bInsideTriggerInterval;
};
}  // namespace BShkbUtils

struct BSTObjectArena {
    char pad0[0x38];
    unsigned int Size;
};

extern "C" void* BSTObjectArena_Reserve_SavedIntervalTransitionInfo(BSTObjectArena* arena);

extern "C" unsigned int BSTObjectArena_Add_SavedIntervalTransitionInfo(BSTObjectArena* arena,
                                      const BShkbUtils::SavedIntervalTransitionInfo& arElem) {
    BShkbUtils::SavedIntervalTransitionInfo* slot =
        (BShkbUtils::SavedIntervalTransitionInfo*)BSTObjectArena_Reserve_SavedIntervalTransitionInfo(arena);
    if (slot) {
        slot->ToStateName.BSFixedString::BSFixedString(arElem.ToStateName);
        slot->EventName.BSFixedString::BSFixedString(arElem.EventName);
        slot->bWildcardTransition = arElem.bWildcardTransition;
        slot->bInsideInitiateInterval = arElem.bInsideInitiateInterval;
        slot->bInsideTriggerInterval = arElem.bInsideTriggerInterval;
    }
    return arena->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_SavedIntervalTransitionInfo

// @f4 0x141733bb0  Havok/behavior/behavior/generator/clip/IAnimationClipLoaderSingleton.h:59
struct QueryResult
{
    QueryResult() {}
    uint8_t flag;
};

struct Manager
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual QueryResult unk20(void* arg2, void* arg3);
};

extern Manager* IAnimationClipLoaderSingleton_pInstance;

QueryResult IAnimationClipLoaderSingleton_CheckLoadingClip(void* arContext, void* arClipGen)
{
    QueryResult result;
    Manager* manager = IAnimationClipLoaderSingleton_pInstance;
    if (manager != 0 && manager->unk20(arContext, arClipGen).flag == 0)
        result.flag = 0;
    else
        result.flag = 1;
    return result;
}

// @f4 0x141733c10  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_SavedManualSelectorGeneratorData {
struct Object2;
struct Object3;


struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSTScatterTableKernel_GetAt_SavedManualSelectorGeneratorData(Object3*, void*, int, void*, void*);
void BSCRC32_GenerateCRC_uint64(void*, void*, int);

void BSTHashMapBase_GetAt_SavedManualSelectorGeneratorData(Object2* apArg1, BSFixedString* aKey, void* aValue)
{
    int tmp;
    Object3* sub = (Object3*)&apArg1->m8;
    BSCRC32_GenerateCRC_uint64(&tmp, aKey->pData, 0);
    BSTScatterTableKernel_GetAt_SavedManualSelectorGeneratorData(sub, sub->m20, tmp, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_SavedManualSelectorGeneratorData

// @f4 0x141733c70  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbSaveLoadUtils_2

// @f4 0x141733d20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedLayerGeneratorData {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_SavedLayerGeneratorData(HashTable *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedLayerGeneratorData

// @f4 0x141733dc0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_SavedManualSelectorGeneratorData {
extern void BSTScatterTableKernel_GetAt_SavedManualSelectorGeneratorData(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC_uint64(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_SavedManualSelectorGeneratorData(int64_t self,uint64_t *aKey,uint64_t aValue)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC_uint64((uint64_t)(buffer8), (uint64_t)(*aKey), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_SavedManualSelectorGeneratorData((uint64_t)(self), (uint64_t)(*(uint64_t *)(self + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(aKey), (uint64_t)(aValue));
  return;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SavedManualSelectorGeneratorData

// @f4 0x141733f00  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_short {
// src: PC_PDB_2019 0x141733f00

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_short(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_short

// @f4 0x141733f90  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_ClipGeneratorSaveData {
namespace BShkbUtils {
struct ClipGeneratorSaveData
{
    char data[0x10];
};
}

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

class BSTObjectArenaScrapAlloc
{
public:
    ScrapHeap* pHeap;
    void* Allocate(unsigned int aSize) const;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141733f90
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::ClipGeneratorSaveData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_ClipGeneratorSaveData

// @f4 0x141734020  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedDirectAtModifierData {

struct PoolChunk {
    uint8_t unk0000[0x1200];
    PoolChunk* next;
};

struct Pool {
    uint8_t unk00[0x10];
    PoolChunk** tailSlot;
    PoolChunk* currentChunk;
    PoolChunk* freeChunk;
    PoolChunk* nextBlock;
    PoolChunk* lastChunk;
    uint32_t unk38;
};

void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);

PoolBlock* BSTObjectArena_Reserve_SavedDirectAtModifierData(Pool* pool)
{
    PoolChunk* chunk = pool->currentChunk;
    if (chunk != 0 && pool->nextBlock != (PoolChunk*)((uint8_t*)chunk + 0x1200))
    {
    }
    else
    {
        PoolChunk* freeChunk = pool->freeChunk;
        if (freeChunk != 0)
        {
            pool->freeChunk = freeChunk->next;
            chunk = freeChunk;
        }
        else
        {
            chunk = (PoolChunk*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x1208);
        }

        if (chunk != 0)
        {
            PoolChunk** link = &chunk->next;
            *link = 0;
            *pool->tailSlot = chunk;
            pool->tailSlot = link;
        }

        pool->currentChunk = chunk;
        pool->nextBlock = chunk;
        if (pool->lastChunk == 0)
            pool->lastChunk = chunk;
    }

    PoolBlock* block = (PoolBlock*)pool->nextBlock;
    ++pool->unk38;
    pool->nextBlock = (PoolChunk*)((uint8_t*)block + 0x90);
    return block;
}
}   // namespace ns_BSTObjectArena_Reserve_SavedDirectAtModifierData

// @f4 0x1417340b0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedLayerGeneratorData {
// src: PC_PDB_2019 0x1417340b0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_SavedLayerGeneratorData(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x200;
    const uint32_t elem = 0x10;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_SavedLayerGeneratorData

// @f4 0x141734140  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedLookAtModifierData {
// src: PC_PDB_2019 0x141734140

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_SavedLookAtModifierData(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xb00;
    const uint32_t elem = 0x58;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_SavedLookAtModifierData

// @f4 0x1417341d0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedManualSelectorGeneratorData {
namespace BShkbUtils
{
    struct SavedManualSelectorGeneratorData
    {
        char data[0x10];
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int aSize) const throw();

    ScrapHeap* pHeap;
};

template <class T, class Allocator, int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417341d0
template <class T, class Allocator, int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BSTTuple<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_SavedManualSelectorGeneratorData

// @f4 0x141734260  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedPoseMatchingGenData {
// src: PC_PDB_2019 0x141734260

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_SavedPoseMatchingGenData(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x400;
    const uint32_t elem = 0x20;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_SavedPoseMatchingGenData

// @f4 0x1417342f0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedStateMachineData {
// src: PC_PDB_2019 0x1417342f0

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_SavedStateMachineData(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0x500;
    const uint32_t elem = 0x28;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_SavedStateMachineData

// @f4 0x141734380  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedTweenerModifierData {
// src: PC_PDB_2019 0x141734380

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(uint32_t bytes) const;
    uint8_t pad0[0x10];
    void* chain;        // +0x10
    void* cur;          // +0x18
    void* scrap;        // +0x20
    void* pos;          // +0x28
    void* first;        // +0x30
    uint32_t count;     // +0x38
};

void* BSTObjectArena_Reserve_SavedTweenerModifierData(BSTObjectArenaScrapAlloc* self)
{{
    const uint32_t stride = 0xe00;
    const uint32_t elem = 0x70;
    bool needBlock = true;
    void* cur = self->cur;
    if (cur)
    {{
        char* expected = (char*)cur + stride;
        if (self->pos == expected)
            needBlock = true;
        else
            needBlock = false;
    }}
    void* block = nullptr;
    if (needBlock)
    {{
        block = self->scrap;
        if (block)
        {{
            self->scrap = *(void**)((char*)block + stride);
        }}
        else
        {{
            block = self->Allocate(stride + 8);
        }}
        if (block)
        {{
            char* end = (char*)block + stride;
            *(void**)end = nullptr;
            *(void**)self->chain = block;
            self->chain = end;
        }}
        self->cur = block;
        self->pos = block;
        if (!self->first)
            self->first = block;
    }}
    void* result = self->pos;
    ++self->count;
    self->pos = (char*)result + elem;
    return result;
}}
}   // namespace ns_BSTObjectArena_Reserve_SavedTweenerModifierData

// @f4 0x141734410  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSFixedString_bool {
struct ArenaItem {
    BSFixedString first;
    bool second;
};

struct ArenaPage {
    ArenaItem items[32];
    ArenaPage* next;
};

struct BSTObjectArenaScrapAlloc {
    uint8_t allocData[0x10];
};

extern void* BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc* alloc, uint32_t size);

struct ObjectArena : BSTObjectArenaScrapAlloc {
    ArenaPage** tailNext;
    ArenaPage* currentPage;
    ArenaPage* freePages;
    ArenaItem* nextItem;
    ArenaPage* headPage;
    uint32_t count;

    void* BSTObjectArena_Reserve_BSFixedString_bool();
};

void* ObjectArena::BSTObjectArena_Reserve_BSFixedString_bool()
{
    if (!currentPage || nextItem == currentPage->items + 32) {
        ArenaPage* page = freePages;
        if (page) {
            freePages = page->next;
        } else {
            page = static_cast<ArenaPage*>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(ArenaPage)));
        }
        if (page) {
            page->next = 0;
            *tailNext = page;
            tailNext = &page->next;
        }
        currentPage = page;
        nextItem = page->items;
        if (!headPage) {
            headPage = page;
        }
    }
    ArenaItem* result = nextItem;
    ++count;
    nextItem = result + 1;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_BSFixedString_bool

// @f4 0x1417344a0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedActiveTransitionInfo {
namespace BShkbUtils
{
    struct SavedActiveTransitionInfo
    {
        char data[0x48];
    };
}


template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417344a0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedActiveTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_SavedActiveTransitionInfo

// @f4 0x141734530  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedIntervalTransitionInfo {
namespace BShkbUtils
{
    struct SavedIntervalTransitionInfo
    {
        char data[0x18];
    };
}

class BSTObjectArenaScrapAlloc
{
public:
    void* Allocate(unsigned int auiSize) const;
    ScrapHeap* pHeap;
};

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x141734530
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedIntervalTransitionInfo, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_SavedIntervalTransitionInfo

// @f4 0x1417345c0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_SavedLayerData {

namespace BShkbUtils
{
struct SavedLayerData
{
    char data[16];
};
}

template <class T, class Allocator, unsigned int N>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    void* Reserve();

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PC_PDB_2019 0x1417345c0
template <class T, class Allocator, unsigned int N>
void* BSTObjectArena<T, Allocator, N>::Reserve()
{
    if (!pCurr || pCurrAddPos == (char*)pCurr + N * sizeof(T))
    {
        Page* page = pAvail;
        if (page)
            pAvail = page->pNext;
        else
            page = (Page*)this->Allocate(sizeof(Page));
        if (page)
        {
            page->pNext = 0;
            *ppTail = page;
            ppTail = &page->pNext;
        }
        pCurr = page;
        pCurrAddPos = (char*)page;
        if (!pCurrHeadPos)
            pCurrHeadPos = (char*)page;
    }
    void* result = pCurrAddPos;
    ++Size;
    pCurrAddPos += sizeof(T);
    return result;
}

template class BSTObjectArena<BShkbUtils::SavedLayerData, BSTObjectArenaScrapAlloc, 32>;
}   // namespace ns_BSTObjectArena_Reserve_SavedLayerData

// @f4 0x1417346a0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_expandOne {
class hkbTransitionEffect;
class hkbNodeInternalStateInfo;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkbStateMachine {
public:
    struct TransitionInfoReference {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        int16_t m_fromStateIndex;   // 0
        int16_t m_transitionIndex;  // 2
        int16_t m_stateMachineId;   // 4
    };

    struct ActiveTransitionInfo {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect* m_transitionEffect;                            // 00
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;      // 08
        TransitionInfoReference m_transitionInfoReference;                  // 10
        TransitionInfoReference m_transitionInfoReferenceForTE;             // 16
        int m_fromStateId;                                                  // 1C
        int m_toStateId;                                                    // 20
        bool m_isReturnToPreviousState;                                     // 24
    };
};

template <class T>
class hkArrayBase {
public:
    T& _expandOne(hkMemoryAllocator& alloc);

    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: PC_PDB_2019 0x1417346a0
template <>
hkbStateMachine::ActiveTransitionInfo& hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hkbStateMachine::ActiveTransitionInfo));
    }
    new (m_data + m_size) hkbStateMachine::ActiveTransitionInfo();
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_expandOne

// @f4 0x141734780  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clear {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl, Common/Base/Types/Traits/hkTraitIsPod.h
// src: PC_PDB_2019 0x141734780 (hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear), 0x14189a230
// (ActiveTransitionInfo's destructor)
// src: PDB 1.10.155 (the size of ActiveTransitionInfo)
class hkbStateMachine
{
public:
    struct ActiveTransitionInfo
    {
        ~ActiveTransitionInfo();

        uint8_t unknown000[0x28];
    };
};

namespace hkTrait
{
    template <bool B>
    struct TraitBool
    {
    };

    typedef TraitBool<false> TypeIsClass;
}

struct hkArrayUtil
{
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size, hkTrait::TypeIsClass());
        m_size = 0;
    }

    T* m_data;
    int m_size;
};

template void hkArrayBase<hkbStateMachine::ActiveTransitionInfo>::clear();
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_clear

// @f4 0x1417347e0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_ActiveTransitionInfo {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbTransitionEffect;
class hkbNodeInternalStateInfo;


class hkbStateMachine
{
public:
    struct TransitionInfoReference
    {
        TransitionInfoReference() : m_fromStateIndex(-2), m_transitionIndex(-1), m_stateMachineId(-1) {}

        short m_fromStateIndex;
        short m_transitionIndex;
        short m_stateMachineId;
    };

    struct ActiveTransitionInfo
    {
        ActiveTransitionInfo() : m_transitionEffectInternalStateInfo(0) {}

        hkbTransitionEffect*      m_transitionEffect;
        hkbNodeInternalStateInfo* m_transitionEffectInternalStateInfo;
        TransitionInfoReference   m_transitionInfoReference;
        TransitionInfoReference   m_transitionInfoReferenceForTE;
        int                       m_fromStateId;
        int                       m_toStateId;
        hkBool                    m_isReturnToPreviousState;
    };
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1417347e0
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkbStateMachine::ActiveTransitionInfo& hkArray<hkbStateMachine::ActiveTransitionInfo, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_ActiveTransitionInfo

// @f4 0x1417348c0  Havok/behavior/behavior/statemachine/hkbStateMachine.inl:258
namespace ns_hkbStateMachine_getStateInfoById_BShkbSaveLoadUtils {
extern uint64_t hkbStateMachine_getStateIndex(void);

uint64_t hkbStateMachine_getStateInfoById_BShkbSaveLoadUtils(int64_t self)
{
  int stateIndex;

  stateIndex = (int)hkbStateMachine_getStateIndex();
  return *(uint64_t *)(*(int64_t *)&((fields::hkbStateMachine *)self)->m_states_m_data + (int64_t)stateIndex * 8);
}
}   // namespace ns_hkbStateMachine_getStateInfoById_BShkbSaveLoadUtils

// @f4 0x141734920  Havok/behavior/behavior/statemachine/hkbStateMachine.h:623
namespace ns_hkbStateMachine_publicBeginTransition {
// src: PC_PDB_2019 0x141734920

class hkbContext;

class hkbStateMachine
{
public:
    struct ProspectiveTransitionInfo;

    void publicBeginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, int something);

private:
    void beginTransition(const hkbContext& context, ProspectiveTransitionInfo& info, bool a, bool b);
};

void hkbStateMachine::publicBeginTransition(const hkbContext& arContext, ProspectiveTransitionInfo& arPTI,
                                            int aiFakeFromStateIndex)
{
    beginTransition(arContext, arPTI, false, false);
}
}   // namespace ns_hkbStateMachine_publicBeginTransition

// @f4 0x141734970  Havok/behavior/behavior/generator/clip/hkbClipGenerator.h:250
struct hkbClipGenerator;
struct hkaDefaultAnimationControl;

struct hkbClipGenerator
{
    uint8_t pad0[0xd0];
    hkaDefaultAnimationControl* __restrict m_animationControl;
    uint8_t pad_d8[0x68];
    unsigned int m_localTime;
    uint8_t pad144[0xc];
    uint8_t m_atEnd;
    uint8_t m_ignoreStartTime;
    void resetInternalStateAfterLoad();
};

struct hkaDefaultAnimationControl
{
    uint8_t pad0[0x10];
    unsigned int m_localTime;
};

extern "C" void hkbClipGenerator_computeBeginAndEndLocalTime(void*, float, void*, void*, void*, void*, void*);

void hkbClipGenerator::resetInternalStateAfterLoad()
{
    uint8_t btemp;
    int32_t iloops;
    float ftemp;
    if (0 != m_animationControl)
    {
        m_animationControl->m_localTime = m_localTime;
        m_atEnd = 0;
        m_ignoreStartTime = 1;
        ftemp = 0.0f;
        iloops = 0;
        btemp = 0;
        hkbClipGenerator_computeBeginAndEndLocalTime(this, 0.0f, &ftemp, &ftemp, &ftemp, &iloops, &btemp);
        m_atEnd = btemp;
    }
}

// @f4 0x142ae13b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils

// @f4 0x142ae13c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BShkbSaveLoadUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BShkbSaveLoadUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BShkbSaveLoadUtils, 0);
}

// @f4 0x142bfca30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils
