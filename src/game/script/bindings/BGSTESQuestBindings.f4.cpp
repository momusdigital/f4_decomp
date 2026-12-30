// Functions of game/script/bindings/BGSTESQuestBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <utility>
#include "shared/VMRefHandle.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "TESForm.h"
#include "shared/TESObjectWEAP.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSListForm.h"
#include "types/BGSCameraShot.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSEncounterZone.h"
#include "types/BGSLocation.h"
#include "types/BGSInstanceNamingRules.h"
#include "types/BGSMessage.h"

// @f4 0x141449550  game/script/bindings/BGSTESQuestBindings.cpp:304
namespace ns_GameScript_latentMem_Quest_SetCurrentStageID {
namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            value.u = abValue;
    }

    TypeInfo varType;
    union
    {
        bool b;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnLatentResult(unsigned int auiStackID, Variable& arResult);
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
};
} // namespace BSScript


// src: PC_PDB_2019 (BSStringT)
template <class T, unsigned int N, class Policy> class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const;

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern const char str_empty[];

template <class T, unsigned int N, class Policy> inline const T* BSStringT<T, N, Policy>::c_str() const
{
    return pString ? pString : str_empty;
}


// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    bool IsStopping() const { return (cQuestFlags & 1) == 0 && iStopStage != -1; }
    bool EnsureQuestStarted(bool& abWillBeStarting, bool abForce);
    bool SetStage(unsigned short ausStage);

    char pad020[0xd4];
    unsigned char cQuestFlags;
    char pad0F5[3];
    int iStopStage;
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::QuestCallbackMgr)
class QuestCallbackMgr
{
public:
    void WaitForQuestStart(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) { WaitForQuestStartImpl(auiQuestID, true, auiStage, auiStackID, apVM); }
    bool WaitForQuestStage(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    void ClearStageWait(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID);

private:
    void WaitForQuestStartImpl(unsigned int auiQuestID, bool abSetStage, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
};
} // namespace GameScript

extern GameScript::QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern const char str_attempting_to_start_event_scoped_quest_o[];
extern const char str_d_is_an_invalid_value_for_a_stage_ignori[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449550
bool latentMem_Quest_SetCurrentStageID(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf, int arg1)
{
    bool bWaiting = false;
    bool willBeStartingQuest = false;
    if (apSelf->IsStopping())
    {
        LogFormError(apSelf, str_attempting_to_start_event_scoped_quest_o, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
    else if ((unsigned int)arg1 <= 0xffff)
    {
        if (apSelf->EnsureQuestStarted(willBeStartingQuest, false))
        {
            unsigned short usStage = (unsigned short)arg1;
            if (willBeStartingQuest)
            {
                bWaiting = true;
                BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->WaitForQuestStart(apSelf->GetFormID(), usStage, auiStackID, apVM);
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->WaitForQuestStage(apSelf->GetFormID(), usStage, auiStackID, apVM);
                bWaiting = apSelf->SetStage(usStage);
                if (!bWaiting)
                    BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->ClearStageWait(apSelf->GetFormID(), usStage, auiStackID);
            }
        }
    }
    else
    {
        BSStringT<char, 1024, FixedLengthMemoryManagementPol> errorBuffer;
        errorBuffer.SPrintF(str_d_is_an_invalid_value_for_a_stage_ignori, arg1);
        LogFormError(apSelf, errorBuffer.c_str(), apVM, auiStackID, BSScript::ErrorLogger::kError);
    }

    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
    {
        BSStringT<char, 1024, FixedLengthMemoryManagementPol> messageBuffer;
        messageBuffer.SPrintF("Stage %d set%s", arg1, willBeStartingQuest ? " (quest will be started first)" : str_empty);
        LogFormError(apSelf, messageBuffer.c_str(), apVM, auiStackID, BSScript::ErrorLogger::kInfo);
    }

    if (!bWaiting)
    {
        BSScript::Variable kResult(BSScript::TypeInfo::kBool);
        kResult.SetBool(false);
        apVM->ReturnLatentResult(auiStackID, kResult);
    }
    return true;
}
} // namespace GameScript
}   // namespace ns_GameScript_latentMem_Quest_SetCurrentStageID

// @f4 0x141449790  game/script/bindings/BGSTESQuestBindings.cpp:365
namespace ns_GameScript_latentMem_Quest_Start {
namespace BSScript
{
// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo(RawType aeType)
    {
        uiData = 0;
        eRawType = aeType;
    }
    RawType GetRawType() const;

    union
    {
        unsigned int eRawType;
        unsigned __int64 uiData;
    };
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    Variable(const TypeInfo& arType) : varType(arType) { value.u = 0; }
    ~Variable() { Cleanup(); }

    void SetBool(bool abValue)
    {
        if (varType.GetRawType() == TypeInfo::kBool)
            value.u = abValue ? 1 : 0;
    }

    TypeInfo varType;
    union
    {
        bool b;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void ReturnLatentResult(unsigned int auiStackID, Variable& arResult);
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
};
} // namespace BSScript


// src: PC_PDB_2019 (BSStringT)
template <class T, unsigned int N, class Policy> class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    int SPrintF(const char* apFormat, ...);
    const T* c_str() const;

    T cBuffer[N];
    T* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

extern const char str_empty[];

template <class T, unsigned int N, class Policy> inline const T* BSStringT<T, N, Policy>::c_str() const
{
    return pString ? pString : str_empty;
}


// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
public:
    bool IsStopping() const { return (cQuestFlags & 1) == 0 && iStopStage != -1; }
    bool HasPendingStop() const { return iStopStage != -1; }
    bool EnsureQuestStarted(bool& abWillBeStarting, bool abForce);
    bool SetStage(unsigned short ausStage);

    char pad020[0xd4];
    unsigned char cQuestFlags;
    char pad0F5[3];
    int iStopStage;
};

namespace GameScript
{
// src: PC_PDB_2019 (GameScript::QuestCallbackMgr)
class QuestCallbackMgr
{
public:
    void WaitForQuestStart(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) { WaitForQuestStartImpl(auiQuestID, true, auiStage, auiStackID, apVM); }
    void WaitForQuestStart(unsigned int auiQuestID, unsigned int auiStackID, BSScript::IVirtualMachine* apVM) { WaitForQuestStartImpl(auiQuestID, false, 0, auiStackID, apVM); }
    bool WaitForQuestStage(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
    void ClearStageWait(unsigned int auiQuestID, unsigned int auiStage, unsigned int auiStackID);

private:
    void WaitForQuestStartImpl(unsigned int auiQuestID, bool abSetStage, unsigned int auiStage, unsigned int auiStackID, BSScript::IVirtualMachine* apVM);
};
} // namespace GameScript

extern GameScript::QuestCallbackMgr* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
extern const char str_attempting_to_start_event_scoped_quest_o[];

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
unsigned int GetQuestFormIDToTrack(const BSScript::IVirtualMachine& arVM);

// src: PC_PDB_2019 0x141449790
bool latentMem_Quest_Start(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, TESQuest* apSelf)
{
    bool bResult = false;
    bool bReturnNow = true;
    bool bwillBeStartingQuest = false;
    if (apSelf->HasPendingStop())
    {
        LogFormError(apSelf, str_attempting_to_start_event_scoped_quest_o, apVM, auiStackID, BSScript::ErrorLogger::kError);
    }
    else if (apSelf->EnsureQuestStarted(bwillBeStartingQuest, false))
    {
        bResult = true;
        if (bwillBeStartingQuest)
        {
            bReturnNow = false;
            BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr->WaitForQuestStart(apSelf->GetFormID(), auiStackID, apVM);
        }
    }

    if (GetQuestFormIDToTrack(*apVM) == apSelf->GetFormID())
        LogFormError(apSelf, "Quest started", apVM, auiStackID, BSScript::ErrorLogger::kInfo);

    if (bReturnNow)
    {
        BSScript::Variable kResult(BSScript::TypeInfo::kBool);
        kResult.SetBool(bResult);
        apVM->ReturnLatentResult(auiStackID, kResult);
    }
    return true;
}
} // namespace GameScript
}   // namespace ns_GameScript_latentMem_Quest_Start

// @f4 0x14144b320  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_ctor {
// src: PC_PDB_2019 0x14144b320

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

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

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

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
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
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
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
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

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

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

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        (&kRetType)[0] = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<TESQuest, BGSBaseAlias*, unsigned int>::NativeFunction1(
    const char*,
    const char*,
    BGSBaseAlias* (*)(IVirtualMachine*, uint32_t, TESQuest*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_TESQuest_BGSBaseAlias_unsigned_int_ctor

// @f4 0x14144b610  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ctor {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_14144b610
{
	int m_savedState;

	ScriptStateScope_14144b610()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_14144b610
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_14144b610() {}
	explicit ScriptTypeInfo_14144b610(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_14144b610 BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ObjectTypeInfo
{
	virtual ~ObjectTypeInfo();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_14144b610
{
	ObjectTypeInfo* m_object;

	ScriptObjectTypePtr_14144b610() : m_object(0) {}
	~ScriptObjectTypePtr_14144b610()
	{
		ObjectTypeInfo* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct IVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_14144b610& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_14144b610
{
	void* m_name;
	ScriptTypeInfo_14144b610 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_14144b610
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_14144b610 m_returnType;
	ScriptParameter_14144b610* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_14144b610* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* BSScript_NativeFunction1_TESQuest_bool_TESGlobal_vftable;

static ScriptTypeInfo_14144b610 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_14144b610(a_rawType + 10) : ScriptTypeInfo_14144b610(a_rawType);
}

static ScriptTypeInfo_14144b610 ObjectParameterType(IVirtualMachine* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_14144b610 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&objectType, false) : ScriptTypeInfo_14144b610(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VTESQuest@@_NPEAVTESGlobal@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0xb.
struct ScriptNativeFunction1_14144b610 : ScriptNativeFunctionBase_14144b610
{
	void* m_callback;

	ScriptNativeFunction1_14144b610* BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ctor(const char* a_name, const char* a_objectName, void* a_callback, IVirtualMachine** a_vm);
};

ScriptNativeFunction1_14144b610* ScriptNativeFunction1_14144b610::BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ctor(const char* asName, const char* asObjName, void* apStub, IVirtualMachine** apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &BSScript_NativeFunction1_TESQuest_bool_TESGlobal_vftable;
	ScriptStateScope_14144b610 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0xb);
	stateScope.Restore();
	return this;
}
}   // namespace ns_BSScript_NativeFunction1_TESQuest_bool_TESGlobal_ctor

// @f4 0x14144be70  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings {
// src: PC_PDB_2019 0x14144be70


template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<TESQuest, unsigned int>::StubHandler<unsigned int, false, NativeFunction0<TESQuest, unsigned int>::DummyStruct>::CallStub(Variable&, unsigned int (*)(IVirtualMachine*, unsigned int, TESQuest*), Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_TESQuest_0_BGSTESQuestBindings

// @f4 0x14144bf30  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBaseAlias {
// The object the native function is bound to.
struct Self_14144bf30;
// The object the native function returns.
struct Return_14144bf30;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_14144bf30;
struct VirtualMachine_14144bf30;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable and virtual machine interface types; only named here.
struct Variable;
struct IVirtualMachine;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word.
struct TypeInfo_14144bf30
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_14144bf30
{
	~Variable_14144bf30() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_14144bf30& operator=(Variable_14144bf30&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_14144bf30 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_TESQuest_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Builds the script variable for a native object, bound through the virtual machine.
Variable BSScript_Internal_CreateVarFromValue_BGSBaseAlias(const void* form, IVirtualMachine* vm);

// The same builder as this function sees it: the script variable is written to apResult.
typedef void* (*CreateVariable_14144bf30)(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSBaseAlias(Variable_14144bf30& arSelf,
	Return_14144bf30* (*apStub)(IVirtualMachine_14144bf30*, unsigned int, Self_14144bf30*, unsigned int), unsigned int p1,
	VirtualMachine_14144bf30* apVM, unsigned int auiStackID, Variable_14144bf30& arRetValue)
{
	Self_14144bf30* pSelf = reinterpret_cast<Self_14144bf30*>(BSScript_TypeTraits_TESQuest_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_14144bf30 kResult;
		reinterpret_cast<CreateVariable_14144bf30>(&BSScript_Internal_CreateVarFromValue_BGSBaseAlias)(&kResult, apStub(reinterpret_cast<IVirtualMachine_14144bf30*>(apVM), auiStackID, pSelf, p1), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSBaseAlias

// @f4 0x14144c460  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_int {
// src: PC_PDB_2019 0x14144c460



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<TESQuest, bool, int>::StubHandler<bool, int, false, NativeFunction1<TESQuest, bool, int>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, TESQuest*, int), int, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_int

// @f4 0x14144c530  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings_2 {
// src: PC_PDB_2019 0x14144c530



template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESFaction_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_IngredientItem_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESGlobal_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESNPC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_TESWeather_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESForm_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_Actor_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_TESNPC_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESNPC_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_TESFaction_ExtractFromVariable(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_TESFaction_BGSTESObjectREFRBindings(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_SpellItem_ExtractFromVariable_BGSActorBindings_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_BGSSoundDescriptorForm_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_IngredientItem_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_TESGlobal_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_TESObjectMISC_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_TESWeather_ExtractFromVariable(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<TESQuest, bool, unsigned int>::StubHandler<bool, unsigned int, false, NativeFunction1<TESQuest, bool, unsigned int>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, TESQuest*, unsigned int), unsigned int, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_TESQuest_bool_0_BGSTESQuestBindings_2
