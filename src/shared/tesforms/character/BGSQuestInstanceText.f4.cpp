// Functions of shared/tesforms/character/BGSQuestInstanceText in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSFixedString.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSLocation.h"
#include "enums/BSContainer.h"

// @f4 0x140574be0  shared/tesforms/character/BGSQuestInstanceText.cpp:136
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSQuestInstanceText_CreateInstanceData {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayConstIterator<T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& arVisitor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = arVisitor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};


class TESGlobal;

class TESQuest
{
public:
    bool HasJournalEntry() const;

    char pad00[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;    // 0x70
    char pad88[0x2a8 - 0x88];
    BSTArray<TESGlobal*>* pTextGlobalA;   // 0x2A8
};

class BGSQuestInstanceText
{
public:
    struct StringData;
    struct GlobalValueData;

    BGSQuestInstanceText(unsigned int auiID) : uiID(auiID), usJournalStage(0), ucJournalStageItem(0) {}

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    static BGSQuestInstanceText* CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID);
    void AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    void AddGlobal(const TESGlobal* apGlobal);

    unsigned int uiID;
    BSTArray<StringData> StringDataA;
    BSTArray<GlobalValueData> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
};

// Visits a quest's text aliases and text globals, building the instance text on the first one.  src: symbol map (name)
struct QuestInstanceDataCollectFunc
{
    // @f4-second-body 0x140576330
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias)
    {
        if (apAlias) {
            bool bStoresText = (apAlias->uiFlags >> 8) & 1;    // src: reasoned (flag 0x100: the alias fills quest text)
            if (bStoresText) {
                AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6c), false, 0, 0);
                if (!pInstanceData)
                    pInstanceData = new BGSQuestInstanceText(uiInstanceID);
                pInstanceData->AddAlias(apAlias, pQuest);
            }
        }
        return BSContainer::kContinue;
    }

    // @f4-second-body 0x140576400
    BSContainer::ForEachResult operator()(const TESGlobal* apGlobal)
    {
        if (apGlobal) {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x6c), false, 0, 0);
            if (!pInstanceData)
                pInstanceData = new BGSQuestInstanceText(uiInstanceID);
            pInstanceData->AddGlobal(apGlobal);
        }
        return BSContainer::kContinue;
    }

    const TESQuest* pQuest;                    // src: reasoned
    unsigned int uiInstanceID;                 // src: reasoned
    BGSQuestInstanceText* pInstanceData;       // src: reasoned
};

// src: PC_PDB_2019 0x140574be0
BGSQuestInstanceText* BGSQuestInstanceText::CreateInstanceData(const TESQuest* apQuest, unsigned int auiInstanceID)
{
    QuestInstanceDataCollectFunc kCollect = { apQuest, auiInstanceID, 0 };
    apQuest->pAliasesA.ForEach(kCollect);
    if (apQuest->pTextGlobalA)
        apQuest->pTextGlobalA->ForEach(kCollect);
    if (!kCollect.pInstanceData && apQuest->HasJournalEntry())
        kCollect.pInstanceData = new BGSQuestInstanceText(auiInstanceID);
    return kCollect.pInstanceData;
}
}   // namespace ns_BGSQuestInstanceText_CreateInstanceData
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140574ee0  shared/tesforms/character/BGSQuestInstanceText.cpp:152
namespace ns_BGSQuestInstanceText_AddAlias {
extern __declspec(thread) int32_t etMemContextS;

struct AllocContextGuard
{
    int32_t m_iPrev;

    explicit AllocContextGuard(int32_t aiContext)
        : m_iPrev(etMemContextS)
    {
        etMemContextS = aiContext;
    }

    ~AllocContextGuard()
    {
        etMemContextS = m_iPrev;
    }
};

class TESQuest;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    BSFixedString AliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
    uint16_t eFillType;

    bool IsOptional() const
    {
        return ((uiFlags >> 1) & 1) != 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
        {
            new (static_cast<T*>(this->data) + uiIndex) T(arItem);
        }
    }
};

class BGSQuestInstanceText
{
public:
    struct StringData
    {
        uint32_t uiAliasID;
        uint32_t uiFullNameFormID;
    };

    struct GlobalValueData
    {
        uint64_t m_unk00;
    };

    uint32_t uiID;
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;
    BSTArray<GlobalValueData, BSTArrayHeapAllocator> ValueDataA;
    uint16_t usJournalStage;
    uint8_t ucJournalStageItem;

    static uint32_t GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    void AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
};

// src: PC_PDB_2019 0x140574ee0
void BGSQuestInstanceText::AddAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest)
{
    AllocContextGuard kAllocContext(0x6c);

    StringData data;
    data.uiAliasID = apAlias->uiAliasID;
    data.uiFullNameFormID = GetFullNameFormIDForAlias(apAlias, apQuest);
    if (data.uiFullNameFormID != 0)
    {
        StringDataA.Add(data);
    }
    else if (!apAlias->IsOptional())
    {
        apAlias->AliasName.QString();
    }
}
}   // namespace ns_BGSQuestInstanceText_AddAlias

// @f4 0x140575090  shared/tesforms/character/BGSQuestInstanceText.cpp:214
namespace ns_BGSQuestInstanceText_GetFullNameFormIDForAlias {
class TESFile;
class TESQuest;



// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale. The game compiles this template
    // member out of line in every file that uses it, and the caller depends on its body being visible: cl can then see
    // that it keeps no pointer to arSmartPointer, so the caller holds the reference in a register across its calls.
    // The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// A quest alias; only what is read here.  src: PC_PDB_2019 (layout)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(TESQuest* apQuest);
    virtual const BSFixedString& QType() const;

    BSFixedString AliasName;      // 0x08
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;       // 0x18
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const;
    BGSLocation* GetAliasedLoc(unsigned int auiAliasID) const;
};

// The type names of a reference alias and of a reference collection alias.
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

// Whether the alias holds references (a reference alias or a reference collection alias).
inline bool IsRefAlias(const BGSBaseAlias* apAlias)
{
    return apAlias && (apAlias->QType().pData == BGSRefAlias_Type.pData || apAlias->QType().pData == BGSRefAlias_CollType.pData);
}

class BGSQuestInstanceText
{
public:
    static unsigned int GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
    static unsigned int GetFullNameFormIDForRef(const TESObjectREFR& arRef);
};

// src: PC_PDB_2019 0x140575090
// The form ID whose full name stands for an alias: the aliased reference's, or else the aliased location's.
unsigned int BGSQuestInstanceText::GetFullNameFormIDForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest)
{
    unsigned int uiFormID = 0;
    if (IsRefAlias(apAlias))
    {
        ObjectRefHandle href = apQuest->GetAliasedRef(apAlias->uiAliasID);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        if (spref)
            uiFormID = GetFullNameFormIDForRef(*spref);
    }
    else
    {
        BGSLocation* pLocation = apQuest->GetAliasedLoc(apAlias->uiAliasID);
        if (pLocation)
            uiFormID = pLocation->iFormID;
    }
    return uiFormID;
}
}   // namespace ns_BGSQuestInstanceText_GetFullNameFormIDForAlias

// @f4 0x140576330  shared/tesforms/character/BGSQuestInstanceText.cpp:63
namespace ns_QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias {
class BGSQuestInstanceText;
class MemoryManager;
class TESQuest;
uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(uint8_t *self,uint8_t *a1);
class BGSQuestInstanceText {
public:
    void AddAlias(BGSBaseAlias const *, TESQuest const *);
};
class MemoryManager {
    friend uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BGSQuestInstanceText_ctor(uint8_t *, uint32_t);

inline bool bit_8(uint32_t f) { return (f >> 8) & 1; }

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias(uint8_t *self,uint8_t *apAlias)
{
    uint8_t *this_00;
    uint64_t v2;

    if ((apAlias != (uint8_t *)0x0) && (bit_8(*(uint32_t *)(apAlias + 0x1c)))) {
        MemoryContextScope ctx0(0x6c);
        if (*(int64_t *)(self + 0x10) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x40, 0, false)));
            v2 = 0;
            *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? BGSQuestInstanceText_ctor(this_00,*(uint32_t *)(self + 8)) : v2);
        }
        ((BGSQuestInstanceText *)(*(uint8_t **)(self + 0x10)))->AddAlias((BGSBaseAlias const *)(apAlias), (TESQuest const *)(*(uint8_t **)self));
    }
    return BSContainer::Continue;
}
}   // namespace ns_QuestInstanceDataCollectFunc_operator_call_BGSBaseAlias

// @f4 0x140576400  shared/tesforms/character/BGSQuestInstanceText.cpp:80
namespace ns_QuestInstanceDataCollectFunc_operator_call_TESGlobal {
class BGSQuestInstanceText;
class MemoryManager;
class TESGlobal;
uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(uint8_t *self,uint8_t *a1);
class BGSQuestInstanceText {
public:
    void AddGlobal(TESGlobal const *);
};
class MemoryManager {
    friend uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(uint8_t *self,uint8_t *a1);
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;
uint64_t BGSQuestInstanceText_ctor(uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t QuestInstanceDataCollectFunc_operator_call_TESGlobal(uint8_t *self,uint8_t *apGlobal)
{
    uint8_t *this_00;
    uint64_t v2;

    if (apGlobal != (uint8_t *)0x0) {
        MemoryContextScope ctx0(0x6c);
        if (*(int64_t *)(self + 0x10) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Allocate(0x40, 0, false)));
            v2 = 0;
            *(uint64_t *)(self + 0x10) = (this_00 != (uint8_t *)0x0 ? BGSQuestInstanceText_ctor(this_00,*(uint32_t *)(self + 8)) : v2);
        }
        ((BGSQuestInstanceText *)(*(uint8_t **)(self + 0x10)))->AddGlobal((TESGlobal const *)(apGlobal));
    }
    return BSContainer::Continue;
}
}   // namespace ns_QuestInstanceDataCollectFunc_operator_call_TESGlobal

// @f4 0x140576af0  shared/tesforms/character/BGSQuestInstanceText.cpp:510
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InstanceDataParserFunc_GetRelationshipText {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFixedString: the interned string and its out-of-line members)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    void* pData;
};


// src: PC_PDB_2019 (BSStringT<char, -1, DynamicMemoryManagementPol>)
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;
    unsigned short usLength;
    unsigned short usBufferLength;
};

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    char cData00[0x1a];
    unsigned char ucFormType;   // 0x1a
};

class TESNPC;

// src: PC_PDB_2019 (Actor::GetNPC)
class Actor
{
public:
    TESNPC* GetNPC() const;
};


// src: PC_PDB_2019 (TESQuest::GetAlias)
class TESQuest
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arName) const;
};

// src: PC_PDB_2019 (BGSRelationship: the parent NPC at 0x20)
class BGSRelationship
{
public:
    static const BGSRelationship* GetRelationship(const TESNPC* apNPC1, const TESNPC* apNPC2);
    const char* GetParentAssociationLabel() const;
    const char* GetChildAssociationLabel() const;

    char cData00[0x20];
    TESNPC* pParent;   // 0x20
};

extern BSFixedString PlayerLabel;   // "Player"
extern Actor* pPlayer_2;          // the player

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++() { ++pCurrent; return *this; }
        const T& operator*() const { return *pCurrent; }

        const T* pCurrent;
    };

    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BGSQuestInstanceText: which form fills each alias at 0x08; field names assumed)
struct BGSQuestInstanceText
{
    struct AliasForm
    {
        unsigned int uiAliasID;
        unsigned int uiFormID;
    };

    char cData00[8];
    BSTArray<AliasForm, BSTArrayHeapAllocator> AliasFormsA;   // 0x08
};

// Finds the entry of an alias.
struct FindAliasFormVisitor
{
    BSContainer::ForEachResult operator()(const BGSQuestInstanceText::AliasForm& arEntry)
    {
        if (arEntry.uiAliasID == uiAliasID)
        {
            pForm = TESForm::GetFormByNumericID(arEntry.uiFormID);
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    unsigned int uiAliasID;
    TESForm* pForm;
};

// src: PC_PDB_2019 (InstanceDataParserFunc: the quest, its instance data, the text being built)
struct InstanceDataParserFunc
{
    const char* GetRelationshipText(const char* apSubTag, const char* apLabel);

    // The NPC a name stands for: the player, or the NPC that fills the quest alias of that name.
    __forceinline void GetNPCForName(const BSFixedString& arName, TESNPC*& arpNPC) const
    {
        if (arName.pData == PlayerLabel.pData)
        {
            arpNPC = pPlayer_2->GetNPC();
        }
        else if (pTextData)
        {
            const BGSBaseAlias* pAlias = pQuest->GetAlias(arName);
            if (pAlias)
            {
                FindAliasFormVisitor kFinder = { pAlias->uiAliasID, 0 };
                pTextData->AliasFormsA.ForEach(kFinder);
                if (kFinder.pForm && kFinder.pForm->ucFormType == 0x2d)
                {
                    arpNPC = reinterpret_cast<TESNPC*>(kFinder.pForm);
                }
            }
        }
    }

    const TESQuest* pQuest;                                     // 0x00
    const BGSQuestInstanceText* pTextData;                      // 0x08
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;   // 0x10
};

// The label of the relationship between the two NPCs a quest text names (the player or an alias), seen from the first.
// src: PC_PDB_2019 0x140576af0
const char* InstanceDataParserFunc::GetRelationshipText(const char* apSubTag, const char* apLabel)
{
    const char* pLabel = 0;
    TESNPC* pFirst = 0;
    const BSFixedString subtag(apSubTag);
    GetNPCForName(subtag, pFirst);
    TESNPC* pSecond = 0;
    const BSFixedString label(apLabel);
    GetNPCForName(label, pSecond);
    const BGSRelationship* pRelationship = BGSRelationship::GetRelationship(pFirst, pSecond);
    if (pRelationship)
    {
        pLabel = pRelationship->pParent == pFirst ? pRelationship->GetParentAssociationLabel() : pRelationship->GetChildAssociationLabel();
    }
    return pLabel;
}
}   // namespace ns_InstanceDataParserFunc_GetRelationshipText
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
