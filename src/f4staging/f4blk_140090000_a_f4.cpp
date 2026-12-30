// src/f4staging/f4blk_140090000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14009a800
namespace f4m_14009a800 {
struct ExtraDataB4 {
    const void* vtable;
    void* next;
    uint16_t flags;
    uint8_t type;
    uint8_t field_13;
    uint32_t field_14;
    float radius;
    float scale;
    float x;
    float y;
    float z;
    uint8_t mode;
};

struct Notified {
    virtual void Notify(int flag);
};

struct ExtraListOwner {
    uint8_t field_00[8];
    uint8_t table[0x18];
    uint8_t lock[0x10];
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142c4bdf0;

ExtraDataB4* FUN_1400436a0(ExtraListOwner* owner, uint8_t type);
void FUN_140042fa0(ExtraListOwner* owner, ExtraDataB4* data);
ExtraDataB4* FUN_1400c4bf0(void* memory);
bool FUN_1400c4eb0(ExtraDataB4* data);
void FUN_141b0f450(void* heap, void* flag);
void* FUN_141b0efd0(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void FUN_141b109b0(void* lock);
void FUN_141b10c00(void* lock);
Notified* FUN_140080530(void* table, uint8_t type);

struct AutoLock {
    void* lock;
    AutoLock(void* target) : lock(target) { FUN_141b109b0(target); }
    ~AutoLock() { if (lock) FUN_141b10c00(lock); }
};

struct ProbeData {
    ExtraDataB4 data;
    ProbeData() { FUN_1400c4bf0(&data); }
    ~ProbeData() { data.vtable = &DAT_142c4bdf0; }
};

void FUN_14009a800(ExtraListOwner* owner, const float* scale, const float* radius, const float* position, const uint8_t* mode)
{
    ExtraDataB4* data = FUN_1400436a0(owner, 0xB4);
    if (!data) {
        ProbeData probe;
        if (scale) probe.data.scale = *scale;
        if (radius) probe.data.radius = *radius;
        if (position) {
            probe.data.x = position[0];
            probe.data.y = position[1];
            probe.data.z = position[2];
        }
        if (mode) probe.data.mode = *mode;
        if (!FUN_1400c4eb0(&probe.data)) {
            if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false);
            data = memory ? FUN_1400c4bf0(memory) : 0;
            FUN_140042fa0(owner, data);
        }
    }
    if (data) {
        if (scale) data->scale = *scale;
        if (radius) data->radius = *radius;
        if (position) {
            data->x = position[0];
            data->y = position[1];
            data->z = position[2];
        }
        if (mode) data->mode = *mode;
        if (FUN_1400c4eb0(data)) {
            AutoLock guard(owner->lock);
            if (data) {
                Notified* notified = FUN_140080530(owner->table, data->type);
                if (notified) notified->Notify(1);
            }
        }
    }
}
}   // namespace f4m_14009a800

// @f4 0x14009aca0
namespace f4m_14009aca0 {
// BSInputEnableLayer  // src: PDB 1.10.155
class BSInputEnableLayer
{
public:
    unsigned int DecRef();
    unsigned int uiLayerID;   // 0x00
    long uiRefCount;          // 0x04
};

// BSTSmartPointerIntrusiveRefCount<T>  // src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }

    static void Release(T* pPtr)
    {
        if (pPtr && pPtr->DecRef() == 0)
            MemoryManager::Instance().Deallocate(pPtr, false);
    }
};

// BSTSmartPointer<T,RefManager>  // src: PDB 1.10.155
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;

    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(T* pPtr) : pPtr(pPtr) { RefManager<T>::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr) { RefManager<T>::Acquire(rhs.pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    BSTSmartPointer& operator=(BSTSmartPointer&& rhs)
    {
        if (pPtr != rhs.pPtr)
        {
            T* pOld = pPtr;
            pPtr = rhs.pPtr;
            rhs.pPtr = pOld;
        }
        return *this;
    }
};

// ExtraInputEnableLayer  // src: PDB 1.10.155
struct ExtraInputEnableLayer : public BSExtraData
{
public:
    BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> pLayer;  // 0x18
};

// ExtraDataList  // src: PDB 1.10.155
class ExtraDataList
{
public:
    BSExtraData* GetByType(unsigned char aType);
    void GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpLayer) const;
};

// src: PC_PDB_2019 0x14009aca0
void ExtraDataList::GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>& arpLayer) const
{
    ExtraInputEnableLayer* pExtraData = static_cast<ExtraInputEnableLayer*>(const_cast<ExtraDataList*>(this)->GetByType(0xBD));
    arpLayer = pExtraData ? pExtraData->pLayer : BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount>();
}
}   // namespace f4m_14009aca0
