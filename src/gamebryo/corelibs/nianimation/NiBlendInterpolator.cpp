// Functions of gamebryo/corelibs/nianimation/NiBlendInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include <string.h>
#include <stddef.h>
#include "shared/NiBinaryStream.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "NiObject.h"
#include "NiAVObject.h"
#include "shared/NiTFlags.h"
#include "fields/NiBlendInterpolator.h"
#include "types/NiInterpolator.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSFadeNode.h"
#include "types/BSGeometry.h"
#include "types/BSLines.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/BSTriShape.h"
#include "types/NiControllerManager.h"
#include "types/NiGeometry.h"
#include "types/NiNode.h"
#include "types/NiObjectGroup.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/NiStream.h"
#include "types/NiSwitchNode.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiTriStrips.h"
#include "types/NiRTTI.h"
#include "types/NiBlendInterpolator.h"

// @f4 0x141c29d10  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:831
void NiInterpolator_LinkObject();

void NiBlendInterpolator_LinkObject(void)
{
    NiInterpolator_LinkObject();
    return;
}

// @f4 0x141c29d20  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:836
namespace ns_NiBlendInterpolator_RegisterStreamables {


// src: modding community (Gamebryo NiBlendInterpolator::InterpArrayItem: 32 bytes, the interpolator first)
struct InterpArrayItem {
    NiInterpolator* interpolator;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
};

// src: RTTI (.?AVNiBlendInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();

    void* unk08;
    void* unk10;
    uint8_t flags;              // 18 (bit 0: manager controlled)
    uint8_t arraySize;          // 19
    uint8_t unk1A[6];
    InterpArrayItem* items;     // 20
};

bool NiInterpolator_RegisterStreamables(NiBlendInterpolator* interpolator, NiStream& stream);  // NiInterpolator::RegisterStreamables

// src: modding community (NiObject::RegisterStreamables, slot 29, overridden by NiBlendInterpolator) and RTTI.
// Registers the base, then (unless a manager controls the blend) each blended interpolator.
bool RegisterStreamables(NiBlendInterpolator* interpolator, NiStream& kStream)
{
    if (!NiInterpolator_RegisterStreamables(interpolator, kStream)) {
        return false;
    }
    if (!(interpolator->flags & 1)) {
        for (uint8_t i = 0; i < interpolator->arraySize; ++i) {
            InterpArrayItem& item = interpolator->items[i];
            if (item.interpolator) {
                item.interpolator->RegisterStreamables(kStream);
            }
        }
    }
    return true;
}
}   // namespace ns_NiBlendInterpolator_RegisterStreamables

// @f4 0x141c29da0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:854
void NiBlendInterpolator_InterpArrayItem_SaveBinary(uint64_t, uint64_t);
void NiInterpolator_SaveBinary(void);

void NiBlendInterpolator_SaveBinary(int64_t self,int64_t *kStream)
{
  int64_t *value1;
  int64_t value2;
  uint8_t value3;

  NiInterpolator_SaveBinary();
  value1 = (int64_t *)kStream[0x74];
  value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x18), (uint64_t)(1));
  value1[1] = value1[1] + value2;
  value1 = (int64_t *)kStream[0x74];
  value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x19), (uint64_t)(1));
  value1[1] = value1[1] + value2;
  value1 = (int64_t *)kStream[0x74];
  value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x30), (uint64_t)(4));
  value1[1] = value1[1] + value2;
  if ((((fields::NiBlendInterpolator *)self)->m_uFlags_Flags & 1) == 0) {
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x1a), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x1b), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x1c), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x1d), (uint64_t)(1));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x34), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x38), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x3c), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    value1 = (int64_t *)kStream[0x74];
    value2 = (*(uint64_t (**)(uint64_t,uint64_t,uint64_t))(*value1 + 0x30))((uint64_t)(value1), (uint64_t)(self + 0x40), (uint64_t)(4));
    value1[1] = value1[1] + value2;
    for (value3 = 0; value3 < ((fields::NiBlendInterpolator *)self)->m_ucArraySize; ++value3) {
      NiBlendInterpolator_InterpArrayItem_SaveBinary((uint64_t)((uint64_t)value3 * 0x20 + *(int64_t *)&((fields::NiBlendInterpolator *)self)->m_pkInterpArray), (uint64_t)(kStream));
    }
    (*(void (**)(uint64_t,uint64_t))(*kStream + 0x58))((uint64_t)(kStream), (uint64_t)(*(uint64_t *)&((fields::NiBlendInterpolator *)self)->m_pkSingleInterpolator));
  }
  return;
}

// @f4 0x141c2a070  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:78
namespace ns_NiBlendInterpolator_dtor {
// Refcounted interpolator stored in each blend array item.
// src: PDB 1.10.155
struct NiRefObject {
    virtual void GetRTTI() = 0;
    virtual void Release() = 0;
    volatile long m_refCount;
};

// One 32-byte element of the interpolator array. src: PDB 1.10.155
struct InterpArrayItem {
    NiRefObject* m_spInterpolator;
    unsigned char reserved[24];
};

// Block header occupying the 8 bytes just before the first array element.
// src: reasoned
struct BlendBlockHeader {
    int m_count;
    int m_capacity;
};

extern "C" long _InterlockedDecrement(volatile long*);
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void*, void*);                 // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void*, void*, bool);           // src: PDB 1.10.155
extern "C" void NiInterpolator_dtor(void*);                        // src: PDB 1.10.155

// src: PDB 1.10.155
class NiBlendInterpolator {
public:
    virtual ~NiBlendInterpolator();  // src: PC_PDB_2019 0x141c2a070
    unsigned char baseTail[16];
    unsigned char m_uFlags;
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    unsigned char m_ucSingleIdx;
    char m_cHighPriority;
    char m_cNextHighPriority;
    unsigned char reserved1e[2];
    InterpArrayItem* m_pkInterpArray;
};

NiBlendInterpolator::~NiBlendInterpolator()
{
    if (m_pkInterpArray != nullptr) {
        InterpArrayItem* const data = m_pkInterpArray;
        BlendBlockHeader* const header = (BlendBlockHeader*)data - 1;
        int i = header->m_count;
        InterpArrayItem* item = data + i;
        while (--i >= 0) {
            NiRefObject* const object = (--item)->m_spInterpolator;
            if (object != nullptr) {
                unsigned int remaining = _InterlockedDecrement(&object->m_refCount);
                if (remaining == 0)
                    object->Release();
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, header, false);
    }
    NiInterpolator_dtor(this);
}
}   // namespace ns_NiBlendInterpolator_dtor

// @f4 0x141c2a1c0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:132
namespace ns_NiBlendInterpolator_AddInterpInfo {
// src: PC_PDB_2019 0x141c2a1c0 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)





// src: PDB 1.10.155 (member, SetBit and its parameters)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

// src: PDB 1.10.155 (base, members, INVALID_INDEX, the nested InterpArrayItem, virtual slots 60 to 63, SetBit,
// SetComputeNormalizedWeights, ClearWeightSums and their parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    static const unsigned char INVALID_INDEX = 0xff;

    class InterpArrayItem
    {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority,
                                        float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const = 0;
    virtual bool ReallocateArrays();

    void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }

    // the compute-normalized-weights flag, bit 2 (the PDB names no masks)
    void SetComputeNormalizedWeights(bool bComputeNormalizedWeights) { SetBit(bComputeNormalizedWeights, 0x04); }

    // no sums yet (-FLT_MAX is INVALID_TIME)
    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }

private:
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

// Puts pkInterpolator into the first free item of the blend (the array grown when none is free), with its weight,
// priority and ease spinner, and returns the item's index (INVALID_INDEX when the array cannot grow). The two highest
// priorities, the single-interpolator shortcut and the weight sums are brought up to date.
unsigned char NiBlendInterpolator::AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority,
                                                 float fEaseSpinner)
{
    unsigned char index;
    for (index = 0; index < m_ucArraySize; index++)
    {
        if (!m_pkInterpArray[index].m_spInterpolator)
            break;
    }
    if (index == m_ucArraySize && !ReallocateArrays())
        return INVALID_INDEX;

    InterpArrayItem& item = m_pkInterpArray[index];
    item.m_spInterpolator = pkInterpolator;
    item.m_fWeight = fWeight;
    item.m_fNormalizedWeight = 0.0f;
    item.m_cPriority = cPriority;
    item.m_fEaseSpinner = fEaseSpinner;
    item.m_fUpdateTime = -FLT_MAX;

    if (cPriority > m_cNextHighPriority)
    {
        if (cPriority > m_cHighPriority)
        {
            m_cNextHighPriority = m_cHighPriority;
            m_cHighPriority = cPriority;
        }
        else if (cPriority != m_cHighPriority)
        {
            m_cNextHighPriority = cPriority;
        }
    }

    if (++m_ucInterpCount == 1)
    {
        m_ucSingleIdx = index;
        m_pkSingleInterpolator = pkInterpolator;
    }
    else
    {
        m_ucSingleIdx = INVALID_INDEX;
        m_pkSingleInterpolator = 0;
        m_fSingleTime = -FLT_MAX;
    }

    ClearWeightSums();
    SetComputeNormalizedWeights(true);

    return index;
}
}   // namespace ns_NiBlendInterpolator_AddInterpInfo

// @f4 0x141c2a300  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:193
namespace ns_NiBlendInterpolator_RemoveInterpInfo {
// src: PC_PDB_2019 0x141c2a300 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)





// src: PDB 1.10.155 (member, SetBit and its parameters)
template <class T, class Owner>
class NiTFlags
{
public:
    void SetBit(bool abTF, T aMask)
    {
        if (abTF)
            Flags |= aMask;
        else
            Flags &= ~aMask;
    }

    T Flags;
};

// src: PDB 1.10.155 (base, members, INVALID_INDEX, the nested InterpArrayItem, virtual slots 60 to 63, SetBit,
// SetComputeNormalizedWeights, ClearWeightSums and their parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    static const unsigned char INVALID_INDEX = 0xff;

    class InterpArrayItem
    {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual unsigned char AddInterpInfo(NiInterpolator* pkInterpolator, float fWeight, char cPriority,
                                        float fEaseSpinner);
    virtual void RemoveInterpInfo(unsigned char ucIndex);
    virtual bool InterpolatorIsCorrectType(NiInterpolator* pkInterpolator) const = 0;
    virtual bool ReallocateArrays();

    void SetBit(bool bVal, unsigned char uMask) { m_uFlags.SetBit(bVal, uMask); }

    // the compute-normalized-weights flag, bit 2 (the PDB names no masks)
    void SetComputeNormalizedWeights(bool bComputeNormalizedWeights) { SetBit(bComputeNormalizedWeights, 0x04); }

    // no sums yet (-FLT_MAX is INVALID_TIME)
    void ClearWeightSums()
    {
        m_fHighSumOfWeights = -FLT_MAX;
        m_fNextHighSumOfWeights = -FLT_MAX;
        m_fHighEaseSpinner = -FLT_MAX;
    }

private:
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

// Takes the interpolator out of the item at ucIndex. When it held one of the two highest priorities, both are found
// again among the items still in use; the single-interpolator shortcut and the weight sums are brought up to date.
void NiBlendInterpolator::RemoveInterpInfo(unsigned char ucIndex)
{
    InterpArrayItem& item = m_pkInterpArray[ucIndex];
    char priority = item.m_cPriority;
    item.m_spInterpolator = 0;

    if (priority == m_cHighPriority || priority == m_cNextHighPriority)
    {
        m_cHighPriority = m_cNextHighPriority = SCHAR_MIN;
        for (unsigned char other = 0; other < m_ucArraySize; other++)
        {
            InterpArrayItem& candidate = m_pkInterpArray[other];
            if (candidate.m_spInterpolator)
            {
                if (candidate.m_cPriority > m_cNextHighPriority)
                {
                    if (candidate.m_cPriority > m_cHighPriority)
                    {
                        m_cNextHighPriority = m_cHighPriority;
                        m_cHighPriority = candidate.m_cPriority;
                    }
                    else if (candidate.m_cPriority < m_cHighPriority)
                    {
                        m_cNextHighPriority = candidate.m_cPriority;
                    }
                }
            }
        }
    }

    if (--m_ucInterpCount == 1)
    {
        if (m_ucArraySize == 2)
        {
            if (ucIndex == 0)
                m_ucSingleIdx = 1;
            else
                m_ucSingleIdx = 0;
        }
        else
        {
            for (unsigned char other = 0; other < m_ucArraySize; other++)
            {
                if (m_pkInterpArray[other].m_spInterpolator)
                {
                    m_ucSingleIdx = other;
                    break;
                }
            }
        }
        m_pkSingleInterpolator = m_pkInterpArray[m_ucSingleIdx].m_spInterpolator;
        m_fSingleTime = m_pkInterpArray[m_ucSingleIdx].m_fUpdateTime;
    }
    else if (m_ucInterpCount == 0)
    {
        m_cHighPriority = m_cNextHighPriority = SCHAR_MIN;
        m_ucSingleIdx = INVALID_INDEX;
        m_pkSingleInterpolator = 0;
        m_fSingleTime = -FLT_MAX;
    }

    ClearWeightSums();
    SetComputeNormalizedWeights(true);
}
}   // namespace ns_NiBlendInterpolator_RemoveInterpInfo

// @f4 0x141c2a450  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:622
class NiControllerTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void Update();
};

struct ChildEntry {
    NiControllerTarget* target;
    uint8_t unk08[0x18];
};

__forceinline void UpdateEntry(const ChildEntry& entry) {
    if (entry.target) {
        entry.target->Update();
    }
}

struct ChildGroup {
    void NiBlendInterpolator_Collapse();

    uint8_t unk00[0x19];
    uint8_t childCount;
    uint8_t mode;
    uint8_t unk1b[5];
    ChildEntry* children;
    NiControllerTarget* single;
};

// Updates the single target or every child target.
void ChildGroup::NiBlendInterpolator_Collapse() {
    if (mode == 1) {
        single->Update();
        return;
    }
    for (uint8_t i = 0; i < childCount; ++i) {
        UpdateEntry(children[i]);
    }
}

// @f4 0x141c2a710  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:270
struct WeightedEntry
{
	void*   object;  // 00
	uint8_t unk08[4];
	float   weight;  // 0C
	uint8_t unk10[0x10];
};

class WeightedSelector
{
public:
	uint8_t NiBlendInterpolator_GetHighestWeightedIndex() const;

	uint8_t        unk00[0x19];
	uint8_t        count;     // 19
	uint8_t        mode;      // 1A
	uint8_t        selected;  // 1B
	uint32_t       pad1C;     // 1C
	WeightedEntry* entries;   // 20
};

uint8_t WeightedSelector::NiBlendInterpolator_GetHighestWeightedIndex() const
{
	if (mode == 1)
		return selected;
	float bestWeight = 0.0f;
	uint8_t best = 0xFF;
	for (uint8_t i = 0; i < count; ++i) {
		if (entries[i].object && entries[i].weight > bestWeight) {
			best = i;
			bestWeight = entries[i].weight;
		}
	}
	if (best == 0xFF)
		return 0xFF;
	return best;
}

// @f4 0x141c2a770  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:702
namespace ns_NiBlendInterpolator_ProcessClone {
class NiCloningProcess;
class NiObject;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNiCollisionObject;
class bhkRigidBody;
class NiLight;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual NiNode *IsNode();
  virtual const NiNode *IsNode() const;
  virtual NiSwitchNode *IsSwitchNode();
  virtual BSFadeNode *IsFadeNode();
  virtual BSMultiBoundNode *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  virtual NiTriStrips *IsTriStrips();
  virtual BSTriShape *IsTriShape();
  virtual BSDynamicTriShape *IsDynamicTriShape();
  virtual BSSegmentedTriShape *IsSegmentedTriShape();
  virtual BSSubIndexTriShape *IsSubIndexTriShape();
  virtual NiGeometry *IsNiGeometry();
  virtual NiTriBasedGeom *IsNiTriBasedGeom();
  virtual NiTriShape *IsNiTriShape();
  virtual NiParticles *IsParticlesGeom();
  virtual NiParticleSystem *IsParticleSystem();
  virtual BSLines *IsLinesGeom();
  virtual NiLight *IsLight();
  virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
  virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
  virtual bhkRigidBody *IsBhkRigidBody() const;
  virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint();
  virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
  virtual NiObject *CreateClone(NiCloningProcess &a_cloneData);
  virtual void LoadBinary(NiStream &a_stream);
  virtual void LinkObject(NiStream &a_stream);
  virtual bool RegisterStreamables(NiStream &a_stream);
  virtual void SaveBinary(NiStream &a_stream);
  virtual bool IsEqual(NiObject *a_object);
  virtual void ProcessClone(NiCloningProcess &);
  long m_uiRefCount;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
extern void NiObject_ProcessClone(NiObject *self, NiCloningProcess &kCloning);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

class NiInterpolator : public NiObject {
public:
  float m_fLastTime;
};

class NiBlendInterpolator : public NiInterpolator {
public:
  struct InterpArrayItem {
    NiInterpolator *m_spInterpolator;
    float m_fWeight, m_fNormalizedWeight;
    char m_cPriority;
    float m_fEaseSpinner, m_fUpdateTime;
  };
  unsigned char m_uFlags, m_ucArraySize, m_ucInterpCount, m_ucSingleIdx;
  char m_cHighPriority, m_cNextHighPriority;
  InterpArrayItem *m_pkInterpArray;
  NiInterpolator *m_pkSingleInterpolator;
  float m_fWeightThreshold, m_fSingleTime, m_fHighSumOfWeights,
      m_fNextHighSumOfWeights, m_fHighEaseSpinner;
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c2a770
void NiBlendInterpolator::ProcessClone(NiCloningProcess &kCloning) {
  NiObject_ProcessClone(this, kCloning);
  NiObject *pkClone = 0;
  kCloning.Lookup(this, pkClone);
  NiBlendInterpolator *pkDest = static_cast<NiBlendInterpolator *>(pkClone);
  for (unsigned char uc = 0; uc < m_ucArraySize; ++uc) {
    NiInterpolator *pkInterpolator = m_pkInterpArray[uc].m_spInterpolator;
    if (pkInterpolator)
      pkInterpolator->ProcessClone(kCloning);
  }
  if (m_pkSingleInterpolator) {
    if (kCloning.Lookup(m_pkSingleInterpolator, pkClone))
      pkDest->m_pkSingleInterpolator = static_cast<NiInterpolator *>(pkClone);
    else
      pkDest->m_pkSingleInterpolator = m_pkSingleInterpolator;
  }
}
}   // namespace ns_NiBlendInterpolator_ProcessClone

// @f4 0x141c2a8c0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:642
namespace ns_NiBlendInterpolator_GuaranteeTimeRange {
// src: PC_PDB_2019 0x141c2a8c0 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)



// src: PDB 1.10.155 (nested struct, members, GuaranteeTimeRange and its parameters)
class NiBlendInterpolator : public NiInterpolator
{
public:
    struct InterpArrayItem
    {
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };

    virtual void GuaranteeTimeRange(float fStartTime, float fEndTime);

private:
    uint8_t unknown018[0x1];
    unsigned char m_ucArraySize;
    unsigned char m_ucInterpCount;
    uint8_t unknown01B[0x5];
    InterpArrayItem* m_pkInterpArray;
    NiInterpolator* m_pkSingleInterpolator;
};

// Passes the time range on to every interpolator this one blends (the one alone directly).
void NiBlendInterpolator::GuaranteeTimeRange(float fStartTime, float fEndTime)
{
    if (m_ucInterpCount == 1)
    {
        m_pkSingleInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
        return;
    }

    for (unsigned char index = 0; index < m_ucArraySize; index++)
    {
        InterpArrayItem& item = m_pkInterpArray[index];
        if (item.m_spInterpolator != 0)
        {
            item.m_spInterpolator->GuaranteeTimeRange(fStartTime, fEndTime);
        }
    }
}
}   // namespace ns_NiBlendInterpolator_GuaranteeTimeRange

// @f4 0x141c2aaa0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:74
// The base interpolator constructor and the blend interpolator's vtable.
extern "C" void NiInterpolator_ctor(void* self);
extern "C" char NiBlendInterpolator_vftable;

// Fields of a blend interpolator that this constructor initializes.
struct BlendLayout {
    const void* vtable;            // 0x00
    unsigned char reserved08[0x10];
    unsigned char flags;           // 0x18
    unsigned char arraySize;       // 0x19
    unsigned char interpCount;     // 0x1a
    unsigned char singleIdx;       // 0x1b
    signed char highPriority;      // 0x1c
    signed char nextHighPriority;  // 0x1d
    unsigned char reserved1e[2];
    void* interpArray;             // 0x20
    void* singleInterpolator;      // 0x28
    float weightThreshold;         // 0x30
    float singleTime;              // 0x34
    float highSumOfWeights;        // 0x38
    float nextHighSumOfWeights;    // 0x3c
    float highEaseSpinner;         // 0x40
};

BlendLayout* NiBlendInterpolator_ctor(BlendLayout* self)
{
    NiInterpolator_ctor(self);
    self->vtable = &NiBlendInterpolator_vftable;
    memset(&self->flags, 0, 3);
    self->singleIdx = 0xff;
    self->interpArray = 0;
    self->singleInterpolator = 0;
    self->weightThreshold = 0.0f;
    self->highPriority = -128;
    self->nextHighPriority = -128;
    self->singleTime = -FLT_MAX;
    self->highSumOfWeights = -FLT_MAX;
    self->nextHighSumOfWeights = -FLT_MAX;
    self->highEaseSpinner = -FLT_MAX;
    return self;
}

// @f4 0x141c2aef0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:742
namespace ns_NiBlendInterpolator_InterpArrayItem_LoadBinary {
uint64_t NiStream_ResolveLinkID(uint64_t);
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_77 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_95 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
class DispatchInterface_b3 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t DoRead(uint64_t, uint32_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t NiBlendInterpolator_InterpArrayItem_LoadBinary(uint64_t self, uint64_t kStream)
{
    const uint64_t callResult241 = NiStream_ResolveLinkID(kStream);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(self);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(self) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<NiRefObject*>(value291)->DeleteThis();
            }
        }
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult891 = reinterpret_cast<NiBinaryStream*>(value661)->DoRead(self + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value661 + 0x8) = (*reinterpret_cast<const uint64_t*>(value661 + 0x8) + callResult891);
    const uint64_t value1061 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult1191 = reinterpret_cast<DispatchInterface_77*>(value1061)->DoRead(self + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value1061 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1061 + 0x8) + callResult1191);
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult1491 = reinterpret_cast<DispatchInterface_95*>(value1361)->DoRead(self + 0x10, 1);
    *reinterpret_cast<uint64_t*>(value1361 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1361 + 0x8) + callResult1491);
    const uint64_t value1661 = *reinterpret_cast<const uint64_t*>(kStream + 0x398);
    const uint64_t callResult1791 = reinterpret_cast<DispatchInterface_b3*>(value1661)->DoRead(self + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value1661 + 0x8) = (*reinterpret_cast<const uint64_t*>(value1661 + 0x8) + callResult1791);
    return callResult1791;
}
}   // namespace ns_NiBlendInterpolator_InterpArrayItem_LoadBinary

// @f4 0x141c2afc0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:752
namespace ns_NiBlendInterpolator_InterpArrayItem_SaveBinary {
class NiStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual uint64_t SaveLinkID(uint64_t) = 0;
};
class NiBinaryStream {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_74 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};
class DispatchInterface_92 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t DoWrite(uint64_t, uint32_t) = 0;
};

uint64_t NiBlendInterpolator_InterpArrayItem_SaveBinary(uint64_t self, uint64_t kStream)
{
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    reinterpret_cast<NiStream*>(kStream)->SaveLinkID(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult2 = reinterpret_cast<NiBinaryStream*>(value4)->DoWrite(self + 0x8, 4);
    *reinterpret_cast<uint64_t*>(value4 + 0x8) = (*reinterpret_cast<const uint64_t*>(value4 + 0x8) + callResult2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_56*>(value8)->DoWrite(self + 0xc, 4);
    *reinterpret_cast<uint64_t*>(value8 + 0x8) = (*reinterpret_cast<const uint64_t*>(value8 + 0x8) + callResult3);
    const uint64_t value12 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_74*>(value12)->DoWrite(self + 0x10, 1);
    *reinterpret_cast<uint64_t*>(value12 + 0x8) = (*reinterpret_cast<const uint64_t*>(value12 + 0x8) + callResult4);
    const uint64_t value16 = *reinterpret_cast<const uint64_t*>(kStream + 0x3a0);
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_92*>(value16)->DoWrite(self + 0x14, 4);
    *reinterpret_cast<uint64_t*>(value16 + 0x8) = (*reinterpret_cast<const uint64_t*>(value16 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace ns_NiBlendInterpolator_InterpArrayItem_SaveBinary

// @f4 0x141c2b1f0  gamebryo/corelibs/nisystem/nibinaryloadsave.h:36
namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_char_NiBlendInterpolator {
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

void NiBinaryStreamLoad_NiTFlags_unsigned_char_NiBlendInterpolator(NiBinaryStream* is, void* apValue, unsigned int auiNumEls)
{
	is->m_uiAbsoluteCurrentPos += is->Op(apValue, auiNumEls);
}
}   // namespace ns_NiBinaryStreamLoad_NiTFlags_unsigned_char_NiBlendInterpolator

// @f4 0x141c2b210  gamebryo/corelibs/nisystem/nibinaryloadsave.h:92
namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_char_NiBlendInterpolator {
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

void NiBinaryStreamSave_NiTFlags_unsigned_char_NiBlendInterpolator(NiBinaryStream* os, const void* pValue, unsigned int uiNumEls)
{
	os->m_uiAbsoluteCurrentPos += os->Op(pValue, uiNumEls);
}
}   // namespace ns_NiBinaryStreamSave_NiTFlags_unsigned_char_NiBlendInterpolator

// @f4 0x141c2b230  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_char_NiStream {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<char>(NiStream& stream, char& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace ns_NiStreamLoadBinary_char_NiStream

// @f4 0x141c2b260  gamebryo/corelibs/nimain/NiStream.inl:22
namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_char_NiBlendInterpolator {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI (class key)


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Reads one value from the object file's input stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamLoadBinary<NiTFlags<uint8_t, NiBlendInterpolator>>(NiStream& stream, NiTFlags<uint8_t, NiBlendInterpolator>& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}
}   // namespace ns_NiStreamLoadBinary_NiTFlags_unsigned_char_NiBlendInterpolator

// @f4 0x141c2b290  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_char_NiStream {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<char>(NiStream& stream, char& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace ns_NiStreamSaveBinary_char_NiStream

// @f4 0x141c2b2c0  gamebryo/corelibs/nimain/NiStream.inl:48
namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_char_NiBlendInterpolator {
// Reads and writes Gamebryo object files.  src: RTTI
class NiStream {
public:
    uint8_t pad000[0x398];
    NiBinaryStream* input;
    NiBinaryStream* output;
};

// src: RTTI (class key)


// Raw-byte stream helpers.  src: modding community (Buffout 4 PDB)
template <class T>
void NiBinaryStreamSave(NiBinaryStream& stream, T* values, uint32_t count)
{
    uint32_t elementSize = sizeof(T);
    stream.Write(values, count * elementSize);
}

template <class T>
void NiBinaryStreamLoad(NiBinaryStream& stream, T* values, uint32_t count)
{
    stream.Read(values, count * sizeof(T));
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamSave(*stream.output, values, count);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T* values, uint32_t count)
{
    NiBinaryStreamLoad(*stream.input, values, count);
}

template <class T>
void NiStreamSaveBinary(NiStream& stream, T& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}

template <class T>
void NiStreamLoadBinary(NiStream& stream, T& value)
{
    NiBinaryStreamLoad(*stream.input, &value, 1);
}

// Writes one value to the object file's output stream.  src: modding community (Buffout 4 PDB)
template <>
void NiStreamSaveBinary<NiTFlags<uint8_t, NiBlendInterpolator>>(NiStream& stream, NiTFlags<uint8_t, NiBlendInterpolator>& value)
{
    NiBinaryStreamSave(*stream.output, &value, 1);
}
}   // namespace ns_NiStreamSaveBinary_NiTFlags_unsigned_char_NiBlendInterpolator

// @f4 0x141c2b340
namespace ns_NiBlendInterpolator_InterpArrayItem_operator_assign {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

uint64_t NiBlendInterpolator_InterpArrayItem_operator_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value161 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value161 == value101)) {
        if (!(value101 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1) = value101;
        if (!(value161 == 0)) {
            const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value161)->value));
            if (!(atomicValue441 != 0)) {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value161);
                reinterpret_cast<NiRefObject*>(value161)->DeleteThis();
            }
        }
    }
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = value621;
    const uint8_t value681 = *reinterpret_cast<const uint8_t*>(arg2 + 0x10);
    *reinterpret_cast<uint8_t*>(arg1 + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value681));
    const uint32_t value751 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = value751;
    const uint32_t value811 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value811;
    return arg1;
}
}   // namespace ns_NiBlendInterpolator_InterpArrayItem_operator_assign

// @f4 0x141c2b3c0
namespace ns_NiBlendInterpolator_InterpArrayItem_vector_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct NiInterpolator {
    virtual void slot0() = 0;
    virtual void release() = 0;
    volatile long refCount;
};

struct InterpArrayItem {
    NiInterpolator* m_spInterpolator;
    float m_fWeight;
    float m_fNormalizedWeight;
    char m_cPriority;
    uint8_t pad11[0x3];
    float m_fEaseSpinner;
    float m_fUpdateTime;
};

static inline void FreeBlock(void* p)
{
    unsigned char* buf = MemoryManager_Instance_cbuffer;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(buf, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(buf, p, 0);
}

void* NiBlendInterpolator_InterpArrayItem_vector_deleting_dtor(InterpArrayItem* self, unsigned int flags)
{
    if ((flags & 2) != 0)
    {
        int index = ((int*)self)[-2];
        InterpArrayItem* item = self + index;
        void* mem = (char*)self - 8;
        while (--index >= 0)
        {
            item = item - 1;
            NiInterpolator* sp = (&item->m_spInterpolator)[0];
            if (sp != 0)
            {
                long n = _InterlockedDecrement(&sp->refCount);
                if (n == 0)
                    sp->release();
            }
        }
        if ((flags & 1) != 0)
            FreeBlock(mem);
        return mem;
    }
    NiInterpolator* sp = (&self->m_spInterpolator)[0];
    if (sp != 0)
    {
        long n = _InterlockedDecrement(&sp->refCount);
        if (n == 0)
            sp->release();
    }
    if ((flags & 1) != 0)
        FreeBlock(self);
    return self;
}
}   // namespace ns_NiBlendInterpolator_InterpArrayItem_vector_deleting_dtor

// @f4 0x141c2b4d0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiBlendInterpolator_dtor(void*, int);

void* NiBlendInterpolator_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NiBlendInterpolator_dtor(apArg1, apArg2);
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

// @f4 0x141c2b590  gamebryo/corelibs/nianimation/NiBlendInterpolator.h:30
namespace ns_NiBlendInterpolator_GetRTTI {
extern const NiRTTI NiBlendInterpolator_ms_RTTI;

class NiBlendInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiBlendInterpolator::GetRTTI() const
{
    return &NiBlendInterpolator_ms_RTTI;
}
}   // namespace ns_NiBlendInterpolator_GetRTTI

// @f4 0x141c2b5a0  VC/limits:1107
float std_numeric_limits_float_lowest()
{
    return -3.402823466e+38f;
}

// @f4 0x141c2b5b0  VC/limits:1100
float std_numeric_limits_float_max()
{
    return 3.402823466e+38f;
}

// @f4 0x142af0fd0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiBlendInterpolator_ms_RTTI;
extern TypeInfo NiInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiBlendInterpolator type by name.  src: STRING "NiBlendInterpolator"
void init_NiBlendInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiBlendInterpolator_ms_RTTI, "NiBlendInterpolator", &NiInterpolator_ms_RTTI);
}
