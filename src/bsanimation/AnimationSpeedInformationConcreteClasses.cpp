// Functions of bsanimation/AnimationSpeedInformationConcreteClasses in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <string.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "shared/AnimationSpeedContour.h"
#include "shared/ChainTarget.h"
#include "shared/FixedString.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/RefCountedObject.h"
#include "shared/NiBinaryStream.h"
#include "shared/ArrayEqualFunctor.h"
#include "Setting.h"
#include "shared/BSFixedString_dtor_.h"
#include "shared/FactoryRegistry.h"

// @f4 0x1416eef60  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:51
namespace ns_IndividualClipAnimationSpeedContour_ctor {
void AnimationSpeedContour_ctor(void* contour) throw();     // AnimationSpeedContour constructor
void BSFixedString_ctor(void* string) throw();      // BSFixedString default constructor

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: RTTI
class BSFixedString {
public:
    BSFixedString() { BSFixedString_ctor(this); }
    const char* data;
};

// src: RTTI (base of IndividualClipAnimationSpeedContour; its constructor is not bound yet)
class __declspec(novtable) AnimationSpeedContour {
public:
    AnimationSpeedContour() { AnimationSpeedContour_ctor(this); }
    virtual ~AnimationSpeedContour();

    // set up by the out-of-line constructor
    uint32_t refCount;                 // 08
    BSTArrayHeapAllocator firstItems;  // 10
    BSTArrayBase firstCount;           // 20
    BSTArrayHeapAllocator secondItems; // 28
    BSTArrayBase secondCount;          // 38
    const char* name;                  // 40 (BSFixedString)
    const char* typeName;              // 48 (BSFixedString)
    uint32_t index;                    // 50
    uint32_t flags;                    // 54
};

// src: RTTI
class IndividualClipAnimationSpeedContour : public AnimationSpeedContour {
public:
    IndividualClipAnimationSpeedContour();
    virtual ~IndividualClipAnimationSpeedContour();

    float speedMin;
    float speedMax;
    float speedScale;
    BSFixedString clipName;
    uint32_t clipIndex;
};

// src: RTTI (class name and vtable)
IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour()
    : speedMin(NiPoint3_ZERO), speedMax(NiPoint3_ZERO_y), speedScale(NiPoint3_ZERO_z), clipIndex(0)
{
}
}   // namespace ns_IndividualClipAnimationSpeedContour_ctor

// @f4 0x1416eefc0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:55
namespace ns_IndividualClipAnimationSpeedContour_dtor {
uint64_t BSFixedString_dtor(uint64_t);
uint64_t AnimationSpeedContour_dtor(uint64_t);

extern unsigned char IndividualClipAnimationSpeedContour_vftable[];

uint64_t IndividualClipAnimationSpeedContour_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x68) - 0x68) = reinterpret_cast<uintptr_t>(IndividualClipAnimationSpeedContour_vftable);
    BSFixedString_dtor((self + 0x68));
    return AnimationSpeedContour_dtor(self);
}
}   // namespace ns_IndividualClipAnimationSpeedContour_dtor

// @f4 0x1416ef3f0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:161
namespace ns_IndividualClipAnimationSpeedContour_GetContourTypeImpl {
extern char IndividualClipAnimationSpeedContourNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* IndividualClipAnimationSpeedContour_GetContourTypeImpl() const;
};

const void* BGSProcedureRangeExecState::IndividualClipAnimationSpeedContour_GetContourTypeImpl() const
{
    return &IndividualClipAnimationSpeedContourNameSC;
}
}   // namespace ns_IndividualClipAnimationSpeedContour_GetContourTypeImpl

// @f4 0x1416ef400  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:168
namespace ns_IndividualClipAnimationSpeedContour_LoadBinaryImpl {

void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream* stream, void* value);

// A speed contour for one animation clip.  src: RTTI
class IndividualClipAnimationSpeedContour {
public:
    void LoadBinaryImpl(NiBinaryStream* stream);

    void* vtable;
    uint64_t unk08;
    uint64_t DirectionMinA_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t DirectionMaxA_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t EventToReachNode_pData;
    uint64_t StateVariableToSet_pData;
    uint64_t unk50;
    float MovementDirection_x;
    float MovementDirection_y;
    float MovementDirection_z;
    uint64_t PlaybackSpeedVariable_pData;
    float fSpeed;
};

// Loads the contour's three values, its curve and its last value from stream.
void IndividualClipAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream* arStream) {
    arStream->Read(&MovementDirection_x, 4);
    arStream->Read(&MovementDirection_y, 4);
    arStream->Read(&MovementDirection_z, 4);
    SaveLoadBinaryHelpers_LoadFixedString(arStream, &PlaybackSpeedVariable_pData);
    arStream->Read(&fSpeed, 4);
}
}   // namespace ns_IndividualClipAnimationSpeedContour_LoadBinaryImpl

// @f4 0x1416ef490  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:216
namespace ns_SpeedSampledAnimationSpeedContour_ctor {
// The speed-contour base.  src: PC_PDB_2019
class AnimationSpeedContour
{
public:
    AnimationSpeedContour();
    virtual void Unknown00();
    char pad008[0x50];
};

// The stored speed-sample state.  src: PC_PDB_2019
class BSSpeedSampleStateData
{
public:
    BSSpeedSampleStateData();
    char pad000[0x30];
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);

// The optimal-direction array.  src: PC_PDB_2019
struct SpeedArray
{
    BSTArrayHeapAllocator m_alloc;   // 0x00
    BSTArrayBase m_base;             // 0x10
    char pad014[4];                  // 0x14

    SpeedArray()
    {
        BSTArrayHeapAllocator_ctor(&m_alloc);
        BSTArrayBase_ctor(&m_base);
    }
};

// The sampled animation speed contour.  src: PC_PDB_2019
class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    BSSpeedSampleStateData StoredSpeedData;   // 0x58
    SpeedArray OptimalDirectionAndSpeedA;     // 0x88
    bool DataZeroCentered;                    // 0xa0

    SpeedSampledAnimationSpeedContour();
};

// src: PC_PDB_2019 0x1416ef490
SpeedSampledAnimationSpeedContour::SpeedSampledAnimationSpeedContour()
{
    DataZeroCentered = true;
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_ctor

// @f4 0x1416ef4f0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:220
namespace ns_SpeedSampledAnimationSpeedContour_dtor {
// The array base and allocator teardown routines.  src: traced callees
extern "C" void BSTArrayBase_dtor(BSTArrayBase* base);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);
// Tears down the array of arrays at +0x58.  src: traced callee
extern "C" void BSTArray_dtor_BSSpeedSampleStateData(void* array);
// Runs the base class destructor.  src: traced callee
extern "C" void AnimationSpeedContour_dtor(void* self);

// The derived contour's vtable.  src: RTTI
extern "C" uint8_t SpeedSampledAnimationSpeedContour_vftable[];

// The base part of the contour, destroyed last; it defers to the engine's base
// destructor.  src: reasoned name
struct AnimationSpeedContourBase {
    uint8_t m_pad00[0x58];

    ~AnimationSpeedContourBase() throw()
    {
        AnimationSpeedContour_dtor(this);
    }
};

// The array of element arrays at +0x58.  src: reasoned name
struct BSSpeedSampleStateData {
    uint8_t m_data[0x14];

    ~BSSpeedSampleStateData() throw()
    {
        BSTArray_dtor_BSSpeedSampleStateData(this);
    }
};

// The flat array at +0x88: the heap allocator followed by the element count.
// src: reasoned name (layout from the teardown code)
struct Array88 {
    BSTArrayHeapAllocator alloc;  // +0x00
    BSTArrayBase base;            // +0x10

    ~Array88() throw()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }
};

// The contour object; the base part is the first member so its address is the
// object address.  src: reasoned name
class SpeedSampledAnimationSpeedContour {
public:
    ~SpeedSampledAnimationSpeedContour();

    AnimationSpeedContourBase m_base;  // +0x00
    BSSpeedSampleStateData m_array58;                 // +0x58
    uint8_t m_pad6c[0x1c];
    Array88 m_array88;                 // +0x88
};

// Installs the derived vtable and releases the members in reverse order.
// src: reasoned name
SpeedSampledAnimationSpeedContour::~SpeedSampledAnimationSpeedContour()
{
    *(void**)this = SpeedSampledAnimationSpeedContour_vftable;
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_dtor

// @f4 0x1416efc20  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:346
namespace ns_SpeedSampledAnimationSpeedContour_GetContourTypeImpl {
extern char SpeedSampledAnimationSpeedContourNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* SpeedSampledAnimationSpeedContour_GetContourTypeImpl() const;
};

const void* BGSProcedureRangeExecState::SpeedSampledAnimationSpeedContour_GetContourTypeImpl() const
{
    return &SpeedSampledAnimationSpeedContourNameSC;
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_GetContourTypeImpl

// @f4 0x1416efc30  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:353
namespace ns_SpeedSampledAnimationSpeedContour_LoadBinaryImpl {

class NiBinaryStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual uint64_t Read(void* buffer, uint32_t size);
    uint64_t m_uiAbsoluteCurrentPos;
};

struct SpeedTuple
{
    float first;
    float second;
};

struct SpeedArray
{
    SpeedTuple* data;
    uint64_t unk08;
    uint64_t unk10;
};

struct BSSpeedSampleStateData
{
    uint8_t data[0x30];
};

class AnimationSpeedContour
{
public:
    uint8_t base[0x50];
};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour
{
public:
    BSSpeedSampleStateData StoredSpeedData;
    SpeedArray OptimalDirectionAndSpeedA;
    bool DataZeroCentered;
    virtual void LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC);
};

extern "C" void BSSpeedSampleStateData_LoadBinary(BSSpeedSampleStateData* state);
extern "C" void BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_SetSize(SpeedArray* array, uint32_t count);

static inline uint64_t ReadBytes(NiBinaryStream* stream, void* buffer, uint32_t size)
{
    uint64_t result = stream->Read(buffer, size);
    stream->m_uiAbsoluteCurrentPos += result;
    return result;
}

// src: PC_PDB_2019 0x1416efc30
void SpeedSampledAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream& arStream, unsigned int auiStreamVersionC)
{
    NiBinaryStream* stream = (NiBinaryStream*)&arStream;

    BSSpeedSampleStateData_LoadBinary(&StoredSpeedData);

    if (auiStreamVersionC >= 3)
    {
        uint32_t uinumOptimalArray = 0;
        ReadBytes(stream, &uinumOptimalArray, 4);
        BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_SetSize(&OptimalDirectionAndSpeedA, uinumOptimalArray);
        for (uint32_t index = 0; index < uinumOptimalArray; index++)
        {
            ReadBytes(stream, &OptimalDirectionAndSpeedA.data[index].first, 4);
            NiBinaryStream* stream2 = stream;
            uint64_t result = stream2->Read(&OptimalDirectionAndSpeedA.data[index].second, 4);
            stream2->m_uiAbsoluteCurrentPos += result;
        }
    }

    if (auiStreamVersionC >= 6)
    {
        ReadBytes(stream, &DataZeroCentered, 1);
    }
}
}   // namespace ns_SpeedSampledAnimationSpeedContour_LoadBinaryImpl

// @f4 0x1416efd30  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:404
namespace ns_CollectionAnimationSpeedContour_ctor {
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

class AnimationSpeedContour_ctor_
{
public:
    AnimationSpeedContour_ctor_() throw();
    virtual void Dummy0();

    char pad08[0x58 - 8];
};

// src: RTTI (class name)
class CollectionAnimationSpeedContour : public AnimationSpeedContour_ctor_
{
public:
    CollectionAnimationSpeedContour() throw();

    virtual void Dummy0();

    LocalBSTArray<void*> contours;     // 0x58
    char flag;                      // 0x70
};

CollectionAnimationSpeedContour::CollectionAnimationSpeedContour() throw()
    : flag(0)
{
}
}   // namespace ns_CollectionAnimationSpeedContour_ctor

// @f4 0x1416efd80  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:408
namespace ns_CollectionAnimationSpeedContour_dtor {
struct Member58
{
	char data[0x8];
};

struct CollectionAnimationSpeedContour
{
	void** pVtable;
	char pad08[0x50];
	Member58 ContourA;
};
extern void* CollectionAnimationSpeedContour_vftable[];
void BSTArray_dtor_AnimationSpeedContour(void* apThis);
void AnimationSpeedContour_dtor(CollectionAnimationSpeedContour* apThis);

void CollectionAnimationSpeedContour_dtor(CollectionAnimationSpeedContour* apThis)
{
	apThis->pVtable = CollectionAnimationSpeedContour_vftable;
	BSTArray_dtor_AnimationSpeedContour(&apThis->ContourA);
	AnimationSpeedContour_dtor(apThis);
}
}   // namespace ns_CollectionAnimationSpeedContour_dtor

// @f4 0x1416efdc0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:446
struct SpeedContour {
    char base[0x70];
    bool useAlternateContour;
};

extern void* CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(SpeedContour*, void*, void*, void*, void*, void*);
extern void* CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(SpeedContour*, void*, void*, void*, void*, void*);

void* CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionImpl(SpeedContour* contour, void* context, void* input,
                    void* output, void* state, void* extraData)
{
    if (contour->useAlternateContour)
        return CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(contour, context, input, output, state, extraData);

    return CollectionAnimationSpeedContour_GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(contour, context, input, output, state, extraData);
}

// @f4 0x1416efe00  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:454
namespace ns_CollectionAnimationSpeedContour_GetOptimalSpeedsForDirectionImpl {
// src: reasoned. A child animation-speed contour (vtable slot 2 evaluates it).
class AnimationSpeedContour {
public:
    virtual ~AnimationSpeedContour();
    virtual void GetGraphSpeedForRequestedSpeedAndDirectionImpl();
    virtual bool Evaluate(float time, void* context);
};

// src: RTTI (.?AVCollectionAnimationSpeedContour@@); fields from this function
class CollectionAnimationSpeedContour {
public:
    virtual ~CollectionAnimationSpeedContour();

    void* unk08;
    void* DirectionMinA_pBuffer;
    void* unk18;
    void* unk20;
    void* DirectionMaxA_pBuffer;
    void* unk30;
    void* unk38;
    void* EventToReachNode_pData;
    void* StateVariableToSet_pData;
    void* unk50;
    AnimationSpeedContour** contours;  // 58 (array storage)
    void* unk60;
    uint32_t contourCount;             // 68
    uint32_t unk6C;
    bool stopAtFirstSuccess;           // 70
};

// src: RTTI (slot 2 of CollectionAnimationSpeedContour's vtable) and a reasoned name. Evaluates the child contours in
// order (stopping after the first success when asked to) and reports whether any succeeded.
bool Evaluate(CollectionAnimationSpeedContour* collection, float afDirectionC, void* arOptimalSpeedA)
{
    bool result = false;
    for (uint32_t i = 0; i < collection->contourCount; ++i) {
        if (collection->stopAtFirstSuccess && result) {
            break;
        }
        AnimationSpeedContour* contour = collection->contours[i];
        if (contour) {
            if (contour->Evaluate(afDirectionC, arOptimalSpeedA) || result) {
                result = true;
            }
        }
    }
    return result;
}
}   // namespace ns_CollectionAnimationSpeedContour_GetOptimalSpeedsForDirectionImpl

// @f4 0x1416f02d0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:525
namespace ns_CollectionAnimationSpeedContour_GetContourTypeImpl {
extern char CollectionAnimationSpeedContourNameSC;

class BGSProcedureRangeExecState
{
public:
    const void* CollectionAnimationSpeedContour_GetContourTypeImpl() const;
};

const void* BGSProcedureRangeExecState::CollectionAnimationSpeedContour_GetContourTypeImpl() const
{
    return &CollectionAnimationSpeedContourNameSC;
}
}   // namespace ns_CollectionAnimationSpeedContour_GetContourTypeImpl

// @f4 0x1416f02e0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:532
namespace ns_CollectionAnimationSpeedContour_LoadBinaryImpl {
struct NiBinaryStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual size_t Read(void* data, uint32_t size);

    size_t m_uiAbsoluteCurrentPos;
};

struct SpeedContourArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;
};

struct CollectionAnimationSpeedContour {
    char unknown[0x58];
    SpeedContourArray contours;
    uint8_t option;

    void LoadBinaryImpl(NiBinaryStream& stream, uint32_t version);
};

void SaveLoadBinaryHelpers_LoadContourArray(NiBinaryStream* stream, uint32_t version,
                   SpeedContourArray* contours);

void CollectionAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream& arStream, uint32_t auiStreamVersionC)
{
    SaveLoadBinaryHelpers_LoadContourArray(&arStream, auiStreamVersionC, &contours);
    if (auiStreamVersionC >= 2) {
        arStream.m_uiAbsoluteCurrentPos += arStream.Read(&option, sizeof(option));
    }
}
}   // namespace ns_CollectionAnimationSpeedContour_LoadBinaryImpl

// @f4 0x1416f0c90  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_float {
// src: PC_PDB_2019 0x1416f0c90
class BSFixedString {
public:
    void* pData;

    BSFixedString(const BSFixedString& other);
};

class ScrapHeap;
struct BSTObjectArenaScrapAlloc {
    ScrapHeap* pHeap;
};

namespace AnimationSpeedInformationTypes {

struct AnimationStateAdjustment {
    BSFixedString name;
    float value;
    bool flagA;
    bool flagB;
};

} // namespace AnimationSpeedInformationTypes

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc {
    void* Reserve();

public:
    template <class NameArg, class ValueArg>
    unsigned int Add(NameArg aP0, ValueArg aP1) {
        T* item = static_cast<T*>(Reserve());
        if (item) {
#ifdef __clang__
            new (&item->name) BSFixedString(aP0);
#else
            item->name.BSFixedString::BSFixedString(aP0);
#endif
            float* valueSlot = &item->value;
            *valueSlot = aP1;
            item->flagA = true;
            item->flagB = true;
        }
        return Size - 1;
    }

    void* pHead;
    void** ppTail;
    void* pCurr;
    void* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

template unsigned int BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16>::Add<const BSFixedString&, float>(const BSFixedString&, float);
}   // namespace ns_BSTObjectArena_Add_AnimationSpeedInformationTypes_AnimationStateAdjustment_float

// @f4 0x1416f0cf0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteClasses {
struct RequestedSpeed {
    uint32_t value;
};

struct SpeedEntry {
    float speed;
    RequestedSpeed requested;
};

// The engine array this function appends to. It keeps its allocator first and the element count at +8.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_AnimationSpeedInformationConcreteClasses(ArrayObject* object, float aP0, RequestedSpeed aP1)
{
    uint32_t capacity = object->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&object->allocator);
    uint32_t index = object->base.AddUninitialized(functor, capacity, sizeof(SpeedEntry));
    if (index != 0xFFFFFFFF) {
        RequestedSpeed copy = aP1;
        SpeedEntry* slot = static_cast<SpeedEntry*>(object->allocator.data) + index;
        if (slot) {
            slot->speed = aP0;
            slot->requested = copy;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteClasses

// @f4 0x1416f0d60  bscore/bstarrayalg.h:351
namespace ns_AddUnique_AnimationSpeedInformationTypes {
// src: PC_PDB_2019 0x1416f0d60


namespace AnimationSpeedInformationTypes
{
	struct RequestedSpeed
	{
		float fRequestedSpeed;	// 0x00
	};
}



template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

template <class T, class Functor, class Allocator, class Value>
unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue, unsigned int uiStartIndex, const Functor& arFunctor);

template <>
unsigned int AddUnique<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>(
	BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>& arArray,
	const AnimationSpeedInformationTypes::RequestedSpeed& arValue)
{
	ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed> equalFunctor;
	unsigned int index = Find<AnimationSpeedInformationTypes::RequestedSpeed,
		ArrayEqualFunctor<AnimationSpeedInformationTypes::RequestedSpeed, AnimationSpeedInformationTypes::RequestedSpeed>,
		BSScrapArrayAllocator,
		AnimationSpeedInformationTypes::RequestedSpeed>(arArray, arValue, 0, equalFunctor);
	if (index == static_cast<unsigned int>(-1))
	{
		BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arArray);
		index = arArray.AddUninitialized(functor, arArray.capacity, 4);
		if (index != static_cast<unsigned int>(-1))
		{
			AnimationSpeedInformationTypes::RequestedSpeed* item =
				&reinterpret_cast<AnimationSpeedInformationTypes::RequestedSpeed*>(arArray.data)[index];
			if (item)
			{
				item->fRequestedSpeed = arValue.fRequestedSpeed;
			}
		}
	}
	return index;
}
}   // namespace ns_AddUnique_AnimationSpeedInformationTypes

// @f4 0x1416f0ed0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_AnimationSpeedInformationConcreteClasses {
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
// src: PC_PDB_2019 0x1416f0ed0
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_AnimationSpeedInformationConcreteClasses

// @f4 0x1416f0ff0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_RequestedSpeed {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown_Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize_AnimationSpeedInformationTypes(Unknown_Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : first(other.first), second(other.second) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown_Array {
public:
    typedef Unknown_Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown_Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown_Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_Array& arDestArray) const
{
    if (arDestArray.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        BSTArray_SetSize_AnimationSpeedInformationTypes(&arDestArray, base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        if (!BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.base.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_RequestedSpeed

// @f4 0x1416f1190  bscore/bstarrayalg.h:197
namespace ns_Find_float_RequestedSpeed {
// A BSTArray of 8-byte items (heap block, then the count).
struct BSTPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

typedef bool (*BSTArrayItemCompare)(void* const& item, const void* key);

// Returns the index of the first item from startIndex on that the compare function matches against key, or -1.
// src: reasoned name (linear search with a caller-supplied compare function)
uint32_t BSTPointerArray_FindWith(BSTPointerArray* arArray, const void* arValue, uint32_t aiStartIndex, BSTArrayItemCompare arFunctor)
{
    uint32_t count = arArray->size;
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < count && found == 0xFFFFFFFF; ++i) {
        if (arFunctor(((void**)arArray->data)[i], arValue)) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_float_RequestedSpeed

// @f4 0x1416f12e0  bscore/bstarrayalg.inl:262
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteCla {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace AnimationSpeedInformationTypes {
    // A requested movement speed (4 bytes: BSTTuple<float, RequestedSpeed> is 8 bytes in PC_PDB_2019).
    struct RequestedSpeed {
        unsigned int uiSpeed;
    };
}

// src: PC_PDB_2019 (layout)
template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;
};

namespace TupleUtils {
    // Orders tuples by their first object.
    template <class T1, class T2>
    struct FirstObjectSortingFunctor {
        bool operator()(const BSTTuple<T1, T2>& arLeft, const BSTTuple<T1, T2>& arRight) const
        {
            return arRight.First > arLeft.First;
        }
    };
}

// The index of the first element of the sorted array that is not less than arValue (binary search).
template <class T, class F, class A, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, A>& arArray, const V& arValue, const F& arFunctor)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.size) {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh) {
            if (iFound != -1)
                return iFound;
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            const T& rItem = static_cast<const T*>(arArray.QBuffer())[uiMid];
            if (!arFunctor(rItem, arValue)) {
                if (arFunctor(arValue, rItem))
                    iHigh = uiMid - 1;
                else
                    iFound = uiMid;
            } else {
                iLow = uiMid + 1;
            }
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}

// src: PC_PDB_2019 0x1416f12e0
template unsigned int FindFirstGreaterEqualSorted<
    BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>,
    TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>,
    BSTArrayHeapAllocator,
    BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> >(
    const BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>& arArray,
    const BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteCla
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f1360  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteCla_2 {
// src: PC_PDB_2019 (BSTTuple<First, Second>)
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.  src: PC_PDB_2019 (TupleUtils::FirstObjectSortingFunctor)
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.size == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const unsigned int iMid = ((iHigh - iLow) >> 1) + iLow;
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
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}

namespace AnimationSpeedInformationTypes {
// src: PC_PDB_2019 (AnimationSpeedInformationTypes::RequestedSpeed; contents not used here)
struct RequestedSpeed { float fSpeed; };
}

typedef BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed> SpeedTuple;

// src: PC_PDB_2019 0x1416f1360
template unsigned int FindFirstGreaterEqualSorted<SpeedTuple, TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator, SpeedTuple>(
    const BSTArray<SpeedTuple, BSTArrayHeapAllocator>& arArray, const SpeedTuple& arValue,
    const TupleUtils::FirstObjectSortingFunctor<float, AnimationSpeedInformationTypes::RequestedSpeed>& arFunctor, bool& arbFoundExact);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteCla_2

// @f4 0x1416f1480  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSSpeedSampleStateData {
namespace BSSpeedSampleStateData
{
    struct DirectionSampleData
    {
        uint8_t cHeaderData[0x18];  // 0x00
        float fValue;               // 0x18
        uint8_t cTailData[0x4];     // 0x1c
    };
}

// Three-way comparison of a direction sample against a float query value.
struct DirectionSampleCompare
{
    int operator()(const BSSpeedSampleStateData::DirectionSampleData& arData, const float& arValue) const
    {
        if (arValue > arData.fValue)
            return 1;
        return (arData.fValue > arValue) ? -1 : 0;
    }
};

// src: PC_PDB_2019 0x1416f1480
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<BSSpeedSampleStateData::DirectionSampleData, BSTArrayHeapAllocator>& arArray,
    const float& arValue,
    const DirectionSampleCompare& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    if (!arArray.size)
        return 0;
    int iLow = 0;
    int iHigh = arArray.size - 1;
    while (iLow <= iHigh)
    {
        if (iFound != -1)
            return iFound;
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCompare = arFunctor(
            static_cast<const BSSpeedSampleStateData::DirectionSampleData*>(arArray.data)[static_cast<unsigned int>(iMid)],
            arValue);
        if (iCompare > 0)
            iLow = iMid + 1;
        else if (iCompare < 0)
            iHigh = iMid - 1;
        else
        {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSSpeedSampleStateData

// @f4 0x1416f1520  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_NiPoint2_AnimationSpeedInformationConcreteClasses {

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed { float fRequestedSpeed; };
}

struct SpeedCompare {
    int operator()(const NiPoint2& e, const AnimationSpeedInformationTypes::RequestedSpeed& v) const
    {
        if (v.fRequestedSpeed > e.y) return 1;
        return v.fRequestedSpeed < e.y ? -1 : 0;
    }
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t i) const { return ((const T*)data)[i]; }
};

// src: PC_PDB_2019 0x1416f1520
unsigned int FindFirstGreaterEqualSorted_AnimationSpeedInformationConcreteClasses(const BSTArray<NiPoint2>& arArray, const AnimationSpeedInformationTypes::RequestedSpeed& arValue, const SpeedCompare& arFunctor)
{
    int iFound = -1;
    if (!arArray.GetSize())
        return 0;
    int iLow = 0;
    int iHigh = arArray.GetSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) return iFound;
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arFunctor(arArray[iMid], arValue);
        if (iResult > 0)
            iLow = iMid + 1;
        else if (iResult < 0)
            iHigh = iMid - 1;
        else
            iFound = iMid;
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace ns_FindFirstGreaterEqualSorted_NiPoint2_AnimationSpeedInformationConcreteClasses

// @f4 0x1416f15b0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_NiPoint2_AnimationSpeedInformationTypes_RequestedSpeed_lambda_d2279a38_bool {

struct RequestedSpeed {
    float f;
};

class DirectionalSpeedSorter {
public:
    int operator()(const RequestedSpeed& aSpeed, const NiPoint2& aPoint) const {
        return aSpeed.f > aPoint.y ? 1 : (aPoint.y > aSpeed.f ? -1 : 0);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const {
        return static_cast<const T*>(data)[auiIndex];
    }
};

unsigned int FindFirstGreaterEqualSorted_NiPoint2_AnimationSpeedInformationTypes_RequestedSpeed_lambda_d2279a38_bool(const BSTArray<NiPoint2, BSTArrayHeapAllocator>& arArray,
                           const RequestedSpeed& arValue,
                           const DirectionalSpeedSorter& arFunctor,
                           bool& arbFoundExact)
{
    arbFoundExact = false;
    unsigned int uiFound = 0xffffffff;
    if (arArray.size == 0) {
        return 0;
    }
    int iLow = 0;
    int iHigh = (int)arArray.size - 1;
    while (iLow <= iHigh && uiFound == 0xffffffff) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arValue, arArray[(uint32_t)iMid]);
        if (iCmp > 0) {
            iLow = iMid + 1;
        } else if (iCmp < 0) {
            iHigh = iMid - 1;
        } else {
            uiFound = (unsigned int)iMid;
            arbFoundExact = true;
        }
    }
    if (uiFound != 0xffffffff) {
        return uiFound;
    }
    return (unsigned int)iLow;
}
}   // namespace ns_FindFirstGreaterEqualSorted_NiPoint2_AnimationSpeedInformationTypes_RequestedSpeed_lambda_d2279a38_bool

// @f4 0x1416f1660  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntryf1660
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntryf1660* m_next;     // 10

	ScatterEntryf1660(const BSFixedString& a_key, void* const& a_value, ScatterEntryf1660* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_AnimationSpeedContour_32(ScatterEntryf1660* a_entry, ScatterEntryf1660* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTablef1660
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntryf1660* m_eolPtr;   // 10

	ScatterEntryf1660* BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_32(ScatterEntryf1660* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntryf1660* Find(ScatterEntryf1660* a_start, const BSFixedString& a_key) const
	{
		ScatterEntryf1660* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(ScatterEntryf1660* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x1416f1660
bool ScatterTablef1660::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(ScatterEntryf1660* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntryf1660* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntryf1660(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntryf1660* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntryf1660* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_32(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntryf1660* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_AnimationSpeedContour_32(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntryf1660* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntryf1660), entry, sizeof(ScatterEntryf1660));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_AnimationSpeedContour_32(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC

// @f4 0x1416f17d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcret {
extern "C" {
void BSCRC32_GenerateCRC_uint64(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_AnimationSpeedContour_32(void* self);
}

struct EntryOwner
{
    char pad_0[0x318];
    void* entryList_318;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** aKey, void* aValue, void* arPreviousValue)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_uint64(&slot, *aKey, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(self, self->entryList_318, index, aKey, aValue, arPreviousValue);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_AnimationSpeedContour_32(self);
        result = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(self, self->entryList_318, index, aKey, aValue, arPreviousValue);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcret

// @f4 0x1416f1870  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_AnimationSpeedInformationTypes {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_AnimationSpeedInformationTypes_RequestedSpeed(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert_AnimationSpeedInformationTypes(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_AnimationSpeedInformationTypes(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_AnimationSpeedInformationTypes_RequestedSpeed(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_Insert_AnimationSpeedInformationTypes(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_AnimationSpeedInformationTypes

// @f4 0x1416f18b0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CollectionAnimationSpeedContour {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_CollectionAnimationSpeedContour[];
extern const void* const AutoRegisterCreator_vftable_CollectionAnimationSpeedContour[];

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_CollectionAnimationSpeedContour(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_CollectionAnimationSpeedContour(const FixedString& arIdentifier)
{
    vftable = AutoRegisterFactory_vftable_CollectionAnimationSpeedContour;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(BSTSingletonImplicit_QInstance_AnimationSpeedContour()->factories, arIdentifier, self);
    vftable = AutoRegisterCreator_vftable_CollectionAnimationSpeedContour;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CollectionAnimationSpeedContour

// @f4 0x1416f1900  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_IndividualClipAnimationSpeedContour {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IndividualClipAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<AnimationSpeedContour>* creator = this;
        BSTSingletonImplicit_QInstance_AnimationSpeedContour()->creators.BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_IndividualClipAnimationSpeedContour

// @f4 0x1416f1950  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_SpeedSampledAnimationSpeedContour {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class SpeedSampledAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<AnimationSpeedContour>* creator = this;
        BSTSingletonImplicit_QInstance_AnimationSpeedContour()->creators.BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > : public AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_SpeedSampledAnimationSpeedContour

// @f4 0x1416f19a0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CollectionAnimationSpeedContour {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CollectionAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<AnimationSpeedContour>* creator = this;
    BSTSingletonImplicit_QInstance_AnimationSpeedContour()->creators.BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CollectionAnimationSpeedContour

// @f4 0x1416f19f0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_IndividualClipAnimationSpeedContour {
class AnimationSpeedContour;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IndividualClipAnimationSpeedContour;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(BSFixedString& key, IBSTCreator<AnimationSpeedContour>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour >, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<AnimationSpeedContour>* creator = this;
    BSTSingletonImplicit_QInstance_AnimationSpeedContour()->creators.BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_IndividualClipAnimationSpeedContour

// @f4 0x1416f1a40  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_SpeedSampledAnimationSpeedContour {
struct AnimationContourRegistration;

extern const void* const AutoRegisterFactory_vftable_SpeedSampledAnimationSpeedContour[];

struct FactoryManager
{
    const void* dispatch;
    FactoryRegistry& Registry()
    {
        return *reinterpret_cast<FactoryRegistry*>(this + 1);
    }
};

FactoryManager* BSTSingletonImplicit_QInstance_AnimationSpeedContour();
void BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(FactoryRegistry& registry, const FixedString& name,
                   AnimationContourRegistration* const& creator);

struct AnimationContourRegistration
{
    const void* dispatch;

    AnimationContourRegistration* AutoRegisterFactory_ctor_SpeedSampledAnimationSpeedContour(const FixedString& name);
};

AnimationContourRegistration* AnimationContourRegistration::AutoRegisterFactory_ctor_SpeedSampledAnimationSpeedContour(const FixedString& aIdentifier)
{
    dispatch = AutoRegisterFactory_vftable_SpeedSampledAnimationSpeedContour;
    AnimationContourRegistration* creator = this;
    BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(BSTSingletonImplicit_QInstance_AnimationSpeedContour()->Registry(), aIdentifier, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_SpeedSampledAnimationSpeedContour

// @f4 0x1416f1a90  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_ctor {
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
RecordArray* BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_ctor

// @f4 0x1416f1ab0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_AnimationSpeedContour: construct the array allocator and base, then return it.
void* BSTArray_ctor_AnimationSpeedContour(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1416f1b30  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_IBSTCreator_AnimationSpeedContour {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_IBSTCreator_AnimationSpeedContour(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_IBSTCreator_AnimationSpeedContour

// @f4 0x1416f1b60  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_IBSTCreator_AnimationSpeedContour {
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};

struct BSTScatterTableEntry_ctor_IBSTCreator_AnimationSpeedContour
{
	BSFixedString kName;
	void* pB;
	void* pA;
	BSTScatterTableEntry_ctor_IBSTCreator_AnimationSpeedContour(void* apA, const BSFixedString& aName, void* const& apB);
};

BSTScatterTableEntry_ctor_IBSTCreator_AnimationSpeedContour::BSTScatterTableEntry_ctor_IBSTCreator_AnimationSpeedContour(void* apNext, const BSFixedString& aKey, void* const& aValue) :
	kName(aKey),
	pB(aValue),
	pA(apNext)
{
}
}   // namespace ns_BSTScatterTableEntry_ctor_IBSTCreator_AnimationSpeedContour

// @f4 0x1416f1bb0  bscore/bsttuple.h:29
namespace ns_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_ctor {
// A member object whose layout is not known yet.
struct RequestedSpeed
{
    uint8_t unk00;
};

void AnimationSpeedInformationTypes_RequestedSpeed_ctor(RequestedSpeed* member); // constructor

struct Object
{
    Object* BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_ctor();

    uint32_t unk00;
    RequestedSpeed member; // 0x04
};

// Constructor: builds the member at 0x04.
Object* Object::BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_ctor()
{
    AnimationSpeedInformationTypes_RequestedSpeed_ctor(&member);
    return this;
}
}   // namespace ns_BSTTuple_float_AnimationSpeedInformationTypes_RequestedSpeed_ctor

// @f4 0x1416f1be0  bsanimation/AnimationSpeedInformation.h:108
namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_float {
// The engine's interned string; its copy constructor lives in the shared
// symbol map.  src: reasoned name (shared symbol map)
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) BSFixedString(const BSFixedString& aOther);
};

// The initialised record.  src: reasoned name
struct Self : BSFixedString
{
    float m_f8;            // 0x08
    unsigned char m_b0c;   // 0x0c
    unsigned char m_b0d;   // 0x0d

    Self(const BSFixedString& aName, float aValue);
};

// Initialises the record from the name and value.
// src: reasoned name
Self::Self(const BSFixedString& arVariableNameC, float afVariableValueC)
    : BSFixedString(arVariableNameC)
{
    m_f8 = afVariableValueC;
    unsigned char* p = &m_b0c;
    p[0] = 1;
    p[1] = 1;
}
}   // namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_float

// @f4 0x1416f1c80  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_dtor {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<float,float>, BSTArrayHeapAllocator>
struct BSTTupleFloatFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleFloatFloatArray::BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_dtor

// @f4 0x1416f1cc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSSpeedSampleStateData {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Inner : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Inner() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    uint64_t unknown18;
};

class Outer_BSTArray_dtor_BSSpeedSampleStateData : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Outer_BSTArray_dtor_BSSpeedSampleStateData() throw();
};

Outer_BSTArray_dtor_BSSpeedSampleStateData::~Outer_BSTArray_dtor_BSSpeedSampleStateData() throw()
{
    Inner* items = (Inner*)data;
    if (items)
    {
        uint32_t count = size;
        if (count)
        {
            uint64_t n = count;
            do
            {
                items->~Inner();
                ++items;
                --n;
            } while (n != 0);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_dtor_BSSpeedSampleStateData

// @f4 0x1416f1d50  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AnimationSpeedContour {
struct ObjectPointer
{
    RefCountedObject* object;

    ~ObjectPointer()
    {
        RefCountedObject* value = object;
        if (value && _InterlockedDecrement(&value->refCount) == 0)
        {
            delete value;
        }
    }
};

struct ObjectArray
{
    ObjectPointer* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ObjectArray* array);
void BSTArrayHeapAllocator_dtor(ObjectArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_dtor_AnimationSpeedContour(ObjectArray* array)
{
    ObjectPointer* entry = array->entries;
    if (entry)
    {
        const uint32_t entryCount = array->count;
        if (entryCount)
            for (size_t remaining = entryCount; remaining; --remaining, ++entry)
                entry->~ObjectPointer();
        BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_AnimationSpeedContour

// @f4 0x1416f1dd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_dtor {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPoint2_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint2Array::BSTArray_NiPoint2_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_dtor

// @f4 0x1416f1e90
namespace ns_BSSpeedSampleStateData_DirectionSampleData_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct DirectionSampleData : BSTArrayHeapAllocator, BSTArrayBase {
    void BSSpeedSampleStateData_DirectionSampleData_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DirectionSampleData::BSSpeedSampleStateData_DirectionSampleData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSSpeedSampleStateData_DirectionSampleData_dtor

// @f4 0x1416f2020
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CollectionAnimationSpeedContour {
// Declarations for the creator base and the heap used by the sized release path.

template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

extern unsigned char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, int flags);

// Scalar deleting destructor: runs the base destructor and releases the block when bit 0 is set.
void* AutoRegisterCreator_scalar_deleting_dtor_CollectionAnimationSpeedContour(IBSTCreator<AnimationSpeedContour>* self, unsigned char freeStorage) {
    self->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (freeStorage & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CollectionAnimationSpeedContour

// @f4 0x1416f2070
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_IndividualClipAnimationSpeedContour {

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<IndividualClipAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* AutoRegisterCreator_IndividualClipAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* object, uint32_t flags)
{
    object->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_IndividualClipAnimationSpeedContour

// @f4 0x1416f20c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour {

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
//   AutoRegisterCreator<SpeedSampledAnimationSpeedContour, BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* AutoRegisterCreator_SpeedSampledAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour

// @f4 0x1416f2110
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CollectionAnimationSpeedContour {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_CollectionAnimationSpeedContour(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::AutoRegisterFactory_scalar_deleting_dtor_CollectionAnimationSpeedContour(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CollectionAnimationSpeedContour

// @f4 0x1416f2160
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_IndividualClipAnimationSpeedContour {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_IndividualClipAnimationSpeedContour(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::AutoRegisterFactory_scalar_deleting_dtor_IndividualClipAnimationSpeedContour(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_IndividualClipAnimationSpeedContour

// @f4 0x1416f21b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


// src: RTTI (IBSTCreator<AnimationSpeedContour>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour(unsigned int flags);
};

template <>
void* IBSTCreator<AnimationSpeedContour>::AutoRegisterFactory_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour

// @f4 0x1416f2200
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CollectionAnimationSpeedContour {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_AnimationSpeedContour_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct IBSTCreatorAnimationSpeedContour {
    void* vtable;
};

// Stores the creator's vtable, then frees the object when the low flag bit is set.
void* BSTDerivedCreator_scalar_deleting_dtor_CollectionAnimationSpeedContour(IBSTCreatorAnimationSpeedContour* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_AnimationSpeedContour_vftable;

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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CollectionAnimationSpeedContour

// @f4 0x1416f2250
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IndividualClipAnimationSpeedContour {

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
//   BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* BSTDerivedCreator_IndividualClipAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_IndividualClipAnimationSpeedContour

// @f4 0x1416f22a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour {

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
//   BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<AnimationSpeedContour>* BSTDerivedCreator_SpeedSampledAnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_SpeedSampledAnimationSpeedContour

// @f4 0x1416f22f0
namespace ns_IBSTCreator_AnimationSpeedContour_scalar_deleting_dtor {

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

// src: RTTI (IBSTCreator<AnimationSpeedContour> vtable slot 0, the scalar deleting destructor)
IBSTCreator<AnimationSpeedContour>* IBSTCreator_AnimationSpeedContour_ScalarDeletingDestructor(IBSTCreator<AnimationSpeedContour>* creator, uint32_t flags)
{
    creator->IBSTCreator<AnimationSpeedContour>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_AnimationSpeedContour_scalar_deleting_dtor

// @f4 0x1416f2340
namespace ns_CollectionAnimationSpeedContour_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member58
{
	char data[0x8];
};

struct CollectionAnimationSpeedContour
{
	void** pVtable;
	char pad08[0x50];
	Member58 ContourA;
};
extern void* CollectionAnimationSpeedContour_vftable[];
void BSTArray_dtor_AnimationSpeedContour(void* apThis);
void AnimationSpeedContour_dtor(CollectionAnimationSpeedContour* apThis);

CollectionAnimationSpeedContour* CollectionAnimationSpeedContour_scalar_deleting_dtor(CollectionAnimationSpeedContour* apThis, unsigned int auiFlags)
{
	apThis->pVtable = CollectionAnimationSpeedContour_vftable;
	BSTArray_dtor_AnimationSpeedContour(&apThis->ContourA);
	AnimationSpeedContour_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CollectionAnimationSpeedContour_scalar_deleting_dtor

// @f4 0x1416f23b0
namespace ns_BSSpeedSampleStateData_DirectionSampleData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct DirectionSampleData {
    BSTArrayHeapAllocator allocator;
    uint32_t SpeedSampleA_iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSSpeedSampleStateData_DirectionSampleData_scalar_deleting_dtor(DirectionSampleData* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->SpeedSampleA_iSize = 0;
    }
    BSTArrayBase_dtor(&object->SpeedSampleA_iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSSpeedSampleStateData_DirectionSampleData_scalar_deleting_dtor

// @f4 0x1416f2430
namespace ns_IndividualClipAnimationSpeedContour_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class AnimationContourBase_AnimationSpeedContour_dtor {
public:
    virtual ~AnimationContourBase_AnimationSpeedContour_dtor() throw();

private:
    char reserved[0x60];
};


// src: RTTI
class IndividualClipAnimationSpeedContour : public AnimationContourBase_AnimationSpeedContour_dtor {
public:
    virtual ~IndividualClipAnimationSpeedContour() throw() {}

    static void operator delete(void* memory) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    void* IndividualClipAnimationSpeedContour_scalar_deleting_dtor(unsigned int flags);

private:
    BSFixedString_dtor_ clipName;
};

void* IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour_scalar_deleting_dtor(unsigned int flags) {
    this->IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_IndividualClipAnimationSpeedContour_scalar_deleting_dtor

// @f4 0x1416f24a0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void SpeedSampledAnimationSpeedContour_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SpeedSampledAnimationSpeedContour_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    SpeedSampledAnimationSpeedContour_dtor(apArg1, apArg2);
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

// @f4 0x1416f2500  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteClasses_2 {
// BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed {
    BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::Add(const BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed*>(data)[index]) BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_float_AnimationSpeedInformationTypes_AnimationSpeedInformationConcreteClasses_2

// @f4 0x1416f2570  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
// AnimationSpeedInformationTypes::RequestedSpeed
struct RequestedSpeed {
    RequestedSpeed(const RequestedSpeed& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>
struct AnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const RequestedSpeed& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t AnimationSpeedInformationTypes_RequestedSpeedArrayScrap::Add(const RequestedSpeed& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(RequestedSpeed));
    if (index != (uint32_t)-1) {
        new (&static_cast<RequestedSpeed*>(data)[index]) RequestedSpeed(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416f25d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationSpeedInformationConcreteClasses {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationSpeedInformationConcreteClasses

// @f4 0x1416f2610  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator {
struct AnimationSpeedInformationTypes_RequestedSpeed;  // AnimationSpeedInformationTypes::RequestedSpeed
class ScrapHeap;

// BSTArray<AnimationSpeedInformationTypes::RequestedSpeed, BSScrapArrayAllocator>
struct AnimationSpeedInformationTypes_RequestedSpeedArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AnimationSpeedInformationTypes_RequestedSpeedArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(AnimationSpeedInformationTypes::RequestedSpeed) */);
}
}   // namespace ns_BSTArray_AddUninitialized_AnimationSpeedInformationTypes_RequestedSpeed_BSScrapArrayAllocator

// @f4 0x1416f2660  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_Clear {
struct BSTTupleFloatFloat;  // BSTTuple<float,float>

// BSTArray<BSTTuple<float,float>, BSTArrayHeapAllocator>
struct BSTTupleFloatFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleFloatFloatArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_Clear

// @f4 0x1416f2690  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSSpeedSampleStateData {
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_Clear_BSSpeedSampleStateData(int64_t *self,char abFreeMemory)

{
  int64_t *value1;
  uint64_t value2;

  value1 = (int64_t *)*self;
  if (value1 != (int64_t *)0x0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        if (*value1 != 0) {
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
          *(uint32_t *)(value1 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value1));
        value1 = value1 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_BSSpeedSampleStateData

// @f4 0x1416f2720  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_Clear {
struct NiPoint2;  // NiPoint2

// BSTArray<NiPoint2, BSTArrayHeapAllocator>
struct NiPoint2Array : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiPoint2Array::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_Clear

// @f4 0x1416f2760  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_AnimationSpeedInformationTypes {
void AnimationSpeedInformationTypes_RequestedSpeed_ctor(void* item);

struct Owner
{
    uint64_t* items;
};

void BSTArray_ConstructDefaultItems_AnimationSpeedInformationTypes(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* item = (uint8_t*)&owner->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (item != 0)
            AnimationSpeedInformationTypes_RequestedSpeed_ctor(item + 4);
        item += 8;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_AnimationSpeedInformationTypes

// @f4 0x1416f27b0  bscore/BSTScatterTable.h:209
void BSFixedString_ctor_2(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_AnimationSpeedContour_32(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}

// @f4 0x1416f2800  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CollectionAnimationSpeedContour {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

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


class AnimationSpeedContour_ctor_
{
public:
    AnimationSpeedContour_ctor_() throw();
    virtual void Dummy0();

    char pad08[0x58 - 8];
};

// src: RTTI (class name)
class CollectionAnimationSpeedContour : public AnimationSpeedContour_ctor_
{
public:
    CollectionAnimationSpeedContour() throw() : flag(0) {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual void Dummy0();

    LocalBSTArray<void*> contours;     // 0x58
    char flag;                      // 0x70
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
AnimationSpeedContour* BSTDerivedCreator<CollectionAnimationSpeedContour, AnimationSpeedContour>::Create()
{
    return (AnimationSpeedContour*)new CollectionAnimationSpeedContour();
}
}   // namespace ns_BSTDerivedCreator_Create_CollectionAnimationSpeedContour

// @f4 0x1416f2890  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_IndividualClipAnimationSpeedContour {
// vtable of IndividualClipAnimationSpeedContour (src: RTTI)
extern const void* const IndividualClipAnimationSpeedContour_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern float NiPoint3_ZERO[3];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned);
void AnimationSpeedContour_ctor(void* contour);
void BSFixedString_ctor(void* member);

struct IndividualClipAnimationSpeedContour {
    const void* const* vtable;
    uint8_t baseData[0x50];
    float offset[3];
    uint32_t unknown64;
    uint8_t member68[8];
    uint32_t fSpeed;
};

// src: RTTI (BSTDerivedCreator<IndividualClipAnimationSpeedContour, AnimationSpeedContour>: creates one contour)
IndividualClipAnimationSpeedContour* CreateIndividualClipAnimationSpeedContour()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    IndividualClipAnimationSpeedContour* contour = static_cast<IndividualClipAnimationSpeedContour*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(IndividualClipAnimationSpeedContour), 0, false));
    if (contour) {
        AnimationSpeedContour_ctor(contour);
        contour->vtable = IndividualClipAnimationSpeedContour_vftable;
        contour->offset[0] = NiPoint3_ZERO[0];
        contour->offset[1] = NiPoint3_ZERO[1];
        contour->offset[2] = NiPoint3_ZERO[2];
        BSFixedString_ctor(contour->member68);
        contour->fSpeed = 0;
        return contour;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_IndividualClipAnimationSpeedContour

// @f4 0x1416f2930  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_SpeedSampledAnimationSpeedContour {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// Stand-ins for the BSTArray constructors, which BSTArray.h does not declare yet (see its notes).
class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

struct BSSpeedSampleStateData
{
    BSSpeedSampleStateData() throw();
    char data[0x30];
};

// Stand-in for AnimationSpeedContour (src: RTTI); its constructor is AnimationSpeedContour_ctor.
class AnimationSpeedContour_ctor_
{
public:
    AnimationSpeedContour_ctor_() throw();
    virtual ~AnimationSpeedContour_ctor_();

    char pad08[0x58 - 0x8];
};


// src: RTTI (class name)
class Array : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_ {};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour_ctor_
{
public:
    SpeedSampledAnimationSpeedContour() throw() { flag = true; }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }

    virtual ~SpeedSampledAnimationSpeedContour();

    BSSpeedSampleStateData member;                    // 0x58
    Array items;

    bool flag;                                      // 0xa0
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* Create();
};

template <>
AnimationSpeedContour* BSTDerivedCreator<SpeedSampledAnimationSpeedContour, AnimationSpeedContour>::Create()
{
    return (AnimationSpeedContour*)new SpeedSampledAnimationSpeedContour();
}
}   // namespace ns_BSTDerivedCreator_Create_SpeedSampledAnimationSpeedContour

// @f4 0x1416f29d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CollectionAnimationSpeedContour(void*, AnimationSpeedContour* product)
{
    delete product;
}
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f29f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_IndividualClipAnimationSpeedContour(void*, AnimationSpeedContour* product)
{
    delete product;
}
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f2a10  bssystem/bstcreatefactory.h:111
#pragma push_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef AnimationSpeedContour_DESTRUCTOR_DECLARED
#define AnimationSpeedContour_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_SpeedSampledAnimationSpeedContour(void*, AnimationSpeedContour* product)
{
    delete product;
}
#pragma pop_macro("AnimationSpeedContour_DESTRUCTOR_DECLARED")

// @f4 0x1416f2a30  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1416f2a40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSSpeedSampleStateData {
void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);

struct Entry32
{
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
};

struct EntryOwner
{
    Entry32* entries;
};

void BSTArray_DestructItems_BSSpeedSampleStateData(EntryOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry32* entry = &owner->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry->allocator.data != nullptr)
        {
            entry->allocator.Deallocate();
            entry->unk10 = 0;
        }
        BSTArrayBase_dtor(&entry->unk10);
        BSTArrayHeapAllocator_dtor(&entry->allocator);
        ++entry;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSSpeedSampleStateData

// @f4 0x1416f2aa0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_NiPoint2_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1416f2ab0  bscore/BSTArray.inl:510
__int64 BSTArray_GetFirst_BSTTuple(const __int64* value)
{
    return *value;
}

// @f4 0x1416f2ac0  bscore/BSTArray.inl:510
__int64 BSTArray_NiPoint2_BSTArrayHeapAllocator_GetFirst(const __int64* value)
{
    return *value;
}

// @f4 0x1416f2ad0  bscore/BSTArray.inl:537
uint64_t BSTArray_GetLast_float(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}

// @f4 0x1416f2ae0  bscore/BSTArray.inl:537
uint64_t BSTArray_GetLast_BSTSmartPointer(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}

// @f4 0x1416f2af0  bscore/BSTArray.inl:537
namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_GetLast {
// src: reasoned (an array of pointers: data at 0x00, size at 0x10)
struct PointerArray
{
    void** BSTArray_NiPoint2_BSTArrayHeapAllocator_GetLast() const;

    void**   data; // 0x00
    uint64_t unk08;
    uint32_t size; // 0x10
};

// back(): the address of the last element.
void** PointerArray::BSTArray_NiPoint2_BSTArrayHeapAllocator_GetLast() const
{
    return &data[size - 1];
}
}   // namespace ns_BSTArray_NiPoint2_BSTArrayHeapAllocator_GetLast

// @f4 0x1416f2b00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSFixedString, IBSTCreator<AnimationSpeedContour>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorAnimationSpeedContourEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<AnimationSpeedContour>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorAnimationSpeedContourEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* GetNewEntry(BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorAnimationSpeedContourEntry* BSFixedStringIBSTCreatorAnimationSpeedContourEntryKernel::GetNewEntry(BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entries)
{
    BSFixedStringIBSTCreatorAnimationSpeedContourEntry* entry = nullptr;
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

// @f4 0x1416f2ba0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_AnimationSpeedInformationTypes {
struct Pair
{
    Pair(const Pair& other) : first(other.first), second(other.second) {}

    uint32_t first;
    uint32_t second;
};

struct PairArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

// BSTArrayBase insert of uninitialised items (not declared in BSTArray.h yet).
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts a copy of the value at the index; true on success.
bool BSTArray_Insert_AnimationSpeedInformationTypes(PairArray* array, uint32_t aiIndex, const Pair* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, aiIndex, sizeof(Pair));
    if (inserted)
        new (&((Pair*)array->data)[aiIndex]) Pair(*aValue);
    return inserted;
}
}   // namespace ns_BSTArray_Insert_AnimationSpeedInformationTypes

// @f4 0x1416f2c20  bscore/BSTArray.inl:1024
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

uint64_t BSTArray_InsertUninitialized_AnimationSpeedInformationTypes(uint64_t self, uint64_t aiIndex)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    localState1.value2 = self;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((self + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(aiIndex), 8);
    return callResult1;
}

// @f4 0x1416f2c70  bssystem/bstfactory.h:100
namespace ns_BSTFactoryManager_RegisterFactory_AnimationSpeedContour {
void BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_AnimationSpeedContour(uint64_t* object, uint64_t arName, uint64_t apFactory)
{
    BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(object + 1, arName, &apFactory);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_AnimationSpeedContour

// @f4 0x1416f2c90  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_AnimationSpeedContour_32 {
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
void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC_2(HashTable* table, HashEntry* entries, uint32_t hash, HashEntry* entry);

void BSTScatterTableBase_Rehash_AnimationSpeedContour_32(HashTable* table)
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
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC_2(table, table->entries, hash, entry);
            }
            ++entry;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AnimationSpeedContour_32

// @f4 0x1416f2d50  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_RequestedSpeed {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, aiAllocSize, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_RequestedSpeed

// @f4 0x1416f2da0  bscore/BSTScatterTable.h:370
extern HashEntry* BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_32(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationSpeedContour_32(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}

// @f4 0x1416f2ef0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcret_2 {
// Engine helpers, bound by address.
extern void BSCRC32_GenerateCRC_uint64(void* result, void* key, bool flag);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(void* self, void* list, uint32_t value, void* arg2, void* arg3, uint8_t* out);
extern void BSTScatterTableBase_Rehash_AnimationSpeedContour_32(void* self);

// The owning object: it keeps a list handle at 0x318.
struct Object {
    uint8_t unknown[0x318];
    void* list;
};

void BSTScatterTableBase_SetAtImpl_AnimationSpeedContour_32(Object* self, void** aKey, void* aValue)
{
    uint32_t scratch;
    BSCRC32_GenerateCRC_uint64(&scratch, *aKey, false);
    uint32_t value = scratch;
    uint8_t out;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcreteC(self, self->list, value, aKey, aValue, &out))
        BSTScatterTableBase_Rehash_AnimationSpeedContour_32(self);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_AnimationSpeedInformationConcret_2

// @f4 0x1416f2f80  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        ok = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSTTuple_float_float_BSTArrayHeapAllocator_SetSize

// @f4 0x1416f3010  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_AnimationSpeedInformationTypes {
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeed;  // BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>
struct BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_AnimationSpeedInformationTypes(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSTTupleFloatAnimationSpeedInformationTypes_RequestedSpeedArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 8  /* sizeof(BSTTuple<float,AnimationSpeedInformationTypes::RequestedSpeed>) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_AnimationSpeedInformationTypes(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_ConstructDefaultItems_AnimationSpeedInformationTypes(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SetSize_AnimationSpeedInformationTypes

// @f4 0x142ae0e30  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:28
namespace ns_init_CollectionAnimationSpeedContourNameSC {
class BSFixedString;

extern BSFixedString CollectionAnimationSpeedContourNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_CollectionAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeCollectionAnimationSpeedContourNameFixedString()
{
    BSFixedString_ctor_char(&CollectionAnimationSpeedContourNameSC, "CollectionAnimationSpeedContourName");
    atexit_atonexit(atexit_CollectionAnimationSpeedContourNameSC);
}
}   // namespace ns_init_CollectionAnimationSpeedContourNameSC

// @f4 0x142ae0e60  bscore/bscoremath.h:47
extern float DEG_1_AnimationSpeedInformationConcreteClasses;
extern float DEG_15_AnimationSpeedInformationConcreteClasses;

// Derives one global setting from another at startup.
void init_DEG_15_AnimationSpeedInformationConcreteClasses()
{
    DEG_15_AnimationSpeedInformationConcreteClasses = DEG_1_AnimationSpeedInformationConcreteClasses * 15.0f;
}

// @f4 0x142ae0e80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_AnimationSpeedInformationConcreteClasses {
extern float DEG_TO_RAD_AnimationSpeedInformationConcreteClasses;
extern float DEG_1_AnimationSpeedInformationConcreteClasses;

void init_DEG_1_AnimationSpeedInformationConcreteClasses()
{
    DEG_1_AnimationSpeedInformationConcreteClasses = DEG_TO_RAD_AnimationSpeedInformationConcreteClasses;
}
}   // namespace ns_init_DEG_1_AnimationSpeedInformationConcreteClasses

// @f4 0x142ae0ea0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:26
class BSFixedString;

extern BSFixedString IndividualClipAnimationSpeedContourNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_IndividualClipAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeIndividualClipAnimationSpeedContourFixedString()
{
    BSFixedString_ctor_char(&IndividualClipAnimationSpeedContourNameSC, "IndividualClipAnimationSpeedContour");
    atexit_atonexit(atexit_IndividualClipAnimationSpeedContourNameSC);
}

// @f4 0x142ae0ed0  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:27
namespace ns_init_SpeedSampledAnimationSpeedContourNameSC {
class BSFixedString;

extern BSFixedString SpeedSampledAnimationSpeedContourNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_SpeedSampledAnimationSpeedContourNameSC();

// src: The initializer's string literal supplies the name.
void InitializeSpeedSampledAnimationSpeedContourFixedString()
{
    BSFixedString_ctor_char(&SpeedSampledAnimationSpeedContourNameSC, "SpeedSampledAnimationSpeedContour");
    atexit_atonexit(atexit_SpeedSampledAnimationSpeedContourNameSC);
}
}   // namespace ns_init_SpeedSampledAnimationSpeedContourNameSC

// @f4 0x142ae0f00  bsanimation/AnimationSpeedInformationConcreteClasses.cpp:22
extern float DEG_1_AnimationSpeedInformationConcreteClasses;
extern float fDirectionAngleDifferenceToUseBinForSC;

void init_fDirectionAngleDifferenceToUseBinForSC()
{
    fDirectionAngleDifferenceToUseBinForSC = DEG_1_AnimationSpeedInformationConcreteClasses;
}

// @f4 0x142ae0f20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInforma_2 {
extern float DEG_15_AnimationSpeedInformationConcreteClasses;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInforma_2()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInformationConcreteClasses = DEG_15_AnimationSpeedInformationConcreteClasses;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_AnimationSpeedInforma_2

// @f4 0x142bfc7d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CollectionAnimationSpeedContourNameSC;
void BSFixedString_dtor(void *object);

void atexit_CollectionAnimationSpeedContourNameSC() { BSFixedString_dtor(&CollectionAnimationSpeedContourNameSC); }

// @f4 0x142bfc7e0
namespace ns_atexit_IndividualClipAnimationSpeedContourNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndividualClipAnimationSpeedContourNameSC;
void BSFixedString_dtor(void *object);

void atexit_IndividualClipAnimationSpeedContourNameSC() { BSFixedString_dtor(&IndividualClipAnimationSpeedContourNameSC); }
}   // namespace ns_atexit_IndividualClipAnimationSpeedContourNameSC

// @f4 0x142bfc7f0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpeedSampledAnimationSpeedContourNameSC;
void BSFixedString_dtor(void *object);

void atexit_SpeedSampledAnimationSpeedContourNameSC() { BSFixedString_dtor(&SpeedSampledAnimationSpeedContourNameSC); }

// @f4 0x142bfc800


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxSpeedAdjustmentPercentS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxSpeedAdjustmentPercent:Animation" (the key of the setting at fMaxSpeedAdjustmentPercentS)
void DestroyINISetting_fMaxSpeedAdjustmentPercent_Animation()
{
	fMaxSpeedAdjustmentPercentS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxSpeedAdjustmentPercentS));
	Setting_dtor(&fMaxSpeedAdjustmentPercentS);
}

// @f4 0x142bfc840
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_AnimationSpeedContour_vftable;
extern void* registerCollectionAnimationSpeedContour;

void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerCollectionAnimationSpeedContour()
{
    registerCollectionAnimationSpeedContour = &IBSTCreator_AnimationSpeedContour_vftable;
}

// @f4 0x142bfc850
namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_AnimationSpeedContour_vftable;
extern void* registerIndividualClipAnimationSpeedContour;

void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour()
{
    registerIndividualClipAnimationSpeedContour = &IBSTCreator_AnimationSpeedContour_vftable;
}
}   // namespace ns_atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerIndividualClipAnimationSpeedContour

// @f4 0x142bfc860
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_AnimationSpeedContour_vftable;
extern void* registerSpeedSampledAnimationSpeedContour;

void atexit_AnimationSpeedInformationConcreteClasses_InitSDM_registerSpeedSampledAnimationSpeedContour()
{
    registerSpeedSampledAnimationSpeedContour = &IBSTCreator_AnimationSpeedContour_vftable;
}
