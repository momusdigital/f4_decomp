// Functions of game/script/bindings/BGSBGSSoundCategoryBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x1413b7a70  game/script/bindings/BGSBGSSoundCategoryBindings.cpp:115
namespace ns_GameScript_BindBGSSoundCategoryToScript {
struct ObjectPool;
void MemoryManager_UpdateInitState(ObjectPool*,int32_t*);
void* MemoryManager_Allocate(ObjectPool*, uint64_t, uint32_t, bool);
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

// The thread's current memory context.
extern __declspec(thread) int32_t etMemContextS;

class BGSSoundCategory;

void GameScript_mem_SoundCategory_Pause(BGSSoundCategory*);
void GameScript_mem_SoundCategory_UnPause(BGSSoundCategory*);
void GameScript_mem_SoundCategory_Mute(BGSSoundCategory*);
void GameScript_mem_SoundCategory_UnMute(BGSSoundCategory*);
void GameScript_mem_SoundCategory_SetVolume(BGSSoundCategory*, float);
void GameScript_mem_SoundCategory_SetFrequency(BGSSoundCategory*, float);

// Allocates from the default heap, initializing the memory manager first if needed.
inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Switches the thread's memory context and remembers the previous one.
struct ContextSwitch {
    explicit ContextSwitch(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }
    int32_t saved;
};

// A script type: the raw type id in the low half.
struct ScriptType {
    union Data {
        uint64_t raw;
        uint32_t type;
    };
    Data data;
    ScriptType(uint32_t t)
    {
        data.raw = 0;
        data.type = t;
    }
    ScriptType& operator=(const ScriptType& other)
    {
        data = other.data;
        return *this;
    }
};

struct ScriptParam {
    void* name;
    ScriptType type;
};

namespace BSScript {
    class IFunction;

    class IVirtualMachine {
    public:
        virtual void Unk00();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void BindNativeMethod(IFunction* func);
    };

    namespace NF_util {
        class NativeFunctionBase {
        public:
            virtual ~NativeFunctionBase();

        protected:
            NativeFunctionBase(const char* name, const char* objectName, bool isStatic, unsigned int numParams) throw();

        public:
            uint8_t pad08[0x20];
            ScriptType returnType;
            ScriptParam* params;
            uint8_t pad38[0x18];
        };
    }

    template <class T, class R>
    class NativeFunction0 : public NF_util::NativeFunctionBase {
    public:
        typedef R (*Callback)(T*);

        NativeFunction0(const char* name, const char* objectName, Callback callback)
            : NF_util::NativeFunctionBase(name, objectName, false, 0)
            , func(callback)
        {
            ContextSwitch scope(0x12);
            returnType = ScriptType(0);
            scope.Restore();
        }

        Callback func;
    };

    template <class T, class R, class A1>
    class NativeFunction1 : public NF_util::NativeFunctionBase {
    public:
        typedef R (*Callback)(T*, A1);

        NativeFunction1(const char* name, const char* objectName, Callback callback)
            : NF_util::NativeFunctionBase(name, objectName, false, 1)
            , func(callback)
        {
            ContextSwitch scope(0x12);
            returnType = ScriptType(0);
            params[0].type = ScriptType(4);
            scope.Restore();
        }

        Callback func;
    };
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

namespace GameScript {
    void BindBGSSoundCategoryToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);
}

// src: PC_PDB_2019 0x1413b7a70
void GameScript::BindBGSSoundCategoryToScript(const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
{
    ContextSwitch scope(0x17);
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("Pause", "SoundCategory", GameScript_mem_SoundCategory_Pause));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("UnPause", "SoundCategory", GameScript_mem_SoundCategory_UnPause));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("Mute", "SoundCategory", GameScript_mem_SoundCategory_Mute));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate(sizeof(BSScript::NativeFunction0<BGSSoundCategory, void>))) BSScript::NativeFunction0<BGSSoundCategory, void>("UnMute", "SoundCategory", GameScript_mem_SoundCategory_UnMute));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate(sizeof(BSScript::NativeFunction1<BGSSoundCategory, void, float>))) BSScript::NativeFunction1<BGSSoundCategory, void, float>("SetVolume", "SoundCategory", GameScript_mem_SoundCategory_SetVolume));
    apVM->BindNativeMethod((BSScript::IFunction*)new (Allocate(sizeof(BSScript::NativeFunction1<BGSSoundCategory, void, float>))) BSScript::NativeFunction1<BGSSoundCategory, void, float>("SetFrequency", "SoundCategory", GameScript_mem_SoundCategory_SetFrequency));
    scope.Restore();
}
}   // namespace ns_GameScript_BindBGSSoundCategoryToScript
