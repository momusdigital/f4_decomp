#include "f4_common.h"

inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorStalk {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorStalk()
    {
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
        value00 = 0;
        value10 = 0;
    }

    uint64_t value00;
    float value08;
    float value0C;
    uint64_t value10;

    // CombatBehaviorStalk::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorStalk and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorStalk>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer)
{
    apThread->stack.Allocate<CombatBehaviorStalk>();
    apThread->GetObject<CombatBehaviorStalk>()->LoadGame(apLoadGameBuffer);
}
