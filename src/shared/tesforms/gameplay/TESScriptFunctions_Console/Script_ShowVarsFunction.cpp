#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include "Actor.h"
#include "MagicTarget.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include <functional>
#include "types/BGSRefAlias.h"

// Only the reference is walked here.  // src: reasoned

// What a functor returns to say whether the walk goes on.  // src: reasoned
namespace BSContainer
{
    enum ForEachResult
    {
    };
}

// The intrusive reference count of the script engine's objects.  // src: reasoned
class BSIntrusiveRefCounted
{
public:
    uint32_t IncRef() { return static_cast<uint32_t>(_InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount))); }
    uint32_t DecRef() { return static_cast<uint32_t>(_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount))); }

    uint32_t uiRefCount;
};

namespace BSScript
{
    // Turns an in-game object into the handle the VM uses.  // src: reasoned
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void AddTarget();
        virtual void GetTargetStatsObject();
        virtual void MagicTargetIsActor();
        virtual void IsInvulnerable();
        virtual void InvalidateCommandedActorEffect();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };

    // The script virtual machine; the slots this function calls are named.  // src: reasoned
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void AddTarget();
        virtual void GetTargetStatsObject();
        virtual void MagicTargetIsActor();
        virtual void IsInvulnerable();
        virtual void InvalidateCommandedActorEffect();
        virtual void CanAddActiveEffect();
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
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual IObjectHandlePolicy& GetObjectHandlePolicy();
    };
}

// Reference counting of the engine's smart pointer: the object counts itself.  // src: reasoned
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { apObject->IncRef(); }
    static void Release(T* apObject)
    {
        if (apObject->DecRef() == 0)
            delete apObject;
    }
};

// One reference-counted pointer to a script engine object.  // src: reasoned
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(nullptr)
    {
        if (arOther.pObject != nullptr)
        {
            T* pNewObject = arOther.pObject;
            TRefCountPolicy<T>::Acquire(pNewObject);
            pObject = pNewObject;
        }
    }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    ~BSTSmartPointer()
    {
        T* pOldObject = pObject;
        if (pOldObject != nullptr)
            TRefCountPolicy<T>::Release(pOldObject);
    }

    T* pObject;
};

// The game's view of the script engine: the VM hangs off 0xb0.  // src: reasoned
class GameVM
{
public:
    char pad_0000[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;   // 0xb0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// The console's alias walk takes one of these.  // src: reasoned
class TESObjectREFRDef
{
public:
    class IAliasFunctor
    {
    public:
        virtual ~IAliasFunctor() {}
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias* arRefAlias) = 0;
    };
};

// The engine's callable on the thread's scrap heap.  // src: reasoned
template <class F>
class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<void()>
{
public:
    void Release() { Functor = nullptr; }

    std::function<void()> Functor;
};

// An active effect; only its unique id is read here.  // src: reasoned
class ActiveEffect
{
public:
    char pad_0000[0x8c];
    unsigned short usUniqueID;   // 0x8c
};

// One reference to an active effect.  // src: reasoned
typedef BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> ActiveEffectPointer;

// The engine's array iterator: a plain element pointer.  // src: reasoned
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pEntry(arOther.pEntry) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    BSTArrayIterator& operator=(const BSTArrayIterator& arOther)
    {
        if (this != &arOther)
            pEntry = arOther.pEntry;
        return *this;
    }

    T* pEntry;
};

// The effect array, with the begin and end the walk inlines.  // src: reasoned
template <>
class BSTArray<ActiveEffectPointer, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ActiveEffectPointer* GetData() { return static_cast<ActiveEffectPointer*>(data); }
    BSTArrayIterator<ActiveEffectPointer> begin() { return size == 0 ? 0 : GetData(); }
    BSTArrayIterator<ActiveEffectPointer> end() { return size == 0 ? 0 : GetData() + size; }
};

// The effect array plus the guard that says a walk is in progress.  // src: reasoned
struct __declspec(align(8)) ActiveEffectList
{
    BSTArray<ActiveEffectPointer, BSTArrayHeapAllocator> DataA;   // 0x00
    unsigned char ucIterating;   // 0x18
};

// The slots of MagicTarget's vtable this function walks through; the shared
// header leaves slot 7 (the effect list) unresolved.  // src: reasoned
class MagicTargetEffectList
{
public:
    virtual void Unk00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList();
};

namespace
{
    // The line the console prints before an object's variables.  // src: reasoned
    struct PrintHeader
    {
    };

    // The line printed before an active effect's variables.  // src: reasoned
    struct MagicEffectPrintHeader
    {
        const ActiveEffectPointer* arspEffect;
    };

    // What the alias walk needs while it prints an alias's variables.  // src: reasoned
    struct PrintPapyrusObjectsOnAliasToConsole : ::TESObjectREFRDef::IAliasFunctor
    {
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias* arRefAlias);

        BSTThreadScrapFunction<void()> CallerHeader;   // 0x08
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;   // 0x28
        const char* PapyrusVarAndScriptName;   // 0x30
    };
}

// What the effect walk needs while it prints an effect's variables.  // src: reasoned
struct PrintPapyrusObjectsOnMagicEffectToConsole
{
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm;   // 0x00
    const char* sPapyrusVarAndScriptName;   // 0x08
};

// The script a form carries; only the statics this unit walks are declared.  // src: reasoned
class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool __declspec(nothrow) ShowVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                 ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// PrintPapyrusValues<PrintHeader>: prints the variables of the objects a handle binds.
void PrintPapyrusValues_lambda_5aba31ef(uint64_t auiHandle, const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM,
                   const char* apPapyrusVarAndScriptName, const PrintHeader& arPrintHeader);

// PrintPapyrusValues<MagicEffectPrintHeader>: the same for an active effect.
void PrintPapyrusValues_lambda_28a33824(uint64_t auiHandle, const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& arVM,
                   const char* apPapyrusVarAndScriptName, const MagicEffectPrintHeader& arPrintHeader);

// TESObjectREFR's alias walk, with the functor it calls for every alias.
void TESObjectREFR_ForEachAlias(TESObjectREFR* apRefObject, TESObjectREFRDef::IAliasFunctor* apFunctor);

enum
{
    kFormType_ACHR = 0x41
};

// The handle type an active effect is bound to the script engine as.  // src: reasoned
enum
{
    kHandleType_ActiveEffect = 0xa3
};

// src: PC_PDB_2019 0x140521830
bool Script::ShowVarsFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    char spapyrusVarAndScriptName[512] = { 0 };
    bool bParsed = Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                                           apScript, apScriptLocals, spapyrusVarAndScriptName);
    if (!bParsed)
        return false;
    if (apRefObject != nullptr)
    {
        PrintHeader printHeader;
        BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVM);
        MagicEffectPrintHeader printEffectHeader;

        PrintPapyrusValues_lambda_5aba31ef(pvm->GetObjectHandlePolicy().GetHandleForObject(apRefObject->cFormType, apRefObject),
                      pvm, spapyrusVarAndScriptName, printHeader);

        PrintPapyrusObjectsOnAliasToConsole kaliasFunctor;
        kaliasFunctor.spVM.pObject = pvm.pObject;
        if (kaliasFunctor.spVM.pObject != nullptr)
            kaliasFunctor.spVM.pObject->IncRef();
        kaliasFunctor.PapyrusVarAndScriptName = spapyrusVarAndScriptName;
        TESObjectREFR_ForEachAlias(apRefObject, &kaliasFunctor);

        Actor* pActor = apRefObject->cFormType == kFormType_ACHR ? static_cast<Actor*>(apRefObject) : nullptr;
        if (pActor != nullptr)
        {
            PrintPapyrusObjectsOnMagicEffectToConsole kmagicEffectsFunctor;

            kmagicEffectsFunctor.pvm.pObject = pvm.pObject;
            if (kmagicEffectsFunctor.pvm.pObject != nullptr)
                kmagicEffectsFunctor.pvm.pObject->IncRef();
            kmagicEffectsFunctor.sPapyrusVarAndScriptName = spapyrusVarAndScriptName;

            MagicTargetEffectList* pMagicTarget = reinterpret_cast<MagicTargetEffectList*>(
                static_cast<MagicTarget*>(pActor));
            ActiveEffectList* pEffectList = pMagicTarget->GetActiveEffectList();
            if (pEffectList != nullptr)
            {
                ++pEffectList->ucIterating;
                BSTArrayIterator<ActiveEffectPointer> itEffect = 0;
                itEffect = pEffectList->DataA.begin();
                BSTArrayIterator<ActiveEffectPointer> itEnd = pEffectList->DataA.end();
                for (; itEffect != itEnd; ++itEffect)
                {
                    ActiveEffectPointer& rspEffect = *itEffect;
                    if (rspEffect.pPtr != nullptr && rspEffect.pPtr->usUniqueID != 0)
                    {
                        printEffectHeader.arspEffect = &rspEffect;
                        PrintPapyrusValues_lambda_28a33824(kmagicEffectsFunctor.pvm->GetObjectHandlePolicy().GetHandleForObject(
                                          kHandleType_ActiveEffect, rspEffect.pPtr),
                                      kmagicEffectsFunctor.pvm,
                                      kmagicEffectsFunctor.sPapyrusVarAndScriptName, printEffectHeader);
                    }
                }
                --pEffectList->ucIterating;
            }
        }
    }
    return true;
}
