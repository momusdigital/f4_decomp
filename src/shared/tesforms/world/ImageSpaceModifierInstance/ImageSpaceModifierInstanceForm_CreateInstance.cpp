// ImageSpaceModifierInstanceForm::CreateInstance
// src: PC_PDB_2019 0x140396710

#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"

bool operator==(const BSFixedString& arLhs, const char* apRhs);   // 0x141b42020

__forceinline void* __cdecl operator new(size_t aSize) {
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}
void __cdecl operator delete(void* apMem) throw();

class NiAVObject;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObj = nullptr) : m_pObject(apObj) {}
    T* m_pObject;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    T* begin() { if (!size) return nullptr; return static_cast<T*>(data); }
    T* end() { if (!size) return nullptr; return static_cast<T*>(data) + size; }
};

class TESImageSpaceModifier : public TESForm {
public:
};

struct TESDataHandler {
    uint8_t pad000[0x920];
    BSTArray<TESForm*> pFormArrayIMAD;   // 0x920
};

extern "C" {
    extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
}

class NiObject : public NiRefObject {
protected:
    NiObject();   // 0x141b94ee0
};

class ImageSpaceModifierInstance : public NiObject {
public:
    ImageSpaceModifierInstance(float afStrength, NiAVObject* apTarget)
        : fStrength(afStrength)
        , spTarget(apTarget)
        , pAgeFlags(nullptr) {}

    virtual ~ImageSpaceModifierInstance();

    float fStrength;                 // 0x10
    NiPointer<NiAVObject> spTarget;  // 0x18
    void* pAgeFlags;                 // 0x20
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {
public:
    ImageSpaceModifierInstanceForm(TESImageSpaceModifier* apMod, float afStrength, NiAVObject* apTarget)
        : ImageSpaceModifierInstance(afStrength, apTarget)
        , pImageSpaceMod(apMod)
        , pLastImageSpaceMod(nullptr)
        , fLastStrength(0)
        , spField40(nullptr)
        , uiField48(0) {}

    virtual ~ImageSpaceModifierInstanceForm();

    static ImageSpaceModifierInstanceForm* CreateInstance(const BSFixedString& arName);

    TESImageSpaceModifier* pImageSpaceMod;       // 0x28
    TESImageSpaceModifier*                  pLastImageSpaceMod;   // 0x30
    uint32_t               fLastStrength;        // 0x38
    NiPointer<NiAVObject>  spField40;            // 0x40
    uint32_t               uiField48;            // 0x48
};

// Creates an ImageSpaceModifierInstanceForm matching the given editor ID.
// src: PC_PDB_2019 0x140396710
ImageSpaceModifierInstanceForm* ImageSpaceModifierInstanceForm::CreateInstance(const BSFixedString& arIModName) {
    ImageSpaceModifierInstanceForm* pResult = nullptr;
    TESImageSpaceModifier* pFound = nullptr;
    BSTArray<TESForm*>& rArr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->pFormArrayIMAD;
    TESForm** it = rArr.begin();
    TESForm** end = rArr.end();
    if (it != end) {
        for (; it != end; ++it) {
            TESForm* pForm = *it;
            if (pForm && arIModName == pForm->GetFormEditorID()) {
                pFound = static_cast<TESImageSpaceModifier*>(pForm);
                break;
            }
        }
        pResult = nullptr;
        if (pFound) {
            pResult = new ImageSpaceModifierInstanceForm(pFound, 1.0f, nullptr);
        }
    }
    return pResult;
}
