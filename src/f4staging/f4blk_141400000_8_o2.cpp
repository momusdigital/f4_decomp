// src/f4staging/f4blk_141400000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x141408110
namespace f4m_141408110 {
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5A();
    virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E();
    virtual void Unk6F(); virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77(); virtual void Unk78();
    virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D();
    virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80(); virtual void Unk81(); virtual void Unk82();
    virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C();
    virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F(); virtual void Unk90(); virtual void Unk91();
    virtual void Unk92();
    virtual NiPoint3 GetBoundMin() const;  // slot 0x93
    virtual NiPoint3 GetBoundMax() const;  // slot 0x94
};

namespace BSScript
{
    class IVirtualMachine;
}

namespace PapyrusObjectReference
{
    // Papyrus native ObjectReference.GetWidth: extent of the reference's bounds along x.
    float GetWidth(BSScript::IVirtualMachine& vm, uint32_t stackID, TESObjectREFR* reference);  // src: STRING "GetWidth"
}

float PapyrusObjectReference::GetWidth(BSScript::IVirtualMachine& vm, uint32_t stackID, TESObjectREFR* reference)
{
    return reference->GetBoundMax().x - reference->GetBoundMin().x;
}
}   // namespace f4m_141408110

// @f4 0x141408160
namespace f4m_141408160 {
uint64_t FUN_14141f340(uint64_t, uint64_t);

uint32_t FUN_141408160(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    uint8_t outputValue2;
    outputValue1 = reinterpret_cast<uintptr_t>(&outputValue2);
    outputValue2 = 0;
    FUN_14141f340(arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint8_t value4 = outputValue2;
    return static_cast<uint32_t>(value4);
}
}   // namespace f4m_141408160

// @f4 0x1414081a0
namespace f4m_1414081a0 {
extern "C" {
    bool FUN_14008b0d0(void* param);
}

void FUN_1414081a0(void* self, void* param) {
    bool result = FUN_14008b0d0(param);
    void* target = *(void**)self;
    ((uint8_t*)target)[0] = (uint8_t)result;
}
}   // namespace f4m_1414081a0

// @f4 0x141408480
namespace f4m_141408480 {
class BGSKeyword;
class TBO_InstanceData;

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (TESActorBase)
class TESActorBase : public TESBoundObject
{
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

// src: PC_PDB_2019 (BGSKeywordForm)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    unsigned int uiNumKeywords;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    TESActorBase* GetLevCreaOriginalBase() const;
    TBO_InstanceData* GetInstanceData() const;
    bool HasKeyWordOnAlias(const BGSKeyword* apKeyword) const;
    bool ApplyKeywordOverrides(const BGSKeyword& arKeyword, bool abHasKeyword) const;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        virtual ~Stack();

        unsigned int uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
class BSTObjectArenaScrapAllocBase
{
public:
    void* pScrapHeap;
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// src: PC_PDB_2019 (BSTObjectArena<const BGSKeyword*,BSTObjectArenaScrapAlloc,32>)
template <class T, class Allocator, int N> class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T kItems[N];
        Page* pNext;
    };

    struct Iterator
    {
        Iterator(const Iterator& aRhs) : pCurrPos(aRhs.pCurrPos), pCurrPage(aRhs.pCurrPage) {}

        bool operator!=(const Iterator& aRhs) const { return pCurrPos != aRhs.pCurrPos; }
        T& operator*() const { return *pCurrPos; }
        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= pCurrPage->kItems + N)
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = pCurrPage->kItems;
            }
            return *this;
        }

    private:
        friend class BSTObjectArena;
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        T* pCurrPos;
        Page* pCurrPage;
    };

    Iterator begin() const
    {
        return (pCurrHeadPos == pCurrAddPos) ? end() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->kItems + N) && pCurr->pNext)
            pPos = reinterpret_cast<char*>(pCurr->pNext->kItems);
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<const BGSKeyword*, BSTObjectArenaScrapAlloc, 32> KeywordArena;

// Tests each keyword against one inventory stack.  src: PC_PDB_2019 (HasKeywordsImpl inventory lambda)
struct HasStackKeywordsVisitor
{
    void FUN_141408480(const BGSInventoryItem& aItem, const BGSInventoryItem::Stack& aStack) const;

    bool& retVal;
    const KeywordArena& aKeywords;
};

// <lambda_15176b79d9197eb1540083fe5aad869a>::operator()
// src: PC_PDB_2019 0x141408480
void HasStackKeywordsVisitor::FUN_141408480(const BGSInventoryItem& aItem, const BGSInventoryItem::Stack& aStack) const
{
    const ExtraDataList* pExtra = aStack.spExtra.get();
    const TESForm* pForm = pExtra->GetLevCreaOriginalBase();
    if (!pForm)
        pForm = aItem.pObject;
    const BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(pForm);
    const TBO_InstanceData* pInstanceData = pExtra->GetInstanceData();
    const KeywordArena& kKeywords = aKeywords;
    for (KeywordArena::Iterator kIter = kKeywords.begin(), kEnd = kKeywords.end(); kIter != kEnd; ++kIter)
    {
        const BGSKeyword* pKeyword = *kIter;
        if (pKeywordForm)
            retVal = pKeywordForm->HasKeyword(pKeyword, pInstanceData);
        if (!retVal)
            retVal = pExtra->HasKeyWordOnAlias(pKeyword);
        retVal = pExtra->ApplyKeywordOverrides(*pKeyword, retVal);
        if (retVal)
            break;
    }
}
}   // namespace f4m_141408480

// @f4 0x141408880
namespace f4m_141408880 {
char* FUN_1413f00d0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141408880(char* arg0, char* arg1, char* arg2)
{
    if (arg2 != 0) {
        uint8_t value1 = *reinterpret_cast<uint8_t*>((arg2 + 0x1A));
        if (value1 == 4) {
            char* value2 = *reinterpret_cast<char**>(arg0);
            char* result3 = FUN_1413f00d0(value2);
            if (result3 != 0) {
                *reinterpret_cast<char**>(result3) = arg2;
            }
        }
    }
    return 1;
}
}   // namespace f4m_141408880

// @f4 0x141408a30
namespace f4m_141408a30 {
struct ICachedErrorMessage
{
    void* vftable; // +0x0
    const char* message; // +0x8
    BSFixedString cached; // +0x10
};

namespace BSScript
{
class ErrorLogger
{
public:
    enum Severity
    {
        kError = 2
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

private:
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();
    virtual void UnidentifiedSlot21();
    virtual void UnidentifiedSlot22();
    virtual void UnidentifiedSlot23();
    virtual void UnidentifiedSlot24();
    virtual void UnidentifiedSlot25();
    virtual void UnidentifiedSlot26();
    virtual void UnidentifiedSlot27();
    virtual void UnidentifiedSlot28();
    virtual void UnidentifiedSlot29();
    virtual void UnidentifiedSlot30();
    virtual void UnidentifiedSlot31();
    virtual void UnidentifiedSlot32();
    virtual void UnidentifiedSlot33();
    virtual void UnidentifiedSlot34();
    virtual void UnidentifiedSlot35();
    virtual void UnidentifiedSlot36();
    virtual void UnidentifiedSlot37();
    virtual void UnidentifiedSlot38();
    virtual void UnidentifiedSlot39();
    virtual void UnidentifiedSlot40();
    virtual void UnidentifiedSlot41();
    virtual void UnidentifiedSlot42();
    virtual void UnidentifiedSlot43();
    virtual void UnidentifiedSlot44();
    virtual void UnidentifiedSlot45();
    virtual void UnidentifiedSlot46();
    virtual void UnidentifiedSlot47();
    virtual void UnidentifiedSlot48();
    virtual void UnidentifiedSlot49();
    virtual void UnidentifiedSlot50();
    virtual void UnidentifiedSlot51();
    virtual void UnidentifiedSlot52();
    virtual void UnidentifiedSlot53();
    virtual void UnidentifiedSlot54();
    virtual void UnidentifiedSlot55();
    virtual void UnidentifiedSlot56();
    virtual void UnidentifiedSlot57();
    virtual void UnidentifiedSlot58();
    virtual void UnidentifiedSlot59();

    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        ErrorLogger::Severity severity) const;

public:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
        unsigned int stackID, ErrorLogger::Severity severity) const;
};
}

extern "C" bool FUN_1401f3ca0(void*, void*);
extern "C" void FUN_14270a120(void*) throw();
extern "C" void FUN_141b41ca0(void*);
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_14270a140(void*);
extern char DAT_142da86c8[];
extern unsigned char DAT_142d8dce0[];

bool FUN_141408a30(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void* apSelf, void* arg1)
{
    bool hasLocationRefType = false;
    if (arg1)
        hasLocationRefType = FUN_1401f3ca0(apSelf, arg1);
    else
    {
        ICachedErrorMessage error;
        FUN_14270a120(&error);
        error.vftable = DAT_142d8dce0;
        error.message = DAT_142da86c8;
        FUN_141b41ca0(&error.cached);
        apVM->PostCachedErrorToLogger(error, auiStackID, BSScript::ErrorLogger::kError);
        FUN_141b41e60(&error.cached);
        FUN_14270a140(&error);
    }
    return hasLocationRefType;
}
}   // namespace f4m_141408a30

// @f4 0x141408ad0
namespace f4m_141408ad0 {
void FUN_140153f80(char*, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_141408ad0(void* p0, void* p1, char* p2, uint8_t p3)
{
    FUN_140153f80(p2, p3);
    char* v2 = *reinterpret_cast<char**>(p2);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(p2))[13](p2, 1);
}
}   // namespace f4m_141408ad0

// @f4 0x141408b90
namespace f4m_141408b90 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_141408b90(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*)>(value1))[140](value1);
        bool value4 = result3 != 0;
        return value4;
    }
    return false;
}
}   // namespace f4m_141408b90

// @f4 0x141408bc0
namespace f4m_141408bc0 {
namespace BSScript { class IVirtualMachine; }

namespace GameScript {

namespace {
bool RecursiveParentSearch(unsigned int auiParentID, TESObjectREFR* apChild);
}

// src: STRING "IsActivateChild" (native function of the script class ObjectReference)
bool mem_ObjectReference_IsActivateChild(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, TESObjectREFR* apChild)
{
    return apChild ? RecursiveParentSearch(apRef->iFormID, apChild) : false;
}

}
}   // namespace f4m_141408bc0

// @f4 0x141408be0
namespace f4m_141408be0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_14040c6d0(void*, void*, void*);

void FUN_141408be0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_14040c6d0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141408be0

// @f4 0x141408bf0
namespace f4m_141408bf0 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    volatile long packedCount;

    void Release()
    {
        if ((_InterlockedDecrement(&packedCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    uint8_t formHeader[0x20];
    ReferenceCount count;
};

struct ResolvedReference
{
    Reference* pointer;

    void Release()
    {
        if (pointer)
            pointer->count.Release();
    }
};

struct ConditionSource;
struct TimedReferenceList;

bool FUN_14047bc70(ConditionSource* source, uint32_t key, bool includePending);
uint32_t* FUN_1400b96a0(const TimedReferenceList* list, uint32_t* result, uint32_t key);
bool FUN_140023870(const uint32_t* handle, Reference** result);

struct ReferenceSearch
{
    ConditionSource* source;
    TimedReferenceList* timedReferences;
    uint8_t found;

    uint32_t FUN_141408bf0(uint32_t key);
};

uint32_t ReferenceSearch::FUN_141408bf0(uint32_t key)
{
    found = (found || FUN_14047bc70(source, key, true)) ? 1 : 0;
    if (!found && timedReferences)
    {
        uint32_t handle;
        const uint32_t* selected = FUN_1400b96a0(timedReferences, &handle, key);
        ResolvedReference reference = { 0 };
        FUN_140023870(selected, &reference.pointer);
        found = reference.pointer != 0;
        reference.Release();
    }
    return !found;
}
}   // namespace f4m_141408bf0

// @f4 0x141408ca0
namespace f4m_141408ca0 {
struct ReadWriteLock
{
    uint64_t lockData;
};

void FUN_141b10930(ReadWriteLock* lock) throw();
void FUN_141b10bf0(ReadWriteLock* lock) throw();

// Holds a read lock for the scope.
struct ReadLocker
{
    explicit ReadLocker(ReadWriteLock* l) : lock(l) { FUN_141b10930(lock); }
    ~ReadLocker()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    ReadWriteLock* lock;
};

struct ExtraData;
struct ProcessData;

// Extra data list (ExtraDataList): the entries and their lock.
struct ExtraDataList
{
    uint64_t unk00;
    uint8_t entries[0x18];  // 0x08
    ReadWriteLock lock;     // 0x20
};

// Reference whose process and extra data are inspected.
struct InspectedActor
{
    uint8_t headerData[0xe0];
    ProcessData* process;     // 0xe0
    uint8_t pade8[0x18];
    ExtraDataList* extra;     // 0x100
};

// Visitor state: the actor, its extra entry of type 0x7e, and the result.
struct ProcessVisitor
{
    InspectedActor* actor;
    ExtraData* extraEntry;  // 0x08
    bool found;             // 0x10
};

bool FUN_14047c9a0(InspectedActor* actor);
ExtraData* FUN_140080680(void* entries, uint8_t type) throw();
void FUN_14141d5f0(ProcessData* process, ProcessVisitor* visitor) throw();

// Runs the process visitor over the actor (with its type-0x7e extra data unless told to skip it) under the extra-data lock.
bool FUN_141408ca0(void* context, void* unused, InspectedActor* actor, bool skipExtra)
{
    if (FUN_14047c9a0(actor))
    {
        ReadWriteLock* lock = &actor->extra->lock;
        ProcessData* process = actor->process;
        ReadLocker locker(lock);
        ExtraData* entry;
        if (skipExtra)
        {
            entry = 0;
        }
        else
        {
            ExtraDataList* extra = actor->extra;
            ReadLocker entryLocker(&extra->lock);
            entry = FUN_140080680(extra->entries, 0x7e);
        }
        ProcessVisitor visitor = { actor, entry, false };
        FUN_14141d5f0(process, &visitor);
        return visitor.found;
    }
    return false;
}
}   // namespace f4m_141408ca0

// @f4 0x141408d80
namespace f4m_141408d80 {
extern "C" bool FUN_14047c9a0(void* self);
extern "C" bool FUN_14047bc70(void* self, uint32_t a, uint8_t b);

extern "C" bool FUN_141408d80(void* self, uint32_t a, void* obj, uint32_t c, uint8_t d)
{
    if (FUN_14047c9a0(obj)) {
        if (FUN_14047bc70(obj, c, d)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141408d80

// @f4 0x141408dd0
namespace f4m_141408dd0 {
template <unsigned A, unsigned B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class U>
class BSPointerHandle {
public:
    uint32_t handle;
};

class TESForm {
public:
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    char pad1b[0xe0 - 0x1b];
    TESForm* pBaseObject;   // 0xe0
};

class Actor : public TESObjectREFR {
public:
    bool IsInDialogue() const { return ((flags >> 3) & 1) == 1; }

    char pad[0x440 - sizeof(TESObjectREFR)];
    uint32_t flags;         // 0x440
};

class MenuTopicManager {
public:
    char pad00[0x14];
    uint32_t speakerHandle; // 0x14
};

extern MenuTopicManager* DAT_1458ceb30;

class IVirtualMachine;

// src: PC_PDB_2019 0x141408dd0
bool FUN_141408dd0(IVirtualMachine* apVM, unsigned int auiStackID, TESObjectREFR* apSelf)
{
    Actor* actor = apSelf->formType == 0x41 ? (Actor*)apSelf : 0;
    bool result = false;
    if (actor)
        result = actor->IsInDialogue();
    else if (apSelf->pBaseObject->formType == 0x1c)
    {
        uint32_t speaker = DAT_1458ceb30->speakerHandle;
        result = speaker == apSelf->GetHandle().handle;
    }
    return result;
}
}   // namespace f4m_141408dd0

// @f4 0x141408e40
namespace f4m_141408e40 {
void FUN_1400b7e30(void*);
void* FUN_14047fee0(void*);

void FUN_141408e40(void*, void*, void* object)
{
    void* result = FUN_14047fee0(object);
    if (result != 0) {
        FUN_1400b7e30(result);
    }
}
}   // namespace f4m_141408e40

// @f4 0x141408e70
namespace f4m_141408e70 {
struct FUN_141408e70_Data
{
    uint8_t unk00[0x10];
    uint8_t flag : 1; // 0x10
    uint8_t unkHigh : 7;
};

struct FUN_141408e70_Ref;
FUN_141408e70_Data* FUN_14047fee0(FUN_141408e70_Ref* ref);

// Reasoned: whether the reference's data has flag bit 0 (0x10) set.
bool FUN_141408e70(void* unused1, void* unused2, FUN_141408e70_Ref* ref)
{
    FUN_141408e70_Data* data = FUN_14047fee0(ref);
    if (data)
        return data->flag;
    return false;
}
}   // namespace f4m_141408e70

// @f4 0x141408ea0
namespace f4m_141408ea0 {
void* FUN_14047fcc0(void* reference);
bool FUN_1400dea40(void* marker);
void FUN_141359110(void* reference, const char* message, void* vm, uint32_t stackID, int severity);

// Script native (src: STRING "is not a marker"): forwards to FUN_1400dea40 for the reference's marker,
// or reports that the reference is not a marker.
bool FUN_141408ea0(void* vm, uint32_t stackID, void* reference)
{
    void* marker = FUN_14047fcc0(reference);
    if (marker)
        return FUN_1400dea40(marker);
    FUN_141359110(reference, "is not a marker", vm, stackID, 2);
    return false;
}
}   // namespace f4m_141408ea0

// @f4 0x141408f10
namespace f4m_141408f10 {
namespace BSScript { class IVirtualMachine; }
class Actor;
class TESObjectREFR
{
public:
    bool IsAnOwner(const Actor* apActor, bool abUseFaction, bool abRequiresOwner) const;
};

namespace GameScript {

// src: STRING "IsOwnedBy" (native function of the script class ObjectReference)
bool mem_ObjectReference_IsOwnedBy(BSScript::IVirtualMachine*, unsigned int, TESObjectREFR* apRef, Actor* apOwner)
{
    return apRef->IsAnOwner(apOwner, true, true);
}

}
}   // namespace f4m_141408f10

// @f4 0x141408f30
namespace f4m_141408f30 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1401f2f60(void*, void*, void*);

void FUN_141408f30(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1401f2f60(apArg3, apArg2, apArg3);
}
}   // namespace f4m_141408f30

// @f4 0x141408f40
namespace f4m_141408f40 {
uint64_t FUN_14141f410(uint64_t, uint64_t);

uint32_t FUN_141408f40(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    uint8_t outputValue2;
    outputValue1 = reinterpret_cast<uintptr_t>(&outputValue2);
    outputValue2 = 0;
    FUN_14141f410(arg3, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint8_t value4 = outputValue2;
    return static_cast<uint32_t>(value4);
}
}   // namespace f4m_141408f40

// @f4 0x141408f80
namespace f4m_141408f80 {
extern "C" {
    bool FUN_1400989a0(void* param);
}

void FUN_141408f80(void* self, void* param) {
    bool result = FUN_1400989a0(param);
    void* target = *(void**)self;
    ((uint8_t*)target)[0] = (uint8_t)result;
}
}   // namespace f4m_141408f80

// @f4 0x141408fb0
namespace f4m_141408fb0 {
struct VirtualMachine;

// Query block the helper fills in: a zeroed 64-bit field, two floats, then a flag and a spare byte.
struct RadioQuery {
    uint64_t field_00;
    float field_08;
    float field_0c;
    bool isRadioOn;
    uint8_t field_11;
};

extern float DAT_142c48d60;

bool FUN_14047d3b0(void* object, RadioQuery* query);
void FUN_141359110(void* form, const char* message, VirtualMachine* virtualMachine, unsigned int stackId, int severity);

// Papyrus native: true when the reference is a radio receiver that is switched on.
bool FUN_141408fb0(VirtualMachine* virtualMachine, unsigned int stackId, void* self)
{
    RadioQuery query;
    query.field_00 = 0;
    query.field_08 = 0.0f;
    query.field_0c = DAT_142c48d60;
    query.isRadioOn = true;
    query.field_11 = 0;
    if (FUN_14047d3b0(self, &query)) {
        return query.isRadioOn;
    }
    FUN_141359110(self, "is not a radio receiver", virtualMachine, stackId, 2);
    return false;
}
}   // namespace f4m_141408fb0
