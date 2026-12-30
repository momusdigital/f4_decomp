#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"

// The game heap: a static buffer that is set up on first use.
extern char MemoryManager_Instance_cbuffer[];          // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game routes the global delete to its own heap.
inline void __cdecl operator delete(void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

// A smart pointer to a BSIntrusiveRefCounted object.
struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }

    T* operator->() const { return pObject; }

    T* pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Continue,
        Stop
    };
}

namespace BSScript
{
    class Object;

    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo() {}
        TypeInfo(RawType eType) : uiRawType(0) { *reinterpret_cast<RawType*>(&uiRawType) = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable
    {
    public:
        // Reasoned constructor: the game builds a bool value this way here.
        Variable(bool bValue)
        {
            kValue.i = bValue;
            kType = TypeInfo(TypeInfo::kBool);
        }
        ~Variable() { Cleanup(); }

        TypeInfo kType;
        union
        {
            int64_t i;
            bool b;
        } kValue;

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slots this function uses are named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void Unknown01(); virtual void Unknown02(); virtual void Unknown03(); virtual void Unknown04();
        virtual void Unknown05(); virtual void Unknown06(); virtual void Unknown07(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
        virtual void Unknown13(); virtual void Unknown14(); virtual void Unknown15(); virtual void Unknown16();
        virtual void Unknown17(); virtual void Unknown18(); virtual void Unknown19(); virtual void Unknown20();
        virtual void Unknown21(); virtual void Unknown22(); virtual void Unknown23(); virtual void Unknown24();
        virtual void Unknown25(); virtual void Unknown26(); virtual void Unknown27(); virtual void Unknown28();
        virtual void Unknown29(); virtual void Unknown30(); virtual void Unknown31(); virtual void Unknown32();
        virtual void Unknown33(); virtual void Unknown34(); virtual void Unknown35(); virtual void Unknown36();
        virtual void Unknown37(); virtual void Unknown38(); virtual void Unknown39(); virtual void Unknown40();
        virtual void Unknown41(); virtual void Unknown42(); virtual void Unknown43(); virtual void Unknown44();
        virtual void Unknown45(); virtual void Unknown46(); virtual void Unknown47(); virtual void Unknown48();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

namespace GameScript
{
    namespace Internal
    {
        // A latent script call that waits for an animation event. Field names are guesses.
        class LatentAnimationCallback : public BSIntrusiveRefCounted
        {
        public:
            uint32_t uiEventsLeft;                                  // guessed name
            uint32_t uiStackID;                                     // guessed name
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;        // guessed name
        };

        class AnimationEventCallback;
    }
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }

    void Clear(bool bFree)
    {
        if (this->data)
        {
            DestructItems(0, size);
            if (bFree)
                Allocator::Deallocate();
            size = 0;
        }
    }

private:
    // Forced inline: the game's out-of-line Clear (0x1412d1d50) has it inlined, which plain inline does not give.
    // This body compiles to the game's own out-of-line copy (0x1412d2270).
    __forceinline void DestructItems(uint32_t uiStart, uint32_t uiCount)
    {
        T* pItems = static_cast<T*>(this->data) + uiStart;
        for (uint32_t i = 0; i < uiCount; ++i)
            pItems[i].~T();
    }
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};



template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Size>
struct BSTScatterTableTraits
{
};

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class F>
    void ForEach(F& kFunc) const { ForEachImpl(kFunc); }

protected:
    template <class F>
    void ForEachImpl(F& kFunc) const;
};

typedef BSTSmartPointer<GameScript::Internal::AnimationEventCallback> AnimationEventCallbackPtr;
typedef BSTScatterTableEntry<BSScript::Object*, AnimationEventCallbackPtr, BSTScatterTableDefaultKVStorage>
    AnimationEventCallbackEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<BSScript::Object*, AnimationEventCallbackPtr,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSScript::Object*>,
    BSTScatterTableHeapAllocator<AnimationEventCallbackEntry>, 8> >
    AnimationEventCallbackTable;

// The hash map of event callbacks; only the table part is used here.
struct AnimationEventCallbackMap
{
    uint64_t uiUnknown00;   // meaning unknown
    AnimationEventCallbackTable kTable;
};

BSContainer::ForEachResult GameScript_SendEventFunctor(const BSScript::Object* pObject, const AnimationEventCallbackPtr& spCallback);

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace GameScript
{
    namespace Internal
    {
        class CallbackList : public BSIntrusiveRefCounted
        {
        public:
            void ReceivedEvent();

            uint32_t uiSenderFormID;
            uint64_t sEventName;    // BSFixedString
            BSTArray<BSTSmartPointer<LatentAnimationCallback>, BSTArrayHeapAllocator> kLatentCallbacks;
            AnimationEventCallbackMap kEventCallbacks;
        };

        // src: PC_PDB_2019 0x1412c93a0
        void CallbackList::ReceivedEvent()
        {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);

            for (uint32_t i = 0; i < kLatentCallbacks.size; ++i)
            {
                LatentAnimationCallback* pCallback = kLatentCallbacks[i].pObject;
                if (pCallback->uiEventsLeft)
                    --pCallback->uiEventsLeft;
                if (pCallback->uiEventsLeft == 0)
                    pCallback->spVM->ReturnFromLatent(pCallback->uiStackID, BSScript::Variable(true));
            }
            kLatentCallbacks.Clear(true);

            kEventCallbacks.kTable.ForEach(GameScript_SendEventFunctor);
        }
    }
}
