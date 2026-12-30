#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "OBJ_REFR.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"

class BGSMessage;
class TESFile;
class TESObjectCELL;
namespace BSStringPool {
    class Entry;
}

// The engine's interned string handle, with the members used here (BSFixedString.h is flag-only and has no operator==).
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

    BSStringPool::Entry* pData;   // 0x0
};

// The engine's growable string (PDB_2019 layout); only the text is used here.
template <class T, int N, class Policy>
class BSStringT
{
public:
    // src: reasoned name (the empty text when no buffer is allocated)
    operator const T*() const { return pString ? pString : ""; }

    T*             pString;   // 0x0
    unsigned short sLen;      // 0x8
    unsigned short sMaxLen;   // 0xA
};

// The base-object classes (members not used here).
class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
};

// A reference (only the members used here; PDB_2019 offsets).
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const char* GetDisplayFullName();

    unsigned char pad_0030[0x88];
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
};


// One slot of the handle table: the handle bits (index age, in-use flag) and the object.
struct BSPointerHandleManagerEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class M> class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const BSPointerHandleManagerEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!((rEntry.uiBits >> 26) & 1) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (arSmartPointer->NiRefObject::GetRefCount() >> 11) != uiIndex)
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

class TESQuest;

// A quest alias (PDB_2019 layout; slot names from BGSRefAlias's overrides).
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(TESQuest* apQuest);
    virtual const BSFixedString& QType() const;

    BSFixedString  AliasName;      // 0x08
    TESQuest*      pOwningQuest;   // 0x10
    unsigned int   uiAliasID;      // 0x18
    unsigned int   uiFlags;        // 0x1C
    unsigned short eFillType;      // 0x20
};

class BGSRefAlias : public BGSBaseAlias
{
};

class TESQuest : public TESForm
{
public:
    BGSBaseAlias* GetAlias(const BSFixedString& arAliasName) const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

// src: map name TESForm::GetFormByNumericID (not declared by the shared TESForm.h)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: a plain iterator struct (no destructor) with null begin and end for an empty array, as the matched range loops
    struct const_iterator
    {
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T* operator->() const { return pEntry; }
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const T* pEntry;
    };
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
};

// A quest instance's text values (PDB_2019 layout; only the alias strings are used here).
class BGSQuestInstanceText
{
public:
    struct StringData
    {
        unsigned int uiAliasID;          // 0x0
        unsigned int uiFullNameFormID;   // 0x4
    };

    // src: reasoned name (the form whose name the alias shows). Q14: an inline helper with one exit; the same loop
    // written in GetAliasText lays the blocks out differently.
    TESForm* GetAliasForm(unsigned int auiAliasID) const
    {
        TESForm* pForm = 0;
        for (BSTArray<StringData, BSTArrayHeapAllocator>::const_iterator it = StringDataA.begin(), itEnd = StringDataA.end(); it != itEnd; ++it)
        {
            if (it->uiAliasID == auiAliasID)
            {
                pForm = TESForm_GetFormByNumericID(it->uiFullNameFormID);
                break;
            }
        }
        return pForm;
    }

    unsigned int                                    uiID;          // 0x00
    BSTArray<StringData, BSTArrayHeapAllocator>     StringDataA;   // 0x08
};

class ExtraTextDisplayData
{
public:
    static void ParseDisplayName(BSStringT<char, -1, DynamicMemoryManagementPol>& arResult, const BGSMessage& arMessage, const TESBoundObject* apObject, const TESQuest* apQuest, unsigned int auiInstance);
};

extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;
extern BSFixedString PlayerLabel;   // src: PC_PDB_2019 data name PlayerLabel
extern BSFixedString CurrentNameSubTag;   // src: PC_PDB_2019 data name CurrentNameSubTag
extern TESObjectREFR* pPlayer_2;   // the player (map: NiPointer<PlayerCharacter> pPlayer)

const BGSMessage* BGSRefAlias_QDisplayName(const BGSRefAlias* apAlias);

struct InstanceDataParserFunc
{
    const char* GetAliasText(const char* apSubTag, const char* apLabel);

    const TESQuest*                                 pQuest;        // 0x00
    const BGSQuestInstanceText*                     pTextData;     // 0x08
    BSStringT<char, -1, DynamicMemoryManagementPol> ValueString;   // 0x10
};

// src: PC_PDB_2019 0x140576790
// Gives the text of one alias tag in a quest's instance text.
const char* InstanceDataParserFunc::GetAliasText(const char* apSubTag, const char* apLabel)
{
    const char* pText = 0;
    TESForm* pForm = 0;
    const BGSBaseAlias* pAlias = 0;
    BSFixedString label(apLabel);
    if (label == PlayerLabel)
    {
        pForm = pPlayer_2->data.pObjectReference;
    }
    else if (pTextData)
    {
        pAlias = pQuest->GetAlias(label);
        if (pAlias)
            pForm = pTextData->GetAliasForm(pAlias->uiAliasID);
    }
    const BGSRefAlias* pRefAlias = 0;
    if (pAlias && (pAlias->QType() == BGSRefAlias_Type || pAlias->QType() == BGSRefAlias_CollType))
        pRefAlias = static_cast<const BGSRefAlias*>(pAlias);
    BSFixedString subtag(apSubTag);
    if (!apSubTag)
    {
        if (pRefAlias && BGSRefAlias_QDisplayName(pRefAlias))
        {
            const TESBoundObject* pObject = 0;
            if (pForm && pForm->IsBoundObject())
                pObject = static_cast<TESBoundObject*>(pForm);
            ExtraTextDisplayData::ParseDisplayName(ValueString, *BGSRefAlias_QDisplayName(pRefAlias), pObject, pQuest, pTextData->uiID);
            pText = ValueString;
        }
    }
    else if (pRefAlias && CurrentNameSubTag == subtag)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = pQuest->GetAliasedRef(pRefAlias->uiAliasID);
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
        if (spref)
            pText = spref->GetDisplayFullName();
    }
    if (pForm && !pText)
        pText = pForm->GetTextForParsedSubTag(subtag);
    return pText;
}
