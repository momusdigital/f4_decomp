#include "f4_common.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSReadWriteLock.h"
#include "BSFixedString.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/QUEST_DATA.h"
#include "shared/TESCondition.h"
#include "types/BGSBaseAlias.h"

class BGSDialogueBranch;
class BGSLocation;
class BGSQuestInstanceText;
class BGSQuestObjective;
class TESFile;
class TESQuest;
class TESQuestStage;
class TESTopic;

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    enum { kPendingTopicInfoLoad = 1 << 21 };  // src: reasoned from topic info loading

    BSSimpleList<TESFile*>* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};


// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    BSFixedString fullName;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };  // src: reasoned from the traversal's stop condition
}

// src: PC_PDB_2019, const array iterator
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};

struct BranchTopicInfoVisitor;

// src: RTTI, fields reasoned from scatter table allocation and traversal
template <class Key, class Value>
class BSTScatterTableBase {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    Entry* sentinel;
    void* heap;
    Entry* entries;

public:
    void ForEachImpl(const BranchTopicInfoVisitor& visitor) const;
};

// src: PC_PDB_2019, policies and wrapped scatter table
template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value>
class BSTHashMap {
    BSTScatterTableDefaultHashPolicy<Key> hashPolicy;
    BSTScatterTableDefaultKVStorage storagePolicy;

public:
    BSTScatterTableBase<Key, Value> table;
};

// src: PC_PDB_2019 for the table types, fields reasoned from indexed lookup
template <class Array>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint16_t* indices;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t firstFreeIndex;
};

struct BSTPointerHandle {
    uint32_t handle;
};



// src: RTTI
class BGSStoryManagerTreeForm : public TESForm {
    BGSStoryManagerTreeForm* parent;
};

// src: PC_PDB_2019 0x1405eb0c0
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    struct FileOffset {
        TESFile* file;
        uint32_t offset;
    };
    BSTArray<FileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<uint32_t, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTPointerHandle> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    class TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    uint32_t uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*> > StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*> BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& arFunctor) const;
};

// src: RTTI, fields reasoned from dialogue records and topic info traversal
class TESTopic : public TESForm, public TESFullName {
public:
    float priority;
    uint32_t subtype;
    BGSDialogueBranch* branch;
    TESQuest* ownerQuest;
    BSFixedString editorID;
    BSTArray<class TESTopicInfo*> topicInfos;

    template <class Visitor>
    BSContainer::ForEachResult ForEachTopicInfo(const Visitor& visitor) const {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (uint32_t infoIndex = 0; result == BSContainer::Continue && infoIndex < topicInfos.size;
             ++infoIndex)
            result = visitor(topicInfos[infoIndex]);
        return result;
    }
};

class TESTopicInfo : public TESForm {};

// src: PC_PDB_2019 0x140cdc660
class BGSSaveLoadGame {
public:
    bool LoadForm(TESForm* form);
};

extern BGSSaveLoadGame* pSaveLoadGame;

// src: reasoned from the callback's form load
class QuestTopicInfoLoader {
public:
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const {
        pSaveLoadGame->LoadForm(info);
        info->formFlags &= ~TESForm::kPendingTopicInfoLoad;
        return BSContainer::Continue;
    }
};
struct BranchTopicInfoVisitor {
    BranchTopicInfoVisitor(BSContainer::ForEachResult& result, const QuestTopicInfoLoader& visitor)
        : result(result), visitor(visitor) {}

    BSContainer::ForEachResult& result;
    const QuestTopicInfoLoader& visitor;
};

// src: PC_PDB_2019 0x1405eb0c0
template <>
BSContainer::ForEachResult TESQuest::ForEachTopicInfo<QuestTopicInfoLoader>(const QuestTopicInfoLoader& arFunctor) const {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (uint32_t branchType = 0; eresult == BSContainer::Continue && branchType < 2; ++branchType) {
        BranchedDialogueA[branchType].table.ForEachImpl(BranchTopicInfoVisitor(eresult, arFunctor));
    }

    for (uint32_t topicType = 0; eresult == BSContainer::Continue && topicType < 6; ++topicType) {
        const auto& topics = TopicsA[topicType];
        auto topic = topics.begin();
        const auto end = topics.EndPointer();
        for (; topic != end; ++topic)
            eresult = (*topic)->ForEachTopicInfo(arFunctor);
    }
    return eresult;
}

