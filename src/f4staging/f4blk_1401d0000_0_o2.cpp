// src/f4staging/f4blk_1401d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"


// @f4 0x1401d00b0
namespace f4m_1401d00b0 {
// src: PC_PDB_2019 0x1401d00b0

class NiNode;

struct NiTransform {
    float m_Rotate[3][4];   // +0x00
    float m_Translate[3];   // +0x30
    float m_fScale;         // +0x3c
};

struct NiBound {
    float m_kCenter[3];     // +0x00
    float m_fRadius;        // +0x0c
};

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void* GetRTTI() const;
    virtual void* IsGeometry();
    virtual void* IsFadeNode();
    virtual NiNode* IsNode();

    uint32_t m_uiRefCount;          // +0x08
    BSFixedString m_kName;          // +0x10
    void* m_spControllers;          // +0x18
    void* m_pExtraDataList;         // +0x20
    NiNode* m_pkParent;             // +0x28
    NiTransform m_kLocal;           // +0x30
    NiTransform m_kWorld;           // +0x70
    NiBound m_kWorldBound;          // +0xb0
    NiTransform m_kPreviousWorld;   // +0xc0
    void* m_spCollisionObject;      // +0x100
    uint64_t m_uFlags;              // +0x108
    uint64_t uiUserData;            // +0x110
    float fFadeAmount;              // +0x118
    uint8_t eMultType;              // +0x11c
    uint8_t cMeshLODFadingLevel;    // +0x11d
    uint8_t ucCurrentMeshLODLevel;  // +0x11e
    uint8_t ucPreviousMeshLODLevel; // +0x11f
};

class NiNode : public NiAVObject {
public:
    unsigned short GetArrayCount() const { return m_uiChildCount; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_ppChildren[uiIndex]; }

    void* m_kChildrenVtable;          // +0x120
    NiAVObject** m_ppChildren;        // +0x128
    unsigned short m_uiCapacity;      // +0x130
    unsigned short m_uiChildCount;    // +0x132
};

NiAVObject* RecurseAndGetObjectByIndexInSceneGraph(NiAVObject* apRoot, int& ariIndex, bool abIgnoreDecals,
                                                   bool abIgnoreSkinnedDecals)
{
    if (!apRoot) {
        return 0;
    }

    if ((!abIgnoreDecals || (apRoot->m_kName.QString() && strncmp(apRoot->m_kName.QString(), "Decal", 5))) &&
        (!abIgnoreSkinnedDecals ||
         (apRoot->m_kName.QString() && strncmp(apRoot->m_kName.QString(), "Skinned Decal", 13)))) {
        if (ariIndex == 0) {
            return apRoot;
        }
        --ariIndex;
    }

    NiNode* pNode = apRoot->IsNode();
    if (pNode) {
        for (unsigned int i = 0; i < pNode->GetArrayCount(); ++i) {
            NiAVObject* pResult =
                RecurseAndGetObjectByIndexInSceneGraph(pNode->GetAt(i), ariIndex, abIgnoreDecals, abIgnoreSkinnedDecals);
            if (pResult) {
                return pResult;
            }
        }
    }
    return 0;
}
}   // namespace f4m_1401d00b0

// @f4 0x1401d01e0
namespace f4m_1401d01e0 {
struct Collection_1401d01e0;

struct Subject_1401d01e0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Collection_1401d01e0* Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void* Unk50();

    uint8_t unk08[8];
    void* unk10;
};

struct Collection_1401d01e0
{
    uint8_t unk00[0x128];
    void** elements;
    uint8_t unk130[2];
    uint16_t count;
};

const char* FUN_141b41fe0(void* source);

bool RecurseAndGetGeometryIndexInSceneGraph(Subject_1401d01e0* apRoot, Subject_1401d01e0* apObject, int& ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals);

// src: PC_PDB_2019 0x1401d01e0
bool RecurseAndGetGeometryIndexInSceneGraph(Subject_1401d01e0* apRoot, Subject_1401d01e0* apObject, int& ariIndex, bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
    if (apRoot == apObject)
        return true;
    if (!apRoot)
        return false;

    if (apRoot->Unk50())
    {
        if (!abIgnoreDecals || (FUN_141b41fe0(&apRoot->unk10) && strncmp(FUN_141b41fe0(&apRoot->unk10), "Decal", 5) != 0))
        {
            if (!abIgnoreSkinnedDecals || (FUN_141b41fe0(&apRoot->unk10) && strncmp(FUN_141b41fe0(&apRoot->unk10), "Skinned Decal", 13) != 0))
            {
                if (!abRestrictToBlocks || strncmp(FUN_141b41fe0(&apRoot->unk10), "Block (", 7) == 0)
                    ++ariIndex;
            }
        }
    }

    Collection_1401d01e0* collection = apRoot->Unk20();
    if (!collection)
        return false;

    uint32_t index = 0;
    while (index < collection->count)
    {
        Subject_1401d01e0* element = reinterpret_cast<Subject_1401d01e0*>(collection->elements[index]);
        bool found = RecurseAndGetGeometryIndexInSceneGraph(element, apObject, ariIndex, abIgnoreDecals, abRestrictToBlocks, abIgnoreSkinnedDecals);
        if (found)
            return found;
        ++index;
    }
    return false;
}
}   // namespace f4m_1401d01e0

// @f4 0x1401d0360
namespace f4m_1401d0360 {
class NiRTTI;
class NiNode;
class BSGeometry;
class BSShaderProperty;

class NiObject {
public:
  virtual ~NiObject();
  virtual void DeleteThis();
  virtual const NiRTTI *GetRTTI() const;
  virtual void Pad3();
  virtual NiNode *IsNode();
  virtual void Pad5();
  virtual void Pad6();
  virtual void Pad7();
  virtual void Pad8();
  virtual void Pad9();
  virtual BSGeometry *IsGeometry();
  void *pad08;
};

class NiObjectNET : public NiObject {
public:
  BSFixedString name;
};

class NiAVObject : public NiObjectNET {
public:
};

class BSShaderProperty : public NiObject {
public:
};

class BSGeometry : public NiAVObject {
public:
  char pad18[0x138 - 0x18];
  BSShaderProperty *shaderProperty;
};

class NiNode : public NiAVObject {
public:
  char pad18[0x128 - 0x18];
  NiAVObject **children;
  unsigned short capacity;
  unsigned short size;
  NiAVObject *GetAt(unsigned int i) const { return children[i]; }
  unsigned short GetSize() const { return size; }
};

extern const NiRTTI DAT_146721908;
extern const NiRTTI DAT_146722d90;

// src: PC_PDB_2019 0x1401d0360
bool RecurseAndGetGeometryIndexInSceneGraph(NiAVObject *apRoot, BSShaderProperty *apShaderProperty, int &ariIndex,
                                            bool abIgnoreDecals, bool abRestrictToBlocks, bool abIgnoreSkinnedDecals)
{
  if (apRoot) {
    BSGeometry *pGeom = apRoot->IsGeometry();
    if (pGeom) {
      BSShaderProperty *pProp =
          (pGeom->shaderProperty && pGeom->shaderProperty->GetRTTI() == &DAT_146721908) ||
                  (pGeom->shaderProperty && pGeom->shaderProperty->GetRTTI() == &DAT_146722d90)
              ? pGeom->shaderProperty
              : 0;
      if (pProp == apShaderProperty)
        return true;
      if ((!abIgnoreDecals || (apRoot->name.QString() && strncmp(apRoot->name.QString(), "Decal", 5))) &&
          (!abIgnoreSkinnedDecals ||
           (apRoot->name.QString() && strncmp(apRoot->name.QString(), "Skinned Decal", 13))) &&
          (!abRestrictToBlocks || !strncmp(apRoot->name.QString(), "Block (", 7)))
        ++ariIndex;
    }
    NiNode *pNode = apRoot->IsNode();
    if (pNode) {
      for (unsigned int i = 0; i < pNode->GetSize(); ++i) {
        bool bResult = RecurseAndGetGeometryIndexInSceneGraph(pNode->GetAt(i), apShaderProperty, ariIndex, abIgnoreDecals,
                                                              abRestrictToBlocks, abIgnoreSkinnedDecals);
        if (bResult)
          return bResult;
      }
    }
    return false;
  }
  return false;
}
}   // namespace f4m_1401d0360

// @f4 0x1401d0530
namespace f4m_1401d0530 {
struct SceneNodeName {
    const char* text;
};

const char* FUN_141b41fe0(SceneNodeName* name);

struct SceneNode;

struct SceneNodeChildren {
    char pad_00[0x128];
    SceneNode** children;
    char pad_130[2];
    uint16_t childCount;
};

struct SceneNode {
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual SceneNodeChildren* GetChildren();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void* GetShape();

    void* field_08;
    SceneNodeName name;
};

SceneNode* FUN_1401d0530(SceneNode* node, int* skipCount, bool matchDecal, bool matchBlock, bool matchSkinned)
{
    if (!node)
        return 0;
    if (node->GetShape()) {
        if (matchDecal) {
            if (!FUN_141b41fe0(&node->name) || strncmp(FUN_141b41fe0(&node->name), "Decal", 5) == 0)
                goto children;
        }
        if (matchSkinned) {
            if (!FUN_141b41fe0(&node->name) || strncmp(FUN_141b41fe0(&node->name), "Skinned Decal", 13) == 0)
                goto children;
        }
        if (matchBlock) {
            if (strncmp(FUN_141b41fe0(&node->name), "Block (", 7) != 0)
                goto children;
        }
        if (*skipCount == 0)
            return node;
        --*skipCount;
    }
children:
    SceneNodeChildren* group = node->GetChildren();
    if (group) {
        for (unsigned i = 0; i < group->childCount; ++i) {
            SceneNode* child = group->children[i];
            SceneNode* found = FUN_1401d0530(child, skipCount, matchDecal, matchBlock, matchSkinned);
            if (found)
                return found;
        }
    }
    return 0;
}
}   // namespace f4m_1401d0530

// @f4 0x1401d0690
namespace f4m_1401d0690 {
extern "C" char DAT_145c0bd50;

struct SelfVtbl;

struct Self
{
    SelfVtbl* m_pVtbl;
    char pad008[0x194];
    unsigned char m_b19c;
};

struct SelfVtbl
{
    char pad000[0x10];
    void* (*m_pfn10)(Self* self);
};

int FUN_1401d0690(Self* self)
{
    if (self == NULL)
        return 0;
    void* p = self->m_pVtbl->m_pfn10(self);
    if (p == NULL)
        return 0;
    do
    {
        if (p == &DAT_145c0bd50)
        {
            self->m_b19c = 1;
            return 0;
        }
        p = *(void**)((char*)p + 8);
    } while (p != NULL);
    return 0;
}
}   // namespace f4m_1401d0690

// @f4 0x1401d0700
namespace f4m_1401d0700 {
struct JsonValue1401d0700 {
    uint64_t data[24];
};

struct JsonReader1401d0700 {
    uint64_t data[24];
};

struct lambda_fd467079604679cd9eea2070834c9966 {
    bool* result;
    JsonValue1401d0700* value;

    void operator()(const char* apBuffer, uint64_t aLength);
};

extern "C" void FUN_141489630(JsonReader1401d0700* reader);
extern "C" bool FUN_141499e40(JsonReader1401d0700* reader, const char* begin, const char* end,
                              JsonValue1401d0700* value, bool collectComments);
extern "C" void FUN_1401d1640(JsonReader1401d0700* reader);

// src: PC_PDB_2019 0x1401d0700
void lambda_fd467079604679cd9eea2070834c9966::operator()(const char* apBuffer, uint64_t aLength)
{
    JsonReader1401d0700 kreader;
    FUN_141489630(&kreader);

    char* end = const_cast<char*>(apBuffer) + aLength;
    *end = '\0';
    while (true) {
        int ch = static_cast<int>(static_cast<int8_t>(end[-1]));
        --end;
        if ((ch - 0x5d) & static_cast<int>(0xffffffdfu)) {
            if (end != apBuffer)
                continue;
            break;
        }
        ++end;
        bool collectComments = false;
        bool parsed = FUN_141499e40(&kreader, apBuffer, end, value, collectComments);
        *result = parsed;
        break;
    }

    FUN_1401d1640(&kreader);
}
}   // namespace f4m_1401d0700

// @f4 0x1401d07a0
namespace f4m_1401d07a0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401d07a0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d07a0

// @f4 0x1401d0820
namespace f4m_1401d0820 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1401d0820(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1401d0820

// @f4 0x1401d08b0
namespace f4m_1401d08b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1401d08b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1401d08b0

// @f4 0x1401d08d0
namespace f4m_1401d08d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1401d08d0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1401d08d0

// @f4 0x1401d0960
namespace f4m_1401d0960 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401d0960(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d0960

// @f4 0x1401d09b0
namespace f4m_1401d09b0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1401d09b0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1401d09b0

// @f4 0x1401d0a50
namespace f4m_1401d0a50 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1401d17b0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401d0a50(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1401d17b0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401d0a50(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0a50

// @f4 0x1401d0b20
namespace f4m_1401d0b20 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_1401d18a0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_1401d0b20(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_1401d18a0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_1401d0b20(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0b20

// @f4 0x1401d0bf0
namespace f4m_1401d0bf0 {
struct SceneNode;
struct SceneGeometry;

// A scene-graph object with the type-cast virtuals at slots 4 (node) and 8 (geometry).
struct SceneObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual SceneNode* AsNode();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual SceneGeometry* AsGeometry();
};

struct SceneObjectArray
{
	SceneObject** m_data;
	unsigned short m_capacity;
	unsigned short m_size;
};

struct SceneNode
{
	void* m_vtable;
	unsigned long long m_unk008;
	unsigned long long m_unk010;
	unsigned long long m_unk018;
	unsigned long long m_unk020;
	unsigned long long m_unk028;
	unsigned long long m_unk030;
	unsigned long long m_unk038;
	unsigned long long m_unk040;
	unsigned long long m_unk048;
	unsigned long long m_unk050;
	unsigned long long m_unk058;
	unsigned long long m_unk060;
	unsigned long long m_unk068;
	unsigned long long m_unk070;
	unsigned long long m_unk078;
	unsigned long long m_unk080;
	unsigned long long m_unk088;
	unsigned long long m_unk090;
	unsigned long long m_unk098;
	unsigned long long m_unk0A0;
	unsigned long long m_unk0A8;
	unsigned long long m_unk0B0;
	unsigned long long m_unk0B8;
	unsigned long long m_unk0C0;
	unsigned long long m_unk0C8;
	unsigned long long m_unk0D0;
	unsigned long long m_unk0D8;
	unsigned long long m_unk0E0;
	unsigned long long m_unk0E8;
	unsigned long long m_unk0F0;
	unsigned long long m_unk0F8;
	unsigned long long m_unk100;
	unsigned long long m_unk108;
	unsigned long long m_unk110;
	unsigned long long m_unk118;
	unsigned long long m_unk120;
	SceneObjectArray m_children;
};

typedef int (*GeometryVisitor)(SceneGeometry* a_geometry);

// Visits every geometry under an object until the visitor returns 1.
int FUN_1401d0bf0(SceneObject* a_object, GeometryVisitor a_visitor)
{
	int result = 0;
	if (a_object)
	{
		SceneGeometry* geometry = a_object->AsGeometry();
		if (geometry)
		{
			result = a_visitor(geometry);
		}
		else
		{
			SceneNode* node = a_object->AsNode();
			if (node)
			{
				unsigned int count = node->m_children.m_size;
				for (unsigned int i = 0; i < count && result != 1; ++i)
				{
					SceneObject* child = node->m_children.m_data[i];
					result = FUN_1401d0bf0(child, a_visitor);
				}
			}
		}
	}
	return result;
}
}   // namespace f4m_1401d0bf0

// @f4 0x1401d0ca0
namespace f4m_1401d0ca0 {
struct Node_1401d0ca0;
struct Leaf_1401d0ca0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401d0ca0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401d0ca0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401d0ca0* AsLeaf();
};

struct Node_1401d0ca0 {
    uint8_t unk00[0x128];
    Object_1401d0ca0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401cfbe0(void* visitor, Leaf_1401d0ca0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401d0ca0(Object_1401d0ca0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401d0ca0* leaf = object->AsLeaf()) {
            result = FUN_1401cfbe0(visitor, leaf);
        } else if (Node_1401d0ca0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401d0ca0* child = node->children[i];
                result = FUN_1401d0ca0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0ca0

// @f4 0x1401d0d60
namespace f4m_1401d0d60 {
struct Node_1401d0d60;
struct Leaf_1401d0d60;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401d0d60 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401d0d60* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401d0d60* AsLeaf();
};

struct Node_1401d0d60 {
    uint8_t unk00[0x128];
    Object_1401d0d60** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401cfcd0(void* visitor, Leaf_1401d0d60* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401d0d60(Object_1401d0d60* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401d0d60* leaf = object->AsLeaf()) {
            result = FUN_1401cfcd0(visitor, leaf);
        } else if (Node_1401d0d60* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401d0d60* child = node->children[i];
                result = FUN_1401d0d60(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0d60

// @f4 0x1401d0e20
namespace f4m_1401d0e20 {
struct Node_1401d0e20;
struct Leaf_1401d0e20;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_1401d0e20 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_1401d0e20* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_1401d0e20* AsLeaf();
};

struct Node_1401d0e20 {
    uint8_t unk00[0x128];
    Object_1401d0e20** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_1401cfdf0(void* visitor, Leaf_1401d0e20* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_1401d0e20(Object_1401d0e20* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_1401d0e20* leaf = object->AsLeaf()) {
            result = FUN_1401cfdf0(visitor, leaf);
        } else if (Node_1401d0e20* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_1401d0e20* child = node->children[i];
                result = FUN_1401d0e20(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_1401d0e20

// @f4 0x1401d0ef0
namespace f4m_1401d0ef0 {
void FUN_1401d0ef0()
{
}
}   // namespace f4m_1401d0ef0

// @f4 0x1401d0f00
namespace f4m_1401d0f00 {
// Does nothing (an empty override or callback).
void FUN_1401d0f00()
{
}
}   // namespace f4m_1401d0f00

// @f4 0x1401d0f10
namespace f4m_1401d0f10 {
// Does nothing (an empty override or callback).
void FUN_1401d0f10()
{
}
}   // namespace f4m_1401d0f10

// @f4 0x1401d0f20
namespace f4m_1401d0f20 {
// Does nothing (an empty override or callback).
void FUN_1401d0f20()
{
}
}   // namespace f4m_1401d0f20

// @f4 0x1401d0f30
namespace f4m_1401d0f30 {
// Does nothing (an empty override or callback).
void FUN_1401d0f30()
{
}
}   // namespace f4m_1401d0f30

// @f4 0x1401d0f40
namespace f4m_1401d0f40 {
// Does nothing (an empty override or callback).
void FUN_1401d0f40()
{
}
}   // namespace f4m_1401d0f40

// @f4 0x1401d0f50
namespace f4m_1401d0f50 {
// Does nothing (an empty override or callback).
void FUN_1401d0f50()
{
}
}   // namespace f4m_1401d0f50

// @f4 0x1401d0f60
namespace f4m_1401d0f60 {
// Does nothing (an empty override or callback).
void FUN_1401d0f60()
{
}
}   // namespace f4m_1401d0f60

// @f4 0x1401d0f70
namespace f4m_1401d0f70 {
// Does nothing (an empty override or callback).
void FUN_1401d0f70()
{
}
}   // namespace f4m_1401d0f70

// @f4 0x1401d0f80
namespace f4m_1401d0f80 {
// Does nothing (an empty override or callback).
void FUN_1401d0f80()
{
}
}   // namespace f4m_1401d0f80

// @f4 0x1401d0f90
namespace f4m_1401d0f90 {
// Does nothing (an empty override or callback).
void FUN_1401d0f90()
{
}
}   // namespace f4m_1401d0f90

// @f4 0x1401d0fa0
namespace f4m_1401d0fa0 {
// Does nothing (an empty override or callback).
void FUN_1401d0fa0()
{
}
}   // namespace f4m_1401d0fa0

// @f4 0x1401d0fb0
namespace f4m_1401d0fb0 {
// Does nothing (an empty override or callback).
void FUN_1401d0fb0()
{
}
}   // namespace f4m_1401d0fb0

// @f4 0x1401d0fc0
namespace f4m_1401d0fc0 {
// Does nothing (an empty override or callback).
void FUN_1401d0fc0()
{
}
}   // namespace f4m_1401d0fc0

// @f4 0x1401d0fd0
namespace f4m_1401d0fd0 {
// Does nothing (an empty override or callback).
void FUN_1401d0fd0()
{
}
}   // namespace f4m_1401d0fd0

// @f4 0x1401d0fe0
namespace f4m_1401d0fe0 {
extern void FUN_1401d15b0(void* value);

void FUN_1401d0fe0(void*, void* value)
{
    FUN_1401d15b0(value);
}
}   // namespace f4m_1401d0fe0

// @f4 0x1401d0ff0
namespace f4m_1401d0ff0 {
extern void FUN_1401d15b0(void* value);

void FUN_1401d0ff0(void*, void* value)
{
    FUN_1401d15b0(value);
}
}   // namespace f4m_1401d0ff0
