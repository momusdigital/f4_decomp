// Functions of game/ai/combat/CombatBehaviorFlowControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "shared/CombatBehaviorNode.h"
#include "types/BGSSaveGameBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/ChildSelectorBase.h"
#include "BSFixedString.h"

// @f4 0x1410c3700  game/ai/combat/CombatBehaviorFlowControl.cpp:42
namespace ns_CombatBehaviorSequence_SaveGame {
// Interned string handle.
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* a_cstr);

    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    const void* pData;              // 0x00
};



// One node of a behaviour tree: its vtable, then its name.
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    BSFixedString name;             // 0x08
};

// The behaviour tree a thread runs: its nodes by index.
class CombatBehaviorTree
{
public:
    void* unk00;                    // 0x00
    void* Name_pData;                    // 0x08
    CombatBehaviorTreeNode* pRoot;                    // 0x10
    CombatBehaviorTreeNode** unk18; // 0x18
    unsigned int unk20;             // 0x20

    // Q14: the node accessor is written by hand; it is inlined at its call.
    const CombatBehaviorTreeNode* GetNode(unsigned int a_index) const { return unk18[a_index]; }
};

class CombatBehaviorThread
{
public:
    void* Stack_pBuffer;                 // 0x000
    void* unk008;                 // 0x008
    void* unk010;                 // 0x010
    void* unk018;                 // 0x018
    void* unk020;                 // 0x020
    void* unk028;                 // 0x028
    void* unk030;                 // 0x030
    void* unk038;                 // 0x038
    void* unk040;                 // 0x040
    void* unk048;                 // 0x048
    void* unk050;                 // 0x050
    void* unk058;                 // 0x058
    void* unk060;                 // 0x060
    void* unk068;                 // 0x068
    void* unk070;                 // 0x070
    void* unk078;                 // 0x078
    void* unk080;                 // 0x080
    void* unk088;                 // 0x088
    void* unk090;                 // 0x090
    void* unk098;                 // 0x098
    void* unk0A0;                 // 0x0A0
    void* unk0A8;                 // 0x0A8
    void* unk0B0;                 // 0x0B0
    void* unk0B8;                 // 0x0B8
    void* unk0C0;                 // 0x0C0
    void* unk0C8;                 // 0x0C8
    void* unk0D0;                 // 0x0D0
    void* unk0D8;                 // 0x0D8
    void* unk0E0;                 // 0x0E0
    void* unk0E8;                 // 0x0E8
    void* unk0F0;                 // 0x0F0
    void* unk0F8;                 // 0x0F8
    void* unk100;                 // 0x100
    void* unk108;                 // 0x108
    void* unk110;                 // 0x110
    void* unk118;                 // 0x118
    void* unk120;                 // 0x120
    CombatBehaviorThread* ContextPtr_pThread;                 // 0x128
    void* unk130;                 // 0x130
    CombatBehaviorTree* pCurrentNode;     // 0x138
};

// The behaviour thread that is updating on this thread; set for the duration of an update.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern unsigned int BSFixedString_QEmptyString_local_static_guard;      // guard of the static
extern BSFixedString BSFixedString_QEmptyString_empty;     // the static
extern void atexit_BSFixedString_QEmptyString_empty();            // destructor of the static

// A node that runs its child nodes one after another: uiCurrentChild is the child that runs.
class CombatBehaviorSequence : public CombatBehaviorNode
{
public:
    unsigned int uiCurrentChild;    // 0x00

    // src: PC_PDB_2019 0x1410c3700
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

// The empty interned string. This accessor is inlined at its call.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    // Q14: initialisation of the function-local static, written out.
    unsigned int flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSFixedString_QEmptyString_local_static_guard = flags;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// src: PC_PDB_2019 0x1410c3700
void CombatBehaviorSequence::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    const CombatBehaviorTreeNode* pNode = uiCurrentChild < 0xFFFFFFFFu ? CombatBehaviorController_pCurrentThread->pCurrentNode->GetNode(uiCurrentChild) : nullptr;
    const BSFixedString* pName = pNode ? &pNode->name : &BSShaderDataEmptyPath();
    apSaveGameBuffer->SaveString(pName->QString(), 0);
}
}   // namespace ns_CombatBehaviorSequence_SaveGame

// @f4 0x1410c3970  game/ai/combat/CombatBehaviorFlowControl.cpp:141
namespace ns_RandomChanceChildSelector_SelectChild {
// The engine's random numbers.  src: f4decomp_symbols.json
namespace BSRandom {
float Float0To1();
uint32_t UnsignedInt(uint32_t max);
}


// A node of a combat behavior tree.  src: PC_PDB_2019 (CombatBehaviorTreeNode layout)
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Validate();
    virtual void GetType();
    virtual float GetValue();

    BSFixedString Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    uint32_t uiChildCount;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase constructor, destructor and InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSScrapArray<unsigned int>.
struct Unknown_Array {
    explicit Unknown_Array(uint32_t count)
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(uint32_t));
    }
    ~Unknown_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint32_t* Data() const { return static_cast<uint32_t*>(allocator.data); }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) uint32_t(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};


// Picks a child not picked before, each with its own chance.  src: PC_PDB_2019 (RandomChanceChildSelector)
class RandomChanceChildSelector : public ChildSelectorBase {
public:
    uint32_t SelectChild(const CombatBehaviorTreeNode* apNode, uint32_t auiCurrentChild);

    uint32_t uiSelectedChildren;
};

// Rolls each child not picked yet against its chance and picks one of those that passed at random; -1 when none did.
// src: PC_PDB_2019 0x1410c3970
uint32_t RandomChanceChildSelector::SelectChild(const CombatBehaviorTreeNode* apNode, uint32_t auiCurrentChild)
{
    Unknown_Array validChildArray(apNode->uiChildCount);
    uint32_t result = 0xffffffff;
    for (uint32_t i = 0; i < apNode->uiChildCount; ++i) {
        if (!(uiSelectedChildren & (1 << i))) {
            float chance = apNode->pChildArray[i]->GetValue();
            if (!(BSRandom::Float0To1() > chance)) {
                validChildArray.Add(i);
            }
        }
    }
    if (validChildArray.base.size) {
        uint32_t index = BSRandom::UnsignedInt(validChildArray.base.size);
        result = validChildArray.Data()[index];
        uiSelectedChildren |= 1 << result;
    }
    return result;
}
}   // namespace ns_RandomChanceChildSelector_SelectChild
