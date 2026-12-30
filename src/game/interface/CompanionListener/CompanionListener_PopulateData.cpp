#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/CompanionMenuEnabled.h"

template <class T> class NiPointer
{
  public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset()
    {
        if (ptr)
        {
            NiPointer previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    NiPointer& operator=(T* p)
    {
        if (ptr != p)
        {
            T* old = ptr;
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

struct HandleEntry
{
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The handle is mutable because a stale entry clears its bits.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ReferenceHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    if (aHandle.iBits)
    {
        unsigned index = aHandle.iBits & 0x1fffff;
        unsigned age = aHandle.iBits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    }
    else
        spSmartPointerOut.reset();
    return spSmartPointerOut.ptr != 0;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
  public:
    T* pPtr;
    const BSTSmartPointer& operator=(T* apRhs)
    {
        T* old = pPtr;
        if (apRhs != old)
        {
            if (apRhs)
                _InterlockedIncrement(&apRhs->refCount);
            pPtr = apRhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

template <class CharT, int N, class Pol> class BSStringT
{
  public:
    CharT* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
    bool Set(const CharT* apString, uint64_t auiMaxLen);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class ExtraDataList
{
  public:
    TBO_InstanceData* GetInstanceData() const;
};

// Slot one of the keyword interface takes the reference's instance data.
struct KeywordVirtuals
{
    void (*destructor)();
    bool (*HasKeyword)(const IKeywordFormBase*, const BGSKeyword*, const TBO_InstanceData*);
};

static __forceinline bool HasKeyword(const TESObjectREFR* base, const BGSKeyword* keyword,
                                     const ExtraDataList* list)
{
    const IKeywordFormBase* form = base;
    TBO_InstanceData* data = list->GetInstanceData();
    return (*reinterpret_cast<const KeywordVirtuals* const*>(form))->HasKeyword(form, keyword, data);
}
static __forceinline bool IsAvailable(const TESObjectREFR* ref, const BGSKeyword* pKeyword)
{
    return !pKeyword || !HasKeyword(ref, pKeyword, ref->spExtraList.pPtr);
}

class IMultiActivateUser;
class MultiActivateManager
{
  public:
    enum BUTTON_INDEX
    {
        kCommand,
        kCancel,
        kTrade,
        kTalk
    };
    struct ButtonInfo
    {
        BSString TextStr;
        BSTSmartPointer<IMultiActivateUser> spCallbackObj;
        BUTTON_INDEX eButtonIndex;
        bool IsEnabled;
    };
};

class IMultiActivateUser
{
  public:
    virtual ~IMultiActivateUser();
    long refCount;
    virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex,
                              MultiActivateManager::ButtonInfo& aData) = 0;
};

template <class Event> class BSTValueEventSource
{
  public:
    virtual ~BSTValueEventSource();
    bool OptionalValue;
    bool hasValue;
    BSSpinLock DataLock;
};

class CompanionListener : public IMultiActivateUser
{
  public:
    const char* pCommandText;
    BSTValueEventSource<CompanionMenuEnabled> _IsEnabled;
    virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex,
                              MultiActivateManager::ButtonInfo& aData);
};

extern ReferenceHandle CompanionListener_CurrCompanion;
extern BGSKeyword* CompanionDisableMenuCommandDO_SC_pForm;
extern BGSKeyword* CompanionDisableMenuTradeDO_SC_pForm;
extern BGSKeyword* CompanionDisableMenuDialogueDO_SC_pForm;

// src: PC_PDB_2019 0x1409ffa60
void CompanionListener::PopulateData(MultiActivateManager::BUTTON_INDEX aIndex,
                                     MultiActivateManager::ButtonInfo& aData)
{
    if (_IsEnabled.OptionalValue)
    {
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(CompanionListener_CurrCompanion, spref);
        aData.spCallbackObj = this;
        switch (aIndex)
        {
        case MultiActivateManager::kCommand:
            aData.TextStr.Set(pCommandText, 0);
            aData.IsEnabled = IsAvailable(spref.ptr, CompanionDisableMenuCommandDO_SC_pForm);
            break;
        case MultiActivateManager::kCancel:
            aData.TextStr.Set("$CANCEL", 0);
            aData.IsEnabled = true;
            break;
        case MultiActivateManager::kTrade:
            aData.TextStr.Set("$TRADE", 0);
            aData.IsEnabled = IsAvailable(spref.ptr, CompanionDisableMenuTradeDO_SC_pForm);
            break;
        case MultiActivateManager::kTalk:
            aData.TextStr.Set("$TALK", 0);
            aData.IsEnabled = IsAvailable(spref.ptr, CompanionDisableMenuDialogueDO_SC_pForm);
            break;
        default:
            aData.spCallbackObj = 0;
            break;
        }
    }
}
