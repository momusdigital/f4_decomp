// src/f4staging/f4blk_141af0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x141af0270
namespace f4m_141af0270 {
// src: reasoned; a 0x68-byte entry with a 32-bit value at +0x58
struct Entry_141af0270 {
    char unk00[0x58];
    unsigned int value;  // 58
    char unk5c[0xc];
};

struct Table_141af0270 {
    Entry_141af0270* entries;  // 00
    void* unk08;               // 08
    void* unk10;               // 10
    unsigned int current;      // 18
};

// src: reasoned; the +0x58 value of the current entry. Name unknown.
unsigned int FUN_141af0270(const Table_141af0270* table)
{
    return table->entries[table->current].value;
}
}   // namespace f4m_141af0270

// @f4 0x141af0290
namespace f4m_141af0290 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown141af0290Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray<T, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x141af0290 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown141af0290Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (static_cast<T*>(pBuffer) + index) T(item);
    }
};

class BSIPlaybackCharacteristics;
class BSISoundOutputModel;
class BSISoundCategory;

// A BSResource::ID: the hashed file, extension and directory.  src: PC_PDB_2019 (layout)
struct Unknown141af0290ResourceID {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;
};

// A BSTSmallArray<BSAudioMonitor::Request, 3>.
struct Unknown141af0290MonitorArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint64_t local[3];
    };
    BSTArrayBase base;
};

// BSISoundDescriptor::Resolution.  src: PC_PDB_2019 (layout)
struct Unknown141af0290Resolution {
    Unknown141af0290ResourceID File;
    uint32_t uiSourceID;
    uint32_t uiAlternateID;
    uint32_t uiFlags;
    const BSIPlaybackCharacteristics* pPlayback;
    const BSISoundOutputModel* pOutput;
    const BSISoundCategory* pCategory;
    Unknown141af0290MonitorArray MonitorsA;
};

// BSSoundHandle.  src: PC_PDB_2019 (layout)
struct Unknown141af0290SoundHandle {
    uint32_t iSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

// BSMultisoundComponent: one sound of a multisound.  src: PC_PDB_2019 (layout)
struct Unknown141af0290Component {
    Unknown141af0290Resolution Res;
    Unknown141af0290SoundHandle Hndl;
    bool bInitialized;
};

// A BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>.
class Unknown141af0290ComponentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown141af0290Component& operator[](uint32_t index) const { return static_cast<Unknown141af0290Component*>(data)[index]; }
};

// A sound made of several component sounds.  src: PC_PDB_2019 BSMultisound (layout)
class BSMultisound {
public:
    void GetForwardingList(uint32_t auiMultisoundID, BSScrapArray<uint32_t>& arList) const;

    Unknown141af0290ComponentArray ComponentA;
    uint32_t uiMasterIndex;
    uint32_t uiUsageFlags;
};

// Lists the sound ids of the initialized components other than the master sound auiMultisoundID.
// src: PC_PDB_2019 0x141af0290
void BSMultisound::GetForwardingList(uint32_t auiMultisoundID, BSScrapArray<uint32_t>& arList) const
{
    for (uint32_t i = 0; i < ComponentA.size; ++i) {
        const Unknown141af0290Component& component = ComponentA[i];
        if (component.bInitialized && (i != uiMasterIndex || auiMultisoundID != ComponentA[uiMasterIndex].Hndl.iSoundID)) {
            uint32_t soundID = component.Hndl.iSoundID;
            arList.Add(soundID);
        }
    }
}
}   // namespace f4m_141af0290

// @f4 0x141af0590
namespace f4m_141af0590 {
// The sound's attenuation curve.
class AttenuationCurve_141af0590
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual float GetValue(float afDist);
};

// The descriptor a multisound component plays.
class SoundDescriptor_141af0590
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual AttenuationCurve_141af0590* GetAttenuationCurve();
};

class BSMultisoundComponent
{
public:
    char pad00[0x20];
    SoundDescriptor_141af0590* pDescriptor;     // 0x20
    char pad28[0x68 - 0x28];
};

struct AttenIndexPair_141af0590
{
    uint32_t uiIndex;   // 0x00
    float fAtten;       // 0x04
};

class BSScrapArrayAllocator
{
public:
    void* pAllocator;   // 0x00
    void* data;         // 0x08
    uint32_t capacity;  // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(this->data)[i]; }
};

typedef BSTArray<AttenIndexPair_141af0590, BSScrapArrayAllocator> AttenArray_141af0590;

// The sort predicate (an empty function object).
struct AttenLess_141af0590
{
};

uint32_t FUN_141af0750(AttenArray_141af0590& arArray, AttenLess_141af0590& arPred, uint32_t auiLow, uint32_t auiHigh);  // ArrayPartitionRecursive
void FUN_141af0870(AttenArray_141af0590& arArray, AttenLess_141af0590& arPred, uint32_t auiLow, uint32_t auiHigh);      // ArrayQuickSortRecursive

inline void ArrayQuickSort_141af0590(AttenArray_141af0590& arArray, AttenLess_141af0590 arPred)
{
    uint32_t uiSize = arArray.size;
    if (uiSize > 1)
    {
        uint32_t uiHigh = uiSize - 1;
        if (0 < uiHigh)
        {
            uint32_t uiPivot = FUN_141af0750(arArray, arPred, 0, uiHigh);
            if (uiPivot > 0)
                FUN_141af0870(arArray, arPred, 0, uiPivot - 1);
            if (uiPivot < arArray.size - 1)
                FUN_141af0870(arArray, arPred, uiPivot + 1, uiHigh);
        }
    }
}

// src: PC_PDB_2019 0x141af0590 (`anonymous namespace'::GetSortedAttenArray)
void FUN_141af0590(AttenArray_141af0590& arAttenA, const BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>& arCompA, float afDist)
{
    for (uint32_t i = 0; i < arCompA.size; ++i)
    {
        float fAtten = 0.0f;
        const BSMultisoundComponent& rComp = arCompA[i];
        if (rComp.pDescriptor)
        {
            AttenuationCurve_141af0590* pCurve = rComp.pDescriptor->GetAttenuationCurve();
            if (pCurve)
                fAtten = pCurve->GetValue(afDist);
            else
                fAtten = 1.0f;
        }
        arAttenA[i].fAtten = fAtten;
        arAttenA[i].uiIndex = i;
    }

    ArrayQuickSort_141af0590(arAttenA, AttenLess_141af0590());
}
}   // namespace f4m_141af0590

// @f4 0x141af0720
namespace f4m_141af0720 {
uint64_t FUN_141ac81f0(uint64_t);

bool FUN_141af0720(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141ac81f0(arg2 + 0x58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace f4m_141af0720

// @f4 0x141af0750
namespace f4m_141af0750 {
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
}   // namespace f4m_141af0750

// @f4 0x141af0870
namespace f4m_141af0870 {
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

    uint32_t FUN_141af0750(const ScorePredicate& predicate, uint32_t first, uint32_t last);
    void FUN_141af0870(const ScorePredicate& predicate, uint32_t first, uint32_t last);
};

void ScoreArray::FUN_141af0870(const ScorePredicate& predicate, uint32_t first, uint32_t last)
{
    while (first < last)
    {
        const uint32_t pivot = FUN_141af0750(predicate, first, last);
        if (pivot != 0)
            FUN_141af0870(predicate, first, pivot - 1);

        if (pivot >= count - 1)
            break;
        first = pivot + 1;
    }
}
}   // namespace f4m_141af0870

// @f4 0x141af0900
namespace f4m_141af0900 {
namespace BSContainer
{
    enum ForEachResult
    {
        kBreak = 0,
        kContinue = 1
    };
}

// BSSoundHandle::GetSoundType
bool FUN_141ac81f0(BSSoundHandle* handle);

struct BSMultisoundComponent
{
    char pad00[0x58];
    BSSoundHandle soundHandle;  // 0x58
    char pad60[8];
};

struct Lambda_141af0900
{
    bool* pbResult;

    BSContainer::ForEachResult operator()(BSMultisoundComponent& aComponent) const
    {
        *pbResult = FUN_141ac81f0(&aComponent.soundHandle);
        return *pbResult == false ? BSContainer::kContinue : BSContainer::kBreak;
    }
};

struct MultisoundArray_141af0900
{
    BSMultisoundComponent* data;    // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    BSMultisoundComponent* begin() { return size == 0 ? 0 : data; }
    BSMultisoundComponent* end() { return size == 0 ? 0 : data + size; }

    BSContainer::ForEachResult ForEach(const Lambda_141af0900& functor);
};

// src: PC_PDB_2019 0x141af0900
BSContainer::ForEachResult MultisoundArray_141af0900::ForEach(const Lambda_141af0900& functor)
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
}   // namespace f4m_141af0900

// @f4 0x141af0990
namespace f4m_141af0990 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_141af0750(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_141af0870(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_141af0990(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_141af0750(list, context, 0, last);
            if (pivot != 0)
                FUN_141af0870(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_141af0870(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_141af0990

// @f4 0x141af0a10
namespace f4m_141af0a10 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_141af0da0(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_141af0da0(this, a, b);
    }
};
Obj* FUN_141af0a10(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_141af0da0(self, a, b);
    return self;
}
}   // namespace f4m_141af0a10

// @f4 0x141af0a60
namespace f4m_141af0a60 {
struct Sub { uint64_t unk; };
extern "C" void FUN_141b10d00(Sub* s);
extern "C" void FUN_141af0da0(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        FUN_141b10d00(&sub18);
        FUN_141af0da0(this, a, b);
    }
};
Obj* FUN_141af0a60(Obj* self, uint32_t a, uint32_t b) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    FUN_141b10d00(&self->sub18);
    FUN_141af0da0(self, a, b);
    return self;
}
}   // namespace f4m_141af0a60

// @f4 0x141af0ab0
namespace f4m_141af0ab0 {
void FUN_141af0e20(void*, int, int);
void FUN_141b10d00(void*);
void FUN_141b10fd0(void*);

void* FUN_141af0ab0(void* apArg1, int apArg2, int apArg3)
{
    FUN_141b10fd0(apArg1);
    FUN_141b10d00((uint8_t*)apArg1 + 0x10);
    FUN_141af0e20(apArg1, apArg2, apArg3);
    return apArg1;
}
}   // namespace f4m_141af0ab0

// @f4 0x141af0b30
namespace f4m_141af0b30 {
// union byte-array spelling; return value materialised before the tail byte.
struct S12 { unsigned char pad[0x58]; int f58; union { unsigned short f5c; unsigned char b5c[2]; }; unsigned short f5e; union { unsigned char f60; unsigned char b60[1]; }; };
void FUN_1402cc160(S12* object);
S12* FUN_141af0b30(S12* object) {
    FUN_1402cc160(object);
    object->f58 = -1;
    object->b5c[0] = 0;
    object->b5c[1] = 0;
    S12* result = object;
    result->b60[0] = 0;
    return result;
}
}   // namespace f4m_141af0b30

// @f4 0x141af0b60
namespace f4m_141af0b60 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141af0b60();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141af0b60()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141af0b60

// @f4 0x141af0b90
namespace f4m_141af0b90 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_141af0b90();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_141af0b90()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_141af0b90

// @f4 0x141af0c50
namespace f4m_141af0c50 {
struct Container
{
    void *owner;
    void *data;
    uint64_t capacity;
    uint32_t count;
};

void FUN_141b114b0(Container *container);

void FUN_141af0c50(Container *container, bool clearElements)
{
    if (container->data) {
        if (clearElements)
            FUN_141b114b0(container);
        container->count = 0;
    }
}
}   // namespace f4m_141af0c50

// @f4 0x141af0cb0
namespace f4m_141af0cb0 {
struct SoundComponentData;
extern void FUN_1402cc160(SoundComponentData*) throw();
struct SoundComponentData {
    unsigned char data[0x58];
    SoundComponentData() { FUN_1402cc160(this); }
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
    SoundComponentData sound;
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
}   // namespace f4m_141af0cb0

// @f4 0x141af0d20
namespace f4m_141af0d20 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141af0d20 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_141af0d20(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141af0d20::FUN_141af0d20(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141af0d20

// @f4 0x141af0d60
namespace f4m_141af0d60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141af0d60(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141af0d60(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 104);
}
}   // namespace f4m_141af0d60

// @f4 0x141af0da0
namespace f4m_141af0da0 {
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AttenIndexPair
{
    uint32_t uiIndex;
    float fVolume;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char DAT_142c49db8[];
bool FUN_141b10d50(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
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
    functor.vftable = DAT_142c49db8;

    bool result = FUN_141b10d50(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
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
}   // namespace f4m_141af0da0

// @f4 0x141af0e20
namespace f4m_141af0e20 {
class ElemArray_141af0e20 : public BSTArrayHeapAllocator
{
public:
    bool FUN_141af0e20(uint32_t reserveCount, uint32_t count);
    void FUN_141af0cb0(uint32_t first, uint32_t count);

    BSTArrayBase base;      // 0x10
};

bool FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

bool ElemArray_141af0e20::FUN_141af0e20(uint32_t reserveCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    bool ok = FUN_141b10d50(&base, functor, reserveCount > count ? reserveCount : count, 0x68);
    if (ok && count)
    {
        FUN_141af0cb0(0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_141af0e20
