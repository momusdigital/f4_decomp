// Functions of bsaudio/BSMultisound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "shared/ArrayCount.h"
#include "shared/AttenIndexPair.h"
#include "shared/SortList.h"
#include "shared/BSISoundOutputModel.h"
#include "shared/BSISoundCategory.h"
#include "types/ScrapHeap.h"

// @f4 0x141af0270  bsaudio/BSMultisound.cpp:100
// src: reasoned; a 0x68-byte entry with a 32-bit value at +0x58
struct Entry {
    char unk00[0x58];
    unsigned int value;  // 58
    char unk5c[0xc];
};

struct Table {
    Entry* entries;  // 00
    void* unk08;               // 08
    void* unk10;               // 10
    unsigned int current;      // 18
};

// src: reasoned; the +0x58 value of the current entry. Name unknown.
unsigned int BSMultisound_QMasterID(const Table* table)
{
    return table->entries[table->current].value;
}

// @f4 0x141af0290  bsaudio/BSMultisound.cpp:106
namespace ns_BSMultisound_GetForwardingList {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x141af0290 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<T*>(pBuffer) + index) T(item);
    }
};

class BSIPlaybackCharacteristics;

// A BSResource::ID: the hashed file, extension and directory.  src: PC_PDB_2019 (layout)
struct Unknown_ResourceID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

// A BSTSmallArray<BSAudioMonitor::Request, 3>.
struct Unknown_MonitorArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint64_t local[3];
    };
    BSTArrayBase base;
};

// BSISoundDescriptor::Resolution.  src: PC_PDB_2019 (layout)
struct Unknown_Resolution {
    Unknown_ResourceID File;
    uint32_t uiSourceID;
    uint32_t uiAlternateID;
    uint32_t uiFlags;
    const BSIPlaybackCharacteristics* pPlayback;
    const BSISoundOutputModel* pOutput;
    const BSISoundCategory* pCategory;
    Unknown_MonitorArray MonitorsA;
};

// BSSoundHandle.  src: PC_PDB_2019 (layout)
struct Unknown_SoundHandle {
    uint32_t iSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// BSMultisoundComponent: one sound of a multisound.  src: PC_PDB_2019 (layout)
struct Unknown_Component {
    Unknown_Resolution Res;
    Unknown_SoundHandle Hndl;
    bool bInitialized;
};

// A BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>.
class Unknown_ComponentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Component& operator[](uint32_t index) const { return static_cast<Unknown_Component*>(data)[index]; }
};

// A sound made of several component sounds.  src: PC_PDB_2019 BSMultisound (layout)
class BSMultisound {
public:
    void GetForwardingList(uint32_t auiMultisoundID, BSScrapArray<uint32_t>& arList) const;

    Unknown_ComponentArray ComponentA;
    uint32_t uiMasterIndex;
    uint32_t uiUsageFlags;
};

// Lists the sound ids of the initialized components other than the master sound auiMultisoundID.
// src: PC_PDB_2019 0x141af0290
void BSMultisound::GetForwardingList(uint32_t auiMultisoundID, BSScrapArray<uint32_t>& arList) const
{
    for (uint32_t i = 0; i < ComponentA.size; ++i) {
        const Unknown_Component& component = ComponentA[i];
        if (component.bInitialized && (i != uiMasterIndex || auiMultisoundID != ComponentA[uiMasterIndex].Hndl.iSoundID)) {
            uint32_t soundID = component.Hndl.iSoundID;
            arList.Add(soundID);
        }
    }
}
}   // namespace ns_BSMultisound_GetForwardingList

// @f4 0x141af0590  bsaudio/BSMultisound.cpp:33
namespace ns_GetSortedAttenArray {
// The sound's attenuation curve.
class BSIAttenuationCharacteristics
{
public:
    virtual void Unk00();
    virtual void GetMaxDistance();
    virtual void GetAttenCurve();
    virtual float GetValue(float afDist);
};

// The descriptor a multisound component plays.
class BSISoundOutputModel
{
public:
    virtual void Unk00();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual void DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual void DoGetAudibility();
    virtual void DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* GetAttenuationCurve();
};

class BSMultisoundComponent
{
public:
    char pad00[0x20];
    BSISoundOutputModel* pDescriptor;     // 0x20
    char pad28[0x68 - 0x28];
};

struct AttenIndexPair
{
    uint32_t uiIndex;   // 0x00
    float fAtten;       // 0x04
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }
};

typedef BSTArray<AttenIndexPair, BSScrapArrayAllocator> AttenArray;

// The sort predicate (an empty function object).
struct AttenLess
{
};

uint32_t ArrayPartitionRecursive_AttenIndexPair(AttenArray& arArray, AttenLess& arPred, uint32_t auiLow, uint32_t auiHigh);  // ArrayPartitionRecursive
void ArrayQuickSortRecursive_AttenIndexPair(AttenArray& arArray, AttenLess& arPred, uint32_t auiLow, uint32_t auiHigh);      // ArrayQuickSortRecursive

inline void ArrayQuickSort(AttenArray& arArray, AttenLess arPred)
{
    uint32_t uiSize = arArray.size;
    if (uiSize > 1)
    {
        uint32_t uiHigh = uiSize - 1;
        if (0 < uiHigh)
        {
            uint32_t uiPivot = ArrayPartitionRecursive_AttenIndexPair(arArray, arPred, 0, uiHigh);
            if (uiPivot > 0)
                ArrayQuickSortRecursive_AttenIndexPair(arArray, arPred, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                ArrayQuickSortRecursive_AttenIndexPair(arArray, arPred, uiPivot + 1, uiHigh);
        }
    }
}

// src: PC_PDB_2019 0x141af0590 (`anonymous namespace'::GetSortedAttenArray)
void GetSortedAttenArray_BSScrapArray_AttenIndexPair(AttenArray& arAttenA, const BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>& arCompA, float afDist)
{
    for (uint32_t i = 0; i < arCompA.size; ++i)
    {
        float fAtten = 0.0f;
        const BSMultisoundComponent& rComp = arCompA[i];
        if (rComp.pDescriptor)
        {
            BSIAttenuationCharacteristics* pCurve = rComp.pDescriptor->GetAttenuationCurve();
            if (pCurve)
                fAtten = pCurve->GetValue(afDist);
            else
                fAtten = 1.0f;
        }
        arAttenA[i].fAtten = fAtten;
        arAttenA[i].uiIndex = i;
    }

    ArrayQuickSort(arAttenA, AttenLess());
}
}   // namespace ns_GetSortedAttenArray

// @f4 0x141af0720  bsaudio/BSMultisound.cpp:126
uint64_t BSSoundHandle_IsValid(uint64_t);

bool BSMultisound_lambda_d1e6de3c_operator_call(uint64_t self, uint64_t arComp)
{
    const uint64_t callResult1 = BSSoundHandle_IsValid(arComp + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}

// @f4 0x141af0750  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_AttenIndexPair {
// src: PC_PDB_2019 0x141af0750

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace {
	struct AttenIndexPair {
		unsigned int uiIndex;
		float fAtten;
	};
}

struct AttenCompareFunctor {
	bool operator()(const AttenIndexPair& arLeft, const AttenIndexPair& arRight) const
	{
		return arLeft.fAtten < arRight.fAtten;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot))
			--uiHigh;
		while (uiLow < uiHigh && !arFunctor(arArray[uiLow], kPivot))
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pFirst = (unsigned __int64*)&arArray[uiLow];
			unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
			unsigned __int64 kTemp = *pFirst;
			*pFirst = *pSecond;
			*pSecond = kTemp;
		}
	}
	unsigned __int64* pFirst = (unsigned __int64*)&arArray[aiLowIndex];
	unsigned __int64* pSecond = (unsigned __int64*)&arArray[uiHigh];
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pSecond;
	*pSecond = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<AttenIndexPair, AttenCompareFunctor, BSScrapArrayAllocator>(BSTArray<AttenIndexPair, BSScrapArrayAllocator>&, const AttenCompareFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_AttenIndexPair

// @f4 0x141af0870  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_AttenIndexPair {
struct SortEntry
{
    uint32_t index;
    float score;
};

struct ScorePredicate;

struct ScoreArray
{
    void* allocator;
    SortEntry* entries;
    size_t capacity;
    uint32_t count;

    uint32_t ArrayPartitionRecursive_AttenIndexPair(const ScorePredicate& predicate, uint32_t first, uint32_t last);
    void ArrayQuickSortRecursive_AttenIndexPair(const ScorePredicate& predicate, uint32_t first, uint32_t last);
};

void ScoreArray::ArrayQuickSortRecursive_AttenIndexPair(const ScorePredicate& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    while (aiLowIndex < aiHighIndex)
    {
        const uint32_t pivot = ArrayPartitionRecursive_AttenIndexPair(arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0)
            ArrayQuickSortRecursive_AttenIndexPair(arFunctor, aiLowIndex, pivot - 1);

        if (pivot >= count - 1)
            break;
        aiLowIndex = pivot + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_AttenIndexPair

// @f4 0x141af0900  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BSMultisoundComponent {
namespace BSContainer
{
    enum ForEachResult
    {
        kBreak = 0,
        kContinue = 1
    };
}


// BSSoundHandle::GetSoundType
bool BSSoundHandle_IsValid(BSSoundHandle* handle);

struct BSMultisoundComponent
{
    char pad00[0x58];
    BSSoundHandle soundHandle;  // 0x58
    char pad60[8];
};

struct Lambda
{
    bool* pbResult;

    BSContainer::ForEachResult operator()(BSMultisoundComponent& aComponent) const
    {
        *pbResult = BSSoundHandle_IsValid(&aComponent.soundHandle);
        return *pbResult == false ? BSContainer::kContinue : BSContainer::kBreak;
    }
};

struct MultisoundArray
{
    BSMultisoundComponent* data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    BSMultisoundComponent* begin() { return size == 0 ? 0 : data; }
    BSMultisoundComponent* end() { return size == 0 ? 0 : data + size; }

    BSContainer::ForEachResult ForEach(const Lambda& functor);
};

// src: PC_PDB_2019 0x141af0900
BSContainer::ForEachResult MultisoundArray::ForEach(const Lambda& functor)
{
    BSMultisoundComponent* it = begin();
    BSMultisoundComponent* last = end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BSMultisoundComponent

// @f4 0x141af0990  bscore/bstarrayalg.inl:99
uint32_t ArrayPartitionRecursive_AttenIndexPair(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_AttenIndexPair(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_AttenIndexPair_lambda_ee4608bb_BSScrapArrayAllocator(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_AttenIndexPair(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_AttenIndexPair(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_AttenIndexPair(list, context, pivot + 1, last);
        }
    }
}

// @f4 0x141af0a10  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_AttenIndexPair_ctor {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialSetup(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialSetup(this, a, b);
    }
};
Obj* BSScrapArray_AttenIndexPair_ctor(Obj* self, uint32_t auiReserveSize, uint32_t auiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialSetup(self, auiReserveSize, auiInitialSize);
    return self;
}
}   // namespace ns_BSScrapArray_AttenIndexPair_ctor

// @f4 0x141af0a60  bscore/BSTArray.inl:72
namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_ctor {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialSetup(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialSetup(this, a, b);
    }
};
Obj* BSTArray_AttenIndexPair_BSScrapArrayAllocator_ctor(Obj* self, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialSetup(self, aiReserveSize, aiInitialSize);
    return self;
}
}   // namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_ctor

// @f4 0x141af0ab0  bscore/BSTArray.inl:72
void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_ctor(void* apArg1, int apArg2, int apArg3)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup(apArg1, apArg2, apArg3);
    return apArg1;
}

// @f4 0x141af0b30  bsaudio/BSMultisound.h:30
namespace ns_BSMultisoundComponent_ctor {
// union byte-array spelling; return value materialised before the tail byte.
struct BSMultisoundComponent { unsigned char pad[0x58]; int f58; union { unsigned short f5c; unsigned char b5c[2]; }; unsigned short f5e; union { unsigned char f60; unsigned char b60[1]; }; };
void BSISoundDescriptor_Resolution_ctor(BSMultisoundComponent* object);
BSMultisoundComponent* BSMultisoundComponent_ctor(BSMultisoundComponent* object) {
    BSISoundDescriptor_Resolution_ctor(object);
    object->f58 = -1;
    object->b5c[0] = 0;
    object->b5c[1] = 0;
    BSMultisoundComponent* result = object;
    result->b60[0] = 0;
    return result;
}
}   // namespace ns_BSMultisoundComponent_ctor

// @f4 0x141af0b60
namespace ns_BSScrapArray_AttenIndexPair_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AttenIndexPair_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AttenIndexPair_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AttenIndexPair_dtor

// @f4 0x141af0b90  bscore/BSTArray.inl:155
namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AttenIndexPair_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AttenIndexPair_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_dtor

// @f4 0x141af0c50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_Clear {
struct Container
{
    void *owner;
    void *data;
    uint64_t capacity;
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Container *container);

void BSTArray_AttenIndexPair_BSScrapArrayAllocator_Clear(Container *container, bool abFreeMemory)
{
    if (container->data) {
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(container);
        container->count = 0;
    }
}
}   // namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_Clear

// @f4 0x141af0cb0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_BSMultisoundComponent {
struct Resolution;
extern void BSISoundDescriptor_Resolution_ctor(Resolution*) throw();
struct Resolution {
    unsigned char data[0x58];
    Resolution() { BSISoundDescriptor_Resolution_ctor(this); }
};

struct SoundPlaybackSettings {
    int index;
    unsigned char volume;
    unsigned char frequency;
    unsigned short settings;
    bool enabled;
    unsigned char playbackState[7];

    SoundPlaybackSettings() {
        index = -1;
        volume = 0;
        frequency = 0;
        enabled = false;
    }
};

struct BSMultisoundComponent {
    Resolution sound;
    SoundPlaybackSettings playback;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x141af0cb0
void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::ConstructDefaultItems(
    unsigned aiStartIndex, unsigned aiCount) {
    BSMultisoundComponent* next = static_cast<BSMultisoundComponent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSMultisoundComponent;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSMultisoundComponent

// @f4 0x141af0d20  bscore/BSTArray.inl:1486
namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_AttenIndexPair_BSScrapArrayAllocator_InitialReserve

// @f4 0x141af0d60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 104);
}
}   // namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialReserve

// @f4 0x141af0da0  bscore/BSTArray.inl:1495
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

    bool result = BSTArrayBase_InitialReserve(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}

// @f4 0x141af0e20  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup {
class ElemArray : public BSTArrayHeapAllocator
{
public:
    bool BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup(uint32_t reserveCount, uint32_t count);
    void BSTArray_ConstructDefaultItems_BSMultisoundComponent(uint32_t first, uint32_t count);

    BSTArrayBase base;      // 0x10
};

bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

bool ElemArray::BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool ok = BSTArrayBase_InitialReserve(&base, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 0x68);
    if (ok && aiInitialSize)
    {
        BSTArray_ConstructDefaultItems_BSMultisoundComponent(0, aiInitialSize);
        base.size = aiInitialSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup
