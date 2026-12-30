// BSPortalGraphEntry: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "types/BSMultiBoundRoom.h"
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "types/BSCompoundFrustum.h"

class BSCompoundFrustum;
class BSMultiBoundRoom;
class BSPortalGraph;
class BSPortalSharedNode;

class BSPortalGraphEntry : public NiRefObject
{
public:
    virtual ~BSPortalGraphEntry();
    void SetRoomRoot(BSMultiBoundRoom *);
    BSMultiBoundRoom *QRoomRoot();
    void ResetRoomAccumList();
    void AddRoomToAccumList(BSMultiBoundRoom *);
    void SetVisibility(BSPortalSharedNode *, BSCompoundFrustum *);
    void SetVisibility(BSMultiBoundRoom *, BSCompoundFrustum *);
    BSCompoundFrustum *GetVisibility(const BSPortalSharedNode *) const;
    BSCompoundFrustum *GetVisibility(const BSMultiBoundRoom *) const;
    void ClearVisibility();
    void SetPortalGraph(BSPortalGraph *);
    bool GetHasSharedVisibleRoom(BSPortalGraphEntry *) const;
    void AddVisibilityToMap(void *, BSCompoundFrustum *);
    BSCompoundFrustum *GetVisibilityFromMap(const void *) const;

    BSPortalGraph *pPortalGraph;   // 0x10
    BSTArray<NiPointer<BSMultiBoundRoom>,BSTArrayHeapAllocator> lMultiBoundRoomAccumList;   // 0x18
    NiPointer<BSMultiBoundRoom> spMultiBoundRoomRoot;   // 0x30
    __declspec(align(8)) uint8_t kVisibilityMap[0x30];   // BSTHashMap<void const *,BSCompoundFrustum *,BSTDefaultScatterTable>, 0x38
    BSCompoundFrustum kCompoundFrustum;   // 0x68
    bool bVisibleUnboundSpace;   // 0x138
    bool bEnableAccumulation;   // 0x139
    int kRootVisibilityType;   // 0x13c
    unsigned int uiWorldID;   // 0x140

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const BSTArray<NiPointer<BSMultiBoundRoom>,BSTArrayHeapAllocator> &QRoomAccumList();
    BSCompoundFrustum *QUnboundCompoundFrustum();
    bool QVisibleUnboundSpace() const;
    unsigned int QWorldID() const;
    void SetWorldID(unsigned int);
    void RemoveVisibilityFromMap(void *);
};   // 0x148
