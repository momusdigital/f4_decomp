// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"

// @f4 0x1400ba180  shared/extradata/ExtraDataObjects.cpp:1943
namespace ns_ExtraLinkedRef_InitItem {
class TESForm;
class ExtraLinkedRef;

struct RemoveLinkedReference
{
    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

RemoveLinkedReference* ExtraDataObjects_lambda_72dbd5e1_ctor(RemoveLinkedReference* apThis, ExtraLinkedRef* apLinkedRef, TESForm** appOwner);

class LinkedReferenceArray
{
public:
    void ConditionalRemove(const RemoveLinkedReference& arFunctor, bool abCompact);

    uint8_t unk00[0x20];
};

class ExtraLinkedRef
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t unk00[0x18];
    LinkedReferenceArray LinkedRefsA;
    bool bTransientRefs;
};

// src: PC_PDB_2019 0x1400ba180
void ExtraLinkedRef::InitItem(TESForm* apOwner)
{
    uint32_t uiUnused = 0;
    RemoveLinkedReference kFunctor;
    LinkedRefsA.ConditionalRemove(*ExtraDataObjects_lambda_72dbd5e1_ctor(&kFunctor, this, &apOwner), true);
}
}   // namespace ns_ExtraLinkedRef_InitItem

// @f4 0x1400c96b0  shared/extradata/ExtraDataObjects.cpp:1987
namespace ns_ExtraDataObjects_lambda_72dbd5e1_ctor {
class TESForm;
class ExtraLinkedRef;

// Closure of the linked-reference removal predicate built in ExtraLinkedRef::InitItem: captures this and the owner by reference.
struct RemoveLinkedReference
{
    RemoveLinkedReference* ExtraDataObjects_lambda_72dbd5e1_ctor(ExtraLinkedRef* apLinkedRef, TESForm** appOwner);

    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

// src: reasoned name unknown; kept as the placeholder.
RemoveLinkedReference* RemoveLinkedReference::ExtraDataObjects_lambda_72dbd5e1_ctor(ExtraLinkedRef* _This, TESForm** _ApOwner)
{
    pLinkedRef = _This;
    ppOwner = _ApOwner;
    return this;
}
}   // namespace ns_ExtraDataObjects_lambda_72dbd5e1_ctor

// @f4 0x1400c96f0  shared/extradata/ExtraDataObjects.cpp:1955
namespace ns_ExtraDataObjects_lambda_72dbd5e1_operator_call {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    template <class T>
    static bool InitItemT(T*& aprForm, unsigned int& aiFormID, TESForm* apOwner);
};

void noop();

class ExtraLinkedRef
{
public:
    struct LinkedRef
    {
        bool IsTransient() const;

        void* pKeyword;
        TESObjectREFR* pRef;
    };

    uint8_t unk00[0x38];
    bool bTransientRefs;
};

// Closure of the linked-reference removal predicate built in ExtraLinkedRef::InitItem: captures this and the owner by reference.
struct RemoveLinkedReference
{
    uint32_t ExtraDataObjects_lambda_72dbd5e1_operator_call(ExtraLinkedRef::LinkedRef& arRef, bool& abRemove);

    ExtraLinkedRef* pLinkedRef;
    TESForm** ppOwner;
};

// src: reasoned name unknown; kept as the placeholder.
uint32_t RemoveLinkedReference::ExtraDataObjects_lambda_72dbd5e1_operator_call(ExtraLinkedRef::LinkedRef& iter, bool& abRemove)
{
    uint32_t uirefID = 0;
    TESObjectREFR* pref = iter.pRef;
    bool binit = !pLinkedRef->bTransientRefs && !iter.IsTransient();
    if (binit)
    {
        if (!TESForm::InitItemT<TESObjectREFR>(pref, uirefID, *ppOwner))
            noop();
    }
    else if (pref)
    {
        uirefID = (uint32_t)(uintptr_t)pref;
        TESForm::AddCompileIndex(uirefID, (*ppOwner)->GetFile(-1));
        pref = (TESObjectREFR*)(uintptr_t)uirefID;
    }
    if (pref)
        iter.pRef = pref;
    else
        abRemove = true;
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_72dbd5e1_operator_call
