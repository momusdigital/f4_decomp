// Functions of gamebryo/corelibs/nimain/win32/NiSkinInstance_Win32 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "NiObject.h"

// @f4 0x141bda520  gamebryo/corelibs/nimain/win32/NiSkinInstance_Win32.cpp:21
extern "C" char NiSkinInstance_vftable[];
extern "C" char NiRefObject_vftable[];
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long _InterlockedDecrement(volatile long* value);

void NiFree(void* ptr);
void NiAlignedFree(void* ptr);
void BSFixedString_dtor(void* ptr);
void BSTScatterTableBase_dtor_uint_BSFixedString(void* ptr);

struct ReleaseVTable {
    void* reserved;
    void (*release)(void* object);
};

struct RefObj {
    ReleaseVTable* vtable;
    volatile long refCount;
};

class NiSkinInstance {
public:
    void* vftable;
    int m_uiRefCount;
    RefObj* m_spSkinData;
    RefObj* m_spSkinPartition;
    int unk20;
    void* m_ppkBones;
    void* m_ppkBoneWorldTransforms;
    int m_uiFrameID;
    int m_uiNumMatrices;
    int m_uiNumRegisters;
    int m_uiAllocatedSize;
    void* m_pvBoneMatrices;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int sub68;
    int visdata_SegmentDeltas_uiSize;
    int visdata_SegmentDeltas_uiFree;
    int visdata_SegmentDeltas_uiLastFree;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int sub90;

};

void NiSkinInstance_dtor(NiSkinInstance* self) {
    self->vftable = NiSkinInstance_vftable;
    NiFree(self->m_ppkBones);
    NiFree(self->m_ppkBoneWorldTransforms);
    NiAlignedFree(self->m_pvBoneMatrices);
    BSFixedString_dtor(&self->sub90);
    BSTScatterTableBase_dtor_uint_BSFixedString(&self->sub68);

    RefObj* first = self->m_spSkinPartition;
    if (first) {
        long remaining = _InterlockedDecrement(&first->refCount);
        if (!remaining)
            first->vtable->release(first);
    }

    RefObj* second = self->m_spSkinData;
    if (second) {
        long remaining = _InterlockedDecrement(&second->refCount);
        if (!remaining)
            second->vtable->release(second);
    }

    self->vftable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
