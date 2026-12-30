// Functions of shared/radiant story/BGSStoryManagerEventNode in the original source (src: PDB 1.10.155).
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

// @f4 0x1407f1a30  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_ctor {
// The constructor of ConcreteObjectFormFactory<BGSStoryManagerEventNode, 118, 93, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 118 (0x76); then it sets its own vtable.  src: RTTI (the vtables it stores)

class BGSStoryManagerEventNode;  // src: RTTI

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

template ConcreteObjectFormFactory<BGSStoryManagerEventNode, 118, 93, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_ctor

// @f4 0x1407f1a70  shared/radiant story/BGSStoryManagerEventNode.h:28
namespace ns_BGSStoryManagerEventNode_ctor {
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
    BGSStoryManagerNodeBase() { InitializeData(); }
    virtual ~BGSStoryManagerNodeBase();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    BGSStoryManagerNodeBase* parent;       // +28
    BGSStoryManagerNodeBase* prevSibling;  // +30
    uint32_t maxQuests;                    // +38
    uint32_t flags;                        // +3C
    TESCondition conditions;               // +40
};
// A branch node: a list of child nodes.  src: PC_PDB_2019 (class name); layout src: reasoned
class BGSStoryManagerBranchNode : public BGSStoryManagerNodeBase {
public:
    virtual ~BGSStoryManagerBranchNode();
    NodeArray children;   // +48
};
class BGSRegisteredStoryEvent;
// An event node: the root of the nodes one kind of story event runs.  src: PC_PDB_2019 (class name and layout)
class BGSStoryManagerEventNode : public BGSStoryManagerBranchNode {
public:
    // src: PC_PDB_2019 (bound name)
    BGSStoryManagerEventNode();
    virtual ~BGSStoryManagerEventNode();

    const BGSRegisteredStoryEvent* pEvent;   // +60
};

// Builds an empty event node.
// src: PC_PDB_2019 0x1407f1a70
BGSStoryManagerEventNode::BGSStoryManagerEventNode()
{
    formType = 0x76;
    BGSStoryManagerNodeBase::InitializeData();
    pEvent = 0;
}
}   // namespace ns_BGSStoryManagerEventNode_ctor

// @f4 0x1407f1b20
namespace ns_ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_dtor {
// The destructor of ConcreteFormFactory<BGSStoryManagerEventNode, 118>: clears the factory slot of form type 118 (0x76), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSStoryManagerEventNode;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<BGSStoryManagerEventNode, 118>::ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_BGSStoryManagerEventNode_118_93_5_dtor

// @f4 0x142bc2080
namespace ns_atexit_sStoryEventNodeFactory {
// Destroys the global ConcreteFormFactory<BGSStoryManagerEventNode, 118>: clears the factory slot of form type 118 (0x76), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSStoryManagerEventNode;  // src: RTTI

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

// The global factory for BGSStoryManagerEventNode (form type 118).
extern ConcreteFormFactory<BGSStoryManagerEventNode, 118> sStoryEventNodeFactory;

// Destroys the global factory at shutdown.
void atexit_sStoryEventNodeFactory()
{
    sStoryEventNodeFactory.ConcreteFormFactory<BGSStoryManagerEventNode, 118>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sStoryEventNodeFactory
