// Functions of shared/ai/BGSDeferredPathHelper in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <type_traits>
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "shared/ManagedObject.h"
#include "shared/RbNode.h"
#include "shared/RbTree.h"
#include "shared/StreamRequest.h"
#include "shared/StreamRequestKey.h"
#include "shared/TreeNode.h"
#include "shared/OwnedObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "shared/BSPathingSolution.h"

// @f4 0x14000c490  bsmain/BSModelDB.h:365
namespace ns_BGSDeferredPathHelper_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSDeferredPathHelper_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_3763db3e_ctor

// @f4 0x14000c4b0  bsmain/BSModelDB.h:365
namespace ns_BGSDeferredPathHelper_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSDeferredPathHelper_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSDeferredPathHelper_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_3763db3e_operator_call

// @f4 0x14000c4f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDeferredPathHelper_lambda_3917b636_ctor {
// Copies a 32-bit value into the destination and returns the destination.
uint32_t* BGSDeferredPathHelper_lambda_3917b636_ctor(uint32_t* dest, const uint32_t* _AeNewPriority)
{
    *dest = *_AeNewPriority;
    return dest;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_3917b636_ctor

// @f4 0x14000c500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDeferredPathHelper_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDeferredPathHelper_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_3917b636_operator_call

// @f4 0x14000c550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDeferredPathHelper_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDeferredPathHelper_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_4b841932_operator_call

// @f4 0x14000c7b0  shared/ai/BGSDeferredPathHelper.cpp:54
namespace ns_BGSDeferredPathHelper_CheckAndSetDeferredPath {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct OwnedObject;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);
void BSPathingSolution_dtor(void* request);

struct BSPathingRequest {
    virtual void unk00(uint32_t flags);
    uint32_t uiRefCount;
};

struct Req {
    uint32_t unk00;
};

struct Res {
    uint32_t unk00;
    uint32_t unk04;
    BSPathingRequest* unk08;
    Req* request;
};

class BSActorPathingMessageQueue;
struct BGSDeferredPathHelper {
    BSActorPathingMessageQueue* spMessageQueue;
    BSPathingRequest* spRequest;
    uint8_t bWaitingForPathResult;
    bool CheckAndSetDeferredPath(void* target);
};

void BSActorPathingMessage_ctor_BSPathManager(Res* result);
bool BSActorPathingMessageQueue_TryPop(void* source, Res* result);
void Actor_SetPathfindingRequestAndPath(void* target, BSPathingRequest** slot, Req** request, bool flag);

static inline void ReleaseRef(BSPathingRequest* ref)
{
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&ref->uiRefCount)) == 0)
        ref->unk00(1);
}

bool BGSDeferredPathHelper::CheckAndSetDeferredPath(void* arActor)
{
    bool changed = false;

    if (bWaitingForPathResult)
    {
        Res pathMessage;
        BSActorPathingMessage_ctor_BSPathManager(&pathMessage);

        if (BSActorPathingMessageQueue_TryPop(spMessageQueue, &pathMessage))
        {
            if (pathMessage.unk00 == 0 && pathMessage.unk08 == spRequest)
            {
                Actor_SetPathfindingRequestAndPath(arActor, &spRequest, &pathMessage.request, true);

                BSPathingRequest* old = spRequest;
                if (old != nullptr)
                {
                    spRequest = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&old->uiRefCount)) == 0)
                        old->unk00(1);
                }
                bWaitingForPathResult = 0;
                changed = true;
            }
        }

        Req* req = pathMessage.request;
        if (req != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&req->unk00)) == 0)
        {
            BSPathingSolution_dtor(req);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, (void*)(req), 0);
        }

        ReleaseRef(pathMessage.unk08);
    }

    return changed;
}
}   // namespace ns_BGSDeferredPathHelper_CheckAndSetDeferredPath

// @f4 0x14000c8f0  shared/ai/BGSDeferredPathHelper.cpp:77
namespace ns_BGSDeferredPathHelper_CheckAndReturnDeferredPath {
struct Res;

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);
void BSPathingSolution_dtor(void* request);

class BSPathingRequest {
public:
    virtual void Unk00(uint32_t flags);

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            Unk00(1);
    }

    uint32_t uiRefCount;
};

struct Request {
    uint32_t unk00;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    BSPathingRequest* unk08;
    Request* unk10;
};

class BSActorPathingMessageQueue;
struct BGSDeferredPathHelper {
    BSActorPathingMessageQueue* spMessageQueue;
    BSPathingRequest* spRequest;
    uint8_t bWaitingForPathResult;
    bool CheckAndReturnDeferredPath(void* argument);
};
void BSActorPathingMessage_ctor_BSPathManager(Res*);
bool BSActorPathingMessageQueue_TryPop(void*,Res*);
void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* argument, Request** request);

bool BGSDeferredPathHelper::CheckAndReturnDeferredPath(void* aspSolution)
{
    bool changed = bWaitingForPathResult == 0;
    if (bWaitingForPathResult)
    {
        Result pathMessage;
        BSActorPathingMessage_ctor_BSPathManager((Res*)&pathMessage);
        if (BSActorPathingMessageQueue_TryPop(spMessageQueue, (Res*)&pathMessage) && pathMessage.unk00 == 0 && pathMessage.unk08 == spRequest)
        {
            BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(aspSolution, &pathMessage.unk10);

            BSPathingRequest* shared = spRequest;
            if (shared)
            {
                spRequest = 0;
                if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0)
                    shared->Unk00(1);
            }
            bWaitingForPathResult = 0;
            changed = true;
        }

        Request* request = pathMessage.unk10;
        if (request)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&request->unk00)) == 0)
            {
                BSPathingSolution_dtor(request);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, (void*)(request), 0);
            }
        }

        BSPathingRequest* shared = pathMessage.unk08;
        if (shared)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->uiRefCount)) == 0)
                shared->Unk00(1);
        }
    }
    return changed;
}
}   // namespace ns_BGSDeferredPathHelper_CheckAndReturnDeferredPath

// @f4 0x14000ca30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDeferredPathHelper_lambda_1414d023_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDeferredPathHelper_lambda_1414d023_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_1414d023_operator_call

// @f4 0x14000cab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSDeferredPathHelper_lambda_4bc94722_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDeferredPathHelper_lambda_4bc94722_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_4bc94722_operator_call

// @f4 0x14000cb40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDeferredPathHelper_lambda_30a44fcf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSDeferredPathHelper_lambda_30a44fcf_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_30a44fcf_operator_call

// @f4 0x14000cb60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDeferredPathHelper_lambda_30a44fcf_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSDeferredPathHelper_lambda_30a44fcf_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_30a44fcf_helper_func_cdecl

// @f4 0x14000cbb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDeferredPathHelper_lambda_96d1c8de_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDeferredPathHelper_lambda_96d1c8de_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_96d1c8de_operator_call

// @f4 0x14000cc00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSDeferredPathHelper_lambda_96d1c8de_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDeferredPathHelper_lambda_96d1c8de_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSDeferredPathHelper_lambda_96d1c8de_helper_func_cdecl

// @f4 0x14000cc80  bscore/bstintrusiverbtree.h:45
namespace ns_BSTIntrusiveRBTree_Iterate_NiNode {
struct NodeCC {
    void* pad0;
    void* pad8;
    NodeCC* p10;
    NodeCC* p18;
    void* pad20;
    size_t p28;
};

NodeCC* BSTIntrusiveRBTree_Iterate_NiNode(NodeCC* apNode)
{
    NodeCC* result = nullptr;
    if (apNode) {
        NodeCC* c = apNode->p18;
        if (c) {
            NodeCC* n = c->p10;
            if (n) {
                for (;;) {
                    apNode = n;
                    n = n->p10;
                    if (!n)
                        break;
                }
                return apNode;
            }
            return c;
        }

        NodeCC* prev = apNode;
        NodeCC* p = (NodeCC*)(apNode->p28 & ~(size_t)1);
        while (p) {
            if (result)
                break;
            if (p->p10 == prev)
                result = p;
            else {
                prev = p;
                p = (NodeCC*)(p->p28 & ~(size_t)1);
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_NiNode

// @f4 0x14000ccf0  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper {
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateLeft(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(arpTreeRoot, sibling);
            sibling = (*arpParent)->right;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper

// @f4 0x14000ce30  bscore/bstintrusiverbtree.h:547
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2 {
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(TreeNode** arpTreeRoot, TreeNode** arpChild, TreeNode** arpParent)
{
    bool done = false;
    TreeNode* sibling = (*arpParent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*arpParent)->SetRed();
        RotateRight(arpTreeRoot, *arpParent);
        sibling = (*arpParent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *arpChild = *arpParent;
        *arpParent = (*arpParent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(arpTreeRoot, sibling);
            sibling = (*arpParent)->left;
        }
        sibling->SetColor((*arpParent)->IsBlack());
        (*arpParent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(arpTreeRoot, *arpParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2

// @f4 0x14000cf70  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper {
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(RbTree* arpTreeRoot, RbNode** apNode, RbNode** apParent, RbNode* apGrandparent) {
    RbNode* uncle = apGrandparent->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    RbNode* n = *apParent;
    if (*apNode == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *apNode;
        RbNode* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    RbNode* top = *apParent;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    RbNode* l = apGrandparent->m_left;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((RbNode*)parent2)->m_right == apGrandparent)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper

// @f4 0x14000d0c0  bscore/bstintrusiverbtree.h:491
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2 {
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(RbTree* arpTreeRoot, RbNode** apNode, RbNode** apParent, RbNode* apGrandparent) {
    RbNode* uncle = apGrandparent->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*apParent)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(apGrandparent->m_parentColor & ~(unsigned __int64)1);
        *apParent = grand;
        if (grand == 0)
            return true;
        *apNode = apGrandparent;
        apGrandparent->m_parentColor &= ~(unsigned __int64)1;
        return (*apParent)->m_color;
    }

    RbNode* n = *apParent;
    if (*apNode == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            arpTreeRoot->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *apNode;
        RbNode* oldB = *apParent;
        *apParent = oldA;
        *apNode = oldB;
    }

    RbNode* top = *apParent;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = apGrandparent->m_parentColor;
    RbNode* l = apGrandparent->m_right;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = apGrandparent;
    apGrandparent->m_parentColor &= 1;
    apGrandparent->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    apGrandparent->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)apGrandparent;
    }
    if (parent2 == 0)
        arpTreeRoot->m_root = l;
    else if (((RbNode*)parent2)->m_left == apGrandparent)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2

// @f4 0x14000d210  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper {
struct NodeD {
    void* pad0;
    void* pad8;
    NodeD* p10;
    NodeD* p18;
    void* pad20;
    size_t link;
};

void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(NodeD** arpTreeRoot, NodeD* apNode)
{
    NodeD* a = apNode->p18;
    size_t link = apNode->link;
    NodeD* parent = a->p10;

    a->p10 = apNode;
    apNode->link = (apNode->link & 1) | (size_t)a;
    link &= ~(size_t)1;
    apNode->p18 = parent;

    if (parent)
        parent->link = (parent->link & 1) | (size_t)apNode;

    if (!link)
        *arpTreeRoot = a;
    else if (((NodeD*)link)->p10 == apNode)
        ((NodeD*)link)->p10 = a;
    else
        ((NodeD*)link)->p18 = a;

    a->link = (a->link & 1) | link;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper

// @f4 0x14000d280  bscore/bstintrusiverbtree.h:436
namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2 {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(Tree* arpTreeRoot, TreeNode* apNode)
{
    TreeNode* replacement = apNode->left;
    TreeNode* parent = apNode->Parent();
    TreeNode* transferred = replacement->right;

    replacement->right = apNode;
    apNode->SetParent(replacement);
    apNode->left = transferred;
    if (transferred)
        transferred->SetParent(apNode);

    if (!parent)
        arpTreeRoot->root = replacement;
    else if (parent->right == apNode)
        parent->right = replacement;
    else
        parent->left = replacement;

    replacement->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2

// @f4 0x14000d2f0  VC/type_traits:1790
namespace ns_std_move_NiPointer {
void* std_move_NiPointer(void* _Arg)
{
    return _Arg;
}
}   // namespace ns_std_move_NiPointer

// @f4 0x14000d300  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_ctor {
extern "C" void BSTArrayBase_ctor(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor(&self->arr);
    return self;
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_ctor

// @f4 0x14000d330  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSActorPathingMessage_1_ctor {
extern "C" void BSTArrayBase_ctor(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* BSTSmallArray_BSActorPathingMessage_1_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor(&self->arr);
    return self;
}
}   // namespace ns_BSTSmallArray_BSActorPathingMessage_1_ctor

// @f4 0x14000d3a0  bspathfinding/BSPathManager.h:110
namespace ns_BSActorPathingMessageQueue_ctor {
// addr: 0x14000d3a0
// src: reasoned name

union BSSpinLock
{
    struct { volatile int32_t c; volatile int32_t d; } pair;
    volatile uint64_t q;
};

struct BSActorPathingMessageQueue
{
    volatile int32_t a;                // +0x00
    char pad0[4];
    int32_t b;                 // +0x08
    char pad1[0x1c];
    char sub[8];               // +0x28
    BSSpinLock MessagesALock;              // +0x30
};

extern "C" void BSTArrayBase_ctor(void*);

BSActorPathingMessageQueue* BSActorPathingMessageQueue_ctor(BSActorPathingMessageQueue* self)
{
    self->a = 0;
    self->b = 0x80000000;
    BSTArrayBase_ctor(&self->sub);
    self->MessagesALock.pair.c = 0;
    self->MessagesALock.pair.d = 0;
    self->MessagesALock.q;
    return self;
}
}   // namespace ns_BSActorPathingMessageQueue_ctor

// @f4 0x14000d400  bsresource/BSResourceEntryDB.h:432
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSDeferredPathHelper {
extern "C" void BSFixedString_ctor(void*);

struct S {
    uint64_t f0;
    uint8_t flag8;
    char pad9[7];
    uintptr_t obj10;
};

S* BSResource_EntryDBTraits_CArgs_ctor_BSModelDB(S* self)
{
    memset(self, 0, 8);
    uint32_t f = *(uint32_t*)((char*)self + 8);
    self->flag8 = (uint8_t)((f & 0xed) | 0x2d);
    BSFixedString_ctor(&self->obj10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSDeferredPathHelper

// @f4 0x14000d480  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_dtor {
struct ArrayStorage {
    uint32_t capacityAndFlags;
    union {
        void* heapData;
        uint8_t inlineData[24];
    };
    BSTArrayBase base;
};

extern "C" {
void BSTArray_DestructItems_BSActorPathingMessage(ArrayStorage* self, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ArrayStorage* self);
void BSTArrayBase_dtor(BSTArrayBase* base);
}

void BSTArray_DestructItems_BSActorPathingMessage_cleanup(ArrayStorage* self);

void BSTArray_DestructItems_BSActorPathingMessage_cleanup(ArrayStorage* self)
{
    if ((self->capacityAndFlags & 0x80000000u)
            ? self->inlineData
            : self->heapData) {
        BSTArray_DestructItems_BSActorPathingMessage(self, 0, self->base.size);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->base.size = 0;
    }

    BSTArrayBase_dtor(&self->base);
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_dtor

// @f4 0x14000d4d0
namespace ns_BSTSmallArray_BSActorPathingMessage_1_dtor {
extern "C" void BSTArray_DestructItems_BSActorPathingMessage(void* self, uint32_t a, uint32_t b);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x10];
    uint32_t unk20;
};

extern "C" void BSTSmallArray_BSActorPathingMessage_1_dtor(Cls* self)
{
    void* rax;
    if (self->flags & 0x80000000U) {
        rax = &self->data;
    } else {
        rax = self->data;
    }
    if (rax != nullptr) {
        BSTArray_DestructItems_BSActorPathingMessage(self, 0, self->unk20);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->unk20 = 0;
    }
    BSTArrayBase_dtor(&self->unk20);
}
}   // namespace ns_BSTSmallArray_BSActorPathingMessage_1_dtor

// @f4 0x14000d540  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSPathingSolution_BSTSmartPointerIntrusiveRefCount_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct S { long* ptr; };

void BSTSmartPointer_BSPathingSolution_BSTSmartPointerIntrusiveRefCount_dtor(S* self)
{
    long* rc = self->ptr;
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        BSPathingSolution_dtor(rc);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rc, 0);
    }
}
}   // namespace ns_BSTSmartPointer_BSPathingSolution_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x14000d5a0  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_NiNode {
class NiNode;
namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> NodeEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<NodeEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x14000d5a0
template <>
BSResource::RHandleType<NodeEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::~RHandleType() {
    NodeEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_NiNode

// @f4 0x14000d610
namespace ns_BSActorPathingMessage_dtor {
extern "C" long _InterlockedDecrement(volatile long* value);

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

struct BSPathingSolution {
    volatile long refCount;
};

struct CountedVtable {
    void (*destructor)(void* object, int mode);
};

struct BSPathingRequest {
    CountedVtable* vtable;
    volatile long refCount;
};

struct BSActorPathingMessage {
    void* field0;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
};

void BSActorPathingMessage_dtor(BSActorPathingMessage* holder)
{
    BSPathingSolution* counted = holder->spSolution;
    if (counted && !_InterlockedDecrement(&counted->refCount)) {
        BSPathingSolution_dtor(counted);
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, counted, false);
    }

    BSPathingRequest* object = holder->spRequest;
    if (object && !_InterlockedDecrement(&object->refCount))
        object->vtable->destructor(object, 1);
}
}   // namespace ns_BSActorPathingMessage_dtor

// @f4 0x14000d690
namespace ns_BSActorPathingMessageQueue_dtor {
struct SmallArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[3];
    };
    BSTArrayBase count;
};

struct SmallArrayOwner
{
    uint64_t header;
    SmallArrayStorage storage;
};

extern "C" {
void BSTArray_DestructItems_BSActorPathingMessage(SmallArrayStorage* storage, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* storage);
void BSTArrayBase_dtor(BSTArrayBase* count);
}

// src: Fallout 4 1.10.163 small-array cleanup routine.
void DestroySmallArrayStorage(SmallArrayOwner* self)
{
    SmallArrayStorage* storage = &self->storage;
    void* data = (storage->capacityAndFlags & 0x80000000u)
        ? storage->inlineData
        : storage->heapData;

    if (data)
    {
        BSTArray_DestructItems_BSActorPathingMessage(storage, 0, storage->count.size);
        BSTSmallArrayHeapAllocatorCore_Deallocate(storage);
        storage->count.size = 0;
    }

    BSTArrayBase_dtor(&storage->count);
}
}   // namespace ns_BSActorPathingMessageQueue_dtor

// @f4 0x14000d6e0  bssystem/BSTSmartPointer.h:579
namespace ns_BSIntrusiveRefCounted_dtor {
// Does nothing (an empty override or callback).
void BSIntrusiveRefCounted_dtor()
{
}
}   // namespace ns_BSIntrusiveRefCounted_dtor

// @f4 0x14000d6f0  bsresource/BSResourceEntryDB.h:442
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BSModelDB {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14000d6f0
namespace BSModelDB {
    struct DBTraits {
        // The load arguments occupy 16 bytes and require no destruction.
        typedef std::aligned_storage<16, 8>::type ArgsType;
    };
}

namespace BSResource {
    template <class Traits>
    class EntryDB;

    template <class Traits, class Database>
    struct EntryDBTraits;

    template <>
    struct EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> > {
        struct CArgs {
            BSModelDB::DBTraits::ArgsType UserArgs;
            BSFixedString NameText;

            ~CArgs();
        };
    };

    // src: PC_PDB_2019 0x14000d6f0
    EntryDBTraits<BSModelDB::DBTraits, EntryDB<BSModelDB::DBTraits> >::CArgs::~CArgs()
    {
    }
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BSModelDB
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")

// @f4 0x14000d700  bsresource/bsresourcestreamer.h:48
// Does nothing (an empty override or callback).
void BSResource_StreamerTraits_StreamRequest_dtor()
{
}

// @f4 0x14000d710  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSActorPathingMessageQueue_BGSDeferredPathHelper {
void BSActorPathingMessageQueue_scalar_deleting_dtor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_operator_assign_BSActorPathingMessageQueue_BGSDeferredPathHelper(RefPtr* self, void* apRhs)
{
    void* rcx = self->target;
    if (apRhs != rcx) {
        if (apRhs != 0) {
            _InterlockedIncrement((long*)apRhs);
        }
        self->target = apRhs;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                BSActorPathingMessageQueue_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSActorPathingMessageQueue_BGSDeferredPathHelper

// @f4 0x14000d750  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper {
struct BSPathingRequest
{
    virtual void unknown000(uint32_t decrement) = 0;
    long uiRefCount;
};

struct RefPointerSlot
{
    BSPathingRequest* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper(RefPointerSlot* target, RefPointerSlot* aRhs)
{
    BSPathingRequest* newPointer = aRhs->pointer;
    BSPathingRequest* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->uiRefCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->uiRefCount) == 0)
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper

// @f4 0x14000d790  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2 {
struct BSPathingRequest
{
    virtual void unknown000(int mode) = 0;
    long uiRefCount;
};

struct PointerHolder
{
    BSPathingRequest* value;
};

PointerHolder* BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2(PointerHolder* holder, BSPathingRequest* apRhs)
{
    BSPathingRequest* oldValue = holder->value;
    if (apRhs != oldValue)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->uiRefCount);
        holder->value = apRhs;
        if (oldValue != NULL && _InterlockedDecrement(&oldValue->uiRefCount) == 0)
            oldValue->unknown000(1);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_BSTSmartPointerIntrusiveRefCount_BGSDeferredPathHelper_2

// @f4 0x14000d7d0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper {
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct Ref { long count; };
struct S { Ref* ptr; };

S* BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(S* self, Ref** aRhs)
{
    Ref* nu = *aRhs;
    Ref* old = self->ptr;
    if (nu != old) {
        if (nu) _InterlockedIncrement(&nu->count);
        self->ptr = nu;
        if (old) {
            if (_InterlockedDecrement(&old->count) == 0) {
                BSPathingSolution_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, 0);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper

// @f4 0x14000d9d0
namespace ns_BSActorPathingMessage_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSActorPathingMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSActorPathingMessage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSActorPathingMessage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSActorPathingMessage_scalar_deleting_dtor

// @f4 0x14000da30
namespace ns_BSActorPathingMessageQueue_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14000da30
// Shared/AI/BGSDeferredPathHelper.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? acLocal : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

private:
    void DestructItems(uint32_t uiStart, uint32_t uiCount);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// Reasoned from its constructor, destructor and operator= (0x1424a4430, 0x14000d610, 0x1424a44d0); member names are not known.
class BSActorPathingMessage
{
public:
    ~BSActorPathingMessage();

    unsigned int uiType;                                                         // 0xFFFFFFFF when constructed
    NiPointer<NiRefObject> spObject;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSTSmallArray<BSActorPathingMessage, 1> MessagesA;
    BSSpinLock MessagesALock;
};

// BSActorPathingMessageQueue::`scalar deleting destructor'
void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* p, unsigned int uiFlags)
{
    p->BSActorPathingMessageQueue::~BSActorPathingMessageQueue();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSActorPathingMessageQueue_scalar_deleting_dtor

// @f4 0x14000dad0
namespace ns_BSPathingSolution_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSPathingSolution_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSPathingSolution_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSPathingSolution_scalar_deleting_dtor

// @f4 0x14000db30
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSModelDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSModelDB(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BSModelDB

// @f4 0x14000dbd0  bsresource/bsresourcestreamer.h:365
namespace ns_BSResource_Streamer_AcquireEntry_NiNode {
extern "C" void BSResource_EntryDBTraits_CArgs_operator_assign_BSModelDB(void* context, void* entry);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BSModelDB_owner(void* base, void* slot, void* context); // src: slot release

void* BSResource_EntryDBTraits_CArgs_operator_assign_BSModelDB_owner(void* base, void* apReq, void* arArgs)
{
    void*& value = *reinterpret_cast<void**>(static_cast<char*>(apReq) + 0x38);
    void* result = value;
    const uint32_t index = static_cast<uint32_t>(
        (static_cast<char*>(apReq) - static_cast<char*>(base) - 0x10000) >> 6);
    BSResource_EntryDBTraits_CArgs_operator_assign_BSModelDB(arArgs, static_cast<char*>(base) +
        (static_cast<size_t>(index) * 3 + 0xe080) * 8);
    value = 0;
    return result;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_NiNode

// @f4 0x14000dc20  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {
struct StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    StreamRequest** ppRoot;
    uint64_t ParentAndBlack;
    StreamRequest** ppTableSlot;
    void* pEntry;
};
}

namespace BSTLocklessQueue {
template <class T, unsigned long N, unsigned long M>
class PtrMultiProdCons {
public:
    T* QueueA[8192];
    char pad10000[0x80];
    volatile long uiQueueStart;
    char pad10084[0x7c];
    volatile long uiQueueFetched;
    char pad10104[0x7c];
    volatile long uiQueueEnd;
    char pad10184[0x7c];
    volatile long uiQueueAlloced;

    void Add(T* apElement);
};
}

// src: PC_PDB_2019 0x14000dc20
void BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamRequest, 8192, 0>::Add(BSResource::StreamRequest* apElement)
{
    long allocated = uiQueueEnd;
    for (;;) {
        if (((uiQueueStart ^ (allocated + 1)) & 0x1fff) == 0) {
            Sleep(0);
            allocated = uiQueueEnd;
            continue;
        }
        if (_InterlockedCompareExchange(&uiQueueEnd, allocated + 1, allocated) == allocated) {
            break;
        }
        allocated = uiQueueEnd;
    }
    QueueA[allocated & 0x1fff] = apElement;
    long fetched = uiQueueFetched;
    while (QueueA[fetched & 0x1fff]) {
        if (uiQueueFetched == uiQueueEnd) {
            break;
        }
        if (_InterlockedCompareExchange(&uiQueueFetched, fetched + 1, fetched) != fetched) {
            break;
        }
        fetched = uiQueueFetched;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_NiNode

// @f4 0x14000dcf0  bsresource/BSResourceEntryDB.h:620
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSModelDB {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void BSModelDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BSResource_EntryDBBase_CallFactoryCreate_BSModelDB(void* a, void* arspCurr, void* apNameText, void* arUserArgs, char* apEntry)
{
    BSModelDB_DBTraits_Create(arspCurr, apNameText, arUserArgs, apEntry + 0x20, apEntry + 0x28);
    goto done;
done:;
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSModelDB

// @f4 0x14000dd30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Clear {
extern void BSTArray_DestructItems_BSActorPathingMessage(void*, int, uint32_t);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Clear(uint32_t* self, uint8_t abFreeMemory)
{
    void* p = (*self & 0x80000000u) ? (void*)(self + 2) : *(void**)(self + 2);
    if (!p) return;
    BSTArray_DestructItems_BSActorPathingMessage(self, 0, *(uint32_t*)((char*)self + 0x20));
    if (abFreeMemory) BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    *(uint32_t*)((char*)self + 0x20) = 0;
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Clear

// @f4 0x14000dfe0  bsresource/BSResourceEntryDB.h:1569
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BSModelDB_DBTraits_Force(uint8_t* arena, HandleStateWord** arHandle)
{
    HandleStateWord* object = *arHandle;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Force

// @f4 0x14000e120  bscore/bstintrusiverbtree.h:94
namespace ns_BSTIntrusiveRBTree_Insert_NiNode {
class NiNode;
namespace BSModelDB { struct DBTraits {}; }

namespace BSResource {
template <class T, class U> class Entry {};
template <class T> class EntryDB {};
template <class T, class U> struct EntryDBTraits { struct CArgs {}; };
template <class T, class U> class RHandleType {};

template <class HandleT, uint32_t N>
struct StreamerTraits {
    struct StreamRequest {
        uint64_t KeyHigh;
        uint64_t KeyLow;
        StreamRequest* pLeft;
        StreamRequest* pRight;
        StreamRequest** ppRoot;
        uint64_t ParentAndBlack;
        StreamRequest** ppTableSlot;
        void* pEntry;
    };

    struct StreamRequestKey {
        const StreamRequest* pReq;

        explicit StreamRequestKey(const StreamRequest* req) : pReq(req) {}

        bool operator<(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow < o.pReq->KeyLow)) | (pReq->KeyHigh < o.pReq->KeyHigh);
        }

        bool operator>(const StreamRequestKey& o) const {
            return ((pReq->KeyHigh == o.pReq->KeyHigh) & (pReq->KeyLow > o.pReq->KeyLow)) | (pReq->KeyHigh > o.pReq->KeyHigh);
        }
    };

    struct RBTNodeAccess {
        static StreamRequest* GetLeftChild(const StreamRequest* n) { return n->pLeft; }
        static StreamRequest* GetRightChild(const StreamRequest* n) { return n->pRight; }
        static void SetLeftChild(StreamRequest* n, StreamRequest* c) { n->pLeft = c; }
        static void SetRightChild(StreamRequest* n, StreamRequest* c) { n->pRight = c; }
        static StreamRequest* GetParent(const StreamRequest* n) {
            return reinterpret_cast<StreamRequest*>(n->ParentAndBlack & ~static_cast<uintptr_t>(1));
        }
        static bool IsRed(const StreamRequest* n) {
            return (~n->ParentAndBlack & 1) != 0;
        }
        static StreamRequestKey GetKey(const StreamRequest* n);
    };
};

}  // namespace BSResource

typedef BSResource::StreamerTraits<
    BSResource::RHandleType<
        BSResource::Entry<
            NiPointer<NiNode>,
            BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>,
        BSResource::EntryDB<BSModelDB::DBTraits> >,
    4096> Traits;

extern "C" const Traits::StreamRequest BSResource_StreamerTraits_MaxKeyValue_NiNode;

template <>
inline Traits::StreamRequestKey Traits::RBTNodeAccess::GetKey(const Traits::StreamRequest* n) {
    return n ? StreamRequestKey(n) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_NiNode);
}

template <class Node, class Key, class Access>
class BSTIntrusiveRBTree {
    struct LeftRight {};
    struct RightLeft {};

    template <class Dir>
    static bool ResolveInsertUpwards(Node*& arpTreeRoot, Node*& apCurrent, Node*& apParent, Node* apGrandParent);

public:
    static void Insert(Node*& arpTreeRoot, Node* apInsertNode, Node*& arpCurrent);
};

// src: PC_PDB_2019 0x14000e120
template <>
void BSTIntrusiveRBTree<
    Traits::StreamRequest,
    Traits::StreamRequestKey,
    Traits::RBTNodeAccess>::Insert(
    Traits::StreamRequest*& arpTreeRoot,
    Traits::StreamRequest* apInsertNode,
    Traits::StreamRequest*& arpCurrent) {
    if (!arpTreeRoot) {
        apInsertNode->ParentAndBlack = 1;
        apInsertNode->ppRoot = &arpTreeRoot;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    Traits::StreamRequest* pparent;
    Traits::StreamRequest* pcurrent = arpTreeRoot;
    const Traits::StreamRequestKey& insertKey = Traits::RBTNodeAccess::GetKey(apInsertNode);
    bool found = false;
    do {
        pparent = pcurrent;
        const Traits::StreamRequestKey& curKey = Traits::RBTNodeAccess::GetKey(pcurrent);
        if (insertKey < curKey) {
            pcurrent = pcurrent->pLeft;
        } else if (insertKey > curKey) {
            pcurrent = pcurrent->pRight;
        } else {
            arpCurrent = pcurrent;
            found = true;
        }
    } while (pcurrent && !found);

    if (!found) {
        Traits::StreamRequest* cur = apInsertNode;
        Traits::StreamRequest* par = pparent;
        apInsertNode->pLeft = 0;
        apInsertNode->pRight = 0;
        apInsertNode->ParentAndBlack = reinterpret_cast<uintptr_t>(par) & ~static_cast<uintptr_t>(1);
        cur->ppRoot = &arpTreeRoot;
        if (insertKey < Traits::RBTNodeAccess::GetKey(par)) {
            par->pLeft = apInsertNode;
        } else {
            par->pRight = apInsertNode;
        }
        if (Traits::RBTNodeAccess::IsRed(par)) {
            for (;;) {
                Traits::StreamRequest* grandParent = Traits::RBTNodeAccess::GetParent(par);
                bool done = (par == grandParent->pLeft)
                    ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, cur, pparent, grandParent)
                    : ResolveInsertUpwards<RightLeft>(arpTreeRoot, cur, pparent, grandParent);
                if (done) {
                    break;
                }
                par = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_NiNode

// @f4 0x14000e4d0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_NiNode {
struct QueueE4 {
    void* slots[0x2000];
    volatile long head;
    uint8_t pad0[0x7c];
    volatile long c;
    uint8_t pad1[0x7c];
    volatile long tail;
};

void* BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(QueueE4* self)
{
    long pos = self->head;
    while (pos != self->tail) {
        if (_InterlockedCompareExchange(&self->head, pos + 1, pos) == pos)
            goto got;
        pos = self->head;
    }
    return nullptr;

got:
    void* result = self->slots[(uint32_t)pos & 0x1fff];
    self->slots[(uint32_t)pos & 0x1fff] = nullptr;

    long cc = self->c;
    if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr) {
        for (;;) {
            if (self->c == self->head)
                break;
            if (_InterlockedCompareExchange(&self->c, cc + 1, cc) != cc)
                break;
            cc = self->c;
            if (self->slots[(uint32_t)self->c & 0x1fff] == nullptr)
                continue;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_NiNode

// @f4 0x14000e590  bsresource/bsresourcestreamer.h:653
namespace ns_BSResource_Streamer_PopMatchingEntry_NiNode {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    uint32_t uiState;
};

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x10];
    StreamRequest** ppSlot;
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

struct CArgs {
    uint64_t data[3];
};

} // namespace BSResource

extern "C" {
void __fastcall BSResource_Streamer_ConsumeToSchedule_NiNode(void* streamer, BSResource::StreamRequest** appDeadHead);
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_NiNode(void* streamer, const BSResource::Entry* entry);
void __fastcall BSResource_EntryDBTraits_CArgs_operator_assign_BSModelDB(BSResource::CArgs* dst, const BSResource::CArgs* src);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_NiNode(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_NiNode(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ReleaseRequestList_NiNode(void* streamer, BSResource::StreamRequest*& arpDeadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad00[0x10000];
    StreamRequest aRequests[1];
    uint8_t padMid[0x603c0];
    CArgs aArgs[4096];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pBestNode;
    StreamRequest* volatile pSentinel;
    uint32_t uiActiveCount;

    Entry* PopMatchingEntry(const Entry* apEntry, CArgs& arArgs);
};

// Pops a matching stream request for the given entry from the streamer queue.
// src: PC_PDB_2019 0x14000e590
Entry* Streamer::PopMatchingEntry(const Entry* apEntry, CArgs& arArgsResult) {
    Entry* pResult = 0;
    StreamRequest* pdead = 0;
    BSResource_Streamer_ConsumeToSchedule_NiNode(this, &pdead);
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_NiNode(this, apEntry);
        if (pReq) {
            pResult = pReq->pEntry;
            BSResource_EntryDBTraits_CArgs_operator_assign_BSModelDB(&arArgsResult, &aArgs[static_cast<uint32_t>(pReq - aRequests)]);
            pReq->pEntry = 0;
            if (pReq == pBestNode) {
                pBestNode = BSTIntrusiveRBTree_Iterate_NiNode(pReq);
            }
            BSTIntrusiveRBTree_Remove_NiNode(pReq);
            StreamRequest** ppSlot = pReq->ppSlot;
            *ppSlot = pSentinel;
            StreamRequest* pOld = pdead;
            pReq->ppSlot = 0;
            --uiActiveCount;
            pdead = pReq;
            pReq->pNextDead = pOld;
        }
    }
    BSResource_Streamer_ReleaseRequestList_NiNode(this, pdead);
    return pResult;
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_PopMatchingEntry_NiNode

// @f4 0x14000e6f0  bsresource/bsresourceentryqueue.h:47
namespace ns_BSResource_EntryQueue_Push_NiNode {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_NiNode(LinkQueue* queue, LinkNode* apEntry)
{
    if (!apEntry) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = apEntry;
    queue->tail = &apEntry->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_NiNode

// @f4 0x14000e820  bspathfinding/BSPathManager.h:260
namespace ns_BSPathManager_QInstance {
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern char BSPathManager_QInstance_instance;
extern char atexit_BSPathManager_QInstance_instance;
void BSPathManager_ctor(void*);
void atexit_atonexit(void*);
char* BSPathManager_QInstance()
{
    char* p = &BSPathManager_QInstance_instance;
    uint32_t v = BSPathManager_QInstance_local_static_guard;
    if (!(v & 1)) {
        BSPathManager_QInstance_local_static_guard = v | 1;
        BSPathManager_ctor(p);
        atexit_atonexit(&atexit_BSPathManager_QInstance_instance);
    }
    return p;
}
}   // namespace ns_BSPathManager_QInstance

// @f4 0x14000ea20  bssystem/BSTSmartPointer.h:428
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSTSmartPointerIntrusiveRefCount_BSPathingSolution_Release(long* rc)
{
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        BSPathingSolution_dtor(rc);
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rc, 0);
    }
}

// @f4 0x14000ea70  bsresource/BSResourceEntryDB.h:534
namespace ns_BSResource_EntryDBBase_Release_BSModelDB {
// BSResource::EntryDBBase<...>::Release
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_NiNode(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[512];         // +0x0000
    unsigned int m_uiCount;             // +0x3000
};

struct EntryDBBase
{
    char             m_pad00[0x88600];
    EntryBucketQueue ReleaseQueue;      // +0x88600

    void Release(Entry *apEntry);
};

void EntryDBBase::Release(Entry *apEntry)
{
    if (!BSResource_EntryDBBaseUtil_ReleaseEntryAction(apEntry))
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 511;

    Bucket *bucket = &queue.m_Buckets[a[0] & 511];
    BSResource_EntryQueue_Push_NiNode(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_Release_BSModelDB

// @f4 0x14000eac0  bsresource/BSResourceEntryDB.h:315
namespace ns_BSResource_RHandleType_Release_NiNode {
class NiNode;

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase {
        uint64_t unk0;
        uint64_t unk8;
        uint64_t unk10;
    };

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class A> class Entry : public EntryBase {
    public:
        Entry* pNext;
        T Data;
        uint32_t UserFlags;
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        static void Release(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// src: PC_PDB_2019 0x14000eac0
template <>
void BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::Release(ModelEntry* apEntry) {
    if (apEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(apEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(apEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_Release_NiNode

// @f4 0x14000eb20  bsresource/bsresourcestreamer.h:289
namespace ns_BSResource_Streamer_ReleaseRequest_NiNode {
// addr: 0x14000eb20
// src: PC_PDB_2019 0x14000eb20
// src: public symbol name, PC_PDB_2019 0x14000eb20

// BSFixedString
struct LocalBSFixedString
{
    const char* pData;

    ~LocalBSFixedString() { BSFixedString_dtor(); }

    // release
    void BSFixedString_dtor() throw();
};

// BSResource::EntryBase
struct LocalEntryBase;

// BSResource::EntryDBBaseUtil::ReleaseEntryAction
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(LocalEntryBase* apEntry) throw();

// BSResource::EntryQueue
struct LocalEntryQueue
{
    LocalEntryBase* pHead;
    LocalEntryBase* pTail;
    uint32_t uiCount;
    uint32_t uiPad;

    // Push
    void BSResource_EntryQueue_Push_NiNode(LocalEntryBase* apEntry) throw();
};

// BSResource::EntryDB for model entries
struct LocalEntryDB
{
    uint8_t pad00000[0x88700];
    LocalEntryQueue queues[512];
    uint32_t uiQueueIndex;
};

extern LocalEntryDB* BSTSingletonSDMBase_pinstanceS_BSModelDB;

// BSResource::RHandleType
struct RHandle
{
    LocalEntryBase* pEntry;

    RHandle(LocalEntryBase* apEntry) : pEntry(apEntry) {}

    ~RHandle()
    {
        LocalEntryBase* pOld = pEntry;
        if (pOld)
        {
            LocalEntryDB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pOld))
            {
                uint32_t uiPrev = pDB->uiQueueIndex + 511;
                uint64_t uiSlot = uiPrev ^ (uiPrev & ~511u);
                ((LocalEntryQueue*)&((void**)pDB->queues)[uiSlot + uiSlot * 2])->BSResource_EntryQueue_Push_NiNode(pOld);
            }
        }
    }
};

// BSResource::EntryDBTraits::CArgs
struct LocalCArgs
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    LocalBSFixedString name;
};

// BSResource::StreamerTraits::StreamRequest
struct LocalStreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
    uint8_t pad10[0x28];
    LocalEntryBase* pEntry;
};

// BSTLocklessQueue::PtrMultiProdCons
struct LocalPtrMultiProdCons
{
    LocalStreamRequest* cells[0x2000];
    uint8_t areas[0x200];

    // Add
    void BSTLocklessQueue_PtrMultiProdCons_Add_NiNode(LocalStreamRequest* apObject) throw();
};

// resource streamer with 4096 request slots
struct Streamer
{
    LocalStreamRequest* pTable[0x2000];
    LocalStreamRequest objects[0x1000];
    LocalPtrMultiProdCons freeList;
    LocalPtrMultiProdCons queue;
    LocalCArgs cargs[0x1000];

    // ReleaseRequest
    void BSResource_Streamer_ReleaseRequest_NiPointer(LocalStreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ReleaseRequest_NiPointer(LocalStreamRequest* apReq)
{
    RHandle kHandle(apReq->pEntry);
    apReq->pEntry = 0;

    cargs[static_cast<uint32_t>(apReq - objects)].~LocalCArgs();

    queue.BSTLocklessQueue_PtrMultiProdCons_Add_NiNode(apReq);
}
}   // namespace ns_BSResource_Streamer_ReleaseRequest_NiNode

// @f4 0x14000ecd0  bscore/bstintrusiverbtree.h:204
namespace ns_BSTIntrusiveRBTree_Remove_NiNode {
struct Node;
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(Node** root, Node** fixNode, Node** fixParent);
extern "C" bool BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(Node** root, Node** fixNode, Node** fixParent);

struct Node {
    uint8_t pad_0[0x10];
    Node* left;
    Node* right;
    Node** root;
    uintptr_t parentColor;
};

// Unlinks and rebalances a red-black tree node.
// src: reasoned name
void UnlinkRBNode(Node* z) {
    bool isBlack = (z->parentColor & 1) != 0;
    Node** rootPtr = z->root;
    Node* leftNode = z->left;
    Node* y = z;
    Node* fixNode;
    Node* pparent;
    Node* fn;
    Node* fp;
    Node* nRight;

    if (!leftNode) {
        fn = z->right;
        fixNode = fn;
    } else {
        nRight = z->right;
        if (!nRight) {
            fn = leftNode;
            fixNode = fn;
        } else {
            y = nRight;
            while (y->left) {
                y = y->left;
            }
            fn = y->right;
            fixNode = fn;
        }
    }

    if (y == z) {
        fp = (Node*)(z->parentColor & ~(uintptr_t)1);
        pparent = fp;
        if (fn) {
            fn->parentColor &= 1;
            fn->parentColor |= (uintptr_t)fp;
        }
        if (fp) {
            if (z == fp->left) {
                fp->left = fn;
            } else {
                fp->right = fn;
            }
        } else {
            *rootPtr = fn;
        }
    } else {
        leftNode->parentColor &= 1;
        leftNode->parentColor |= (uintptr_t)y;
        y->left = leftNode;
        if (nRight == y) {
            fp = y;
            pparent = fp;
        } else {
            fp = (Node*)(y->parentColor & ~(uintptr_t)1);
            pparent = fp;
            if (fn) {
                fn->parentColor &= 1;
                fn->parentColor |= (uintptr_t)fp;
            }
            fp->left = fn;
            y->right = nRight;
            nRight->parentColor &= 1;
            nRight->parentColor |= (uintptr_t)y;
        }
        Node* zParent = (Node*)(z->parentColor & ~(uintptr_t)1);
        if (zParent) {
            if (z == zParent->left) {
                zParent->left = y;
            } else {
                zParent->right = y;
            }
        } else {
            *rootPtr = y;
        }
        y->parentColor &= 1;
        y->parentColor |= (uintptr_t)zParent;
        bool yBlack = (y->parentColor & 1) != 0;
        if (isBlack) y->parentColor |= 1;
        else y->parentColor &= ~(uintptr_t)1;
        isBlack = yBlack;
    }

    if (isBlack) {
        bool stop = false;
        while (!stop) {
            if (fn == *rootPtr) break;
            if (fn && (fn->parentColor & 1) == 0) break;
            if ((fn == fp->left)
                ? BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper(rootPtr, &fixNode, &pparent)
                : BSTIntrusiveRBTree_RebalanceAfterRemove_BSResource_StreamerTraits_RHandleType_BGSDeferredPathHelper_2(rootPtr, &fixNode, &pparent)) {
                fn = fixNode;
                break;
            }
            fn = fixNode;
            fp = pparent;
        }
        if (fn) {
            fn->parentColor |= 1;
        }
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Remove_NiNode

// @f4 0x14000eea0  bsresource/bsresourcestreamer.h:540
namespace ns_BSResource_Streamer_RescheduleEntry_NiNode {
extern "C" {
__declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace BSResource {

struct Entry {
    uint32_t pad00[3];
    volatile uint32_t uiState;
};

inline bool IsPending(const Entry* e) {
    if (!e) {
        return false;
    }
    uint32_t s = e->uiState & 0x70000000;
    return s != 0x30000000 && s != 0x40000000 && s != 0x50000000;
}

struct StreamRequest {
    uint64_t uiKey;
    uint8_t pad08[0x10];
    StreamRequest* pNextDead;
    uint8_t pad20[0x18];
    Entry* pEntry;
};

struct LightLock {
    volatile long lock;
    void Lock() {
        struct { uint32_t n; } spins = { 0 };
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0) {
            if (spins.n < 10000) {
                ++spins.n;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
};

struct AutoLightLock {
    LightLock* pLock;
    explicit AutoLightLock(LightLock& rLock) : pLock(&rLock) {
        pLock->Lock();
    }
    ~AutoLightLock() {
        if (pLock) {
            pLock->Unlock();
        }
    }
};

} // namespace BSResource

extern "C" {
BSResource::StreamRequest* __fastcall BSResource_Streamer_TableFind_NiNode(void* streamer, const BSResource::Entry* entry);
BSResource::StreamRequest* __fastcall BSTIntrusiveRBTree_Iterate_NiNode(BSResource::StreamRequest* node);
void __fastcall BSTIntrusiveRBTree_Remove_NiNode(BSResource::StreamRequest* node);
void __fastcall BSResource_Streamer_ScheduleRequest_NiNode(void* streamer, BSResource::StreamRequest* req);
BSResource::StreamRequest* __fastcall BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(void* queue);
void __fastcall BSResource_Streamer_TableInsert_NiNode(void* streamer, BSResource::StreamRequest* req);
void __fastcall BSResource_Streamer_ReleaseRequestList_NiNode(void* streamer, BSResource::StreamRequest*& deadHead);
}

namespace BSResource {

struct Streamer {
    uint8_t pad0[0x50000];
    uint8_t kQueue[0x38400];
    LightLock kLock;
    uint8_t padLock[0x8c];
    StreamRequest* pCurrent;

    void RescheduleEntry(Entry* apEntry, uint32_t auiPriority);
};

// Reschedules a queued or active stream request to a higher priority.
// src: PC_PDB_2019 0x14000eea0
void Streamer::RescheduleEntry(Entry* apEntry, uint32_t aNew) {
    if (!apEntry) {
        return;
    }
    uint32_t state = apEntry->uiState & 0x70000000;
    if (state == 0x30000000 || state == 0x40000000 || state == 0x50000000) {
        return;
    }

    StreamRequest* pdead = 0;
    {
        AutoLightLock guard(kLock);
        StreamRequest* pReq = BSResource_Streamer_TableFind_NiNode(this, apEntry);
        if (pReq) {
            if (static_cast<uint32_t>(pReq->uiKey >> 32) > aNew) {
                if (pReq == pCurrent) {
                    pCurrent = BSTIntrusiveRBTree_Iterate_NiNode(pReq);
                }
                BSTIntrusiveRBTree_Remove_NiNode(pReq);
                pReq->uiKey = (static_cast<uint64_t>(aNew) << 32) | static_cast<uint32_t>(pReq->uiKey);
                BSResource_Streamer_ScheduleRequest_NiNode(this, pReq);
            }
        } else {
            for (StreamRequest* pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(kQueue); pQReq != 0; pQReq = BSTLocklessQueue_PtrMultiProdCons_Next_NiNode(kQueue)) {
                _mm_mfence();
                if (IsPending(pQReq->pEntry)) {
                    if (pQReq->pEntry == apEntry) {
                        pQReq->uiKey = (pQReq->uiKey & 0xFFFFFFFFULL) | (static_cast<uint64_t>(aNew) << 32);
                    }
                    BSResource_Streamer_ScheduleRequest_NiNode(this, pQReq);
                    BSResource_Streamer_TableInsert_NiNode(this, pQReq);
                    continue;
                }
                StreamRequest* pOld = pdead;
                pdead = pQReq;
                pQReq->pNextDead = pOld;
            }
        }
    }
    BSResource_Streamer_ReleaseRequestList_NiNode(this, pdead);
}

} // namespace BSResource
}   // namespace ns_BSResource_Streamer_RescheduleEntry_NiNode

// @f4 0x14000f080  bsresource/bsresourcestreamer.h:325
namespace ns_BSResource_Streamer_ScheduleRequest_NiNode {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_NiNode;

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_NiNode(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x88488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_NiNode);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_NiNode(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_NiNode(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_NiNode(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_NiNode

// @f4 0x14000f140  bspathfinding/BSPathingStart.h:82
    struct BSPathingStart { uint8_t pad[0x2b]; uint8_t flag;
    void SetLocation();
};
void BSPathingLocation_operator_assign(void*);
void BSPathingStart::SetLocation()
{
    uint8_t saved = flag;
    BSPathingLocation_operator_assign(this);
    flag = saved;
}

// @f4 0x14000f170  bspathfinding/BSPathingRequest.h:125
namespace ns_BSPathingRequest_SetOrigin {
struct S170 { uint8_t pad[0x2b]; uint8_t flag; };
void BSPathingLocation_operator_assign(void*);
void BSPathingRequest_SetOrigin(void* p)
{
    S170* self = (S170*)((char*)p + 0x10);
    uint8_t saved = self->flag;
    BSPathingLocation_operator_assign(self);
    self->flag = saved;
}
}   // namespace ns_BSPathingRequest_SetOrigin

// @f4 0x14000f250  bsresource/bsresourcestreamer.h:222
namespace ns_BSResource_Streamer_TableFind_NiNode {
void* BSResource_Streamer_TableFind_NiNode(const uint8_t* table, uint64_t apEntry)
{
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x884a0);
    uint32_t index = static_cast<uint32_t>(apEntry >> 4) & 0x1fff;
    void* result = 0;
    uint32_t probes = 0x2000;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x88498)) {
            if (*reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(entry) + 0x38) == apEntry) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x1fff;
        --probes;
    }

    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_NiNode

// @f4 0x14000f2d0  bsresource/bsresourcestreamer.h:191
namespace ns_BSResource_Streamer_TableInsert_NiNode {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableInsert_NiNode(Table* table, Node* apReq) {
    uint32_t index = (uint32_t)((apReq->hash >> 4) & 0x1fff);
    uint32_t found = 0x2000;
    for (uint32_t i = 0x2000; found == 0x2000 && i; --i) {
        Node* b = table->buckets[index];
        if (!b || b == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x1fff;
    }
    Node** slot = &table->buckets[found];
    apReq->slot = slot;
    *slot = apReq;
    ++table->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_NiNode

// @f4 0x14000f340  bsresource/bsresourcestreamer.h:211
namespace ns_BSResource_Streamer_TableRemove_NiNode {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableRemove_NiNode(Table* table, Node* apReq) {
    *apReq->slot = table->sentinel;
    apReq->slot = nullptr;
    --table->count;
}
}   // namespace ns_BSResource_Streamer_TableRemove_NiNode

// @f4 0x14000f360  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_NiNode {
struct Sf360 { char pad[0x88490]; void* p; };
void* BSTIntrusiveRBTree_Iterate_NiNode(void*);
void BSTIntrusiveRBTree_Remove_NiNode(void*);
void BSResource_Streamer_UnscheduleRequest_NiNode(Sf360* self, void* apReq)
{
    if (apReq == self->p) self->p = BSTIntrusiveRBTree_Iterate_NiNode(apReq);
    BSTIntrusiveRBTree_Remove_NiNode(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_NiNode

// @f4 0x1429a0010  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper

// @f4 0x1429a0040  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDeferredPathHelper {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDeferredPathHelper(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDeferredPathHelper

// @f4 0x1429a0050  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDeferredPathHelper {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDeferredPathHelper();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDeferredPathHelper()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDeferredPathHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDeferredPathHelper

// @f4 0x1429a0060  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper

// @f4 0x1429a0070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper

// @f4 0x1429a0080  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSDeferredPathHelper {
extern float DEG_1_BGSDeferredPathHelper;
extern float DEG_15_BGSDeferredPathHelper;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDeferredPathHelper()
{
    DEG_15_BGSDeferredPathHelper = DEG_1_BGSDeferredPathHelper * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDeferredPathHelper

// @f4 0x1429a00a0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSDeferredPathHelper;
extern float DEG_1_BGSDeferredPathHelper;

void init_DEG_1_BGSDeferredPathHelper()
{
    DEG_1_BGSDeferredPathHelper = DEG_TO_RAD_BGSDeferredPathHelper;
}

// @f4 0x1429a00c0  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDeferredPathHelper {
extern unsigned char EmptyIdentifierSC_BGSDeferredPathHelper[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDeferredPathHelper()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSDeferredPathHelper, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDeferredPathHelper

// @f4 0x1429a00d0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDeferredPathHelper {
extern float fHk2BSScaleSC_BGSDeferredPathHelper;
extern float fBS2HkScaleSC_BGSDeferredPathHelper;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDeferredPathHelper()
{
    fBS2HkScaleSC_BGSDeferredPathHelper = 1.0f / fHk2BSScaleSC_BGSDeferredPathHelper;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDeferredPathHelper

// @f4 0x1429a00f0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDeferredPathHelper {
extern float DEG_15_BGSDeferredPathHelper;
extern float fMaxAngleToConsiderForwardC_BGSDeferredPathHelper;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDeferredPathHelper()
{
    fMaxAngleToConsiderForwardC_BGSDeferredPathHelper = DEG_15_BGSDeferredPathHelper;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDeferredPathHelper

// @f4 0x1429a0110  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDeferredPathHelper {
extern float DEG_1_BGSDeferredPathHelper;
extern float fSmallAngleS_BGSDeferredPathHelper;

void init_Movement_Constants_fSmallAngleS_BGSDeferredPathHelper()
{
    fSmallAngleS_BGSDeferredPathHelper = DEG_1_BGSDeferredPathHelper;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDeferredPathHelper

// @f4 0x1429a0130  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDeferredPathHelper {
extern float DEG_1_BGSDeferredPathHelper;
extern float fSmallAngleSpeedS_BGSDeferredPathHelper;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDeferredPathHelper()
{
    fSmallAngleSpeedS_BGSDeferredPathHelper = DEG_1_BGSDeferredPathHelper;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDeferredPathHelper

// @f4 0x1429a0150  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDeferredPathHelper {
extern "C" float fBS2HkScaleSC_BGSDeferredPathHelper;
extern "C" float vBS2HkScaleSC_BGSDeferredPathHelper;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDeferredPathHelper;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDeferredPathHelper;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDeferredPathHelper()
{
    float v = fBS2HkScaleSC_BGSDeferredPathHelper;
    vBS2HkScaleSC_BGSDeferredPathHelper = v;
    vBS2HkScaleSC_m128_f32_1_BGSDeferredPathHelper = v;
    vBS2HkScaleSC_m128_f32_2_BGSDeferredPathHelper = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDeferredPathHelper

// @f4 0x1429a0180  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDeferredPathHelper {
extern float fHk2BSScaleSC_BGSDeferredPathHelper;
extern float vHk2BSScaleSC_BGSDeferredPathHelper;
extern float vHk2BSScaleSC_m128_f32_1_BGSDeferredPathHelper;
extern float vHk2BSScaleSC_m128_f32_2_BGSDeferredPathHelper;

void init_bhkConvert_vHk2BSScaleSC_BGSDeferredPathHelper()
{
    const float defaultComponent = fHk2BSScaleSC_BGSDeferredPathHelper;
    vHk2BSScaleSC_BGSDeferredPathHelper = defaultComponent;
    vHk2BSScaleSC_m128_f32_1_BGSDeferredPathHelper = defaultComponent;
    vHk2BSScaleSC_m128_f32_2_BGSDeferredPathHelper = defaultComponent;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDeferredPathHelper

// @f4 0x142b517c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper {
// Reference-counted object: virtual slots, then a 32-bit count.
struct NiRefObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long m_uiRefCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    NiRefObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_Pathing;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; index >= 0; --index) {
        --cursor;
        NiRefObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper

// @f4 0x142b51820
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSDeferredPathHelper()
{
}

// @f4 0x142b51830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSDeferredPathHelper

// @f4 0x142b51840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSDeferredPathHelper

// @f4 0x142b51850
namespace ns_atexit_BSPathManager_QInstance_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPathManager_QInstance_instance;
void BSPathManager_dtor(void *object);

void atexit_BSPathManager_QInstance_instance() { BSPathManager_dtor(&BSPathManager_QInstance_instance); }
}   // namespace ns_atexit_BSPathManager_QInstance_instance
