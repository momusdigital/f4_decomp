// Functions of shared/extradata/ContainerItemExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "types/TBO_InstanceData.h"
#include "TESForm.h"
#include "types/ContainerItemExtra.h"

// @f4 0x14007ea90  shared/extradata/ContainerItemExtra.cpp:155
struct SEA90 { void* a; void* b; float c; };

bool ContainerItemExtra_Compare(SEA90* x, SEA90* y)
{
    if (!y) return true;
    if (x->a != y->a) return true;
    if (x->b != y->b) return true;
    if (x->c != y->c) return true;
    return false;
}

// @f4 0x14007eaf0  shared/extradata/ContainerItemExtra.cpp:192
namespace ns_ContainerItemExtra_IsDefault {
extern "C" float real_3f800000;
    struct ContainerItemExtra { void* p; char pad[8]; float f;
    bool IsDefault();
};

bool ContainerItemExtra::IsDefault()
{
    return p == 0 && f == real_3f800000;
}
}   // namespace ns_ContainerItemExtra_IsDefault

// @f4 0x14007eb10  shared/extradata/ContainerItemExtra.cpp:199

extern const float real_3f800000;

// True when the entry has no owner and its value equals the default.
bool ContainerItemExtra::IsEmpty() const
{
    return !pOwnerForm && fHealthMult == real_3f800000;
}

// @f4 0x14007ec90  shared/extradata/ContainerItemExtra.cpp:301
namespace ns_ContainerItemExtra_AddToExtraDataList {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

extern MemoryManager MemoryManager_Instance_cbuffer;     // cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;      // uiinitFence
void MemoryManager_UpdateInitState(MemoryManager* manager, unsigned int* state) throw();   // MemoryManager::UpdateInitState

class TESForm
{
public:
    char pad00[0x1a];
    uint8_t formType;       // 0x1a
};

class TESGlobal;
class TESBoundObject;

class TESHealthForm
{
public:
    static unsigned int GetFormHealth(const TESForm* apForm, const TBO_InstanceData* apInstanceData) throw();
};

class ExtraDataList
{
public:
    ~ExtraDataList() throw();

    void SetOwnership(TESForm* apOwner, bool abNoSet) throw();
    void SetGlobal(TESGlobal* apGlobal) throw();
    void SetRank(int aiRank) throw();
    void SetHealthPerc(float afHealth) throw();

    static void operator delete(void* p) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(p, false);
    }

    volatile long uiRefCount;   // 0x00 (BSIntrusiveRefCounted)
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw();
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

class ContainerItemExtra
{
public:
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, TESBoundObject* apBaseObject) const;

    TESForm* pOwnerForm;            // 0x00
    union
    {
        TESGlobal* pOwnerGlobal;    // 0x08
        int iOwnerRank;
        void* pUnion;
    };
    float fHealthMult;              // 0x10
};

// src: PC_PDB_2019 0x14007ec90
void ContainerItemExtra::AddToExtraDataList(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, TESBoundObject* apBaseObject) const
{
    ScopedMemoryContext memoryContext(0x5e);
    if (aspExtra.pPtr)
    {
        if (pOwnerForm)
        {
            aspExtra->SetOwnership(pOwnerForm, false);
            unsigned int uiOwnerType = pOwnerForm->formType;
            switch (uiOwnerType)
            {
            case 0x0e:
                if (iOwnerRank != -1)
                    aspExtra->SetRank(iOwnerRank);
                break;
            case 0x2d:
                if (pOwnerGlobal)
                    aspExtra->SetGlobal(pOwnerGlobal);
                break;
            }
        }
        if (apBaseObject && TESHealthForm::GetFormHealth((const TESForm*)apBaseObject, 0))
        {
            float fHealth = fHealthMult;
            bool bFull = fHealth > 1.0f ? fHealth - 1.0f < 0.0001f : 1.0f - fHealth < 0.0001f;
            if (!bFull)
                aspExtra->SetHealthPerc(fHealth);
        }
    }
}
}   // namespace ns_ContainerItemExtra_AddToExtraDataList

// @f4 0x14007ede0  shared/extradata/ContainerItemExtra.cpp:342
class TESGlobal;


template<class T> inline T Smaller(const T& a, const T& b) { return b < a ? b : a; }
template<class T> inline T Larger(const T& a, const T& b) { return b > a ? b : a; }

// src: PC_PDB_2019 0x14007ede0
void ContainerItemExtra::AdjustHealthPercent(float afHealthPerc)
{
    fHealthMult = Larger(Smaller(afHealthPerc, 2.0f), 0.0f);
}
