// Functions of bsdevices/BSRumble in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>
#include "Setting.h"
#include "enums/Rumble.h"

// @f4 0x141b25df0  bsdevices/BSRumble.cpp:323
namespace ns_Rumble_AutoRumblePause_ctor {
extern "C" int32_t AutoRumblePauseObjCount;
extern "C" void XInputSetState_2(void* a, void* b);

// src: reasoned name
struct AutoRumblePause
{
    uint8_t m_auGap00[8];
};

// A one-word state block passed to the initialiser.  src: reasoned name
struct State
{
    int32_t m_nValue;
};

// src: reasoned name
AutoRumblePause* Rumble_AutoRumblePause_ctor(AutoRumblePause* self)
{
    ++AutoRumblePauseObjCount;
    State state = {};
    XInputSetState_2(NULL, &state);
    return self;
}
}   // namespace ns_Rumble_AutoRumblePause_ctor

// @f4 0x141b25e20  bsdevices/BSRumble.cpp:330
namespace ns_Rumble_AutoRumblePause_dtor {
extern uint32_t AutoRumblePauseObjCount;

void Rumble_AutoRumblePause_dtor()
{
    if (AutoRumblePauseObjCount != 0) {
        AutoRumblePauseObjCount--;
    }
}
}   // namespace ns_Rumble_AutoRumblePause_dtor

// @f4 0x141b25e40  bsdevices/BSRumble.cpp:78
extern uint32_t uiCurrentContinuous;

void Rumble_InitSDM()
{
    uiCurrentContinuous = 0;
}

// @f4 0x141b25e60  bsdevices/BSRumble.cpp:84
namespace ns_Rumble_KillSDM {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);

extern "C" BSSpinLock RumbleLock;
extern "C" BSTArrayHeapAllocator BigMotorDiscreteA;
extern "C" uint32_t BigMotorDiscreteA_iSize;
extern "C" BSTArrayHeapAllocator SmallMotorDiscreteA;
extern "C" uint32_t SmallMotorDiscreteA_iSize;
extern "C" BSTArrayHeapAllocator BigMotorContinuousA;
extern "C" uint32_t BigMotorContinuousA_iSize;
extern "C" BSTArrayHeapAllocator SmallMotorContinuousA;
extern "C" uint32_t SmallMotorContinuousA_iSize;
extern "C" BSTArrayHeapAllocator BigMotorPatternA;
extern "C" uint32_t BigMotorPatternA_iSize;
extern "C" BSTArrayHeapAllocator SmallMotorPatternA;
extern "C" uint32_t SmallMotorPatternA_iSize;
extern "C" volatile long RumbleLock_uiLockCount;

extern "C" void Rumble_KillSDM()
{
    BSSpinLock_Lock(&RumbleLock, 0);

    if (BigMotorDiscreteA.data != nullptr) {
        BigMotorDiscreteA.Deallocate();
        BigMotorDiscreteA_iSize = 0;
    }
    if (SmallMotorDiscreteA.data != nullptr) {
        SmallMotorDiscreteA.Deallocate();
        SmallMotorDiscreteA_iSize = 0;
    }
    if (BigMotorContinuousA.data != nullptr) {
        BigMotorContinuousA.Deallocate();
        BigMotorContinuousA_iSize = 0;
    }
    if (SmallMotorContinuousA.data != nullptr) {
        SmallMotorContinuousA.Deallocate();
        SmallMotorContinuousA_iSize = 0;
    }
    if (BigMotorPatternA.data != nullptr) {
        BigMotorPatternA.Deallocate();
        BigMotorPatternA_iSize = 0;
    }
    if (SmallMotorPatternA.data != nullptr) {
        SmallMotorPatternA.Deallocate();
        SmallMotorPatternA_iSize = 0;
    }

    long expected = RumbleLock_uiLockCount;
    if (expected - 1 == 0) {
        RumbleLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&RumbleLock_uiLockCount, 0, expected);
    } else {
        _InterlockedDecrement(&RumbleLock_uiLockCount);
    }
}
}   // namespace ns_Rumble_KillSDM

// @f4 0x141b25f50  bsdevices/BSRumble.cpp:100
namespace ns_Rumble_AddContinuousRumble {
struct Entry_1b25f50 {
    float val;
    uint32_t id;
};

struct Arr_1b25f50 {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

extern BSSpinLock RumbleLock;
extern uint32_t uiCurrentContinuous;
extern Arr_1b25f50 SmallMotorContinuousA;
extern Arr_1b25f50 BigMotorContinuousA;

uint32_t __fastcall target(uint32_t aeType, float afIntensity) {
    RumbleLock.Lock();
    uint32_t id = uiCurrentContinuous;
    Entry_1b25f50 ctemp = { afIntensity, id };
    Entry_1b25f50* slot = 0;
    if (aeType == Rumble::SMALL_MOTOR) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&SmallMotorContinuousA.alloc);
        uint32_t idx = SmallMotorContinuousA.base.AddUninitialized(functor, SmallMotorContinuousA.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(SmallMotorContinuousA.alloc.data) + idx;
        }
    } else {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&BigMotorContinuousA.alloc);
        uint32_t idx = BigMotorContinuousA.base.AddUninitialized(functor, BigMotorContinuousA.alloc.capacity, sizeof(Entry_1b25f50));
        if (idx != static_cast<uint32_t>(-1)) {
            slot = static_cast<Entry_1b25f50*>(BigMotorContinuousA.alloc.data) + idx;
        }
    }
    if (slot) {
        *slot = ctemp;
    }
    ++uiCurrentContinuous;
    RumbleLock.Unlock();
    return id;
}
}   // namespace ns_Rumble_AddContinuousRumble

// @f4 0x141b26490  bsdevices/BSRumble.cpp:184
extern unsigned char bRumble;
void Rumble_SetRumble(unsigned char value)
{
    bRumble = value;
}

// @f4 0x141b268c0  bsdevices/bsrumble_xinput.cpp:53
namespace ns_Rumble_PauseRumble {
// The vibration record XInput takes: two 16-bit motor speeds.
// src: reasoned name (XINPUT_VIBRATION layout at the call site)
struct XInputVibration {
    unsigned short left;   // 0x00
    unsigned short right;  // 0x02
};

extern "C" unsigned long XInputSetState_2(unsigned long userIndex, XInputVibration* vibration);

// Stops the first controller's vibration by sending it an empty record.
// src: reasoned name (XInputSetState wrapper; see the other callers of the
// import thunk, which fill the same two 16-bit fields)
void XInput_StopVibration()
{
    XInputVibration XInput = {};
    XInputSetState_2(0, &XInput);
}
}   // namespace ns_Rumble_PauseRumble

// @f4 0x141b268f0  bsdevices/bsrumble_xinput.cpp:31
// The object reached through the lookup.
struct Object
{
    void** vtable;            // 0x00
};

extern "C" uint32_t uiLeftMotorMax;
extern "C" uint32_t uiRightMotorMax;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern "C" Object* BSInputDeviceManager_QGamepad(void* global);

// Scales the two inputs and forwards them to the looked-up object.
extern "C" void PlatformRumble(float x, float y)
{
    uint16_t a = (uint16_t)((float)uiLeftMotorMax * x);
    uint16_t b = (uint16_t)((float)uiRightMotorMax * y);

    Object* object = BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
    if (object != 0)
        ((void (*)(Object*, float, float))object->vtable[6])(object, (float)a, (float)b);
}

// @f4 0x141b26c50  bsdevices/BSRumble.cpp:264
struct Pair
{
    float value;    // 0x00
    float time;     // 0x04
};

struct PairArray
{
    Pair* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    BSTArrayBase base;          // 0x10

    Pair* begin() { return base.size == 0 ? 0 : data; }
    Pair* end() { return base.size == 0 ? 0 : data + base.size; }

    Pair* Erase(Pair* it)
    {
        uint32_t size = base.size;
        uint32_t index = (uint32_t)(it - data);
        uint32_t count = 1;
        uint32_t remaining = size - index - 1;
        if (remaining < count)
            count = remaining;
        base.MoveItems(data, index, size - count, count, sizeof(Pair));
        --base.size;
        if (base.size == 0)
            return 0;
        return data + index;
    }
};

// Tracks the maximum value and ages every entry, dropping the ones that run out.
void BSRumble_lambda_586e44e5_operator_call(const float* decay, float* maxValue, PairArray* array)
{
    Pair* it = array->base.size == 0 ? 0 : array->data;
    while (it != (array->base.size == 0 ? 0 : array->data + array->base.size))
    {
        float v = it->value;
        *maxValue = *maxValue > v ? *maxValue : v;
        if (it->time > *decay)
        {
            it->time -= *decay;
            ++it;
        }
        else
        {
            it = array->Erase(it);
        }
    }
}

// @f4 0x141b26e00  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_Continuous_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_Continuous_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b26e20  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_Discrete_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_Discrete_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b26e40  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_Pattern_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_Pattern_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141b26f40  bscore/BSTArray.inl:155
namespace ns_BSTArray_Continuous_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Continuous_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_Continuous_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Continuous_BSTArrayHeapAllocator_dtor

// @f4 0x141b26f80  bscore/BSTArray.inl:155
namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Discrete_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_DiscreteArray::BSTArray_Discrete_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_dtor

// @f4 0x141b26fc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_dtor {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Pattern_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_PatternArray::BSTArray_Pattern_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_dtor

// @f4 0x141b27120  bscore/BSTArray.inl:584
namespace ns_BSTArray_Continuous_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Continuous_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Continuous_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Continuous_BSTArrayHeapAllocator_Add

// @f4 0x141b27180  bscore/BSTArray.inl:584
namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Discrete_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Discrete_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_Add

// @f4 0x141b271e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_Add {
// `anonymous_namespace'::Pattern
struct Pattern {
    uint32_t fIntensity;
    uint32_t uiDuration;
    uint32_t ePattern;
    uint32_t uiPeriod;
    uint32_t uiRumbleCounter;
};

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const Pattern& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t Anonymous_namespace_PatternArray::Add(const Pattern& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Pattern));
    if (index != (uint32_t)-1) {
        new (&static_cast<Pattern*>(data)[index]) Pattern(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_Add

// @f4 0x141b27260  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_Continuous_BSTArrayHeapAllocator_AddUninitialized(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x141b272a0  bscore/BSTArray.inl:731
namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_DiscreteArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(`anonymous_namespace'::Discrete) */);
}
}   // namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b272e0  bscore/BSTArray.inl:731
namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_AddUninitialized {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_PatternArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(`anonymous_namespace'::Pattern) */);
}
}   // namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b27320  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Continuous_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_Continuous;  // `anonymous_namespace'::Continuous

// BSTArray<`anonymous_namespace'::Continuous, BSTArrayHeapAllocator>
struct Anonymous_namespace_ContinuousArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_ContinuousArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Continuous_BSTArrayHeapAllocator_Clear

// @f4 0x141b27350  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_DiscreteArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_Clear

// @f4 0x141b27380  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_Clear {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_PatternArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_Clear

// @f4 0x141b273b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_Continuous_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x141b273c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b273d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_Pattern_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x141b273e0  bscore/BSTArray.inl:865
int64_t BSTArray_Discrete_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x141b273f0  bscore/BSTArray.inl:865
struct BSTArray_Pattern_BSTArrayHeapAllocator_GetIndex_Element
{
    uint8_t data[20];
};

// Reasoned: the number of 20-byte elements between two iterators.
ptrdiff_t BSTArray_Pattern_BSTArrayHeapAllocator_GetIndex(BSTArray_Pattern_BSTArrayHeapAllocator_GetIndex_Element* const* first, BSTArray_Pattern_BSTArrayHeapAllocator_GetIndex_Element* const* last)
{
    return *last - *first;
}

// @f4 0x141b27420  bscore/BSTArray.inl:1478
namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_Discrete;  // `anonymous_namespace'::Discrete

// BSTArray<`anonymous_namespace'::Discrete, BSTArrayHeapAllocator>
struct Anonymous_namespace_DiscreteArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_DiscreteArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(`anonymous_namespace'::Discrete) */);
}
}   // namespace ns_BSTArray_Discrete_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b27450  bscore/BSTArray.inl:1478
namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_MoveItems {
struct Anonymous_namespace_Pattern;  // `anonymous_namespace'::Pattern

// BSTArray<`anonymous_namespace'::Pattern, BSTArrayHeapAllocator>
struct Anonymous_namespace_PatternArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_PatternArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 20  /* sizeof(`anonymous_namespace'::Pattern) */);
}
}   // namespace ns_BSTArray_Pattern_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b27480  bscore/BSTArray.inl:1121
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_Discrete_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_Discrete_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}

// @f4 0x141b27510  bscore/BSTArray.inl:1146
void BSTArray_Discrete_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x141b27570  bscore/BSTArray.inl:1121
struct Item {
    uint8_t unk00[0x14];
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item** BSTArray_Pattern_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(Arr* arr, Item** out, Item** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}

// @f4 0x141b27620  bscore/BSTArray.inl:1146
void BSTArray_Pattern_BSTArrayHeapAllocator_RemoveFast_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 20);
    array->elements.size -= count;
}

// @f4 0x142aed060  bsdevices/BSRumble.cpp:65
extern unsigned char BigMotorContinuousA[];
extern unsigned char BigMotorContinuousA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BigMotorContinuousA();

void init_BigMotorContinuousA()
{
    BSTArrayHeapAllocator_ctor(BigMotorContinuousA);
    BSTArrayBase_ctor(BigMotorContinuousA_iSize);
    atexit_atonexit(atexit_BigMotorContinuousA);
}

// @f4 0x142aed090  bsdevices/BSRumble.cpp:63
namespace ns_init_BigMotorDiscreteA {
extern unsigned char BigMotorDiscreteA[];
extern unsigned char BigMotorDiscreteA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BigMotorDiscreteA();

void init_BigMotorDiscreteA()
{
    BSTArrayHeapAllocator_ctor(BigMotorDiscreteA);
    BSTArrayBase_ctor(BigMotorDiscreteA_iSize);
    atexit_atonexit(atexit_BigMotorDiscreteA);
}
}   // namespace ns_init_BigMotorDiscreteA

// @f4 0x142aed0c0  bsdevices/BSRumble.cpp:67
extern unsigned char BigMotorPatternA[];
extern unsigned char BigMotorPatternA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BigMotorPatternA();

void init_BigMotorPatternA()
{
    BSTArrayHeapAllocator_ctor(BigMotorPatternA);
    BSTArrayBase_ctor(BigMotorPatternA_iSize);
    atexit_atonexit(atexit_BigMotorPatternA);
}

// @f4 0x142aed0f0  bsdevices/BSRumble.cpp:70
namespace ns_init_RumbleLock {
extern uint32_t RumbleLock_uiLockCount;

void init_RumbleLock()
{
    RumbleLock_uiLockCount = 0;
}
}   // namespace ns_init_RumbleLock

// @f4 0x142aed100  bsdevices/BSRumble.cpp:66
// anonymous namespace dynamic initializer for 'SmallMotorContinuousA'  // src: PDB 1.10.155

extern unsigned char SmallMotorContinuousA[];
extern unsigned char SmallMotorContinuousA_iSize[];

void BSTArrayBase_ctor(__int64);    // BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 atexit_atonexit(__int64); // register an atexit callback
void atexit_SmallMotorContinuousA();           // dynamic atexit destructor for 'SmallMotorContinuousA'  // src: PDB 1.10.155

__int64 init_SmallMotorContinuousA()
{
    BSTArrayHeapAllocator_ctor((__int64)SmallMotorContinuousA);
    BSTArrayBase_ctor((__int64)SmallMotorContinuousA_iSize);
    return atexit_atonexit((__int64)atexit_SmallMotorContinuousA);
}

// @f4 0x142aed130  bsdevices/BSRumble.cpp:64
namespace ns_init_SmallMotorDiscreteA {
extern unsigned char SmallMotorDiscreteA[];
extern unsigned char SmallMotorDiscreteA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_SmallMotorDiscreteA();

void init_SmallMotorDiscreteA()
{
    BSTArrayHeapAllocator_ctor(SmallMotorDiscreteA);
    BSTArrayBase_ctor(SmallMotorDiscreteA_iSize);
    atexit_atonexit(atexit_SmallMotorDiscreteA);
}
}   // namespace ns_init_SmallMotorDiscreteA

// @f4 0x142aed160  bsdevices/BSRumble.cpp:68
extern unsigned char SmallMotorPatternA[];
extern unsigned char SmallMotorPatternA_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_SmallMotorPatternA();

void init_SmallMotorPatternA()
{
    BSTArrayHeapAllocator_ctor(SmallMotorPatternA);
    BSTArrayBase_ctor(SmallMotorPatternA_iSize);
    atexit_atonexit(atexit_SmallMotorPatternA);
}

// @f4 0x142bfd420
namespace ns_atexit_BigMotorContinuousA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BigMotorContinuousA;
void BSTArray_Continuous_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BigMotorContinuousA()
{
    if (BigMotorContinuousA.heap.data) {
        BSTArray_Continuous_BSTArrayHeapAllocator_DestructItems(&BigMotorContinuousA, 0, BigMotorContinuousA.base.size);
        BigMotorContinuousA.heap.Deallocate();
        BigMotorContinuousA.base.size = 0;
    }
    BSTArrayBase_dtor(&BigMotorContinuousA.base);
    BSTArrayHeapAllocator_dtor(&BigMotorContinuousA.heap);
}
}   // namespace ns_atexit_BigMotorContinuousA

// @f4 0x142bfd480
namespace ns_atexit_BigMotorDiscreteA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BigMotorDiscreteA;
void BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BigMotorDiscreteA()
{
    if (BigMotorDiscreteA.heap.data) {
        BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems(&BigMotorDiscreteA, 0, BigMotorDiscreteA.base.size);
        BigMotorDiscreteA.heap.Deallocate();
        BigMotorDiscreteA.base.size = 0;
    }
    BSTArrayBase_dtor(&BigMotorDiscreteA.base);
    BSTArrayHeapAllocator_dtor(&BigMotorDiscreteA.heap);
}
}   // namespace ns_atexit_BigMotorDiscreteA

// @f4 0x142bfd4e0
namespace ns_atexit_BigMotorPatternA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BigMotorPatternA;
void BSTArray_Pattern_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BigMotorPatternA()
{
    if (BigMotorPatternA.heap.data) {
        BSTArray_Pattern_BSTArrayHeapAllocator_DestructItems(&BigMotorPatternA, 0, BigMotorPatternA.base.size);
        BigMotorPatternA.heap.Deallocate();
        BigMotorPatternA.base.size = 0;
    }
    BSTArrayBase_dtor(&BigMotorPatternA.base);
    BSTArrayHeapAllocator_dtor(&BigMotorPatternA.heap);
}
}   // namespace ns_atexit_BigMotorPatternA

// @f4 0x142bfd540
namespace ns_atexit_SmallMotorContinuousA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray SmallMotorContinuousA;
void BSTArray_Continuous_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_SmallMotorContinuousA()
{
    if (SmallMotorContinuousA.heap.data) {
        BSTArray_Continuous_BSTArrayHeapAllocator_DestructItems(&SmallMotorContinuousA, 0, SmallMotorContinuousA.base.size);
        SmallMotorContinuousA.heap.Deallocate();
        SmallMotorContinuousA.base.size = 0;
    }
    BSTArrayBase_dtor(&SmallMotorContinuousA.base);
    BSTArrayHeapAllocator_dtor(&SmallMotorContinuousA.heap);
}
}   // namespace ns_atexit_SmallMotorContinuousA

// @f4 0x142bfd5a0
namespace ns_atexit_SmallMotorDiscreteA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray SmallMotorDiscreteA;
void BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_SmallMotorDiscreteA()
{
    if (SmallMotorDiscreteA.heap.data) {
        BSTArray_Discrete_BSTArrayHeapAllocator_DestructItems(&SmallMotorDiscreteA, 0, SmallMotorDiscreteA.base.size);
        SmallMotorDiscreteA.heap.Deallocate();
        SmallMotorDiscreteA.base.size = 0;
    }
    BSTArrayBase_dtor(&SmallMotorDiscreteA.base);
    BSTArrayHeapAllocator_dtor(&SmallMotorDiscreteA.heap);
}
}   // namespace ns_atexit_SmallMotorDiscreteA

// @f4 0x142bfd600
namespace ns_atexit_SmallMotorPatternA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray SmallMotorPatternA;
void BSTArray_Pattern_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_SmallMotorPatternA()
{
    if (SmallMotorPatternA.heap.data) {
        BSTArray_Pattern_BSTArrayHeapAllocator_DestructItems(&SmallMotorPatternA, 0, SmallMotorPatternA.base.size);
        SmallMotorPatternA.heap.Deallocate();
        SmallMotorPatternA.base.size = 0;
    }
    BSTArrayBase_dtor(&SmallMotorPatternA.base);
    BSTArrayHeapAllocator_dtor(&SmallMotorPatternA.heap);
}
}   // namespace ns_atexit_SmallMotorPatternA

// @f4 0x142bfd660
namespace ns_atexit_fBigVibrationFactor {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fBigVibrationFactor;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBigVibrationFactor:Controls" (the key of the setting at fBigVibrationFactor)
void DestroyINISetting_fBigVibrationFactor_Controls()
{
	fBigVibrationFactor = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fBigVibrationFactor));
	Setting_dtor(&fBigVibrationFactor);
}
}   // namespace ns_atexit_fBigVibrationFactor

// @f4 0x142bfd6a0


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fSmallVibrationFactor;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSmallVibrationFactor:Controls" (the key of the setting at fSmallVibrationFactor)
void DestroyINISetting_fSmallVibrationFactor_Controls()
{
	fSmallVibrationFactor = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSmallVibrationFactor));
	Setting_dtor(&fSmallVibrationFactor);
}
