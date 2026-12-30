// Functions of bsdevices/BSRumble in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>
#include <new>

// @f4 0x141b261c0  bsdevices/BSRumble.cpp:136
namespace ns_Rumble_AddPatternRumble {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() throw() { etMemContextS = previous; }
};

extern void BSSpinLock_Lock(BSSpinLock* self, const char* id) throw();
template <class T>
struct BSAutoLockThrowFreePolicy {
    static void Lock(T& lock) throw() { BSSpinLock_Lock(&lock, 0); }
    static void Unlock(T& lock) throw() { lock.Unlock(); }
};

extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize) throw();

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void Add(const T& item) throw() {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        unsigned index = BSTArrayBase_AddUninitialized(this, functor, this->capacity, sizeof(T));
        if (index != -1)
            new (&(*this)[index]) T(item);
    }
};

namespace Rumble {
enum RUMBLE_TYPE { RUMBLE_TYPE_SMALL = 1 };
enum RUMBLE_PATTERN {};
void AddPatternRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime, RUMBLE_PATTERN aeRumblePattern, unsigned int auiPeriod);
}

namespace {
struct Pattern {
    float fIntensity;
    float fTime;
    Rumble::RUMBLE_PATTERN ePattern;
    unsigned int uiPeriod;
    unsigned int uiElapsed;
};
}

extern BSSpinLock RumbleLock;
extern BSTArray<Pattern, BSTArrayHeapAllocator> BigMotorPatternA, SmallMotorPatternA;

// src: PC_PDB_2019 0x141b261c0
void Rumble::AddPatternRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime, RUMBLE_PATTERN aeRumblePattern, unsigned int auiPeriod)
{
    MemoryContextScope scope(0x56);
    BSAutoLock<BSSpinLock, BSAutoLockThrowFreePolicy> lock(RumbleLock);
    Pattern ptemp;
    ptemp.fIntensity = afIntensity;
    ptemp.fTime = afTime * 1000.0f;
    ptemp.uiElapsed = 0;
    ptemp.ePattern = aeRumblePattern;
    ptemp.uiPeriod = auiPeriod ? auiPeriod : (unsigned int)floorf(ptemp.fTime);
    if (aeType == RUMBLE_TYPE_SMALL)
        SmallMotorPatternA.Add(ptemp);
    else
        BigMotorPatternA.Add(ptemp);
}
}   // namespace ns_Rumble_AddPatternRumble

// @f4 0x141b26a10  bsdevices/BSRumble.cpp:244
namespace ns_BSRumble_lambda_88d37b3a_operator_call {
struct RumbleEffect {
    float strength;
    float duration;
    unsigned pattern;
    unsigned period;
    unsigned elapsed;
};

struct RumbleEffects : BSTArrayHeapAllocator, BSTArrayBase {
    RumbleEffect* entries() const { return static_cast<RumbleEffect*>(data); }
    RumbleEffect* begin() const { if (!size) return 0; return entries(); }
};

void BSRumble_lambda_88d37b3a_operator_call(const float& deltaTime, float& aRumble, RumbleEffects& arPatterns) {
    for (RumbleEffect* effect = arPatterns.begin();;) {
        RumbleEffect* end = !arPatterns.size ? 0 : arPatterns.entries() + arPatterns.size;
        if (effect == end)
            break;
        float half = effect->period * 0.5f;
        float phase = static_cast<float>(effect->elapsed % effect->period);
        float strength;
        switch (effect->pattern) {
        case 1:
            strength = phase > half ? effect->strength : 0.0f;
            break;
        case 2:
            if (effect->elapsed < half)
                strength = phase / half * effect->strength;
            else
                strength = (1.0f - (phase - half) / half) * effect->strength;
            break;
        case 3:
            if (phase < half)
                strength = phase / half * effect->strength;
            else
                strength = (phase - half) / half * effect->strength;
            break;
        default:
            strength = effect->strength;
        }
        aRumble = aRumble > strength ? aRumble : strength;
        effect->elapsed += static_cast<unsigned>(floor(deltaTime * 1000.0f));
        if (effect->elapsed > effect->duration) {
            unsigned index = static_cast<unsigned>(effect - arPatterns.entries());
            unsigned remaining = arPatterns.size - index - 1;
            unsigned moved = remaining < 1u ? remaining : 1u;
            arPatterns.MoveItems(arPatterns.data, index, arPatterns.size - moved, moved, sizeof(RumbleEffect));
            --arPatterns.size;
            effect = !arPatterns.size ? 0 : arPatterns.entries() + index;
        } else {
            ++effect;
        }
    }
}
}   // namespace ns_BSRumble_lambda_88d37b3a_operator_call
