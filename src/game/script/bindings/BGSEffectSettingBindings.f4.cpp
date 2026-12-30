// Functions of game/script/bindings/BGSEffectSettingBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"
#include "shared/EffectSetting.h"

// @f4 0x1413bece0  game/script/bindings/BGSEffectSettingBindings.cpp:27
namespace ns_GameScript_latentMem_MagicEffect_GetAssociatedSkill {
extern const char str_empty[];

class BSFixedString
{
public:
    BSFixedString(const char* str);
    ~BSFixedString();

    const char* data;
};

namespace BSScript
{
    struct TypeInfo
    {
        union
        {
            uint64_t raw;
            uint32_t type;
        };

        TypeInfo(uint32_t t)
        {
            raw = 0;
            type = t;
        }
    };

    class Variable
    {
    public:
        TypeInfo type;
        uint64_t value;

        Variable(TypeInfo t) : type(t), value(0) {}
        ~Variable() { Cleanup(); }

        void FromString(const BSFixedString& str);

    private:
        void Cleanup();
    };

    class IVirtualMachine
    {
    public:
        virtual void v0();
        virtual void GetFormComponentType();
        virtual void InitializeDataComponent();
        virtual void ClearDataComponent();
        virtual void InitComponent();
        virtual void v5();
        virtual void v6();
        virtual void InitializeData();
        virtual void ClearData();
        virtual void Load();
        virtual void LoadPartial();
        virtual void LoadEdit();
        virtual void CreateDuplicateForm();
        virtual void AddChange();
        virtual void RemoveChange();
        virtual void FindInFileFast();
        virtual void CheckSaveGame();
        virtual void SaveGame();
        virtual void LoadGame();
        virtual void InitLoadGame();
        virtual void FinishLoadGame();
        virtual void Revert();
        virtual void InitItemImpl();
        virtual void GetRevertFile();
        virtual void GetDescriptionOwnerFile();
        virtual void GetSavedFormType();
        virtual void GetFormDetailedString();
        virtual void GetKnown();
        virtual void GetRandomAnim();
        virtual void GetPlayable();
        virtual void IsHeadingMarker();
        virtual void IsHeadtrackMarker();
        virtual void GetDangerous();
        virtual void QHasCurrents();
        virtual void GetObstacle();
        virtual void QIsLODLandObject();
        virtual void GetOnLocalMap();
        virtual void GetMustUpdate();
        virtual void SetOnLocalMap();
        virtual void GetIgnoredBySandbox();
        virtual void SetDelete();
        virtual void SetAltered();
        virtual void SaveObjectBound();
        virtual void LoadObjectBound();
        virtual void SavePreviewTransform();
        virtual void LoadPreviewTransform();
        virtual void IsBoundObject();
        virtual void IsObject();
        virtual void IsMagicItem();
        virtual void ReturnFromLatent(unsigned int stackID, const Variable& value); // +0x188
    };
}

class ActorValueInfo
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetFormEditorID() const; // +0x1d0
};

class EffectSetting
{
public:
    uint8_t unk00[0x80];
    ActorValueInfo* associatedSkill; // 0x80
};

bool GameScript_latentMem_MagicEffect_GetAssociatedSkill(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, EffectSetting* apSelf)
{
    const char* skillName = apSelf->associatedSkill ? apSelf->associatedSkill->GetFormEditorID() : str_empty;
    BSFixedString name(skillName);
    BSScript::Variable result(BSScript::TypeInfo(2));
    result.FromString(name);
    apVM->ReturnFromLatent(auiStackID, result);
    return true;
}
}   // namespace ns_GameScript_latentMem_MagicEffect_GetAssociatedSkill

// @f4 0x1413bedb0  game/script/bindings/BGSEffectSettingBindings.cpp:45
namespace ns_GameScript_BindEffectSettingToScript {
extern char MemoryManager_Instance_cbuffer[];            // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;      // its init fence

// src: PC_PDB_2019 (MemoryManager::Allocate, MemoryManager::UpdateInitState)
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned) throw();

    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};


struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();

    static void* operator new(size_t auiSize) throw() { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot0A();
    virtual void VSlot0B();
    virtual void VSlot0C();
    virtual void VSlot0D();
    virtual void VSlot0E();
    virtual void VSlot0F();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot1A();
    virtual void BindNativeMethod(IFunction* apFunction) = 0;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

template <class T>
struct GetRawType;

template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT>
class NativeFunction0 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType);

    NativeFunction0(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 0)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
    }

    virtual ~NativeFunction0();

protected:
    StubType pStub;
};

// src: RTTI (NativeLatentFunction0<Base, Result>: a NativeFunction0 whose stub returns bool; the result comes later)
template <class BaseT, class ResultT>
class NativeLatentFunction0 : public NativeFunction0<BaseT, bool> {
public:
    NativeLatentFunction0(
        const char* asName,
        const char* asObjName,
        typename NativeFunction0<BaseT, bool>::StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NativeFunction0<BaseT, bool>(asName, asObjName, apStub, apVM)
    {
        TypeInfo* pRetType = &this->kRetType;
        *pRetType = GetRawType<ResultT>::Get(apVM);
        this->bLatent = true;
    }

    virtual ~NativeLatentFunction0();
};

} // namespace BSScript

bool GameScript_latentMem_MagicEffect_GetAssociatedSkill(BSScript::IVirtualMachine* apVM, uint32_t auiStackID, EffectSetting* apEffect);   // MagicEffect.GetAssociatedSkill

namespace GameScript {

// src: PC_PDB_2019 0x1413bedb0
void BindEffectSettingToScript(const BSTSmartPointer<BSScript::IVirtualMachine>& apVM)
{
    BSAutoMemContext kMemCtx(0x17);
    apVM->BindNativeMethod(new BSScript::NativeLatentFunction0<EffectSetting, const BSFixedString&>(
        "GetAssociatedSkill", "MagicEffect", GameScript_latentMem_MagicEffect_GetAssociatedSkill, apVM));
}

} // namespace GameScript
}   // namespace ns_GameScript_BindEffectSettingToScript
