#include "f4_common.h"
#include "BSFixedString.h"

class NiAVObject;

bool operator==(const BSFixedString& arLeft, const char* apRight);

// src: PC_PDB_2019 (class name).  Reasoned layout: the editor ID is virtual slot 0x1d0 / 8.
class TESForm {
public:
    virtual ~TESForm();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24(); virtual void V25();
    virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29(); virtual void V30();
    virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40();
    virtual void V41(); virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45();
    virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49(); virtual void V50();
    virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const;  // 1D0
};

class TESImageSpaceModifier : public TESForm {
};

template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
template <class T>
class BSTArray {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(uiSize == 0 ? 0 : pData); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;             // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// Reasoned layout: only the image space modifier list.
class TESDataHandler {
public:
    char pad000[0x920];
    BSTArray<TESImageSpaceModifier*> kImageSpaceModifiers;  // 920
};

extern TESDataHandler* DAT_1458cf080;     // TESDataHandler singleton
extern const float DAT_142c48d60;         // 1.0f

// src: PC_PDB_2019 (class name)
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apIMod, float afStrength, NiAVObject* apTarget);
    static ImageSpaceModifierInstanceForm* Trigger(const BSFixedString& arIModName);
};

// src: PC_PDB_2019 0x1403969c0
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::Trigger(const BSFixedString& arIModName)
{
    TESImageSpaceModifier* pIMod = nullptr;
    BSTArray<TESImageSpaceModifier*>& rList = DAT_1458cf080->kImageSpaceModifiers;
    auto current = rList.begin();
    const auto last = rList.end();
    for (; current != last; ++current) {
        TESImageSpaceModifier* pCurrent = *current;
        if (pCurrent && arIModName == pCurrent->GetFormEditorID()) {
            pIMod = pCurrent;
            break;
        }
    }
    return Trigger(pIMod, DAT_142c48d60, nullptr);
}
