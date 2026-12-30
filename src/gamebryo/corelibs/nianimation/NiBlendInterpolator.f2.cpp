// Functions of gamebryo/corelibs/nianimation/NiBlendInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <cmath>
#include "NiPointer.h"
#include "types/NiInterpolator.h"

// @f4 0x141c29f70  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:882
namespace ns_NiBlendInterpolator_IsEqual {

struct InterpArrayItem { char data[0x20]; };

bool NiInterpolator_IsEqual(void* self, void* other);
bool NiBlendInterpolator_InterpArrayItem_IsEqual(InterpArrayItem* a, InterpArrayItem* b);

struct Blend
{
    char pad00[0x18];
    uint8_t b18;                    // 0x18
    uint8_t count;                  // 0x19
    uint8_t b1a;                    // 0x1a
    uint8_t b1b;                    // 0x1b
    uint8_t b1c;                    // 0x1c
    uint8_t b1d;                    // 0x1d
    char pad1e[2];
    InterpArrayItem* items;          // 0x20
    NiObject* object;     // 0x28
    float f30;                      // 0x30
    float f34;                      // 0x34

    bool NiBlendInterpolator_IsEqual(Blend* other);
};

bool Blend::NiBlendInterpolator_IsEqual(Blend* pkObject)
{
    if (!NiInterpolator_IsEqual(this, pkObject))
        return false;
    if (count != pkObject->count)
        return false;
    for (uint8_t i = 0; i < count; ++i)
    {
        if (!NiBlendInterpolator_InterpArrayItem_IsEqual(&items[i], &pkObject->items[i]))
            return false;
    }
    if (b18 == pkObject->b18 && f30 == pkObject->f30 && b1a == pkObject->b1a && b1b == pkObject->b1b
        && (!object || object->IsEqual(pkObject->object)) && object == pkObject->object
        && f34 == pkObject->f34 && b1c == pkObject->b1c && b1d == pkObject->b1d)
    {
        return true;
    }
    return false;
}
}   // namespace ns_NiBlendInterpolator_IsEqual

// @f4 0x141c2a4c0  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:339
extern const float real_ff7fffff;
extern const float real_bf800000;

struct BlendItem {
  void *interpolator;
  float weight, normalizedWeight;
  signed char priority;
  float easeSpinner, updateTime;
};

struct BlendInterpolator {
  void *vtable;
  unsigned referenceCount;
  void *interpolationState;
  unsigned char flags, capacity, count, singleIndex;
  signed char highPriority, nextPriority;
  BlendItem *items;
  void *singleInterpolator;
  float threshold, singleTime;
  float highSum, nextSum, highEase;
};

extern void NiBlendInterpolator_ComputeNormalizedWeightsFor2(BlendInterpolator *blend);

void NiBlendInterpolator_ComputeNormalizedWeights(BlendInterpolator *blend) {
  if (!(blend->flags & 4))
    return;
  blend->flags &= ~4;
  if (blend->count == 1) {
    blend->items[blend->singleIndex].normalizedWeight = 1.0f;
    return;
  }
  if (blend->count == 2) {
    NiBlendInterpolator_ComputeNormalizedWeightsFor2(blend);
    return;
  }
  if (blend->highSum == real_ff7fffff) {
    blend->highSum = 0.0f;
    blend->nextSum = 0.0f;
    blend->highEase = 0.0f;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      BlendItem &item = blend->items[i];
      if (!item.interpolator)
        continue;
      float weighted = item.weight * item.easeSpinner;
      if (item.priority == blend->highPriority) {
        blend->highSum += weighted;
        if (item.easeSpinner > blend->highEase)
          blend->highEase = item.easeSpinner;
      } else if (item.priority == blend->nextPriority) {
        blend->nextSum += weighted;
      }
    }
  }
  float remaining = 1.0f - blend->highEase;
  float sum = blend->highEase * blend->highSum + remaining * blend->nextSum;
  float inverse = sum > 0.0f ? 1.0f / sum : 0.0f;
  for (unsigned char i = 0; i < blend->capacity; ++i) {
    BlendItem &item = blend->items[i];
    if (!item.interpolator)
      continue;
    if (item.priority == blend->highPriority)
      item.normalizedWeight = item.weight * blend->highEase * item.easeSpinner * inverse;
    else if (item.priority == blend->nextPriority)
      item.normalizedWeight = remaining * item.weight * item.easeSpinner * inverse;
    else
      item.normalizedWeight = 0.0f;
  }
  if (blend->threshold > 0.0f) {
    float total = 0.0f;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      BlendItem &item = blend->items[i];
      if (item.interpolator && item.normalizedWeight != 0.0f) {
        if (item.normalizedWeight < blend->threshold)
          item.normalizedWeight = 0.0f;
        total += item.normalizedWeight;
      }
    }
    if (total != 1.0f) {
      float scale = total > 0.0f ? 1.0f / total : 0.0f;
      for (unsigned char i = 0; i < blend->capacity; ++i) {
        BlendItem &item = blend->items[i];
        if (item.normalizedWeight != 0.0f)
          item.normalizedWeight *= scale;
      }
    }
  }
  if (blend->flags & 2) {
    unsigned char largest = 0xff;
    float maximum = real_bf800000;
    for (unsigned char i = 0; i < blend->capacity; ++i) {
      if (blend->items[i].normalizedWeight > maximum) {
        largest = i;
        maximum = blend->items[i].normalizedWeight;
      }
      blend->items[i].normalizedWeight = 0.0f;
    }
    blend->items[largest].normalizedWeight = 1.0f;
  }
}

// @f4 0x141c2ad10  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:494

class NiBlendInterpolator : public NiInterpolator {
public:
	struct InterpArrayItem {
		NiInterpolator* m_spInterpolator;
		float m_fWeight;
		float m_fNormalizedWeight;
		char m_cPriority;
		float m_fEaseSpinner;
		float m_fUpdateTime;
	};

	unsigned char m_uFlags;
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

	void ComputeNormalizedWeightsFor2();
};

// src: PC_PDB_2019 0x141c2ad10
void NiBlendInterpolator::ComputeNormalizedWeightsFor2()
{
	InterpArrayItem* pkItem1 = 0;
	InterpArrayItem* pkItem2 = 0;
	for (unsigned char uc = 0; uc < m_ucArraySize; uc++) {
		if (m_pkInterpArray[uc].m_spInterpolator != 0) {
			if (pkItem1 == 0) {
				pkItem1 = &m_pkInterpArray[uc];
			} else {
				pkItem2 = &m_pkInterpArray[uc];
				break;
			}
		}
	}

	float fInv;
	float fReal1 = pkItem1->m_fEaseSpinner * pkItem1->m_fWeight;
	float fReal2 = pkItem2->m_fEaseSpinner * pkItem2->m_fWeight;
	if (fReal1 == 0.0f && fReal2 == 0.0f) {
		pkItem1->m_fNormalizedWeight = 0.0f;
		pkItem2->m_fNormalizedWeight = 0.0f;
		return;
	}

	if (pkItem1->m_cPriority > pkItem2->m_cPriority) {
		if (pkItem1->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
			return;
		}
		float fOneMinus = 1.0f - pkItem1->m_fEaseSpinner;
		fInv = 1.0f / (fOneMinus * fReal2 + pkItem1->m_fEaseSpinner * fReal1);
		pkItem1->m_fNormalizedWeight = fReal1 * pkItem1->m_fEaseSpinner * fInv;
		pkItem2->m_fNormalizedWeight = fOneMinus * fReal2 * fInv;
	} else if (pkItem1->m_cPriority < pkItem2->m_cPriority) {
		if (pkItem2->m_fEaseSpinner == 1.0f) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
			return;
		}
		float fTerm1 = (1.0f - pkItem2->m_fEaseSpinner) * fReal1;
		float fSum = pkItem2->m_fEaseSpinner * fReal2 + fTerm1;
		fInv = 1.0f / fSum;
		pkItem1->m_fNormalizedWeight = fTerm1 * fInv;
		pkItem2->m_fNormalizedWeight = fReal2 * pkItem2->m_fEaseSpinner * fInv;
	} else {
		fInv = 1.0f / (fReal1 + fReal2);
		pkItem1->m_fNormalizedWeight = fReal1 * fInv;
		pkItem2->m_fNormalizedWeight = fReal2 * fInv;
	}

	if (m_uFlags & 2) {
		if (pkItem1->m_fNormalizedWeight < pkItem2->m_fNormalizedWeight) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			pkItem2->m_fNormalizedWeight = 1.0f;
		} else {
			pkItem1->m_fNormalizedWeight = 1.0f;
			pkItem2->m_fNormalizedWeight = 0.0f;
		}
	} else if (m_fWeightThreshold > 0.0f) {
		bool bReset = false;
		if (pkItem1->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem1->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (pkItem2->m_fNormalizedWeight < m_fWeightThreshold) {
			pkItem2->m_fNormalizedWeight = 0.0f;
			bReset = true;
		}
		if (bReset) {
			pkItem2->m_fNormalizedWeight = 1.0f;
		}
	}
}

// @f4 0x141c2b090  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:770
namespace ns_NiBlendInterpolator_InterpArrayItem_IsEqual {
// src: PC_PDB_2019 0x141c2b090 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts, virtual slots)



// src: PDB 1.10.155 (the nested InterpArrayItem: members, IsEqual and its parameter)
class NiBlendInterpolator
{
public:
    class InterpArrayItem
    {
    public:
        bool IsEqual(InterpArrayItem& kDest);

    private:
        NiPointer<NiInterpolator> m_spInterpolator;
        float m_fWeight;
        float m_fNormalizedWeight;
        char m_cPriority;
        float m_fEaseSpinner;
        float m_fUpdateTime;
    };
};

// True when kDest blends an equal interpolator with the same weights, priority and ease spinner.
bool NiBlendInterpolator::InterpArrayItem::IsEqual(InterpArrayItem& kDest)
{
    // either both have an interpolator or neither does
    if ((m_spInterpolator && !kDest.m_spInterpolator) || (!m_spInterpolator && kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_spInterpolator && !m_spInterpolator->IsEqual(kDest.m_spInterpolator))
    {
        return false;
    }

    if (m_fWeight != kDest.m_fWeight || m_fNormalizedWeight != kDest.m_fNormalizedWeight ||
        m_cPriority != kDest.m_cPriority || m_fEaseSpinner != kDest.m_fEaseSpinner)
    {
        return false;
    }

    return true;
}
}   // namespace ns_NiBlendInterpolator_InterpArrayItem_IsEqual

// @f4 0x141c2b120  gamebryo/corelibs/nianimation/NiBlendInterpolator.cpp:979
namespace ns_NiBlendInterpolator_GetActiveTimeRangeImpl {
struct Interp;
void NiInterpolator_GetActiveTimeRange(Interp* interp, float* a, float* b, int flag);

struct InterpArrayItem
{
    Interp* interp;         // 0x00
    char pad[0x18];
};

struct NiBlendInterpolator
{
    char pad00[0x19];
    uint8_t m_ucArraySize;                    // 0x19
    uint8_t m_ucInterpCount;                     // 0x1a
    uint8_t m_ucSingleIdx;                  // 0x1b
    char pad1c[4];
    InterpArrayItem* m_pkInterpArray;            // 0x20
    Interp* m_pkSingleInterpolator;         // 0x28

    Interp* Get(uint8_t i) const
    {
        if (m_ucInterpCount == 1 && i == m_ucSingleIdx)
            return m_pkSingleInterpolator;
        return m_pkInterpArray[i].interp;
    }

    void NiBlendInterpolator_GetActiveTimeRangeImpl(float& start, float& end);
};

void NiBlendInterpolator::NiBlendInterpolator_GetActiveTimeRangeImpl(float& start, float& arEnd)
{
    start = 3.402823466e+38f;
    arEnd = -3.402823466e+38f;
    int n = m_ucArraySize;
    for (uint8_t i = 0; i < n; ++i)
    {
        Interp* interp = Get(i);
        if (interp)
        {
            float curBegin = 0.0f;
            float hi = 0.0f;
            NiInterpolator_GetActiveTimeRange(interp, &curBegin, &hi, 0);
            start = start < curBegin ? start : curBegin;
            arEnd = arEnd > hi ? arEnd : hi;
        }
    }
}
}   // namespace ns_NiBlendInterpolator_GetActiveTimeRangeImpl

// @f4 0x142af0ff0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendInterpolator = result;
}

// @f4 0x142af1010  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiBlendInterpolator;

void init_ISQRT_FACTOR_NiBlendInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBlendInterpolator = result;
}
