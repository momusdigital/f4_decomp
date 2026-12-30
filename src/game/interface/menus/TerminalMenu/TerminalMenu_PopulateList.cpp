#include "BSExtraData.h"
#include "BSTArray.h"
#include "TESObjectREFR.h"
#include "BSReadWriteLock.h"
#include <new>
#include <stdlib.h>
#include "shared/BSTArrayIterator.h"
#include "types/BaseExtraList.h"

class BSFixedString {
public:
    BSFixedString(const char *apString);
    ~BSFixedString();
    const char *pString;
};

namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void *pdata, const char *name, const Value &value, bool isdobj);
        bool GetMember(void *pdata, const char *name, Value *pval, bool isdobj) const;
        void ObjectRelease(Value *val, void *pobj);
        bool RemoveElements(void *pdata, unsigned int idx, int count);
        bool Invoke(void *pdata, Value *presult, const char *name, const Value *pargs, unsigned __int64 nargs, bool isdobj);
    };

    ObjectInterface *pObjectInterface;
    unsigned int Type;
    union { int IValue; void *pData; } mValue;
    unsigned __int64 DataAux;

    Value() : pObjectInterface(0), Type(0) {}
    Value(int aiValue) : pObjectInterface(0), Type(3) { mValue.IValue = aiValue; }
    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
    }
    bool IsManagedValue() const { return (Type & 0x40) != 0; }
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    bool SetMember(const char *name, const Value &value) {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetMember(const char *name, Value *pval) const {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool RemoveElements(unsigned int idx, int count = -1) {
        return pObjectInterface->RemoveElements(mValue.pData, idx, count);
    }
    bool Invoke(const char *name, Value *presult = 0, const Value *pargs = 0, unsigned __int64 nargs = 0) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
};
}}


template <class T>
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
    Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
    void clear() {
        if (data)
            size = 0;
    }
};

struct BGSTerminal {
    struct MenuItem {
        unsigned char pad_0000[0x10];
        void *pUnk10;               // 0x10
        unsigned char pad_0018[0xa];
        unsigned char cFlags;       // 0x22
    };
    char noteData[0x1b8];
    ItemArray<MenuItem> MenuItemA;  // 0x1b8
};

class TerminalMenu {
public:
    enum Element { ELEMENT_MENU_LIST = 4 };
    struct ListItem;

    char base[0x20];
    Scaleform::GFx::Value menuObj;                  // 0x20
    char gameMenuBase[0xe0 - 0x40];
    Scaleform::GFx::Value gfxMenuElements[6];       // 0xe0
    ItemArray<ListItem> MenuItemList;               // 0x1a0

    void SetBodyText();
    void SetDisplayImage(const BSFixedString &arstrFilePath);
    void SetElementVisibility(Element aeElement, bool abVisible);
    void PopulateList();
};



class ExtraDataList {
public:
    long iRefCount;
    BaseExtraList ExtraData;        // 0x8
    BSReadWriteLock ExtraRWLock;    // 0x20
};

struct ExtraLinkedRef : BSExtraData {
    unsigned char linkedRefA[0x18];     // 0x18: BSTSmallArray<ExtraLinkedRef::LinkedRef, 1>
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock *pLock;
};

struct PopulateFunc {
    TerminalMenu *pThis;
    Scaleform::GFx::Value &entryList;
    BGSTerminal *&psourceTerminal;
};

struct TerminalAlreadyAddedFunc {};

struct Visitor {
    TerminalMenu *pThis;
    TerminalAlreadyAddedFunc &terminalAlreadyAddedFunc;
    BGSTerminal *&psourceTerminal;
    PopulateFunc &populateFunc;
};

struct LinkedRefFunctor {
    Visitor &func;
    ExtraLinkedRef *pExtra;
    bool &bContinue;
};

// Q14: stands in for TESObjectREFRDef::NativeLinkFunctor<lambda>; the vtable is stored as data.
struct NativeLinkFunctor {
    void *pvftable;
    Visitor &func;
};

extern int TerminalMenu_lambda_592d46bb_operator_call(PopulateFunc *self, const BGSTerminal::MenuItem &arItem);
extern int BSTArray_ForEach_lambda_9adff059(void *self, LinkedRefFunctor &arFunc);
extern void ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(ExtraDataList *self, NativeLinkFunctor &arFunc);
namespace TerminalMenuUtils {
    bool CurrentlyAtTopLevel();
}

extern BGSTerminal *TerminalMenuUtils_pTerminalObj;
extern TESObjectREFR *TerminalMenuUtils_spTerminalRef;
extern BGSTerminal::MenuItem TerminalMenuUtils_holotapeMenuItemHandler;
extern void *TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_vftable;

// The function-local static BSFixedString and its guard, written out (library L0639).
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern void atexit_BSFixedString_QEmptyString_empty();

static __forceinline void ForEachLinkedRef(TESObjectREFR *apRef, Visitor &arFunc)
{
    ExtraDataList *plist = apRef->spExtraList.pPtr;
    ExtraLinkedRef *pextra;
    {
        BSAutoReadLock lock(plist->ExtraRWLock);
        pextra = static_cast<ExtraLinkedRef *>(plist->ExtraData.GetExtraData(0x50));
    }
    if (pextra) {
        bool bcontinue = true;
        LinkedRefFunctor functor = { arFunc, pextra, bcontinue };
        BSTArray_ForEach_lambda_9adff059(pextra->linkedRefA, functor);
    }
}

// src: PC_PDB_2019 0x140bc9aa0
void TerminalMenu::PopulateList()
{
    if (TerminalMenuUtils_pTerminalObj) {
        SetBodyText();
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            new (&BSFixedString_QEmptyString_empty) BSFixedString("");
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        SetDisplayImage(BSFixedString_QEmptyString_empty);
        gfxMenuElements[ELEMENT_MENU_LIST].SetMember("selectedIndex", Scaleform::GFx::Value(-1));
        Scaleform::GFx::Value entryList;
        gfxMenuElements[ELEMENT_MENU_LIST].GetMember("entryList", &entryList);
        entryList.RemoveElements(0);
        MenuItemList.clear();

        BGSTerminal *psourceTerminal = TerminalMenuUtils_pTerminalObj;
        PopulateFunc populateFunc = { this, entryList, psourceTerminal };
        for (auto &item : psourceTerminal->MenuItemA) {
            if (TerminalMenu_lambda_592d46bb_operator_call(&populateFunc, item) != 1)
                break;
        }

        if (TerminalMenuUtils_spTerminalRef && TerminalMenuUtils::CurrentlyAtTopLevel()) {
            TerminalAlreadyAddedFunc terminalAlreadyAddedFunc;
            Visitor nativeRefFunc = { this, terminalAlreadyAddedFunc, psourceTerminal, populateFunc };
            ForEachLinkedRef(TerminalMenuUtils_spTerminalRef, nativeRefFunc);
            NativeLinkFunctor visitor = { &TESObjectREFRDef_NativeLinkFunctor_lambda_8a3e806b_vftable, nativeRefFunc };
            ExtraDataList_ForEachLinkedRefChild_TESObjectREFRDef(TerminalMenuUtils_spTerminalRef->spExtraList.pPtr, visitor);

            BGSTerminal *pterminal = TerminalMenuUtils_pTerminalObj;
            if (pterminal && (TerminalMenuUtils_holotapeMenuItemHandler.cFlags & 0x20) && TerminalMenuUtils_holotapeMenuItemHandler.pUnk10) {
                psourceTerminal = pterminal;
                TerminalMenu_lambda_592d46bb_operator_call(&populateFunc, TerminalMenuUtils_holotapeMenuItemHandler);
            }
        }

        gfxMenuElements[ELEMENT_MENU_LIST].Invoke("InvalidateData");
        SetElementVisibility(ELEMENT_MENU_LIST, true);
        menuObj.Invoke("StartTimer");
    }
}
