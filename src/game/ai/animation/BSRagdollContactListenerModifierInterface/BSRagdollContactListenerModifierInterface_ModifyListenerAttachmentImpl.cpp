#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "NiAVObject.h"
#include "types/BSIRagdollContactListenerModifierSingleton.h"
class hkbRagdollInterface;
class hkbCharacter {
  public:
    char characterState[0x48];
    hkbRagdollInterface *m_ragdollInterface;
};
#include "hkbContext.h"
#include "BSTSingletonSDM.h"
static inline hkbRagdollInterface *GetRagdollInterface(const hkbContext &context) {
    return context.m_character->m_ragdollInterface;
}
class hknpBSWorld;
class BShkbAnimationGraph;
struct hkbBoneIndexArray {
    char state[0x30];
    hkArray<short> m_boneIndices;
};
class BSRagdollContactListenerModifier : public hkReferencedObject {
  public:
    char modifierState[0x68 - sizeof(hkReferencedObject)];
    hkbBoneIndexArray *bones;
};
struct hknpBodyId {
    unsigned value;
    explicit hknpBodyId(unsigned id = 0x7fffffff) : value(id) {}
};
struct hkaSkeleton {
    char state[0x30];
    int m_bones_m_size;
};
class hknpRagdoll : public hkReferencedObject {
  public:
    char ragdollState[0x18 - sizeof(hkReferencedObject)];
    hknpBSWorld *m_world;
    hkArray<hknpBodyId> bodies;
    char skeletonData[0x10];
    hkaSkeleton *m_skeleton;
    int *m_boneToBodyMap_m_data;
    hknpBodyId GetBody(short bone) const {
        int index = m_boneToBodyMap_m_data[bone];
        return index != -1 ? bodies[index] : hknpBodyId();
    }
};
class hkbnpRagdollInterface {
  public:
    char interfaceState[0x18];
    hknpRagdoll *ragdoll;
};
class hknpRagdollData {
  public:
    char ragdollState[0x60];
    hkArray<hkReferencedObject *> properties;
};
struct BitField {
    hkArray<unsigned> words;
    int numBits;
    // The bit field is the receiver and the call returns a result object.
    hkResult hkBitFieldBase_trySetSize(int, int, int);
    void Set(int index) { words.begin()[hkLong(index) >> 5] |= 1u << (index & 31); }
};
struct ContactListenerData {
    char listenerState[0x30];
    hkRefPtr<hknpRagdoll> ragdoll;
    hkRefPtr<BSRagdollContactListenerModifier> modifier;
    BitField contactBones;
};
struct ListenerArray {
    unsigned capacity;
    unsigned reserved;
    union {
        ContactListenerData *heap;
        char local[1760];
    } storage;
    ContactListenerData &operator[](unsigned index) {
        ContactListenerData *data =
            (capacity & 0x80000000) ? reinterpret_cast<ContactListenerData *>(storage.local) : storage.heap;
        return data[index];
    }
};
extern ListenerArray ContactListenerDataA_2;
extern BSSpinLock QueueLock;
extern hkClass hkbnpRagdollSkeletonRemapDataClass_sInstance;
// The array address is the receiver of the append call.
extern unsigned BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add(ListenerArray *);
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
struct BoneEntry {
    short from, to;
    BoneEntry *next;
};
class BoneMap : public hkReferencedObject {
  public:
    char state[0x1c - sizeof(hkReferencedObject)];
    unsigned size;
    char freeList[8];
    BoneEntry *sentinel;
    char allocator[8];
    BoneEntry *entries;
    bool GetAt(short from, short &to) const {
        unsigned hash;
        BSCRC32_GenerateCRC_2(hash, static_cast<unsigned short>(from), 0);
        BoneEntry *found = 0;
        if (entries) {
            BoneEntry *entry = &entries[hash & (size - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->from == from) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool present = found != 0;
        if (present)
            to = found->to;
        return present;
    }
};
extern hkbnpRagdollInterface *BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface *);
extern hknpRagdollData *hkbnpRagdollInterface_getRagdollData(const hkbnpRagdollInterface *);
extern bool SubscribeToBodyContact_hknpBodyId_hknpBSWorld(hknpBodyId, hknpBSWorld *);
extern BShkbAnimationGraph *BShkbAnimationGraphHelpers_GetGraphFromContext(const hkbContext &);
extern NiAVObject *BShkbAnimationGraph_GetTargetImpl(const BShkbAnimationGraph *);
struct AttachVisitor {
    BSRagdollContactListenerModifier *listener;
    ContactListenerData *data;
    AttachVisitor(BSRagdollContactListenerModifier *owner, ContactListenerData *contact)
        : listener(owner), data(contact) {}
};
struct DetachVisitor {
    BSRagdollContactListenerModifier *listener;
    const hkbContext *context;
};
// The attachment call passes the address of the two captured pointers.
extern void BSVisit_TraverseScenegraphNPCollision_lambda_500810f2(NiAVObject *, const AttachVisitor &);
extern void BSTArray_ConditionalRemove_lambda_ef047d21(ListenerArray *, DetachVisitor &, unsigned);
class BSRagdollContactListenerModifierInterface
    : public BSIRagdollContactListenerModifierSingleton,
      public BSTSingletonSDM<BSRagdollContactListenerModifierInterface, BSTSingletonSDMOpStaticBuffer> {
    virtual void ModifyListenerAttachmentImpl(const hkbContext &, BSRagdollContactListenerModifier &, bool);
};
// src: PC_PDB_2019 0x140f9beb0
void BSRagdollContactListenerModifierInterface::ModifyListenerAttachmentImpl(
    const hkbContext &arContext, BSRagdollContactListenerModifier &arListener, bool abAttach) {
    BSAutoLock<BSSpinLock> lock(QueueLock);
    if (abAttach) {
        hkbnpRagdollInterface *interface = BSRagdollUtils_GetNPRagdollInterface(GetRagdollInterface(arContext));
        if (interface && interface->ragdoll) {
            unsigned index = BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add(&ContactListenerDataA_2);
            ContactListenerDataA_2[index].ragdoll = interface->ragdoll;
            ContactListenerDataA_2[index].modifier = &arListener;
            const hkArray<short> &bones = arListener.bones->m_boneIndices;
            int numBones = interface->ragdoll->m_skeleton->m_bones_m_size;
            BitField *contacts = &ContactListenerDataA_2[index].contactBones;
            contacts->hkBitFieldBase_trySetSize(0, numBones, 0);
            hknpBSWorld *world = interface->ragdoll->m_world;
            BoneMap *map = 0;
            const hkArray<hkReferencedObject *> &properties = hkbnpRagdollInterface_getRagdollData(interface)->properties;
            for (int n = 0; n < properties.getSize() && !map; ++n) {
                if (properties[n] && properties[n]->getClassType() == &hkbnpRagdollSkeletonRemapDataClass_sInstance)
                    map = static_cast<BoneMap *>(properties[n]);
            }
            for (const short *it = bones.begin(), *end = bones.end(); it != end; ++it) {
                short bone = *it;
                short mapped;
                if (map && map->GetAt(bone, mapped))
                    bone = mapped;
                hknpBodyId id = interface->ragdoll->GetBody(bone);
                if (SubscribeToBodyContact_hknpBodyId_hknpBSWorld(id, world))
                    ContactListenerDataA_2[index].contactBones.Set(bone);
            }
        } else {
            BShkbAnimationGraph *graph = BShkbAnimationGraphHelpers_GetGraphFromContext(arContext);
            if (graph) {
                unsigned index = BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add(&ContactListenerDataA_2);
                ContactListenerData &entry = ContactListenerDataA_2[index];
                entry.modifier = &arListener;
                BSVisit_TraverseScenegraphNPCollision_lambda_500810f2(BShkbAnimationGraph_GetTargetImpl(graph), AttachVisitor(&arListener, &entry));
            }
        }
    } else {
        DetachVisitor visitor = {&arListener, &arContext};
        BSTArray_ConditionalRemove_lambda_ef047d21(&ContactListenerDataA_2, visitor, 0);
    }
}
