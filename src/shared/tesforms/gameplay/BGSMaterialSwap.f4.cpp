// Functions of shared/tesforms/gameplay/BGSMaterialSwap in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"
#include "shared/FormFactoryBase.h"

// @f4 0x1402d6ad0  shared/tesforms/gameplay/BGSMaterialSwap.cpp:318
namespace ns_BGSMaterialSwap_GetColorRemappingIndex {
extern const float real_7f7fffff;

void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // BSCRC32::GenerateCRC


struct Entry
{
    BSFixedString texture;      // 0x00
    float fRemappingIndex;      // 0x08
};

struct MapEntry
{
    BSFixedString key;          // 0x00
    Entry value;                // 0x08
    MapEntry* next;             // 0x18: null when the slot is empty
};

class BGSMaterialSwap
{
public:
    char pad00[0x2c];
    uint32_t capacity;          // 0x2c
    char pad30[8];
    MapEntry* sentinel;         // 0x38
    char pad40[8];
    MapEntry* entries;          // 0x48

    float GetColorRemappingIndex(const BSFixedString& arcBaseMaterial) const;

    MapEntry* Find(const BSFixedString& key, uint32_t hash) const
    {
        MapEntry* result = 0;
        if (entries)
        {
            MapEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key.pData == key.pData)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

};

// src: PC_PDB_2019 0x1402d6ad0
float BGSMaterialSwap::GetColorRemappingIndex(const BSFixedString& arcBaseMaterial) const
{
    Entry kentry;
    kentry.fRemappingIndex = real_7f7fffff;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, (uint64_t)arcBaseMaterial.pData, 0);
    MapEntry* found = Find(arcBaseMaterial, hash);
    if (found)
        kentry = found->value;
    return kentry.fRemappingIndex;
}
}   // namespace ns_BGSMaterialSwap_GetColorRemappingIndex

// @f4 0x1402d6cf0  shared/tesforms/gameplay/BGSMaterialSwap.cpp:264
// The script context id of the running thread.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's script context id for the life of a scope.
class Unknown_ContextScope {
public:
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~Unknown_ContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// A form; only the type byte is used here.  src: modding community (TESForm::formType at 0x1A)
struct Unknown_Form {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

// The event this handler receives.
struct Unknown_Event {
    Unknown_Form* form;
    uint32_t flags;
};

// A position in an Unknown_List.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Form** pos) : pos(pos) {}

    Unknown_Form** pos;
};

// A BSTArray of forms.
struct Unknown_List {
    Unknown_Form** Data() { return static_cast<Unknown_Form**>(allocator.data); }
    Unknown_Iterator begin()
    {
        Unknown_Form** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Form** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator(last);
    }
    uint32_t IndexOf(Unknown_Iterator it) { return (uint32_t)(it.pos - Data()); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Unknown_Form*));
            --base.size;
        }
    }

    Unknown_Iterator Erase(const Unknown_Iterator& pos)
    {
        uint32_t index = IndexOf(pos);
        RemoveAt(index);
        if (base.size == 0) {
            return Unknown_Iterator(0);
        }
        Unknown_Iterator result(Data() + index);
        return Unknown_Iterator(result);
    }


    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Keeps a list of forms of one type in step with add/remove events; the class is not identified yet.
class Unknown {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual Unknown_List* Unk50();
    virtual void Unk58();
    virtual void Unk60();

    void BGSMaterialSwap_ModMaterialSwaps(const Unknown_Event& event);
};

// Mode 0 replaces the list with the form, mode 1 removes the form, mode 2 adds it; an emptied list is reported.
void Unknown::BGSMaterialSwap_ModMaterialSwaps(const Unknown_Event& event)
{
    Unknown_Form* form = event.form;
    if (form && form->formType == 0x91) {
        Unknown_ContextScope scope(0x57);
        Unknown_List* list = Unk50();
        if (!list && (event.flags & 0x1800) != 0x800) {
            Unk60();
            list = Unk50();
        }
        if (list) {
        switch (int(event.flags >> 11 & 3)) {
        case 1:
            for (Unknown_Iterator it = list->begin(); it.pos != list->end().pos;) {
                if (*it.pos == form) {
                    it = list->Erase(it);
                } else {
                    ++it.pos;
                }
            }
            break;
        case 0:
            list->Clear();
            // fall through
        case 2: {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
            uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(Unknown_Form*));
            if (index != 0xFFFFFFFF) {
                Unknown_Form** slot = &list->Data()[index];
                if (slot) {
                    *slot = form;
                }
            }
            break;
        }
        default:
            break;
        }
        if (list->base.size == 0) {
            Unk58();
        }
        }
    }
}

// @f4 0x1402d6f00  shared/tesforms/gameplay/BGSMaterialSwap.cpp:114
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSMaterialSwap_lambda_8b297e85_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS


// The material-swap pattern lambda, written out as the closure class the compiler generates: its three captures and its call operator.

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class BGSMaterialSwap
{
public:
    struct Entry
    {
        BSFixedString swapPattern;
    };
};

// Q14: the engine's array template (destructor through Clear, subscript through QBuffer); its exact inline bodies decide
// the operand order of the element loads in the matching loop.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::QBuffer())[aiIndex]; }

    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* pItems = static_cast<T*>(Allocator::QBuffer()) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i)
            pItems[i].~T();
    }

    void Clear(bool abFreeMemory)
    {
        if (Allocator::QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t Add(const T& aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        if (uiIndex != -1)
        {
            T* element = &(*this)[uiIndex];
            if (element)
                *element = aItem;
        }
        return uiIndex;
    }

    T* AddNew()
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::QAllocSize(), sizeof(T));
        return &(*this)[uiIndex];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

namespace WildCard
{
    bool Match(const char* text, const char* pattern, unsigned int flags);
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
const char* BSstristr(const char* haystack, const char* needle);

class lambda_8b297e853be91dc3c22f6b8186142a5b
{
public:
    const BSFixedString& arcBase;
    BSFixedString& arcSwap;
    bool& bfound;

    BSContainer::ForEachResult operator()(const BSFixedString& arcBasePattern, const BGSMaterialSwap::Entry& arkData) const;
};

// src: PC_PDB_2019 0x1402d6f00
BSContainer::ForEachResult lambda_8b297e853be91dc3c22f6b8186142a5b::operator()(const BSFixedString& arcBasePattern, const BGSMaterialSwap::Entry& arkData) const
{
    const char* pcBaseText = arcBase.QString();

    if (arcBasePattern.QLength() != 0 && WildCard::Match(pcBaseText, arcBasePattern.QString(), 0))
    {
        if (strchr(arkData.swapPattern.QString(), '*') == nullptr)
        {
            arcSwap = arkData.swapPattern;
            bfound = true;
        }
        else
        {
            char cswapText[260];
            char cbasePatternText[260];
            char ctempBuf[260];

            BSScrapArray<const char*> basePatternTokensA;
            BSScrapArray<const char*> swapPatternTokensA;

            char* pnextTok;

            FormatTextBuffer(cbasePatternText, 260, arcBasePattern.QString());

            const char delim[2] = "*";

            bool bTrailingStar = arcBasePattern.QLength() != 0 && cbasePatternText[arcBasePattern.QLength() - 1] == '*';

            if (arcBasePattern.QLength() != 0 && cbasePatternText[0] == '*')
            {
                if (const char** ppToken = basePatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            char* token = strtok_s(cbasePatternText, delim, &pnextTok);

            while (token != nullptr)
            {
                if (token == nullptr)
                    break;

                size_t tokenLen = strlen(token);
                char* tokenCopy = static_cast<char*>(MemoryManager::Instance().Allocate(tokenLen + 1, 0, false));
                FormatTextBuffer(tokenCopy, tokenLen + 1, token);
                basePatternTokensA.Add(tokenCopy);

                token = strtok_s(nullptr, delim, &pnextTok);
                if (token == nullptr && !bTrailingStar)
                    break;

                if (const char** ppToken = basePatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            FormatTextBuffer(cswapText, 260, arkData.swapPattern.QString());

            bTrailingStar = arkData.swapPattern.QLength() != 0 && cswapText[arkData.swapPattern.QLength() - 1] == '*';

            if (arcBasePattern.QLength() != 0 && cbasePatternText[0] == '*')
            {
                if (const char** ppToken = swapPatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            token = strtok_s(cswapText, delim, &pnextTok);

            while (token != nullptr)
            {
                if (token == nullptr)
                    break;

                size_t tokenLen = strlen(token);
                char* tokenCopy = static_cast<char*>(MemoryManager::Instance().Allocate(tokenLen + 1, 0, false));
                FormatTextBuffer(tokenCopy, tokenLen + 1, token);
                swapPatternTokensA.Add(tokenCopy);

                token = strtok_s(nullptr, delim, &pnextTok);
                if (token == nullptr && !bTrailingStar)
                    break;

                if (const char** ppToken = swapPatternTokensA.AddNew())
                    *ppToken = nullptr;
            }

            bool bMismatch = false;
            cswapText[0] = '\0';

            for (uint32_t i = 0; !bMismatch && i < basePatternTokensA.size; ++i)
            {
                const char* baseToken = basePatternTokensA[i];

                if (baseToken != nullptr)
                {
                    if (BSstristr(pcBaseText, baseToken) == pcBaseText)
                    {
                        if (i < swapPatternTokensA.size)
                            strcat_s(cswapText, 260, swapPatternTokensA[i]);

                        pcBaseText += strlen(baseToken);
                    }
                    else
                    {
                        bMismatch = true;
                    }
                }
                else
                {
                    const char* found;

                    if (i < basePatternTokensA.size - 1)
                    {
                        // Q14: the next token read into a named local first (sets the registers of this load)
                        const char* nextToken = basePatternTokensA[i + 1];
                        found = BSstristr(pcBaseText, nextToken);
                        if (found == nullptr)
                            bMismatch = true;
                    }
                    else
                    {
                        found = pcBaseText + strlen(pcBaseText);
                    }

                    if (!bMismatch)
                    {
                        size_t prefixLen = strlen(pcBaseText) - strlen(found);
                        strncpy_s(ctempBuf, prefixLen + 1, pcBaseText, prefixLen);
                        ctempBuf[prefixLen] = '\0';
                        strcat_s(cswapText, 260, ctempBuf);
                        pcBaseText = found;
                    }
                }
            }

            if (!bMismatch)
            {
                if (swapPatternTokensA.size == basePatternTokensA.size + 1)
                    strcat_s(cswapText, 260, swapPatternTokensA[swapPatternTokensA.size - 1]);

                arcSwap << cswapText;
                bfound = true;
            }
        }
    }

    return bfound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_BGSMaterialSwap_lambda_8b297e85_operator_call
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1402d7c80  bscore/BSTScatterTable.h:1611
struct BSStringPool_Entry;


namespace BGSMaterialSwap
{
struct Entry
{
    BSFixedString cSwapMaterial;
    float fColorRemappingIndex;
};
}

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage
{
    TKey Key;
    TValue Value;

    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
};

// src: PC_PDB_2019 0x1402d7c80
BSTScatterTableDefaultKVStorage<BSFixedString, BGSMaterialSwap::Entry>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BGSMaterialSwap::Entry& aValue)
    : Key(aKey), Value(aValue)
{
}

// @f4 0x1402d7d80  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_ctor {
// The constructor of ConcreteObjectFormFactory<BGSMaterialSwap, 145, 111, 4>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 145 (0x91); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSMaterialSwap;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<BGSMaterialSwap, 145, 111, 4>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_ctor

// @f4 0x1402d7f90
namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_dtor {
// The destructor of ConcreteFormFactory<BGSMaterialSwap, 145>: clears the factory slot of form type 145 (0x91), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMaterialSwap;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSMaterialSwap, 145>::ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSMaterialSwap_145_111_4_dtor

// @f4 0x142b62600
namespace ns_atexit_sMaterialSwapFactory {
// Destroys the global ConcreteFormFactory<BGSMaterialSwap, 145>: clears the factory slot of form type 145 (0x91), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSMaterialSwap;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSMaterialSwap (form type 145).
extern ConcreteFormFactory<BGSMaterialSwap, 145> sMaterialSwapFactory;

// Destroys the global factory at shutdown.
void atexit_sMaterialSwapFactory()
{
    sMaterialSwapFactory.ConcreteFormFactory<BGSMaterialSwap, 145>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sMaterialSwapFactory
