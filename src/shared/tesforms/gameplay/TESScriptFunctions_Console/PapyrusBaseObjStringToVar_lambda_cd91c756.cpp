#include "f4_common.h"
#include "BSScript_IVirtualMachine.h"
#include "ScriptLocals.h"
#include "TESForm.h"
#include "shared/FixedLengthMemoryManagementPol.h"
#include "shared/BSStringT.h"

class BGSBaseAlias;

namespace BSScript
{
    // src: RTTI (0x143815448) and vtable layout (0x142d92298)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 ahHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& aruiTypeID) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 ahHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiTypeID, const void* apObject) const = 0;
    };

    // src: RTTI; slot 1 returns the Papyrus function name.
    class IFunction : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IFunction();
        virtual const BSFixedString& GetName() const = 0;
    };
}

// src: PC_PDB_2019; intrusive smart pointer specialization for BSScript::IFunction.
template <>
class BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSScript::IFunction* pPtr;

    BSScript::IFunction* operator->() const { return pPtr; }
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_ConsoleLog; // src: PC_PDB_2019 ConsoleLog* pinstanceS

// src: PC_PDB_2019 0x14042e5f0


namespace
{
    extern bool CalculateFormFromString(
        const char* const apString, const Script* const apScript,
        const ScriptLocals* const apScriptLocals, TESForm*& arpForm); // src: PC_PDB_2019 0x140533420

    extern bool CalculateAliasFromString(
        const char* const apString, const Script* const apScript,
        const ScriptLocals* const apScriptLocals, BGSBaseAlias*& arpAlias); // src: PC_PDB_2019 0x1405335a0
}

namespace GameScript
{
    // src: PC_PDB_2019 0x14135baf0
    bool CreateVarFromValue(
        unsigned __int64 ahHandle,
        const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspTargetType,
        BSScript::IVirtualMachine& arVM,
        BSScript::Variable& arVar);
}

namespace
{
    // src: reasoned from DispatchPapyrusFunction (0x140533d20) lambda closure (0x140534180)
    struct PapyrusBaseObjErrorFunctor
    {
        const BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& spFunction;
        const unsigned int& uiParamIndex;

        void operator()(const char* apMessage) const
        {
            const BSFixedString& funcName = spFunction->GetName();
            const char* pFuncName = funcName.QString();
            BSTSingletonSDMBase_pinstanceS_ConsoleLog->PrintLine("Function %s parameter %u failed conversion - %s",
                pFuncName, uiParamIndex + 1, apMessage);
        }
    };

    // src: reasoned from form and alias handle resolution in PapyrusBaseObjStringToVar
    static inline bool CalculateBaseObjHandle(
        const char* const apString,
        const Script* const apScript,
        const ScriptLocals* const apScriptLocals,
        const BSScript::IObjectHandlePolicy& arPolicy,
        unsigned __int64& arhHandle)
    {
        arhHandle = arPolicy.EmptyHandle();
        TESForm* pform = nullptr;
        BGSBaseAlias* palias = nullptr;
        if (CalculateFormFromString(apString, apScript, apScriptLocals, pform))
        {
            arhHandle = arPolicy.GetHandleForObject(0, pform);
            return true;
        }
        else if (CalculateAliasFromString(apString, apScript, apScriptLocals, palias))
        {
            arhHandle = arPolicy.GetHandleForObject(0xA0, palias);
            return true;
        }
        return false;
    }
}

// src: PC_PDB_2019 0x140541330
bool PapyrusBaseObjStringToVar(
    const char* const apString,
    const Script* const apScript,
    const ScriptLocals* const apScriptLocals,
    const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspTargetType,
    BSScript::IVirtualMachine& arVM,
    BSScript::Variable& arVar,
    const PapyrusBaseObjErrorFunctor& aErrorFunctor)
{
    unsigned __int64 handle;
    bool bSuccess = false;
    if (CalculateBaseObjHandle(apString, apScript, apScriptLocals, arVM.GetObjectHandlePolicy(), handle))
    {
        bSuccess = GameScript::CreateVarFromValue(handle, aspTargetType, arVM, arVar);
        if (!bSuccess)
        {
            BSStringT<char, 256, FixedLengthMemoryManagementPol> errorBuffer;
            errorBuffer.SPrintF("%s is not the right type", apString);
            aErrorFunctor(errorBuffer.c_str());
        }
    }
    else
    {
        BSStringT<char, 256, FixedLengthMemoryManagementPol> errorBuffer;
        errorBuffer.SPrintF("%s is not a known form or alias", apString);
        aErrorFunctor(errorBuffer.c_str());
    }
    return bSuccess;
}
