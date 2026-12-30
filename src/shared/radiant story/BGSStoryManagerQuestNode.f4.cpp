// Functions of shared/radiant story/BGSStoryManagerQuestNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/TESMagicTargetForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/DestructibleObjectData.h"

// @f4 0x1407f7080  shared/radiant story/BGSStoryManagerQuestNode.h:31
namespace ns_BGSStoryManagerQuestNode_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// A list of conditions.  src: PC_PDB_2019 (class name)
class TESConditionItem;
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    TESConditionItem* head;
};
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct NodeArray {
    NodeArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the quest node's two maps (both hold 0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_TESQuest_uint;
extern uint32_t BSTScatterTableKernel_deadbeef_TESQuest_float;

// A node of the story manager's tree.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSStoryManagerTreeForm : public TESForm {
public:
    BGSStoryManagerTreeForm() : lastVisitorID(0) {}
    virtual ~BGSStoryManagerTreeForm();
    uint32_t lastVisitorID;   // +20
};
// A branch, quest or event node.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm {
public:
    BGSStoryManagerNodeBase() { BGSStoryManagerNodeBase::InitializeData(); }
    virtual ~BGSStoryManagerNodeBase();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    BGSStoryManagerNodeBase* parent;       // +28
    BGSStoryManagerNodeBase* prevSibling;  // +30
    uint32_t maxQuests;                    // +38
    uint32_t flags;                        // +3C
    TESCondition conditions;               // +40
};
// A quest node: the quests the story manager may start.  src: PC_PDB_2019 (class name and layout)
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManagerQuestNode();
    virtual ~BGSStoryManagerQuestNode();

    NodeArray Children;                              // +48  (of TESQuest pointers)
    BSTHashMap<&BSTScatterTableKernel_deadbeef_TESQuest_uint> PerQuestFlags;        // +60  (TESQuest* to uint32_t)
    BSTHashMap<&BSTScatterTableKernel_deadbeef_TESQuest_float> PerQuestHoursUntilReset; // +90  (TESQuest* to float)
    uint32_t uiNumQuestsToStart;                     // +C0
    NodeArray ChildrenLastRunA;                      // +C8  (of float)
};

// Builds an empty quest node.
// src: PC_PDB_2019 0x1407f7080
BGSStoryManagerQuestNode::BGSStoryManagerQuestNode()
{
    flags |= 0x20000;
    formType = 0x75;
    uiNumQuestsToStart = 1;
}
}   // namespace ns_BGSStoryManagerQuestNode_ctor

// @f4 0x142bc2150
namespace ns_atexit_sSMQuestNodeFactory {
// Destroys the global ConcreteFormFactory<BGSStoryManagerQuestNode, 117>: clears the factory slot of form type 117 (0x75), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSStoryManagerQuestNode;  // src: RTTI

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

// The global factory for BGSStoryManagerQuestNode (form type 117).
extern ConcreteFormFactory<BGSStoryManagerQuestNode, 117> sSMQuestNodeFactory;

// Destroys the global factory at shutdown.
void atexit_sSMQuestNodeFactory()
{
    sSMQuestNodeFactory.ConcreteFormFactory<BGSStoryManagerQuestNode, 117>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSMQuestNodeFactory
