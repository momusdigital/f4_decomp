// Functions of gamebryo/corelibs/nianimation/NiBlendInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <float.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "shared/NiTFlags.h"
#include "types/NiInterpolator.h"

// @f4 0x141c29a90  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:794
namespace ns_NiBlendInterpolator_LoadBinary {
struct NiBinaryStream {
    struct Methods {
        void* unknown[5];
        size_t (*read)(NiBinaryStream*, void*, size_t);
    };

    const Methods* methods;
    size_t m_uiAbsoluteCurrentPos;

    template<class T>
    void Read(T& value) {
        m_uiAbsoluteCurrentPos += methods->read(this, &value, sizeof(value));
    }
};

struct NiStream {
    uint8_t unknown00[8];
    uint32_t version;
    uint8_t unknown0C[0x38c];
    NiBinaryStream* input;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);

void NiInterpolator_LoadBinary(NiInterpolator* object, NiStream& stream);

struct InterpArrayItem {
    NiInterpolator* interpolator;
    float weight, normalizedWeight;
    uint8_t priority;
    float easeSpinner, updateTime;

    InterpArrayItem() : interpolator(0), weight(0), normalizedWeight(0),
        priority(0), easeSpinner(0), updateTime(-FLT_MAX) {}
    ~InterpArrayItem();
    static void* operator new[](size_t bytes) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(bytes, 0, false);
    }
};
void NiBlendInterpolator_InterpArrayItem_LoadBinary(InterpArrayItem*, NiStream&);
NiInterpolator* NiStream_ResolveLinkID(NiStream*);

struct NiBlendInterpolator : NiInterpolator {
    uint8_t flags, arraySize, interpCount, singleIndex;
    int8_t highPriority, nextHighPriority;
    InterpArrayItem* items;
    NiInterpolator* singleInterpolator;
    float weightThreshold, singleTime, highWeightsSum, nextHighWeightsSum, highEaseSpinner;

    void LoadBinary(NiStream& stream);
};

// src: NiBlendInterpolator RTTI, serializer slot and niftools' blend field names.
void NiBlendInterpolator::LoadBinary(NiStream& kStream)
{
    NiInterpolator_LoadBinary(this, kStream);
    kStream.input->Read(flags);
    flags &= ~4;
    kStream.input->Read(arraySize);
    items = new InterpArrayItem[arraySize];
    kStream.input->Read(weightThreshold);
    if (!(flags & 1)) {
        kStream.input->Read(interpCount);
        kStream.input->Read(singleIndex);
        kStream.input->Read(highPriority);
        kStream.input->Read(nextHighPriority);
        kStream.input->Read(singleTime);
        kStream.input->Read(highWeightsSum);
        kStream.input->Read(nextHighWeightsSum);
        kStream.input->Read(highEaseSpinner);
        for (uint8_t i = 0; i < arraySize; ++i)
            NiBlendInterpolator_InterpArrayItem_LoadBinary(&items[i], kStream);
        singleInterpolator = NiStream_ResolveLinkID(&kStream);
    }
}
}   // namespace ns_NiBlendInterpolator_LoadBinary

// @f4 0x141c2a960  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:50
namespace ns_NiBlendInterpolator_ctor_bool {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

class NiInterpolator {
public:
    virtual ~NiInterpolator();
protected:
    NiInterpolator();
public:
    unsigned char pad08[0x10];
};

template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer();
    T* m_pObject;
};

template <class T, class TOwner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    void SetBit(bool bVal, T uMask)
    {
        if (bVal)
            SetField(uMask);
        else
            ClearField(uMask);
    }
    void SetField(T uMask) { m_uFlags |= uMask; }
    void ClearField(T uMask) { m_uFlags &= ~uMask; }
    T m_uFlags;
};

class NiBlendInterpolator : public NiInterpolator {
public:
    enum { MANAGER_CONTROLLED_MASK = 0x01 };
    enum { INVALID_INDEX = 0xFF };

    class InterpArrayItem {
    public:
        InterpArrayItem() : m_spInterpolator(0), m_fWeight(0.0f), m_fNormalizedWeight(0.0f), m_cPriority(0),
            m_fEaseSpinner(0.0f), m_fUpdateTime(-3.402823466e+38f) {}
        static void* operator new[](size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete[](void* p) { MemoryManager::GetSingleton().Deallocate(p, false); }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual ~NiBlendInterpolator();
    void SetManagerControlled(bool bManagerControlled) { m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK); }
protected:
    NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize);
public:
    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

// src: PC_PDB_2019 0x141c2a960
NiBlendInterpolator::NiBlendInterpolator(bool bManagerControlled, float fWeightThreshold, unsigned char ucArraySize)
    : m_ucArraySize(ucArraySize), m_ucInterpCount(0), m_ucSingleIdx(INVALID_INDEX), m_cHighPriority(-128),
      m_cNextHighPriority(-128), m_pkInterpArray(0), m_pkSingleInterpolator(0), m_fWeightThreshold(fWeightThreshold),
      m_fSingleTime(-3.402823466e+38f), m_fHighSumOfWeights(-3.402823466e+38f), m_fNextHighSumOfWeights(-3.402823466e+38f),
      m_fHighEaseSpinner(-3.402823466e+38f)
{
        m_uFlags.SetBit(bManagerControlled, MANAGER_CONTROLLED_MASK);
    if (m_ucArraySize > 0)
        m_pkInterpArray = new InterpArrayItem[m_ucArraySize];
}
}   // namespace ns_NiBlendInterpolator_ctor_bool

// @f4 0x141c2ab00  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:298
namespace ns_NiBlendInterpolator_ReallocateArrays {
// src: Gamebryo 2.6 NiBlendInterpolator.cpp:287, NiBlendInterpolator.h:93,
//      NiBlendInterpolator.inl:15, and NiSmartPointer.h:58.
// src: PC_PDB_2019 0x141c2ab00 (Fallout 4 layout and signature).

class NiMemObject
{
public:
    static void* operator new[](size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete[](void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};




// src: PC_PDB_2019 0x141c2ab00 (array growth setting read by ReallocateArrays).
extern unsigned char NiBlendInterpolator_ms_ucArrayGrowBy;

class NiBlendInterpolator : public NiInterpolator
{
protected:
    virtual bool ReallocateArrays();

    struct InterpArrayItem : NiMemObject
    {
        InterpArrayItem()
            : m_fWeight(0.0f), m_fNormalizedWeight(0.0f), m_cPriority(0),
              m_fEaseSpinner(0.0f), m_fUpdateTime(-FLT_MAX)
        {
        }

        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    NiTFlags<unsigned char, NiBlendInterpolator> m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
    float m_fWeightThreshold;
    float m_fSingleTime;
    float m_fHighSumOfWeights;
    float m_fNextHighSumOfWeights;
    float m_fHighEaseSpinner;
};

bool NiBlendInterpolator::ReallocateArrays()
{
    if (NiBlendInterpolator_ms_ucArrayGrowBy == 0)
        return false;

    unsigned char ucNewArraySize = m_ucArraySize + NiBlendInterpolator_ms_ucArrayGrowBy;
    if (ucNewArraySize < 4)
        ucNewArraySize = 4;

    InterpArrayItem* pkNewInterpArray = new InterpArrayItem[ucNewArraySize];
    unsigned char uc;
    for (uc = 0; uc < m_ucArraySize; uc++)
        pkNewInterpArray[uc] = m_pkInterpArray[uc];

    // Q14: Keep the explicit null check, consistent with the separate test and delete lines in the PDB.
    if (m_pkInterpArray)
        delete[] m_pkInterpArray;
    m_ucArraySize = ucNewArraySize;
    m_pkInterpArray = pkNewInterpArray;
    return true;
}
}   // namespace ns_NiBlendInterpolator_ReallocateArrays
