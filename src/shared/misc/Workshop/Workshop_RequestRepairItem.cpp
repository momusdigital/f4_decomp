#include "f4_common.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include <string.h>
#include "shared/HandleManager.h"

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

// shared/tesforms/world/tesobjectrefr.h:367  (size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // virtual list not emitted: no vftable symbol for TESObjectREFR in the symbol map
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    unsigned char pad_010c[0x4];

    const char* GetDisplayFullName();
};


class Actor;
class TESBoundObject;
class IMessageBoxCallback;

extern const char str_empty[];
extern const char str_s_u[];
extern const char* Workshop_sWorkshopRepairItemPrompt_uValue_str;
extern const char* Workshop_sWorkshopCannotRepairItemPrompt_uValue_str;
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer) {
    const unsigned int iBits = arHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arSmartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != iIndex) {
            arHandle.iBits = 0;
            arSmartPointer = 0;
        }
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer) {
    const unsigned int iBits = arHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arSmartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != iIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hPlacementItem;
extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Workshop_hSharedWorkshopContainer;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair {
union SharedVal {
    unsigned int i;
    float f;
};
}

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() {
        ++pItem;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class A>
inline BSTArrayIterator<const T> begin(const BSTArray<T, A>& arArray) {
    return BSTArrayIterator<const T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data));
}
template <class T, class A>
inline BSTArrayIterator<const T> end(const BSTArray<T, A>& arArray) {
    return BSTArrayIterator<const T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}
template <class T, class A>
inline BSTArrayIterator<T> begin(BSTArray<T, A>& arArray) {
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : arArray.data);
}
template <class T, class A>
inline BSTArrayIterator<T> end(BSTArray<T, A>& arArray) {
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : arArray.data + arArray.size);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class BGSConstructibleObject : public TESForm {
public:
    template <class F>
    void ForEachComponent(F& arFunctor) const {
        if (pRequiredItemA) {
            const RequiredItemArray& kArray = *pRequiredItemA;
            for (BSTArrayIterator<const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > it = begin(kArray), itEnd = end(kArray); it != itEnd; ++it) {
                if (!arFunctor((*it).first, (*it).second.i))
                    break;
            }
        }
    }

    unsigned char pad020[0x50 - 0x20];
    RequiredItemArray* pRequiredItemA;
};

class TESFullName {
public:
    static const char* GetFullName(const TESForm* apForm);
};

class PlayerCharacter {
public:
    static bool IsGodMode();
};

void* ResolveExtraOrBaseReferenceData(const void* apRef);
int FormatTextBuffer(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

enum WARNING_TYPES {
    WARNING_TYPES_DEFAULT = 0x1a
};

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

class MessageMenuManager {
public:
    void CreateOKMessage(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, bool abNoPause);
    void CreateYesNoMessage(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, bool abNoPause, bool abDefaultNo);
};

extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_MessageMenuManager;

// The checked lambda of RequestRepairItem: whether the shared container holds enough of a component.
struct lambda_0c7c8bb89cd00506b9e868a4b338ae87 {
    bool& bFirst;
    NiPointer<TESObjectREFR>& spContainer;
    bool& bEnough;
    unsigned int& iCount;

    unsigned int operator()(TESForm* apForm, unsigned int auiCount) const;
};

// The message lambda of RequestRepairItem: appends a missing component to the message.
struct RepairMessageFunctor {
    NiPointer<TESObjectREFR>& spContainer;
    char* pMessage;
};
unsigned int Workshop_lambda_6ce5cb09_operator_call(const RepairMessageFunctor* apFunctor, TESForm* apForm, unsigned int auiCount);

struct RepairMessageCall {
    RepairMessageFunctor& rFunctor;
    unsigned int operator()(TESForm* apForm, unsigned int auiCount) const { return Workshop_lambda_6ce5cb09_operator_call(&rFunctor, apForm, auiCount); }
};

// The cost lambda of RequestRepairItem: appends each component and its repair cost to the message.
struct RepairCostFunctor {
    bool& bFreeBuild;
    char (&cmessage)[1024];

    unsigned int operator()(TESForm* apForm, unsigned int auiCount) const {
        if (apForm && auiCount) {
            unsigned int uiCount;
            if (bFreeBuild) {
                uiCount = 0;
            } else {
                float fCount = static_cast<float>(auiCount) * Workshop_fWorkshopRepairComponentMult_uValue_str;
                fCount = fCount >= 1.0f ? fCount : 1.0f;
                uiCount = static_cast<unsigned int>(fCount);
            }
            char cbuffer[256];
            FormatTextBuffer(cbuffer, 256, str_s_u, TESFullName::GetFullName(apForm), uiCount);
            strcat_s(cmessage, 1024, cbuffer);
        }
        return 1;
    }
};

namespace Workshop {
struct ContextData;

class RequestRepairCallback : public IMessageBoxCallback {
public:
    RequestRepairCallback(TESObjectREFR& arRef, BGSConstructibleObject* apRecipe);

    static void* operator new(size_t auiSize) throw() { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    unsigned char pad08[0x8];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRepairRef;
    const BGSConstructibleObject* pRecipe;
};

bool ItemNeedsRepair(const TESObjectREFR* apRef);
BGSConstructibleObject* GetRecipe(unsigned int auiFormID);
bool FreeBuild();
void CancelActiveEdit(const ContextData& arContext);
bool RequestRepairItem(const ContextData& arContext);
}

// src: PC_PDB_2019 0x1402139a0
bool Workshop::RequestRepairItem(const ContextData& arContext) {
    bool bResult = false;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hPlacementItem, spref);
    if (ItemNeedsRepair(spref.m_pObject)) {
        TESObjectREFR* pRef = spref.m_pObject;
        Actor* pActor = (pRef->cFormType == 0x41) ? reinterpret_cast<Actor*>(pRef) : 0;
        TESForm* pBase;
        if (pActor)
            pBase = static_cast<TESForm*>(ResolveExtraOrBaseReferenceData(pRef));
        else
            pBase = reinterpret_cast<TESForm*>(pRef->data.pObjectReference);
        BGSConstructibleObject* pRecipe = GetRecipe(pBase->iFormID);
        if (pRecipe) {
            bool freeBuild = PlayerCharacter::IsGodMode() || FreeBuild();
            NiPointer<TESObjectREFR> spworkshopsharedcont;
            BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hContainer = Workshop_hSharedWorkshopContainer;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(static_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >&>(hContainer), spworkshopsharedcont);
            bool bCanRepair = freeBuild;
            if (!bCanRepair) {
                bool bFirst = true;
                bool bEnough = true;
                unsigned int iCount = 0xffffffff;
                if (spworkshopsharedcont.m_pObject) {
                    lambda_0c7c8bb89cd00506b9e868a4b338ae87 kCheck = {bFirst, spworkshopsharedcont, bEnough, iCount};
                    pRecipe->ForEachComponent(kCheck);
                    if (bEnough && iCount != 0 && iCount != 0xffffffff)
                        bCanRepair = true;
                }
            }
            if (bCanRepair) {
                char cmessage[1024];
                const char* pFormat = Workshop_sWorkshopRepairItemPrompt_uValue_str;
                FormatTextBuffer(cmessage, 1024, pFormat, pRef->GetDisplayFullName());
                RepairCostFunctor kCost = {freeBuild, cmessage};
                pRecipe->ForEachComponent(kCost);
                IMessageBoxCallback* pCallback = new RequestRepairCallback(*pRef, pRecipe);
                BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateYesNoMessage(str_empty, cmessage, pCallback, WARNING_TYPES_DEFAULT, false, false);
            } else {
                char cmessage[1024];
                const char* pFormat = Workshop_sWorkshopCannotRepairItemPrompt_uValue_str;
                FormatTextBuffer(cmessage, 1024, pFormat, pRef->GetDisplayFullName());
                RepairMessageFunctor kFunctor = {spworkshopsharedcont, cmessage};
                RepairMessageCall kCall = {kFunctor};
                pRecipe->ForEachComponent(kCall);
                BSTSingletonSDMBase_pinstanceS_MessageMenuManager->CreateOKMessage(str_empty, cmessage, 0, WARNING_TYPES_DEFAULT, false);
            }
            CancelActiveEdit(arContext);
            bResult = true;
        }
    }
    return bResult;
}
