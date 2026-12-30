// Functions of bsaudio/xaudio2/BSXAudio2Audio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xaudio2.h>
#include <Windows.h>
#include <x3daudio.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <string.h>
#include "BSFixedString.h"
#include "types/ScrapHeap.h"

// @f4 0x141af1880  bsaudio/xaudio2/BSXAudio2Audio.cpp:995
struct MonitorAPO {
  struct Methods {
    void *operations[14];
    void (*destroy)(MonitorAPO *, unsigned);
  } *methods;
  char state[40];
  __int64 accumulated;
  unsigned samples;
  float decay;
};
struct Voice {
  struct Methods {
    void *ops[16];
    long (*setOutputMatrix)(Voice *, Voice *, unsigned, unsigned, const float *,
                            unsigned);
  } *methods;
};
struct Monitor {
  MonitorAPO *effect;
  Voice *voice;
};
struct EffectDescriptor {
  MonitorAPO *effect;
  int enabled;
  unsigned channels;
};
struct EffectChain {
  unsigned count;
  // The audio API places the descriptor pointer immediately after the count.
  unsigned char effectDescriptors[sizeof(EffectDescriptor *)];
  EffectChain(unsigned n, EffectDescriptor *descriptors) : count(n) {
    memcpy(effectDescriptors, &descriptors, sizeof(descriptors));
  }
};
struct Engine {
  struct Methods {
    void *ops[9];
    long (*createSubmixVoice)(Engine *, Voice **, unsigned, unsigned, unsigned,
                              unsigned, void *, const EffectChain *);
  } *methods;
};
struct Backend {
  void *context;
  Engine *engine;
};
extern Backend *spMainGraph;
extern BSSpinLock MonitorLock;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable[];
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
extern MonitorAPO *MonitorAPO_ctor(void *, float);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
struct BSScrapArrayAllocator {
  ScrapHeap* pool;
  float *data;
  unsigned capacity;
  void Deallocate();
};
struct Functor {
  const void *table;
  void *allocator;
};
struct ScrapFloats : BSScrapArrayAllocator, BSTArrayBase {
  explicit ScrapFloats(unsigned count) {
    pool = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    size = 0;
    Functor reserve = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable,
                       this};
    if (BSTArrayBase_InitialReserve(this, &reserve, count,
                      sizeof(float)) &&
        count)
      size = count;
    memset(data, 0, count * sizeof(float));
  }
  ~ScrapFloats() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct MonitorArray {
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    Monitor *allocated;
    Monitor local[8];
  };
  BSTArrayBase base;
  Monitor *data() { return isLocal ? local : allocated; }
};
extern MonitorArray InactiveMonitorsA, ActiveMonitorsA;
class BSXAudio2Audio {
public:
  virtual unsigned CreateMonitor(float afDecayHalflife);
  char format[8];
  unsigned channels;
  unsigned speakerMask;
  unsigned char X3DInstance[20];
};

// src: PC_PDB_2019 0x141af1880
unsigned BSXAudio2Audio::CreateMonitor(float afDecayHalflife) {
  unsigned index = ~0u;
  BSAutoLock<BSSpinLock> lock(MonitorLock);
  bool created = true;
  Monitor newMonitor;
  if (InactiveMonitorsA.base.size) {
    newMonitor = InactiveMonitorsA.data()[0];
    MonitorAPO *monitor = newMonitor.effect;
    monitor->accumulated = 0;
    monitor->samples = 0;
    monitor->decay = afDecayHalflife > 0.001f ? afDecayHalflife : 0.001f;
    const unsigned size = InactiveMonitorsA.base.size;
    unsigned last = size - 1;
    unsigned move = last < 1 ? last : 1;
    unsigned source = size - move;
    InactiveMonitorsA.base.MoveItems(InactiveMonitorsA.data(), 0, source, move,
                                 sizeof(Monitor));
    --InactiveMonitorsA.base.size;
  } else {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MonitorAPO), 0, false);
    newMonitor.effect = storage ? MonitorAPO_ctor(storage, afDecayHalflife) : 0;
    EffectDescriptor effectsA = {newMonitor.effect, 1, 1};
    EffectChain effectChain(1, &effectsA);
    Engine *engine = spMainGraph->engine;
    if (engine->methods->createSubmixVoice(engine, &newMonitor.voice, 1, 48000,
                                           0, ~0u, 0, &effectChain) < 0) {
      if (newMonitor.effect)
        newMonitor.effect->methods->destroy(newMonitor.effect, 1);
      created = false;
    }
  }
  if (created) {
    ScrapFloats outputMatrix(channels);
    newMonitor.voice->methods->setOutputMatrix(newMonitor.voice, 0, 1, channels,
                                               outputMatrix.data, 0);
    for (unsigned i = 0; i < ActiveMonitorsA.base.size && index == ~0u; ++i) {
      if (!ActiveMonitorsA.data()[i].effect) {
        ActiveMonitorsA.data()[i] = newMonitor;
        index = i;
      }
    }
    if (index > ActiveMonitorsA.base.size) {
      Functor functor = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable, &ActiveMonitorsA};
      index = ActiveMonitorsA.base.AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),
          ActiveMonitorsA.capacity, sizeof(Monitor));
      if (index != ~0u) {
        Monitor *dest = ActiveMonitorsA.data() + index;
        if (dest)
          *dest = newMonitor;
      }
    }
  }
  return index;
}
