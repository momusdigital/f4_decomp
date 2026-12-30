#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSScript_IVirtualMachine.h"
#include "ScriptLocals.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

class LogError;

template <class T, template<class> class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer() { Release(pPtr); }
    operator bool() const { return pPtr != 0; }
    BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        T* pObject = other.pPtr;
        if (pObject != pPtr) {
            T* pOld = pPtr;
            pPtr = pObject;
            if (pPtr)
                pPtr->IncRefCount();
            Release(pOld);
        }
        return *this;
    }
private:
    static void Release(T* pObject) {
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
};

typedef BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> TypeInfoPtr;

namespace BSScript {
    class ObjectTypeInfo : public BSIntrusiveRefCounted {
    public:
        virtual ~ObjectTypeInfo();
        BSFixedString sName;
        TypeInfoPtr pParentTypeInfo;

        void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    };

    class Variable {
    public:
        TypeInfo VarType;
        unsigned __int64 uiValue;
        ~Variable() { Cleanup(); }
    private:
        void Cleanup();
    };
}

using BSScript::IVirtualMachine;
using BSScript::Variable;
using BSScript::TypeInfo;

// The three converters and the logger take the same closure by const reference.
extern bool PapyrusAliasStringToVar_lambda_cd91c756(const char*, const Script*, const ScriptLocals*, const TypeInfoPtr&, IVirtualMachine&, Variable&, const LogError&);
extern bool PapyrusFormStringToVar_lambda_cd91c756(const char*, const Script*, const ScriptLocals*, const TypeInfoPtr&, IVirtualMachine&, Variable&, const LogError&);
extern bool PapyrusBaseObjStringToVar_lambda_cd91c756(const char*, const Script*, const ScriptLocals*, const TypeInfoPtr&, IVirtualMachine&, Variable&, const LogError&);
// The log call receives the closure address followed by the message.
extern void TESScriptFunctions_Console_lambda_cd91c756_operator_call(const LogError&, const char*);
// The constructor returns the address of the type it initializes.
extern TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* apOut, const TypeInfoPtr& aspTargetType, bool abFlag);   // BSScript::TypeInfo::TypeInfo
extern BSFixedString sBaseObjectNameC_TESScriptFunctions_Console;
// The function-local static BSFixedString "none", its guard and its atexit stub, written out by address.
extern unsigned int anonymous_namespace_PapyrusObjectStringToVar_local_static_guard;
extern BSFixedString anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC;
extern void atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC();

// The last parameter is the same error callback passed to all three converters.
// src: PC_PDB_2019 0x1405416b0
bool PapyrusObjectStringToVar(const BSFixedString& aString, const Script* const apScript,
                              const ScriptLocals* const apScriptLocals, const TypeInfoPtr& aspTargetType,
                              IVirtualMachine& arVM, Variable& arVar, const LogError& aErrorFunctor)
{
    if (!(anonymous_namespace_PapyrusObjectStringToVar_local_static_guard & 1)) {
        anonymous_namespace_PapyrusObjectStringToVar_local_static_guard |= 1;
        new (&anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC) BSFixedString("none");
        atexit(atexit_anonymous_namespace_PapyrusObjectStringToVar_sNoneValueC);
    }

    bool converted = true;
    if (aString.QLength() && aString.pData != anonymous_namespace_PapyrusObjectStringToVar_lambda_cd91c756_sNoneValueC.pData) {
        int kind = aspTargetType.pPtr->sName.pData == sBaseObjectNameC_TESScriptFunctions_Console.pData;
        if (!kind) {
            TypeInfoPtr spaliasType;
            arVM.GetScriptObjectType(0xa0, spaliasType);
            TypeInfoPtr spformType;
            arVM.GetScriptObjectType(0, spformType);
            TypeInfoPtr pCur(aspTargetType);
            while (!kind && pCur) {
                if (pCur.pPtr == spaliasType.pPtr) {
                    kind = 3;
                } else if (pCur.pPtr == spformType.pPtr) {
                    kind = 2;
                } else {
                    pCur = pCur.pPtr->pParentTypeInfo;
                }
            }
        }
        switch (kind) {
        case 1: {
            const char* name = aString.QString();
            converted = PapyrusBaseObjStringToVar_lambda_cd91c756(name, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        }
        case 2: {
            const char* name = aString.QString();
            converted = PapyrusFormStringToVar_lambda_cd91c756(name, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        }
        case 3: {
            const char* name = aString.QString();
            converted = PapyrusAliasStringToVar_lambda_cd91c756(name, apScript, apScriptLocals, aspTargetType, arVM, arVar, aErrorFunctor);
            break;
        }
        default:
            TESScriptFunctions_Console_lambda_cd91c756_operator_call(aErrorFunctor, "unsupported object type");
            converted = false;
            break;
        }
    } else {
        TypeInfo tmp;
        TypeInfo* pNew = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, aspTargetType, false);
        Variable old;
        unsigned __int64 oldType = arVar.VarType.uData;
        unsigned __int64 newType = pNew->uData;
        unsigned __int64 oldValue = arVar.uiValue;
        arVar.VarType.uData = newType;
        old.VarType.uData = oldType;
        old.uiValue = oldValue;
        arVar.uiValue = 0;
    }
    return converted;
}
