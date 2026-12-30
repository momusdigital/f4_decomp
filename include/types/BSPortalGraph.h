// BSPortalGraph: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class BSFixedString;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;
class BSPortalGraphEntry;
class NiAVObject;
class NiNode;

class BSPortalGraph : public NiRefObject
{
public:
    BSPortalGraph();
    virtual ~BSPortalGraph();
    void AddOccluder(BSOcclusionShape *);
    void RemoveAllOccluders();
    void AddRoom(BSMultiBoundRoom *);
    void AddPortal(BSPortal *);
    void RemovePortal(BSPortal *);
    void AttachAlwaysRenderChild(NiAVObject *);
    void DetachAlwaysRenderChild(NiAVObject *);
    void RemoveAllAlwaysRenderChildren();
    NiAVObject *GetAlwaysRenderAt(unsigned int) const;
    unsigned int GetAlwaysRenderArrayCount() const;
    NiAVObject *GetAlwaysRenderObjectByName(const BSFixedString &);
    void AttachQAlwaysRenderChild(NiAVObject *);
    void DetachQAlwaysRenderChild(NiAVObject *);
    void ProcessQueue();
    void ProcessQueuedRemovals();
    void RemoveUnboundNode(NiNode *);
    bool IsCompatibleEntry(BSPortalGraphEntry *);
    void AttachSafeQAlwaysRenderChild(NiAVObject *);
    void DetachSafeQAlwaysRenderChild(NiAVObject *);

    __declspec(align(8)) uint8_t lOccluderList[0x18];   // NiTPointerList<BSOcclusionShape *>, 0x10
    __declspec(align(8)) uint8_t lPortalList[0x18];   // NiTPointerList<BSPortal *>, 0x28
    BSTArray<NiPointer<BSMultiBoundRoom>,BSTArrayHeapAllocator> lMultiBoundRoomList;   // 0x40
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> m_kAlwaysRenderChildren;   // 0x58
    NiPointer<NiNode> spPortalNodeRoot;   // 0x70
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;   // 0x78
    BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;   // 0x90
    BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator> kUnboundNodes;   // 0xa8
    unsigned int uiWorldID;   // 0xc0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void RemoveOccluder(BSOcclusionShape *);
    void RemoveRoom(BSMultiBoundRoom *);
    void AddUnboundNode(NiNode *);
};   // 0xc8
