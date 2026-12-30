// BSGeometryListCullingProcess: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiBound.h"
#include "types/BSCullingProcess.h"

class BSCullingProcess;
class BSGeometry;
class NiAccumulator;
class NiBound;

class BSGeometryListCullingProcess : public BSCullingProcess
{
public:
    virtual ~BSGeometryListCullingProcess();
    virtual void AppendVirtual(BSGeometry &);
    void ClearCollectedGeometry();
    void RegisterCollectedGeometry(NiAccumulator *) const;
    void CullCollectedGeometry(BSCullingProcess *) const;
    void ResetCollectedGeometryArray();

    BSTArray<NiAVObject *,BSTArrayHeapAllocator> pObjectA;   // 0x1a0
    BSTArray<unsigned int,BSTArrayHeapAllocator> AlphaGroupStartIndexA;   // 0x1b8
    BSTArray<unsigned int,BSTArrayHeapAllocator> AlphaGroupStopIndexA;   // 0x1d0
    BSTArray<NiBound const *,BSTArrayHeapAllocator> AlphaGroupBoundA;   // 0x1e8
    BSTArray<bool,BSTArrayHeapAllocator> AlphaGroupZPrePassA;   // 0x200
    const NiBound *pAlphaGroupBound;   // 0x218
    int uiAlphaGroupIndex;   // 0x220
    bool bAlphaGroupZPrePass;   // 0x224
    bool bGroupingAlphas;   // 0x225

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void StartGroupingAlphas(const NiBound &, bool);
};   // 0x228
