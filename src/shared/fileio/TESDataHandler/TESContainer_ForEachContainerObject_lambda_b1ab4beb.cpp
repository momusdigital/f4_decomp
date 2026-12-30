#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include "shared/ContainerObject.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <unsigned int Bits, unsigned int Flags>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;

    bool operator==(BSUntypedPointerHandle aOther) const {
        return uiHandle == aOther.uiHandle;
    }
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { this->uiHandle = arOther.uiHandle; }
    BSPointerHandle& operator=(const BSPointerHandle& arOther) {
        this->uiHandle = arOther.uiHandle;
        return *this;
    }
};

class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetOriginalReference() const;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }
};

class TESBoundObject : public TESForm {};


class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};


class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    template <class Functor>
    BSContainer::ForEachResult ForEachContainerObject(const Functor& arFunc);
};



class TESObjectREFR : public TESForm {
public:
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    OBJ_REFR data;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;

struct DuplicateReferenceVisitor {
    TESObjectREFR* pReference;
    bool bFound;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOriginalReference;

    bool CheckOriginal(const BGSInventoryItem& arItem) {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const BGSInventoryItem::Stack* pStack = arItem.spStackData.get();
             eResult == BSContainer::kContinue && pStack;
             pStack = pStack->spNextStack.get()) {
            hOriginalReference = pStack->spExtra->GetOriginalReference();
            eResult = hOriginalReference.uiHandle == BSUntypedPointerHandle_21_5_hNull ? BSContainer::kContinue : BSContainer::kStop;
        }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOriginal(hOriginalReference);
        return hOriginal == pReference->GetHandle();
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) {
        bFound = (arItem.pObject == pReference->data.pObjectReference) && CheckOriginal(arItem);
        return bFound ? BSContainer::kStop : BSContainer::kContinue;
    }
};

struct ContainerReferenceVisitor {
    BGSInventoryItem& rItem;
    DuplicateReferenceVisitor& rFunctor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& rCurrent = rItem;
            rCurrent.pObject = apEntry->pObject;
            if (rCurrent.spStackData.pPtr) {
                rCurrent.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            }
            eResult = rFunctor(rItem);
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x140120d30
template <>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerReferenceVisitor>(const ContainerReferenceVisitor& arFunc) {
    using namespace BSContainer;
    ForEachResult eResult = kContinue;
    for (uint32_t uiIndex = 0; uiIndex < uiNumContainerObjects; ++uiIndex) {
        eResult = arFunc(pContainerObjectsA[uiIndex]);
        if (eResult != kContinue) {
            uiIndex = uiNumContainerObjects;
        }
    }
    return eResult;
}
