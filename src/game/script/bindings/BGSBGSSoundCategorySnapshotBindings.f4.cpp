// Functions of game/script/bindings/BGSBGSSoundCategorySnapshotBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <functional>

// @f4 0x1412c8320  game/script/bindings/BGSBGSSoundCategorySnapshotBindings.cpp:54
class MemoryManager
{
public:
    void* Allocate(size_t aSize, uint32_t aAlignment, bool aAligned);
    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, uint32_t* apFence);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// current memory context of this thread
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t aContext) : uiOld(etMemContextS) { etMemContextS = aContext; }
    ~MemoryContextScope() { etMemContextS = uiOld; }
    uint32_t uiOld;
};

class BGSSoundCategorySnapshot;

namespace BSScript
{
    class IFunction
    {
    public:
        virtual ~IFunction();
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        TypeInfo(RawType aType) : data(0) { eRawType = aType; }
        // assignment takes its source by value
        TypeInfo& operator=(TypeInfo aType)
        {
            data = aType.data;
            return *this;
        }

        union
        {
            RawType eRawType;
            uintptr_t data;
        };
    };

    class IVirtualMachine
    {
    public:
        virtual void v00();
        virtual void v01();
        virtual void v02();
        virtual void v03();
        virtual void v04();
        virtual void v05();
        virtual void v06();
        virtual void v07();
        virtual void v08();
        virtual void v09();
        virtual void v10();
        virtual void v11();
        virtual void v12();
        virtual void v13();
        virtual void v14();
        virtual void v15();
        virtual void v16();
        virtual void v17();
        virtual void v18();
        virtual void v19();
        virtual void v20();
        virtual void v21();
        virtual void v22();
        virtual void v23();
        virtual void v24();
        virtual void v25();
        virtual void v26();
        virtual void BindNativeMethod(IFunction* apFunction);
    };

    struct ParamEntry
    {
        const char* pName;
        TypeInfo kType;
    };

    namespace Internal
    {
        class VDescTable
        {
        public:
            ParamEntry* pEntries;     // +0x00
            uint16_t uiParamCount;    // +0x08
            uint16_t uiTotalEntries;  // +0x0a
        };
    }

    namespace NF_util
    {
        class NativeFunctionBase : public IFunction
        {
        public:
            static void* operator new(size_t aSize)
            {
                return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
            }
            static void operator delete(void* apMemory);

            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* apName, const char* apObjName, bool abIsStatic, uint32_t auiNumParams);

        public:
            void* pName;            // +0x08
            void* pObjName;         // +0x10
            void* pStateName;       // +0x18
            void* pUnk20;           // +0x20
            TypeInfo kRetType;      // +0x28
            Internal::VDescTable kDescTable;  // +0x30
            uint64_t uiUnk40;       // +0x40
            uint64_t uiUnk48;       // +0x48
        };
    }

    template <class Base, class R>
    class NativeFunction0 : public NF_util::NativeFunctionBase
    {
    public:
        typedef R (*CallbackType)(Base*);

        NativeFunction0(const char* apName, const char* apObjName, CallbackType apCallback)
            : NF_util::NativeFunctionBase(apName, apObjName, false, 0), pCallback(apCallback)
        {
            MemoryContextScope scope(0x12);
            kRetType = TypeInfo(TypeInfo::kNone);
        }
        virtual ~NativeFunction0();

        CallbackType pCallback;  // +0x50
    };

    template <class Base, class R, class T1>
    class NativeFunction1 : public NF_util::NativeFunctionBase
    {
    public:
        typedef R (*CallbackType)(Base*, T1);

        NativeFunction1(const char* apName, const char* apObjName, CallbackType apCallback)
            : NF_util::NativeFunctionBase(apName, apObjName, false, 1), pCallback(apCallback)
        {
            MemoryContextScope scope(0x12);
            kRetType = TypeInfo(TypeInfo::kNone);
            kDescTable.pEntries[0].kType = TypeInfo(TypeInfo::kFloat);
        }
        virtual ~NativeFunction1();

        CallbackType pCallback;  // +0x50
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

void GameScript_mem_SoundCategorySnapshot_Push(BGSSoundCategorySnapshot* apSnapshot, float afTime);
void GameScript_mem_SoundCategorySnapshot_Remove(BGSSoundCategorySnapshot* apSnapshot);

namespace GameScript
{
    // src: PC_PDB_2019 0x1412c8320
    void BindBGSSoundCategorySnapshotToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
    {
        MemoryContextScope scope(0x17);
        apVM->BindNativeMethod(new BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>(
            "Push", "SoundCategorySnapshot", GameScript_mem_SoundCategorySnapshot_Push));
        apVM->BindNativeMethod(new BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>(
            "Remove", "SoundCategorySnapshot", GameScript_mem_SoundCategorySnapshot_Remove));
    }
}
