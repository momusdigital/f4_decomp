#include "f4_common.h"

class SpellItem;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TPolicy>
class BSTSmartPointer {
public:
    T* m_pObject;
    T* get() const { return m_pObject; }
};

namespace BSScript {

class Object;
class Variable;

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2
    };

    RawType GetRawType() const;
};

class Object {
public:
    unsigned __int64 GetHandle() const;
};

class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;

    BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> const& AsObjectReference() const;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual bool CheckHandle(int aeType, unsigned __int64 auiHandle) const;
    virtual void Unk02();
    virtual bool IsHandleValid(unsigned __int64 auiHandle) const;
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual SpellItem& GetForm(int aeType, unsigned __int64 auiHandle) const;
};

template <class T>
class TypeTraits;

template <>
class TypeTraits<SpellItem&> {
public:
    static SpellItem& ExtractFromVariable(Variable const& akVar, IVirtualMachine& arVM);
};

}

class SpellItem {
public:
    SpellItem() throw();
};

extern "C" SpellItem BSScript_TypeTraits_SpellItem_ExtractFromVariable_kinvalidValue;
extern "C" unsigned int BSScript_TypeTraits_SpellItem_ExtractFromVariable_local_static_guard;
extern "C" void atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings();
extern "C" BSScript::IVirtualMachine* BSScript_Object_pHandlePolicy;
extern "C" int atexit(void (*)());

inline void* operator new(size_t, void* apWhere) throw() { return apWhere; }
inline void operator delete(void*, void*) throw() {}


// src: PC_PDB_2019 0x14139f150
SpellItem& BSScript::TypeTraits<SpellItem&>::ExtractFromVariable(BSScript::Variable const& akVar,
                                                                BSScript::IVirtualMachine& arVM)
{
    if (!(BSScript_TypeTraits_SpellItem_ExtractFromVariable_local_static_guard & 1)) {
        BSScript_TypeTraits_SpellItem_ExtractFromVariable_local_static_guard |= 1;
        new (&BSScript_TypeTraits_SpellItem_ExtractFromVariable_kinvalidValue) SpellItem();
        atexit(&atexit_BSScript_TypeTraits_kinvalidValue_BGSActorBindings);
    }

    bool b = akVar.VarType.GetRawType() == BSScript::TypeInfo::kObject;
    if (!b) goto fail0;
    if (!b) goto fail0;

    BSScript::Object* pObject = akVar.AsObjectReference().get();
    if (!pObject) goto fail0;

    if (!BSScript_Object_pHandlePolicy->CheckHandle(0x19, pObject->GetHandle())) goto fail1;

    BSScript::Object* pObject2 = akVar.AsObjectReference().get();
    if (!pObject2) goto fail1;

    unsigned __int64 uiHandle = pObject2->GetHandle();
    if (!BSScript_Object_pHandlePolicy->IsHandleValid(uiHandle)) goto fail1;

    return BSScript_Object_pHandlePolicy->GetForm(0x19, uiHandle);

fail1:
    return BSScript_TypeTraits_SpellItem_ExtractFromVariable_kinvalidValue;
fail0:
    return BSScript_TypeTraits_SpellItem_ExtractFromVariable_kinvalidValue;
}
