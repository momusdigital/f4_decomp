// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <cstdint>
#include "BSTArray.h"
#include "types/TESLoadGameEvent.h"

// @f4 0x140c8eed0  game/audio/TESAudio.cpp:1690

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t inlineData[0x10];
    };

    void* GetData() {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }
};

extern "C" void BSTArrayBase_dtor(void*);

struct SmallArrBase {
    BSTSmallArrayHeapAllocatorCore alloc;
    BSTArrayBase base;

    void Clear() {
        if (alloc.GetData()) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
    ~SmallArrBase() {
        Clear();
        BSTArrayBase_dtor(&base);
    }
};

extern void* BSTSingletonSDMBase_pinstanceS_TESAudio;

struct SingletonClear {
    ~SingletonClear() {
        BSTSingletonSDMBase_pinstanceS_TESAudio = nullptr;
    }
};

namespace TESAudio {
    class ScriptedMusicState : public SingletonClear, public BSTEventSink<TESLoadGameEvent> {
    public:
        virtual ~ScriptedMusicState();

        uint64_t pad08;
        SmallArrBase arr10;
    };

    ScriptedMusicState::~ScriptedMusicState() {
        arr10.Clear();
    }
}
