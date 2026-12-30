// src/f4staging/f4blk_140030000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14003c3b0
namespace f4m_14003c3b0 {
struct B { void* p0; void* p1; };
struct A { void* ptr; };

extern "C" void FUN_140040d50(void* p, A* a);

uint8_t FUN_14003c3b0(void* p, void* data)
{
    uint8_t result = 0;
    A a;
    B b;
    b.p0 = &result;
    b.p1 = data;
    a.ptr = &b;
    FUN_140040d50(p, &a);
    return result;
}
}   // namespace f4m_14003c3b0

// @f4 0x14003c840
namespace f4m_14003c840 {
struct ExtraData;
struct ReadWriteLock;

void FUN_141b10930(ReadWriteLock* lock) throw();
void FUN_141b10bf0(ReadWriteLock* lock) throw();
ExtraData* FUN_140080680(void* list, uint8_t type) throw();

// Holds a read lock for its lifetime.
struct ScopedReadLock
{
    ScopedReadLock(ReadWriteLock* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ScopedReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

    ReadWriteLock* lock;
};

// Extra-data list of an object: the entries at 0x08 and their lock at 0x20.
struct ExtraDataList
{
    uint8_t headerData[0x08];
    uint8_t entries[0x18];  // 0x08
    uint8_t lock[0x08];     // 0x20
};

// Object whose extra-data list sits at 0x100.
struct ListOwner
{
    uint8_t headerData[0x100];
    ExtraDataList* extraList;  // 0x100
};

// The query: the object to inspect and the two values the visitor matches against.
struct CountQuery
{
    ListOwner* owner;
    void* firstKey;   // 0x08
    void* secondKey;  // 0x10
};

// Visitor state handed to the walk over the extra data.
struct CountVisitor
{
    uint32_t* count;
    void* firstKey;   // 0x08
    void* secondKey;  // 0x10
    bool* stop;       // 0x18
};

void FUN_140041080(ExtraData* data, CountVisitor** visitor);

// Counts the matching entries of the object's type 0x35 extra data; zero when it has none.
uint32_t FUN_14003c840(CountQuery* query)
{
    ExtraDataList* extraList = query->owner->extraList;
    ExtraData* data;
    {
        ScopedReadLock lock(reinterpret_cast<ReadWriteLock*>(extraList->lock));
        data = FUN_140080680(extraList->entries, 0x35);
    }
    if (data)
    {
        bool stop = false;
        uint32_t count = 0;
        CountVisitor visitor = { &count, query->firstKey, query->secondKey, &stop };
        CountVisitor* visitorRef = &visitor;
        FUN_140041080(data, &visitorRef);
        return count;
    }
    return 0;
}
}   // namespace f4m_14003c840

// @f4 0x14003c8f0
namespace f4m_14003c8f0 {
struct BSReadWriteLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

void FUN_141b10930(BSReadWriteLock* lock) throw(); // lock for read
void FUN_141b10bf0(BSReadWriteLock* lock) throw(); // unlock read

struct BSReadLocker {
    BSReadLocker(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }
    ~BSReadLocker()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }
    BSReadWriteLock* lock;
};


struct ExtraDataList14003c8f0 {
    void* unk00;
    void* data;           // 08
    void* unk10;
    void* unk18;
    BSReadWriteLock lock; // 20
};

struct ExtraOwner14003c8f0 {
    char unk00[0x100];
    ExtraDataList14003c8f0* extraList; // 100
};

BSExtraData* FUN_140080680(void* data, uint8_t type) throw();

struct ExtraHolder14003c8f0 {
    int ApplyExtraData();

    ExtraOwner14003c8f0* owner;
};

int FUN_14003bae0(BSExtraData* extra, ExtraHolder14003c8f0* holder);

// src: reasoned name (looks up extra data type 0x35 under the list's read lock and applies it)
int ExtraHolder14003c8f0::ApplyExtraData()
{
    ExtraDataList14003c8f0* list = owner->extraList;
    BSExtraData* extra;
    {
        BSReadLocker locker(&list->lock);
        extra = FUN_140080680(&list->data, 0x35);
    }
    if (extra) {
        return FUN_14003bae0(extra, this);
    }
    return 0;
}
}   // namespace f4m_14003c8f0

// @f4 0x14003c970
namespace f4m_14003c970 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// Thread-local allocation tag at .tls + 0x9c0.
extern __declspec(thread) int DAT_146a8c9c0;

void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
void FUN_141b0f450(void* aBuffer, void* aFence);

struct Form {
    uint8_t pad_00[0x12];
    uint8_t formType;
};

void* FUN_14003b7f0(void* aMemory, Form* aForm);

// Saves the thread-local allocation tag on construction.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = aTag; }
};

// BGSObjectInstanceExtra::MakeCopy  // src: PDB 1.10.155
void* FUN_14003c970(Form* aForm)
{
    AllocationTagScope scope(0x5e);

    if (aForm->formType == 0x35)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }

        void* memory = FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
        if (memory)
        {
            void* result = FUN_14003b7f0(memory, aForm);
            DAT_146a8c9c0 = scope.saved;
            return result;
        }
    }

    DAT_146a8c9c0 = scope.saved;
    return 0;
}
}   // namespace f4m_14003c970

// @f4 0x14003ca20
namespace f4m_14003ca20 {
extern "C" void* FUN_140152c90();

void* FUN_14003ca20()
{
    void* result = nullptr;
    void* p = FUN_140152c90();
    if (p && *(uint8_t*)((char*)p + 0x1a) == 0x90)
        result = p;
    return result;
}
}   // namespace f4m_14003ca20

// @f4 0x14003cd00
namespace f4m_14003cd00 {
// addr: 0x14003cd00
// src: reasoned, PC_PDB_2019 0x14003cd00
// BGSObjectInstanceExtra::AlreadyAttached
//
// Walks the fade node's flattened geometry array and reports whether one of
// the geometries already carries this attachment mod at the requested rank.

class BSFixedString_14003cd00;

// Extra data attached to a geometry for one attachment mod.
class NiExtraData_14003cd00 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    unsigned int formID;   // +0x28  the attachment mod's form id
    unsigned char rank;    // +0x2c  the attachment rank
};

class NiObjectNET_14003cd00 {
public:
    // NiObjectNET::GetExtraData
    NiExtraData_14003cd00* FUN_141b97a10(const BSFixedString_14003cd00& arName) const;
};

// One record of BSFadeNode::kGeomArray; the geometry pointer sits at 0x10.
struct FlattenedGeometryData_14003cd00 {
    void* unk00;
    void* unk08;
    NiObjectNET_14003cd00* spGeometry;   // +0x10
    void* unk18;
};

// BSFadeNode::kGeomArray: heap allocator block followed by the element count.
class GeometryArray_14003cd00 {
public:
    FlattenedGeometryData_14003cd00* begin() const { return size == 0 ? nullptr : data; }
    FlattenedGeometryData_14003cd00* end() const { return size == 0 ? nullptr : data + size; }

    FlattenedGeometryData_14003cd00* data;   // +0x00
    unsigned int capacity;                   // +0x08
    unsigned int unk0c;                      // +0x0c
    unsigned int size;                       // +0x10
};

// BSFadeNode: only the geometry array at 0x168 is used here.
class BSFadeNode_14003cd00 {
public:
    char pad000[0x168];
    GeometryArray_14003cd00 kGeomArray;   // +0x168
};

// BGSMod::Attachment::Mod: only the TESForm form id is used here.
class Mod_14003cd00 {
public:
    void* unk00;
    void* unk08;
    unsigned int flags;    // +0x10
    unsigned int formID;   // +0x14
};

extern BSFixedString_14003cd00 DAT_146542bd8;

class BGSObjectInstanceExtra_14003cd00 {
public:
    static char FUN_14003cd00(const BSFadeNode_14003cd00& arRoot, const Mod_14003cd00& arMod, const char* apSuffix);
};

// The result is carried as a byte narrowed from the predicate's integer result.
char BGSObjectInstanceExtra_14003cd00::FUN_14003cd00(const BSFadeNode_14003cd00& arRoot, const Mod_14003cd00& arMod, const char* apSuffix)
{
    unsigned int modID = arMod.formID;
    int rank = apSuffix ? *apSuffix - '0' : 0;

    // Tests one geometry record for extra data naming this mod at this rank.
    auto hasAttachment = [modID, rank](const FlattenedGeometryData_14003cd00& arData) -> int {
        NiObjectNET_14003cd00* pGeometry = arData.spGeometry;
        if (pGeometry) {
            NiExtraData_14003cd00* pExtra = pGeometry->FUN_141b97a10(DAT_146542bd8);
            return pExtra && pExtra->formID == modID && rank == pExtra->rank;
        }
        return 0;
    };

    char found = 0;
    for (FlattenedGeometryData_14003cd00* pGeom = arRoot.kGeomArray.begin(), *pEnd = arRoot.kGeomArray.end(); pGeom != pEnd; ++pGeom) {
        found = (char)hasAttachment(*pGeom);
        if (found)
            break;
    }
    return found;
}
}   // namespace f4m_14003cd00

// @f4 0x14003cdc0
namespace f4m_14003cdc0 {
class TBO_InstanceData;
class TESObject;

template <class CharT, int MaxSize, template <class> class AllocPolicy>
class BSStringT;

template <class CharT>
class DynamicMemoryManagementPol;

template <>
class BSStringT<char, -1, DynamicMemoryManagementPol> {
public:
    bool Set(const char* apText, uint64_t auiLength = 0);

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
};

class TESFullName : public BaseFormComponent {
public:
    virtual unsigned int GetFullNameLength() const;
    virtual const char* GetFullName() const;

    BSFixedString fullName;
};

namespace BGSMod {
namespace Template {
class Item : public TESFullName {
public:
    bool IsCustomName() const { return GetFullNameLength() && !(cFlags & 2); }

    void* pAddonModels;
    uint32_t uiNumAddons;
    uint32_t uiReserved1C;
    void* pKeywordData;
    void* pModEntries;
    uint32_t uiParentIndex;
    uint16_t usLevelMask;
    uint8_t cMinLevel;
    uint8_t cFlags;
};

class Items : public BaseFormComponent {
public:
    BSTArrayHeapAllocator kStorage;
    BSTArrayBase kEntries;

    const Item* GetItem(unsigned int auiIndex) const {
        return auiIndex < kEntries.size ? static_cast<Item* const*>(kStorage.data)[auiIndex] : 0;
    }
};
}
}

class BGSInstanceNamingRules {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apInstanceData, BSString& arOut) const;
};

extern "C" const BaseFormComponent* FUN_140154b40(const TESForm* apForm, unsigned int auiChunkID);

template <class T>
const T* GetFormComp(const TESForm& arForm, unsigned int auiChunkID) {
    return static_cast<const T*>(FUN_140154b40(&arForm, auiChunkID));
}

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    const BGSInstanceNamingRules* GetRules() const { return pNamingRules; }

    const BGSInstanceNamingRules* pNamingRules;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    bool GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apInstanceData, BSString& arOut);

    const BGSMod::Template::Item* LookupTemplateItem(const TESBoundObject& arObject) const {
        if (usItemIndex == 0xFFFF) {
            return 0;
        }
        const BGSMod::Template::Items* pItems = GetFormComp<BGSMod::Template::Items>(arObject, 'TJBO');
        return pItems ? pItems->GetItem(usItemIndex) : 0;
    }

    const void* pValues;
    uint16_t usItemIndex;
};

// src: PC_PDB_2019 0x14003cdc0
bool BGSObjectInstanceExtra::GenerateName(const TESBoundObject& arObject, TBO_InstanceData* apInstanceData, BSString& arOut)
{
    bool bRet = true;
    const BGSMod::Template::Item* pItem = LookupTemplateItem(arObject);
    if (!pItem || !pItem->IsCustomName()) {
        const BGSInstanceNamingRulesForm* pRulesForm = GetFormComp<BGSInstanceNamingRulesForm>(arObject, 'RNIC');
        const BGSInstanceNamingRules* pRules = pRulesForm ? pRulesForm->GetRules() : 0;
        if (!pRules || !pRules->GenerateName(arObject, apInstanceData, arOut)) {
            bRet = false;
        }
    } else {
        arOut.Set(pItem->GetFullName());
    }
    return bRet;
}
}   // namespace f4m_14003cdc0
