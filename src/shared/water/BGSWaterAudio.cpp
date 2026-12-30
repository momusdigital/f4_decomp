// Functions of shared/water/BGSWaterAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include <cstdint>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "shared/BSISoundCategory.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTableEntry.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "shared/BSTArrayIterator.h"
#include "Setting.h"
#include "BSSoundHandle.h"
#include "types/BGSWaterAudio.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/BSContainer.h"

// @f4 0x1407d3150  shared/water/BGSWaterAudio.cpp:115
namespace ns_BGSWaterAudio_ctor {
struct TerrainManager;

// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndStorage;
};

typedef BSTSmallArrayHeapAllocator<108> EntryStorage;
typedef BSTArrayAllocatorFunctor<EntryStorage> EntryAllocator;

extern __declspec(thread) int32_t etMemContextS;
extern TerrainManager* BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
extern EntryStorage WaterPointsA;
extern uint32_t WaterPointsA_iSize;
extern uint32_t uiWaterAudioSamplePointsToUse_uValue_str;
extern uint32_t uiWaterAudioAxisSamplePoints_uValue_str;
extern bool bExtWaterAudEnabled;

bool BSTArrayBase_SetAllocSize(uint32_t* count, EntryAllocator* allocator, uint32_t capacity,
                   uint32_t minimumCapacity, uint32_t elementSize);

// Puts the per-thread allocation context back when the block ends.
struct AllocationContextScope {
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

// Opens the terrain entry table for a new manager and reports whether it was rebuilt.
TerrainManager* BGSWaterAudio_ctor(TerrainManager* manager)
{
    BSTSingletonSDMBase_pinstanceS_BGSWaterAudio = manager;
    AllocationContextScope scope;
    scope.Enter(0x2f);

    EntryAllocator allocator(&WaterPointsA);
    BSTArrayBase_SetAllocSize(&WaterPointsA_iSize, &allocator, WaterPointsA.capacityAndStorage & 0x7fffffffu,
                  uiWaterAudioSamplePointsToUse_uValue_str + 1, 12);

    if (uiWaterAudioSamplePointsToUse_uValue_str > 0)
    {
        bExtWaterAudEnabled = true;
        if (uiWaterAudioAxisSamplePoints_uValue_str > 0)
        {
            scope.Leave();
            return manager;
        }
    }
    bExtWaterAudEnabled = false;
    scope.Leave();
    return manager;
}
}   // namespace ns_BGSWaterAudio_ctor

// @f4 0x1407d3ef0  shared/water/BGSWaterAudio.cpp:143
namespace ns_BGSWaterAudio_IsSoundNode {
extern "C" void* SoundNodeNameC;

struct NiNode
{
    uint8_t unk00[0x10];
    void* m_kName;
    uint8_t unk18[0x132 - 0x18];
    uint16_t m_kChildren_m_usSize;
};

extern "C" bool BGSWaterAudio_IsSoundNode(const BGSWaterAudio* unused, NiNode* apNode)
{
    if (apNode != nullptr)
    {
        if (apNode->m_kName == SoundNodeNameC)
        {
            if (apNode->m_kChildren_m_usSize > 0)
            {
                return true;
            }
        }
    }

    return false;
}
}   // namespace ns_BGSWaterAudio_IsSoundNode

// @f4 0x1407d4080  shared/water/BGSWaterAudio.cpp:103
extern float fWaterAudioFadeOutSeconds_uValue_str;
extern unsigned char hAWSound[];
extern unsigned char hAWSound2D[];

uint8_t BSSoundHandle_IsPlaying(void*);
void BSSoundHandle_FadeOutAndRelease(void*, uint32_t);
uint16_t BSAudioUtil_ClampFadeTimeSeconds(float);

void EndSoundsIfPlaying()
{
    if (BSSoundHandle_IsPlaying(hAWSound) != 0) {
        BSSoundHandle_FadeOutAndRelease(hAWSound, BSAudioUtil_ClampFadeTimeSeconds(fWaterAudioFadeOutSeconds_uValue_str));
    }
    if (BSSoundHandle_IsPlaying(hAWSound2D) != 0) {
        BSSoundHandle_FadeOutAndRelease(hAWSound2D, BSAudioUtil_ClampFadeTimeSeconds(fWaterAudioFadeOutSeconds_uValue_str));
    }
}

// @f4 0x1407d41f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSWaterAudio_lambda_2b96fc87_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSWaterAudio_lambda_2b96fc87_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSWaterAudio_lambda_2b96fc87_operator_call

// @f4 0x1407d4270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSWaterAudio_lambda_6620fe2d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSWaterAudio_lambda_6620fe2d_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSWaterAudio_lambda_6620fe2d_operator_call

// @f4 0x1407d4300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterAudio_lambda_210f967b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSWaterAudio_lambda_210f967b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSWaterAudio_lambda_210f967b_operator_call

// @f4 0x1407d4320  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterAudio_lambda_210f967b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSWaterAudio_lambda_210f967b_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSWaterAudio_lambda_210f967b_helper_func_cdecl

// @f4 0x1407d43b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterAudio_lambda_7c36c164_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSWaterAudio_lambda_7c36c164_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSWaterAudio_lambda_7c36c164_operator_call

// @f4 0x1407d4400  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSWaterAudio_lambda_7c36c164_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSWaterAudio_lambda_7c36c164_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSWaterAudio_lambda_7c36c164_helper_func_cdecl

// @f4 0x1407d4480  bscore/BSTArray.h:614
struct SamplePoint {
    float x, y, z;
    float squaredDistance(const SamplePoint& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return dx * dx + dy * dy + dz * dz;
    }
    void add(const SamplePoint& other) {
        x += other.x;
        y += other.y;
        z += other.z;
    }
};

struct SampleArray;
struct SampleIterator {
    SampleIterator(SampleArray& points, bool atEnd);
    SamplePoint* point;
    SampleIterator(const SampleIterator& other) : point(other.point) {}
    ~SampleIterator() {}
    bool operator!=(const SampleIterator& other) const { return point != other.point; }
};

struct SampleArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union { SamplePoint* heap; SamplePoint stored[9]; };
    BSTArrayBase count;
    SamplePoint* data() { return local ? stored : heap; }
    SampleIterator BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_RemoveFast(SampleIterator);  // Erase by moving the last point into the gap.
};

inline SampleIterator::SampleIterator(SampleArray& points, bool atEnd) {
    point = points.count.size == 0 ? 0 : points.data() + (atEnd ? points.count.size : 0);
}

enum VisitAction { Stop, Continue };

struct SampleStats {
    const SamplePoint& origin;
    float& maxDistance;
    SamplePoint*& farthest;
    SamplePoint& sum;
    const float& cutoff;
    VisitAction operator()(SamplePoint& point, bool& remove) const {
        const float distance = origin.squaredDistance(point);
        if (distance > maxDistance) {
            maxDistance = distance;
            farthest = &point;
        }
        sum.add(point);
        remove = distance > cutoff;
        return Continue;
    }
};

void BSTArray_ConditionalRemove_lambda_65388e11(SampleArray& points, SampleStats& visitor, bool unordered) {
    VisitAction action = Continue;
    SampleIterator it(points, false);
    while (it != SampleIterator(points, true) && action == Continue) {
        bool remove;
        action = visitor(*it.point, remove);
        if (remove) {
            if (unordered) {
                it = points.BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_RemoveFast(it);
            } else {
                unsigned index = static_cast<unsigned>(it.point - (points.local ? points.stored : points.heap));
                if (points.count.size == 1) {
                    if ((points.local ? points.stored : points.heap)) points.count.size = 0;
                } else {
                    unsigned remaining = points.count.size - index - 1;
                    points.count.MoveItems((points.local ? points.stored : points.heap), index, index + 1, remaining, sizeof(SamplePoint));
                    --points.count.size;
                }
                it.point = !points.count.size ? 0 : (points.local ? points.stored : points.heap) + index;
            }
        } else {
            ++it.point;
        }
    }
}

// @f4 0x1407d4850  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle {

bool BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, const uint64_t& arKey)
{
    bool removed = false;
    if (apTable)
    {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next)
        {
            const uint64_t lookupKey = arKey;
            HashEntry* previous = nullptr;
            do
            {
                if (entry->key == lookupKey)
                {
                    removed = true;
                    HashEntry* next = entry->next;
                    HashEntry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                        {
                            previous->next = chainEnd;
                        }
                        entry->next = nullptr;
                    }
                    else
                    {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(HashEntry), next, sizeof(HashEntry));
                        next->next = nullptr;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            }
            while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle

// @f4 0x1407d4950  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* QBuffer() {
        return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage;
    }
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1407d4950
void BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>::ConstructItems<const NiPoint3&>(unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(QBuffer()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_ConstructItems_NiPoint3

// @f4 0x1407d4a50  bscore/BSTArray.h:676
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ForEach_SoundIDReleaseFunc {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1
    };
}


struct SoundIDReleaseFunc
{
};

extern "C" void BSSoundHandle_Stop(BSSoundHandle* handle);

class BSTArray
{
public:
    BSContainer::ForEachResult ForEach(SoundIDReleaseFunc& functor);

    BSSoundHandle* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

BSContainer::ForEachResult BSTArray::ForEach(SoundIDReleaseFunc& functor)
{
    BSSoundHandle* current = count == 0 ? 0 : entries;
    BSSoundHandle* end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        BSSoundHandle_Stop(current);
        current->Release(true);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ForEach_SoundIDReleaseFunc

// @f4 0x1407d4ab0  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_UnderwaterCategoryManipulator {

class TESFile;


class TESForm : public BaseFormComponent
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    uint8_t uiUnknown1F;   // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class BGSSoundCategory : public TESForm, public BSISoundCategory
{
public:
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint8_t ucCategoryFlags;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

class BSSoundCategoryHandle
{
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Mute(bool abMute, unsigned short ausFadeTime);
    void Unmute(bool abUnmute, unsigned short ausFadeTime);

    uint64_t uiHandle;
};

namespace {
struct UnderwaterCategoryManipulator
{
    void operator()(TESForm* apForm)
    {
        BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(apForm);
        if (pCategory && !pCategory->IsDeleted() && (pCategory->ucCategoryFlags & 1))
        {
            BSSoundCategoryHandle kHandle(pCategory);
            if (bMute)
                kHandle.Mute(true, 100);
            else
                kHandle.Unmute(true, 100);
        }
    }

    bool bMute;
};
}

class TESDataHandler
{
public:
    template <class Functor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc);

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    void* pObjectList;
    BSTArray<TESForm*> pFormArrayA[159];
};

// src: PC_PDB_2019 0x1407d4ab0
template <class Functor>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, Functor& arFunc)
{
    BSTArray<TESForm*>& forms = pFormArrayA[aeType];
    BSTArray<TESForm*>::iterator it = forms.begin();
    BSTArray<TESForm*>::iterator end = forms.end();
    for (; it != end; ++it)
        arFunc(*it);
}

template void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID, UnderwaterCategoryManipulator&);
}   // namespace ns_TESDataHandler_ForEachFormOfType_UnderwaterCategoryManipulator

// @f4 0x1407d4b50  bscore/BSTScatterTable.h:342
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}

// @f4 0x1407d4bc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiNode_BSSoundHandle {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in for the collection class (Q5 flagged until include/ has the class).
struct StoreItem {
    uint64_t m_itemId_m_dynamicBuffer__Myfirst;     // +0x00
    uint64_t m_itemId_m_dynamicBuffer__Mylast;     // +0x08
    void* m_itemId_m_dynamicBuffer__Myend;      // +0x10
};

class CollectionStore {
public:
    uint32_t unk00;             // +0x00
    BSTArrayBase m_items;       // +0x04
    uint32_t unk08;             // +0x08
    uint32_t unk0c;             // +0x0C
    uint64_t unk10;             // +0x10
    uint64_t unk18;             // +0x18
    StoreItem* data;            // +0x20

    void BSTScatterTableBase_KillTable_NiNode_BSSoundHandle(void (*release)(StoreItem*, void*), bool freeData);
};

void CollectionStore::BSTScatterTableBase_KillTable_NiNode_BSSoundHandle(void (*aFunctor)(StoreItem*, void*), bool abFreeMemory)
{
    StoreItem* items = data;
    if (items) {
        uint32_t count = m_items.size;
        while (count != 0) {
            count--;
            if (items->m_itemId_m_dynamicBuffer__Myend) {
                aFunctor(items, &items->m_itemId_m_dynamicBuffer__Mylast);
                items->m_itemId_m_dynamicBuffer__Myend = NULL;
            }
            items++;
        }
        if (abFreeMemory) {
            StoreItem* block = data;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            m_items.size = 0;
            data = NULL;
        }
    } else {
        m_items.size = 0;
    }
    unk08 = m_items.size;
    unk0c = m_items.size;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiNode_BSSoundHandle

// @f4 0x1407d4c80  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SoundIDReleaseFunc {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner;

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void SoundIDReleaseFunc_operator_call_NiNode(EntryOwner* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_SoundIDReleaseFunc(HashMap* map, EntryOwner* aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    SoundIDReleaseFunc_operator_call_NiNode(aFunctor, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            entry = map->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SoundIDReleaseFunc

// @f4 0x1407d4d40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor

// @f4 0x1407d4eb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiNode_BSTArray_BSSoundHandle_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct ScatterTableHeader20 {
    uint8_t pad00[0x20];  // 00
    void* entries;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor(ScatterTableHeader20* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_NiNode_BSSoundHandle(ScatterTableHeader20* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_NiNode_BSTArray_BSSoundHandle_BSTScatterTableKernel(ScatterTableHeader20* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiNode_BSSoundHandle(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiNode_BSTArray_BSSoundHandle_BSTScatterTableKernel

// @f4 0x1407d4f40  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ctor_uint {
void BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ctor_uint(void* apArg1, int aiReserveSize, int aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialSetup(apArg1, aiReserveSize, aiInitialSize);
    return apArg1;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1407d4f90  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x78);
    return self;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_ctor

// @f4 0x1407d5170  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_NiPoint3_9_ctor {
extern "C" {
    void BSTArrayBase_ctor(void* param1);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint32_t unk_field_9;
};

TargetObject* BSTSmallArray_NiPoint3_9_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x78);
    return self;
}
}   // namespace ns_BSTSmallArray_NiPoint3_9_ctor

// @f4 0x1407d51d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_dtor {
struct BSSoundHandle;  // BSSoundHandle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSSoundHandle_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSSoundHandleArray::BSTArray_BSSoundHandle_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_dtor

// @f4 0x1407d5210  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_dtor {
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_dtor

// @f4 0x1407d52d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiNode_BSSoundHandle {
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

void BSTScatterTableKernel_NoOpFunctor_NiNode_BSSoundHandle(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_NiNode_BSSoundHandle(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_NiNode_BSSoundHandle(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_NiNode_BSSoundHandle

// @f4 0x1407d53f0
namespace ns_BSTSmallArray_NiPoint3_9_dtor {
// BSTSmallArray_NiPoint3_9_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_NiPoint3_9_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray::BSTSmallArray_NiPoint3_9_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_NiPoint3_9_dtor

// @f4 0x1407d54b0  shared/water/BGSWaterAudio.cpp:90
void BSSoundHandle_Stop(void*, void*);
void BSSoundHandle_Release(void*, unsigned char);

int SoundIDReleaseFunc_operator_call_BGSWaterAudio(void* apArg1, void* apArg2)
{
    BSSoundHandle_Stop(apArg2, apArg2);
    BSSoundHandle_Release(apArg2, 1);
    return 1;
}

// @f4 0x1407d54e0  shared/water/BGSWaterAudio.cpp:81
namespace ns_SoundIDReleaseFunc_operator_call_NiNode {
struct SignalHandle
{
    uint32_t id;
    uint32_t state;
};
struct SignalList;
struct SignalCount;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

bool BSSoundHandle_Stop(SignalHandle* signal) throw();
void BSSoundHandle_Release(SignalHandle* signal, bool release) throw();
void BSTArrayHeapAllocator_Deallocate(SignalList* signals) throw();
void BSTArrayBase_dtor(SignalCount* count) throw();
void BSTArrayHeapAllocator_dtor(SignalList* signals) throw();
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct SignalCount
{
    uint32_t value;
    __forceinline ~SignalCount() throw() { BSTArrayBase_dtor(this); }
};

struct SignalAllocator
{
    SignalHandle* entries;
    uint32_t capacity;
    uint32_t allocationFlags;

    __forceinline ~SignalAllocator() throw()
    {
        BSTArrayHeapAllocator_dtor(reinterpret_cast<SignalList*>(this));
    }
};

struct SignalList : SignalAllocator
{
    SignalCount count;

    SignalHandle* Begin() const { return count.value == 0 ? 0 : entries; }
    SignalHandle* End() const { return count.value == 0 ? 0 : entries + count.value; }

    __forceinline ~SignalList() throw()
    {
        SignalHandle* current = Begin();
        SignalHandle* end = End();
        while (current != end)
        {
            BSSoundHandle_Stop(current);
            BSSoundHandle_Release(current, true);
            ++current;
        }
        if (entries)
        {
            BSTArrayHeapAllocator_Deallocate(this);
            count.value = 0;
        }
    }
};

struct Callback;
struct CallbackData;

void SoundIDReleaseFunc_operator_call_NiNode(Callback*, CallbackData*, SignalList* apIDA)
{
    if (apIDA)
    {
        apIDA->SignalList::~SignalList();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apIDA, false);
    }
}
}   // namespace ns_SoundIDReleaseFunc_operator_call_NiNode

// @f4 0x1407d55b0  shared/water/BGSWaterAudio.cpp:375
namespace ns_UnderwaterCategoryManipulator_operator_call {
struct Arg1;
struct Local10;
struct Object;

struct Member30_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x1c];
	Member30_Arg1 k30;
	unsigned char u60;
};

struct Local10
{
	char pad00[0x8];
};

struct Object
{
	unsigned char u0;
};

void BSSoundCategoryHandle_ctor(void*, void*);
void BSSoundCategoryHandle_Mute(void*, unsigned char, unsigned int);
void BSSoundCategoryHandle_Unmute(void*, unsigned char, unsigned int);

unsigned int UnderwaterCategoryManipulator_operator_call(Object* apThis, Arg1* apArg1)
{
	Local10 kLocal10;
	if (apArg1)
	{
	if (!((unsigned char)(apArg1->u10 >> 5) & 1))
	{
	if ((apArg1->u60 & 1))
	{
	BSSoundCategoryHandle_ctor(&kLocal10, &apArg1->k30);
	if (apThis->u0)
	{
	BSSoundCategoryHandle_Mute(&kLocal10, 1, 0x64);
	return BSContainer::Continue;
	}
	BSSoundCategoryHandle_Unmute(&kLocal10, 1, 0x64);
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_UnderwaterCategoryManipulator_operator_call

// @f4 0x1407d5610
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSSoundHandle_BSTArrayHeapAllocator_scalar_deleting_dtor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x1407d5690
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_108 {
extern char BSTArrayBase_IAllocatorFunctor_vftable;                 // ??_7IAllocatorFunctor@BSTArrayBase@@6B@
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00

    Cls* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_108(int flags);
};

Cls* Cls::BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_108(int flags)
{
    vtbl = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_108

// @f4 0x1407d56e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiNode_BSSoundHandle {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_NiNode_BSSoundHandle(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiNode_BSSoundHandle

// @f4 0x1407d5730  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSSoundHandle_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x1407d5790  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Add {
// src: reasoned name (BSTSmallArray<NiPoint3, 108-byte inline buffer>::push_back): appends a copy of the point and
// returns its index, or -1 if the block could not grow.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

// src: Gamebryo (NiPoint3)
struct LocalNiPoint3
{
    float x, y, z;
};

class PointSmallArray : public BSTSmallArrayHeapAllocator<108>, public BSTArrayBase
{
public:
    uint32_t PushBack(const LocalNiPoint3& item);
};

uint32_t PointSmallArray::PushBack(const LocalNiPoint3& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108> > functor(this);
    uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(LocalNiPoint3));
    if (index != 0xFFFFFFFF) {
        LocalNiPoint3* items = (capacity & 0x80000000) ? (LocalNiPoint3*)local : (LocalNiPoint3*)heap;
        new (&items[index]) LocalNiPoint3(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Add

// @f4 0x1407d5820  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_AddUninitialized {
struct BSSoundHandle;  // BSSoundHandle

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSSoundHandleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSSoundHandle) */);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407d5860  bscore/BSTArray.inl:731
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSizeC(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x78)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0xc);
}

// @f4 0x1407d58a0  bscore/BSTArray.h:838
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 108); }

// @f4 0x1407d58b0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_NiNode_BSSoundHandle {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_NiNode_BSSoundHandle(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_NiNode_BSSoundHandle

// @f4 0x1407d5910  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_Clear {
struct BSSoundHandle;  // BSSoundHandle

// BSTArray<BSSoundHandle, BSTArrayHeapAllocator>
struct BSSoundHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSSoundHandleArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_Clear

// @f4 0x1407d5940  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Clear {
// BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
};

struct SmallArray {
    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 78
};

void SmallArray::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Clear(bool abFreeMemory)
{
    if (allocator.Data()) {
        if (abFreeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Clear

// @f4 0x1407d59d0  bscore/BSTArray.h:847
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_108_Deallocate

// @f4 0x1407d59e0  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiNode_BSSoundHandle(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1407d5a50  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_DestructItems {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_DestructItems() {}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_DestructItems

// @f4 0x1407d5a60  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSSoundHandle {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_NiNode_BSSoundHandle(void*);

void BSTHashMapBase_GetAt_BSSoundHandle(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_NiNode_BSSoundHandle(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSSoundHandle

// @f4 0x1407d5a70  bscore/BSTScatterTable.h:301
struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry* next;
};

struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry* sentinel;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2(BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Table* table, BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry* result = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_BSTArray_BGSWaterAudio_2_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// @f4 0x1407d5ad0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiNode_BSSoundHandle {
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

bool BSTScatterTableBase_GetAtImpl_NiNode_BSSoundHandle(HashTable *table, const void **aKey, uint64_t *aValue)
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiNode_BSSoundHandle

// @f4 0x1407d5bb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle(ScatterTable24* table, ScatterEntry24* apTable)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &apTable[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle

// @f4 0x1407d5c60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1407d5ca0  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialSetup {
class BSSoundHandle {
public:
    BSSoundHandle() : uiSoundID(0xFFFFFFFF), bAssumeSuccess(false), uiState(0) {}

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t reserveSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// src: PC_PDB_2019 0x1407d5ca0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize) {
    size = 0;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(this, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, sizeof(T));
    if (ok && aiInitialSize > 0) {
        T* items = static_cast<T*>(data);
        for (uint32_t i = 0; i < aiInitialSize; ++i) {
            new (&items[i]) T();
        }
        size = aiInitialSize;
    }
    return ok;
}

template bool BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_BSSoundHandle_BSTArrayHeapAllocator_InitialSetup

// @f4 0x1407d5d50  bscore/BSTArray.inl:1478
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSizeC(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x78)->MoveItems(items, dest, source, count, 0xc);
}

// @f4 0x1407d5d90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_BSSoundHandle {
// Empty stub: performs no work and returns to the caller.
void __stdcall BSTScatterTableKernel_NoOpFunctor_NiNode_BSSoundHandle() {}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_BSSoundHandle

// @f4 0x1407d5da0  bscore/BSTSmallArray.inl:28
// Stand-in for the object whose word at 0 has its sign bit cleared.
struct WordHolder
{
    uint32_t unk00;                 // 0x00
};

// Returns the stored word with the top bit cleared.
uint32_t BSTSmallArrayHeapAllocator_108_QAllocSize(const WordHolder* self)
{
    return self->unk00 & 0x7FFFFFFFu;
}

// @f4 0x1407d5db0  bscore/BSTSmallArray.inl:68
namespace ns_BSTSmallArrayHeapAllocator_108_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_108_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_108_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_108_QBuffer

// @f4 0x1407d5dd0  bscore/bstsingleton.h:81
// src: reasoned name

extern unsigned char BSTSingletonSDMBase_pinstanceS_BGSWaterAudio[];

void* BSTSingletonSDMBase_QInstancePtr_BGSWaterAudio()
{
    return BSTSingletonSDMBase_pinstanceS_BGSWaterAudio;
}

// @f4 0x1407d5de0  bscore/BSTScatterTable.h:1615
// Returns the object it is given unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_NiNode(void* self)
{
    return self;
}

// @f4 0x1407d5df0  bscore/BSTScatterTable.h:77
struct Holder;

// Returns the object it was handed unchanged.
Holder* BSTScatterTableEntry_QKey_BSSoundHandle(Holder* self)
{
    return self;
}

// @f4 0x1407d5e00  shared/tesforms/gameplay/BGSSoundCategory.h:87
// Stand-in for the object whose flag word at 0x60 is tested.
struct FlagWord
{
    uint8_t unk00[0x60];
    uint32_t unk60;                 // 0x60
};

// Reports whether the low flag bit is set.
int32_t BGSSoundCategory_QMuteWhenSubmerged(const FlagWord* self)
{
    return self->unk60 & 1;
}

// @f4 0x1407d5e10  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSSoundHandle[];

void* BSTScatterTableKernel_QTerminatorAddr_BSSoundHandle()
{
    return BSTScatterTableKernel_deadbeef_BSSoundHandle;
}

// @f4 0x1407d5e20  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiNode {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_NiNode(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiNode

// @f4 0x1407d5e30  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSSoundHandle {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSSoundHandle(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSSoundHandle

// @f4 0x1407d5e40  shared/tesforms/world/TESWaterForm.h:272
struct TESWaterForm {
    char m_pad_0x0[0xa8];
    BGSSoundDescriptorForm* pWaterSound;
    BGSSoundDescriptorForm* QWaterSound();
};

BGSSoundDescriptorForm* TESWaterForm::QWaterSound() { return pWaterSound; }

// @f4 0x1407d5eb0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiNode_BSSoundHandle {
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

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_NiNode_BSSoundHandle();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_NiNode_BSSoundHandle() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiNode_BSSoundHandle

// @f4 0x1407d5fc0  bscore/BSTArray.inl:1040
struct SmallArray12 {
    uint32_t flags;
    uint32_t pad04;
    union {
        void* ptr;
        uint64_t inline08;
    };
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
    BSTArrayBase base;

    void* GetBuffer() {
        if ((flags & 0x80000000u) != 0) {
            return &inline08;
        }
        return ptr;
    }

    void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Remove(uint32_t a_index, uint32_t a_count);
};

void SmallArray12::BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_Remove(uint32_t a_index, uint32_t a_count) {
    uint32_t count = base.size;
    if (a_count == count) {
        if (GetBuffer() != nullptr) {
            base.size = 0;
        }
    } else {
        uint32_t moveCount = count - a_index - a_count;
        void* buf = GetBuffer();
        base.MoveItems(buf, a_index, a_index + a_count, moveCount, 12);
        base.size -= a_count;
    }
}

// @f4 0x1407d6040  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_NiNode_BSSoundHandle {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_NiNode_BSSoundHandle(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(table, table->unk20, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_NiNode_BSSoundHandle

// @f4 0x1407d6090  bscore/BSTScatterTable.h:691
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_NiNode_BSSoundHandle(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(table, entries, count, key, &removed);
}

// @f4 0x1407d60b0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_RemoveAt {

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1407d60b0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<NiPoint3> BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108 > >::RemoveAt(BSTArrayIterator<NiPoint3>);
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_RemoveAt

// @f4 0x1407d6150  bscore/BSTArray.inl:1121
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_RemoveFast_BSTArrayIterator {

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>> PointArray;
typedef BSTArrayIterator<NiPoint3> PointIterator;

template<>
// src: PC_PDB_2019 0x1407d6150
PointIterator PointArray::RemoveFast(PointIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(NiPoint3));
    --size;
    return PointIterator(*this, index);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_RemoveFast_BSTArrayIterator

// @f4 0x1407d6230  bscore/BSTArray.inl:1146
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSizeC(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x78);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0xc);
    entries->size -= count;
}

// @f4 0x1407d6290  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_NiNode_BSSoundHandle {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_NiNode_BSSoundHandle(HashMap* a_map, void** aKey)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_NiNode_BSSoundHandle(a_map, a_map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_NiNode_BSSoundHandle

// @f4 0x1407d62e0  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_SetAllocSize {

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<108>>
struct NiPoint3ArraySmall108 : BSTSmallArrayHeapAllocator<108>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void NiPoint3ArraySmall108::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<108>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 12  /* sizeof(NiPoint3) */);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_SetAllocSize

// @f4 0x1407d6330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiNode_BSSoundHandle(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_BSTScatterTableHeapAllocator

// @f4 0x1407d6480  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiNode_BSSoundHandle(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiNode_BSTArray_BSSoundHandle_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiNode_BSTArray_BSSoundHandle_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_NiNode_BSSoundHandle(map);
}

// @f4 0x142a67ed0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio

// @f4 0x142a67ee0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio

// @f4 0x142a67ef0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSWaterAudio {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSWaterAudio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSWaterAudio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSWaterAudio);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSWaterAudio

// @f4 0x142a67f00  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWaterAudio;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWaterAudio(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWaterAudio);
}

// @f4 0x142a67f10  shared/water/BGSWaterAudio.cpp:70
extern uint32_t AudioRegistrationLock_uiLockCount;

void init_AudioRegistrationLock()
{
    AudioRegistrationLock_uiLockCount = 0;
}

// @f4 0x142a67f20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSWaterAudio[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSWaterAudio()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSWaterAudio, 0);
}

// @f4 0x142a67f30  shared/water/BGSWaterAudio.cpp:59
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float LastPosition;
extern float LastPosition_y;
extern float LastPosition_z;

void init_LastPosition()
{
    LastPosition = NiPoint3_ZERO;
    LastPosition_y = NiPoint3_ZERO_y;
    LastPosition_z = NiPoint3_ZERO_z;
}

// @f4 0x142a67f70  shared/water/BGSWaterAudio.cpp:72
extern uint8_t atexit_PlacedWaterEmittersA;
void* atexit_atonexit(void*);

void* init_PlacedWaterEmittersA(void) {
    return atexit_atonexit(&atexit_PlacedWaterEmittersA);
}

// @f4 0x142a67f80  shared/water/BGSWaterAudio.cpp:73
namespace ns_init_SoundNodeNameC {
struct BSFixedString;
extern BSFixedString SoundNodeNameC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_SoundNodeNameC();
int atexit_atonexit(void (*function)());

// Builds the global "SoundNode" string and schedules its release.  src: STRING "SoundNode"
int init_SoundNodeNameC()
{
    BSFixedString_ctor_char(&SoundNodeNameC, "SoundNode");
    return atexit_atonexit(atexit_SoundNodeNameC);
}
}   // namespace ns_init_SoundNodeNameC

// @f4 0x142a67fb0  shared/water/BGSWaterAudio.cpp:62
namespace ns_init_WaterPointsA {
struct GlobalObject;
extern GlobalObject WaterPointsA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_WaterPointsA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_WaterPointsA()
{
    BSTArrayBase_ctor(&WaterPointsA_iSize);
    return atexit_atonexit(atexit_WaterPointsA);
}
}   // namespace ns_init_WaterPointsA

// @f4 0x142a67fd0  shared/water/BGSWaterAudio.cpp:41
namespace ns_init_fWaterAudioFadeInSeconds {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fWaterAudioFadeInSeconds;
void DestroyINISetting_fWaterAudioFadeInSeconds_Audio();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fWaterAudioFadeInSeconds:Audio"
void InitINISetting_fWaterAudioFadeInSeconds_Audio()
{
    INISettingCollection::Register(&fWaterAudioFadeInSeconds, 3.0f);
    atexit_atonexit(DestroyINISetting_fWaterAudioFadeInSeconds_Audio);
}
}   // namespace ns_init_fWaterAudioFadeInSeconds

// @f4 0x142a680b0  shared/water/BGSWaterAudio.cpp:49
namespace ns_init_uiWaterAudioAmbientAttenuation {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiWaterAudioAmbientAttenuation;   // INISetting "uWaterAudioAmbientAttenuation:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiWaterAudioAmbientAttenuation();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioAmbientAttenuation:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioAmbientAttenuation:Audio" (the key of the setting at uiWaterAudioAmbientAttenuation)
void InitINISetting_uWaterAudioAmbientAttenuation_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiWaterAudioAmbientAttenuation);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uiWaterAudioAmbientAttenuation);
}
}   // namespace ns_init_uiWaterAudioAmbientAttenuation

// @f4 0x142a68110  shared/water/BGSWaterAudio.cpp:46


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiWaterAudioAxisSamplePoints;   // INISetting "uWaterAudioAxisSamplePoints:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiWaterAudioAxisSamplePoints();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioAxisSamplePoints:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioAxisSamplePoints:Audio" (the key of the setting at uiWaterAudioAxisSamplePoints)
void InitINISetting_uWaterAudioAxisSamplePoints_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiWaterAudioAxisSamplePoints);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uiWaterAudioAxisSamplePoints);
}

// @f4 0x142a68170  shared/water/BGSWaterAudio.cpp:45
namespace ns_init_uiWaterAudioSamplePointsToUse {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uiWaterAudioSamplePointsToUse;   // INISetting "uWaterAudioSamplePointsToUse:Audio"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uiWaterAudioSamplePointsToUse();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uWaterAudioSamplePointsToUse:Audio": registers it with the INISettingCollection.
// src: STRING "uWaterAudioSamplePointsToUse:Audio" (the key of the setting at uiWaterAudioSamplePointsToUse)
void InitINISetting_uWaterAudioSamplePointsToUse_Audio()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uiWaterAudioSamplePointsToUse);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uiWaterAudioSamplePointsToUse);
}
}   // namespace ns_init_uiWaterAudioSamplePointsToUse

// @f4 0x142bbf2e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSWaterAudio

// @f4 0x142bbf2f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSWaterAudio

// @f4 0x142bbf300
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSWaterAudio()
{
}

// @f4 0x142bbf310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWaterAudio {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWaterAudio()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSWaterAudio

// @f4 0x142bbf320
namespace ns_atexit_PlacedWaterEmittersA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlacedWaterEmittersA_at_8;
void BSTScatterTableBase_dtor_NiNode_BSSoundHandle(void *object);

void atexit_PlacedWaterEmittersA() { BSTScatterTableBase_dtor_NiNode_BSSoundHandle(&PlacedWaterEmittersA_at_8); }
}   // namespace ns_atexit_PlacedWaterEmittersA

// @f4 0x142bbf330
namespace ns_atexit_SoundNodeNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SoundNodeNameC;
void BSFixedString_dtor(void *object);

void atexit_SoundNodeNameC() { BSFixedString_dtor(&SoundNodeNameC); }
}   // namespace ns_atexit_SoundNodeNameC

// @f4 0x142bbf340
extern uint32_t WaterPointsA;
extern uint64_t WaterPointsA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t WaterPointsA_iSize;

void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void atexit_WaterPointsA()
{
    if ((WaterPointsA & 0x80000000u) != 0 || WaterPointsA_ExtendedBuffer_Core_Buffer_InternalA_0 != 0)
    {
        BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_108_DestructItems(&WaterPointsA, 0, WaterPointsA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&WaterPointsA);
        WaterPointsA_iSize = 0;
    }
    BSTArrayBase_dtor(&WaterPointsA_iSize);
}

// @f4 0x142bbf3a0
namespace ns_atexit_fWaterAudioFadeInSeconds {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaterAudioFadeInSeconds:Audio".
extern SettingT<INISettingCollection> fWaterAudioFadeInSeconds;

// Exit-time destructor of the INI setting "fWaterAudioFadeInSeconds:Audio".  src: STRING "fWaterAudioFadeInSeconds:Audio" (the setting's key)
void DestroyINISetting_fWaterAudioFadeInSeconds_Audio()
{
    fWaterAudioFadeInSeconds.~SettingT();
}
}   // namespace ns_atexit_fWaterAudioFadeInSeconds

// @f4 0x142bbf3e0
namespace ns_atexit_fWaterAudioFadeOutSeconds {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fWaterAudioFadeOutSeconds:Audio".
extern SettingT<INISettingCollection> fWaterAudioFadeOutSeconds;

// Exit-time destructor of the INI setting "fWaterAudioFadeOutSeconds:Audio".  src: STRING "fWaterAudioFadeOutSeconds:Audio" (the setting's key)
void DestroyINISetting_fWaterAudioFadeOutSeconds_Audio()
{
    fWaterAudioFadeOutSeconds.~SettingT();
}
}   // namespace ns_atexit_fWaterAudioFadeOutSeconds

// @f4 0x142bbf420
namespace ns_atexit_uiWaterAudioAmbientAttenuation {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWaterAudioAmbientAttenuation:Audio".
extern SettingT<INISettingCollection> uiWaterAudioAmbientAttenuation;

// Exit-time destructor of the INI setting "uWaterAudioAmbientAttenuation:Audio".  src: STRING "uWaterAudioAmbientAttenuation:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioAmbientAttenuation_Audio()
{
    uiWaterAudioAmbientAttenuation.~SettingT();
}
}   // namespace ns_atexit_uiWaterAudioAmbientAttenuation

// @f4 0x142bbf460
namespace ns_atexit_uiWaterAudioAxisSamplePoints {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWaterAudioAxisSamplePoints:Audio".
extern SettingT<INISettingCollection> uiWaterAudioAxisSamplePoints;

// Exit-time destructor of the INI setting "uWaterAudioAxisSamplePoints:Audio".  src: STRING "uWaterAudioAxisSamplePoints:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioAxisSamplePoints_Audio()
{
    uiWaterAudioAxisSamplePoints.~SettingT();
}
}   // namespace ns_atexit_uiWaterAudioAxisSamplePoints

// @f4 0x142bbf4a0
namespace ns_atexit_uiWaterAudioSamplePointsToUse {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uWaterAudioSamplePointsToUse:Audio".
extern SettingT<INISettingCollection> uiWaterAudioSamplePointsToUse;

// Exit-time destructor of the INI setting "uWaterAudioSamplePointsToUse:Audio".  src: STRING "uWaterAudioSamplePointsToUse:Audio" (the setting's key)
void DestroyINISetting_uWaterAudioSamplePointsToUse_Audio()
{
    uiWaterAudioSamplePointsToUse.~SettingT();
}
}   // namespace ns_atexit_uiWaterAudioSamplePointsToUse
