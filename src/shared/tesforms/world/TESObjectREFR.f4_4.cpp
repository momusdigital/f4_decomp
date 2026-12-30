// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include "BSTArray.h"
#include "hknpCollisionTypes.h"
#include "types/BGSObjectInstanceExtra.h"

// @f4 0x140402d50  shared/tesforms/world/TESObjectREFR.cpp:12522

class bhkNPWorld;
class hknpBSWorld;
class ScrapHeap;
class NiAVObject;
class NiCamera;
class NiCullingProcess;

class bhkWorld {
public:
    char worldBase[0x60];
    bhkNPWorld* world;
};

class NiUpdateData {
public:
    NiUpdateData() : time(0.0f), camera(0), cullingProcess(0), flags(0) {}

    float time;
    NiCamera* camera;
    NiCullingProcess* cullingProcess;
    unsigned int flags;
};

struct NiAVObjectVTable {
    void* inheritedMethods[0x1b0 / sizeof(void*)];
    void (*UpdateTransforms)(NiAVObject*, NiUpdateData&);
};

class NiAVObject {
public:
    void UpdateTransforms(NiUpdateData& update) { methods->UpdateTransforms(this, update); }

private:
    const NiAVObjectVTable* methods;
};


class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
    bool IsBodyStatic() const;
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    explicit __forceinline hkLocalArray(int capacity) : localCapacity(capacity)
    {
        if (capacity) {
            this->m_data = static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(bufferSize(capacity)));
        } else {
            this->m_data = 0;
        }
        localData = this->m_data;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (localData == this->m_data) {
            this->m_size = 0;
        }
        void* buffer = localData;
        const int bytes = bufferSize(localCapacity);
        hkMemoryRouter::getInstance().stack().fastBlockFree(buffer, bytes);
    }

private:
    static __forceinline int bufferSize(int capacity) { return (capacity * static_cast<int>(sizeof(T)) + 127) & -128; }
    T* localData;
    int localCapacity;
};

namespace bhkUtilFunctions {
void AttachBodies(hknpBSWorld& world, hknpBodyId body, const hkLocalArray<hknpBodyId>& attachments);
}

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, const BSTArrayBase::IAllocatorFunctor&, unsigned int, unsigned int);

struct CollisionPair {
    bhkNPCollisionObject* parent;
    bhkNPCollisionObject* child;
};

class CollisionPairArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit CollisionPairArray(unsigned int count)
    {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count, sizeof(CollisionPair));
    }
    ~CollisionPairArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    CollisionPair* begin() { return static_cast<CollisionPair*>(data); }
    CollisionPair& operator[](unsigned int index) { return begin()[index]; }
    unsigned int GetSize() const { return size; }
};

struct CollisionCountVisitor {
    CollisionCountVisitor(bhkNPCollisionObject*& firstCollision, unsigned int& count, bhkWorld*& world)
        : firstCollision(firstCollision), count(count), world(world)
    {}

    bhkNPCollisionObject*& firstCollision;
    unsigned int& count;
    bhkWorld*& world;
};

struct CollisionPairVisitor {
    CollisionPairVisitor(bhkWorld*& world, bhkNPCollisionObject*& firstCollision, NiAVObject*& scene,
                         CollisionPairArray& pairs)
        : world(world), firstCollision(firstCollision), scene(scene), pairs(pairs)
    {}

    bhkWorld*& world;
    bhkNPCollisionObject*& firstCollision;
    NiAVObject*& scene;
    CollisionPairArray& pairs;
};

extern bool DoAttachedModsHavePhysicsRec(NiAVObject* scene, bool inheritedMarker);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(NiAVObject* scene, const CollisionCountVisitor& visitor);
extern int BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(NiAVObject* scene, const CollisionPairVisitor& visitor);
extern hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* collision);
extern void hknpBSWorld_markForWrite(bhkNPWorld* world);
extern void hknpBSWorld_unmarkForRead(bhkNPWorld* world);
extern void hknpBSWorld_unmarkForWrite(bhkNPWorld* world);
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

enum WorldLockMode { ReadLock, WriteLock, NoLock };

static inline bhkNPWorld* LockWorld(bhkWorld* world, WorldLockMode& mode)
{
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            bhkNPWorld* lockedWorld = world->world;
            if (lockedWorld) {
                hknpBSWorld_markForWrite(lockedWorld);
            }
            return lockedWorld;
        }
    } else {
        mode = NoLock;
    }
    return 0;
}

static inline void UnlockWorld(bhkNPWorld* world, WorldLockMode mode)
{
    if (world) {
        if (mode == ReadLock) {
            hknpBSWorld_unmarkForRead(world);
        } else {
            hknpBSWorld_unmarkForWrite(world);
        }
    }
}

class TESObjectREFR {
public:
    static void InitModHavok(bhkWorld* world, NiAVObject* scene, const BGSObjectInstanceExtra* mods, bool isActor);
};

// src: PC_PDB_2019 0x140402d50
void TESObjectREFR::InitModHavok(bhkWorld* apWorld, NiAVObject* apRoot, const BGSObjectInstanceExtra* apExtra, bool)
{
    if (!apRoot) {
        return;
    }
    if (!apExtra || !apExtra->GetNumMods(false) || !apWorld || !DoAttachedModsHavePhysicsRec(apRoot, false)) {
        return;
    }

    WorldLockMode mode = WriteLock;
    bhkNPWorld* lockedWorld = LockWorld(apWorld, mode);
    NiUpdateData updateData;
    apRoot->UpdateTransforms(updateData);

    unsigned int uibodyCount = 0;
    bhkNPCollisionObject* prootColObj = 0;
    BSVisit_TraverseScenegraphNPCollision_lambda_a848c772(apRoot, CollisionCountVisitor(prootColObj, uibodyCount, apWorld));
    if (prootColObj) {
        hknpBSWorld* physicsWorld = bhkNPCollisionObject_AccessWorld(prootColObj);
        if (physicsWorld) {
            CollisionPairArray parentAndChildA(uibodyCount);
            BSVisit_TraverseScenegraphNPCollision_lambda_4bdac7d4(apRoot, CollisionPairVisitor(apWorld, prootColObj, apRoot, parentAndChildA));

            hkLocalArray<hknpBodyId> attachBodiesA(parentAndChildA.GetSize());
            for (unsigned int i = 0; i < parentAndChildA.GetSize(); ++i) {
                attachBodiesA.clear();
                bhkNPCollisionObject* root = parentAndChildA[i].parent;
                if (!root) {
                    continue;
                }

                // Follow parent links to the root of this collision group.
                bool foundParent;
                do {
                    foundParent = false;
                    unsigned int j = 0;
                    if (j < parentAndChildA.GetSize()) {
                        const CollisionPair* entry = parentAndChildA.begin();
                        do {
                            if (foundParent) {
                                break;
                            }
                            if (root == entry->child) {
                                root = entry->parent;
                                foundParent = true;
                            }
                            ++j;
                            ++entry;
                        } while (j < parentAndChildA.GetSize());
                    }
                } while (foundParent);

                if (!root) {
                    continue;
                }
                const hknpBodyId parentAttachBodyId = root->GetBodyId();
                if (root->IsBodyStatic() || !parentAttachBodyId.isValid()) {
                    continue;
                }

                // Rescan to pick up descendants whose parents were found on a later pass.
                bool addedBody;
                do {
                    addedBody = false;
                    for (unsigned int j = 0; j < parentAndChildA.GetSize(); ++j) {
                        bhkNPCollisionObject* parent = parentAndChildA[j].parent;
                        if (parent && (parent == root || attachBodiesA.indexOf(parent->GetBodyId()) != -1)) {
                            if (!parentAndChildA[j].child->IsBodyStatic()) {
                                attachBodiesA.pushBack(parentAndChildA[j].child->GetBodyId());
                                addedBody = true;
                            }
                            parentAndChildA[j].parent = 0;
                        }
                    }
                } while (addedBody);
                bhkUtilFunctions::AttachBodies(*physicsWorld, parentAttachBodyId, attachBodiesA);
            }
        }
    }
    UnlockWorld(lockedWorld, mode);
}
