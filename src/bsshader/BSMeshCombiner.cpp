// Functions of bsshader/BSMeshCombiner in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/BlockTree.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/TreeBlock.h"
#include "types/BSShaderMaterial.h"
#include "types/BSShaderProperty.h"
#include "types/BSLeafAnimNode.h"
#include "types/BSMeshLODTriShape.h"
#include "types/BSFadeNode.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BSMeshCombiner.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "shared/Handler.h"
#include "types/MeshOffsetsEntry.h"
#include "enums/BSVisit.h"

// @f4 0x14283b5a0  bsshader/BSMeshCombiner.cpp:142
namespace ns_BSMeshCombiner_AddLODTriShape {
struct BSMeshLODTriShape {
    uint8_t unk00[0x170];
    uint32_t counts[3];
};

void BSMeshCombiner_AddTriShape(void* a, BSMeshLODTriShape* ctx, uint8_t flag, uint16_t index, int slot, uint32_t count, void* arg, int* out);

void BSMeshCombiner_AddLODTriShape(BSMeshCombiner* a, BSMeshLODTriShape* apShape, bool abPreserveMarkers, BSLeafAnimNode* apRootLeafAnim)
{
    int addindex = -1;
    uint16_t total = 0;
    uint32_t i = 0;
    while (i < 3) {
        uint32_t count = apShape->counts[i];
        if (count != 0) {
            BSMeshCombiner_AddTriShape(a, apShape, abPreserveMarkers, total, (int)count, i, apRootLeafAnim, &addindex);
        }
        uint16_t c = (uint16_t)count;
        c = (uint16_t)(c + c * 2);
        total = (uint16_t)(total + c);
        ++i;
    }
}
}   // namespace ns_BSMeshCombiner_AddLODTriShape

// @f4 0x14283b650  bsshader/BSMeshCombiner.cpp:159
namespace ns_BSMeshCombiner_AddAllMeshes {
struct Localm28;
struct Local8;

struct Localm28
{
	unsigned __int64 u0;
	void* p8;
	void* p10;
};

struct Local8
{
	unsigned int u0;
};

void BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(unsigned __int64, void*);

unsigned int BSMeshCombiner_AddAllMeshes(unsigned __int64 auiArg0, unsigned __int64 apObject, bool abPreserveMarkers)
{
	Localm28 kLocalm28;
	Local8 kLocal8;
	kLocalm28.u0 = auiArg0;
	kLocalm28.p8 = &abPreserveMarkers;
	kLocalm28.p10 = &kLocal8;
	kLocal8.u0 = 0;
	BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(apObject, &kLocalm28);
	return kLocal8.u0;
}
}   // namespace ns_BSMeshCombiner_AddAllMeshes

// @f4 0x14283b940  bsshader/BSMeshCombiner.cpp:205
namespace ns_BSMeshCombiner_CanCombine {
extern "C" uint64_t BSGeometry_GetVertexDesc(void* self);
extern "C" bool BSMeshCombiner_MaterialsCompatible(void* self, void* other);

struct BSTriShape {
    uint8_t unk00[0x138];
    uint8_t* unk138;
};

extern "C" bool BSMeshCombiner_CanCombine(BSTriShape* apShape0, BSTriShape* apShape1)
{
    uint64_t a = BSGeometry_GetVertexDesc(apShape0);
    uint64_t b = BSGeometry_GetVertexDesc(apShape1);
    bool same = (a == b);
    bool r = BSMeshCombiner_MaterialsCompatible(apShape0, apShape1);
    if (same && r) {
        uint8_t* p1 = apShape0->unk138;
        uint8_t* p2 = apShape1->unk138;
        uint64_t v1 = *reinterpret_cast<uint64_t*>(p1 + 0x30);
        uint64_t v2 = *reinterpret_cast<uint64_t*>(p2 + 0x30);
        uint64_t diff = v1 ^ v2;
        if ((diff & 0xfffffdffffffffffULL) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSMeshCombiner_CanCombine

// @f4 0x14283e650  bsshader/BSMeshCombiner.cpp:1039
namespace ns_BSMeshCombiner_MaterialsCompatible {


class NiAlphaProperty : public NiRefObject {
public:
    enum AlphaFunction {
        ALPHA_ONE
    };
    enum TestFunction {
        TEST_ALWAYS
    };

    char pad10[0x28 - sizeof(NiRefObject)];
    unsigned short usFlags;
    unsigned char ucTestRef;

    bool GetAlphaBlending() const { return (usFlags & 0x1) != 0; }
    AlphaFunction GetSrcBlendMode() const { return static_cast<AlphaFunction>((usFlags >> 1) & 0xf); }
    AlphaFunction GetDestBlendMode() const { return static_cast<AlphaFunction>((usFlags >> 5) & 0xf); }
    bool GetAlphaTesting() const { return ((usFlags >> 9) & 0x1) != 0; }
    TestFunction GetTestMode() const { return static_cast<TestFunction>((usFlags >> 10) & 0x7); }
};

class BSTriShape : public NiRefObject {
public:
    char pad10[0x130 - sizeof(NiRefObject)];
    NiAlphaProperty* spAlphaProperty;
    BSShaderProperty* spShaderProperty;
};

class BSMeshCombiner {
public:
    static bool MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1);
};

// src: PC_PDB_2019 0x14283e650
bool BSMeshCombiner::MaterialsCompatible(const BSTriShape* apShape0, const BSTriShape* apShape1)
{
    if (apShape0->spShaderProperty->pMaterial->ComputeCRC32(0, true) !=
        apShape1->spShaderProperty->pMaterial->ComputeCRC32(0, true))
        return false;

    const NiAlphaProperty* pAlpha0 = apShape0->spAlphaProperty;
    const NiAlphaProperty* pAlpha1 = apShape1->spAlphaProperty;
    if (pAlpha0) {
        if (!pAlpha1) {
        incompat:
            return false;
        }
        if (pAlpha0->GetAlphaTesting() != pAlpha1->GetAlphaTesting())
            return false;
        if (pAlpha0->GetAlphaTesting() &&
            (pAlpha0->ucTestRef != pAlpha1->ucTestRef || pAlpha0->GetTestMode() != pAlpha1->GetTestMode()))
            return false;
        if (pAlpha0->GetAlphaBlending() != pAlpha1->GetAlphaBlending())
            return false;
        if (pAlpha0->GetAlphaBlending() &&
            (pAlpha0->GetSrcBlendMode() != pAlpha1->GetSrcBlendMode() ||
             pAlpha0->GetDestBlendMode() != pAlpha1->GetDestBlendMode()))
            return false;
    } else if (pAlpha1) {
        // Listing +0x00ed..+0x00f2 emits `test rdx, rdx; jne +0xe9; mov al, 1`, sharing the single
        // `xor al, al; jmp +0xf4` block at +0x00e9; plain `return false` here falls through `je +0xf6`
        // into a non-whole block (13 B <= 20 B tail-merge threshold) and duplicates `xor al, al; jmp`.
        goto incompat;
    }
    return true;
}
}   // namespace ns_BSMeshCombiner_MaterialsCompatible

// @f4 0x14283e780  bsshader/BSMeshCombiner.cpp:161
namespace ns_BSMeshCombiner_lambda_54fc6ccb_operator_call {
class BSTriShape;

namespace BSVisit
{
    enum BSVisitControl
    {
        BSVisitControl_Continue = 0,
        BSVisitControl_Stop = 1,
        BSVisitControl_StopRecurse = 2
    };
}

class NiAVObject : public NiRefObject
{
public:
    virtual void GetRTTI(); virtual void v03();
    virtual void v04(); virtual void IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips();
    virtual BSTriShape* IsTriShape();
};

class BSTriShape : public NiAVObject
{
public:
    BSFixedString kName;
    NiTimeController* pControllers;
    NiExtraDataContainer* pExtraData;
    uint64_t m_pkParent;
    void* pParent;
    uint64_t unk38;
    NiTransform kLocal;
    NiTransform kWorld;
    NiTransform kPreviousWorld;
    NiPoint3 kWorldBoundCenter;
    float fWorldBoundRadius;
    uint64_t uiUserData;
    uint64_t unk118;
    NiPoint3 kModelBoundCenter;
    float fModelBoundRadius;
    void* pAlphaProperty;
    void* pShaderProperty;
    void* pSkinInstance;
    void* pRendererData;
    uint64_t uiVertexDesc;
    uint8_t ucType;
    uint8_t bRegistered;
    uint16_t unk15A;
    uint32_t unk15C;
    uint32_t uiNumTriangles;
};


class BSMeshCombiner
{
public:
    void AddTriShape(BSTriShape* apShape, bool abFlag, uint16_t ausFlags, uint32_t auiNumTris, uint32_t auiStartTri, BSLeafAnimNode* apAnimNode, uint32_t* apuiOut);
    void AddLODTriShape(BSMeshLODTriShape* apShape, bool abFlag, BSLeafAnimNode* apAnimNode);
};

struct BSMeshCombiner_LeafGeometryVisitor
{
    bool& rbFlag;
    BSLeafAnimNode*& rpAnimNode;
    BSMeshCombiner* const& rpCombiner;
    uint32_t& ruiCount;
};

BSVisit::BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(BSLeafAnimNode* apNode, const BSMeshCombiner_LeafGeometryVisitor& arVisitor);

struct lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c
{
    BSMeshCombiner* pCombiner;
    bool& rbFlag;
    uint32_t& ruiCount;

    BSVisit::BSVisitControl operator()(NiAVObject* ap3D) const;
};

// src: PC_PDB_2019 0x14283e780
BSVisit::BSVisitControl lambda_54fc6ccbc9d5f7f52cf768c3a8d4082c::operator()(NiAVObject* ap3D) const
{
    BSVisit::BSVisitControl eRet = BSVisit::BSVisitControl_Continue;
    if (BSFadeNode* pFadeNode = ap3D->IsFadeNode())
    {
        if (BSLeafAnimNode* pAnimNode = pFadeNode->IsLeafAnimNode())
        {
            eRet = BSVisit::BSVisitControl_StopRecurse;
            BSMeshCombiner_LeafGeometryVisitor kVisitor = { rbFlag, pAnimNode, pCombiner, ruiCount };
            BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(pAnimNode, kVisitor);
        }
    }
    else if (BSTriShape* pTriShape = ap3D->IsTriShape())
    {
        if (pTriShape->ucType == 5)
        {
            pCombiner->AddLODTriShape(reinterpret_cast<BSMeshLODTriShape*>(pTriShape), rbFlag, 0);
        }
        else
        {
            pCombiner->AddTriShape(pTriShape, rbFlag, 0, pTriShape->uiNumTriangles, 0, 0, 0);
        }
        ++ruiCount;
    }
    return eRet;
}
}   // namespace ns_BSMeshCombiner_lambda_54fc6ccb_operator_call

// @f4 0x14283e890  bsshader/BSMeshCombiner.cpp:172
namespace ns_BSMeshCombiner_lambda_3b1d1956_operator_call {

struct NiObject {
    virtual void Vfunc0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Vfunc3();
    virtual void Vfunc4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual BSMeshLODTriShape* GetTarget();
};

void BSMeshCombiner_AddLODTriShape(Handler* handler, BSMeshLODTriShape* target, uint8_t mode, void* arg);
void BSMeshCombiner_AddTriShape(Handler* handler, BSMeshLODTriShape* target, uint8_t mode, void* arg, uint32_t amount, uint32_t zero, void* extra, void* none);

struct Captures {
    uint8_t* mode;
    void** arg;
    Handler** handler;
    int* counter;
};

int BSMeshCombiner_lambda_3b1d1956_operator_call(Captures* c, NiObject* apGeometry) {
    BSMeshLODTriShape* target = apGeometry->GetTarget();
    if (target) {
        if (target->ucType == 5)
            BSMeshCombiner_AddLODTriShape(*c->handler, target, *c->mode, *c->arg);
        else
            BSMeshCombiner_AddTriShape(*c->handler, target, *c->mode, 0, target->TriangleCount, 0, *c->arg, 0);
        ++*c->counter;
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSMeshCombiner_lambda_3b1d1956_operator_call

// @f4 0x14283e940  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMeshCombiner_lambda_a07f230e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool BSMeshCombiner_lambda_a07f230e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSMeshCombiner_lambda_a07f230e_operator_call

// @f4 0x14283e9c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSMeshCombiner_lambda_66e64f9f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSMeshCombiner_lambda_66e64f9f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSMeshCombiner_lambda_66e64f9f_operator_call

// @f4 0x14283ea50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_8b4ae039_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSMeshCombiner_lambda_8b4ae039_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombiner_lambda_8b4ae039_operator_call

// @f4 0x14283ea70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_8b4ae039_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSMeshCombiner_lambda_8b4ae039_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_BSMeshCombiner_lambda_8b4ae039_helper_func_cdecl

// @f4 0x14283eac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_28b91b8e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSMeshCombiner_lambda_28b91b8e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombiner_lambda_28b91b8e_operator_call

// @f4 0x14283eae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSMeshCombiner_lambda_28b91b8e_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSMeshCombiner_lambda_28b91b8e_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSMeshCombiner_lambda_28b91b8e_helper_func_cdecl

// @f4 0x14283eb10  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSTriShape {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSTriShape(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSTriShape

// @f4 0x14283eb70  bscore/bstbtree.h:359
extern void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_MeshOffsetsEntry(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_MeshOffsetsEntry(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x14283ebd0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSTriShape {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BSTriShape(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BSTriShape(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BSTriShape(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSTriShape

// @f4 0x14283ecb0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_MeshOffsetsEntry {
struct Node {
    uint8_t unk00[0x40];
    union {
        Node* children[5];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(Node*& nodeRef, void* scratch, bool releaseMem);
};

void Tree::BSTBTreePolicy_ClearNode_MeshOffsetsEntry(Node*& appNode, void* arFunctor, bool abFreeMemory) {
    Node* node = appNode;
    if (node != nullptr) {
        uint32_t n = node->count;
        if (n != 0) {
            Node** p = node->children;
            do {
                BSTBTreePolicy_ClearNode_MeshOffsetsEntry(*p, arFunctor, abFreeMemory);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_MeshOffsetsEntry(*p, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, node);
            cap -= 4;
            appNode = nullptr;
            return;
        }
        node->next = freeList;
        node->count = 0;
        freeList = node;
        appNode = nullptr;
        return;
    }
    appNode = nullptr;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_MeshOffsetsEntry

// @f4 0x14283ede0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc {
struct MeshOffsetsEntry {
    const void *key;
    unsigned short value;
    MeshOffsetsEntry() : key(0), value(0) {}
    MeshOffsetsEntry& operator=(const MeshOffsetsEntry& rhs) {
        key = rhs.key;
        value = rhs.value;
        return *this;
    }
};

extern bool BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, const void *const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                       BSTObjectArenaScrapAlloc, 128, false> MeshOffsetsTree;
template <>
class BSTBTreePolicy<const void *, unsigned short, MeshOffsetsEntry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef MeshOffsetsEntry Entry;
    struct Node {
        Entry keys[4];
        Node *children[5];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x14283ede0
bool MeshOffsetsTree::InsertEntry(Node *&arpNode, const void *const &arKey, const unsigned short &arValue,
                          unsigned short &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<unsigned short> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 4;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc

// @f4 0x14283eed0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect {
typedef unsigned __int64 Key;
typedef unsigned short Value;
struct MeshOffsetsEntry {
  Key key;
  Value value;
  MeshOffsetsEntry() : key(0), value(0) {}
  MeshOffsetsEntry(const MeshOffsetsEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct TreePage {
  MeshOffsetsEntry records[4];
  TreePage *children[5];
  unsigned count;
};
struct Tree;
struct Promotion {
  MeshOffsetsEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  Value *previous;
  unsigned added;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_MeshOffsetsEntry(Tree *);
inline void putEntry(TreePage *page, unsigned index, const Promotion &p) {
  new (page->records + index) MeshOffsetsEntry(p.entry);
  page->children[index + 1] = p.right;
}
extern void BSTBTreePolicy_ShiftRight_MeshOffsetsEntry(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const Key &arKey, const Value &arValue,
                   InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned count = apNode->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (arKey <= apNode->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && apNode->records[last].key == arKey) {
      *arPreviousValue.previous = apNode->records[last].value;
      arPreviousValue.added = 0;
      if (!abRequireUnique) {
        apNode->records[last].value = arValue;
        return true;
      }
      return false;
    }
  }
  Promotion accum;
  if (apNode->children[last]) {
    bool success = BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect(tree, apNode->children[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.entry.key = arKey;
    accum.entry.value = arValue;
    aruiHeightModified = 1;
  }
  if (count < 4) {
    BSTBTreePolicy_ShiftRight_MeshOffsetsEntry(apNode, last, count);
    putEntry(apNode, last, accum);
    apNode->count = count + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *right = BSTBTreePolicy_NewNode_MeshOffsetsEntry(tree);
    if (last < 2) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(&arAccum, apNode, 1);
      unsigned move = 1 - last;
      if (move) {
        size_t bytes = move * sizeof(MeshOffsetsEntry);
        memmove_s(apNode->records + last + 1, bytes, apNode->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(apNode->children + 2 + last, bytes, apNode->children + 1 + last,
                  bytes);
      }
      putEntry(apNode, last, accum);
      memcpy_s(right->records, 2 * sizeof(MeshOffsetsEntry), apNode->records + 2,
               2 * sizeof(MeshOffsetsEntry));
      memcpy_s(right->children + 1, 2 * sizeof(TreePage *), apNode->children + 3,
               2 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 2;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(&arAccum, apNode, 2);
        BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(right, 0, apNode, 3, distance - 1);
        putEntry(right, distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 2)
        BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(right, index, apNode, 2 + index, 2 - index);
    }
    apNode->count = 2;
    right->count = 2;
    right->children[0] = arAccum.right;
    arAccum.right = right;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_PreviousValueInvokedDetect

// @f4 0x14283f230  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect {
class BSTriShape;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                       BSTScrapSet<BSTriShape const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSTriShapeScrapTree;

template <>
class BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                     BSTScrapSet<BSTriShape const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSTriShape const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BSTriShape(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BSTriShape(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSTriShape const * scrap set.
template <>
bool BSTriShapeScrapTree::InsertEntry(
    Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum, const Key &arKey,
    const Key &arValue, PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
    bool abRequireUnique) {
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  EntryAccum accum;
  accum.right = 0;
  Node *child = apNode->children[hi];
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_BSTriShape(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    arAccum.AdoptNodeEntry(apNode, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
    }
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             apNode->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      arAccum.AdoptNodeEntry(apNode, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSTriShape(0, apNode, Half + 1, prefix);
      new (right->keys + prefix) Entry(accum.entry);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.entry.key = accum.entry.key;
      arAccum.right = accum.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BSTriShape(dest, apNode, Half + dest, Half - dest);
  }
  apNode->size = Half;
  right->size = Half;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect

// @f4 0x14283f510  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet

// @f4 0x14283f5f0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0x40];
    PoolNode *next;
    char pad_b[0x20];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long arKey,
                             unsigned long long arValue, unsigned long long arPreviousValue, bool abRequireUnique) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x4;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_ushort_MeshOffsetsEntry_BSTObjectArenaScrapAlloc(pool, (void *)&pool->slot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry

// @f4 0x14283f690  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSTriShape {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSTriShape(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSTriShape_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSTriShape

// @f4 0x14283f730  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSStaticTriShapeDB_CpuBuffer {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSStaticTriShapeDB_CpuBuffer(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSStaticTriShapeDB_CpuBuffer

// @f4 0x14283f7f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSGraphics_TriShape {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSGraphics_TriShape(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSGraphics_TriShape

// @f4 0x14283f8b0  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ushort {
void BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_ushort(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_ushort

// @f4 0x14283f8d0  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_BSTriShape(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSTriShape(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_NoOpFunctor

// @f4 0x14283f8f0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb {
struct TraversalVisitor;

int BSMeshCombiner_lambda_54fc6ccb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BSMeshCombiner_lambda_54fc6ccb_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_54fc6ccb

// @f4 0x14283f9c0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSMeshCombiner_lambda_3b1d1956_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSMeshCombiner_lambda_3b1d1956_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_3b1d1956

// @f4 0x14283fa90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ShapeData {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_ShapeData: construct the array allocator and base, then return it.
void* BSTArray_ctor_ShapeData(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_ShapeData

// @f4 0x14283fab0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_ctor

// @f4 0x14283fb10  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSTriShape {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSTriShape(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSTriShape

// @f4 0x14283fb60  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_MeshOffsetsEntry {
// Base initializer: stores the resolved base pointer at offset 0 of the object.
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);

// Allocates a block of the given byte size through the object's base allocator.
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, unsigned int size);

// Layout of the object this routine constructs.
struct Self {
    void* field00;
    int field08;
    int field0C;
    void* field10;
    void* field18;
};

// Stand-in layout of the allocated block, with named fields at the two offsets
// this routine initializes.
struct AllocBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* field40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int field68;
};

Self* BSTBTree_ctor_MeshOffsetsEntry(Self* self) {
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->field0C = 4;
    self->field08 = 0;
    self->field10 = nullptr;
    self->field18 = nullptr;
    AllocBlock* block = (AllocBlock*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    block->field68 = 0;
    block->field40 = nullptr;
    self->field10 = block;
    return self;
}
}   // namespace ns_BSTBTree_ctor_MeshOffsetsEntry

// @f4 0x14283fbb0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSTriShape {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSTriShape(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSTriShape

// @f4 0x14283fc00  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_MeshOffsetsEntry {
struct Node {
    char pad0[0x40];
    void* f40;
    char pad1[0x20];
    int f68;
};

struct Table {
    void BSTObjectArenaScrapAllocBase_ctor() throw();
    Node* BSTObjectArenaScrapAlloc_Allocate(uint32_t size) throw();
    char pad[8];
    int f8;
    int fc;
    Node* f10;
    void* f18;
};

Table* BSTBTreePolicy_ctor_MeshOffsetsEntry(Table* self) {
    self->BSTObjectArenaScrapAllocBase_ctor();
    self->fc = 4;
    self->f8 = 0;
    self->f10 = 0;
    self->f18 = 0;
    Node* n = self->BSTObjectArenaScrapAlloc_Allocate(0x80);
    n->f68 = 0;
    n->f40 = 0;
    self->f10 = n;
    return self;
}
}   // namespace ns_BSTBTreePolicy_ctor_MeshOffsetsEntry

// @f4 0x14283fd10  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSTriShape {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSTriShape(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSTriShape

// @f4 0x14283fd60  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_MeshOffsetsEntry {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_MeshOffsetsEntry(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_MeshOffsetsEntry

// @f4 0x14283feb0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_BSTriShape_ctor {
struct PoolBlockHeader
{
    char pad00[0x30];
    void* next;
    char pad38[0x30];
    int used;
};

struct BlockPool
{
    void* vtable;
    int count;
    int kind;
    PoolBlockHeader* head;
    void* tail;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockPool* pool);
PoolBlockHeader* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, int size);

// src: reasoned name (initializes pool fields then allocates the first block)
BlockPool* InitBlockPoolWithFirstBlock(BlockPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->kind = 6;
    pool->count = 0;
    pool->head = 0;
    pool->tail = 0;
    PoolBlockHeader* block = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
    block->used = 0;
    block->next = 0;
    pool->head = block;
    return pool;
}
}   // namespace ns_BSTScrapSet_BSTriShape_ctor

// @f4 0x14283ff20  bsshader/BSMeshCombinerUtility.h:132
namespace ns_BSMeshCombinerUtility_AutoBuffer_ctor {
void* BSMeshCombinerUtility_TryScrapAlloc(uint32_t id);

// Stores the object BSMeshCombinerUtility_TryScrapAlloc finds for the id.
void** BSMeshCombinerUtility_AutoBuffer_ctor(void** result, uint32_t aSize)
{
    *result = BSMeshCombinerUtility_TryScrapAlloc(aSize);
    return result;
}
}   // namespace ns_BSMeshCombinerUtility_AutoBuffer_ctor

// @f4 0x14283ff40  bsshader/BSPackedCombinedGeomDataExtra.h:70
namespace ns_BSPackedCombinedGeomDataExtra_ctor {
// src: PC_PDB_2019 0x14283ff40
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

extern BSFixedString BSPackedCombinedGeomDataExtra_TagS;
extern unsigned int BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB;
extern unsigned int BSTScatterTableKernel_deadbeef_TriShape;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& kName);
    virtual void unused();
    char pad08[0x10];
};

struct ScatterTable
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&uiSize);
    }
};

struct PtrPair
{
    void* p90;
    void* p98;
    PtrPair() : p90(nullptr), p98(nullptr) {}
};

struct FlagByte
{
    bool b;
    FlagByte() : b(true) {}
};

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    BSPackedCombinedGeomDataExtra();
    ScatterTable kTableA;
    ScatterTable kTableB;
    Array kArray;
    PtrPair kPtrPair;
    void* pFieldA0;
    FlagByte kFlag;
};

BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra()
    : NiExtraData(BSPackedCombinedGeomDataExtra_TagS), kTableA(&BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB), kTableB(&BSTScatterTableKernel_deadbeef_TriShape)
{
    pFieldA0 = nullptr;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_ctor

// @f4 0x14283ffe0  bsshader/BSMeshCombiner.h:70
namespace ns_BSMeshCombiner_DescEntry_ctor {
// src: PC_PDB_2019 0x14283ffe0
void BSTArrayBase_ctor(void* self);
void BSTArrayHeapAllocator_ctor(void* self);
struct Alloc { uint64_t x; };
struct ArrayBase { uint64_t x; };
struct Elem { Alloc alloc; uint64_t pad; ArrayBase base; };
struct DescEntry {
    uint64_t uldesc;
    Elem shapes[3];
    uint32_t uiNumVerts;
    float fExtra[2];
    bool bHasExtra;
    DescEntry();
};
DescEntry::DescEntry()
{
    uldesc = 0;
    Elem* p = shapes;
    for (int i = 2; i >= 0; --i) {
        BSTArrayHeapAllocator_ctor(&p->alloc);
        BSTArrayBase_ctor(&p->base);
        ++p;
    }
    uiNumVerts = 0;
    bHasExtra = false;
    fExtra[0] = 0;
    fExtra[1] = 0;
}
}   // namespace ns_BSMeshCombiner_DescEntry_ctor

// @f4 0x142840110  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ShapeData {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ShapeData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_dtor_ShapeData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ShapeData

// @f4 0x1428401b0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSTriShape {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BSTriShape(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BSTriShape();
};

void Tree::BSTBTreePolicy_dtor_BSTriShape() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BSTriShape(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BSTriShape(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSTriShape

// @f4 0x142840270  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_MeshOffsetsEntry {
struct Node {
    uint8_t unk00[0x40];
    union {
        void* children[5];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_MeshOffsetsEntry();
};

void Tree::BSTBTreePolicy_dtor_MeshOffsetsEntry() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_MeshOffsetsEntry(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_MeshOffsetsEntry(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 4;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_MeshOffsetsEntry

// @f4 0x1428403d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSStaticTriShapeDB {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSStaticTriShapeDB(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSStaticTriShapeDB

// @f4 0x142840490  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_TriShape {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TriShape(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TriShape(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TriShape(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TriShape

// @f4 0x142840780
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSStaticTriShapeDB(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1428407d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TriShape {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TriShape(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TriShape

// @f4 0x142840820
namespace ns_BSPackedCombinedGeomDataExtra_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPackedCombinedGeomDataExtra_dtor(void*, int);

void* BSPackedCombinedGeomDataExtra_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPackedCombinedGeomDataExtra_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPackedCombinedGeomDataExtra_scalar_deleting_dtor

// @f4 0x142840880
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSTriShape {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSTriShape(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSTriShape

// @f4 0x1428408d0
namespace ns_MeshOffsetsEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MeshOffsetsEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_MeshOffsetsEntry_scalar_deleting_dtor

// @f4 0x142840920  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add {
// Constructors of the two parts of a BSTArray sub-object (not declared in the shared header yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Virtual tables of the array's allocator functor and of its base interface.
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// One BSTArray<ShapeEntry, BSTArrayHeapAllocator> of the descriptor entry.
struct DescShapeArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline void Init() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// BSMeshCombiner::DescEntry  src: PDB 1.10.155
struct DescEntry {
    unsigned __int64 uldesc;
    DescShapeArray shapes[3];
    unsigned int uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;

    __forceinline void Init() {
        uldesc = 0;
        DescShapeArray* pShape = shapes;
        for (int n = 2; n >= 0; --n, ++pShape)
            pShape->Init();
        uiNumVerts = 0;
        bHasExtraLeafAnimData = false;
        fExtraLeafAnimData[0] = 0.0f;
        fExtraLeafAnimData[1] = 0.0f;
    }
};

// The array that owns the descriptor entries: its heap block, its slot count, its element count.
struct DescEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Allocator functor handed to AddUninitialized; the last store drops it back to the base interface.
struct DescAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    DescAllocatorFunctor(BSTArrayHeapAllocator* a) : vtable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>::Add  src: PDB 1.10.155
unsigned int BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add(DescEntryArray* array)
{
    DescAllocatorFunctor functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                                                      array->allocator.capacity, sizeof(DescEntry));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xFFFFFFFFu) {
        DescEntry* entry = static_cast<DescEntry*>(array->allocator.data) + index;
        if (entry)
            entry->Init();
    }
    return index;
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_Add

// @f4 0x142840a00  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Add {
struct Object;
struct ShapeEntry;
struct Elem2_0;
struct BSTriShape;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct ShapeEntry
{
	BSTriShape* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct Elem2_0
{
	BSTriShape* p0;
	unsigned short u8;
	char pad0a[0x2];
	unsigned int uc;
};

struct BSTriShape
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Add(Object* apThis, ShapeEntry* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->p0 = aValue->p0;
	BSTriShape* v3 = aValue->p0;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p0 = v3;
	v2->u8 = (unsigned short)aValue->u8;
	v2->uc = aValue->uc;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_Add

// @f4 0x142840a90  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_AddUninitialized {
struct BSMeshCombiner_DescEntry;  // BSMeshCombiner::DescEntry

// BSTArray<BSMeshCombiner::DescEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_DescEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_DescEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 96  /* sizeof(BSMeshCombiner::DescEntry) */);
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142840ad0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSMeshCombiner {
struct BSMeshCombiner_ShapeEntry;  // BSMeshCombiner::ShapeEntry

// BSTArray<BSMeshCombiner::ShapeEntry, BSTArrayHeapAllocator>
struct BSMeshCombiner_ShapeEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSMeshCombiner_ShapeEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSMeshCombiner::ShapeEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSMeshCombiner

// @f4 0x142840b10  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTriShape {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTriShape(Output* output, SourceTable* apNode, uint32_t auiIndex)
{
    memcpy_s(output, 8, &apNode->unknown000[auiIndex], 8);
    output->unknown008 = apNode->unknown030[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTriShape

// @f4 0x142840b60  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry {
struct Source {
    char items[4][0x10];  // 00
    void* extras[5];      // 40
};
struct Object {
    char item[0x10];  // 00
    void* extra;      // 10
};

// Copies item index of the source and the extra after it.
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry(Object* object, const Source* apNode, uint32_t auiIndex)
{
    memcpy_s(object->item, 0x10, apNode->items[auiIndex], 0x10);
    object->extra = apNode->extras[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_MeshOffsetsEntry

// @f4 0x142840bb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ShapeData {
struct BSPackedCombinedGeomDataExtra_ShapeData;  // BSPackedCombinedGeomDataExtra::ShapeData

// BSTArray<BSPackedCombinedGeomDataExtra::ShapeData, BSTArrayHeapAllocator>
struct BSPackedCombinedGeomDataExtra_ShapeDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSPackedCombinedGeomDataExtra_ShapeDataArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ShapeData

// @f4 0x142840be0  bscore/bsthashmap.h:283
namespace ns_BSTHashMapBase_Clear_BSTriShape {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTHashMapBase_Clear_BSTriShape(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTHashMapBase_Clear_BSTriShape

// @f4 0x142840c40  bscore/bstscrapset.h:74
namespace ns_BSTScrapSet_BSTriShape_Clear {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTScrapSet_BSTriShape_Clear(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTScrapSet_BSTriShape_Clear

// @f4 0x142840ca0  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSTriShape {
extern void BSTBTreePolicy_ClearNode_BSTriShape(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSTriShape(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTriShape(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSTriShape

// @f4 0x142840d00  bscore/bstbtree.h:401
extern void BSTBTreePolicy_ClearNode_MeshOffsetsEntry(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_MeshOffsetsEntry(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_MeshOffsetsEntry(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}

// @f4 0x142840df0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSStaticTriShapeDB {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSStaticTriShapeDB(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSStaticTriShapeDB

// @f4 0x142840e30  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TriShape {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TriShape(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TriShape

// @f4 0x142840e70  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSTriShape {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSTriShape(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apNode + 0x68)) = 0;
        *((void**)((uintptr_t)apNode + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSTriShape

// @f4 0x142840eb0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_MeshOffsetsEntry {
struct Item {
    char pad00[0x40];
    Item* next;  // 40
    char pad48[0x20];
    uint32_t state;        // 68
};
struct Pool {
    char pad00[0xc];
    int32_t used;              // 0C
    char pad10[8];
    Item* free;      // 18
};
void BSTObjectArenaScrapAlloc_Deallocate(Pool* pool, Item* item);

// Returns the item: released through BSTObjectArenaScrapAlloc_Deallocate when discarding, else pushed on the free list.
void BSTBTreePolicy_DeleteNode_MeshOffsetsEntry(Pool* pool, Item* apNode, bool abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(pool, apNode);
        pool->used -= 4;
        return;
    }
    Item* head = pool->free;
    apNode->state = 0;
    apNode->next = head;
    pool->free = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_MeshOffsetsEntry

// @f4 0x142840f20  bsshader/BSPackedCombinedGeomDataExtra.h:40
namespace ns_BSPackedCombinedGeomDataExtra_GetRTTI {
class NiRTTI;
class BSPackedCombinedGeomDataExtra;
extern const NiRTTI BSPackedCombinedGeomDataExtra_ms_RTTI;

// src: RTTI identifies the receiver of BSPackedCombinedGeomDataExtra_GetRTTI_BSMeshCombiner. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSPackedCombinedGeomDataExtra_GetRTTI(const BSPackedCombinedGeomDataExtra*)
{
    return &BSPackedCombinedGeomDataExtra_ms_RTTI;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_GetRTTI

// @f4 0x142840f30  bsshader/BSPackedCombinedGeomDataExtra.h:86
namespace ns_BSPackedCombinedGeomDataExtra_KeepForExport {
class BSPackedCombinedGeomDataExtra;

bool BSPackedCombinedGeomDataExtra_KeepForExport(const BSPackedCombinedGeomDataExtra*)
{
    return true;
}
}   // namespace ns_BSPackedCombinedGeomDataExtra_KeepForExport

// @f4 0x142840f40  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSTriShape {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSTriShape(uint64_t* apDestNode, uint32_t auiDestIndex, const uint64_t* apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount != 0) {
        size_t bytes = auiCount * sizeof(uint64_t);
        size_t to = auiDestIndex;
        size_t from = auiSourceIndex;
        memcpy_s(&apDestNode[to], bytes, &apSourceNode[from], bytes);
        memcpy_s(&apDestNode[to + 7], bytes, &apSourceNode[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSTriShape

// @f4 0x142840fc0  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_MeshOffsetsEntry {
// BSTBTreePolicy_MoveToNode_MeshOffsetsEntry: copies a run of entries from another set into this one: the 16-byte parts (from +0) and the 8-byte
// parts (from +0x48) of the given count, starting at the given positions on each side. The set and its parts are
// private stand-ins in own words (four entries per part array, as the offsets give).


struct NarrowPart
{
    uint8_t unknown000[0x8];
};

struct EntrySet
{
    void BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count);

    MeshOffsetsEntry wide[4];
    uint8_t unknown040[0x8];
    NarrowPart narrow[4];
};

void EntrySet::BSTBTreePolicy_MoveToNode_MeshOffsetsEntry(uint32_t auiDestIndex, const EntrySet& apSourceNode, uint32_t auiSourceIndex, uint32_t auiCount)
{
    if (auiCount)
    {
        memcpy_s(&wide[auiDestIndex], auiCount * sizeof(MeshOffsetsEntry), &apSourceNode.wide[auiSourceIndex], auiCount * sizeof(MeshOffsetsEntry));
        memcpy_s(&narrow[auiDestIndex], auiCount * sizeof(NarrowPart), &apSourceNode.narrow[auiSourceIndex], auiCount * sizeof(NarrowPart));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_MeshOffsetsEntry

// @f4 0x142841060  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSTriShape {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSTriShape(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSTriShape

// @f4 0x1428410b0  bscore/bstbtree.h:1100
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_MeshOffsetsEntry(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x40);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 4;
    }
    *reinterpret_cast<void**>(node + 0x40) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}

// @f4 0x142841100  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSStaticTriShapeDB

// @f4 0x142841110  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TriShape {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TriShape()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TriShape

// @f4 0x142841120  bsshader/BSLeafAnimNode.h:56
namespace ns_BSLeafAnimNode_QFrequency {
float BSLeafAnimNode_QFrequency(const BSLeafAnimNode* self)
{
    return self->fLeafFrequency;
}
}   // namespace ns_BSLeafAnimNode_QFrequency

// @f4 0x142841130  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSStaticTriShapeDB {
// Returns the pointer it is given (identity).
void* BSTScatterTableDefaultKVStorage_QKey_BSStaticTriShapeDB(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSStaticTriShapeDB

// @f4 0x142841140  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey {
// BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey: hands its argument back unchanged.
void* BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey(void* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QKey

// @f4 0x142841150  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSStaticTriShapeDB(void* self) {
    return self;
}

// @f4 0x142841160  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_TriShape(void* self) {
    return self;
}

// @f4 0x142841170  bscore/bstscrapset.h:41
void* BSTScrapSet_Entry_QKey_BSTriShape(void* self) {
    return self;
}

// @f4 0x142841180  bsshader/BSMeshCombinerUtility.h:37
namespace ns_MeshOffsetsEntry_QKey {
struct MeshOffsetsEntry {
    void* pKey;
    void* QKey();
};

void* MeshOffsetsEntry::QKey() {
    return pKey;
}
}   // namespace ns_MeshOffsetsEntry_QKey

// @f4 0x142841190  bscore/bstbtree.h:180
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape {
struct Object
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape(uint32_t auiEntryIndex) const
{
    return items[auiEntryIndex];
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSTriShape

// @f4 0x1428411a0  bscore/bstbtree.h:180
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_ushort {
struct Object
{
    void* BSTBTreePolicy_Node_QLeftEntryNode_ushort(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QLeftEntryNode_ushort(uint32_t auiEntryIndex) const
{
    return items[auiEntryIndex];
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_ushort

// @f4 0x1428411b0  bsshader/BSMeshLODTriShape.h:96
namespace ns_BSMeshLODTriShape_QNumPrimitivesAtLevel {
struct BSMeshLODTriShape {
    char pad00[0x170];
    uint32_t values[1];  // 170
    uint32_t QNumPrimitivesAtLevel(uint32_t index);
};

// Returns entry index of the array at +0x170.
uint32_t BSMeshLODTriShape::QNumPrimitivesAtLevel(uint32_t auiLevel)
{
    return values[auiLevel];
}
}   // namespace ns_BSMeshLODTriShape_QNumPrimitivesAtLevel

// @f4 0x1428411c0  bsshader/BSMeshCombinerUtility.h:143
namespace ns_BSMeshCombinerUtility_AutoBuffer_QPtr {
struct AutoBuffer {
    void* pBuffer;
    void* QPtr();
};

void* AutoBuffer::QPtr() {
    return pBuffer;
}
}   // namespace ns_BSMeshCombinerUtility_AutoBuffer_QPtr

// @f4 0x1428411d0  bsshader/BSLeafAnimNode.h:44
namespace ns_BSLeafAnimNode_QReferenceAmplitude {
float BSLeafAnimNode_QReferenceAmplitude(const BSLeafAnimNode* self)
{
    return self->fLeafAmplitudeRefr;
}
}   // namespace ns_BSLeafAnimNode_QReferenceAmplitude

// @f4 0x1428411e0  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSTriShape {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_BSTriShape(uint32_t index) const;

    uint8_t unk00[0x30];
    void* items[1]; // 0x30
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_BSTriShape(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSTriShape

// @f4 0x1428411f0  bscore/bstbtree.h:184
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_ushort {
struct Object
{
    void* BSTBTreePolicy_Node_QRightEntryNode_ushort(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object::BSTBTreePolicy_Node_QRightEntryNode_ushort(uint32_t auiIndex) const
{
    return items[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_ushort

// @f4 0x142841200  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB {
extern char BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB() const
{
    return &BSTScatterTableKernel_deadbeef_BSStaticTriShapeDB;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSStaticTriShapeDB

// @f4 0x142841210  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TriShape {
extern char BSTScatterTableKernel_deadbeef_TriShape;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_TriShape() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_TriShape() const
{
    return &BSTScatterTableKernel_deadbeef_TriShape;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TriShape

// @f4 0x142841220  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSStaticTriShapeDB {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSStaticTriShapeDB(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSStaticTriShapeDB

// @f4 0x142841230  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSGraphics_TriShape_unsigned_int_QValue

// @f4 0x142841240  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSStaticTriShapeDB {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSStaticTriShapeDB(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSStaticTriShapeDB

// @f4 0x142841250  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TriShape {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TriShape(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TriShape

// @f4 0x142841260  bscore/bstscrapset.h:43
namespace ns_BSTScrapSet_Entry_QValue_BSTriShape {
void* BSTScrapSet_Entry_QValue_BSTriShape(void* self) {
    return self;
}
}   // namespace ns_BSTScrapSet_Entry_QValue_BSTriShape

// @f4 0x142841270  bsshader/BSMeshCombinerUtility.h:39
namespace ns_MeshOffsetsEntry_QValue {
// Stand-in for the object whose 16-bit field at +0x08 is read.
struct MeshOffsetsEntry {
    uint32_t unk00;  // +0x00
    uint32_t unk04;  // +0x04
    uint16_t usValue; // +0x08
    uint16_t QValue();
};

uint16_t MeshOffsetsEntry::QValue()
{
    return usValue;
}
}   // namespace ns_MeshOffsetsEntry_QValue

// @f4 0x142841280  bscore/bstscrapset.h:35
namespace ns_BSTScrapSet_Entry_Set_BSTriShape {
void BSTScrapSet_Entry_Set_BSTriShape(unsigned __int64* destination, const unsigned __int64* arKey)
{
    *destination = *arKey;
}
}   // namespace ns_BSTScrapSet_Entry_Set_BSTriShape

// @f4 0x142841290  bsshader/BSMeshCombinerUtility.h:31
namespace ns_MeshOffsetsEntry_Set {
// A pointer at +0x0 and a 16-bit value at +0x8.
struct MeshOffsetsEntry
{
	void* pKey;        // 00
	unsigned short usValue;  // 08

	void MeshOffsetsEntry_Set(void* a_pointer, unsigned short a_value);
};

// Sets both.
void MeshOffsetsEntry::MeshOffsetsEntry_Set(void* apKey, unsigned short ausValue)
{
	pKey = apKey;
	usValue = ausValue;
}
}   // namespace ns_MeshOffsetsEntry_Set

// @f4 0x1428412a0  bscore/bsthashmap.h:196
namespace ns_BSTHashMapBase_SetAtIfNotPresent_BSTriShape {
void BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet();

void BSTHashMapBase_SetAtIfNotPresent_BSTriShape(void)
{
    BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet();
    return;
}
}   // namespace ns_BSTHashMapBase_SetAtIfNotPresent_BSTriShape

// @f4 0x1428412b0  bscore/bsthashmap.h:202
namespace ns_BSTHashMapBase_SetAtIfNotPresent_ushort {
void BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTHashMapBase_SetAtIfNotPresent_ushort(void* first, void* aKey, void* aValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_MeshOffsetsEntry(first, aKey, aValue, arPreviousValue, 1);
}
}   // namespace ns_BSTHashMapBase_SetAtIfNotPresent_ushort

// @f4 0x1428412d0  bscore/bstbtree.h:291
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet(Tree* tree, const uint64_t& arKey, const uint64_t& arValue) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_BSTriShape_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, arKey, arValue, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSTriShape_BSTScrapSet

// @f4 0x1428414d0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSTriShape {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BSTriShape(uint64_t* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode + auiStart + 1, count * sizeof(uint64_t), apNode + auiStart, count * sizeof(uint64_t));
    memmove_s(apNode + auiStart + 8, count * sizeof(uint64_t), apNode + auiStart + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSTriShape

// @f4 0x142841540  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_MeshOffsetsEntry {

// A four-entry node of the tree: the entries, the child pointers and the live
// entry count.  src: reasoned name
struct TreeNode
{
    MeshOffsetsEntry m_kEntries[4];  // 0x00
    void* m_apChildren[5];    // 0x40
    uint32_t m_uCount;        // 0x68
};

// Opens one slot at pos: the entries from pos on and the child pointers from
// pos+1 on move one place to the right.  src: reasoned name
void BSTBTreePolicy_ShiftRight_MeshOffsetsEntry(TreeNode* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t n = auiEnd - auiStart;
    if (n == 0)
        return;

    memmove_s(&apNode->m_kEntries[auiStart] + 1, n * sizeof(MeshOffsetsEntry),
              &apNode->m_kEntries[auiStart], n * sizeof(MeshOffsetsEntry));

    void** child = apNode->m_apChildren + auiStart + 1;
    void** dest = apNode->m_apChildren + auiStart + 2;
    memmove_s(dest, n * sizeof(void*), child, n * sizeof(void*));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_MeshOffsetsEntry

// @f4 0x142b4be70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner

// @f4 0x142b4be80  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner);
}

// @f4 0x142b4be90  bsshader/BSMeshCombiner.cpp:49
namespace ns_init_MarkerName {
class BSFixedString;

extern BSFixedString MarkerName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_MarkerName();
extern int atexit_atonexit(void (*cleanup)());

void init_MarkerName()
{
    BSFixedString_ctor_char(&MarkerName, "EditorMarker");
    atexit_atonexit(atexit_MarkerName);
}
}   // namespace ns_init_MarkerName

// @f4 0x142c094c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSMeshCombiner

// @f4 0x142c094d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSMeshCombiner

// @f4 0x142c094e0
namespace ns_atexit_MarkerName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MarkerName;
void BSFixedString_dtor(void *object);

void atexit_MarkerName() { BSFixedString_dtor(&MarkerName); }
}   // namespace ns_atexit_MarkerName
