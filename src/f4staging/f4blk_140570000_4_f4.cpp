// src/f4staging/f4blk_140570000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140574810
namespace f4m_140574810 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }
};

struct ArrayPair {
    uint64_t unk00;
    HeapArray first;
    HeapArray second;

    ~ArrayPair();
};

// src: reasoned name (destructor of an unidentified class that holds two heap arrays)
ArrayPair::~ArrayPair()
{
}
}   // namespace f4m_140574810

// @f4 0x140574ee0
namespace f4m_140574ee0 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContextGuard
{
    int32_t m_iPrev;

    explicit AllocContextGuard(int32_t aiContext)
        : m_iPrev(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aiContext;
    }

    ~AllocContextGuard()
    {
        DAT_146a8c9c0 = m_iPrev;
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
}   // namespace f4m_140574ee0
