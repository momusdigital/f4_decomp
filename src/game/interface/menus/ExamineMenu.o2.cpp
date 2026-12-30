// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTArrayConstIterator.h"
#include "types/NiNode.h"
#include "types/TESObject.h"
#include "types/BaseLoadedInventoryModel.h"
#include "types/LoadedInventoryModel.h"
#include "types/IMenu.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/GameMenuBase.h"

// @f4 0x140b1f7c0  game/interface/menus/ExamineMenu.cpp:3952
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_GetCurrent3DLoaded {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b1f7c0 (function name)
// src: PDB 1.10.155 (class, struct, member and method names and the layouts of the stand-in types; untouched ranges are gaps
// named by their offset)



// src: PDB 1.10.155 (class template over the shared allocator and base: operator[] and GetLast)
template <class TElement, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const TElement& operator[](unsigned int aiIndex) const { return static_cast<const TElement*>(this->QBuffer())[aiIndex]; }

    const TElement& GetLast() const { return (*this)[size - 1]; }
};

namespace BSModelDB
{
    struct DBTraits;
}

// src: PDB 1.10.155 (class template, member, Get)
template <class TAtomic>
class BSTAtomicValue
{
public:
    TAtomic Get() const { return Value; }

protected:
    TAtomic Value;
};

namespace BSResource
{
    template <class TTraits>
    class EntryDB;

    // src: PDB 1.10.155 (struct template, its nested struct)
    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    // src: PDB 1.10.155 (struct, members, QCtrl)
    struct EntryBase
    {
    public:
        unsigned int QCtrl() const { return Ctrl.Get(); }

    protected:
        uint8_t unknown000[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;  // 0C
        uint8_t unknown010[0x8];
    };

    // src: PDB 1.10.155 (class template, base, members, QData)
    template <class TStored, class TArgs>
    class Entry : public EntryBase
    {
    public:
        const TStored& QData() const { return Data; }

    private:
        Entry* pNext;  // 18
        TStored Data;  // 20
        unsigned int UserFlags;  // 28
    };

    // src: PDB 1.10.155 (class template, member, GetPtr and operator->)
    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* GetPtr() const { return pEntry; }
        TEntry* operator->() const { return pEntry; }

    private:
        TEntry* pEntry;
    };

    // src: PDB 1.10.155 (function template; no shared-map name). The handle's entry is available when its state bits (the
    // top nibble's low three bits) hold one of the two loaded states, 3 or 4 (literals in our words).
    template <class TEntry, class TDB>
    bool QAvailable(const RHandleType<TEntry, TDB>& arHandle)
    {
        bool bAvailable = false;
        if (arHandle.GetPtr())
        {
            const unsigned int uiState = arHandle->QCtrl() & 0x70000000;
            bAvailable = uiState == 0x30000000 || uiState == 0x40000000;
        }
        return bAvailable;
    }
}


// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESObject
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (members, QObject; the size, 0x10)
class BGSInventoryItem
{
public:
    TESBoundObject* QObject() const { return pObject; }

private:
    TESBoundObject* pObject;
    uint8_t unknown008[0x8];
};





// src: PC_PDB_2019 0x14128b450 (GetModelAvailable); src: PDB 1.10.155 (base, member, GetLastInventoryModel; the size, 0x140)
class Inventory3DManager : public BSInputEventUser
{
public:
    bool GetModelAvailable() const;

    const LoadedInventoryModel* GetLastInventoryModel() const
    {
        return LoadedModelsA.size > 0 ? &LoadedModelsA.GetLast() : 0;
    }

    uint8_t unknown010[0x20];

protected:
    BSTArray<LoadedInventoryModel, BSTArrayHeapAllocator> LoadedModelsA;  // 30

public:
    uint8_t unknown048[0xF8];
};



// src: PDB 1.10.155 (base, member; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    uint8_t unknown0E0[0x30];

protected:
    Inventory3DManager _3DModelManager;  // 110

public:
    uint8_t unknown250[0xF0];
};

// src: PC_PDB_2019 0x140b1f7c0, 0x140b1f640 (GetCurrent3DLoaded, GetCurrent3D); src: PDB 1.10.155 (base, members; the size,
// 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual NiAVObject* GetCurrent3D() const;
    virtual bool GetCurrent3DLoaded() const;

public:
    uint8_t unknown340[0x208];

protected:
    BGSInventoryItem ModdedInventoryItem;  // 548

public:
    uint8_t unknown558[0x38];

private:
    BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits,
        BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > hattachPointSource3D;  // 590

public:
    uint8_t unknown598[0x278];
};

bool ExamineMenu::GetCurrent3DLoaded() const
{
    bool bLoaded = false;
    if (_3DModelManager.GetModelAvailable() && _3DModelManager.GetLastInventoryModel()->spModel)
    {
        bLoaded = true;

        const TESBoundObject* pBaseObject = ModdedInventoryItem.QObject();
        if (pBaseObject && pBaseObject->cFormType == 29)  // armor: its 3D is the attach-point source model
            bLoaded = BSResource::QAvailable(hattachPointSource3D) && hattachPointSource3D->QData();
    }
    return bLoaded;
}
}   // namespace ns_ExamineMenu_GetCurrent3DLoaded
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b23b60  game/interface/menus/ExamineMenu.cpp:1878
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_lambda_ddde4887_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};


// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

class TESObjectMISC : public TESBoundObject
{
};

// src: PDB 1.10.155 (members, the member at 0x0 and the nested class Stack)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        ExtraDataList& QExtra() const { return *spExtra.pPtr; }

        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
    };

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};


class ExamineMenu;


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the count and the iterator range)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }
};

// src: PDB 1.10.155 (class; the instance pointer at 0x1458cf080)
class TESDataHandler
{
public:
    uint8_t unknown000[0xde8];
    BSTArray<TESForm*, BSTArrayHeapAllocator> pFormArrayA;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the inner lambda of this function, at namespace scope; its call operator is declared only: it runs only inside the declared-only ExamineMenu_lambda_b6ecc8c1_operator_call instance below.
// src: PDB 1.10.155 (the captured locals' names)
struct ModListInnerVisit
{
    const BGSInventoryItem& arItem;
    const BGSKeyword*& pkeyword;
    TESBoundObject*& apObj;
    const BGSInventoryItem::Stack*& pstack;
    ExamineMenu* const& __this;

    ModListInnerVisit(const BGSInventoryItem& aItem, const BGSKeyword*& aKeyword, TESBoundObject*& aObj, const BGSInventoryItem::Stack*& aStack, ExamineMenu* const& aThis)
        : arItem(aItem), pkeyword(aKeyword), apObj(aObj), pstack(aStack), __this(aThis) {}

    BSContainer::ForEachResult operator()(TESForm* apForm) const;
};

// The outer lambda of ExamineMenu::BuildPossibleModList, written out as the closure the compiler generates (its captures and its call operator)
// because the checker binds only placeholders; the target below is its call operator's body.
// src: PDB 1.10.155 (the captured locals' names)
struct ModListOuterVisit
{
    const BGSKeyword*& pkeyword;
    TESBoundObject*& apObj;
    const BGSInventoryItem::Stack*& pstack;
    ExamineMenu* __this;
};

// ExamineMenu_lambda_b6ecc8c1_operator_call (src: PDB 1.10.155): the inner lambda's call operator, declared only; the shared map has no name for it.
__declspec(noalias) BSContainer::ForEachResult ExamineMenu_lambda_b6ecc8c1_operator_call(const ModListInnerVisit& arFunc, TESForm* apForm);

BSContainer::ForEachResult ExamineMenu_lambda_ddde4887_operator_call(const ModListOuterVisit& arVisit, const BGSInventoryItem& arItem)
{
    if (arItem.pObject && arItem.pObject->cFormType == 0x23)
    {
        const ModListInnerVisit innerVisit(arItem, arVisit.pkeyword, arVisit.apObj, arVisit.pstack, arVisit.__this);
        for (TESForm* pForm : BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayA)
        {
            if (pForm && ExamineMenu_lambda_b6ecc8c1_operator_call(innerVisit, pForm) == BSContainer::Stop) break;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_ddde4887_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b23c50  game/interface/menus/ExamineMenu.cpp:1881
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_lambda_b6ecc8c1_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameters and captures; class, struct, member and layout of the stand-in types;
// untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(apPtr)->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};


// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class)
class TESObjectMISC : public TESBoundObject
{
};

// src: PDB 1.10.155 (members, the member at 0x0 and the nested class Stack)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        ExtraDataList& QExtra() const { return *spExtra.pPtr; }

        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
    };

    TESBoundObject* pObject;  // 00
    uint8_t unknown008[0x8];
};

// src: PC_PDB_2019 0x140569070 (GetTypedKeywordByIndex); src: PDB 1.10.155 (the KeywordType enumeration)
class BGSKeyword
{
public:
    enum KeywordType
    {
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, unsigned short ausIndex);
};

// src: PDB 1.10.155 (the member and GetKeyword's body through GetTypedKeywordByIndex)
template <int TKeywordKind>
class BGSTypedKeywordValue
{
public:
    BGSKeyword* GetKeyword() const { return BGSKeyword::GetTypedKeywordByIndex(static_cast<BGSKeyword::KeywordType>(TKeywordKind), KeywordIndex); }

    unsigned short KeywordIndex;
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PC_PDB_2019 0x1402f1dd0, 0x1402f1b70; src: PDB 1.10.155 (the base and the members at 0xc0)
        class Mod : public TESForm
        {
        public:
            TESObjectMISC* GetLooseMod() const;
            bool CanBeUsedOnForm(TESForm* apForm, const ExtraDataList& arExtraData) const;

            uint8_t unknown020[0xa0];
            BGSTypedKeywordValue<2> pAttachPoint;
        };
    }
}


// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the count and the iterator range)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    template <class TFirst, class TSecond, class TThird>
    unsigned int Add(TFirst aFirst, TSecond aSecond, TThird aThird);
};

// src: PDB 1.10.155 (the nested struct and its first member; the member at 0x2d0)
class WorkbenchMenuBase
{
public:
    struct ModChoiceData
    {
        BGSMod::Attachment::Mod* pMod;
        uint8_t unknown008[0x30];
    };

    uint8_t unknown000[0x2d0];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;
};

// src: PDB 1.10.155 (class and base)
class ExamineMenu : public WorkbenchMenuBase
{
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside the outer lambda of ExamineMenu::BuildPossibleModList: its captures in their order and its call operator)
class lambda_b6ecc8c14dd810a7027d9a7acd22016e
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const;

    const BGSInventoryItem& arItem;
    const BGSKeyword*& pkeyword;
    TESBoundObject*& apObj;
    const BGSInventoryItem::Stack*& pstack;
    ExamineMenu* const& __this;
};

// src: PDB 1.10.155 0x140b23c50 (the lambda's call operator)
BSContainer::ForEachResult lambda_b6ecc8c14dd810a7027d9a7acd22016e::operator()(TESForm* apForm) const
{
    if (!apForm) return BSContainer::Continue;

    BGSMod::Attachment::Mod* pMod = static_cast<BGSMod::Attachment::Mod*>(apForm);
    TESBoundObject* pObject = arItem.pObject;  // Q14: the item's object, kept for the bytes (the PDB lists no such local)
    if (pMod->GetLooseMod() != pObject) return BSContainer::Continue;
    if (pMod->pAttachPoint.GetKeyword() != pkeyword) return BSContainer::Continue;
    if (!pMod->CanBeUsedOnForm(apObj, pstack->QExtra())) return BSContainer::Continue;

    ExamineMenu* pMenu = __this;
    for (BSTArrayConstIterator<WorkbenchMenuBase::ModChoiceData> iter = pMenu->ModChoiceArray.begin(), iterEnd = pMenu->ModChoiceArray.end(); iter != iterEnd; ++iter) if ((*iter).pMod == pMod) return BSContainer::Continue;
    pMenu->ModChoiceArray.Add(nullptr, pMod, static_cast<unsigned char>(1));
    return BSContainer::Continue;
}
}   // namespace ns_ExamineMenu_lambda_b6ecc8c1_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
