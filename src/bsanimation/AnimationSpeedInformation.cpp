// Functions of bsanimation/AnimationSpeedInformation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stdlib.h>
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/ArrayCount.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/HashMap.h"
#include "shared/IBSTCreator.h"
#include "shared/RefObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/TableEntry.h"
#include "fields/AnimationSpeedInformation.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "shared/RefCountedObject.h"
#include "shared/NiBinaryStream.h"

// @f4 0x1416eb4d0  bsanimation/AnimationSpeedInformation.cpp:33
namespace ns_AnimationSpeedInformationTypes_RequestedSpeed_ctor {
struct RequestedSpeed {
    int value;
};

RequestedSpeed* AnimationSpeedInformationTypes_RequestedSpeed_ctor(RequestedSpeed* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace ns_AnimationSpeedInformationTypes_RequestedSpeed_ctor

// @f4 0x1416eb4e0  bsanimation/AnimationSpeedInformation.cpp:38
namespace ns_AnimationSpeedInformationTypes_RequestedSpeed_ctor_float {
struct RequestedSpeed
{
    RequestedSpeed* AnimationSpeedInformationTypes_RequestedSpeed_ctor_float(float value);

    float value; // 0x00
};

// Constructor.
RequestedSpeed* RequestedSpeed::AnimationSpeedInformationTypes_RequestedSpeed_ctor_float(float afRequestedSpeedC)
{
    this->value = afRequestedSpeedC;
    return this;
}
}   // namespace ns_AnimationSpeedInformationTypes_RequestedSpeed_ctor_float

// @f4 0x1416eb4f0  bsanimation/AnimationSpeedInformation.cpp:42
namespace ns_AnimationSpeedInformationTypes_GraphSpeedInput_ctor {
struct GraphSpeedInput {
    int fGraphSpeedInput;
};

GraphSpeedInput* AnimationSpeedInformationTypes_GraphSpeedInput_ctor(GraphSpeedInput* integer)
{
    integer->fGraphSpeedInput = 0;
    return integer;
}
}   // namespace ns_AnimationSpeedInformationTypes_GraphSpeedInput_ctor

// @f4 0x1416eb500  bsanimation/AnimationSpeedInformation.cpp:47
namespace ns_AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float {
struct GraphSpeedInput
{
    GraphSpeedInput* AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float(float value);

    float fGraphSpeedInput; // 0x00
};

// Constructor.
GraphSpeedInput* GraphSpeedInput::AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float(float afGraphSpeedInputC)
{
    this->fGraphSpeedInput = afGraphSpeedInputC;
    return this;
}
}   // namespace ns_AnimationSpeedInformationTypes_GraphSpeedInput_ctor_float

// @f4 0x1416eb510  bsanimation/AnimationSpeedInformation.cpp:51
namespace ns_AnimationSpeedContour_ctor {
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

void BSFixedString_ctor(void* self) throw();
struct BSFixedString
{
    BSFixedString() throw() { BSFixedString_ctor(this); }
    const char* pData;
};

class VBase
{
public:
    virtual ~VBase() throw();
};
struct Count
{
    Count() throw() : refCount(0) {}
    uint32_t refCount;      // 0x08
};

// src: RTTI (vtable ??_7AnimationSpeedContour@@6B@)
class AnimationSpeedContour : public VBase, public Count
{
public:
    AnimationSpeedContour() throw();
    virtual ~AnimationSpeedContour() throw();

    LocalBSTArray<void*> a;    // 0x10
    LocalBSTArray<void*> b;    // 0x28
    BSFixedString s1;            // 0x40
    BSFixedString s2;            // 0x48
    int32_t iStateToSet;
    uint32_t fMoveStopDistanceSpeedFactor;
};

AnimationSpeedContour::AnimationSpeedContour() throw()
{
    iStateToSet = -1;
    fMoveStopDistanceSpeedFactor = 0;
}
}   // namespace ns_AnimationSpeedContour_ctor

// @f4 0x1416eb590  bsanimation/AnimationSpeedInformation.cpp:55
namespace ns_AnimationSpeedContour_dtor {
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSFixedString {
    void* data;
};

struct AnimationSpeedContour {
    void* vtable;
    uint64_t unk08;
    HeapArray DirectionMinA;
    HeapArray DirectionMaxA;
    BSFixedString EventToReachNode;
    BSFixedString StateVariableToSet;
};

extern void* AnimationSpeedContour_vftable[];

void BSFixedString_dtor(BSFixedString* str);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

void AnimationSpeedContour_dtor(AnimationSpeedContour* object)
{
    object->vtable = AnimationSpeedContour_vftable;
    BSFixedString_dtor(&object->StateVariableToSet);
    BSFixedString_dtor(&object->EventToReachNode);
    ClearArray(&object->DirectionMaxA);
    ClearArray(&object->DirectionMinA);
}
}   // namespace ns_AnimationSpeedContour_dtor

// @f4 0x1416eb620  bsanimation/AnimationSpeedInformation.cpp:245
namespace ns_AnimationSpeedContour_CompareSpeedToContour {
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
extern float fSameBinAdjustmentFactorS_uValue_str;

// src: PC_PDB_2019 0x1416ecae0
// BSTObjectArena<AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::ForEach over the arena's items: the
// functor's closure comes second and stops the walk when it returns false
extern "C" bool BSTObjectArena_ForEach_AnimationSpeedInformationTypes(const StateAdjustmentArena& arArena, const void* apFunctor);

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
                BSTObjectArena_ForEach_AnimationSpeedInformationTypes(arLastStateAdjustementMadeAC, &findAdjustment);

                // A queued state pulls the result toward 0, by at most fSameBinAdjustmentFactorS_uValue_str.
                float fAdjustment = 0.0f;
                if (fRatio >= 0.0f)
                {
                    fAdjustment = (-fRatio > -fSameBinAdjustmentFactorS_uValue_str) ? -fRatio : -fSameBinAdjustmentFactorS_uValue_str;
                }
                else
                {
                    fAdjustment = -fRatio;
                    if (-fRatio >= fSameBinAdjustmentFactorS_uValue_str)
                        fAdjustment = fSameBinAdjustmentFactorS_uValue_str;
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
}   // namespace ns_AnimationSpeedContour_CompareSpeedToContour

// @f4 0x1416eb7d0  bsanimation/AnimationSpeedInformation.cpp:292
namespace ns_AnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirection {
struct RequestedSpeed
{
    float fRequestedSpeed;
};

struct GraphSpeedInput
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
    RequestedSpeed const&,
    float,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const&,
    GraphSpeedInput&,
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
        RequestedSpeed const& arRequestedSpeedC,
        float afDirectionC,
        BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const& arLastStateAdjustementMadeAC,
        GraphSpeedInput& arGraphSpeedInput,
        BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arStateAdjustementToMakeA) const;

    AnimationSpeedContourVTable* vtable;
    uint8_t pad8[8];
    uint8_t pad10[48];
    BSFixedString EventToReachNode;
    BSFixedString StateVariableToSet;
    int iStateToSet;
    float fMoveStopDistanceSpeedFactor;
};

extern "C" uint32_t BSFixedString_QLength(BSFixedString const* str);
extern "C" void* BSTObjectArena_Reserve_AnimationSpeedInformationTypes(void* arena);
extern "C" void* BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_int(void* arena, BSFixedString const* name, int state);
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, BSFixedString const& src);

// src: PC_PDB_2019 0x1416eb7d0
AnimationSpeedInformationTypes_GraphSpeedInputResponse AnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirection(
    RequestedSpeed const& arRequestedSpeedC,
    float afDirectionC,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> const& arLastStateAdjustementMadeAC,
    GraphSpeedInput& arGraphSpeedInput,
    BSTObjectArena<AnimationSpeedInformationTypes_AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>& arStateAdjustementToMakeA) const
{
    if (BSFixedString_QLength(&StateVariableToSet) != 0 && iStateToSet >= 0)
        BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_int(&arStateAdjustementToMakeA, &StateVariableToSet, iStateToSet);

    if (BSFixedString_QLength(&EventToReachNode) != 0)
    {
        AnimationSpeedInformationTypes_AnimationStateAdjustment* adjustment =
            (AnimationSpeedInformationTypes_AnimationStateAdjustment*)BSTObjectArena_Reserve_AnimationSpeedInformationTypes(&arStateAdjustementToMakeA);
        if (adjustment != 0)
        {
            BSFixedString_ctor_2(&adjustment->EventName, EventToReachNode);
            adjustment->iState = 0;
            adjustment->uType = 0x0; adjustment->uType_hi = 0x0;
        }
    }

    return vtable->Slot01(this, arRequestedSpeedC, afDirectionC, arLastStateAdjustementMadeAC,
        arGraphSpeedInput, arStateAdjustementToMakeA);
}
}   // namespace ns_AnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirection

// @f4 0x1416eba90  bsanimation/AnimationSpeedInformation.cpp:88
void AreDirectionsCloseEnough(float a_first, float a_second);

// Callback: drops its first argument and hands the two floats on to AreDirectionsCloseEnough.
void AnimationSpeedContour_AreDirectionsCloseEnoughToUseAsBin(void* a_unused, float a_first, float a_second)
{
	AreDirectionsCloseEnough(a_first, a_second);
}

// @f4 0x1416ebab0  bsanimation/AnimationSpeedInformation.cpp:305
extern char BSTScatterTableKernel_deadbeef_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount;

void* AnimationSpeedInformation_ctor(void* rcx)
{
    *(uint64_t*)((uint8_t*)rcx + 0x0c) = 0;
    ((fields::AnimationSpeedInformation *)rcx)->SpeedCountours_uiLastFree = 0;
    *(void* *)&((fields::AnimationSpeedInformation *)rcx)->SpeedCountours_pTerminator = (void*)&BSTScatterTableKernel_deadbeef_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount;
    *(uint64_t *)&((fields::AnimationSpeedInformation *)rcx)->SpeedCountours_pTable = 0;
    return rcx;
}

// @f4 0x1416ebae0  bsanimation/AnimationSpeedInformation.cpp:309
namespace ns_AnimationSpeedInformation_dtor {
// src: reasoned layout: a list at +8
struct AnimationSpeedInformation {
    void* unk00;   // 00
    char list[8];  // 08
};

void BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount();
void* BSTScatterTableBase_KillTable_BSTSmartPointer_AnimationSpeedContour(void* list, void (*visit)(), bool flag);

// src: reasoned; runs BSTScatterTableBase_KillTable_BSTSmartPointer_AnimationSpeedContour over the +8 list with the BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount visitor. Name unknown.
void* AnimationSpeedInformation_dtor(AnimationSpeedInformation* owner)
{
    return BSTScatterTableBase_KillTable_BSTSmartPointer_AnimationSpeedContour(owner->list, BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount, true);
}
}   // namespace ns_AnimationSpeedInformation_dtor

// @f4 0x1416ebd40  bsanimation/AnimationSpeedInformation.cpp:343
namespace ns_AnimationSpeedInformation_GetContourForStateMachine {
struct AnimationSpeedInformation
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t SpeedCountours_pTerminator;
    uint64_t unk20;
    void*    SpeedCountours_pTable;
    bool GetContourForStateMachine(void** key, void** out);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* out, void* key, int zero);
bool BSTScatterTableKernel_GetAt_AnimationSpeedInformation(AnimationSpeedInformation* container, void* unk, uint32_t count, void* key, void* out);

bool AnimationSpeedInformation::GetContourForStateMachine(void** arBehaviorPrependedStateMachineNameC, void** aspSpeedContour)
{
    void** keyArg = arBehaviorPrependedStateMachineNameC;
    void* keyValue = *arBehaviorPrependedStateMachineNameC;
    AnimationSpeedInformation* base = (AnimationSpeedInformation*)((uint8_t*)this + 8);
    void** outArg = aspSpeedContour;

    uint32_t count;
    BSCRC32_GenerateCRC_uint64(&count, keyValue, 0);

    if (BSTScatterTableKernel_GetAt_AnimationSpeedInformation(base, (void*)base->unk20, count, keyArg, outArg))
    {
        if (*outArg != 0)
            return true;
    }

    return false;
}
}   // namespace ns_AnimationSpeedInformation_GetContourForStateMachine

// @f4 0x1416ebde0  bsanimation/AnimationSpeedInformation.cpp:441
void LoadStringHelper_BSFixedString();

void SaveLoadBinaryHelpers_LoadFixedString(void)
{
    LoadStringHelper_BSFixedString();
    return;
}

// @f4 0x1416ebdf0  bsanimation/AnimationSpeedInformation.cpp:448
void LoadStringHelper_BSStaticStringT_260();

void SaveLoadBinaryHelpers_LoadStringA(void)
{
    LoadStringHelper_BSStaticStringT_260();
    return;
}

// @f4 0x1416ec560  bscore/BSScrapArray.inl:84
void BSTArray_ctor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(void* apThis);

void* BSScrapArray_ctor_AnimationSpeedInformationTypes(void* apThis)
{
	BSTArray_ctor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(apThis);
	return apThis;
}

// @f4 0x1416ec580  bscore/BSTArray.inl:121
namespace ns_BSTArray_ctor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSTArray.  src: RTTI (BSScrapArrayAllocator)
class Unknown_ScrapAllocator {
public:
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A requested animation speed.  src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed)
struct Unknown_RequestedSpeed {
    uint32_t value;
};

// A BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>.
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}

    float first;
    Unknown_RequestedSpeed second;
};

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Tuple* item) : item(item) {}
    Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Tuple* item;
};

// A BSTArray of speeds on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Tuple*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Tuple*>(data) + size;
        }
        return Unknown_Iterator(last);
    }
};

// A BSTArray of speeds on the scrap allocator.
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x1416ec580 (BSTArray<BSTTuple<float, RequestedSpeed>, BSScrapArrayAllocator> copy from a heap array)
    Unknown_ScrapArray(const Unknown_Array& copy);

    void Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(Unknown_Tuple));
    }
};

// Builds the array as a copy of a heap array.
Unknown_ScrapArray::Unknown_ScrapArray(const Unknown_Array& aCopy)
{
    scrapHeap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    Reserve(aCopy.size);
    for (auto& item : aCopy) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Tuple));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Tuple*>(data) + index) Unknown_Tuple(item);
        }
    }
}
}   // namespace ns_BSTArray_ctor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416ec670  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_AnimationSpeedInformationTypes_int {

struct ObjectEntry
{
    BSFixedString handle;
    uint32_t key;
    bool removed;
    bool active;
};

struct EntryPool
{
    void* allocator;
    void* allocationContext;
    void** tailLink;
    void* currentBlock;
    void* freeBlocks;
    ObjectEntry* nextEntry;
    void* firstBlock;
    uint32_t entryCount;
};

ObjectEntry* BSTObjectArena_Reserve_AnimationSpeedInformationTypes(EntryPool* pool);
BSFixedString* BSFixedString_ctor_2(BSFixedString* target, const BSFixedString* source);

uint32_t BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_int(EntryPool* pool, const BSFixedString& aP0, uint32_t aP1)
{
    ObjectEntry* entry = BSTObjectArena_Reserve_AnimationSpeedInformationTypes(pool);
    if (entry)
    {
        BSFixedString_ctor_2(&entry->handle, &aP0);
        entry->key = aP1;
        entry->removed = false;
        entry->active = true;
    }
    return pool->entryCount - 1;
}
}   // namespace ns_BSTObjectArena_Add_AnimationSpeedInformationTypes_int

// @f4 0x1416ec830  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_AnimationSpeedInformationTypes {
uint32_t ArrayPartitionRecursive_AnimationSpeedInformationTypes(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_AnimationSpeedInformationTypes(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_AnimationSpeedInformationTypes(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_AnimationSpeedInformationTypes(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_AnimationSpeedInformationTypes

// @f4 0x1416ec8c0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float speed;
};
}

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1416ec8c0
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416ec9c0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformation {
// The scrap-heap block of a BSTArray.  src: PC_PDB_2019 (layout)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->pData)[auiIndex]; }
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    uint32_t uiValue;
};
} // namespace AnimationSpeedInformationTypes

namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const {
        return arRight.First > arLeft.First;
    }
};
} // namespace TupleUtils

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor) {
    int iFound = -1;
    int iLow = 0;
    if (arArray.GetSize()) {
        int iHigh = static_cast<int>(arArray.GetSize()) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            if (!arFunctor(arArray[iMid], arValue)) {
                if (arFunctor(arValue, arArray[iMid])) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                }
            } else {
                iLow = iMid + 1;
            }
        }
    }
    if (iFound == -1) {
        iFound = iLow;
    }
    return iFound;
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> SpeedTuple;

// src: PC_PDB_2019 0x1416ec9c0
template unsigned int
FindFirstGreaterEqualSorted<SpeedTuple, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>,
                            BSScrapArrayAllocator, SpeedTuple>(
    const BSTArray<SpeedTuple, BSScrapArrayAllocator>& arArray, const SpeedTuple& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformation

// @f4 0x1416eca40  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformation_2 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1416eca40
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { float speed; };
}
typedef AnimationSpeedInformationTypes::RequestedSpeed RequestedSpeed;
typedef BSTTuple<float, RequestedSpeed> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, RequestedSpeed>&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformation_2

// @f4 0x1416ecae0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_AnimationSpeedInformationTypes {
struct Element {
    void* key;
    uint32_t id;
    uint8_t flagC;
    uint8_t flagD;
    uint16_t unk0e;
};

struct Chunk {
    Element elements[16];
    Chunk* next;
};

struct AnimationSpeedContour {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t DirectionMinA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t DirectionMaxA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t EventToReachNode;
    void* StateVariableToSet;
    uint32_t iStateToSet;
};

struct State {
    uint8_t* flag;
    AnimationSpeedContour* info;
};

struct Context {
    uint64_t unk00;
    Chunk* chunks;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Element* current;
    uint32_t remaining;
};

int BSTObjectArena_ForEach_AnimationSpeedInformationTypes(Context* context, State* aFunctor)
{
    Chunk* chunk = context->chunks;
    uint32_t remaining = context->remaining;
    Element* element = context->current;
    Element* end = &chunk->elements[16];
    int result = 1;

    if (remaining != 0) {
        do {
            --remaining;
            if (result != 1)
                break;

            AnimationSpeedContour* info = aFunctor->info;
            int value;
            if (element->key == info->StateVariableToSet
                && element->flagD != 0
                && element->flagC == 0
                && element->id == info->iStateToSet) {
                value = result;
            } else {
                value = 0;
            }
            *aFunctor->flag = (uint8_t)value;
            result = (*aFunctor->flag == 0);

            ++element;
            if (element >= end) {
                chunk = chunk->next;
                if (chunk != 0) {
                    element = chunk->elements;
                    end = &chunk->elements[16];
                }
            }
        } while (remaining != 0);
    }

    return result;
}
}   // namespace ns_BSTObjectArena_ForEach_AnimationSpeedInformationTypes

// @f4 0x1416ecb80  bscore/BSTScatterTable.h:342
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

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformation(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformation(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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

// @f4 0x1416ecbf0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_AnimationSpeedInformation {
// BSTScatterTableKernel_GetAt_AnimationSpeedInformation: looks a 64-bit key up in the chain of the bucket of the given hash in a scatter table; when it is
// there, assigns its value (a reference-counted pointer) to the caller's. Returns whether it was found.
// The table is a private stand-in of BSTScatterTable (field names after CommonLibF4 BSTHashMap.h); the counted object
// and its pointer are private stand-ins (BSTSmartPointer-style: the last release deletes the object).

class AnimationSpeedContour
{
public:
    virtual ~AnimationSpeedContour();

    long uiRefCount;
};

template <class T>
class CountedPointer
{
public:
    CountedPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old)
        {
            if (ptr)
                _InterlockedIncrement(&ptr->uiRefCount);
            _ptr = ptr;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
        return *this;
    }

    CountedPointer& operator=(const CountedPointer& other) { return *this = other._ptr; }

    T* _ptr;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        CountedPointer<AnimationSpeedContour> value;
        Entry* next;
    };

    bool BSTScatterTableKernel_GetAt_AnimationSpeedInformation(Entry* table, uint32_t hash, const uint64_t& key, CountedPointer<AnimationSpeedContour>& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
};

bool ScatterTable::BSTScatterTableKernel_GetAt_AnimationSpeedInformation(Entry* apTable, uint32_t auiHashValue, const uint64_t& aKey,
                                 CountedPointer<AnimationSpeedContour>& aValue) const
{
    Entry* result = 0;
    if (apTable)
    {
        Entry* entry = &apTable[auiHashValue & (capacity - 1)];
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
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationSpeedInformation

// @f4 0x1416ecc90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_AnimationSpeedContour_32 {
// BSTScatterTableBase_KillTable_AnimationSpeedContour_32: empties a scatter table keyed by fixed strings that keeps its entries in a fixed block inside the
// table: hands each entry in use (its key and value) to the callback, marks it free and destroys its key; when asked,
// also lets go of the entry block. Every slot is free afterwards. The table is a private stand-in of BSTScatterTable
// (field names after CommonLibF4 BSTHashMap.h); BSFixedString's destructor is bound by name.

class BSFixedString
{
public:
    ~BSFixedString();

    uint8_t unknown000[0x8];
};

class ScatterTable
{
public:
    struct Pair
    {
        BSFixedString key;
        void* value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    typedef void (*EntryCallback)(BSFixedString* key, void** value);

    void BSTScatterTableBase_KillTable_AnimationSpeedContour_32(EntryCallback callback, bool release);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    unsigned char unknown010[0x308];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_AnimationSpeedContour_32(EntryCallback aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                aFunctor(&entry->pair.key, &entry->pair.value);
                entry->next = 0;
                entry->pair.~Pair();
            }
            ++entry;
        }
        if (abFreeMemory)
        {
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
}   // namespace ns_BSTScatterTableBase_KillTable_AnimationSpeedContour_32

// @f4 0x1416ecd30  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}


// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr
{
    RefCountedObject* object;

    ~RefCountedPtr()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void BSTScatterTableBase_KillTable_BSTSmartPointer_AnimationSpeedContour(HashTable* table, HashEntryVisitor aFunctor, bool abFreeMemory)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                aFunctor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (abFreeMemory) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416ece20  bsanimation/AnimationSpeedInformation.cpp:410
namespace ns_LoadStringHelper_BSStaticStringT_260 {
class NiBinaryStream
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual int64_t Read(void* buffer, uint64_t size);     // +0x28

    void LoadStringHelper_BSStaticStringT_260(void* out);

    int64_t m_uiAbsoluteCurrentPos;                                      // 0x08
};

struct ScrapBuffer
{
    void* data;
};

void MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* self) throw();

void MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* self, uint32_t size, uint32_t alignment) throw();

void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(void* out, const char* text) throw();
extern const char str_empty[];

void NiBinaryStream::LoadStringHelper_BSStaticStringT_260(void* arString)
{
    uint8_t length = 0;
    m_uiAbsoluteCurrentPos += Read(&length, 1);
    if (!length)
    {
        BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(arString, str_empty);
        return;
    }
    ScrapBuffer stringBuffer;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&stringBuffer, length, 8);
    char* data = (char*)stringBuffer.data;
    uint32_t n = length;
    m_uiAbsoluteCurrentPos += Read(data, n);
    BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(arString, data);
    MemoryManager_AutoScrapBuffer_dtor(&stringBuffer);
}
}   // namespace ns_LoadStringHelper_BSStaticStringT_260

// @f4 0x1416ecf80  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_unsigned_char {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamLoad_unsigned_char(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, auiNumEls);
}
}   // namespace ns_NiBinaryStreamLoad_unsigned_char

// @f4 0x1416ecfa0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_char {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamSave_char(NiBinaryStream* os, const void* pValue, unsigned int uiNumEls)
{
	os->m_uiAbsoluteCurrentPos += os->Op(pValue, uiNumEls);
}
}   // namespace ns_NiBinaryStreamSave_char

// @f4 0x1416ecfc0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_unsigned_char {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiBinaryStreamSave_unsigned_char(NiBinaryStream* os, const void* pValue, unsigned int uiNumEls)
{
	os->m_uiAbsoluteCurrentPos += os->Op(pValue, uiNumEls);
}
}   // namespace ns_NiBinaryStreamSave_unsigned_char

// @f4 0x1416ecfe0  gamebryo/corelibs/nisystem/NiBinaryStream.h:158
namespace ns_NiStreamLoadBinary_char_NiBinaryStream_uint {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual __int64 Op(void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiStreamLoadBinary_char_uint(NiBinaryStream* binstream, void* value, unsigned int uiNumEls)
{
	binstream->m_uiAbsoluteCurrentPos += binstream->Op(value, uiNumEls);
}
}   // namespace ns_NiStreamLoadBinary_char_NiBinaryStream_uint

// @f4 0x1416ed000  gamebryo/corelibs/nisystem/NiBinaryStream.h:151
namespace ns_NiStreamLoadBinary_unsigned_char_NiBinaryStream {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t m_uiAbsoluteCurrentPos;

    void NiStreamLoadBinary_unsigned_char_NiBinaryStream(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void NiBinaryStream::NiStreamLoadBinary_unsigned_char_NiBinaryStream(void* value)
{
    m_uiAbsoluteCurrentPos += Read(value, 1);
}
}   // namespace ns_NiStreamLoadBinary_unsigned_char_NiBinaryStream

// @f4 0x1416ed020  gamebryo/corelibs/nisystem/NiBinaryStream.h:171
namespace ns_NiStreamSaveBinary_char_NiBinaryStream {
struct NiBinaryStream
{
	virtual void F0();
	virtual void F1();
	virtual void Seek();
	virtual void GetPosition();
	virtual void GetBufferInfo();
	virtual void DoRead();
	virtual __int64 Op(const void* apBuffer, unsigned __int64 auiSize);
	__int64 m_uiAbsoluteCurrentPos;
};

void NiStreamSaveBinary_char(NiBinaryStream* binstream, const void* value, unsigned int uiNumEls)
{
	binstream->m_uiAbsoluteCurrentPos += binstream->Op(value, uiNumEls);
}
}   // namespace ns_NiStreamSaveBinary_char_NiBinaryStream

// @f4 0x1416ed040  gamebryo/corelibs/nisystem/NiBinaryStream.h:164
namespace ns_NiStreamSaveBinary_unsigned_char_NiBinaryStream {
// A byte stream.  src: reasoned name
struct NiBinaryStream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual void DoRead();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t m_uiAbsoluteCurrentPos;

    void NiStreamSaveBinary_unsigned_char_NiBinaryStream(void* buffer);
};

// Reads 1 bytes and moves on by what was read.
void NiBinaryStream::NiStreamSaveBinary_unsigned_char_NiBinaryStream(void* value)
{
    m_uiAbsoluteCurrentPos += Read(value, 1);
}
}   // namespace ns_NiStreamSaveBinary_unsigned_char_NiBinaryStream

// @f4 0x1416ed060  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_AnimationSpeedInformationTypes {
uint32_t ArrayPartitionRecursive_AnimationSpeedInformationTypes(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_AnimationSpeedInformationTypes(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_AnimationSpeedInformationTypes(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_AnimationSpeedInformationTypes(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_AnimationSpeedInformationTypes(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_AnimationSpeedInformationTypes(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_AnimationSpeedInformationTypes

// @f4 0x1416ed1b0  bsanimation/AnimationSpeedInformation.cpp:399
namespace ns_SaveStringHelper_BSFixedString {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void* BSFixedString_QString(void* self);

struct Cls {
    void** vtbl;
    uint8_t unk08[8];
};

extern "C" void SaveStringHelper_BSFixedString(Cls* self, void* arStringC)
{
    uint8_t flag;
    if (BSFixedString_QLength(arStringC)) {
        flag = static_cast<uint8_t>(BSFixedString_QLength(arStringC) + 1);
    } else {
        flag = 0;
    }
    void** vtbl = self->vtbl;
    uint64_t r = reinterpret_cast<NiBinaryStream*>(self)->DoWrite(&flag, 1);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += r;
    if (flag != 0) {
        void* p = BSFixedString_QString(arStringC);
        uint64_t r2 = reinterpret_cast<NiBinaryStream*>(self)->DoWrite(p, flag);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8) += r2;
    }
}
}   // namespace ns_SaveStringHelper_BSFixedString

// @f4 0x1416ed230  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_AnimationSpeedInformation {

extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct AnimationSpeedContour {
    virtual ~AnimationSpeedContour();
    volatile long refCount;
};

struct SmartPtr {
    AnimationSpeedContour* ptr;

    __forceinline void InitFrom(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }

    __forceinline void Assign(const SmartPtr& o) {
        AnimationSpeedContour* old = ptr;
        AnimationSpeedContour* np = o.ptr;
        if (np != old) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                delete old;
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_AnimationSpeedContour(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const SmartPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    BSFixedString key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value.InitFrom(newValue);
        next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1416ed230
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_AnimationSpeedContour(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_AnimationSpeedContour(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationSpeedInformation

// @f4 0x1416ed3e0  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_AnimationSpeedInformation(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_AnimationSpeedInformation(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationSpeedInformation(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(table);
    }
}

// @f4 0x1416ed470  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AnimationSpeedInformation {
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
RecordArray* BSTArray_ctor_AnimationSpeedInformation(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_AnimationSpeedInformation

// @f4 0x1416ed5f0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {
extern "C" void BSFixedString_ctor_2(void* self);

struct Cls {
    void* vtable;
    void* ref;
};

struct RefCounted {
    uint64_t unk00;
    volatile long refCount;
};

extern "C" Cls* BSTScatterTableDefaultKVStorage_ctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(Cls* self, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(self);
    self->ref = *aValue;
    void* p = *aValue;
    if (p != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted*>(p)->refCount);
    }
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416ed630  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* data;
};

struct AnimationSpeedContour {
    void** vtable;
    volatile long refCount;
};

struct Target {
    BSFixedString str;
    AnimationSpeedContour* ptr;
    void* unk10;
};

extern "C" Target* BSTScatterTableEntry_ctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(Target* self, void* apNext, const void* aKey, AnimationSpeedContour** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    AnimationSpeedContour* obj = *aValue;
    self->ptr = obj;
    AnimationSpeedContour* obj2 = *aValue;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->refCount);
    }
    self->unk10 = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416ed770  bsanimation/AnimationSpeedInformation.h:115
namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_BSFixedString {
void BSFixedString_ctor_2(void* object, void* source);

struct AnimationStateAdjustment {
    void* unk00;          // 00
    unsigned int value;   // 08
    unsigned char flagA;  // 0c
    unsigned char flagB;  // 0d
};

// src: reasoned; copies the base part (BSFixedString_ctor_2), then clears the value and flags; returns the object. Name unknown.
AnimationStateAdjustment* AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_BSFixedString(AnimationStateAdjustment* object, void* arEventNameC)
{
    BSFixedString_ctor_2(object, arEventNameC);
    object->value = 0;
    object->flagA = 0;
    object->flagB = 0;
    return object;
}
}   // namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_BSFixedString

// @f4 0x1416ed7a0  bsanimation/AnimationSpeedInformation.h:112
namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_int {
// A shared, interned game string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

namespace AnimationSpeedInformationTypes {
// Two flags: not applied yet, enabled.  src: reasoned (stored as one 16-bit 0x100)
struct AdjustmentFlags {
    AdjustmentFlags() : applied(false), enabled(true) {}

    bool applied;
    bool enabled;
};

// A speed adjustment for one animation state.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AnimationStateAdjustment {
    AnimationStateAdjustment(const BSFixedString& stateName, int adjustment);

    BSFixedString stateName;
    int adjustment;
    AdjustmentFlags flags;
};

// src: modding community (Buffout 4 PDB)
AnimationStateAdjustment::AnimationStateAdjustment(const BSFixedString& stateName, int adjustment) :
    stateName(stateName), adjustment(adjustment)
{
}
}
}   // namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_int

// @f4 0x1416ed7e0
namespace ns_BSScrapArray_dtor_AnimationSpeedInformationTypes {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_AnimationSpeedInformationTypes();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_AnimationSpeedInformationTypes()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_dtor_AnimationSpeedInformationTypes

// @f4 0x1416ed810  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416ed840  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationSpeedInformation {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_AnimationSpeedInformation();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::BSTArray_dtor_AnimationSpeedInformation()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_AnimationSpeedInformation

// @f4 0x1416ed940  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_AnimationSpeedContour {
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

void BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_32(NamedScatterEntry* entry, void** value);
void BSFixedString_dtor(NamedScatterEntry* key);  // BSFixedString destructor

// src: reasoned name (destroys every used slot and empties the table)
void BSTScatterTableBase_dtor_AnimationSpeedContour(NamedScatterTable* table)
{
    NamedScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_32(entry, &entry->value);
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
}   // namespace ns_BSTScatterTableBase_dtor_AnimationSpeedContour

// @f4 0x1416eda00
namespace ns_BSTScatterTableDefaultKVStorage_dtor_AnimationSpeedContour {
// An object holding a counted pointer at +0x8.  src: reasoned name
struct Holder {
    char unknown000[0x8];
    RefObject* object;

    void BSTScatterTableDefaultKVStorage_dtor_AnimationSpeedContour();
};

void BSFixedString_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSTScatterTableDefaultKVStorage_dtor_AnimationSpeedContour()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSFixedString_dtor(this);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_AnimationSpeedContour

// @f4 0x1416eda40  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_AnimationSpeedContour {
struct AnimationSpeedContour {
    virtual void Destroy(unsigned flags);
    volatile long references;
};


struct NamedResource {
    FixedString name;
    AnimationSpeedContour* object;
    void* cachedData;
};

extern "C" void BSFixedString_dtor(FixedString*);

void BSTScatterTableEntry_dtor_AnimationSpeedContour(NamedResource* resource)
{
    resource->cachedData = 0;
    AnimationSpeedContour* object = resource->object;
    if (object && _InterlockedDecrement(&object->references) == 0)
        object->Destroy(1);
    BSFixedString_dtor(&resource->name);
}
}   // namespace ns_BSTScatterTableEntry_dtor_AnimationSpeedContour

// @f4 0x1416edae0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_AnimationSpeedInformation {
// A reference-counted object; slot 0 is its deleting destructor.
struct AnimationSpeedContour {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    AnimationSpeedContour* object;

    SmartPointer* BSTSmartPointer_operator_assign_AnimationSpeedInformation(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_AnimationSpeedInformation(const SmartPointer& aRhs)
{
    AnimationSpeedContour* newObject = aRhs.object;
    AnimationSpeedContour* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AnimationSpeedInformation

// @f4 0x1416edb20  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_AnimationSpeedInformation_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_AnimationSpeedInformation_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x1416edc40
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_AnimationSpeedContour {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_AnimationSpeedContour(void* apArg1, int apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_IBSTCreator_AnimationSpeedContour

// @f4 0x1416edca0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);
void BSFixedString_dtor(FixedString* string);

struct AnimationSpeedContour
{
    virtual void* Destroy(uint32_t flags);

    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            Destroy(1);
    }
};

struct NamedObject
{
    FixedString name;
    AnimationSpeedContour* object;
    void* association;

    NamedObject* BSTScatterTableEntry_scalar_deleting_dtor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(uint32_t destructionFlags);
};

NamedObject* NamedObject::BSTScatterTableEntry_scalar_deleting_dtor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(uint32_t destructionFlags)
{
    association = 0;
    if (object)
        object->Release();
    BSFixedString_dtor(&name);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416edd20
namespace ns_BSTSmartPointer_scalar_deleting_dtor_AnimationSpeedContour {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

struct AnimationSpeedContour;
struct ReferencedObjectDispatch
{
    void (*Destroy)(AnimationSpeedContour* object, uint32_t deleteFlags);
};

struct AnimationSpeedContour
{
    const ReferencedObjectDispatch* dispatch;
    volatile long referenceCount;
};

struct ObjectReference
{
    AnimationSpeedContour* object;

    void Release()
    {
        AnimationSpeedContour* current = object;
        if (current && !_InterlockedDecrement(&current->referenceCount))
            current->dispatch->Destroy(current, 1);
    }

    ObjectReference* BSTSmartPointer_scalar_deleting_dtor_AnimationSpeedContour(uint32_t deleteFlags);
};

ObjectReference* ObjectReference::BSTSmartPointer_scalar_deleting_dtor_AnimationSpeedContour(uint32_t deleteFlags)
{
    Release();
    if (deleteFlags & 1)
        ReleaseMemory(this);
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_AnimationSpeedContour

// @f4 0x1416edd90
namespace ns_AnimationSpeedContour_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AnimationSpeedContour_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AnimationSpeedContour_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AnimationSpeedContour_dtor(apArg1, apArg2);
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
}   // namespace ns_AnimationSpeedContour_scalar_deleting_dtor

// @f4 0x1416ede00  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
// The same machine code as BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>,BSScrapArrayAllocator>::Add(BSTPoint2<int,BSTPointDefaultOps<int>>&) (0x140d4ada0); the declarations below are named after that copy's types.

// BSTPoint2<int,BSTPointDefaultOps<int>>
struct BSTPoint2IntBSTPointDefaultOpsInt {
    BSTPoint2IntBSTPointDefaultOpsInt(const BSTPoint2IntBSTPointDefaultOpsInt& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTPoint2<int,BSTPointDefaultOps<int>>, BSScrapArrayAllocator>
struct BSTPoint2IntBSTPointDefaultOpsIntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(const BSTPoint2IntBSTPointDefaultOpsInt& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTPoint2IntBSTPointDefaultOpsIntArrayScrap::BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator(const BSTPoint2IntBSTPointDefaultOpsInt& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTPoint2IntBSTPointDefaultOpsInt));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTPoint2IntBSTPointDefaultOpsInt*>(data)[index]) BSTPoint2IntBSTPointDefaultOpsInt(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416ede70  bscore/BSTArray.inl:584
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_AnimationSpeedContour(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement((&(*value)->refCount));
            }
        }
    }
    return index;
}

// @f4 0x1416edee0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
class ScrapHeap;

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSScrapArrayAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416edf20  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationSpeedContour {
struct BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationSpeedContour

// @f4 0x1416edf60  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationSpeedContour {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_AnimationSpeedContour(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_AnimationSpeedContour

// @f4 0x1416edfb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_float_AnimationSpeedInformationTypes_RequestedSpeed(bool enable);
};

void NiCamera::BSTArray_Clear_float_AnimationSpeedInformationTypes_RequestedSpeed(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416edfe0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationSpeedInformation {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationSpeedInformation

// @f4 0x1416ee010  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AnimationSpeedContour {
struct AnimationSpeedContour
{
    virtual void DeleteThis(uint32_t freeMemory);
    volatile long refCount;
};

struct RefArray
{
    AnimationSpeedContour** entries;
    uint32_t unknown08;
    uint32_t unknown0c;
    uint32_t count;

    void BSTArray_Clear_AnimationSpeedContour(bool freeStorage);
};

void BSTArrayHeapAllocator_Deallocate(RefArray* array);

// Releases every reference held by the array, optionally freeing its storage, and empties it.
void RefArray::BSTArray_Clear_AnimationSpeedContour(bool abFreeMemory)
{
    AnimationSpeedContour** entry = entries;
    if (entry)
    {
        if (count)
        {
            size_t remaining = count;
            do
            {
                AnimationSpeedContour* object = *entry;
                if (object && _InterlockedDecrement(&object->refCount) == 0)
                {
                    object->DeleteThis(1);
                }
                ++entry;
                --remaining;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            BSTArrayHeapAllocator_Deallocate(this);
        }
        count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AnimationSpeedContour

// @f4 0x1416ee0c0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_AnimationSpeedContour {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_AnimationSpeedContour(TargetObject* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == NULL)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement(&(*aValue)->refCount);
    apEntry->unknown010 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmartPointer_AnimationSpeedContour

// @f4 0x1416ee110  bssystem/bstcreatefactory.h:79
namespace ns_BSTCreateFactoryManager_BSFixedString_AnimationSpeedContour_32_Create {
struct BSFixedString;
struct AnimationSpeedContourManager;
struct AnimationSpeedContour;

struct AnimationSpeedContourVTable {
    void* destructor;
    AnimationSpeedContour* (__fastcall *Create)(AnimationSpeedContour* contour);  // src: PDB 1.10.155
};

struct AnimationSpeedContour {
    AnimationSpeedContourVTable* vftable;
};

AnimationSpeedContourManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();  // BSTSingletonImplicit<...>::QInstance  // src: PDB 1.10.155
AnimationSpeedContour* BSTFactoryManager_GetFactory_AnimationSpeedContour(AnimationSpeedContourManager* manager, const BSFixedString* identifier);  // BSTFactoryManager<...>::GetFactory  // src: PDB 1.10.155

// BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>::Create  // src: PDB 1.10.155
AnimationSpeedContour* BSTCreateFactoryManager_BSFixedString_AnimationSpeedContour_32_Create(const BSFixedString* arIdentifier)
{
    AnimationSpeedContour* contour = BSTFactoryManager_GetFactory_AnimationSpeedContour(BSTSingletonImplicit_QInstance_AnimationSpeedContour(), arIdentifier);
    AnimationSpeedContour* result = contour;
    if (contour != nullptr)
        result = contour->vftable->Create(contour);
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_AnimationSpeedContour_32_Create

// @f4 0x1416ee160  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_AnimationSpeedContour(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// @f4 0x1416ee1c0  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_AnimationSpeedContour {
struct AnimationSpeedContour
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void BSTScatterTableKernel_DestructEntry_AnimationSpeedContour(void** apEntry)
{
	apEntry[2] = 0;
	AnimationSpeedContour* pObject = static_cast<AnimationSpeedContour*>(apEntry[1]);
	if (pObject && !_InterlockedDecrement(&pObject->uiRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apEntry)->~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_AnimationSpeedContour

// @f4 0x1416ee220  bscore/BSTArray.inl:1452
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_AnimationSpeedContour(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}

// @f4 0x1416ee280  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_AnimationSpeedContour {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_AnimationSpeedInformation(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_AnimationSpeedInformation(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_AnimationSpeedContour(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_AnimationSpeedContour

// @f4 0x1416ee2e0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformation_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformation_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformation_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformation_2

// @f4 0x1416ee340  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_AnimationSpeedInformation_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_AnimationSpeedInformation_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_AnimationSpeedInformation_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AnimationSpeedInformation_2

// @f4 0x1416ee3a0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_AnimationSpeedContour_32 {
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_AnimationSpeedContour_32

// @f4 0x1416ee440  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
// BSTSmartPointer<AnimationSpeedContour>, ...>, 8>::GetAtImpl  // src: PDB 1.10.155

struct AnimationSpeedContour;

struct SmartPtr {
	void* object;
};

struct ScatterTableBase {
	char pad[0x20];
	void* pTable;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t data, uint32_t seed);

// BSTScatterTableKernel<...>::GetAt<BSTSmartPointer<AnimationSpeedContour> >  // src: PDB 1.10.155
bool BSTScatterTableKernel_GetAt_AnimationSpeedInformation(ScatterTableBase* table, void* pTable, uint32_t hash,
	const BSFixedString* key, SmartPtr* value);

bool BSTScatterTableBase_GetAtImpl_AnimationSpeedContour(ScatterTableBase* self, const BSFixedString* aKey, SmartPtr* aValue) {
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)aKey->pData, 0);
	return BSTScatterTableKernel_GetAt_AnimationSpeedInformation(self, self->pTable, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416ee4a0  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_AnimationSpeedContour {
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
}   // namespace ns_BSTFactoryManager_GetFactory_AnimationSpeedContour

// @f4 0x1416ee530  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<AnimationSpeedContour,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerAnimationSpeedContourBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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

// @f4 0x1416ee610  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_float_AnimationSpeedInformationTypes_RequestedSpeed {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_float_AnimationSpeedInformationTypes_RequestedSpeed(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_float_AnimationSpeedInformationTypes_RequestedSpeed(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_float_AnimationSpeedInformationTypes_RequestedSpeed

// @f4 0x1416ee670  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_32 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_32()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_32

// @f4 0x1416ee680  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416ee690  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_AnimationSpeedContour {
// src: PC_PDB_2019 0x1416ee690
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<AnimationSpeedContour>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class AnimationSpeedContour;
class BSFixedString { const char* m_data; };

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_AnimationSpeedContour_32;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_AnimationSpeedContour_32), pEntries(0) {}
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

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<AnimationSpeedContour>, 32, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_AnimationSpeedContour;
extern uint32_t BSTSingletonImplicit_local_static_guard_AnimationSpeedContour;
extern FactoryInstance BSTSingletonImplicit_instance_AnimationSpeedContour;
void atexit_BSTSingletonImplicit_instance_AnimationSpeedContour();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_AnimationSpeedContour;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_AnimationSpeedContour, 1, 0);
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
                uiBarrier = BSTSingletonImplicit_initBarrier_AnimationSpeedContour;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_AnimationSpeedContour & 1))
    {
        BSTSingletonImplicit_local_static_guard_AnimationSpeedContour |= 1;
        new (&BSTSingletonImplicit_instance_AnimationSpeedContour) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_AnimationSpeedContour);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_AnimationSpeedContour = 2;
    }
    return BSTSingletonImplicit_instance_AnimationSpeedContour;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_AnimationSpeedContour

// @f4 0x1416ee810  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_AnimationSpeedInformation_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_AnimationSpeedInformation_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount

// @f4 0x1416ee920  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_AnimationSpeedContour {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_AnimationSpeedContour(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_AnimationSpeedContour(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_AnimationSpeedContour

// @f4 0x1416ee970  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_AnimationSpeedInformation_2 {
struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_AnimationSpeedInformation_2(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationSpeedInformation_2

// @f4 0x1416eeac0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_AnimationSpeedInformation_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_AnimationSpeedInformation(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(HashMap* map);

void BSTScatterTableBase_SetAtImpl_AnimationSpeedInformation_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AnimationSpeedInformation(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_AnimationSpeedContour_BSTSmartPointerIntrusiveRefCount(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AnimationSpeedInformation_2

// @f4 0x142ae0d00  bscore/bscoremath.h:53
extern float DEG_1_AnimationSpeedInformation;
extern float DEG_120_AnimationSpeedInformation;

// Derives one global setting from another at startup.
void init_DEG_120_AnimationSpeedInformation()
{
    DEG_120_AnimationSpeedInformation = DEG_1_AnimationSpeedInformation * 120.0f;
}

// @f4 0x142ae0d20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AnimationSpeedInformation {
extern float DEG_1_AnimationSpeedInformation;
extern float DEG_15_AnimationSpeedInformation;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformation()
{
    DEG_15_AnimationSpeedInformation = DEG_1_AnimationSpeedInformation * 15.0f;
}
}   // namespace ns_init_DEG_15_AnimationSpeedInformation

// @f4 0x142ae0d40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationSpeedInformation {
extern float DEG_TO_RAD_AnimationSpeedInformation;
extern float DEG_1_AnimationSpeedInformation;

void init_DEG_1_AnimationSpeedInformation()
{
    DEG_1_AnimationSpeedInformation = DEG_TO_RAD_AnimationSpeedInformation;
}
}   // namespace ns_init_DEG_1_AnimationSpeedInformation

// @f4 0x142ae0d60  bscore/bscoremath.h:52
namespace ns_init_DEG_90_AnimationSpeedInformation {
extern float DEG_1_AnimationSpeedInformation;
extern float DEG_90_AnimationSpeedInformation;

// Derives one global setting from another at startup.
void init_DEG_90_AnimationSpeedInformation()
{
    DEG_90_AnimationSpeedInformation = DEG_1_AnimationSpeedInformation * 90.0f;
}
}   // namespace ns_init_DEG_90_AnimationSpeedInformation

// @f4 0x142ae0d80  bsanimation/AnimationSpeedInformation.cpp:18
extern float DEG_90_AnimationSpeedInformation;
extern float fMaxDirectionAngleDifferenceToConsiderForSpeedSC;

void init_fMaxDirectionAngleDifferenceToConsiderForSpeedSC()
{
    fMaxDirectionAngleDifferenceToConsiderForSpeedSC = DEG_90_AnimationSpeedInformation;
}

// @f4 0x142ae0da0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC {
extern float DEG_15_AnimationSpeedInformation;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformation = DEG_15_AnimationSpeedInformation;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC

// @f4 0x142bfc780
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
extern void* fSameBinAdjustmentFactorS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSameBinAdjustment:Animation" (the key of the setting at fSameBinAdjustmentFactorS)
void DestroyINISetting_fSameBinAdjustment_Animation()
{
	fSameBinAdjustmentFactorS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSameBinAdjustmentFactorS));
	Setting_dtor(&fSameBinAdjustmentFactorS);
}

// @f4 0x142bfc7c0
namespace ns_atexit_BSTSingletonImplicit_instance_AnimationSpeedContour {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_AnimationSpeedInformation;
void BSTScatterTableBase_dtor_AnimationSpeedContour(void *object);

void atexit_BSTSingletonImplicit_instance_AnimationSpeedContour() { BSTScatterTableBase_dtor_AnimationSpeedContour(&instance_at_8_AnimationSpeedInformation); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_AnimationSpeedContour
