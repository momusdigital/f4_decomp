// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <utility>
#include "shared/IMovementControllerRegisterInterface.h"

// @f4 0x1424ec720  bspathfinding/MovementControllerAI.cpp:321
class BSFixedString {
public:
    ~BSFixedString();

private:
    const char* text;
};

// The shared bases do not yet declare their constructors or destructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }

    ~BSTArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void Swap(BSTArray& other)
    {
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
    }

private:
    void DestructItems(uint32_t index, uint32_t count)
    {
        if (count) {
            T* item = static_cast<T*>(data) + index;
            size_t remaining = count;
            do {
                item->~T();
                ++item;
            } while (--remaining);
        }
    }
};

struct MovementHandlerUpdateDataLargeDelta {
    explicit MovementHandlerUpdateDataLargeDelta(float delta) : time(delta), x(0.0f), y(0.0f), z(0.0f) {}

    float time;
    float x, y, z;
};

struct MovementHandlerOutputDataLargeDelta {
    BSTArray<BSFixedString> events;
};

struct MovementUpdateDataLargeDelta {
    explicit MovementUpdateDataLargeDelta(float delta)
        : deltaTime(delta), stepCount(1), stepDeltaTime(delta), movement(delta)
    {
    }

    float deltaTime;
    uint32_t stepCount;
    float stepDeltaTime;
    MovementHandlerUpdateDataLargeDelta movement;
    MovementHandlerOutputDataLargeDelta output;
};

struct MovementUpdateDataSmallDelta;
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;
    virtual const BSFixedString& GetArbiterName() const;
    virtual uint8_t GetSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface& controller);
    virtual void UnregisterFromController(IMovementControllerRegisterInterface& controller);
    virtual void Activate();
    virtual void Deactivate();
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta& update);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta& update);
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    const void* GetData() const { return usesLocalStorage ? local : heap; }

private:
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, unsigned N>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<sizeof(T) * N>, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(GetData())[index]; }
};

class MovementControllerAI {
public:
    virtual void UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& output);

private:
    class ActiveArbiterSmartPtr {
    public:
        bool IsActive() const { return (pointerAndActive & 1) != 0; }
        MovementArbiter* operator->() const
        {
            return reinterpret_cast<MovementArbiter*>(pointerAndActive & ~uintptr_t(1));
        }

    private:
        uintptr_t pointerAndActive;
    };

    uint32_t refCount;
    BSTSmallArray<ActiveArbiterSmartPtr, 2> arbiters;
};

// src: PC_PDB_2019 0x1424ec720
void MovementControllerAI::UpdateLargeDelta(float afTime, MovementHandlerOutputDataLargeDelta& aRetData)
{
    MovementUpdateDataLargeDelta updateData(afTime);
    for (uint32_t index = 0; index < arbiters.GetSize(); ++index) {
        if (arbiters[index].IsActive())
            arbiters[index]->UpdateLargeDelta(updateData);
    }
    updateData.output.events.Swap(aRetData.events);
}
