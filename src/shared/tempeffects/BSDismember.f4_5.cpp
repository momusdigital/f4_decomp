// Functions of shared/tempeffects/BSDismember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "types/BSCloningProcess.h"
#include "types/NiCollisionObject.h"
#include "types/ScrapHeap.h"

// @f4 0x1402bec40  shared/tempeffects/BSDismember.cpp:450
class BSFixedString {
public:
  const char *data;
};
extern const char *FixedStrings_strLimbNodeName;
struct NodeMethods;
class NiNode {
public:
  NodeMethods *methods;
  long refs;
  BSFixedString name;
  char sceneData[232];
  NiCollisionObject* collision;
  unsigned __int64 flags;
  bool testFlag(unsigned bit) const {
    return static_cast<unsigned char>(flags >> bit) & 1;
  }
};
struct NodeMethods {
  void *typeChecks[6];
  NiNode *(*asFadeNode)(NiNode *);
  void *sceneMethods[51];
  void (*attachChild)(NiNode *, NiNode *, bool);
};
class BSScrapArrayAllocator {
public:
  ScrapHeap* heap;
  NiNode **data;
  unsigned capacity;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
struct CloneIterator {
  NiNode **pos;
  explicit CloneIterator(NiNode **p) : pos(p) {}
  NiNode *operator*() const { return *pos; }
  void operator++() { ++pos; }
  bool operator!=(const CloneIterator &other) const { return pos != other.pos; }
};
struct ChildClones : BSScrapArrayAllocator, BSTArrayBase {
  ChildClones() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~ChildClones() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  CloneIterator begin() const {
    NiNode **p = data;
    if (!size)
      p = 0;
    return CloneIterator(p);
  }
  CloneIterator end() const { return CloneIterator(!size ? 0 : data + size); }
};
struct BoneMap {
  char tree[16];
  void *root;
};
struct DismemberInput {
  char state[80];
  NiNode *hitBone;
};
extern bool BSTBTreePolicy_Search_BSDismember(void *, const BSFixedString &, void *);
extern NiNode *BSDismember_CloneBone(NiNode *, BSCloningProcess &, bool);
namespace BSDismember {
class CloneBoneFunctor {
  BoneMap &rMap;
  const DismemberInput &rInput;
  BSCloningProcess &rProc;
  NiNode *pRoot, *pHitBone;
  bool bStopCloning, bFoundHavok;

private:
  NiNode *DoClone(NiNode *, bool, bool);
};
struct ChildVisitor {
  CloneBoneFunctor &operation;
  bool &cloneNeeded;
  bool &parentNeedsClone;
  bool &collisionNeeded;
  ChildClones &out;
};
} // namespace BSDismember
extern void NiNode_ForEachChild_lambda_cca81bb2(NiNode *, BSDismember::ChildVisitor &);
namespace BSDismember {
// src: PC_PDB_2019 0x1402bec40
NiNode *CloneBoneFunctor::DoClone(NiNode *apNode, bool abParentNeedsClone,
                                  bool abNeedCollision) {
  NiNode *result = 0;
  if (apNode && apNode->name.data != FixedStrings_strLimbNodeName) {
    ChildClones childCloneA;
    bool bcloneNeeded = false, bcollisionNeeded = false;
    if (abNeedCollision || apNode->name.data == rInput.hitBone->name.data)
      bcollisionNeeded = true;
    struct NoOpFunctor {
    } visitor;
    if (rMap.root && BSTBTreePolicy_Search_BSDismember(rMap.root, apNode->name, &visitor))
      bcloneNeeded = true;
    ChildVisitor collect = {*this, bcloneNeeded, abParentNeedsClone,
                            bcollisionNeeded, childCloneA};
    NiNode_ForEachChild_lambda_cca81bb2(apNode, collect);
    if (childCloneA.size &&
        !(apNode->testFlag(14) && apNode->methods->asFadeNode(apNode))) {
      if (!bStopCloning)
        bcloneNeeded = true;
      for (auto child : childCloneA) {
        if (child->collision) {
          bFoundHavok = true;
          break;
        }
      }
      if (!bFoundHavok)
        bcloneNeeded = true;
    }
    if (apNode == pRoot)
      bStopCloning = true;
    if (bcloneNeeded || (abParentNeedsClone && childCloneA.size) ||
        childCloneA.size > 1) {
      result = BSDismember_CloneBone(apNode, rProc, bcollisionNeeded);
      if (apNode->name.data == rInput.hitBone->name.data)
        pHitBone = result;
      for (auto child : childCloneA)
        result->methods->attachChild(result, child, true);
    } else if (childCloneA.size == 1)
      result = childCloneA.data[0];
  }
  return result;
}
} // namespace BSDismember
