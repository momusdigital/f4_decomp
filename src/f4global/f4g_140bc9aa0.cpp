#include "BSTArray.h"
#include "BSExtraData.h"
#include "TESObjectREFR.h"
#include "BSReadWriteLock.h"
#include <new>
#include <stdlib.h>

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
struct BSTArrayIterator {
    T *pCurrent;
    explicit BSTArrayIterator(T *p) : pCurrent(p) {}
    T &operator*() const { return *pCurrent; }
    BSTArrayIterator &operator++() { ++pCurrent; return *this; }
    bool operator!=(const BSTArrayIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};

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

class BaseExtraList {
public:
    BSExtraData *pHead;
    BSExtraData **ppTail;
    unsigned char *pFlags;
    BSExtraData *GetExtraData(unsigned char acType) const;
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

extern void FUN_141b10930(BSReadWriteLock *self);
extern void FUN_141b10bf0(BSReadWriteLock *self);

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            FUN_141b10bf0(pLock);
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

extern int FUN_140bce460(PopulateFunc *self, const BGSTerminal::MenuItem &arItem);
extern int FUN_140bcfad0(void *self, LinkedRefFunctor &arFunc);
extern void FUN_14008e440(ExtraDataList *self, NativeLinkFunctor &arFunc);
namespace TerminalMenuUtils {
    bool CurrentlyAtTopLevel();
}

extern BGSTerminal *DAT_145a68c38;
extern TESObjectREFR *DAT_145a68e40;
extern BGSTerminal::MenuItem DAT_145a68e18;
extern void *DAT_142d27100;

// The function-local static BSFixedString and its guard, written out (library L0639).
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern void FUN_142b57d10();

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
        FUN_140bcfad0(pextra->linkedRefA, functor);
    }
}

// src: PC_PDB_2019 0x140bc9aa0
void TerminalMenu::PopulateList()
{
    if (DAT_145a68c38) {
        SetBodyText();
        if (!(DAT_1458d4178 & 1)) {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(FUN_142b57d10);
        }
        SetDisplayImage(DAT_1458d4170);
        gfxMenuElements[ELEMENT_MENU_LIST].SetMember("selectedIndex", Scaleform::GFx::Value(-1));
        Scaleform::GFx::Value entryList;
        gfxMenuElements[ELEMENT_MENU_LIST].GetMember("entryList", &entryList);
        entryList.RemoveElements(0);
        MenuItemList.clear();

        BGSTerminal *psourceTerminal = DAT_145a68c38;
        PopulateFunc populateFunc = { this, entryList, psourceTerminal };
        for (auto &item : psourceTerminal->MenuItemA) {
            if (FUN_140bce460(&populateFunc, item) != 1)
                break;
        }

        if (DAT_145a68e40 && TerminalMenuUtils::CurrentlyAtTopLevel()) {
            TerminalAlreadyAddedFunc terminalAlreadyAddedFunc;
            Visitor visitor = { this, terminalAlreadyAddedFunc, psourceTerminal, populateFunc };
            ForEachLinkedRef(DAT_145a68e40, visitor);
            NativeLinkFunctor nativeRefFunc = { &DAT_142d27100, visitor };
            FUN_14008e440(DAT_145a68e40->spExtraList.pPtr, nativeRefFunc);

            BGSTerminal *pterminal = DAT_145a68c38;
            if (pterminal && (DAT_145a68e18.cFlags & 0x20) && DAT_145a68e18.pUnk10) {
                psourceTerminal = pterminal;
                FUN_140bce460(&populateFunc, DAT_145a68e18);
            }
        }

        gfxMenuElements[ELEMENT_MENU_LIST].Invoke("InvalidateData");
        SetElementVisibility(ELEMENT_MENU_LIST, true);
        menuObj.Invoke("StartTimer");
    }
}
