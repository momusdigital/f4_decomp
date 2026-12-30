// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSPointerHandle.h"
#include "types/BGSSoundDescriptorForm.h"

// @f4 0x140c8c5c0  game/audio/TESAudio.cpp:1091
namespace ns_TESAudio_UpdateTimeSensitiveAudio {
extern bool ESMLoaded;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_VATS;
extern const float BSTimer_fGlobalTimeMultiplier;
extern float flastTargetMultS;
extern float flastPlayerMultS;

float VATS_GetUpdateMult(void* vats, const void* reference);
float VATS_GetPlayerUpdateMult(void* vats);
void* BGSAudio_QMasterSoundCategory();
void BSSoundCategoryHandle_ctor(void* handle, void* category);
void BSSoundCategoryHandle_SetFrequency(void* handle, float frequency);
void PlayerOPMMgr_SetSoundFrequencyMult(float frequency);

namespace TESAudio
{
// src: PC_PDB_2019 0x140c8c5c0
void UpdateTimeSensitiveAudio()
{
    if (!ESMLoaded)
        return;

    float targetTimeScale = BSTimer_fGlobalTimeMultiplier;
    float targetMult = VATS_GetUpdateMult((void*)BSTSingletonSDMBase_pinstanceS_VATS, nullptr) * targetTimeScale;
    float playerTimeScale = BSTimer_fGlobalTimeMultiplier;
    float playerMult = VATS_GetPlayerUpdateMult((void*)BSTSingletonSDMBase_pinstanceS_VATS) * playerTimeScale;
    void* masterCategory = BGSAudio_QMasterSoundCategory();

    if (fabsf(targetMult - flastTargetMultS) > 0.001f)
    {
        void* hmasterCat;
        void* category = masterCategory ? (char*)masterCategory + 0x30 : nullptr;
        BSSoundCategoryHandle_ctor(&hmasterCat, category);
        BSSoundCategoryHandle_SetFrequency(&hmasterCat, targetMult);
        flastTargetMultS = targetMult;
    }

    if (fabsf(playerMult - flastPlayerMultS) > 0.001f)
    {
        PlayerOPMMgr_SetSoundFrequencyMult(playerMult);
        flastPlayerMultS = playerMult;
    }
}
}
}   // namespace ns_TESAudio_UpdateTimeSensitiveAudio

// @f4 0x140c8da20  game/audio/TESAudio.cpp:1573
namespace ns_TESAudio_PlayWeaponFireSounds {
extern void* BSTSingletonSDMBase_pinstanceS_VATS;
extern float BSTimer_fGlobalTimeMultiplierTarget;
extern uint16_t uWeaponSoundOverlapFadeMSecs_uValue_str;

struct Object
{
    uint8_t unk00[0x20];
    uint32_t unk20;
};

struct NiAVObject
{
    uint8_t unk00[0xa0];
    uint32_t m_kWorld_m_Translate_x;
};

struct BGSSoundKeywordMapping
{
    uint8_t unk00[0x80];
    Object* pDescriptor;
    Object* pExteriorTail;
    Object* pVATSDescriptor;
    float fVATSDescThreshold;
};

float VATS_GetUpdateMult(void* data, uint32_t index);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* effect, uint32_t* value);
bool BSSoundHandle_IsValid(Object* object);
void BSSoundHandle_FadeOutAndRelease(Object* object, uint16_t mode);
void BSAudioManager_GetSoundHandle(void* effect, Object* object, uint32_t* field, float value, uint32_t flags, void* unused);
void BSSoundHandle_SetObjectToFollow(Object* object, NiAVObject* subject);
void BSSoundHandle_Play(Object* object);
uint32_t TESAudio_QCurrentReverbClass();
Object* BGSSoundKeywordMapping_GetReverbDescriptor(BGSSoundKeywordMapping* source, uint32_t selector);
bool TESAudio_QCurrentSpaceIsExterior();

static __forceinline void Apply(Object* object, Object* fieldObject,
                                          NiAVObject* subject, float value)
{
    if (BSSoundHandle_IsValid(object))
        BSSoundHandle_FadeOutAndRelease(object, uWeaponSoundOverlapFadeMSecs_uValue_str);
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), object, &fieldObject->unk20, value, 0x10, 0);
    BSSoundHandle_SetObjectToFollow(object, subject);
    BSSoundHandle_Play(object);
}

void TESAudio_PlayWeaponFireSounds(BGSSoundKeywordMapping* arMapping, NiAVObject& arSoundNode,
                   Object* arAttackHandle, Object* arReverbHandle)
{
    float scale = BSTimer_fGlobalTimeMultiplierTarget;
    float factor = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS, 0) * scale;
    float value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &arSoundNode.m_kWorld_m_Translate_x);

    Object* fieldObject;
    bool high;
    if (arMapping->pVATSDescriptor && factor <= arMapping->fVATSDescThreshold)
    {
        fieldObject = arMapping->pVATSDescriptor;
        high = true;
    }
    else
    {
        fieldObject = arMapping->pDescriptor;
        high = false;
    }

    if (fieldObject)
        Apply(arAttackHandle, fieldObject, &arSoundNode, value);

    if (high)
        return;

    Object* secondaryField = BGSSoundKeywordMapping_GetReverbDescriptor(arMapping, TESAudio_QCurrentReverbClass());
    if (!secondaryField)
    {
        if (!TESAudio_QCurrentSpaceIsExterior())
            return;
        secondaryField = arMapping->pExteriorTail;
        if (!secondaryField)
            return;
    }
    Apply(arReverbHandle, secondaryField, &arSoundNode, value);
}
}   // namespace ns_TESAudio_PlayWeaponFireSounds

// @f4 0x140c8e510  game/audio/TESAudio.cpp:2848
namespace ns_TESAudio_RegisterRepeaterRef {
class TESSound : public TESForm {
public:
  char boundAnimObjectFields[0x48];
  BGSSoundDescriptorForm *pDescriptor;
  struct {
    float MinDelay, MaxDelay;
    bool Stackable;
  } RepeatData;
};
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0xa0];
  struct {
    char transform[0x20];
    TESForm *pObjectReference;
  } data;
  RefHandle GetHandle() throw(); // Q14: no unwind from this call
};

class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
  bool
  FadeOutAndRelease(unsigned short) throw(); // Q14: no unwind from this call
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned,
                 unsigned) throw(); // Q14: no unwind from this call
}
namespace BSRandom {
float Float(float, float) throw(); // Q14: no unwind from this call
}
extern void *operator_new(size_t) throw(); // Q14: no unwind from this call
namespace TESAudio {
namespace {
struct RepeaterData {
  volatile long refCount;
  BSSoundHandle soundHandle;
  TESSound *sound;
  float delay;
  RepeaterData(TESSound *marker, float interval) throw()
      : refCount(0), sound(marker), delay(interval) {}
  ~RepeaterData() throw() {
    if (soundHandle.iSoundID != ~0u)
      soundHandle.FadeOutAndRelease(500);
  }
  static void *operator new(size_t size) throw() { return operator_new(size); }
  static void operator delete(void *p) throw() {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
} // namespace
} // namespace TESAudio
using namespace TESAudio;
extern void *BSTSmartPointer_operator_assign_TESAudio_2(void *,
                           void *) throw(); // Q14: no unwind from this call
struct RepeaterPtr {
  RepeaterData *ptr;
  RepeaterPtr() throw() : ptr(0) {}
  ~RepeaterPtr() throw() {
    if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
      RepeaterData *data = ptr;
      data->~RepeaterData();
      RepeaterData::operator delete(data);
    }
  }
};
struct RepeaterEntry {
  unsigned key;
  RepeaterData *value;
  RepeaterEntry *next;
};
struct RepeaterTable {
  unsigned flags, capacity, freeCount, lastFree;
  RepeaterEntry *sentinel;
  void *allocator;
  RepeaterEntry *entries;
  RepeaterEntry *Find(unsigned hash, const unsigned &key) throw() {
    RepeaterEntry *found = 0;
    if (entries) {
      RepeaterEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(unsigned hash, const unsigned &key, RepeaterData *&data) throw() {
    RepeaterEntry *entry = Find(hash, key);
    bool valid = entry != 0;
    if (valid)
      data = entry->value;
    return valid;
  }
};
extern RepeaterTable TESAudio_UpdateRepeaterRefs_data;
extern bool BSTScatterTableKernel_SetAt_TESAudio_2(void *, void *, unsigned, void *, void *,
                          void *) throw(); // Q14: no unwind from this call
extern void BSTScatterTableBase_Rehash_TESAudio_RepeaterData(void *) throw(); // Q14: no unwind from this call
namespace TESAudio {
// src: PC_PDB_2019 0x140c8e510
void RegisterRepeaterRef(TESObjectREFR &arMarkerRef) {
  TESSound *sound = static_cast<TESSound *>(arMarkerRef.data.pObjectReference);
  if (!sound || sound->cFormType != 0x12 ||
      (sound->RepeatData.MinDelay == 0 && sound->RepeatData.MaxDelay == 0) ||
      !sound->pDescriptor)
    return;
  RefHandle markerHndl = arMarkerRef.GetHandle();
  RepeaterPtr spdata;
  unsigned hash;
  BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
  RepeaterData *data;
  if (TESAudio_UpdateRepeaterRefs_data.GetAt(hash, markerHndl.value, data)) {
    RepeaterData *value = data;
    if (value) {
      _InterlockedIncrement(&value->refCount);
      spdata.ptr = value;
      return;
    }
  }
  float delay =
      BSRandom::Float(sound->RepeatData.MinDelay, sound->RepeatData.MaxDelay);
  BSTSmartPointer_operator_assign_TESAudio_2(&spdata, new RepeaterData(sound, delay));
  unsigned insertHash;
  BSCRC32::GenerateCRC(insertHash, markerHndl.value, 0);
  const unsigned hashValue = insertHash;
  struct NoOpPreviousValueFunctor {
  } handler;
  while (!BSTScatterTableKernel_SetAt_TESAudio_2(&TESAudio_UpdateRepeaterRefs_data, TESAudio_UpdateRepeaterRefs_data.entries, hashValue,
                        &markerHndl, &spdata, &handler))
    BSTScatterTableBase_Rehash_TESAudio_RepeaterData(&TESAudio_UpdateRepeaterRefs_data);
}
} // namespace TESAudio
}   // namespace ns_TESAudio_RegisterRepeaterRef

// @f4 0x140c915e0  game/audio/TESAudio.cpp:1836
namespace ns_TESAudio_lambda_b8533e12_operator_call {
// src: PC_PDB_2019 0x140c915e0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

class BGSSoundCategory : public TESForm
{
public:
	char cPad20[0x4c - sizeof(TESForm)];
	float fCurrentMult;   // 0x4c  guess: name from use
};

class BGSSoundCategorySnapshot
{
public:
	float GetCategoryMult(BGSSoundCategory* apCategory) const;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	struct NoOpPreviousValueFunctor
	{
	};

	template <class Functor>
	bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& akKey, const Value& akValue, Functor& arFunctor);

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

	__forceinline bool SetAtImpl(unsigned int uiHash, const Key& akKey, const Value& akValue)
	{
		NoOpPreviousValueFunctor kFunctor;
		while (!BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(this, this->kAllocator.pEntries, uiHash, akKey, akValue, kFunctor))
			BSTScatterTableBase_Rehash_SnapTransitionData(this);
		return true;
	}

	__forceinline bool SetAt(const Key& akKey, const Value& akValue, Key akHashKey)
	{
		return SetAtImpl(this->GetHash(akHashKey), akKey, akValue);
	}

};

namespace TESAudio
{
	namespace
	{
		struct SnapTransitionData
		{
			float fStep;     // guess: name from use
			float fTarget;   // guess: name from use
		};
	}
}

typedef BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> SnapEntry;
typedef BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<SnapEntry>, 8> SnapTraits;
typedef BSTScatterTableBase<SnapTraits> SnapTable;

extern SnapTable lambda_b8533e12_operator_call_data;

// BSTScatterTableKernel<...SnapTransitionData...>::SetAt<NoOpPreviousValueFunctor> (the value type is file-local)
bool BSTScatterTableKernel_SetAt_BGSSoundCategory_TESAudio_SnapTransitionData_NoOpPreviousValueFunctor(BSTScatterTableKernel<SnapTraits>* apThis, SnapEntry* apEntries, unsigned int auiHash, BGSSoundCategory* const& akKey, const TESAudio::SnapTransitionData& akValue, BSTScatterTableKernel<SnapTraits>::NoOpPreviousValueFunctor& arFunctor);
// BSTScatterTableBase<...SnapTransitionData...>::Rehash
void BSTScatterTableBase_Rehash_SnapTransitionData(BSTScatterTableBase<SnapTraits>* apThis);
extern const float real_3f800000;   // 1.0f

struct lambda_b8533e123c19b201f44378bca55b9501
{
	BSContainer::ForEachResult operator()(TESForm* apForm) const;

	BGSSoundCategorySnapshot*& rpSnapshot;
	const float& rfTime;
};

// src: PC_PDB_2019 0x140c915e0
BSContainer::ForEachResult lambda_b8533e123c19b201f44378bca55b9501::operator()(TESForm* apForm) const
{
	bool bDeleted = (apForm->iFormFlags >> 5) & 1;
	if (!bDeleted)
	{
		BGSSoundCategory* pcat = static_cast<BGSSoundCategory*>(apForm);
		float fMult = rpSnapshot ? rpSnapshot->GetCategoryMult(pcat) : real_3f800000;
		if (static_cast<BGSSoundCategory*>(apForm)->fCurrentMult != fMult)
		{
			TESAudio::SnapTransitionData newData;
			// __restrict (project rules allow it): tells cl the newData stores cannot alias the captured time,
			// so the post-RA scheduler hoists the fTarget store above subss/divss like the game.
			const float* __restrict pfTime = &rfTime;
			newData.fStep = (fMult - static_cast<BGSSoundCategory*>(apForm)->fCurrentMult) / *pfTime;
			newData.fTarget = fMult;
			lambda_b8533e12_operator_call_data.SetAt(pcat, newData, static_cast<BGSSoundCategory*>(apForm));
		}
	}
	return BSContainer::kContinue;
}
}   // namespace ns_TESAudio_lambda_b8533e12_operator_call

// @f4 0x140c91bd0  game/audio/TESAudio.cpp:2272
namespace ns_TESAudio_lambda_b8ce1088_operator_call {
struct AudioRefPoint {
    float x;
    float y;
    float z;
};

struct AudioObject {
    void** vtbl;
    char pad08[0xc8];
    float x;
    float y;
    float z;
};

struct AudioShape;

extern "C" float TESAudio_lambda_804b1305_operator_call(void* context, AudioShape* shape);

class AudioFunctor {
public:
    void* context;
    const AudioRefPoint* refPoint;
    const float* limit;

    bool operator()(AudioObject* obj) const;
};

// src: PC_PDB_2019 0x140c91bd0
bool AudioFunctor::operator()(AudioObject* obj) const
{
    float distance;
    AudioShape* shape = (AudioShape*)((void* (__fastcall*)(AudioObject*))obj->vtbl[0x5c])(obj);
    if (shape) {
        distance = TESAudio_lambda_804b1305_operator_call(context, shape);
    }
    else {
        __m128 delta;
        delta.m128_f32[0] = refPoint->x - obj->x;
        delta.m128_f32[1] = refPoint->y - obj->y;
        delta.m128_f32[2] = refPoint->z - obj->z;
        __m128 squared = _mm_mul_ps(delta, delta);
        __m128 shuffled = _mm_shuffle_ps(squared, squared, 0x99);
        squared = _mm_add_ss(squared, shuffled);
        shuffled = _mm_shuffle_ps(shuffled, shuffled, 0x55);
        squared = _mm_add_ss(squared, shuffled);
        distance = _mm_cvtss_f32(_mm_shuffle_ps(squared, squared, 0));
    }
    return distance <= *limit;
}
}   // namespace ns_TESAudio_lambda_b8ce1088_operator_call
