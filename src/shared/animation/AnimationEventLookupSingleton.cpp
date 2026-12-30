// Functions of shared/animation/AnimationEventLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/BSTScatterTableEntry.h"
#include "shared/BucketNode.h"
#include "shared/Descriptor.h"
#include "shared/EventSinkObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMapCtl.h"
#include "shared/HashNode.h"
#include "shared/HashTable.h"
#include "shared/KeyReference.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTArray_inst.h"
#include "shared/Extra.h"
#include "fields/ImportantEventData.h"
#include "types/ImportantEventData.h"
#include "types/IAnimationEventDataForEachFunctor.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"

// @f4 0x14002acc0  shared/animation/AnimationEventLookupSingleton.cpp:87
namespace ns_ImportantEventData_ctor_AnimationEventLookupSingleton {
struct ImportantEventData;
void BSFixedString_ctor(void*);
void BSTArrayBase_ctor(void*);

void* ImportantEventData_ctor_AnimationEventLookupSingleton(ImportantEventData* self)
{
    BSFixedString_ctor(self);
    *(uint32_t*)((char*)self + 8) = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    *(char *)&((fields::ImportantEventData *)self)->bMotionDriven = 0;
    return self;
}
}   // namespace ns_ImportantEventData_ctor_AnimationEventLookupSingleton

// @f4 0x14002ad00  shared/animation/AnimationEventLookupSingleton.cpp:92
namespace ns_ImportantEventData_ctor_char {
void BSFixedString_ctor_char(void*);
void BSTArrayBase_ctor(void*);

void* ImportantEventData_ctor_char(void* self)
{
    BSFixedString_ctor_char(self);
    *(uint32_t*)((char*)self + 8) = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    *(char *)&((fields::ImportantEventData *)self)->bMotionDriven = 0;
    return self;
}
}   // namespace ns_ImportantEventData_ctor_char

// @f4 0x14002ad40  shared/animation/AnimationEventLookupSingleton.cpp:97
namespace ns_ImportantEventData_ctor_AnimationEventLookupSingleton_2 {
struct ImportantEventData;
void BSFixedString_ctor_2(void*);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(void*, void*);

void* ImportantEventData_ctor_AnimationEventLookupSingleton_2(ImportantEventData* dst, void* arCopy)
{
    BSFixedString_ctor_2(dst);
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton((char*)dst + 8, (char*)arCopy + 8);
    *(char *)&((fields::ImportantEventData *)dst)->bMotionDriven = *(char*)((char*)arCopy + 0x20);
    return dst;
}
}   // namespace ns_ImportantEventData_ctor_AnimationEventLookupSingleton_2

// @f4 0x14002ad80  shared/animation/AnimationEventLookupSingleton.cpp:103
namespace ns_ImportantEventData_operator_eq {
// src: PC_PDB_2019 (class name).  Equal strings share one pool entry, so equality compares the entries.
class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }

    void* pData;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the items live in the object itself while the high bit of the
// capacity word is set, otherwise on the heap.
template <class T, unsigned int N>
class BSTSmallArray {
public:
    enum { LOCAL_STORAGE = 0x80000000 };

    unsigned int size() const { return uiSize; }

    const T& operator[](unsigned int auiIndex) const
    {
        return ((uiCapacity & LOCAL_STORAGE) ? kStorage.aLocal : kStorage.pHeap)[auiIndex];
    }

    unsigned int Find(const T& arItem) const
    {
        unsigned int uiIndex = 0xffffffff;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xffffffff; ++i) {
            if (((uiCapacity & LOCAL_STORAGE) ? kStorage.aLocal : kStorage.pHeap)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    unsigned int uiCapacity;  // 00
    union Storage {
        T* pHeap;
        T aLocal[N];
    } kStorage;               // 08
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (class and member names, layout)
class ImportantEventData {
public:
    bool operator==(const ImportantEventData& arOther) const;

    BSFixedString EventName;                          // 00
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;  // 08
    bool bMotionDriven;                               // 20
};

// src: PC_PDB_2019 0x14002ad80
bool ImportantEventData::operator==(const ImportantEventData& arOther) const
{
    bool bEqual;
    if (EventName != arOther.EventName || ClipGeneratorNameA.size() != arOther.ClipGeneratorNameA.size() ||
        bMotionDriven != arOther.bMotionDriven) {
        bEqual = false;
    } else {
        bEqual = true;
        for (unsigned int i = 0; bEqual && i < ClipGeneratorNameA.size(); ++i)
            bEqual = arOther.ClipGeneratorNameA.Find(ClipGeneratorNameA[i]) != 0xffffffff;
    }
    return bEqual;
}
}   // namespace ns_ImportantEventData_operator_eq

// @f4 0x14002ae50  shared/animation/AnimationEventLookupSingleton.cpp:119
namespace ns_BehaviorDataUtils_SetEventDataFindEventFunctorFunction {
class NiObject {
public:
    bool BehaviorDataUtils_SetEventDataFindEventFunctorFunction(const NiObject* other);

    void* vtable;
};

bool NiObject::BehaviorDataUtils_SetEventDataFindEventFunctorFunction(const NiObject* arEventName)
{
    return vtable == arEventName->vtable;
}
}   // namespace ns_BehaviorDataUtils_SetEventDataFindEventFunctorFunction

// @f4 0x14002ae60  shared/animation/AnimationEventLookupSingleton.cpp:124
namespace ns_AnimationEventLookupSingleton_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphSpecificDataLookupSingleton[];

void* BehaviorGraphSpecificDataLookupSingleton_ctor(void* source);

void AnimationEventLookupSingleton_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton == NULL)
    {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton = BehaviorGraphSpecificDataLookupSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphSpecificDataLookupSingleton);
    }
}
}   // namespace ns_AnimationEventLookupSingleton_InitSDM

// @f4 0x14002ae90  shared/animation/AnimationEventLookupSingleton.cpp:129
namespace ns_AnimationEventLookupSingleton_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;

void AnimationEventLookupSingleton_KillSDM()
{
    void* p = BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
    if (p) {
        void** vt = *(void***)p;
        ((void (*)(void*, int))vt[0])(p, 0);
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton = nullptr;
    }
}
}   // namespace ns_AnimationEventLookupSingleton_KillSDM

// @f4 0x14002aec0  shared/animation/AnimationEventLookupSingleton.cpp:138
namespace ns_AnimationEventLookupSingleton_GetClipGeneratorForEvent {
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
void BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(void*, void*, void*, void*);

void AnimationEventLookupSingleton_GetClipGeneratorForEvent(void* arRootBehaviorName, void* arEvent, void* arClipGenerator)
{
    BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton, arRootBehaviorName, arEvent, arClipGenerator);
}
}   // namespace ns_AnimationEventLookupSingleton_GetClipGeneratorForEvent

// @f4 0x14002aee0  shared/animation/AnimationEventLookupSingleton.cpp:146
namespace ns_AnimationEventLookupSingleton_ForEachImportantEventData {
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
void BehaviorGraphSpecificDataLookupSingleton_ForEachImportantEventData(void*, void*, void*);

void AnimationEventLookupSingleton_ForEachImportantEventData(void* arRootBehaviorName, void* arFunctor)
{
    BehaviorGraphSpecificDataLookupSingleton_ForEachImportantEventData(BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton, arRootBehaviorName, arFunctor);
}
}   // namespace ns_AnimationEventLookupSingleton_ForEachImportantEventData

// @f4 0x14002af00  shared/animation/AnimationEventLookupSingleton.cpp:153
// src: the AnimEventInfoDirectory string literal returned by this getter.
const char* GetAnimEventInfoDirectory()
{
    return "Meshes/AnimTextData/AnimEventInfo/";
}

// @f4 0x14002af10  shared/animation/AnimationEventLookupSingleton.cpp:196
namespace ns_BehaviorNameRemappingSingleton_GetRemappedBehaviorName {
namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 (BSFixedString: a pooled string, compared by its entry)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    unsigned int QLength() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace BSSubBehaviorUtils
{
    bool DoesBehaviorWrap(const char* apBehaviorName);
}

namespace
{
    // src: PC_PDB_2019 (the behavior graph data of one behavior: the name it is remapped to at 0x18; name assumed)
    struct BehaviorGraphSpecificData
    {
        char cData00[0x18];
        BSFixedString sRemappedName;   // 0x18
    };

    // src: PC_PDB_2019 (BSTHashMap<BSFixedString, BehaviorGraphSpecificData*>: the capacity at 0x0c, the end marker at
    // 0x18, the entries at 0x28)
    class BehaviorDataMap
    {
    public:
        struct Entry
        {
            BSFixedString kKey;                  // 0x00
            BehaviorGraphSpecificData* pValue;   // 0x08
            Entry* pNext;                        // 0x10
        };

        const Entry* Find(const BSFixedString& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const BSFixedString& arKey, BehaviorGraphSpecificData*& arpValue) const
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
            const Entry* pEntry = Find(arKey, uiHash);
            const bool bFound = pEntry != 0;
            if (bFound)
                arpValue = pEntry->pValue;
            return bFound;
        }

        char cData00[0x0c];
        unsigned int uiCapacity;   // 0x0c
        char cData10[0x18 - 0x10];
        Entry* pEndMarker;         // 0x18
        char cData20[0x28 - 0x20];
        Entry* pEntries;           // 0x28
    };

    // src: PC_PDB_2019 (BehaviorGraphSpecificDataLookupSingleton: its data by behavior name at 0x18)
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        bool GetRemappedBehaviorName(BSFixedString& arName);

        char cData00[0x18];
        BehaviorDataMap kDataByName;   // 0x18
    };
}

extern BehaviorGraphSpecificDataLookupSingleton* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;   // the lookup singleton

namespace BehaviorNameRemappingSingleton
{
    bool GetRemappedBehaviorName(BSFixedString& arRootBehaviorName);
}

// Follows one remap of a wrapping behavior: true when the name was replaced by the next one in the chain.
inline bool FollowWrappedBehavior(BSFixedString& arName)
{
    BehaviorGraphSpecificDataLookupSingleton* pLookup = BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
    if (!BSSubBehaviorUtils::DoesBehaviorWrap(arName.QString()))
        return false;
    BehaviorGraphSpecificData* pData;
    if (!pLookup->kDataByName.GetAt(arName, pData) || !pData || !pData->sRemappedName.QLength())
        return false;
    arName = pData->sRemappedName;
    return true;
}

// Remaps a behavior name, then follows the remapped names of wrapping behaviors to the end of the chain.
// src: PC_PDB_2019 0x14002af10
bool BehaviorNameRemappingSingleton::GetRemappedBehaviorName(BSFixedString& arRootBehaviorName)
{
    const bool bRemapped = BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton->GetRemappedBehaviorName(arRootBehaviorName);
    while (bRemapped && FollowWrappedBehavior(arRootBehaviorName))
    {
    }
    return bRemapped;
}
}   // namespace ns_BehaviorNameRemappingSingleton_GetRemappedBehaviorName

// @f4 0x14002b010  shared/animation/AnimationEventLookupSingleton.cpp:204
namespace ns_IAnimationEventDataForEachFunctor_dtor {
// Object whose vtable is installed here (src: RTTI IAnimationEventDataForEachFunctor).
struct IAnimationEventDataForEachFunctor {
    const void* const* vtable;
};

// vtable of IAnimationEventDataForEachFunctor (src: RTTI .?AVIAnimationEventDataForEachFunctor@@)
extern const void* const IAnimationEventDataForEachFunctor_vftable[];

// src: RTTI (constructor of IAnimationEventDataForEachFunctor with nothing to do but install its vtable)
void ConstructIAnimationEventDataForEachFunctor(IAnimationEventDataForEachFunctor* object)
{
    object->vtable = IAnimationEventDataForEachFunctor_vftable;
}
}   // namespace ns_IAnimationEventDataForEachFunctor_dtor

// @f4 0x14002b030  shared/animation/AnimationEventLookupSingleton.cpp:209
namespace ns_BehaviorGraphSpecificDataLookupSingleton_ctor {
struct BehaviorGraphSpecificDataLookupSingleton
{
    const void* unk00;
    const void* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    void* unk30;
    uint64_t unk38;
    void* unk40;
};

struct Probe
{
    uint64_t unk00;
    uint64_t unk08;
};

struct EventManager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t eventSource;
};

struct EventList
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t eventSource;
};

extern const void* const BehaviorGraphSpecificDataLookupSingleton_vftable_AnimationDataSetupEvent[];
extern const void* const BehaviorGraphSpecificDataLookupSingleton_vftable_AnimationDataCleanupEvent[];
extern uint64_t BSTScatterTableKernel_deadbeef_BehaviorGraphSpecificData;
extern BehaviorGraphSpecificDataLookupSingleton* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
extern EventManager* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern EventList* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent;
extern EventList* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern uint64_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent;

EventList* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(uint64_t* eventId, uint64_t* eventSource);
EventList* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(uint64_t* eventId, uint64_t* eventSource);
void BSTEventSource_AnimationDataSetupEvent_RegisterSink(uint64_t* eventSource, BehaviorGraphSpecificDataLookupSingleton* sink);
void BSTEventSource_AnimationDataCleanupEvent_RegisterSink(uint64_t* eventSource, const void* sink);

BehaviorGraphSpecificDataLookupSingleton* BehaviorGraphSpecificDataLookupSingleton_ctor(BehaviorGraphSpecificDataLookupSingleton* singleton)
{
    Probe* probe = reinterpret_cast<Probe*>(&singleton->unk10);
    BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton = probe ? reinterpret_cast<BehaviorGraphSpecificDataLookupSingleton*>(probe - 1) : nullptr;

    singleton->unk00 = BehaviorGraphSpecificDataLookupSingleton_vftable_AnimationDataSetupEvent;
    (&singleton->unk08)[0] = BehaviorGraphSpecificDataLookupSingleton_vftable_AnimationDataCleanupEvent;
    singleton->unk24 = 0;
    singleton->unk28 = 0;
    singleton->unk2c = 0;
    singleton->unk40 = 0;
    singleton->unk30 = &BSTScatterTableKernel_deadbeef_BehaviorGraphSpecificData;

    EventList* list = BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
    if (list == nullptr)
    {
        list = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSource);
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = list;
    }
    BSTEventSource_AnimationDataSetupEvent_RegisterSink(&list->eventSource, singleton);

    EventList* list2 = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if (list2 == nullptr)
    {
        list2 = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->eventSource);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = list2;
    }
    BSTEventSource_AnimationDataCleanupEvent_RegisterSink(&list2->eventSource, &singleton->unk08);

    return singleton;
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_ctor

// @f4 0x14002b290  shared/animation/AnimationEventLookupSingleton.cpp:223
namespace ns_BehaviorGraphSpecificDataLookupSingleton_ProcessEvent_AnimationDataSetupEvent {
extern "C" {
uint64_t AnimationSystemUtils_GetDirectoryFileID(void* self);
const uint32_t* BSResource_ID_ctor_char_BSResourceID(void* storage, const char* path);
void BSResource_EntryDBBase_DirectoryForEachStream_lambda_cffafe94(void* registry, uint32_t pathId, void* context);
extern const char AnimationEventDataRootPathSC[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
}

// src: Meshes/AnimTextData/AnimEventInfo/
int RegisterAnimEventInfo(void* self)
{
    struct {
        uint64_t pathStorage[2];
        uint64_t value;
        void* owner;
    } request;

    const uint64_t value = AnimationSystemUtils_GetDirectoryFileID(self);
    request.owner = self;
    request.value = value;
    const uint32_t* path = BSResource_ID_ctor_char_BSResourceID(request.pathStorage, AnimationEventDataRootPathSC);
    BSResource_EntryDBBase_DirectoryForEachStream_lambda_cffafe94(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x100, path[2], &request.value);
    return Continue;
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_ProcessEvent_AnimationDataSetupEvent

// @f4 0x14002b2f0  shared/animation/AnimationEventLookupSingleton.cpp:252
namespace ns_BehaviorGraphSpecificDataLookupSingleton_ProcessEvent_AnimationDataCleanupEvent {
// src: PC_PDB_2019 0x14002b2f0

enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

struct AnimationDataCleanupEvent {};


class BSFixedString {
public:
    ~BSFixedString();
    const char* data;
};


extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
extern "C" void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(void* arr, uint32_t start, uint32_t count);

extern "C" char MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* mgr, uint32_t* fence);
public:
    void Deallocate(void* ptr, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }
};

struct BehaviorSpecificData {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;
    BSFixedString name;
};

struct ScatterEntry {
    BSFixedString key;
    BehaviorSpecificData* value;
    ScatterEntry* next;
};

namespace {

class BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~BehaviorGraphSpecificDataLookupSingleton();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent& ev, BSTEventSource<AnimationDataCleanupEvent>* source);

    uint8_t pad08[0x14];
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    uint8_t pad28[0x10];
    ScatterEntry* pEntries;
};

BSEventNotifyControl BehaviorGraphSpecificDataLookupSingleton::ProcessEvent(
    const AnimationDataCleanupEvent& __formal,
    BSTEventSource<AnimationDataCleanupEvent>* source)
{
    if (pEntries) {
        uint32_t count = uiSize;
        if (count) {
            ScatterEntry* entry = pEntries;
            do {
                --count;
                if (entry->next) {
                    BehaviorSpecificData* val = entry->value;
                    if (val) {
                        val->name.~BSFixedString();
                        if (val->alloc.data) {
                            BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(&val->alloc, 0, val->base.size);
                            val->alloc.Deallocate();
                            val->base.size = 0;
                        }
                        BSTArrayBase_dtor(&val->base);
                        BSTArrayHeapAllocator_dtor(&val->alloc);
                        MemoryManager::GetSingleton()->Deallocate(val, false);
                    }
                    entry->next = nullptr;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (count);
        }
    } else {
        uiSize = 0;
    }

    uint32_t cap = uiSize;
    uiFreeCount = cap;
    uiFreeOffset = cap;
    return kContinue;
}

} // namespace
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_ProcessEvent_AnimationDataCleanupEvent

// @f4 0x14002b3f0  shared/animation/AnimationEventLookupSingleton.cpp:263
namespace ns_BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent {
// Pooled string handle: BehaviorDataUtils_SetEventDataFindEventFunctorFunction compares two handles, BSFixedString_operator_assign assigns one.
struct BSFixedString {
    const void* pData;

    bool BehaviorDataUtils_SetEventDataFindEventFunctorFunction(const BSFixedString& other) const;
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);
};

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, const void* key, uint32_t seed);

// Small array of strings that keeps one element inline; bit 31 of the capacity word marks inline storage.
struct StringSmallArray {
    uint32_t capacity;
    uint32_t unk04;
    union {
        BSFixedString* heap;
        BSFixedString local[1];
    };
    uint32_t size;
    uint32_t unk14;

    const BSFixedString* GetData() const { return (capacity & 0x80000000) ? local : heap; }
};

// A name and the strings stored under it.
struct NamedStrings {
    BSFixedString name;
    StringSmallArray values;
    uint64_t unk20;
};

struct BehaviorGraphSpecificData {
    NamedStrings* EventDataA_pBuffer;
    uint32_t EventDataA_iAllocSize;
    uint32_t unk0C;
    uint32_t EventDataA_iSize;
};

// Scatter-table slot: key, value and the next slot of the chain.
struct Entry {
    BSFixedString key;
    BehaviorGraphSpecificData* value;
    Entry* next;
};

// The engine's hash table keyed by string handles.
struct StringScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;

    Entry* GetEntry(uint32_t hash) const { return entries ? &entries[hash & (capacity - 1)] : 0; }

    // Looks key up; on success stores its value.
    bool Find(const BSFixedString& key, BehaviorGraphSpecificData*& value) const {
        uint32_t crc;
        BSCRC32_GenerateCRC_uint64(crc, key.pData, 0);
        Entry* found = 0;
        Entry* entry = GetEntry(crc);
        if (entry && entry->next) {
            do {
                if (entry->key.pData == key.pData) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        bool ok = found != 0;
        if (ok) value = found->value;
        return ok;
    }
};

struct BehaviorGraphSpecificDataLookupSingleton {
    void* unk00;
    void* unk08;
    void* unk10;
    StringScatterTable table;

    bool BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(const BSFixedString& key, const BSFixedString& name, BSFixedString& out);
};

// Finds the list stored under key, then the entry called name in it, and copies that entry's first string to out.
bool BehaviorGraphSpecificDataLookupSingleton::BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent(const BSFixedString& arRootBehaviorName, const BSFixedString& arEvent, BSFixedString& arClipGenerator) {
    BehaviorGraphSpecificData* list;
    if (!table.Find(arRootBehaviorName, list) || !list) return false;
    uint32_t count = list->EventDataA_iSize;
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        NamedStrings* items = list->EventDataA_pBuffer;
        if (items[i].name.BehaviorDataUtils_SetEventDataFindEventFunctorFunction(arEvent)) index = i;
    }
    if (index != 0xFFFFFFFF) {
        NamedStrings& named = list->EventDataA_pBuffer[index];
        if (named.values.size != 0) {
            arClipGenerator.BSFixedString_operator_assign(*named.values.GetData());
            return true;
        }
    }
    return false;
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_GetClipGeneratorForEvent

// @f4 0x14002b530  shared/animation/AnimationEventLookupSingleton.cpp:282
namespace ns_BehaviorGraphSpecificDataLookupSingleton_ForEachImportantEventData {
// src: PC_PDB_2019 0x14002b530

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


namespace BSContainer
{
    enum ForEachResult { kContinue = 0, kStop = 1 };
}



template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

template <class V>
struct FixedStringTable
{
    struct Entry
    {
        BSFixedString Key;
        V Value;
        Entry* pNext;
    };

    __forceinline const Entry* Find(const BSFixedString& arName) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        const Entry* pFound = 0;
        if (!pEntries) {
            return pFound;
        }
        {
            const Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const BSFixedString& arName, V& arValue) const
    {
        const Entry* pEntry = Find(arName);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    char pad00[0x4];
    unsigned int uiCapacity;   // +0x04
    char pad08[0x8];
    Entry* pSentinel;          // +0x10
    char pad18[0x8];
    Entry* pEntries;           // +0x20
};

template <class V>
struct FixedStringMap
{
    void* pPad00;
    FixedStringTable<V> kTable;   // +0x08
};

namespace
{
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        typedef BSTArray<ImportantEventData, BSTArrayHeapAllocator> EventDataArray;

        bool ForEachImportantEventData(const BSFixedString& arRootBehaviorName, IAnimationEventDataForEachFunctor& arFunctor);

        char pad00[0x18];
        FixedStringMap<EventDataArray*> ImportantEventMap;   // +0x18
    };
}

bool BehaviorGraphSpecificDataLookupSingleton::ForEachImportantEventData(const BSFixedString& arRootBehaviorName, IAnimationEventDataForEachFunctor& arFunctor)
{
    EventDataArray* pArray;
    if (ImportantEventMap.kTable.GetAt(arRootBehaviorName, pArray) && pArray) {
        pArray->ForEach(arFunctor);
        return true;
    }
    return false;
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_ForEachImportantEventData

// @f4 0x14002b5f0  shared/animation/AnimationEventLookupSingleton.cpp:295
namespace ns_BehaviorGraphSpecificDataLookupSingleton_GetRemappedBehaviorName {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    const char* QString() const;
    unsigned int QLength() const;
    BSFixedString& operator=(const BSFixedString& arRHS);
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }

    BSStringPool::Entry* pData;
};

namespace BSSubBehaviorUtils
{
    bool DoesBehaviorWrap(const char* apBehaviorName);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& ruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BehaviorSpecificData
{
    void* pUnk00;
    void* pUnk08;
    void* pUnk10;
    BSFixedString kRemappedBehaviorName;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& arKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool GetAt(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(arKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                key_type kTarget = arKey;
                do
                {
                    if (pEntry->kKey == kTarget)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BehaviorSpecificData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BehaviorSpecificData*, BSTScatterTableDefaultKVStorage> >, 8> > BehaviorMap;

namespace
{
    class BehaviorGraphSpecificDataLookupSingleton
    {
    public:
        bool GetRemappedBehaviorName(BSFixedString& arBehaviorName);

        void* pUnk00;
        void* pUnk08;
        void* pUnk10;
        void* pUnk18;
        BehaviorMap kBehaviorMap;
    };

    // src: PC_PDB_2019 0x14002b5f0
    bool BehaviorGraphSpecificDataLookupSingleton::GetRemappedBehaviorName(BSFixedString& arBehaviorName)
    {
        if (BSSubBehaviorUtils::DoesBehaviorWrap(arBehaviorName.QString()))
        {
            BehaviorSpecificData* pData;
            if (kBehaviorMap.GetAt(arBehaviorName, pData) && pData && pData->kRemappedBehaviorName.QLength() > 0)
            {
                arBehaviorName = pData->kRemappedBehaviorName;
                return true;
            }
        }
        return false;
    }
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_GetRemappedBehaviorName

// @f4 0x14002ba10  shared/animation/AnimationEventLookupSingleton.cpp:227
namespace ns_AnimationEventLookupSingleton_lambda_cffafe94_operator_call {
struct IDPair
{
    uint32_t file; // +0
    uint32_t ext;  // +4
};

struct StreamRef
{
    void* ptr;     // +0
};

struct GraphData
{
    uint8_t alloc[0x10];  // +0
    uint8_t base[0x8];    // +0x10
    uint8_t wrapped[0x8]; // +0x18
};

struct ResultHolder
{
    uint8_t* volatile ptr; // +0
};

struct StreamBase
{
    virtual void vf0();
    virtual void DoOpen();
    virtual void DoClose();
    uint8_t pad[4];        // +8
    volatile long flags;   // +0xc
};

struct Lambda
{
    IDPair* id;    // +0
    void* table;   // +8

    int AnimationEventLookupSingleton_lambda_cffafe94_operator_call(IDPair* fileID, StreamRef* stream) const;
};

extern "C"
{
    extern int MemoryManager_Instance_uiinitFence;
    extern unsigned char MemoryManager_Instance_cbuffer[];

    bool ReadInformationForBehaviorHelper(void*, void*, void*);
    bool BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(void*, void*, uint32_t, void*, void*, void*);
    void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
    void BSTScatterTableBase_Rehash_BehaviorGraphSpecificData(void*);
    void BSResourceNiBinaryStream_ctor_BSTSmartPointer(void*, void*, uint8_t, uint8_t);
    void MemoryManager_UpdateInitState(void*, void*);
    void* MemoryManager_Allocate(void*, int, int, int);
    void BSCRC32_GenerateCRC_uint64(void*, void*, uint32_t);
    void BSTArrayBase_ctor(void*);
    void BSTArrayBase_dtor(void*);
    void BSTArrayHeapAllocator_ctor(void*);
    void BSTArrayHeapAllocator_Deallocate(void*);
    void BSTArrayHeapAllocator_dtor(void*);
    void BSFixedString_ctor(void*);
    void BSFixedString_ctor_3(void*, void*);
    void BSFixedString_dtor(void*);
    void BSResourceNiBinaryStream_dtor(void*);
}

int Lambda::AnimationEventLookupSingleton_lambda_cffafe94_operator_call(IDPair* fileID, StreamRef* arspStream) const
{
    uint64_t key1 = ((uint64_t)fileID->ext << 0x20) | fileID->file;
    IDPair* idp = id;
    uint64_t key2 = ((uint64_t)idp->ext << 0x20) | idp->file;
    if (key1 == key2)
    {
        return BSContainer::Continue;
    }
    bool readAll = true;

    uint8_t behaviorName[0x8];
    uint8_t SetStream[0x30];
    GraphData graphData;

    BSResourceNiBinaryStream_ctor_BSTSmartPointer(SetStream, arspStream, readAll, readAll);
    BSTArrayHeapAllocator_ctor(graphData.alloc);
    BSTArrayBase_ctor(graphData.base);
    BSFixedString_ctor(graphData.wrapped);
    BSFixedString_ctor(behaviorName);
    if (ReadInformationForBehaviorHelper(SetStream, behaviorName, graphData.alloc))
    {
        uint8_t temp;
        uint32_t crc;
        ResultHolder holder;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        uint8_t* p = (uint8_t*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, 0);
        if (p != 0)
        {
            BSTArrayHeapAllocator_ctor(p);
            BSTArrayBase_ctor(p + 0x10);
            BSFixedString_ctor_3(p + 0x18, graphData.wrapped);
            uint32_t a = *(uint32_t*)(p + 0x10);
            uint32_t b = *(uint32_t*)graphData.base;
            ((uint32_t*)graphData.base)[0] = a;
            ((uint32_t*)(p + 0x10))[0] = b;
            uint32_t c = *(uint32_t*)(p + 8);
            uint32_t d = *(uint32_t*)(graphData.alloc + 8);
            ((uint32_t*)(graphData.alloc + 8))[0] = c;
            holder.ptr = p;
            ((uint32_t*)(p + 8))[0] = d;
            void* e = *(void**)p;
            void* f = *(void**)graphData.alloc;
            ((void**)graphData.alloc)[0] = e;
            ((void**)p)[0] = f;
        }
        else
        {
            holder.ptr = 0;
        }
        uint8_t* tbl = (uint8_t*)table + 0x20;
        BSCRC32_GenerateCRC_uint64(&crc, *(void**)behaviorName, 0);
        uint32_t crcVal = crc;
        while (!BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(tbl, *(void**)(tbl + 0x20), crcVal, behaviorName, (void*)&holder.ptr, &temp))
        {
            BSTScatterTableBase_Rehash_BehaviorGraphSpecificData(tbl);
        }
    }
    StreamBase* ref = *(StreamBase**)arspStream;
    long oldFlags;
    do
    {
        oldFlags = ref->flags;
    }
    while (_InterlockedCompareExchange(&ref->flags, oldFlags & 0xfffffff1, oldFlags) != oldFlags);
    ref->DoClose();
    BSFixedString_dtor(behaviorName);
    BSFixedString_dtor(graphData.wrapped);
    if (*(void**)graphData.alloc != 0)
    {
        BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(graphData.alloc, 0, *(uint32_t*)graphData.base);
        BSTArrayHeapAllocator_Deallocate(graphData.alloc);
        *(uint32_t*)graphData.base = 0;
    }
    BSTArrayBase_dtor(graphData.base);
    BSTArrayHeapAllocator_dtor(graphData.alloc);
    BSResourceNiBinaryStream_dtor(SetStream);
    return BSContainer::Continue;
}
}   // namespace ns_AnimationEventLookupSingleton_lambda_cffafe94_operator_call

// @f4 0x14002bc60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationEventLookupSingleton_lambda_5e1f0cd9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool AnimationEventLookupSingleton_lambda_5e1f0cd9_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_AnimationEventLookupSingleton_lambda_5e1f0cd9_operator_call

// @f4 0x14002bcf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationEventLookupSingleton_lambda_aa0eab46_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationEventLookupSingleton_lambda_aa0eab46_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationEventLookupSingleton_lambda_aa0eab46_operator_call

// @f4 0x14002bd40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationEventLookupSingleton_lambda_aa0eab46_helper_func_cdecl {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry;
struct AssetManager
{
    uint8_t managerState[0x100];
    AssetRegistry* registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(AssetRegistry** registry, Asset* asset);

inline void NotifyChangedAsset(Asset* asset, AssetManager* manager)
{
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
}

bool AnimationEventLookupSingleton_lambda_aa0eab46_helper_func_cdecl(Asset* const& aHandle)
{
    NotifyChangedAsset(aHandle, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_AnimationEventLookupSingleton_lambda_aa0eab46_helper_func_cdecl

// @f4 0x14002bda0  bscore/BSTArray.inl:629
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_Add_BSFixedString {
struct Item_bda0 { char data[0x28]; };
struct Outer_bda0 {
    Item_bda0* data;
    uint32_t count;
    uint32_t pad;
    BSTArrayBase array;
};

extern "C" void* BSFixedString_QString(void*);
extern "C" void BSFixedString_ctor_char(void*, void*);
extern "C" void BSTArrayBase_ctor(void*);

uint32_t BSTArray_ImportantEventData_BSTArrayHeapAllocator_Add_BSFixedString(Outer_bda0* self, void* aP0)
{
    uint32_t count = self->count;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> f((BSTArrayHeapAllocator*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 0x28);
    f.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xFFFFFFFFu) {
        Item_bda0* slot = &self->data[idx];
        if (slot) {
            void* p = BSFixedString_QString(aP0);
            BSFixedString_ctor_char(slot, p);
            *(uint32_t*)((char*)slot + 8) = 0x80000000;
            BSTArrayBase_ctor((char*)slot + 0x18);
            *(uint8_t*)((char*)slot + 0x20) = 0;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_Add_BSFixedString

// @f4 0x14002be40  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add_char {
template<int N> class BSTSmallArrayHeapAllocator {};

struct Outer_be40 {
    uint32_t flags;
    char pad[0xc];
    BSTArrayBase array;
};

extern "C" void BSFixedString_ctor_char(void*, void*);

uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add_char(Outer_be40* self, void* aP0)
{
    uint32_t count = self->flags & 0x7fffffffu;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    uint32_t idx = self->array.AddUninitialized(f, count, 8);
    f.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xFFFFFFFFu) {
        uint64_t* data = (self->flags & 0x80000000u)
            ? (uint64_t*)((char*)self + 8)
            : *(uint64_t**)((char*)self + 8);
        uint64_t* slot = &data[idx];
        if (slot)
            BSFixedString_ctor_char(slot, aP0);
    }
    return idx;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Add_char

// @f4 0x14002bfc0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ImportantEventData {
const char* BSFixedString_QString(const void* str) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

enum { SMALL_ARRAY_INLINE = 0x80000000 };

struct Entry
{
    BSFixedString name;             // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    char storage[8];                // 0x10
    BSTArrayBase base;              // 0x18
    uint32_t pad1c;
    uint8_t flag;                   // 0x20
    char pad21[7];

    Entry(const char* text) throw() : name(text), capacity(SMALL_ARRAY_INLINE)
    {
        BSTArrayBase_ctor(&base);
        flag = 0;
    }
};

struct EntryArray
{
    Entry* data;

    void BSTArray_ConstructItems_ImportantEventData(uint32_t index, uint32_t count, const void* name);
};

void EntryArray::BSTArray_ConstructItems_ImportantEventData(uint32_t aiStartIndex, uint32_t aiCount, const void* aP0)
{
    Entry* entry = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i, ++entry)
        new (entry) Entry(BSFixedString_QString(aP0));
}
}   // namespace ns_BSTArray_ConstructItems_ImportantEventData

// @f4 0x14002c030  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_8 {
void BSFixedString_ctor_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_BSFixedString_8(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            BSFixedString_ctor_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_8

// @f4 0x14002c090  bscore/BSTArray.inl:1352
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ConstructItems_char {
struct Outer_c090 { uint32_t flags; char pad[0xc]; };
extern "C" void BSFixedString_ctor_char(void*, void*);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ConstructItems_char(Outer_c090* self, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    uint64_t* data = (self->flags & 0x80000000u)
        ? (uint64_t*)((char*)self + 8)
        : *(uint64_t**)((char*)self + 8);
    uint64_t* dst = data + aiStartIndex;
    if (!aiCount) return;
    uint64_t n = aiCount;
    do {
        if (dst) BSFixedString_ctor_char(dst, aP0);
        dst++;
    } while (--n);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ConstructItems_char

// @f4 0x14002c110  bsresource/BSResourceEntryDB.h:1029
namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_cffafe94 {
// Two-part identifier.
struct EntryId
{
    EntryId* BSResource_FileID_ctor_uint(uint32_t first, uint32_t second);  // sets both parts, returns this

    uint32_t unk00;
    uint32_t unk04;
};

// Database key: an identifier plus the type the entry is filed under.
struct EntryKey
{
    EntryKey()
    {
        id.unk00 = 0;
        id.unk04 = 0;
        type = 0;
    }
    explicit EntryKey(uint32_t entryType)
    {
        id.BSResource_FileID_ctor_uint(0, 0);
        type = entryType;
    }

    EntryId  id;    // 00
    uint32_t type;  // 08
};

// Shared entry; the upper 20 bits of the word at 0C count references.
struct Stream
{
    virtual ~Stream();

    // Drops one reference and deletes the entry when none are left.
    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long released;
        do {
            expected = current;
            released = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, released, expected);
        } while (current != expected);
        if ((released & 0xFFFFF000) == 0) {
            delete this;
        }
    }

    uint32_t      uiTotalSize;
    volatile long refCountAndFlags;  // 0C
};

struct EntryDatabase
{
    void BSResource_SDirectory2_Goto(const EntryKey* start);                   // positions the cursor at start
    bool BSResource_SDirectory2_Next_BSTSmartPointer(EntryKey* key, Stream** entry);    // next entry, false at the end
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader();                                        // releases the database
};

void BSResource_SDirectory2_GetReader(EntryDatabase** database);  // acquires the database

struct EntryCollector
{
    void AnimationEventLookupSingleton_lambda_cffafe94_operator_call(EntryKey* key, Stream** entry);
};

struct EntryTypeQuery
{
    uint32_t BSResource_EntryDBBase_DirectoryForEachStream_lambda_cffafe94(uint32_t type, EntryCollector* collector);
};

// Hands every database entry of the given type to the collector; returns 1 when there were none, else 0.
uint32_t EntryTypeQuery::BSResource_EntryDBBase_DirectoryForEachStream_lambda_cffafe94(uint32_t auiDirectoryID, EntryCollector* arFunctor)
{
    EntryKey id;
    Stream* spstream = 0;
    EntryDatabase* hr;
    BSResource_SDirectory2_GetReader(&hr);

    uint32_t none = 1;
    EntryKey start(auiDirectoryID);
    hr->BSResource_SDirectory2_Goto(&start);
    while (hr->BSResource_SDirectory2_Next_BSTSmartPointer(&id, &spstream) && id.type == auiDirectoryID) {
        arFunctor->AnimationEventLookupSingleton_lambda_cffafe94_operator_call(&id, &spstream);
        none = 0;
    }
    hr->BSResource_SDirectory2_HandlePolicy_ReleaseReader();
    if (spstream) {
        spstream->DecRef();
    }
    return none;
}
}   // namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_lambda_cffafe94

// @f4 0x14002c210  bscore/bstarrayalg.h:197
namespace ns_Find_AnimationDataCleanupEvent_ArrayEqualFunctor {
// An engine array of 8-byte elements (pointers): the heap block, then the element count.  src: modding community (layout)
class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    int32_t Find_AnimationDataCleanupEvent_ArrayEqualFunctor(void* const& item, uint32_t startIndex) const;
};

// Index of the first element equal to item at or after startIndex, or -1.
int32_t BSTPointerArray::Find_AnimationDataCleanupEvent_ArrayEqualFunctor(void* const& arValue, uint32_t aiStartIndex) const
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < size && index == -1; ++i) {
        if (static_cast<void**>(data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_AnimationDataCleanupEvent_ArrayEqualFunctor

// @f4 0x14002c260  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_AnimationDataCleanupEvent(BSTEventSinkAnimationDataCleanupEventPtrArray& arArray, BSTEventSinkAnimationDataCleanupEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataCleanupEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_AnimationDataCleanupEvent

// @f4 0x14002c2b0  bscore/bstarrayalg.h:197
namespace ns_Find_AnimationDataSetupEvent_ArrayEqualFunctor {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataSetupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataSetupEvent* a, const BSTEventSinkAnimationDataSetupEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_AnimationDataSetupEvent_ArrayEqualFunctor(BSTEventSinkAnimationDataSetupEventPtrArray& arArray, BSTEventSinkAnimationDataSetupEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkAnimationDataSetupEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkAnimationDataSetupEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_AnimationDataSetupEvent_ArrayEqualFunctor

// @f4 0x14002c300  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_AnimationDataSetupEvent {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_AnimationDataSetupEvent(BSTEventSinkAnimationDataSetupEventPtrArray& arArray, BSTEventSinkAnimationDataSetupEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataSetupEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_AnimationDataSetupEvent

// @f4 0x14002c350  bscore/bstarrayalg.h:197
namespace ns_Find_BSTGlobalEvent_KillSDMEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTEventSink<BSTGlobalEvent::KillSDMEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTGlobalEvent_KillSDMEvent* a, const BSTEventSinkBSTGlobalEvent_KillSDMEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BSTGlobalEvent_KillSDMEvent_ArrayEqualFunctor(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& arArray, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTGlobalEvent_KillSDMEvent_ArrayEqualFunctor

// @f4 0x14002c3a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BSTGlobalEvent_KillSDMEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BSTGlobalEvent_KillSDMEvent(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& arArray, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BSTGlobalEvent_KillSDMEvent

// @f4 0x14002c3f0  bscore/bstarrayalg.h:197
namespace ns_Find_ImportantEventData {


template<class T, unsigned Count>
class BSTSmallArray {
    unsigned capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * Count];
    };
    BSTArrayBase elements;
};

struct ImportantEventData {
    BSFixedString EventName;
    BSTSmallArray<BSFixedString, 1> ClipGeneratorNameA;
    bool bMotionDriven;
};

template<class T, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x14002c3f0
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue,
              unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

typedef bool EventPredicate(const ImportantEventData&, const BSFixedString&);
template unsigned Find<ImportantEventData, EventPredicate, BSTArrayHeapAllocator, BSFixedString>(
    const BSTArray<ImportantEventData, BSTArrayHeapAllocator>&, const BSFixedString&, unsigned, EventPredicate&);
}   // namespace ns_Find_ImportantEventData

// @f4 0x14002c460  bscore/bstarrayalg.h:197
namespace ns_Find_BSFixedString_8 {
struct PointerArray
{
    uint32_t capacity;
    union
    {
        uint64_t inlineItem;
        const uint64_t* heapItems;
    } storage;
    uint32_t size;
};

uint32_t Find_BSFixedString_8(const PointerArray* arArray, const uint64_t* arValue, uint32_t aiStartIndex)
{
    const uint32_t size = arArray->size;
    uint32_t result = UINT32_MAX;

    for (; aiStartIndex < size && result == UINT32_MAX; ++aiStartIndex)
    {
        const uint64_t* items = (arArray->capacity & 0x80000000u)
            ? &arArray->storage.inlineItem
            : arArray->storage.heapItems;
        if (items[aiStartIndex] == *arValue)
            result = aiStartIndex;
    }

    return result;
}
}   // namespace ns_Find_BSFixedString_8

// @f4 0x14002c4c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ImportantEventData {
struct ProcedureEntry;

enum ProcedureVisitResult : uint32_t
{
    ContinueTraversal = 1
};

struct IAnimationEventDataForEachFunctor
{
    virtual ~IAnimationEventDataForEachFunctor();
    virtual ProcedureVisitResult Visit(ProcedureEntry* entry) = 0;
};

struct ProcedureEntries
{
    unsigned char* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    static const size_t entrySize = 0x28;

    unsigned char* At(uint32_t index) const
    {
        unsigned char* entry = 0;
        if (count)
            entry = entries + static_cast<size_t>(index) * entrySize;
        return entry;
    }
};

ProcedureVisitResult BSTArray_ForEach_ImportantEventData(const ProcedureEntries* procedures, IAnimationEventDataForEachFunctor* functor)
{
    unsigned char* current = procedures->At(0);
    unsigned char* end = procedures->At(procedures->count);
    ProcedureVisitResult result = ContinueTraversal;
    for (; current != end; current += ProcedureEntries::entrySize)
    {
        result = functor->Visit(reinterpret_cast<ProcedureEntry*>(current));
        if (result != ContinueTraversal)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ImportantEventData

// @f4 0x14002c540  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AnimationEventLookupSingleton {
bool BSTScatterTableKernel_GetAt_AnimationEventLookupSingleton(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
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
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationEventLookupSingleton

// @f4 0x14002c5c0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_AnimationDataCleanupEvent {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent[];

void* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(unsigned char* source, void* object);

void BSTSingletonSDM_InitSDM_AnimationDataCleanupEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent == NULL)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationDataCleanupEvent

// @f4 0x14002c5f0  bscore/bstsingleton.h:186
namespace ns_BSTSingletonSDM_InitSDM_AnimationDataSetupEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
void* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_AnimationDataSetupEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationDataSetupEvent

// @f4 0x14002c620  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationDataCleanupEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
void* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_AnimationDataCleanupEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationDataCleanupEvent

// @f4 0x14002c650  bscore/bstsingleton.h:111
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationDataSetupEvent {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
void* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_AnimationDataSetupEvent(void* aArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent == 0)
    {
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, aArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationDataSetupEvent

// @f4 0x14002c680  bscore/bstarrayalg.h:305
namespace ns_IsInArray_AnimationDataCleanupEvent_ArrayEqualFunctor {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataCleanupEvent>*, BSTEventSink<AnimationDataCleanupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataCleanupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataCleanupEvent* a, const BSTEventSinkAnimationDataCleanupEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_AnimationDataCleanupEvent_ArrayEqualFunctor(BSTEventSinkAnimationDataCleanupEventPtrArray& arArray, BSTEventSinkAnimationDataCleanupEvent*& arValue, BSTEventSinkAnimationDataCleanupEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkAnimationDataCleanupEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_AnimationDataCleanupEvent_ArrayEqualFunctor

// @f4 0x14002c6e0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_AnimationDataCleanupEvent(BSTEventSinkAnimationDataCleanupEventPtrArray& arArray, BSTEventSinkAnimationDataCleanupEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataCleanupEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_AnimationDataCleanupEvent

// @f4 0x14002c740  bscore/bstarrayalg.h:305
namespace ns_IsInArray_AnimationDataSetupEvent_ArrayEqualFunctor {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AnimationDataSetupEvent>*, BSTEventSink<AnimationDataSetupEvent>*>: tells whether two items are the same.
struct BSTEventSinkAnimationDataSetupEventEqualFunctor {
    bool operator()(const BSTEventSinkAnimationDataSetupEvent* a, const BSTEventSinkAnimationDataSetupEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_AnimationDataSetupEvent_ArrayEqualFunctor(BSTEventSinkAnimationDataSetupEventPtrArray& arArray, BSTEventSinkAnimationDataSetupEvent*& arValue, BSTEventSinkAnimationDataSetupEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkAnimationDataSetupEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_AnimationDataSetupEvent_ArrayEqualFunctor

// @f4 0x14002c7a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_AnimationDataSetupEvent {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_AnimationDataSetupEvent(BSTEventSinkAnimationDataSetupEventPtrArray& arArray, BSTEventSinkAnimationDataSetupEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAnimationDataSetupEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_AnimationDataSetupEvent

// @f4 0x14002c800  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSTGlobalEvent_KillSDMEvent_ArrayEqualFunctor {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTEventSink<BSTGlobalEvent::KillSDMEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor {
    bool operator()(const BSTEventSinkBSTGlobalEvent_KillSDMEvent* a, const BSTEventSinkBSTGlobalEvent_KillSDMEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BSTGlobalEvent_KillSDMEvent_ArrayEqualFunctor(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& arArray, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& arValue, BSTEventSinkBSTGlobalEvent_KillSDMEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTGlobalEvent_KillSDMEvent_ArrayEqualFunctor

// @f4 0x14002c860  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BSTGlobalEvent_KillSDMEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BSTGlobalEvent_KillSDMEvent(BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray& arArray, BSTEventSinkBSTGlobalEvent_KillSDMEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BSTGlobalEvent_KillSDMEvent

// @f4 0x14002c8c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSFixedString_8 {
// Pointer array that keeps a few entries inline before moving to the heap.  src: RTTI (BSTSmallArray)
struct SmallPointerArray {
    uint32_t capacityAndFlags; // high bit set while the entries are stored inline
    uint32_t pad04;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t size;
};

// Returns whether the array holds the given pointer.  src: reasoned name
bool IsInArray_BSFixedString_8(SmallPointerArray* arArray, void* const& arValue)
{
    int index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        void** entries = (arArray->capacityAndFlags & 0x80000000) ? arArray->localEntries : arArray->heapEntries;
        if (entries[i] == arValue)
            index = i;
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSFixedString_8

// @f4 0x14002c930  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSFixedString_BSTSmallArrayHeapAllocator_8_BSFixedString {
// Pointer array that keeps a few entries inline before moving to the heap.  src: RTTI (BSTSmallArray)
struct SmallPointerArray {
    uint32_t capacityAndFlags; // high bit set while the entries are stored inline
    uint32_t pad04;
    union {
        void** heapEntries;
        void* localEntries[1];
    };
    uint32_t size;
};

// Returns whether the array holds the given pointer.  src: reasoned name
bool IsInArray_BSFixedString_BSTSmallArrayHeapAllocator_8_BSFixedString(SmallPointerArray* arArray, void* const& arValue)
{
    int index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        void** entries = (arArray->capacityAndFlags & 0x80000000) ? arArray->localEntries : arArray->heapEntries;
        if (entries[i] == arValue)
            index = i;
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSFixedString_BSTSmallArrayHeapAllocator_8_BSFixedString

// @f4 0x14002c9a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BehaviorGraphSpecificData {
// Empties a scatter table: calls the given function on the key and value of every used entry, unlinks it and
// releases its key; when asked, also frees the entry array. The free count and index restart at the capacity.

typedef unsigned int uint32_t;

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* heap, int* state);                 // heap initialization
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);  // MemoryManager::Deallocate (src: CommonLibF4)

inline void FreeMemory(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, false);
}

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
void BSFixedString_dtor(void* key);  // releases an entry's key

class ScatterTable
{
public:
    struct Entry
    {
        unsigned char key[8];
        unsigned char value[8];
        Entry* next;
    };

    typedef void (*DestroyFunction)(void* key, void* value);

    void BSTScatterTableBase_KillTable_BSFixedString_BehaviorGraphSpecificData(DestroyFunction destroy, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x10];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_BSFixedString_BehaviorGraphSpecificData(DestroyFunction aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
                BSFixedString_dtor(entry->key);
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            FreeMemory(entries);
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BehaviorGraphSpecificData

// @f4 0x14002ca60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BehaviorGraphSpecificData_BSContainer {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSContainer_HashMapDeleter_operator_call_BehaviorGraphSpecificData(void*, void*, void*);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void*, void*);
extern void MemoryManager_Deallocate(void*, void*, int);

struct Elem {
    char pad[8];
    void* ptr;
    void* cb;
};

struct Self {
    uint32_t f0;
    uint32_t count;
    uint32_t f8;
    uint32_t fc;
    char pad[0x10];
    Elem* elems;
};

static void log_release(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
}

void BSTScatterTableBase_KillTable_BehaviorGraphSpecificData_BSContainer(Self* self, void* aFunctor, bool abFreeMemory)
{
    Elem* e = self->elems;
    if (e) {
        uint32_t n = self->count;
        if (n) {
            do {
                --n;
                if (e->cb) {
                    BSContainer_HashMapDeleter_operator_call_BehaviorGraphSpecificData(aFunctor, e, e->ptr);
                    e->cb = nullptr;
                    BSFixedString_dtor(e);
                }
                ++e;
            } while (n);
        }
        if (abFreeMemory) {
            log_release(self->elems);
            self->count = 0;
            self->elems = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t v = self->count;
    self->f8 = v;
    self->fc = v;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BehaviorGraphSpecificData_BSContainer

// @f4 0x14002cb40  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_AnimationDataCleanupEvent {
struct Singleton
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern Descriptor* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent[];

Singleton* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(void* source, void* descriptor);
void* BSTEventSource_AnimationDataCleanupEvent_RegisterSink(void* object, void* context);

void* BSTGlobalEvent_RegisterSink_AnimationDataCleanupEvent(void* apSink)
{
    Singleton* singleton = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if (singleton == NULL)
    {
        singleton = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->unknown010);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = singleton;
    }
    return BSTEventSource_AnimationDataCleanupEvent_RegisterSink(&singleton->unknown010, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_AnimationDataCleanupEvent

// @f4 0x14002cb90  bscore/BSTGlobalEvent.h:58
namespace ns_BSTGlobalEvent_RegisterSink_AnimationDataSetupEvent {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent[];
extern void* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern "C" void* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void* p, void* q);
extern "C" void BSTEventSource_AnimationDataSetupEvent_RegisterSink(void* p, void* q);

void BSTGlobalEvent_RegisterSink_AnimationDataSetupEvent(void* apSink)
{
    void* p = BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
    if (!p) {
        p = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, (char*)BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = p;
    }
    BSTEventSource_AnimationDataSetupEvent_RegisterSink((char*)p + 0x10, apSink);
}
}   // namespace ns_BSTGlobalEvent_RegisterSink_AnimationDataSetupEvent

// @f4 0x14002cbe0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BehaviorGraphSpecificData(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BehaviorGraphSpecificData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BehaviorGraphSpecificData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor

// @f4 0x14002cd50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableKernel {
struct EarlyFormTableTag {};

template <class Key, class Value, class Tag>
struct BSTScatterTable {
    void Grow();

    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

typedef BSTScatterTable<unsigned long long, unsigned long long, EarlyFormTableTag> FormTable;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(FormTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableKernel(FormTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        table->Grow();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableKernel

// @f4 0x14002ce60  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AnimationDataCleanupEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AnimationDataCleanupEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AnimationDataCleanupEvent

// @f4 0x14002ce80  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14002cea0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ImportantEventData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_ctor

// @f4 0x14002cfe0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton_2 {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

Object* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton_2(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown010);
    return object;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton_2

// @f4 0x14002d0b0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_AnimationDataCleanupEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_AnimationDataCleanupEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_AnimationDataCleanupEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14002d120  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_AnimationDataSetupEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_AnimationDataSetupEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_AnimationDataSetupEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x14002d210  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BehaviorGraphSpecificData {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BehaviorGraphSpecificData(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BehaviorGraphSpecificData

// @f4 0x14002d240  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BehaviorGraphSpecificData {
extern "C" void BSFixedString_ctor_2(void*, uint64_t, uint64_t, void*);

struct S {
    uint64_t f0, f8, f10;
};

void* BSTScatterTableEntry_ctor_BehaviorGraphSpecificData(void* self, void* apNext, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(self, (uint64_t)aKey, (uint64_t)aKey, aValue);
    ((S*)self)->f8 = (uint64_t)*aValue;
    ((S*)self)->f10 = (uint64_t)apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BehaviorGraphSpecificData

// @f4 0x14002d400  bscore/BSTSmallArray.inl:165
extern "C" void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(void* self);
void* BSTSmallArray_BSFixedString_1_ctor_AnimationEventLookupSingleton(void* self) { BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_AnimationEventLookupSingleton(self); return self; }

// @f4 0x14002d420  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSFixedString_1_ctor_AnimationEventLookupSingleton_2 {
struct S { uint32_t f0; char pad[0xc]; void* f10; };
extern "C" void BSTArrayBase_ctor(void* p);
S* BSTSmallArray_BSFixedString_1_ctor_AnimationEventLookupSingleton_2(S* self) { self->f0 = 0x80000000u; BSTArrayBase_ctor(&self->f10); return self; }
}   // namespace ns_BSTSmallArray_BSFixedString_1_ctor_AnimationEventLookupSingleton_2

// @f4 0x14002d5c0  shared/animation/AnimationEventLookupSingleton.cpp:41
namespace ns_BehaviorGraphSpecificData_ctor_AnimationEventLookupSingleton {

struct BehaviorGraphSpecificData
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    Extra extra;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
void BSFixedString_ctor_3(Extra* a, Extra* b);

static inline void swapUint32(uint32_t& a, uint32_t& b)
{
    uint32_t t = a;
    a = b;
    b = t;
}

static inline void swapPointer(void*& a, void*& b)
{
    void* t = a;
    a = b;
    b = t;
}

BehaviorGraphSpecificData* BehaviorGraphSpecificData_ctor_AnimationEventLookupSingleton(BehaviorGraphSpecificData* first, BehaviorGraphSpecificData* amRhs)
{
    BSTArrayHeapAllocator_ctor(&first->allocator);
    BSTArrayBase_ctor(&first->count);
    BSFixedString_ctor_3(&first->extra, &amRhs->extra);

    swapUint32(amRhs->count.size, first->count.size);
    swapUint32(amRhs->allocator.capacity, first->allocator.capacity);
    swapPointer(amRhs->allocator.data, first->allocator.data);

    return first;
}
}   // namespace ns_BehaviorGraphSpecificData_ctor_AnimationEventLookupSingleton

// @f4 0x14002d630  shared/animation/AnimationEventLookupSingleton.cpp:34
namespace ns_BehaviorGraphSpecificData_ctor_AnimationEventLookupSingleton_2 {
struct BehaviorGraphSpecificData { char pad[0x10]; void* f10; void* f18; };
extern "C" void BSTArrayHeapAllocator_ctor(void*);
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSFixedString_ctor(void*);
BehaviorGraphSpecificData* BehaviorGraphSpecificData_ctor_AnimationEventLookupSingleton_2(BehaviorGraphSpecificData* self) { BSTArrayHeapAllocator_ctor(self); BSTArrayBase_ctor(&self->f10); BSFixedString_ctor(&self->f18); return self; }
}   // namespace ns_BehaviorGraphSpecificData_ctor_AnimationEventLookupSingleton_2

// @f4 0x14002d670  bsresource/BSResourceID.h:104
namespace ns_BSResource_ID_ctor_uint {
void BSResource_FileID_ctor_uint(void*, uint32_t, uint32_t);

void* BSResource_ID_ctor_uint(void* self, uint32_t auiDir, uint32_t auiFile, uint32_t auiExt)
{
    BSResource_FileID_ctor_uint(self, auiFile, auiExt);
    *(uint32_t*)((char*)self + 8) = auiDir;
    return self;
}
}   // namespace ns_BSResource_ID_ctor_uint

// @f4 0x14002d6b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_AnimationDataCleanupEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_dtor_AnimationDataCleanupEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_AnimationDataCleanupEvent

// @f4 0x14002d6f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAnimationDataSetupEventPtrArray::BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14002d730  bscore/BSTArray.inl:155
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_dtor {
void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

void BSTArray_ImportantEventData_BSTArrayHeapAllocator_dtor(S* self)
{
    if (self->data) {
        BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(self, 0, self->size);
        self->Deallocate();
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_dtor

// @f4 0x14002d770  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_dtor {
extern "C" {
void BSFixedString_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct Elem {
    uint8_t bytes[8];
};

struct SmallArr {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[8];
    };
    uint32_t size;

    void* Data() { return local ? inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void SmallArr::Clear() {
    if (Data()) {
        uint32_t n = size;
        Elem* p = (Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            BSFixedString_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x14002d870
namespace ns_BSTEventSource_AnimationDataCleanupEvent_dtor {
struct AnimationDataCleanupEventSink;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct AnimationDataCleanupEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<AnimationDataCleanupEvent>
struct AnimationDataCleanupEventSource {
    BSSpinLock lock;
    AnimationDataCleanupEventSinkPtrArray sinks;
    AnimationDataCleanupEventSinkPtrArray pendingRegisters;
    AnimationDataCleanupEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_AnimationDataCleanupEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AnimationDataCleanupEventSource::BSTEventSource_AnimationDataCleanupEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_AnimationDataCleanupEvent_dtor

// @f4 0x14002d910
namespace ns_BSTEventSource_AnimationDataSetupEvent_dtor {
struct AnimationDataSetupEventSink;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct AnimationDataSetupEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<AnimationDataSetupEvent>
struct AnimationDataSetupEventSource {
    BSSpinLock lock;
    AnimationDataSetupEventSinkPtrArray sinks;
    AnimationDataSetupEventSinkPtrArray pendingRegisters;
    AnimationDataSetupEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_AnimationDataSetupEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AnimationDataSetupEventSource::BSTEventSource_AnimationDataSetupEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_AnimationDataSetupEvent_dtor

// @f4 0x14002d9e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BehaviorGraphSpecificData {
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

void BSTScatterTableKernel_NoOpFunctor_BehaviorGraphSpecificData(TableEntry* entry, void** value);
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
void BSTScatterTableBase_dtor_BehaviorGraphSpecificData(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BehaviorGraphSpecificData(entry, &entry->value);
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
}   // namespace ns_BSTScatterTableBase_dtor_BehaviorGraphSpecificData

// @f4 0x14002dba0
namespace ns_BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
void BSTEventSource_AnimationDataCleanupEvent_dtor(void*);

namespace BSTGlobalEvent { struct KillSDMEvent {}; }

typedef BSTEventSink<BSTGlobalEvent::KillSDMEvent> Sink;

void BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_dtor(Sink* self)
{
    BSTEventSource_AnimationDataCleanupEvent_dtor((char*)self + 0x10);
    self->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink();
    BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_dtor

// @f4 0x14002dbd0
namespace ns_BSTGlobalEvent_EventSource_AnimationDataSetupEvent_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
void BSTEventSource_AnimationDataSetupEvent_dtor(void*);

namespace BSTGlobalEvent { struct KillSDMEvent {}; }

typedef BSTEventSink<BSTGlobalEvent::KillSDMEvent> Sink;

void BSTGlobalEvent_EventSource_AnimationDataSetupEvent_dtor(Sink* self)
{
    BSTEventSource_AnimationDataSetupEvent_dtor((char*)self + 0x10);
    self->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::BSTEventSink();
    BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = 0;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AnimationDataSetupEvent_dtor

// @f4 0x14002dc00
namespace ns_BehaviorGraphSpecificData_dtor {
void BSFixedString_dtor(void*);
void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct BehaviorGraphSpecificData : BSTArrayHeapAllocator {
    uint32_t EventDataA_iSize;
};

void BehaviorGraphSpecificData_dtor(BehaviorGraphSpecificData* self)
{
    BSFixedString_dtor((char*)self + 0x18);
    if (self->data) {
        BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(self, 0, self->EventDataA_iSize);
        self->Deallocate();
        self->EventDataA_iSize = 0;
    }
    BSTArrayBase_dtor(&self->EventDataA_iSize);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BehaviorGraphSpecificData_dtor

// @f4 0x14002dc50
namespace ns_ImportantEventData_dtor {
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_dtor(void*);
void BSFixedString_dtor(void*);

void ImportantEventData_dtor(char* self)
{
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_dtor(self + 8);
    BSFixedString_dtor(self);
}
}   // namespace ns_ImportantEventData_dtor

// @f4 0x14002dd90  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BehaviorGraphSpecificData {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(void*);
void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct S : BSTArrayHeapAllocator {
    uint32_t size;
};

int BSContainer_HashMapDeleter_operator_call_BehaviorGraphSpecificData(void*, void*, S* apItem)
{
    if (apItem) {
        BSFixedString_dtor((char*)apItem + 0x18);
        if (apItem->data) {
            BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(apItem, 0, apItem->size);
            apItem->Deallocate();
            apItem->size = 0;
        }
        BSTArrayBase_dtor(&apItem->size);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return true;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BehaviorGraphSpecificData

// @f4 0x14002de40
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_8 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_8(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_8

// @f4 0x14002de90
namespace ns_BSTEventSink_AnimationDataCleanupEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_AnimationDataCleanupEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_AnimationDataCleanupEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_AnimationDataCleanupEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_AnimationDataCleanupEvent_scalar_deleting_dtor

// @f4 0x14002dee0
namespace ns_BSTEventSink_AnimationDataSetupEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_AnimationDataSetupEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_AnimationDataSetupEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_AnimationDataSetupEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_AnimationDataSetupEvent_scalar_deleting_dtor

// @f4 0x14002df30
namespace ns_BSTEventSink_BSTGlobalEvent_KillSDMEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSTGlobalEvent_KillSDMEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSTGlobalEvent_KillSDMEvent_scalar_deleting_dtor

// @f4 0x14002df80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BehaviorGraphSpecificData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BehaviorGraphSpecificData(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BehaviorGraphSpecificData

// @f4 0x14002dfe0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_AnimationDataCleanupEvent {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;

struct LocalEventSource {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    LocalEventSource* BSTGlobalEvent_EventSource_scalar_deleting_dtor_AnimationDataCleanupEvent(uint32_t flags);
};
// BSTEventSource destructor.
void BSTEventSource_AnimationDataCleanupEvent_dtor(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
LocalEventSource* LocalEventSource::BSTGlobalEvent_EventSource_scalar_deleting_dtor_AnimationDataCleanupEvent(uint32_t flags)
{
    BSTEventSource_AnimationDataCleanupEvent_dtor(source);
    vftable = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_AnimationDataCleanupEvent

// @f4 0x14002e050
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;

void BSTEventSource_AnimationDataSetupEvent_dtor(void* registration);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_scalar_deleting_dtor(EventSinkObject* object, uint32_t flags)
{
    BSTEventSource_AnimationDataSetupEvent_dtor(&object->registration);
    object->vtable = &BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14002e0c0
namespace ns_BSFixedString_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedString_dtor(void* object);

void* BSFixedString_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSFixedString_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSFixedString_scalar_deleting_dtor

// @f4 0x14002e120
namespace ns_BehaviorGraphSpecificData_scalar_deleting_dtor {
struct ArrayOwner {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint32_t padding;
    BSSpinLock lock;
};

extern "C" {
void BSFixedString_dtor(BSSpinLock* lock);
void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
}

// src: scalar deleting destructor for the array owner.
ArrayOwner* DestroyArrayOwner(ArrayOwner* self, uint32_t flags)
{
    BSFixedString_dtor(&self->lock);
    if (self->allocator.data) {
        BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(&self->allocator, 0, self->array.size);
        self->allocator.Deallocate();
        self->array.size = 0;
    }
    BSTArrayBase_dtor(&self->array);
    BSTArrayHeapAllocator_dtor(&self->allocator);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BehaviorGraphSpecificData_scalar_deleting_dtor

// @f4 0x14002e1b0
namespace ns_BehaviorGraphSpecificDataLookupSingleton_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BehaviorGraphSpecificDataLookupSingleton_dtor(void* object);

void* BehaviorGraphSpecificDataLookupSingleton_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BehaviorGraphSpecificDataLookupSingleton_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BehaviorGraphSpecificDataLookupSingleton_scalar_deleting_dtor

// @f4 0x14002e210
#pragma push_macro("IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED")
namespace ns_IAnimationEventDataForEachFunctor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED
#define IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED
class IAnimationEventDataForEachFunctor {
public:
    virtual ~IAnimationEventDataForEachFunctor() {}
};
#endif

IAnimationEventDataForEachFunctor* IAnimationEventDataForEachFunctor_scalar_deleting_dtor(IAnimationEventDataForEachFunctor* object, unsigned int flags)
{
    object->IAnimationEventDataForEachFunctor::~IAnimationEventDataForEachFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_IAnimationEventDataForEachFunctor_scalar_deleting_dtor
#pragma pop_macro("IAnimationEventDataForEachFunctor_DESTRUCTOR_DECLARED")

// @f4 0x14002e260
namespace ns_ImportantEventData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_dtor(void*, int);
void BSFixedString_dtor(void*);

void* ImportantEventData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_dtor((char*)apArg1 + 8, apArg2);
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_ImportantEventData_scalar_deleting_dtor

// @f4 0x14002e2d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_AnimationDataCleanupEvent(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_AnimationDataCleanupEvent(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_AnimationDataCleanupEvent

// @f4 0x14002e330  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataSetupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataSetupEventPtrArray::BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataSetupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataSetupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataSetupEvent**>(data)[index]) BSTEventSinkAnimationDataSetupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_AnimationDataSetupEvent_BSTArrayHeapAllocator_Add

// @f4 0x14002e390  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTGlobalEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTGlobalEvent(BSTEventSinkBSTGlobalEvent_KillSDMEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::BSTArray_Add_BSTGlobalEvent(BSTEventSinkBSTGlobalEvent_KillSDMEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSTGlobalEvent_KillSDMEvent**>(data)[index]) BSTEventSinkBSTGlobalEvent_KillSDMEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTGlobalEvent

// @f4 0x14002e480  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationDataCleanupEvent

// @f4 0x14002e4c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationDataSetupEvent {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAnimationDataSetupEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAnimationDataSetupEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationDataSetupEvent

// @f4 0x14002e500  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTGlobalEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSTGlobalEvent

// @f4 0x14002e540  bscore/BSTArray.inl:731
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_AddUninitialized {
struct ImportantEventData;  // ImportantEventData

// BSTArray<ImportantEventData, BSTArrayHeapAllocator>
struct ImportantEventDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ImportantEventDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(ImportantEventData) */);
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14002e580  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_AddUninitialized {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x14002e5c0  bscore/BSTArray.h:838
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Allocate(Obj* self, int auiSize, int auiElemSize) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, auiSize, auiElemSize, 8); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Allocate

// @f4 0x14002e5d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BehaviorGraphSpecificData {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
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

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>>
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BehaviorGraphSpecificData(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BehaviorGraphSpecificData(uint32_t auiCount)
{
    return GetMemoryManager().Allocate(auiCount * sizeof(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BehaviorGraphSpecificData

// @f4 0x14002e650  bscore/bsstring.h:350
namespace ns_BSstrempty {
// True when the string is missing or empty.
bool BSstrempty(const char* apString)
{
    if (apString == NULL || *apString == 0) {
        return true;
    }
    return false;
}
}   // namespace ns_BSstrempty

// @f4 0x14002e660  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationDataCleanupEvent {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_AnimationDataCleanupEvent(BGSKeywordPtrArray* array, bool abFreeMemory)
{
    if (array->data) {
        if (abFreeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationDataCleanupEvent

// @f4 0x14002e690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationDataSetupEvent {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAnimationDataSetupEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationDataSetupEvent

// @f4 0x14002e6c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_Clear {
extern "C" void BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(void*, uint32_t, uint32_t);
struct S { void* data; char pad[8]; uint32_t count; };
void BSTArray_ImportantEventData_BSTArrayHeapAllocator_Clear(S* self, bool abFreeMemory)
{
    if (self->data) {
        BSTArray_ImportantEventData_BSTArrayHeapAllocator_DestructItems(self, 0, self->count);
        if (abFreeMemory)
            ((BSTArrayHeapAllocator*)self)->Deallocate();
        self->count = 0;
    }
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_Clear

// @f4 0x14002e700  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Clear {
extern "C" void BSFixedString_dtor(void*);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
struct S { uint32_t flags; char pad[4]; void* data; uint32_t count; };
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Clear(S* self, bool abFreeMemory)
{
    uint32_t sign = self->flags >> 31;
    void** f = (void**)((uint8_t*)self + 8);
    void* data = sign ? f : *f;
    if (!data)
        return;
    uint32_t n = self->count;
    void* p = sign ? f : *f;
    if (n) {
        uint64_t cnt = n;
        while (cnt) {
            BSFixedString_dtor(p);
            p = (uint8_t*)p + 8;
            --cnt;
        }
    }
    if (abFreeMemory)
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    self->count = 0;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x14002e780  bsresource/bsresourcestreambase.h:128
namespace ns_BSResource_StreamBase_Close {
// Reasoned: atomically clears flags 1-3 (0x0c) and notifies (virtual at 0x10).
class StreamBase
{
public:
    virtual void Unk000();
    virtual void DoOpen();
    virtual void Changed(); // 0x10

    void BSResource_StreamBase_Close();

    uint32_t      uiTotalSize;
    volatile long flags; // 0x0c
};

void StreamBase::BSResource_StreamBase_Close()
{
    long old;
    do
    {
        old = flags;
    } while (_InterlockedCompareExchange(&flags, old & ~0xe, old) != old);
    Changed();
}
}   // namespace ns_BSResource_StreamBase_Close

// @f4 0x14002e7b0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BehaviorGraphSpecificData {
struct ReferenceObject;
struct TaskContext;

struct BSFixedString
{
    ReferenceObject* pData;
};

struct ReferenceTask
{
    BSFixedString target;
    ReferenceObject* source;
    TaskContext* context;
};

BSFixedString* BSFixedString_ctor_2(BSFixedString* destination, const BSFixedString* source);

void BSTScatterTableKernel_ConstructEntry_BehaviorGraphSpecificData(ReferenceTask* apEntry, TaskContext* apNext,
                   const BSFixedString& aKey, const BSFixedString& aValue)
{
    if (apEntry)
    {
        BSFixedString_ctor_2(&apEntry->target, &aKey);
        apEntry->source = aValue.pData;
        apEntry->context = apNext;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BehaviorGraphSpecificData

// @f4 0x14002e810  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Deallocate

// @f4 0x14002e820  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BehaviorGraphSpecificData {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BehaviorGraphSpecificData(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BehaviorGraphSpecificData

// @f4 0x14002e9c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems {
void BSFixedString_dtor(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSFixedString_dtor(current);
        ++current;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_DestructItems

// @f4 0x14002ea20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationEventLookupSingleton_2 {
struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

HashNode* BSTScatterTableKernel_GetAt_AnimationEventLookupSingleton_2(HashTable* table, HashNode* apTable, uint32_t aHashValue, KeyReference* aKey)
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
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationEventLookupSingleton_2

// @f4 0x14002ea80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BehaviorGraphSpecificData {
// Looks a 64-bit key up in a scatter table; when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// A BSTScatterTable (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl_BehaviorGraphSpecificData(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_BehaviorGraphSpecificData(const uint64_t& aKey, uint64_t& aValue) const
{
    uint32_t hash = HashKey(aKey);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BehaviorGraphSpecificData

// @f4 0x14002eb40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData {
// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::BehaviorGraphSpecificData*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values `anonymous_namespace'::BehaviorGraphSpecificData*: the counts of a hash table.
struct BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntryKernel::BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData(BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* apTable)
{
    BSFixedStringAnonymous_namespace_BehaviorGraphSpecificDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!apTable[freeIndex].next) {
                entry = &apTable[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData

// @f4 0x14002ec00  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BehaviorGraphSpecificDataLookupSingleton {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphSpecificDataLookupSingleton[];
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
void* BehaviorGraphSpecificDataLookupSingleton_ctor(void*);

void BSTSingletonSDM_InitSDM_BehaviorGraphSpecificDataLookupSingleton()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton = BehaviorGraphSpecificDataLookupSingleton_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphSpecificDataLookupSingleton);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BehaviorGraphSpecificDataLookupSingleton

// @f4 0x14002ec30  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BehaviorGraphSpecificDataLookupSingleton {
extern void* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphSpecificDataLookupSingleton;
extern "C" void* BehaviorGraphSpecificDataLookupSingleton_ctor(void*);
void BSTSingletonSDMBase_InitSDM_BehaviorGraphSpecificDataLookupSingleton()
{
    if (!BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton)
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton = BehaviorGraphSpecificDataLookupSingleton_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_BehaviorGraphSpecificDataLookupSingleton);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BehaviorGraphSpecificDataLookupSingleton

// @f4 0x14002ec60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_InitialReserve {
template<unsigned N> class BSTSmallArrayHeapAllocator {};
extern "C" void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);
struct S { char pad[0x10]; BSTArrayBase arr; };
void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_InitialReserve(S* self, uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > f((BSTSmallArrayHeapAllocator<8>*)self);
    BSTArrayBase_InitialReserve(&self->arr, &f, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_InitialReserve

// @f4 0x14002ecc0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationDataCleanupEvent {
struct I { virtual void fn(uint32_t) {} };
extern I* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
void BSTSingletonSDM_KillSDM_AnimationDataCleanupEvent()
{
    I* p = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if (p) {
        p->fn(0);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationDataCleanupEvent

// @f4 0x14002ecf0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationDataSetupEvent {
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataSetupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataSetupEvent* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAnimationDataSetupEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataSetupEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global->~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationDataSetupEvent

// @f4 0x14002ed20  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BehaviorGraphSpecificDataLookupSingleton {
// `anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton: the singleton object (destroyed through its virtual destructor).
class BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~BehaviorGraphSpecificDataLookupSingleton();
};

extern BehaviorGraphSpecificDataLookupSingleton* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global->~BehaviorGraphSpecificDataLookupSingleton();
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BehaviorGraphSpecificDataLookupSingleton

// @f4 0x14002ed50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationDataCleanupEvent {
// BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataCleanupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataCleanupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataCleanupEvent* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataCleanupEvent>>>>
struct BSTGlobalEvent_EventSourceAnimationDataCleanupEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataCleanupEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent_global->~BSTGlobalEvent_EventSourceAnimationDataCleanupEvent();
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationDataCleanupEvent

// @f4 0x14002ed80  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationDataSetupEvent {
// BSTGlobalEvent::EventSource<AnimationDataSetupEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAnimationDataSetupEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
};

extern BSTGlobalEvent_EventSourceAnimationDataSetupEvent* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AnimationDataSetupEvent>>>>
struct BSTGlobalEvent_EventSourceAnimationDataSetupEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAnimationDataSetupEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global->~BSTGlobalEvent_EventSourceAnimationDataSetupEvent();
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationDataSetupEvent

// @f4 0x14002edb0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BehaviorGraphSpecificDataLookupSingleton {
// `anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton: the singleton object (destroyed through its virtual destructor).
class BehaviorGraphSpecificDataLookupSingleton {
public:
    virtual ~BehaviorGraphSpecificDataLookupSingleton();
};

extern BehaviorGraphSpecificDataLookupSingleton* BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::BehaviorGraphSpecificDataLookupSingleton>>>
struct Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_BehaviorGraphSpecificDataLookupSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global) {
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global->~BehaviorGraphSpecificDataLookupSingleton();
        BSTSingletonSDMBase_pinstanceS_BehaviorGraphSpecificDataLookupSingleton_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BehaviorGraphSpecificDataLookupSingleton

// @f4 0x14002ede0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAnimationDataCleanupEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
}
}   // namespace ns_BSTArray_MoveItems_AnimationDataCleanupEvent

// @f4 0x14002ee10  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_AnimationDataSetupEvent {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAnimationDataSetupEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkAnimationDataSetupEvent*));
}
}   // namespace ns_BSTArray_MoveItems_AnimationDataSetupEvent

// @f4 0x14002ee40  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSTGlobalEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BSTGlobalEvent

// @f4 0x14002ee70  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BehaviorGraphSpecificData()
{
}

// @f4 0x14002ee80  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ProcessEvent {
struct GlobalService
{
    virtual void unknown000(bool releaseMemory) = 0;
};

extern GlobalService* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;

void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(void* source, void* destination);

int BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ProcessEvent(void* destination, void* arEvent, void* apEventSource)
{
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(apEventSource, destination);
    GlobalService* service = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
    if (service != NULL)
    {
        service->unknown000(false);
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = NULL;
    }
    return Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ProcessEvent

// @f4 0x14002eec0  bscore/BSTGlobalEvent.h:123
namespace ns_BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};



struct AnimationDataSetupEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<AnimationDataSetupEvent >* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<AnimationDataSetupEvent >::ProcessEvent(KillSDMEvent& arEvent,
                                                                     BSTEventSource<KillSDMEvent>* apEventSource)
{
    apEventSource->BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global) {
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global->~EventSource();
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent_global = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ProcessEvent

// @f4 0x14002f100  bscore/BSTArray.h:844
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Reallocate {
void BSTSmallArrayHeapAllocatorCore_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

struct S { char pad[8]; void* p; };

void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Reallocate(S* self, uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(self->p, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 8);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_Reallocate

// @f4 0x14002f130  bscore/BSTSmallArray.inl:50
namespace ns_BSTSmallArrayHeapAllocator_8_Reallocate {
void BSTSmallArrayHeapAllocatorCore_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

void BSTSmallArrayHeapAllocator_8_Reallocate(void* self, uint32_t auiMinNewSizeInItems, uint32_t auiFrontCopyCount, uint32_t auiShiftCount, uint32_t auiBackCopyCount, uint32_t auiElemSize)
{
    BSTSmallArrayHeapAllocatorCore_Reallocate(self, auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize, 8);
}
}   // namespace ns_BSTSmallArrayHeapAllocator_8_Reallocate

// @f4 0x14002f160  bscore/bstevent.h:131
namespace ns_BSTEventSource_AnimationDataCleanupEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AnimationDataCleanupEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AnimationDataCleanupEvent_RegisterSink

// @f4 0x14002f310  bscore/bstevent.h:131
namespace ns_BSTEventSource_AnimationDataSetupEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AnimationDataSetupEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AnimationDataSetupEvent_RegisterSink

// @f4 0x14002f4c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(EventSinkLists* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink

// @f4 0x14002f670  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BehaviorGraphSpecificData {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct EarlyFormTableTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, EarlyFormTableTag> EarlyFormScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator(
    EarlyFormScatterTable* table,
    EarlyFormScatterTable::Entry* entries,
    uint32_t hash,
    EarlyFormScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, EarlyFormTableTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, EarlyFormTableTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BehaviorGraphSpecificData

// @f4 0x14002f790  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_AnimationDataCleanupEvent {
struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_AnimationDataCleanupEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_RemoveFast_AnimationDataCleanupEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_AnimationDataCleanupEvent

// @f4 0x14002f7f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_AnimationDataSetupEvent {
struct BSTEventSinkAnimationDataSetupEvent;  // BSTEventSink<AnimationDataSetupEvent>

// BSTArray<BSTEventSink<AnimationDataSetupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataSetupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_AnimationDataSetupEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAnimationDataSetupEventPtrArray::BSTArray_RemoveFast_AnimationDataSetupEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkAnimationDataSetupEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_AnimationDataSetupEvent

// @f4 0x14002f850  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTGlobalEvent {
struct BSTEventSinkBSTGlobalEvent_KillSDMEvent;  // BSTEventSink<BSTGlobalEvent::KillSDMEvent>

// BSTArray<BSTEventSink<BSTGlobalEvent::KillSDMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BSTGlobalEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBSTGlobalEvent_KillSDMEventPtrArray::BSTArray_RemoveFast_BSTGlobalEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkBSTGlobalEvent_KillSDMEvent*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTGlobalEvent

// @f4 0x14002f8b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_SetAllocSize {
struct ImportantEventData;  // ImportantEventData
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<ImportantEventData, BSTArrayHeapAllocator>
struct ImportantEventDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void ImportantEventDataArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 40  /* sizeof(ImportantEventData) */);
}
}   // namespace ns_BSTArray_ImportantEventData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14002f900  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BehaviorGraphSpecificData(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator

// @f4 0x14002fa50  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BehaviorGraphSpecificData();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator(const uint64_t& aKey, const uint64_t& aValue)
{
    uint32_t hash = HashKey(aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_BehaviorGraphSpecificData_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, functor))
        BSTScatterTableBase_Rehash_BehaviorGraphSpecificData();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BehaviorGraphSpecificData_BSTScatterTableHeapAllocator

// @f4 0x14002fb40  bscore/bstevent.h:166
namespace ns_BSTEventSource_AnimationDataCleanupEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_AnimationDataCleanupEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_AnimationDataCleanupEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AnimationDataCleanupEvent_UnregisterSink

// @f4 0x14002fce0  bscore/bstevent.h:166
namespace ns_BSTEventSource_AnimationDataSetupEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_AnimationDataSetupEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_AnimationDataSetupEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AnimationDataSetupEvent_UnregisterSink

// @f4 0x14002fe80  bscore/bstevent.h:166
namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_BSTGlobalEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BSTGlobalEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSTGlobalEvent_KillSDMEvent_UnregisterSink

// @f4 0x1429a2240  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton

// @f4 0x1429a2250  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationEventLookupSingleton {
extern unsigned char EmptyIdentifierSC_AnimationEventLookupSingleton[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationEventLookupSingleton()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationEventLookupSingleton, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationEventLookupSingleton

// @f4 0x142b524e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationEventLookupSingleton
