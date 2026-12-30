// Functions of bsdevices/BSRumble in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"

// @f4 0x141b26070  bsdevices/BSRumble.cpp:119
namespace ns_Rumble_AddDiscreteRumble {
struct RumbleEntry {
    float intensity;
    float time;
};

struct RumbleArr : public BSTArrayHeapAllocator, public BSTArrayBase {
    RumbleEntry* Elements() const {
        return reinterpret_cast<RumbleEntry*>(data);
    }
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" BSSpinLock RumbleLock;
extern "C" RumbleArr BigMotorDiscreteA;
extern "C" RumbleArr SmallMotorDiscreteA;

struct AutoMemContext {
    explicit AutoMemContext(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

namespace Rumble {
enum RUMBLE_TYPE {
    RUMBLE_LEFT = 0,
    RUMBLE_RIGHT = 1
};

// src: PC_PDB_2019 0x141b26070
void AddDiscreteRumble(RUMBLE_TYPE aeType, float afIntensity, float afTime) {
    AutoMemContext ctx(0x56);
    RumbleLock.Lock();
    RumbleEntry dtemp;
    dtemp.time = afTime;
    dtemp.intensity = afIntensity;
    if (aeType == RUMBLE_RIGHT) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&SmallMotorDiscreteA);
        uint32_t idx = SmallMotorDiscreteA.AddUninitialized(functor, SmallMotorDiscreteA.capacity, sizeof(RumbleEntry));
        if (idx != 0xffffffffu) {
            RumbleEntry* slot = &SmallMotorDiscreteA.Elements()[idx];
            if (slot) {
                *slot = dtemp;
            }
        }
    } else {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&BigMotorDiscreteA);
        uint32_t idx = BigMotorDiscreteA.AddUninitialized(functor, BigMotorDiscreteA.capacity, sizeof(RumbleEntry));
        if (idx != 0xffffffffu) {
            RumbleEntry* slot = &BigMotorDiscreteA.Elements()[idx];
            if (slot) {
                *slot = dtemp;
            }
        }
    }
    RumbleLock.Unlock();
}
}
}   // namespace ns_Rumble_AddDiscreteRumble

// @f4 0x141b26390  bsdevices/BSRumble.cpp:153
namespace ns_Rumble_ModifyContinuous {

template <class T>
struct Array {
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(!size ? 0 : data); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(!size ? 0 : data + size); }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

struct Entry {
    float value;
    uint32_t key;     // +0x04
};

extern BSSpinLock RumbleLock;
extern Array<Entry> SmallMotorContinuousA;
extern Array<Entry> BigMotorContinuousA;

namespace Rumble { void ModifyContinuous(unsigned int auiKey, float afIntensity); }

// src: PC_PDB_2019 0x141b26390
// Sets the intensity of the continuous rumble with that key, in whichever list holds it, under the rumble lock.
void Rumble::ModifyContinuous(unsigned int auiKey, float afIntensity)
{
    BSAutoLock<BSSpinLock> guard(RumbleLock);
    for (Entry& entry : SmallMotorContinuousA) {
        if (entry.key == auiKey) {
            entry.value = afIntensity;
            return;
        }
    }
    for (Entry& entry : BigMotorContinuousA) {
        if (entry.key == auiKey) {
            entry.value = afIntensity;
            return;
        }
    }
}
}   // namespace ns_Rumble_ModifyContinuous
