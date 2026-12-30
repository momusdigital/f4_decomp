// src: PC_PDB_2019 0x1404da9a0
#include "f4_common.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScript_IVirtualMachine.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include <new>

class TESObjectREFR;
class TESQuest;

namespace BSScript { class ObjectTypeInfo; }
inline bool RelDec(BSScript::ObjectTypeInfo* p);
inline bool RelDec(BSScript::IVirtualMachine* p);
template<class T> struct BSTSmartPointerIntrusiveRefCount
{
};

template<class T, template<class> class TPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(0) { if (apPtr) { pPtr = apPtr; _InterlockedIncrement((long*)&pPtr->uiRefCount); } }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount); }
    ~BSTSmartPointer() { T* p = pPtr; if (p && RelDec(p)) delete p; }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = arOther.pPtr;
            if (pPtr) _InterlockedIncrement((long*)&pPtr->uiRefCount);
            if (pOld && RelDec(pOld)) delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int, unsigned __int64) const = 0;
        virtual bool GetHandleIsValid(unsigned __int64) const = 0;
        virtual unsigned __int64 GetHandle(unsigned int, unsigned int) const = 0;
        virtual unsigned __int64 GetInvalidHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int, const void*) const = 0;   // unused here
        virtual bool HasParent(unsigned __int64) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned int, const void*) = 0;   // +0x38
    };

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        unsigned int uiRefCount;   // 0x8
        BSFixedString sName;   // 0x10
        BSTSmartPointer<ObjectTypeInfo, ::BSTSmartPointerIntrusiveRefCount> spParentTypeInfo;   // 0x18
    };

    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();
        static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }
    };
}

inline bool RelDec(BSScript::ObjectTypeInfo* p) { return _InterlockedDecrement((long*)&p->uiRefCount) == 0; }
inline bool RelDec(BSScript::IVirtualMachine* p) { return _InterlockedDecrement((long*)&p->uiRefCount) == 0; }

template<>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { BSScript::Object* p = pPtr; if (p && p->DecRef() == 0) delete p; }
    operator bool() const { return pPtr != 0; }

    BSScript::Object* pPtr;
};

typedef BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> ObjectTypeInfoPtr;
typedef BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> VMPtr;

class GameVM
{
public:
    VMPtr& GetVM() { return spVM; }

    unsigned char unk00[0xb0];
    VMPtr spVM;   // 0xb0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

extern BSFixedString sObjRefTypeC;   // "ObjectReference"
extern BSFixedString sRefAliasTypeC;   // "ReferenceAlias"
extern unsigned int S20_TESConditionFunctions;
extern void* FindAliasWithScript_vftable;   // FindAliasWithScript vtable
void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC();
void atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC();

class IAliasFunctor;

bool FindAndConvertPapyrusVariableValue(unsigned __int64 aHandle, const ObjectTypeInfoPtr& aspType, const BSFixedString& asVarName,
                   BSScript::IVirtualMachine& arVM, float& arfValue);
void TESObjectREFR_ForEachAlias(TESObjectREFR* apRef, IAliasFunctor* apFunctor);

struct FindAliasWithScript
{
    FindAliasWithScript(const TESQuest* apQuest, const ObjectTypeInfoPtr& aspType, const BSFixedString& asVarName,
                        BSScript::IVirtualMachine& arVM)
        : pVtable(&FindAliasWithScript_vftable), pQuest(apQuest), spType(aspType), sVarName(asVarName), spVM(&arVM), fValue(0.0f), bFound(false)
    {
    }

    void* pVtable;   // 0x0
    const TESQuest* pQuest;   // 0x8
    ObjectTypeInfoPtr spType;   // 0x10
    BSFixedString sVarName;   // 0x18
    VMPtr spVM;   // 0x20
    float fValue;   // 0x28
    bool bFound;   // 0x2c
};

static __forceinline bool IsA(const ObjectTypeInfoPtr& aspType, const BSFixedString& asName)
{
    bool bResult = false;
    ObjectTypeInfoPtr spWalk(aspType);
    do
    {
        if (!spWalk)
            break;
        bResult = spWalk->sName.pData == asName.pData;
        spWalk = spWalk->spParentTypeInfo;
    } while (!bResult);
    return bResult;
}

bool FindPapyrusObjectOnRef(TESObjectREFR* apRef, const TESQuest* apScopeQuest, const BSFixedString& asScriptName,
                   const BSFixedString& asVarName, float& arfFoundValue)
{
    VMPtr spVM(BSTSingletonSDMBase_pinstanceS_GameVM->GetVM().pPtr);
    ObjectTypeInfoPtr pobjType;
    bool bResult = false;
    arfFoundValue = 0.0f;
    if (spVM->GetScriptObjectType(asScriptName, pobjType) && pobjType)
    {
        if (!(S20_TESConditionFunctions & 1))
        {
            S20_TESConditionFunctions |= 1;
            new (&sObjRefTypeC) BSFixedString("ObjectReference");
            atexit(atexit_anonymous_namespace_FindPapyrusObjectOnRef_sObjRefTypeC);
        }
        if (!(S20_TESConditionFunctions & 2))
        {
            S20_TESConditionFunctions |= 2;
            new (&sRefAliasTypeC) BSFixedString("ReferenceAlias");
            atexit(atexit_anonymous_namespace_FindPapyrusObjectOnRef_sRefAliasTypeC);
        }
        if (IsA(pobjType, sObjRefTypeC))
        {
            unsigned __int64 uiHandle = spVM->GetObjectHandlePolicy().GetParentHandle(0x40, apRef);
            if (asVarName.QLength())
            {
                bResult = FindAndConvertPapyrusVariableValue(uiHandle, pobjType, asVarName, *spVM, arfFoundValue);
            }
            else
            {
                BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pobj;
                const char* pName = asScriptName.QString();
                bResult = spVM->FindBoundObject(uiHandle, pName, true, pobj, false) && pobj;
            }
        }
        else if (IsA(pobjType, sRefAliasTypeC) && apScopeQuest)
        {
            FindAliasWithScript kfunctor(apScopeQuest, pobjType, asVarName, *spVM);
            TESObjectREFR_ForEachAlias(apRef, (IAliasFunctor*)&kfunctor);
            arfFoundValue = kfunctor.fValue;
            bResult = kfunctor.bFound;
        }
    }
    return bResult;
}
