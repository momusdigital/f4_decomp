#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include <new>
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "shared/BSAudio.h"

// A scrap-heap block of a BSTArray.  src: RTTI (class key)


extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self) throw();
extern void BSTArrayHeapAllocator_ctor(void* self) throw();
extern void BSTArrayBase_ctor(void* self) throw();
extern void BSTArrayBase_dtor(void* self) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize) throw();

inline void BSScrapArrayAllocator::Deallocate() throw() { BSScrapArrayAllocator_Deallocate(this); }


class BSISoundDescriptor {
public:
    struct Resolution;
};

extern BSAudio& BSAudioManager_QInstance() throw();
extern bool BSAudioManager_GetSoundHandleFromResolution(BSAudio* self, BSSoundHandle& arHandle, const BSISoundDescriptor::Resolution& arRes, unsigned int auiUsageFlags) throw();

struct BSIAttenuationCharacteristics {
    virtual void Unk_00();
    virtual void GetMaxDistance();
    virtual void GetAttenCurve();
    virtual float GetAttenuation(float afDist);
};

struct BSISoundOutputModel {
    virtual void Unk_00();
    virtual void DoGetUsesHRTF();
    virtual void DoGetHasSpeakerBias();
    virtual void DoGetSpeakerBias();
    virtual void DoGetAttenuatesWithDistance();
    virtual void DoGetUseDoppler();
    virtual void DoGetUseSoSDelay();
    virtual void DoGetAudibility();
    virtual void DoGetSupportedInputChannels();
    virtual BSIAttenuationCharacteristics* GetAttenuation();
};

struct RequestArray {
    uint32_t capacity;
    char buffer[28];
    uint32_t size;
};
extern bool BSTArray_CopyTo_BSAudioMonitor(const RequestArray* self, RequestArray* arDestArray) throw();

struct Pair8 {
    uint32_t a;
    uint32_t b;
};

struct BSISoundDescriptor::Resolution {
    Pair8 unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    void* unk18;
    BSISoundOutputModel* pOutputModel;
    void* unk28;
    RequestArray requests;

    Resolution& operator=(const Resolution& other) {
        unk08 = other.unk08;
        uint64_t v = (uint64_t)other.unk00.b << 32 | other.unk00.a; unk00.a = (uint32_t)v; unk00.b = (uint32_t)(v >> 32);
        unk0C = other.unk0C;
        unk10 = other.unk10;
        unk14 = other.unk14;
        unk18 = other.unk18;
        pOutputModel = other.pOutputModel;
        unk28 = other.unk28;
        BSTArray_CopyTo_BSAudioMonitor(&other.requests, &requests);
        return *this;
    }
};

struct BSMultisoundComponent {
    BSISoundDescriptor::Resolution res;
    BSSoundHandle handle;
    bool bPlaying;
    uint8_t pad[7];
};

namespace {
struct AttenIndexPair {
    uint32_t index;
    float atten;
    AttenIndexPair() : index(0), atten(0.0f) {}
};
}

struct AttenSort {
    char pad;
    bool operator()(const AttenIndexPair& a, const AttenIndexPair& b) const { return b.atten > a.atten; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray();
    BSTArray(uint32_t aiReserve, uint32_t aiInitial);
    ~BSTArray() throw() {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }

    bool InitialSetup(uint32_t aiReserve, uint32_t aiInitial);
    void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount) {
        T* next = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i, ++next)
            new (next) T;
    }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
    void SwapItems(uint32_t i, uint32_t j) {
        // Q14: the two items are exchanged as 64-bit words through references; with a T temporary the saved item
        // takes rax and the other value rcx, the reverse of the shipped code
        T* p = static_cast<T*>(this->data);
        uint64_t& a = *reinterpret_cast<uint64_t*>(&p[i]);
        uint64_t& b = *reinterpret_cast<uint64_t*>(&p[j]);
        uint64_t t = a;
        a = b;
        b = t;
    }
};

template <class T, class F, class A>
uint32_t ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    uint32_t left = aiLowIndex;
    const T& pivot = arArray[aiLowIndex];
    uint32_t last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot))
            --last;
        while (left < last && !arFunctor(arArray[left], pivot))
            ++left;
        if (left < last)
            arArray.SwapItems(left, last);
    }
    arArray.SwapItems(aiLowIndex, last);
    return last;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator> ComponentArray;
typedef BSTArray<AttenIndexPair, BSScrapArrayAllocator> AttenArray;

extern void ArrayQuickSortRecursive_AttenIndexPair(AttenArray* arArray, const AttenSort* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex) throw();
extern bool BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup(ComponentArray* self, unsigned int aiReserveSize, unsigned int aiInitialSize) throw();

template <>
inline ComponentArray::BSTArray(uint32_t aiReserve, uint32_t aiInitial)
{
    BSTArrayHeapAllocator_ctor(&this->data);
    BSTArrayBase_ctor(&size);
    BSTArray_BSMultisoundComponent_BSTArrayHeapAllocator_InitialSetup(this, aiReserve, aiInitial);
}

template <>
inline AttenArray::BSTArray(uint32_t aiReserve, uint32_t aiInitial)
{
    BSTArrayBase_ctor(&size);
    size = 0;
    InitialSetup(aiReserve, aiInitial);
}

template <class T, class Allocator>
bool BSTArray<T, Allocator>::InitialSetup(uint32_t aiReserve, uint32_t aiInitial)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    if (!BSTArrayBase_InitialReserve(this, functor, aiReserve, sizeof(T)))
        return false;
    if (aiInitial) {
        ConstructDefaultItems(0, aiInitial);
        size = aiInitial;
    }
    return true;
}

static __forceinline float ComputeAttenuation(const BSISoundDescriptor::Resolution& arRes, float afDist) throw()
{
    float atten = 0.0f;
    if (arRes.pOutputModel) {
        BSIAttenuationCharacteristics* pAtten = arRes.pOutputModel->GetAttenuation();
        if (pAtten)
            atten = pAtten->GetAttenuation(afDist);
        else
            atten = 1.0f;
    }
    return atten;
}

class BSMultisound {
public:
    BSMultisound(const BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA, float afDist, unsigned int auiUsageFlags);

    ComponentArray ComponentA;
    uint32_t uiMasterIndex;
    uint32_t uiUsageFlags;
};

// src: PC_PDB_2019 0x141aefe60
BSMultisound::BSMultisound(const BSScrapArray<BSISoundDescriptor::Resolution>& arResolutionA, float afDist, unsigned int auiUsageFlags)
    : ComponentA(arResolutionA.size, arResolutionA.size), uiMasterIndex(0), uiUsageFlags(auiUsageFlags)
{
    uint32_t count = arResolutionA.size;
    for (uint32_t i = 0; i < count; ++i) {
        BSISoundDescriptor::Resolution& dst = ComponentA[i].res;
        dst = static_cast<const BSISoundDescriptor::Resolution*>(arResolutionA.data)[i];
    }

    AttenArray currentAttenA(count, count);
    for (uint32_t i = 0; i < ComponentA.size; ++i) {
        BSMultisoundComponent* pComponent = &ComponentA[i];
        float atten = ComputeAttenuation(pComponent->res, afDist);
        currentAttenA[i].atten = atten;
        currentAttenA[i].index = i;
    }

    AttenSort cmp = {};
    if (currentAttenA.size > 1) {
        uint32_t high = currentAttenA.size - 1;
        if (high != 0) {
            uint32_t pivot = ArrayPartitionRecursive(currentAttenA, cmp, 0, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_AttenIndexPair(&currentAttenA, &cmp, 0, pivot - 1);
            if (pivot < currentAttenA.size - 1)
                ArrayQuickSortRecursive_AttenIndexPair(&currentAttenA, &cmp, pivot + 1, high);
        }
    }

    uiMasterIndex = currentAttenA[0].index;
    for (uint32_t i = 0; i < 4 && i < count; ++i) {
        const AttenIndexPair& pair = currentAttenA[i];
        BSMultisoundComponent& comp = ComponentA[pair.index];
        if (pair.atten > 0.0f || i == 0) {
            BSAudioManager_GetSoundHandleFromResolution(&BSAudioManager_QInstance(), comp.handle, comp.res, auiUsageFlags);
            comp.bPlaying = true;
        }
    }
}
