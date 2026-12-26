// src/f4staging/f4blk_1412c0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "BSFixedString.h"

// @f4 0x1412c6340
namespace f4m_1412c6340 {
struct _1412c6340_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c6340_TypePtr {
    _1412c6340_TypeInfo* ptr;
    _1412c6340_TypePtr() : ptr(0) {}
    ~_1412c6340_TypePtr() {
        _1412c6340_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c6340_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c6340_TypeInfo** out);
};

struct _1412c6340_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1412c6340_VarType* FUN_1426fcb40(_1412c6340_VarType* out, _1412c6340_TypePtr* ptr, bool arr);

// Resolves script object type 0x41 with fallback to raw type 1.
// src: reasoned name
_1412c6340_VarType* ResolveScriptVarType_1412c6340(_1412c6340_VarType* out, _1412c6340_VM* vm) {
    _1412c6340_TypePtr tp;
    _1412c6340_VarType tmp;
    _1412c6340_VarType def;
    _1412c6340_VarType* p;
    if (vm->ResolveType(0x41, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1412c6340

// @f4 0x1412c63c0
namespace f4m_1412c63c0 {
struct _1412c63c0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c63c0_TypePtr {
    _1412c63c0_TypeInfo* ptr;
    _1412c63c0_TypePtr() : ptr(0) {}
    ~_1412c63c0_TypePtr() {
        _1412c63c0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c63c0_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c63c0_TypeInfo** out);
};

struct _1412c63c0_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1412c63c0_VarType* FUN_1426fcb40(_1412c63c0_VarType* out, _1412c63c0_TypePtr* ptr, bool arr);

// Resolves script object type 0x40 with fallback to raw type 1.
// src: reasoned name
_1412c63c0_VarType* ResolveScriptVarType_1412c63c0(_1412c63c0_VarType* out, _1412c63c0_VM* vm) {
    _1412c63c0_TypePtr tp;
    _1412c63c0_VarType tmp;
    _1412c63c0_VarType def;
    _1412c63c0_VarType* p;
    if (vm->ResolveType(0x40, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1412c63c0

// @f4 0x1412c65e0
namespace f4m_1412c65e0 {
struct TypeInfo_1412c65e0 { virtual void DeleteThis(uint32_t flags); long refCount; };
struct TypePtr_1412c65e0 {
    TypeInfo_1412c65e0* ptr;
    TypePtr_1412c65e0() : ptr(0) {}
    ~TypePtr_1412c65e0() {
        TypeInfo_1412c65e0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->DeleteThis(1);
    }
};
struct VarType_1412c65e0 { union { uint64_t raw64; uint32_t raw; }; };
struct Variable_1412c65e0 { VarType_1412c65e0 type; uint64_t value; };
struct Form_1412c65e0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual Form_1412c65e0* GetContainer();
    uint8_t pad08[0x0c];
    uint32_t formId;
};
struct FormOrInv_1412c65e0 {
    Form_1412c65e0* pForm;
    uint16_t uiUniqueId;
    Form_1412c65e0* GetContainer() const { return (uiUniqueId != 0) ? pForm->GetContainer() : 0; }
};
struct VM_1412c65e0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, TypeInfo_1412c65e0** out);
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
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
Variable_1412c65e0* FUN_1412c6e80(Variable_1412c65e0* out, Form_1412c65e0* form, VM_1412c65e0* vm);
VarType_1412c65e0* FUN_1426fcb40(VarType_1412c65e0* out, TypePtr_1412c65e0* ptr, bool arr);
uint8_t* FUN_1426fcc40(VarType_1412c65e0* vt);
void* FUN_1412e3760(uint16_t uniqueId, uint32_t formId);
const char* FUN_141b41fe0(void* p);
void FUN_1412c6aa0(void** objPtr, const FormOrInv_1412c65e0* obj, VM_1412c65e0* vm);
VarType_1412c65e0* FUN_1426fcb80(VarType_1412c65e0* out, uint8_t* info, bool arr);
void FUN_1426f0960(Variable_1412c65e0* v);
void FUN_1426ef120(Variable_1412c65e0* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}
static inline void* GetMemMgr_1412c65e0() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}
struct ObjPtr_1412c65e0 {
    void* ptr;
    ObjPtr_1412c65e0() : ptr(0) {}
    ~ObjPtr_1412c65e0() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1412c65e0(), p, false);
        }
    }
};
static inline void InitType_1412c65e0(VarType_1412c65e0* t) { t->raw64 = 0; t->raw = 0; }
static inline void ResetVar_1412c65e0(Variable_1412c65e0* v, const VarType_1412c65e0& t) {
    Variable_1412c65e0 old; old.type = v->type; v->type = t; old.value = v->value; v->value = 0; FUN_1426f0960(&old);
}
static inline void MoveAssignVar_1412c65e0(Variable_1412c65e0* dst, Variable_1412c65e0* src) {
    VarType_1412c65e0 t = dst->type;
    VarType_1412c65e0 st = src->type;
    src->type = t;
    uint64_t sv = src->value;
    dst->type = st;
    uint64_t dv = dst->value;
    src->value = dv;
    dst->value = sv;
}

// Creates a BSScript Variable from a FormOrInventoryObj.
// src: PC_PDB_2019 0x1412c65e0
Variable_1412c65e0* CreateVarFromValue_1412c65e0(Variable_1412c65e0* out, const FormOrInv_1412c65e0& obj, VM_1412c65e0& vm) {
    InitType_1412c65e0(&out->type);
    out->value = 0;
    if (obj.uiUniqueId == 0 && obj.pForm) {
        Variable_1412c65e0 tmp;
        FUN_1412c6e80(&tmp, obj.pForm, &vm);
        MoveAssignVar_1412c65e0(out, &tmp);
        FUN_1426f0960(&tmp);
    } else if (obj.GetContainer() != 0 && obj.uiUniqueId != 0) {
        VarType_1412c65e0 vt;
        {
            TypePtr_1412c65e0 tp; VarType_1412c65e0 tmp; VarType_1412c65e0 def; VarType_1412c65e0* p;
            if (vm.ResolveType(0, &tp.ptr)) p = FUN_1426fcb40(&tmp, &tp, false);
            else { def.raw64 = 0; def.raw = 1; p = &def; }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        ObjPtr_1412c65e0 objPtr;
        void* handle = FUN_1412e3760(obj.uiUniqueId, obj.GetContainer()->formId);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm.FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm.CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1412c6aa0(&objPtr.ptr, &obj, &vm);
            }
        }
        if (objPtr.ptr) {
            VarType_1412c65e0 tmp2;
            ResetVar_1412c65e0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1412c65e0

// @f4 0x1412c6850
namespace f4m_1412c6850 {
struct TypeInfo_1412c6850 { virtual void DeleteThis(uint32_t flags); long refCount; };
struct TypePtr_1412c6850 {
    TypeInfo_1412c6850* ptr;
    TypePtr_1412c6850() : ptr(0) {}
    ~TypePtr_1412c6850() {
        TypeInfo_1412c6850* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) p->DeleteThis(1);
    }
};
struct VarType_1412c6850 { union { uint64_t raw64; uint32_t raw; }; };
struct Variable_1412c6850 { VarType_1412c6850 type; uint64_t value; };
struct Form_1412c6850 { uint8_t pad00[0x14]; uint32_t formId; };
struct RefrOrInv_1412c6850 { void* pRefr; Form_1412c6850* pContainer; uint16_t uiUniqueId; };
struct VM_1412c6850 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, TypeInfo_1412c6850** out);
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
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
Variable_1412c6850* FUN_1412c7180(Variable_1412c6850* out, void* refr, VM_1412c6850* vm);
VarType_1412c6850* FUN_1426fcb40(VarType_1412c6850* out, TypePtr_1412c6850* ptr, bool arr);
uint8_t* FUN_1426fcc40(VarType_1412c6850* vt);
void* FUN_1412e3760(uint16_t uniqueId, uint32_t formId);
const char* FUN_141b41fe0(void* p);
void FUN_1412c6c00(void** objPtr, const RefrOrInv_1412c6850* obj, VM_1412c6850* vm);
VarType_1412c6850* FUN_1426fcb80(VarType_1412c6850* out, uint8_t* info, bool arr);
void FUN_1426f0960(Variable_1412c6850* v);
void FUN_1426ef120(Variable_1412c6850* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}
static inline void* GetMemMgr_1412c6850() {
    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}
struct ObjPtr_1412c6850 {
    void* ptr;
    ObjPtr_1412c6850() : ptr(0) {}
    ~ObjPtr_1412c6850() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1412c6850(), p, false);
        }
    }
};
static inline void InitType_1412c6850(VarType_1412c6850* t) { t->raw64 = 0; t->raw = 0; }
static inline void ResetVar_1412c6850(Variable_1412c6850* v, const VarType_1412c6850& t) {
    Variable_1412c6850 old; old.type = v->type; v->type = t; old.value = v->value; v->value = 0; FUN_1426f0960(&old);
}
static inline void MoveAssignVar_1412c6850(Variable_1412c6850* dst, Variable_1412c6850* src) {
    VarType_1412c6850 t = dst->type;
    VarType_1412c6850 st = src->type;
    src->type = t;
    uint64_t sv = src->value;
    dst->type = st;
    uint64_t dv = dst->value;
    src->value = dv;
    dst->value = sv;
}

// Creates a BSScript Variable from a RefrOrInventoryObj.
// src: PC_PDB_2019 0x1412c6850
Variable_1412c6850* CreateVarFromValue_1412c6850(Variable_1412c6850* out, const RefrOrInv_1412c6850& obj, VM_1412c6850& vm) {
    InitType_1412c6850(&out->type);
    out->value = 0;
    if (obj.pRefr) {
        Variable_1412c6850 tmp;
        FUN_1412c7180(&tmp, obj.pRefr, &vm);
        MoveAssignVar_1412c6850(out, &tmp);
        FUN_1426f0960(&tmp);
    } else if (obj.pContainer && obj.uiUniqueId != 0) {
        VarType_1412c6850 vt;
        {
            TypePtr_1412c6850 tp; VarType_1412c6850 tmp; VarType_1412c6850 def; VarType_1412c6850* p;
            if (vm.ResolveType(0x40, &tp.ptr)) p = FUN_1426fcb40(&tmp, &tp, false);
            else { def.raw64 = 0; def.raw = 1; p = &def; }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        ObjPtr_1412c6850 objPtr;
        void* handle = FUN_1412e3760(obj.uiUniqueId, obj.pContainer->formId);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm.FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm.CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1412c6c00(&objPtr.ptr, &obj, &vm);
            }
        }
        if (objPtr.ptr) {
            VarType_1412c6850 tmp2;
            ResetVar_1412c6850(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1412c6850

// @f4 0x1412c6aa0
namespace f4m_1412c6aa0 {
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

    void* pSourceFiles;          // meaning unknown here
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

extern GameVM* DAT_1458d3308;                          // the GameVM singleton
extern BSScript::IObjectHandlePolicy* DAT_14671e578;   // handle policy for plain forms (meaning guessed)

// BSScript::Internal::BindCObject<TESForm>
void FUN_1412c70b0(const BSTSmartPointer<BSScript::Object>& apScriptObj, TESForm* apObj,
                   BSScript::IObjectHandlePolicy& arHandlePolicy, BSScript::IVirtualMachine& arVM);
// GameScript::HandlePolicy::GetHandleForActiveEffectID
unsigned __int64 FUN_1412e3760(unsigned short ausUniqueID, unsigned int auiContainerFormID);

// src: PC_PDB_2019 0x1412c6aa0
// Binds a script object to a plain form, or to an inventory item by its container and unique id.
void GameScript::BindCObject(const BSTSmartPointer<BSScript::Object>& apScriptObj, const FormOrInventoryObj& aCObj,
                             BSScript::IVirtualMachine& arVM)
{
    if (!aCObj.usUniqueID && aCObj.pFormOrContainer)
    {
        FUN_1412c70b0(apScriptObj, aCObj.pFormOrContainer, *DAT_14671e578, arVM);
    }
    else if ((aCObj.usUniqueID ? aCObj.pFormOrContainer->UnknownVirtual32() : 0) && aCObj.usUniqueID)
    {
        unsigned int uitargetTypeID = 0;
        BSTSmartPointer<BSScript::ObjectTypeInfo> spType(apScriptObj->pType);
        if (arVM.UnknownVirtual60(spType->sName, uitargetTypeID))
        {
            HandlePolicy& rHandlePolicy = DAT_1458d3308->kHandlePolicy;
            unsigned __int64 uiHandle = FUN_1412e3760(aCObj.usUniqueID,
                (aCObj.usUniqueID ? aCObj.pFormOrContainer->UnknownVirtual32() : 0)->iFormID);
            if (rHandlePolicy.HandleIsType(uitargetTypeID, uiHandle) || uiHandle == rHandlePolicy.UnknownVirtual30())
                arVM.UnknownVirtual1A8().BindObject(apScriptObj, uiHandle);
        }
    }
}
}   // namespace f4m_1412c6aa0

// @f4 0x1412c6c00
namespace f4m_1412c6c00 {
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

extern "C" GameVM* DAT_1458d3308;
extern "C" void* DAT_14671e578;

void FUN_1412c73b0(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apScriptObj, TESObjectREFR* apRef, void* apPolicy, BSScript::IVirtualMachine& arVM);
unsigned __int64 FUN_1412e3760(unsigned short ausUniqueID, uint32_t auiFormID);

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
		FUN_1412c73b0(apScriptObj, aCObj.pRef, DAT_14671e578, arVM);
	} else if (aCObj.pContainer && aCObj.usUniqueID) {
		uint32_t uiTypeID = 0;
		BSTSmartPointer<BSScript::ObjectTypeInfo> spType(apScriptObj->pType);
		if (arVM.GetTypeIDForScriptObject(spType->kName, uiTypeID)) {
			BSScript::IObjectHandlePolicy* pPolicy = &DAT_1458d3308->kHandlePolicy;
			const uint32_t uiFormID = aCObj.pContainer->iFormID;
			const unsigned __int64 uiHandle = FUN_1412e3760(aCObj.usUniqueID, uiFormID);
			BSScript::IObjectHandlePolicy& rPolicy = *pPolicy;
			if (rPolicy.HandleIsType(uiTypeID, uiHandle) || uiHandle == rPolicy.EmptyHandle()) {
				arVM.GetObjectBindPolicy()->BindObject(apScriptObj, uiHandle);
			}
		}
	}
}
}   // namespace f4m_1412c6c00

// @f4 0x1412c6e80
namespace f4m_1412c6e80 {
struct _1412c6e80_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1412c6e80_TypePtr {
    _1412c6e80_TypeInfo* ptr;
    _1412c6e80_TypePtr() : ptr(0) {}
    ~_1412c6e80_TypePtr() {
        _1412c6e80_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1412c6e80_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1412c6e80_Variable {
    _1412c6e80_VarType type;
    uint64_t value;
};

struct _1412c6e80_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1412c6e80_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1412c6e80_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1412c6e80_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1412c6e80_VarType* FUN_1426fcb40(_1412c6e80_VarType* out, _1412c6e80_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_1412c6e80_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1412c70b0(void** objPtr, void* obj, _1412c6e80_Policy* pol, _1412c6e80_VM* vm);
_1412c6e80_VarType* FUN_1426fcb80(_1412c6e80_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_1412c6e80_Variable* v);
void FUN_1426ef120(_1412c6e80_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1412c6e80() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1412c6e80_ObjPtr {
    void* ptr;
    _1412c6e80_ObjPtr() : ptr(0) {}
    ~_1412c6e80_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1412c6e80(), p, false);
        }
    }
};

static inline void InitType_1412c6e80(_1412c6e80_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1412c6e80(_1412c6e80_Variable* v, const _1412c6e80_VarType& t) {
    _1412c6e80_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_1412c6e80_Variable* BindScriptObject_1412c6e80(_1412c6e80_Variable* out, void* obj, _1412c6e80_VM* vm) {
    InitType_1412c6e80(&out->type);
    out->value = 0;
    if (obj) {
        _1412c6e80_VarType vt;
        {
            _1412c6e80_TypePtr tp;
            _1412c6e80_VarType tmp;
            _1412c6e80_VarType def;
            _1412c6e80_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _1412c6e80_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1412c70b0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1412c6e80_VarType tmp2;
            ResetVar_1412c6e80(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1412c6e80
