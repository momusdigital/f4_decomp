#include "f4_common.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "TESForm.h"
#include "shared/BSTArrayIterator.h"


bool operator==(const BSFixedString& arLeft, const char* apRight);


class TESImageSpaceModifier : public TESForm {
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

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;     // TESDataHandler singleton
extern const float real_3f800000;         // 1.0f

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
    BSTArray<TESImageSpaceModifier*>& rList = BSTSingletonSDMBase_pinstanceS_TESDataHandler->kImageSpaceModifiers;
    auto current = rList.begin();
    const auto last = rList.end();
    for (; current != last; ++current) {
        TESImageSpaceModifier* pCurrent = *current;
        if (pCurrent && arIModName == pCurrent->GetFormEditorID()) {
            pIMod = pCurrent;
            break;
        }
    }
    return Trigger(pIMod, real_3f800000, nullptr);
}
