// Functions of game/ai/combat/CombatBehaviorActionTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/CombatBehaviorTree.h"
#include "shared/CombatStaticBlackboardMemberArray.h"
#include "shared/NodeData.h"
#include "NiPointer.h"
#include "shared/OpNot.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatStaticBlackboard.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "shared/CombatBehaviorStack.h"

// @f4 0x1410d9b30  game/ai/combat/CombatBehaviorActionTree.cpp:68
namespace ns_CombatBehaviorTreeActionEquipmentSelector_Initialize {
// CombatBehaviorTreeActionEquipmentSelector, virtual function slot 0: builds the equipment selection behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

class CombatInventoryItem {
public:
    enum TYPE {
        kTypeNone = 0,
        kTypeMelee = 1,
        kTypeRanged = 2,
        kTypeShield = 3,
        kTypeMagic = 4,
        kTypeStaff = 6,
        kTypePotion = 7,
        kTypeScroll = 8
    };
};
enum COMBAT_WEAPON_TYPE {
    kWeaponBow = 1,
    kWeaponGun = 2,
    kWeaponGrenade = 3,
    kWeaponThrown = 4
};

class CombatBehaviorEquipContext {
public:
    bool EquipItem();
    bool CheckEquipmentChanged();
    bool CombatBehaviorEquipContext_CanEquipItem() const;
    CombatInventoryItem::TYPE GetEquipmentType() const;
    const NiPointer<CombatInventoryItem>& QEquippedItem() const;
};
COMBAT_WEAPON_TYPE GetWeaponType(const CombatInventoryItem* item);

// Names of two linked trees (short texts the checker cannot bind by content).
extern "C" const char str_Bow[];
extern "C" const char str_Gun[];

class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;

class CombatBehaviorPause;
class CombatBehaviorSequence;
class CombatBehaviorEquipObject;
class CombatBehaviorEquipSpell;
class CombatBehaviorEquipRangedWeapon;
class CombatBehaviorRepeat;
class CombatBehaviorDynamicConditionalNode;
class ValueChildSelector;
template <class S> class CombatBehaviorChildSelector;

template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E, class O>
class CombatBehaviorUnaryExpression : public E {
public:
    CombatBehaviorUnaryExpression(const E& e) : E(e) {}
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class E>
class CombatBehaviorTreeNodeEvaluateFunction : public TreeNode {
public:
    CombatBehaviorTreeNodeEvaluateFunction(const E& e) : expr(e) {}
    virtual void Unk00();
    E expr;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
template <class E>
class CombatBehaviorTreeConditionalNode : public TreeNode {
public:
    CombatBehaviorTreeConditionalNode(const E& e, bool f) : expr(e), flag(f) {}
    virtual void Unk00();
    E expr;
    bool flag;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();

// Makes a node that links to the tree with the given name.
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class E>
inline TreeNode* CreateEvaluate(const E& e) {
    return new CombatBehaviorTreeNodeEvaluateFunction<E>(e);
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

template <class T, class E>
inline TreeBuilder CreateConditional(const char* name, const E& e, bool flag, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeConditionalNode<E>(e, flag);
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ConditionalNode - %s", name);
    node->name.BSFixedString_operator_assign_2(BSFixedString(buffer));
    CombatBehaviorTreeNode_AddChild(node, child);
    return TreeBuilder(name, child);
}

typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()> ContextFunc;
typedef CombatBehaviorExpression<ContextFunc> ContextTest;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> ContextConstFunc;
typedef CombatBehaviorExpression<ContextConstFunc> ContextConstTest;
typedef CombatBehaviorUnaryExpression<ContextFunc, OpNot> ContextNotFunc;
typedef CombatBehaviorExpression<ContextNotFunc> ContextNot;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> ItemTypeFunc;
typedef CombatBehaviorExpression<ItemTypeFunc> ItemType;
typedef CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> ItemFunc;
typedef CombatBehaviorExpression<ItemFunc> Item;
typedef CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), Item> WeaponTypeFunc;
typedef CombatBehaviorExpression<WeaponTypeFunc> WeaponType;
typedef CombatBehaviorChildSelector<ValueChildSelector> ValueSelector;
typedef CombatInventoryItem::TYPE ItemKind;

inline Item ContextItem(const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*func)() const) {
    return ItemFunc(func);
}

template <class F, class A>
inline CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > ItemValue(F func, const A& arg) {
    return CombatBehaviorFunc1<F, A>(func, arg);
}

void CombatBehaviorTreeActionEquipmentSelector_Initialize(CombatBehaviorTree* tree) {
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
            CreateValueNode<CombatBehaviorDynamicConditionalNode, unsigned int, ContextNot>("!Action Equipment Dynamic Conditional Node", ContextNotFunc(ContextFunc(&CombatBehaviorEquipContext::CheckEquipmentChanged)), CreateObject<CombatBehaviorDynamicConditionalNode>()).CombatBehaviorTree_TreeBuilder_operator_index(
                TreeBuilder("Action Equipment Selector Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                    CreateConditional<CombatBehaviorSequence, ContextConstTest>("Check Equip", ContextConstFunc(&CombatBehaviorEquipContext::CombatBehaviorEquipContext_CanEquipItem), false, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                        CreateValueNode<ValueSelector, unsigned int, ItemType>("Action Equipment Selector", ItemTypeFunc(&CombatBehaviorEquipContext::GetEquipmentType), CreateObject<ValueSelector>()).CombatBehaviorTree_TreeBuilder_operator_index(
                            CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Melee Sequence", CombatInventoryItem::kTypeMelee, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                TreeBuilder("Equip Weapon", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                    TreeBuilder("Melee Link", CombatBehaviorTree_CreateLink("Melee"))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Ranged Sequence", CombatInventoryItem::kTypeRanged, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Ranged Weapon", CreateObject<CombatBehaviorEquipRangedWeapon>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<ValueSelector, unsigned int, WeaponType>("Ranged Weapon Selector", ItemValue(GetWeaponType, ContextItem(&CombatBehaviorEquipContext::QEquippedItem)), CreateObject<ValueSelector>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                            CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Gun Link", kWeaponGun, CombatBehaviorTree_CreateLink(str_Gun)).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Grenade Link", kWeaponGrenade, CombatBehaviorTree_CreateLink("Grenade"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Thrown Link", kWeaponThrown, CombatBehaviorTree_CreateLink("Throw"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                                CreateValueNode<TreeNode, unsigned int, COMBAT_WEAPON_TYPE>("Bow Link", kWeaponBow, CombatBehaviorTree_CreateLink(str_Bow)))))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Shield Sequence", CombatInventoryItem::kTypeShield, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Shield", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Block Link", CombatBehaviorTree_CreateLink("Block")))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Magic Sequence", CombatInventoryItem::kTypeMagic, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Magic", CreateObject<CombatBehaviorEquipSpell>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Magic Link", CombatBehaviorTree_CreateLink("Magic")))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Potion Sequence", CombatInventoryItem::kTypePotion, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Potion", CreateEvaluate<ContextTest>(ContextFunc(&CombatBehaviorEquipContext::EquipItem))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Potion Link", CombatBehaviorTree_CreateLink("UsePotion")))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Staff Sequence", CombatInventoryItem::kTypeStaff, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Staff", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Staff Link", CombatBehaviorTree_CreateLink("Magic")))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Scroll Sequence", CombatInventoryItem::kTypeScroll, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Scroll", CreateObject<CombatBehaviorEquipObject>()).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Scroll Link", CombatBehaviorTree_CreateLink("Magic")))))
                            .CombatBehaviorTree_TreeBuilder_operator_comma(
                                CreateValueNode<CombatBehaviorSequence, unsigned int, ItemKind>("Empty Sequence", CombatInventoryItem::kTypeNone, CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                    TreeBuilder("Equip Empty", CreateEvaluate<ContextTest>(ContextFunc(&CombatBehaviorEquipContext::EquipItem))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        TreeBuilder("Equip Pause", CreateObject<CombatBehaviorPause>())))))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeActionEquipmentSelector_Initialize

// @f4 0x1410dbf30  game/ai/combat/CombatBehaviorTree.inl:26
namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorEquipContext {
// CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorEquipContext: creates a node with CombatBehaviorTree_CreateConditionalNode_CombatBehaviorEquipContext, names it "ConditionalNode - <name>", hands it the context, and
// returns the result that CombatBehaviorTree_AddNode fills from the name and the context. The node, its creator, the context and
// the result are private stand-ins in own words; BSFixedString's constructor and destructor and FormatTextBuffer are
// bound by name; the format text is a shared global.

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();

    void BSFixedString_operator_assign_2(const BSFixedString& other);   // assignment

    uint8_t unknown000[0x8];
};

struct Node
{
    uint8_t unknown000[0x8];
    BSFixedString name;
};

class Result;
class Creator;
class Context;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
extern const char str_ConditionalNode_s[];   // "ConditionalNode - %s"
Node* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorEquipContext(Creator* creator, int unknown);
void CombatBehaviorTreeNode_AddChild(Node* node, Context* context);
void CombatBehaviorTree_AddNode(Result* result, const char* name, Context* context);

Result* CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorEquipContext(Result* result, const char* apName, Creator* arCondition, Context* apNode)
{
    Node* node = CombatBehaviorTree_CreateConditionalNode_CombatBehaviorEquipContext(arCondition, 0);
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ConditionalNode_s, apName);
    node->name.BSFixedString_operator_assign_2(BSFixedString(pname));
    CombatBehaviorTreeNode_AddChild(node, apNode);
    CombatBehaviorTree_AddNode(result, apName, apNode);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddConditionalSequenceNode_CombatBehaviorEquipContext

// @f4 0x1410dc080  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_COMBAT_WEAPON_TYPE {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_COMBAT_WEAPON_TYPE;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_COMBAT_WEAPON_TYPE(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_COMBAT_WEAPON_TYPE;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_COMBAT_WEAPON_TYPE

// @f4 0x1410dc360  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text and the destructor are bound
// by name; the move assignment is called by its address.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString() {}
	~BSFixedString();
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IW4COMBAT_WEAPON_TYPE@@@@6B@
// at CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_vftable, the vtable installed here).
extern const void* const CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_vftable;

// The combat weapon type (its enumerators are not used here).
enum COMBAT_WEAPON_TYPE
{
};

// The value expression: a constant combat weapon type.
typedef COMBAT_WEAPON_TYPE WeaponTypeConstantExpression;

struct CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20

	CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
};

// The value node built here: the base node, the child it decides for and its expression.
struct WeaponTypeConstantValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	WeaponTypeConstantExpression m_expression;     // 30

	WeaponTypeConstantValueNode(CombatBehaviorTreeNode* a_child, const WeaponTypeConstantExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_vftable;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of a node name and a node.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE(const char* apName, const WeaponTypeConstantExpression* arValue, CombatBehaviorTreeNode* apNode)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	WeaponTypeConstantValueNode* node = new (MemoryManager_Instance_cbuffer.Allocate(sizeof(WeaponTypeConstantValueNode), 0, false)) WeaponTypeConstantValueNode(apNode, *arValue);

	apNode->m_name.BSFixedString_operator_assign_2(BSFixedString(apName));
	char pname[260];
	FormatTextBuffer(pname, 260, "ValueNode - %s", apName);
	return CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE

// @f4 0x1410dc590  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDynamicConditionalNode {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A node that checks its condition again while it runs.  src: RTTI (name); layout src: reasoned (0x10 bytes)
class CombatBehaviorDynamicConditionalNode {
public:
    CombatBehaviorDynamicConditionalNode(float interval = 0.0f) { CombatBehaviorDynamicConditionalNode_ctor(interval); }

    // CombatBehaviorDynamicConditionalNode::CombatBehaviorDynamicConditionalNode(float)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorDynamicConditionalNode* CombatBehaviorDynamicConditionalNode_ctor(float interval);

    uint8_t data[0x10];
};

// Makes room for a CombatBehaviorDynamicConditionalNode on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorDynamicConditionalNode>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorDynamicConditionalNode) + 3) & ~3u);
    CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorDynamicConditionalNode();
    return object;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorDynamicConditionalNode

// @f4 0x1410de930  game/ai/combat/CombatBehaviorTreeNode.inl:379
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_uint {
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        ObjectPtr(CombatBehaviorStack* apStack, uint32_t auiIndex) : pStack(apStack), uiIndex(auiIndex) {}

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T> void* Allocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        uiObjectSize = (uiObjectSize + 3) & ~3u;
        uint32_t uiNewSize = uiSize + uiObjectSize;
        CheckBuffer(uiNewSize);
        uint32_t uiOld = uiSize;
        uiSize = uiNewSize;
        return pDataBuffer + uiOld;
    }

    template <class T> void Push(const T& aValue)
    {
        uint32_t uiNewSize = uiSize + sizeof(T);
        CheckBuffer(uiNewSize);
        T* p = (T*)(pDataBuffer + uiSize);
        uiSize = uiNewSize;
        *p = aValue;
    }

    char* pDataBuffer;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct CombatBehaviorStackFrameArray
{
    uint8_t pad00[0x108];
    uint32_t uiSize;
    uint32_t pad10c;
};

class CombatBehaviorThread
{
public:
    void Descend(uint32_t auiChild);

    CombatBehaviorStack Stack;
    CombatBehaviorStackFrameArray StackFrameArray;
    uint32_t uiStackPosition;
    uint32_t pad124;
    CombatBehaviorStack::ObjectPtr ContextPtr; // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    uint32_t eStatus; // +0x148
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct SingletonArray_1410dfad0
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

SingletonArray_1410dfad0* GetSingletonArray_1410dfad0();

class CombatBehaviorEquipContext
{
public:
    CombatBehaviorEquipContext(uint32_t auiArg);

    static uint32_t GetStackSize() { return ((GetSingletonArray_1410dfad0()->uiSize + 3) & ~3u) + sizeof(CombatBehaviorEquipContext); }

    uint8_t pad00[0x18];
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread; return (pThread->*pFunc)();
    }

    F pFunc;
};

template <class F>
class CombatBehaviorExpression
{
public:
    template <class R> operator R() const { return kFunc; }

    F kFunc;
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Enter(CombatBehaviorThread* apThread) const;

    uint8_t pad08[0x20];
};

template <class T, class A>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeNode
{
public:
    virtual void Enter(CombatBehaviorThread* apThread) const;

    A kArg;
};

template <class T, class A>
void CombatBehaviorTreeCreateContextNode1<T, A>::Enter(CombatBehaviorThread* apThread) const
{
    new (apThread->Stack.Allocate<T>()) T((uint32_t)kArg);
    apThread->Stack.Push(apThread->ContextPtr);
    apThread->ContextPtr = CombatBehaviorStack::ObjectPtr(&apThread->Stack, apThread->StackFrameArray.uiSize - 1);
    if (apThread->eStatus != 1)
        apThread->Descend(0);
}

// src: PC_PDB_2019 0x1410de930
template class CombatBehaviorTreeCreateContextNode1<CombatBehaviorEquipContext, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorThread, uint32_t (CombatBehaviorThread::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_uint

// @f4 0x1410dea10  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The blackboard values a context keeps on the behavior stack.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned (the data size at +0x18)
template <class Blackboard>
class CombatStaticBlackboardMemberArray {
public:
    uint8_t pad000[0x18];
    uint32_t dataSize;
};

// src: modding community (Buffout 4 PDB)
// src: RTTI (class key)
class CombatBehaviorEquipContext;

// src: modding community (Buffout 4 PDB)

typedef CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase> ContextBlackboard;


// The singleton holding the context's blackboard layout.  src: modding community (Buffout 4 PDB)
template <>
class BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> > {
public:
    // BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...CombatBehaviorEquipContext...>>::QInstance(void)  // src: modding
    // community (Buffout 4 PDB)
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    static CombatStaticBlackboardMemberArray<ContextBlackboard>* QInstance() { return BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(); }
};


// The context CombatBehaviorEquipContext behaviors run in.  src: RTTI (name); layout src: reasoned (24 bytes)
class CombatInventoryItem;
class CombatBehaviorEquipContext : public CombatStaticBlackboard<ContextBlackboard> {
public:
    CombatBehaviorEquipContext() : item(0) {}

    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint64_t unset;  // src: reasoned (not set by the constructor)
    CombatInventoryItem* item;  // src: reasoned (cleared by the constructor)
    uint64_t unset10;  // src: reasoned
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void Enter(CombatBehaviorThread* thread);

    // Saves the thread's context and makes the newest stack object the context. The context starts; unless that
    // changed the thread's node, it updates once and the thread enters the first child.  src: modding community
    // (Buffout 4 PDB)
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
    {
        thread->stack.Push(thread->context);
        CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
        thread->context = newContext;
        void* node = thread->activeNode;
        Context* context = object.Get<Context>();
        context->Enter();
        if (node == thread->activeNode) {
            context->Update();
            if (thread->state != 1) {
                thread->CombatBehaviorThread_Descend_uint(0);
            }
        }
    }
};

// Makes the context object (and room for its blackboard) on top of the thread's stack, then enters the context.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Enter(CombatBehaviorThread* thread)
{
    uint32_t dataSize = (BSTSingletonImplicit<CombatStaticBlackboardMemberArray<ContextBlackboard> >::QInstance()->dataSize + 3) & ~3u;
    uint32_t newSize = thread->stack.size + ((dataSize + sizeof(CombatBehaviorEquipContext) + 3) & ~3u);
    thread->stack.CombatBehaviorStack_CheckBuffer(newSize);
    CombatBehaviorStack::ObjectPtr object = { &thread->stack, thread->stack.size };
    thread->stack.size = newSize;
    new (thread->stack.buffer + object.offset) CombatBehaviorEquipContext();
    EnterContext(thread, object);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Enter

// @f4 0x1410df830  game/ai/combat/CombatBehaviorTreeNode.inl:367
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_LoadGame {




class CombatRefBase {
public:
    virtual ~CombatRefBase();
    virtual void DeleteThis();
    volatile long uiRefCount;
};

class CombatObject : public CombatRefBase {};
class CombatSharedObject : public CombatRefBase {};

template <class ObjT, class MgrT, class SaveT, class LoadT>
class CombatObjectT {
public:
    static ObjT* Load(LoadT* apBuffer);
};

template <class T>
class CombatSmartPtr {
public:
    T* pObj;
    __forceinline CombatSmartPtr() : pObj(0) {}
    __forceinline void Set(T* apNew) {
        T* pOld = pObj;
        if (pOld != apNew) {
            if (apNew) {
                _InterlockedIncrement(&apNew->uiRefCount);
            }
            pObj = apNew;
            if (pOld) {
                if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
                    pOld->DeleteThis();
                }
            }
        }
    }
};

struct SingletonArray { uint64_t aBase[3]; uint32_t uiDataSize; };
SingletonArray* GetSingletonArray();
class CombatBehaviorEquipContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorEquipContext, CombatBehaviorContextBase> > {
public:
    uint64_t u00;
    uint64_t u08;
    uint32_t u10;
    __forceinline CombatBehaviorEquipContext() : u08(0) {}
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};


class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        uint32_t uiFrameIndex;
        __forceinline ObjectPtr(CombatBehaviorThread* apThread, uint32_t auiFrameIndex)
            : pThread(apThread), uiFrameIndex(auiFrameIndex) {}
        __forceinline void CopyFrom(const ObjectPtr& arOther) {
            *reinterpret_cast<uint64_t*>(this) = *reinterpret_cast<const uint64_t*>(&arOther);
            *(reinterpret_cast<uint64_t*>(this) + 1) = *(reinterpret_cast<const uint64_t*>(&arOther) + 1);
        }
    };

    CombatBehaviorStack Stack;
    uint64_t aStackFrameStorage[33];
    uint32_t uiStackFrameCount;
    uint32_t uiStackFramePad;
    uint64_t uiStackPosition;
    ObjectPtr ContextPtr;
};

template <class CtxT>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apBuffer) const;
};

// src: PC_PDB_2019 0x1410df830
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::LoadGame(
    CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    uint32_t uiBBSize = (GetSingletonArray()->uiDataSize + 3) & ~3U;
    uint32_t uiOldOff = apThread->Stack.uiSize;
    uint32_t uiNewSize = uiOldOff + ((uiBBSize + static_cast<uint32_t>(0x15) + 3) & ~3U);
    apThread->Stack.CheckBuffer(uiNewSize);
    uint32_t uiOff = apThread->Stack.uiSize;
    apThread->Stack.uiSize = uiNewSize;
    new (apThread->Stack.pBuffer + uiOff) CombatBehaviorEquipContext();
    reinterpret_cast<CombatBehaviorEquipContext*>(apThread->Stack.pBuffer + uiOff)->LoadGame(apLoadGameBuffer);
    uint32_t uiFrameNew = apThread->Stack.uiSize + static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));
    apThread->Stack.CheckBuffer(uiFrameNew);
    uint32_t uiFrameOff = apThread->Stack.uiSize;
    (&apThread->Stack.uiSize)[0] = uiFrameNew;
    CombatBehaviorThread::ObjectPtr* pSaved = reinterpret_cast<CombatBehaviorThread::ObjectPtr*>((&apThread->Stack.pBuffer)[0] + uiFrameOff);
    pSaved->CopyFrom((&apThread->ContextPtr)[0]);
    apThread->ContextPtr = CombatBehaviorThread::ObjectPtr(apThread, apThread->uiStackFrameCount - 1);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_LoadGame
