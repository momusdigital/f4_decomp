// Functions of game/magic/PeakValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include "types/BGSKeyword.h"

// @f4 0x140c79ea0  game/magic/PeakValueModifierEffect.cpp:115
namespace ns_PeakValueModifierEffect_FindListPosition {
class ActiveEffect;
class PeakValueModifierEffect;
struct EffectSlot {
  ActiveEffect *ptr;
  ActiveEffect *get() const { return ptr; }
  operator ActiveEffect *() const { return ptr; }
};
struct EffectSetting {
  char formAndData[0xd0];
  unsigned archetype;
};
extern EffectSetting *ActiveEffect_QEffectSetting(const ActiveEffect *);
extern BGSKeyword *EffectSetting_GetAssociatedKeyword(const EffectSetting *);
extern float ActiveEffect_GetMagnitude(const ActiveEffect *);
extern void ActiveEffect_UpdateEffect(ActiveEffect *, float);
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {};
struct EffectIterator {
  EffectSlot *current;
  EffectIterator(EffectSlot *p) : current(p) {}
  EffectIterator(const EffectIterator &rhs) : current(rhs.current) {}
  EffectIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const EffectIterator &rhs) const { return current != rhs.current; }
  EffectSlot &operator*() const { return *current; }
};
struct ActiveEffectList {
  EffectArray entries;
  unsigned char iterating;
  EffectIterator begin() const {
    EffectSlot *p;
    if (!entries.size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(entries.data);
    return EffectIterator(p);
  }
  EffectIterator end() const {
    EffectSlot *p;
    if (!entries.size)
      p = 0;
    else
      p = static_cast<EffectSlot *>(entries.data) + entries.size;
    return EffectIterator(p);
  }
};
struct MagicTarget {
  struct Methods {
    void *lifecycle[7];
    ActiveEffectList *(*GetActiveEffectList)(MagicTarget *);
  } *methods;
};
class ActiveEffect {
public:
  virtual ~ActiveEffect();
  long refCount;
  char controllerAndSpell[76];
  MagicTarget *pTarget;
  char sourceAndDuration[36];
  unsigned uiFlags;
  char conditions[16];
  bool hasFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
class ActorValueInfo;
class ValueModifierEffect : public ActiveEffect {
public:
  ActorValueInfo* pWhichActorValue;
  float fLastAVDelta;
};
template <class T> struct EffectPointer {
  T *ptr;
  template <class U> void assign(U *const &value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};
class PeakValueModifierEffect : public ValueModifierEffect {
public:
  EffectPointer<ActiveEffect> spNext;
  void FindListPosition();
};

struct PositionVisitor {
  PeakValueModifierEffect *&pinsertAfter;
  PeakValueModifierEffect *&poldHead;
  PeakValueModifierEffect *self;
  void consider(PeakValueModifierEffect *effect) const {
    float magnitude = fabsf(ActiveEffect_GetMagnitude(effect));
    if (magnitude > fabsf(ActiveEffect_GetMagnitude(self)) &&
        (!pinsertAfter || magnitude < fabsf(ActiveEffect_GetMagnitude(pinsertAfter))))
      pinsertAfter = effect;
    if (effect->hasFlag(10))
      poldHead = effect;
  }
  bool matches(PeakValueModifierEffect *effect) const {
    BGSKeyword *keyword = EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(effect));
    return keyword && keyword == EffectSetting_GetAssociatedKeyword(ActiveEffect_QEffectSetting(self)) &&
           self->pWhichActorValue == effect->pWhichActorValue;
  }
  void operator()(const EffectSlot &entry) const {
    if (!entry)
      return;
    PeakValueModifierEffect *effect = ActiveEffect_QEffectSetting(entry)->archetype == 34
                                          ? static_cast<PeakValueModifierEffect *>(entry.get())
                                          : 0;
    if (!effect)
      return;
    if (!matches(effect))
      return;
    consider(effect);
  }
};

// src: PC_PDB_2019 0x140c79ea0
void PeakValueModifierEffect::FindListPosition() {
  if (!pTarget)
    return;
  PeakValueModifierEffect *pinsertAfter = 0;
  PeakValueModifierEffect *poldHead = 0;
  PositionVisitor visit = {pinsertAfter, poldHead, this};
  ActiveEffectList *list = pTarget->methods->GetActiveEffectList(pTarget);
  if (list) {
    unsigned char &depth = list->iterating;
    ++depth;
    EffectIterator start = list->begin();
    EffectIterator &it = start;
    const EffectIterator end = list->end();
    for (; it != end; ++it)
      visit(*it);
    --depth;
  }
  if (pinsertAfter) {
    ActiveEffect *next = pinsertAfter->spNext.ptr;
    pinsertAfter->spNext.assign(this);
    spNext.assign(next);
  } else {
    uiFlags |= 0x400;
    if (poldHead) {
      poldHead->uiFlags &= ~0x400u;
      ActiveEffect_UpdateEffect(poldHead, 0.0f);
      spNext.assign(poldHead);
    }
  }
}
}   // namespace ns_PeakValueModifierEffect_FindListPosition

// @f4 0x140c7a1f0  game/magic/PeakValueModifierEffect.cpp:124
void* ActiveEffect_QEffectSetting(void*);
float ActiveEffect_GetMagnitude(void*);
uint32_t PeakValueModifierEffect_IsPeakValueMatch(uint64_t a1,int64_t a2);

static inline bool Cond_1(int64_t * a2)
{
    return (void *)*a2 == (void *)0x0;
  }
__forceinline uint8_t Cond_2(uint8_t c1)
{
    return c1 != '\0';
}

static inline bool Cond_3(int64_t * a2)
{
    return Cond_1(a2);
}

static inline char Cond_4(int bits)
{
    return (bits & 1) != 0;
}

static inline bool Cond_5(int64_t * a2)
{
    return Cond_3(a2);
}

static inline bool Cond_6(int64_t * a2)
{
    return Cond_5(a2);
}

uint64_t PeakValueModifierEffect_lambda_6dce7675_operator_call(int64_t * self,int64_t *arspEffect)
{

  void * __restrict pv2;

  if (!(Cond_6(arspEffect))) {
  pv2 = ActiveEffect_QEffectSetting((void *)*arspEffect);
  if (*(int *)((int64_t)pv2 + 0xd0) == 0x22) {
    pv2 = (void *)*arspEffect;
  }
  else {
    pv2 = (void *)0x0;
  }
  {

          uint8_t c1;

          c1 = (int8_t)(PeakValueModifierEffect_IsPeakValueMatch(*self,(uint64_t)(pv2)));

          if (Cond_2(c1)) {
            unsigned int bits;
            {
              float f3;
              {
                float f4;
    f3 = ActiveEffect_GetMagnitude(pv2);
    f4 = ActiveEffect_GetMagnitude((void *)*self);
    if ((fabsf(f3) > fabsf(f4)) && ((*(void **)self[1] == (void *)0x0 || (f4 = ActiveEffect_GetMagnitude(*(void **)self[1]), fabsf(f3) < fabsf(f4))))) {
      *(void **)self[1] = pv2;
    }
    }
              bits = *(unsigned int *)((uint64_t)pv2 + 0x84);
    bits >>= 10;
    }
            if (Cond_4(bits)) {
      *(void **)self[2] = pv2;
    }
    return 1;
  }
        }
  return 1;
}
  else {
    return 1;
  }
}
