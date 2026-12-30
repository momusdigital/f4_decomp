// Functions of game/script/BGSGameScriptInventoryObj in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <new>
#include "Setting.h"
#include "shared/VarType.h"

// @f4 0x1412c65e0  game/script/BGSGameScriptInventoryObj.cpp:85
namespace ns_GameScript_CreateVarFromValue_FormOrInventoryObj {
struct ObjectTypeInfo { virtual void DeleteThis(uint32_t flags); long refCount; };
struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->DeleteThis(1);
    }
};
struct Variable { VarType type; uint64_t value; };
struct TESForm {
    virtual void v0(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v5(); virtual void v6(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v50();
    virtual TESForm* GetContainer();
    uint8_t pad08[0x0c];
    uint32_t iFormID;
};
struct FormOrInventoryObj {
    TESForm* pForm;
    uint16_t uiUniqueId;
    TESForm* GetContainer() const { return (uiUniqueId != 0) ? pForm->GetContainer() : 0; }
};
struct IVirtualMachine {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
};
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
Variable* BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj(Variable* out, TESForm* form, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
void* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t uniqueId, uint32_t formId);
const char* BSFixedString_QString(void* p);
void GameScript_BindCObject_FormOrInventoryObj(void** objPtr, const FormOrInventoryObj* obj, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}
static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}
struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};
static inline void InitType(VarType* t) { t->raw64 = 0; t->raw = 0; }
static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old; old.type = v->type; v->type = t; old.value = v->value; v->value = 0; BSScript_Variable_Cleanup(&old);
}
static inline void MoveAssignVar(Variable* dst, Variable* src) {
    VarType t = dst->type;
    VarType st = src->type;
    src->type = t;
    uint64_t sv = src->value;
    dst->type = st;
    uint64_t dv = dst->value;
    src->value = dv;
    dst->value = sv;
}

// Creates a BSScript Variable from a FormOrInventoryObj.
// src: PC_PDB_2019 0x1412c65e0
Variable* CreateVarFromValue(Variable* out, const FormOrInventoryObj& obj, IVirtualMachine& arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj.uiUniqueId == 0 && obj.pForm) {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj(&tmp, obj.pForm, &arVM);
        MoveAssignVar(out, &tmp);
        BSScript_Variable_Cleanup(&tmp);
    } else if (obj.GetContainer() != 0 && obj.uiUniqueId != 0) {
        VarType vt;
        {
            TypePtr tp; VarType tmp; VarType def; VarType* p;
            if (arVM.ResolveType(0, &tp.ptr)) p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            else { def.raw64 = 0; def.raw = 1; p = &def; }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = GameScript_HandlePolicy_GetHandleForInventoryID(obj.uiUniqueId, obj.GetContainer()->iFormID);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM.FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM.CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                GameScript_BindCObject_FormOrInventoryObj(&objPtr.ptr, &obj, &arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_GameScript_CreateVarFromValue_FormOrInventoryObj

// @f4 0x1412c6850  game/script/BGSGameScriptInventoryObj.cpp:121
namespace ns_GameScript_CreateVarFromValue_RefrOrInventoryObj {
struct ObjectTypeInfo { virtual void DeleteThis(uint32_t flags); long refCount; };
struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->DeleteThis(1);
    }
};
struct Variable { VarType type; uint64_t value; };
struct Form { uint8_t pad00[0x14]; uint32_t formId; };
struct RefrOrInventoryObj { void* pRefr; Form* pContainer; uint16_t uiUniqueId; };
struct IVirtualMachine {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
};
extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
Variable* BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj(Variable* out, void* refr, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
void* GameScript_HandlePolicy_GetHandleForInventoryID(uint16_t uniqueId, uint32_t formId);
const char* BSFixedString_QString(void* p);
void GameScript_BindCObject_RefrOrInventoryObj(void** objPtr, const RefrOrInventoryObj* obj, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}
static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}
struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};
static inline void InitType(VarType* t) { t->raw64 = 0; t->raw = 0; }
static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old; old.type = v->type; v->type = t; old.value = v->value; v->value = 0; BSScript_Variable_Cleanup(&old);
}
static inline void MoveAssignVar(Variable* dst, Variable* src) {
    VarType t = dst->type;
    VarType st = src->type;
    src->type = t;
    uint64_t sv = src->value;
    dst->type = st;
    uint64_t dv = dst->value;
    src->value = dv;
    dst->value = sv;
}

// Creates a BSScript Variable from a RefrOrInventoryObj.
// src: PC_PDB_2019 0x1412c6850
Variable* CreateVarFromValue(Variable* out, const RefrOrInventoryObj& obj, IVirtualMachine& arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj.pRefr) {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj(&tmp, obj.pRefr, &arVM);
        MoveAssignVar(out, &tmp);
        BSScript_Variable_Cleanup(&tmp);
    } else if (obj.pContainer && obj.uiUniqueId != 0) {
        VarType vt;
        {
            TypePtr tp; VarType tmp; VarType def; VarType* p;
            if (arVM.ResolveType(0x40, &tp.ptr)) p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            else { def.raw64 = 0; def.raw = 1; p = &def; }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = GameScript_HandlePolicy_GetHandleForInventoryID(obj.uiUniqueId, obj.pContainer->formId);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM.FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM.CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                GameScript_BindCObject_RefrOrInventoryObj(&objPtr.ptr, &obj, &arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_GameScript_CreateVarFromValue_RefrOrInventoryObj

// @f4 0x1412c6aa0  game/script/BGSGameScriptInventoryObj.cpp:156
namespace ns_GameScript_BindCObject_FormOrInventoryObj {
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(0)
    {
        T* pObject = aOther.pPtr;
        if (pObject)
        {
            pPtr = pObject;
            _InterlockedIncrement(&pObject->uiRefCount);
        }
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


class TESFileArray;
class TESForm
{
public:
    // unidentified TESForm virtuals; only the slot index matters here
    virtual void UnknownVirtual00();
    virtual void UnknownVirtual01();
    virtual void UnknownVirtual02();
    virtual void UnknownVirtual03();
    virtual void UnknownVirtual04();
    virtual void UnknownVirtual05();
    virtual void UnknownVirtual06();
    virtual void UnknownVirtual07();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual09();
    virtual void UnknownVirtual0A();
    virtual void UnknownVirtual0B();
    virtual void UnknownVirtual0C();
    virtual void UnknownVirtual0D();
    virtual void UnknownVirtual0E();
    virtual void UnknownVirtual0F();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual11();
    virtual void UnknownVirtual12();
    virtual void UnknownVirtual13();
    virtual void UnknownVirtual14();
    virtual void UnknownVirtual15();
    virtual void UnknownVirtual16();
    virtual void UnknownVirtual17();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual19();
    virtual void UnknownVirtual1A();
    virtual void UnknownVirtual1B();
    virtual void UnknownVirtual1C();
    virtual void UnknownVirtual1D();
    virtual void UnknownVirtual1E();
    virtual void UnknownVirtual1F();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual21();
    virtual void UnknownVirtual22();
    virtual void UnknownVirtual23();
    virtual void UnknownVirtual24();
    virtual void UnknownVirtual25();
    virtual void UnknownVirtual26();
    virtual void UnknownVirtual27();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual29();
    virtual void UnknownVirtual2A();
    virtual void UnknownVirtual2B();
    virtual void UnknownVirtual2C();
    virtual void UnknownVirtual2D();
    virtual void UnknownVirtual2E();
    virtual void UnknownVirtual2F();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual31();
    // name unknown: the form as a reference, or null when it is not one (TESObjectREFR returns itself)
    virtual TESObjectREFR* UnknownVirtual32();
    virtual const TESObjectREFR* UnknownVirtual32() const;

    TESFileArray* pSourceFiles;          // meaning unknown here
    unsigned int iFormFlags;
    unsigned int iFormID;
};

namespace BSScript
{
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        BSFixedString sName;
    };

    class Object
    {
    public:
        unsigned int uiFlags;    // bConstructed, bInitialized, bValid, uiRemainingPropsToInit (bit fields)
        BSTSmartPointer<ObjectTypeInfo> pType;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 auiHandle) const;
        virtual void UnknownVirtual10();   // slots 2-5: not used here
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        // name unknown: the handle value that refers to no object
        virtual unsigned __int64 UnknownVirtual30() const;
    };

    class ObjectBindPolicy
    {
    public:
        void BindObject(const BSTSmartPointer<Object>& apObject, unsigned __int64 auiHandle);
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void UnknownVirtual08();   // slots 1-11: not used here
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual void UnknownVirtual38();
        virtual void UnknownVirtual40();
        virtual void UnknownVirtual48();
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        // name unknown: looks the script type name up in the type-id table
        virtual bool UnknownVirtual60(const BSFixedString& asTypeName, unsigned int& auiTypeID) = 0;
        virtual void UnknownVirtual68();   // slots 13-52: not used here
        virtual void UnknownVirtual70();
        virtual void UnknownVirtual78();
        virtual void UnknownVirtual80();
        virtual void UnknownVirtual88();
        virtual void UnknownVirtual90();
        virtual void UnknownVirtual98();
        virtual void UnknownVirtualA0();
        virtual void UnknownVirtualA8();
        virtual void UnknownVirtualB0();
        virtual void UnknownVirtualB8();
        virtual void UnknownVirtualC0();
        virtual void UnknownVirtualC8();
        virtual void UnknownVirtualD0();
        virtual void UnknownVirtualD8();
        virtual void UnknownVirtualE0();
        virtual void UnknownVirtualE8();
        virtual void UnknownVirtualF0();
        virtual void UnknownVirtualF8();
        virtual void UnknownVirtual100();
        virtual void UnknownVirtual108();
        virtual void UnknownVirtual110();
        virtual void UnknownVirtual118();
        virtual void UnknownVirtual120();
        virtual void UnknownVirtual128();
        virtual void UnknownVirtual130();
        virtual void UnknownVirtual138();
        virtual void UnknownVirtual140();
        virtual void UnknownVirtual148();
        virtual void UnknownVirtual150();
        virtual void UnknownVirtual158();
        virtual void UnknownVirtual160();
        virtual void UnknownVirtual168();
        virtual void UnknownVirtual170();
        virtual void UnknownVirtual178();
        virtual void UnknownVirtual180();
        virtual void UnknownVirtual188();
        virtual void UnknownVirtual190();
        virtual void UnknownVirtual198();
        virtual void UnknownVirtual1A0();
        // name unknown: the policy that binds script objects to game objects
        virtual ObjectBindPolicy& UnknownVirtual1A8() = 0;
    };
}

namespace GameScript
{
    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    };

    class FormOrInventoryObj
    {
    public:
        TESForm* pFormOrContainer;
        unsigned short usUniqueID;
    };

    void BindCObject(const BSTSmartPointer<BSScript::Object>& apScriptObj, const FormOrInventoryObj& aCObj,
                     BSScript::IVirtualMachine& arVM);
}

class GameVM
{
public:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18;   // bases: not used here
    unsigned __int64 uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38;
    unsigned __int64 uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;
    unsigned __int64 uiUnknown60, uiUnknown68, uiUnknown70, uiUnknown78;
    unsigned __int64 uiUnknown80, uiUnknown88, uiUnknown90, uiUnknown98;
    unsigned __int64 uiUnknownA0, uiUnknownA8;
    BSTSmartPointer<BSScript::IVirtualMachine> pImpl;   // +0xB0
    void* pSaveLoadInterface;                          // +0xB8
    void* pDebugInterface;                             // +0xC0
    unsigned __int64 uiUnknownC8, uiUnknownD0, uiUnknownD8;      // kMemoryPagePolicy: not used here
    unsigned __int64 uiUnknownE0, uiUnknownE8, uiUnknownF0;
    unsigned __int64 uiUnknownF8, uiUnknown100, uiUnknown108;    // kScriptLoader: not used here
    unsigned __int64 uiUnknown110, uiUnknown118, uiUnknown120, uiUnknown128;
    unsigned __int64 uiUnknown130, uiUnknown138, uiUnknown140, uiUnknown148;   // kLogger: not used here
    unsigned __int64 uiUnknown150, uiUnknown158, uiUnknown160, uiUnknown168;
    unsigned __int64 uiUnknown170, uiUnknown178, uiUnknown180, uiUnknown188;
    unsigned __int64 uiUnknown190, uiUnknown198, uiUnknown1A0, uiUnknown1A8;
    unsigned __int64 uiUnknown1B0, uiUnknown1B8, uiUnknown1C0, uiUnknown1C8;
    unsigned __int64 uiUnknown1D0, uiUnknown1D8;
    GameScript::HandlePolicy kHandlePolicy;            // +0x1E0
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;                          // the GameVM singleton
extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;   // handle policy for plain forms (meaning guessed)

// BSScript::Internal::BindCObject<TESForm>
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj(const BSTSmartPointer<BSScript::Object>& apScriptObj, TESForm* apObj,
                   BSScript::IObjectHandlePolicy& arHandlePolicy, BSScript::IVirtualMachine& arVM);
// GameScript::HandlePolicy::GetHandleForActiveEffectID
unsigned __int64 GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short ausUniqueID, unsigned int auiContainerFormID);

// src: PC_PDB_2019 0x1412c6aa0
// Binds a script object to a plain form, or to an inventory item by its container and unique id.
void GameScript::BindCObject(const BSTSmartPointer<BSScript::Object>& apScriptObj, const FormOrInventoryObj& aCObj,
                             BSScript::IVirtualMachine& arVM)
{
    if (!aCObj.usUniqueID && aCObj.pFormOrContainer)
    {
        BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj(apScriptObj, aCObj.pFormOrContainer, *BSScript_Object_pHandlePolicy, arVM);
    }
    else if ((aCObj.usUniqueID ? aCObj.pFormOrContainer->UnknownVirtual32() : 0) && aCObj.usUniqueID)
    {
        unsigned int uitargetTypeID = 0;
        BSTSmartPointer<BSScript::ObjectTypeInfo> spType(apScriptObj->pType);
        if (arVM.UnknownVirtual60(spType->sName, uitargetTypeID))
        {
            HandlePolicy& rHandlePolicy = BSTSingletonSDMBase_pinstanceS_GameVM->kHandlePolicy;
            unsigned __int64 uiHandle = GameScript_HandlePolicy_GetHandleForInventoryID(aCObj.usUniqueID,
                (aCObj.usUniqueID ? aCObj.pFormOrContainer->UnknownVirtual32() : 0)->iFormID);
            if (rHandlePolicy.HandleIsType(uitargetTypeID, uiHandle) || uiHandle == rHandlePolicy.UnknownVirtual30())
                arVM.UnknownVirtual1A8().BindObject(apScriptObj, uiHandle);
        }
    }
}
}   // namespace ns_GameScript_BindCObject_FormOrInventoryObj

// @f4 0x1412c6c00  game/script/BGSGameScriptInventoryObj.cpp:185
namespace ns_GameScript_BindCObject_RefrOrInventoryObj {
// src: PC_PDB_2019 0x1412c6c00

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer(T* apPtr) : pPtr(0)
	{
		if (apPtr) {
			pPtr = apPtr;
			apPtr->IncRef();
		}
	}
	~BSTSmartPointer()
	{
		if (pPtr) {
			pPtr->DecRef();
		}
	}
	T* operator->() const { return pPtr; }

	T* pPtr;
};

namespace BSScript
{
	class ObjectTypeInfo
	{
	public:
		virtual ~ObjectTypeInfo();

		void IncRef() { _InterlockedIncrement(&uiRefCount); }
		void DecRef()
		{
			if (_InterlockedDecrement(&uiRefCount) == 0) {
				delete this;
			}
		}

		volatile long uiRefCount;  // 0x08
		BSFixedString kName;  // 0x10
	};

	class Object
	{
	public:
		char pad00[0x08];
		ObjectTypeInfo* pType;  // 0x08
	};

	class ObjectBindPolicy
	{
	public:
		void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arObject, unsigned __int64 auiHandle);
	};

	class IObjectHandlePolicy
	{
	public:
		virtual ~IObjectHandlePolicy();
		virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const;
		virtual bool Vf10();
		virtual bool Vf18();
		virtual bool Vf20();
		virtual bool Vf28();
		virtual unsigned __int64 EmptyHandle() const;
	};

	class IVirtualMachine
	{
	public:
		virtual ~IVirtualMachine();
		virtual void Vf08();
		virtual void Vf10();
		virtual void Vf18();
		virtual void Vf20();
		virtual void Vf28();
		virtual void Vf30();
		virtual void Vf38();
		virtual void Vf40();
		virtual void Vf48();
		virtual void Vf50();
		virtual void Vf58();
		virtual bool GetTypeIDForScriptObject(const BSFixedString& arName, uint32_t& auiTypeID) const;
		virtual void Vf068();
		virtual void Vf070();
		virtual void Vf078();
		virtual void Vf080();
		virtual void Vf088();
		virtual void Vf090();
		virtual void Vf098();
		virtual void Vf0A0();
		virtual void Vf0A8();
		virtual void Vf0B0();
		virtual void Vf0B8();
		virtual void Vf0C0();
		virtual void Vf0C8();
		virtual void Vf0D0();
		virtual void Vf0D8();
		virtual void Vf0E0();
		virtual void Vf0E8();
		virtual void Vf0F0();
		virtual void Vf0F8();
		virtual void Vf100();
		virtual void Vf108();
		virtual void Vf110();
		virtual void Vf118();
		virtual void Vf120();
		virtual void Vf128();
		virtual void Vf130();
		virtual void Vf138();
		virtual void Vf140();
		virtual void Vf148();
		virtual void Vf150();
		virtual void Vf158();
		virtual void Vf160();
		virtual void Vf168();
		virtual void Vf170();
		virtual void Vf178();
		virtual void Vf180();
		virtual void Vf188();
		virtual void Vf190();
		virtual void Vf198();
		virtual void Vf1A0();
		virtual ObjectBindPolicy* GetObjectBindPolicy();
	};
}

struct GameVM
{
	char pad000[0x1e0];
	BSScript::IObjectHandlePolicy kHandlePolicy;  // 0x1e0
};

extern "C" GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" void* BSScript_Object_pHandlePolicy;

void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apScriptObj, TESObjectREFR* apRef, void* apPolicy, BSScript::IVirtualMachine& arVM);
unsigned __int64 GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short ausUniqueID, uint32_t auiFormID);

namespace GameScript
{
	class RefrOrInventoryObj
	{
	public:
		TESObjectREFR* pRef;  // 0x00
		TESObjectREFR* pContainer;  // 0x08
		unsigned short usUniqueID;  // 0x10
	};

	void BindCObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apScriptObj, const RefrOrInventoryObj& aCObj, BSScript::IVirtualMachine& arVM);
}


void GameScript::BindCObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apScriptObj, const RefrOrInventoryObj& aCObj, BSScript::IVirtualMachine& arVM)
{
	if (aCObj.pRef) {
		BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj(apScriptObj, aCObj.pRef, BSScript_Object_pHandlePolicy, arVM);
	} else if (aCObj.pContainer && aCObj.usUniqueID) {
		uint32_t uitargetTypeID = 0;
		BSTSmartPointer<BSScript::ObjectTypeInfo> spType(apScriptObj->pType);
		if (arVM.GetTypeIDForScriptObject(spType->kName, uitargetTypeID)) {
			BSScript::IObjectHandlePolicy* pPolicy = &BSTSingletonSDMBase_pinstanceS_GameVM->kHandlePolicy;
			const uint32_t uiFormID = aCObj.pContainer->iFormID;
			const unsigned __int64 uiHandle = GameScript_HandlePolicy_GetHandleForInventoryID(aCObj.usUniqueID, uiFormID);
			BSScript::IObjectHandlePolicy& rPolicy = *pPolicy;
			if (rPolicy.HandleIsType(uitargetTypeID, uiHandle) || uiHandle == rPolicy.EmptyHandle()) {
				arVM.GetObjectBindPolicy()->BindObject(apScriptObj, uiHandle);
			}
		}
	}
}
}   // namespace ns_GameScript_BindCObject_RefrOrInventoryObj

// @f4 0x1412c6e80  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj

// @f4 0x1412c7180  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct Variable {
    VarType type;
    uint64_t value;
};

struct IObjectHandlePolicy {
    virtual void v0(); virtual void HandleIsType(); virtual void GetHandleType(); virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable(); virtual void ShouldAttemptToCleanHandle(); virtual void EmptyHandle();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct IVirtualMachine {
    virtual void v0(); virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update();
    virtual void UpdateTasklets(); virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void GetTypeIDForScriptObject(); virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType(); virtual void TasksToJobs();
    virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad(); virtual void GetChildStructTypes();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void CreateStruct(); virtual void v25(); virtual void v26(); virtual void BindNativeMethod();
    virtual void v28(); virtual void v29(); virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void MoveBoundObjects(); virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue();
    virtual void GetPropertyValue(); virtual void v37(); virtual void v38(); virtual void HandleImplementsEvent();
    virtual void AddEventRelay(); virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent();
    virtual void DispatchStaticCall(); virtual void v45(); virtual void v46(); virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent(); virtual void ReturnFromLatent(); virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj(void** objPtr, void* obj, IObjectHandlePolicy* pol, IVirtualMachine* vm);
VarType* BSScript_TypeInfo_ctor_ObjectTypeInfo(VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct ObjPtr {
    void* ptr;
    ObjPtr() : ptr(0) {}
    ~ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(Variable* v, const VarType& t) {
    Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
Variable* BindScriptObject(Variable* out, void* obj, IVirtualMachine* arVM) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        VarType vt;
        {
            TypePtr tp;
            VarType tmp;
            VarType def;
            VarType* p;
            if (arVM->ResolveType(0x40, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        ObjPtr objPtr;
        void* handle = arVM->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!arVM->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (arVM->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj(&objPtr.ptr, obj, arVM->GetPolicy(), arVM);
            }
        }
        if (objPtr.ptr) {
            VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_ObjectTypeInfo(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj

// @f4 0x1412c76d0  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_TESObjectREFR_QTypeInfo_BGSGameScriptInventoryObj {
struct ObjectTypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct TypePtr {
    ObjectTypeInfo* ptr;
    TypePtr() : ptr(0) {}
    ~TypePtr() {
        ObjectTypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct IVirtualMachine {
    virtual void v0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, ObjectTypeInfo** out);
};


extern "C" VarType* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(VarType* out, TypePtr* ptr, bool arr);

// Resolves script object type 0x40 with fallback to raw type 1.
// src: reasoned name
VarType* ResolveScriptVarType(VarType* out, IVirtualMachine* vm) {
    TypePtr tp;
    VarType tmp;
    VarType def;
    VarType* p;
    if (vm->ResolveType(0x40, &tp.ptr)) {
        p = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_QTypeInfo_BGSGameScriptInventoryObj
