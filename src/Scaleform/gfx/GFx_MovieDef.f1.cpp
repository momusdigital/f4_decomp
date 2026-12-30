// Functions of Scaleform/gfx/GFx_MovieDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1421f3dc0  Scaleform/gfx/GFx_MovieDef.cpp:1253
struct RefCounted;

struct BindSync
{
    uint8_t pad0[0x10];
    uint8_t Mutex;
    uint8_t pad11[0x27];
    uint8_t Condition;
    uint8_t pad39[0x7];
    bool Finished;
};

struct BindTaskData
{
    uint8_t pad0[0xe0];
    uint32_t BindState;
    uint8_t pade4[0x4];
    RefCounted* pBindSync;
};

struct Table
{
    uint8_t pad0[0x8];
    uint64_t SizeMask;
};

struct TempBindData
{
    Table* pTable;
};

struct MemoryHeap
{
    virtual void Slot00();
    virtual void CreateArena();
    virtual void DestroyArena();
    virtual void ArenaIsEmpty();
    virtual void CreateHeap();
    virtual void SetLimitHandler();
    virtual void SetLimit();
    virtual void AddRef();
    virtual void Release();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Realloc();
    virtual void* Free(void*);
};

struct MovieBindProcess
{
    uint8_t pad0[0x30];
    void* pImagePacker;
    BindTaskData* volatile pBindData;
    uint8_t pad38[0x18];
    TempBindData* __restrict pTempBindData;

    void Scaleform_GFx_MovieBindProcess_dtor();
    MovieBindProcess& operator=(const MovieBindProcess& rhs_) { pImagePacker = rhs_.pImagePacker; pTempBindData = rhs_.pTempBindData; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad38, rhs_.pad38, sizeof(pad38)); return *this; }
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
extern char Scaleform_GFx_MovieBindProcess_vftable[];

void* Scaleform_Mutex_DoLock(void*);
void* Scaleform_WaitCondition_NotifyAll(void*);
void* Scaleform_Mutex_Unlock(void*);
void Scaleform_RefCountImpl_AddRef(RefCounted*);
extern "C" void Scaleform_RefCountImpl_Release(void*);
void* Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_GFx_LoaderTask_dtor(MovieBindProcess*);
void* Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(void*, uint32_t);

void MovieBindProcess::Scaleform_GFx_MovieBindProcess_dtor()
{
    RefCounted* pBindSync = reinterpret_cast<RefCounted*>(pBindData);
    auto t1 = (void**)this;
    (t1)[0] = (void*)&Scaleform_GFx_MovieBindProcess_vftable;
    if (pBindSync != 0)
    {
        pBindSync = (RefCounted*)(reinterpret_cast<BindTaskData*>(pBindSync)->pBindSync);
        if (pBindSync != 0)
            Scaleform_RefCountImpl_AddRef(pBindSync);
    }

    union { BindTaskData* bindData; unsigned char pad_1[24]; }; bindData = pBindData;
    if (bindData != 0)
    {
        if (((&bindData->BindState)[0] & 0xf) == 1)
            Scaleform_GFx_MovieDefImpl_BindTaskData_SetBindState(pBindData, 3);

        BindTaskData* oldBindData = pBindData;
        if (oldBindData != 0)
            Scaleform_RefCountImpl_Release(oldBindData);
        pBindData = 0;
    }

    TempBindData* tempBindData = pTempBindData;
    if (tempBindData != 0)
    {
        Table* pTable = (&tempBindData->pTable)[0];
        if (pTable != 0)
        {
            const uint64_t sizeMask = pTable->SizeMask;
            for (uint64_t index = 0; index <= sizeMask; ++index)
            {
                int64_t& next = *reinterpret_cast<int64_t*>(
                    index * 0x18 + reinterpret_cast<uintptr_t>(tempBindData->pTable) + 0x10);
                if (next != -2)
                    next = -2;
            }

            Scaleform_Memory_pGlobalHeap->Free(tempBindData->pTable);
            tempBindData->pTable = 0;
        }
        Scaleform_Memory_pGlobalHeap->Free(tempBindData);
    }

    void* imagePacker = pImagePacker;
    if (imagePacker != 0)
        Scaleform_RefCountNTSImpl_Release(imagePacker);
    pImagePacker = 0;

    if (pBindSync != 0)
    {
        BindSync* sync = reinterpret_cast<BindSync*>(pBindSync);
        Scaleform_Mutex_DoLock(&sync->Mutex);
        sync->Finished = true;
        Scaleform_WaitCondition_NotifyAll(&sync->Condition);
        Scaleform_Mutex_Unlock(&sync->Mutex);
        Scaleform_RefCountImpl_Release(pBindSync);
    }

    BindTaskData* remainingBindData = pBindData;
    if (remainingBindData != 0)
        Scaleform_RefCountImpl_Release(remainingBindData);

    void* remainingImagePacker = pImagePacker;
    if (remainingImagePacker != 0)
        Scaleform_RefCountNTSImpl_Release(remainingImagePacker);

    Scaleform_GFx_LoaderTask_dtor(this);
}
