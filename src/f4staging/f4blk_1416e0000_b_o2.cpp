// src/f4staging/f4blk_1416e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"

// @f4 0x1416eb080
namespace f4m_1416eb080 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1416eaae0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1416eb080(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1416eaae0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416eb080

// @f4 0x1416eb1d0
namespace f4m_1416eb1d0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1416eab40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1416eb1d0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1416eab40(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1416eb1d0

// @f4 0x1416eb320
namespace f4m_1416eb320 {
struct HashMap_1416eb320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1416e9b50(HashMap_1416eb320* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1416eae40(HashMap_1416eb320* map);

void FUN_1416eb320(HashMap_1416eb320* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416e9b50(map, map->entries, keyHash, key, value, &result))
        FUN_1416eae40(map);
}
}   // namespace f4m_1416eb320

// @f4 0x1416eb3b0
namespace f4m_1416eb3b0 {
struct HashMap_1416eb3b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1416e9cc0(HashMap_1416eb3b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1416eaf50(HashMap_1416eb3b0* map);

void FUN_1416eb3b0(HashMap_1416eb3b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1416e9cc0(map, map->entries, keyHash, key, value, &result))
        FUN_1416eaf50(map);
}
}   // namespace f4m_1416eb3b0

// @f4 0x1416eb4d0
namespace f4m_1416eb4d0 {
struct Integer {
    int value;
};

Integer* FUN_1416eb4d0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1416eb4d0

// @f4 0x1416eb4e0
namespace f4m_1416eb4e0 {
struct Object_1416eb4e0
{
    Object_1416eb4e0* FUN_1416eb4e0(float value);

    float value; // 0x00
};

// Constructor.
Object_1416eb4e0* Object_1416eb4e0::FUN_1416eb4e0(float value)
{
    this->value = value;
    return this;
}
}   // namespace f4m_1416eb4e0

// @f4 0x1416eb4f0
namespace f4m_1416eb4f0 {
struct Integer {
    int value;
};

Integer* FUN_1416eb4f0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_1416eb4f0

// @f4 0x1416eb500
namespace f4m_1416eb500 {
struct Object_1416eb500
{
    Object_1416eb500* FUN_1416eb500(float value);

    float value; // 0x00
};

// Constructor.
Object_1416eb500* Object_1416eb500::FUN_1416eb500(float value)
{
    this->value = value;
    return this;
}
}   // namespace f4m_1416eb500

// @f4 0x1416eb510
namespace f4m_1416eb510 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_1416eb510 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_1416eb510() throw() {}
};

void FUN_141b41ca0(void* self) throw();
struct String_1416eb510
{
    String_1416eb510() throw() { FUN_141b41ca0(this); }
    const char* data;
};

class VBase_1416eb510
{
public:
    virtual ~VBase_1416eb510() throw();
};
struct Count_1416eb510
{
    Count_1416eb510() throw() : refCount(0) {}
    uint32_t refCount;      // 0x08
};

// src: RTTI (vtable ??_7AnimationSpeedContour@@6B@)
class AnimationSpeedContour : public VBase_1416eb510, public Count_1416eb510
{
public:
    AnimationSpeedContour() throw();
    virtual ~AnimationSpeedContour() throw();

    BSTArray_1416eb510<void*> a;    // 0x10
    BSTArray_1416eb510<void*> b;    // 0x28
    String_1416eb510 s1;            // 0x40
    String_1416eb510 s2;            // 0x48
    int32_t v50;
    uint32_t v54;
};

AnimationSpeedContour::AnimationSpeedContour() throw()
{
    v50 = -1;
    v54 = 0;
}
}   // namespace f4m_1416eb510

// @f4 0x1416eb590
namespace f4m_1416eb590 {
struct HeapArray_1416eb590 {
    BSTArrayHeapAllocator allocator;     
    BSTArrayBase base;                   
};

struct Object_1416eb590 {
    void* data;                          
};

struct Object2_1416eb590 {
    void* vtable;                        
    uint64_t unk08;                      
    HeapArray_1416eb590 first;           
    HeapArray_1416eb590 second;          
    Object_1416eb590 string1;       
    Object_1416eb590 string2;       
};

extern void* DAT_142dc1428[];

void FUN_141b41e60(Object_1416eb590* str);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

static inline void ClearArray_1416eb590(HeapArray_1416eb590* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void FUN_1416eb590(Object2_1416eb590* object)
{
    object->vtable = DAT_142dc1428;
    FUN_141b41e60(&object->string2);
    FUN_141b41e60(&object->string1);
    ClearArray_1416eb590(&object->second);
    ClearArray_1416eb590(&object->first);
}
}   // namespace f4m_1416eb590

// @f4 0x1416eb620
namespace f4m_1416eb620 {
// BSTTuple<T0, T1> (ActorValueStorage.h declares it; include/ does not define it yet): a pair
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

namespace AnimationSpeedInformationTypes
{
    // src: PC_PDB_2019 0x1416eb4e0
    struct RequestedSpeed
    {
        RequestedSpeed(float afRequestedSpeed) : fRequestedSpeed(afRequestedSpeed) {}

        float fRequestedSpeed;   // 0x0
    };

    // src: PC_PDB_2019 0x1416ed7a0 (constructor: the string and the state are copied, the flags start false / true)
    struct AnimationStateAdjustment
    {
        BSFixedString StateVariable;   // 0x0
        int iState;                    // 0x8
        bool bConsumed;                // 0xC
        bool bEnabled;                 // 0xD
    };
}

// The policy a BSTObjectArena allocates its pages from: the scrap heap they come from
struct ScrapHeap;
struct BSTObjectArenaHeapAlloc {};

struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pScrapHeap;   // 0x0
};

// BSTObjectArena<T, Allocator, PageSize>: a paged arena of T (one page holds PageSize items)
template <class T, class Allocator = BSTObjectArenaHeapAlloc, unsigned int PageSize = 256>
class BSTObjectArena : public Allocator
{
public:
    struct Page;

    Page* pHead;            // 0x8
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30
    unsigned int Size;      // 0x38
};

typedef BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> StateAdjustmentArena;

typedef BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionSpeedArray;

// src: PC_PDB_2019 (class AnimationSpeedContour, 0x58 bytes)
class AnimationSpeedContour : public BSIntrusiveRefCounted
{
public:
    virtual ~AnimationSpeedContour();

    float CompareSpeedToContour(const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeed, float afDirectionC,
                                const StateAdjustmentArena& arLastStateAdjustementMadeAC) const;

    DirectionSpeedArray DirectionMinA;                     // 0x10
    DirectionSpeedArray DirectionMaxA;                     // 0x28
    BSFixedString EventToReachNode;                        // 0x40
    BSFixedString StateVariableToSet;                      // 0x48
    int iStateToSet;                                       // 0x50
    float fMoveStopDistanceSpeedFactor;                    // 0x54
};

namespace
{
    // src: PC_PDB_2019 0x1416ec0b0
    // Q14: noalias lets the caller keep the first speed in a register across the second call, as the game does.
    __declspec(noalias) bool ComputeSpeedForDirection(const DirectionSpeedArray& arDirectionSpeeds, float afDirection,
                                                      AnimationSpeedInformationTypes::RequestedSpeed& arSpeed);
}

// The largest share of the contour's half range that a queued state adjustment may pull the result by (0.03)
extern float DAT_14382ccc0;

// src: PC_PDB_2019 0x1416ecae0
// BSTObjectArena<AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::ForEach over the arena's items: the
// functor's closure comes second and stops the walk when it returns false
extern "C" bool FUN_1416ecae0(const StateAdjustmentArena& arArena, const void* apFunctor);

// src: PC_PDB_2019 0x1416eb620
float AnimationSpeedContour::CompareSpeedToContour(
    const AnimationSpeedInformationTypes::RequestedSpeed& arRequestedSpeed,
    float afDirectionC,
    const StateAdjustmentArena& arLastStateAdjustementMadeAC) const
{
    float fResult = -FLT_MAX;
    AnimationSpeedInformationTypes::RequestedSpeed directionSpeedMin(0.0f);
    AnimationSpeedInformationTypes::RequestedSpeed directionSpeedMax(0.0f);

    if (ComputeSpeedForDirection(DirectionMaxA, afDirectionC, directionSpeedMax))
    {
        // Q14: the speeds are read through references, as the game does (it decides which registers they live in).
        const AnimationSpeedInformationTypes::RequestedSpeed& arMax = directionSpeedMax;
        if (arRequestedSpeed.fRequestedSpeed > arMax.fRequestedSpeed)
        {
            fResult = (arRequestedSpeed.fRequestedSpeed - arMax.fRequestedSpeed) / arMax.fRequestedSpeed + 1.0f;
        }
        else if (ComputeSpeedForDirection(DirectionMinA, afDirectionC, directionSpeedMin))
        {
            const AnimationSpeedInformationTypes::RequestedSpeed& arMin = directionSpeedMin;

            if (arRequestedSpeed.fRequestedSpeed < arMin.fRequestedSpeed)
            {
                fResult = (arRequestedSpeed.fRequestedSpeed - arMin.fRequestedSpeed) / arMin.fRequestedSpeed - 1.0f;
            }
            else
            {
                float fHalfRange = (directionSpeedMax.fRequestedSpeed - directionSpeedMin.fRequestedSpeed) * 0.5f;
                float fRatio = (arRequestedSpeed.fRequestedSpeed - (directionSpeedMin.fRequestedSpeed + fHalfRange)) / fHalfRange;

                // Is the state this contour sets already queued?
                bool bourAdjustmentFound = false;
                auto findAdjustment = [&bourAdjustmentFound, this](const AnimationSpeedInformationTypes::AnimationStateAdjustment& arAdjustment)
                {
                    bourAdjustmentFound = arAdjustment.StateVariable.pData == StateVariableToSet.pData && arAdjustment.bEnabled &&
                                          !arAdjustment.bConsumed && arAdjustment.iState == iStateToSet;
                    return !bourAdjustmentFound;
                };
                FUN_1416ecae0(arLastStateAdjustementMadeAC, &findAdjustment);

                // A queued state pulls the result toward 0, by at most DAT_14382ccc0.
                float fAdjustment = 0.0f;
                if (fRatio >= 0.0f)
                {
                    fAdjustment = (-fRatio > -DAT_14382ccc0) ? -fRatio : -DAT_14382ccc0;
                }
                else
                {
                    fAdjustment = -fRatio;
                    if (-fRatio >= DAT_14382ccc0)
                        fAdjustment = DAT_14382ccc0;
                }
                if (!bourAdjustmentFound)
                    fAdjustment = 0.0f;
                fRatio += fAdjustment;
                if (fRatio > 1.0f)
                    fResult = 1.0f;
                else if (fRatio >= -1.0f)
                    fResult = fRatio;
                else
                    fResult = -1.0f;
            }
        }
    }
    return fResult;
}
}   // namespace f4m_1416eb620

// @f4 0x1416eb7d0
namespace f4m_1416eb7d0 {
struct AnimationSpeedInformationTypes_RequestedSpeed
{
    float fRequestedSpeed;
};

struct AnimationSpeedInformationTypes_GraphSpeedInput
{
    float fGraphSpeedInput;
};

enum AnimationSpeedInformationTypes_GraphSpeedInputResponse
{
    GRAPH_SPEED_INPUT_RESPONSE_NONE = 0
};

struct AnimationSpeedInformationTypes_AnimationStateAdjustment
{
    BSFixedString EventName;
    int iState;
    uint8_t uType;
    uint8_t uType_hi;
    uint8_t padE[2];
};

struct BSTObjectArenaScrapAlloc
{
    uint8_t pad0[8];
};

template<class T, class A, unsigned int N>
class BSTObjectArena
{
public:
    void* Reserve();
    void* Add(BSFixedString const&, int const&);
};

typedef AnimationSpeedInformationTypes_GraphSpeedInputResponse (*GraphSpeedVirtualFn)(
    class AnimationSpeedContour const*,
    AnimationSpeedInformationTypes_RequestedSpeed const&,
    float,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const&,
    AnimationSpeedInformationTypes_GraphSpeedInput&,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>&);

struct AnimationSpeedContourVTable
{
    void* Slot00;
    GraphSpeedVirtualFn Slot01;
};

class AnimationSpeedContour
{
public:
    AnimationSpeedInformationTypes_GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(
        AnimationSpeedInformationTypes_RequestedSpeed const& arRequestedSpeedC,
        float afDirectionC,
        BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const& arLastStateAdjustementMadeAC,
        AnimationSpeedInformationTypes_GraphSpeedInput& arGraphSpeedInput,
        BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arStateAdjustementToMakeA) const;

    AnimationSpeedContourVTable* vtable;
    uint8_t pad8[8];
    uint8_t pad10[48];
    BSFixedString EventToReachNode;
    BSFixedString StateVariableToSet;
    int iStateToSet;
    float fMoveStopDistanceSpeedFactor;
};

extern "C" uint32_t FUN_141b42170(BSFixedString const* str);
extern "C" void* FUN_140e6dba0(void* arena);
extern "C" void* FUN_1416ec670(void* arena, BSFixedString const* name, int state);
extern "C" void FUN_141b41d70(BSFixedString* dst, BSFixedString const& src);

// src: PC_PDB_2019 0x1416eb7d0
AnimationSpeedInformationTypes_GraphSpeedInputResponse AnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirection(
    AnimationSpeedInformationTypes_RequestedSpeed const& arRequestedSpeedC,
    float afDirectionC,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const& arLastStateAdjustementMadeAC,
    AnimationSpeedInformationTypes_GraphSpeedInput& arGraphSpeedInput,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arStateAdjustementToMakeA) const
{
    if (FUN_141b42170(&StateVariableToSet) != 0 && iStateToSet >= 0)
        FUN_1416ec670(&arStateAdjustementToMakeA, &StateVariableToSet, iStateToSet);

    if (FUN_141b42170(&EventToReachNode) != 0)
    {
        AnimationSpeedInformationTypes_AnimationStateAdjustment* adjustment =
            (AnimationSpeedInformationTypes_AnimationStateAdjustment*)FUN_140e6dba0(&arStateAdjustementToMakeA);
        if (adjustment != 0)
        {
            FUN_141b41d70(&adjustment->EventName, EventToReachNode);
            adjustment->iState = 0;
            adjustment->uType = 0x0; adjustment->uType_hi = 0x0;
        }
    }

    return vtable->Slot01(this, arRequestedSpeedC, afDirectionC, arLastStateAdjustementMadeAC,
        arGraphSpeedInput, arStateAdjustementToMakeA);
}
}   // namespace f4m_1416eb7d0

// @f4 0x1416eba90
namespace f4m_1416eba90 {
void FUN_1416ebf90(float a_first, float a_second);

// Callback: drops its first argument and hands the two floats on to FUN_1416ebf90.
void FUN_1416eba90(void* a_unused, float a_first, float a_second)
{
	FUN_1416ebf90(a_first, a_second);
}
}   // namespace f4m_1416eba90

// @f4 0x1416ebab0
namespace f4m_1416ebab0 {
extern char DAT_14382ccd0;

void* FUN_1416ebab0(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    *(uint32_t*)((uint8_t*)rcx + 0x14) = 0;
    *(void**)((uint8_t*)rcx + 0x18) = (void*)&DAT_14382ccd0;
    *(uint64_t*)((uint8_t*)rcx + 0x28) = 0;
    return rcx;
}
}   // namespace f4m_1416ebab0

// @f4 0x1416ebae0
namespace f4m_1416ebae0 {
// src: reasoned layout: a list at +8
struct Owner_1416ebae0 {
    void* unk00;   // 00
    char list[8];  // 08
};

void FUN_1416ee680();
void* FUN_1416ecd30(void* list, void (*visit)(), bool flag);

// src: reasoned; runs FUN_1416ecd30 over the +8 list with the FUN_1416ee680 visitor. Name unknown.
void* FUN_1416ebae0(Owner_1416ebae0* owner)
{
    return FUN_1416ecd30(owner->list, FUN_1416ee680, true);
}
}   // namespace f4m_1416ebae0

// @f4 0x1416ebd40
namespace f4m_1416ebd40 {
struct Container_1416ebd40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void*    unk28;
};

void FUN_141b10830(uint32_t* out, void* key, int zero);
bool FUN_1416ecbf0(Container_1416ebd40* container, void* unk, uint32_t count, void* key, void* out);

bool FUN_1416ebd40(Container_1416ebd40* container, void** key, void** out)
{
    void** keyArg = key;
    void* keyValue = *key;
    Container_1416ebd40* base = (Container_1416ebd40*)((uint8_t*)container + 8);
    void** outArg = out;

    uint32_t count;
    FUN_141b10830(&count, keyValue, 0);

    if (FUN_1416ecbf0(base, (void*)base->unk20, count, keyArg, outArg))
    {
        if (*outArg != 0)
            return true;
    }

    return false;
}
}   // namespace f4m_1416ebd40

// @f4 0x1416ebde0
namespace f4m_1416ebde0 {
void FUN_1416eced0();

void FUN_1416ebde0(void)
{
    FUN_1416eced0();
    return;
}
}   // namespace f4m_1416ebde0

// @f4 0x1416ebdf0
namespace f4m_1416ebdf0 {
void FUN_1416ece20();

void FUN_1416ebdf0(void)
{
    FUN_1416ece20();
    return;
}
}   // namespace f4m_1416ebdf0
