#define NIREFOBJECTDECREF_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "TESObjectREFR.h"
#include "BSIntrusiveRefCounted.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "types/NiNode.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSMaterialSwap.h"
#include "shared/BSTDataBuffer.h"
#include "shared/BSDataBufferHeapAllocator.h"

class TESBoundObject;
class ExtraDataList;
class BGSObjectInstanceExtra;

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // src: PC_PDB_2019 TESObjectREFR::pPlayerRefr

namespace BSModelDB
{
class HandleListHead;

struct DBTraits
{
    struct ArgsType;
};
}



// Instance-data smart pointer over the intrusive reference count at 0x8.
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObject)
    {
        if (apObject && apObject->DecRef() == 0)
            delete apObject;
    }
};

template <class T, template <class> class TTraits>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { TTraits<T>::Release(pPtr); }

    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

// A non-owning handle to instance data: assignments copy the pointer itself.
// src: reasoned name for the non-owning instance-data selection.
struct InstanceDataHolder
{
    InstanceDataHolder(TBO_InstanceData const* apPtr) : pPtr(apPtr) {}
    InstanceDataHolder& operator=(TBO_InstanceData const* apPtr)
    {
        pPtr = apPtr;
        return *this;
    }
    operator TBO_InstanceData const*() const { return pPtr; }

    TBO_InstanceData const* pPtr;
};

// src: PC_PDB_2019 0x14008a430
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const throw();   // Q14: This call does not unwind the local instance-data owner.
};

// src: PC_PDB_2019 0x140324450
class TESBoundObject
{
public:
    void ApplyMods(BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>& arInstanceData,
                   const BGSObjectInstanceExtra* apExtra) const throw();   // Q14: This call does not unwind the local instance-data owner.
};

namespace BSTextureDB
{
class QueuedHandles;
}

// src: PC_PDB_2019 0x140053080
class BGSModelMaterialSwap
{
public:
    static void SwapMaterials(NiAVObject* apObject, const BGSModelMaterialSwap* apModelSwap,
                              const BGSMaterialSwap* apMaterialSwap, const TBO_InstanceData* apInstanceData,
                              BSTextureDB::QueuedHandles* apQueuedHandles) throw();   // Q14: This call does not unwind the local instance-data owner.
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(const BGSObjectInstanceExtra* apExtra, const void* apFunctor);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32(const BGSObjectInstanceExtra* apExtra, const void* apFunctor);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(const BGSObjectInstanceExtra* apExtra, const void* apFunctor) throw();   // Q14: This call does not unwind the local instance-data owner.


class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int LoadAndAttach3D(NiNode* apParent, BSModelDB::DBTraits::ArgsType const& arArgs,
                                 TESObjectREFR* apOwnerRef, BSModelDB::HandleListHead* apHandleList,
                                 bool abFirstPerson, TBO_InstanceData const* apOverrideInstanceData,
                                 bool aForceHiResLOD) const;   // src: PC_PDB_2019 0x14003bc90

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;        // 0x18
    unsigned short usItemIndex; // 0x20
};

namespace BGSMod
{
namespace Attachment
{
// The stack of loaded objects a model load fills; it owns one reference per entry.
// src: PC_PDB_2019 LoadData and the retained LoadDataT constructor
class LoadData
{
public:
    LoadData(NiNode* apParent, BSModelDB::DBTraits::ArgsType const* apArgs,
             TESObjectREFR* apOwner, BSModelDB::HandleListHead* apHandleList)
        : pArgs(apArgs)
    {
        for (unsigned int index = 0; index < sizeof(pStackA) / sizeof(*pStackA); ++index)
            pStackA[index] = 0;
        pHandleList = apHandleList;
        pOwner = apOwner;
        pParent = apParent;
        apParent->IncRefCount();
        uiStackCount = 0;
        uiIterator = 0;
    }

    void ReleaseModels()
    {
        if (pParent)
            pParent->DecRefCount();
        NiAVObject** end = pStackA + sizeof(pStackA) / sizeof(*pStackA);
        int remaining = sizeof(pStackA) / sizeof(*pStackA) - 1;
        do
        {
            NiAVObject* object = *--end;
            if (object)
                object->DecRefCount();
        }
        while (--remaining >= 0);
    }

    BSModelDB::DBTraits::ArgsType const* pArgs;   // 0x0
    NiAVObject* pStackA[100];          // 0x8
    BSModelDB::HandleListHead* pHandleList;       // 0x328
    TESObjectREFR* pOwner;                        // 0x330
    NiNode* pParent;                   // 0x338
    unsigned int uiStackCount;                    // 0x340
    unsigned int uiIterator;                      // 0x344
};
}
}

// src: PC_PDB_2019 0x14003bc90
unsigned int BGSObjectInstanceExtra::LoadAndAttach3D(NiNode* apParent, BSModelDB::DBTraits::ArgsType const& arArgs,
                                                     TESObjectREFR* apOwnerRef, BSModelDB::HandleListHead* apHandleList,
                                                     bool abFirstPerson, TBO_InstanceData const* apOverrideInstanceData,
                                                     bool aForceHiResLOD) const
{
    // src: reasoned names for the attachment counters and material application.
    // Q14: Keep the material operation with the attachment state.
    struct ApplyInstanceMaterials
    {
        void operator()(NiAVObject* object, const TBO_InstanceData* instanceData) const
        {
            BGSModelMaterialSwap::SwapMaterials(object, nullptr, nullptr, instanceData, nullptr);
        }
    };

    struct AttachmentState
    {
        int modCount;
        unsigned int attached;
        ApplyInstanceMaterials applyMaterials;
    };
    AttachmentState state;
    state.attached = 0;

    struct ModCountCapture
    {
        int* pModCount;
    };
    struct ModCountFunctor
    {
        ModCountCapture* pCapture;
    };
    struct AttachCapture
    {
        BGSMod::Attachment::LoadData* pLoadData;
        bool* pHiResLOD;
        bool* pFirstPerson;
    };
    struct AttachFunctor
    {
        AttachCapture* pCapture;
    };
    struct AttachedCapture
    {
        unsigned int* pAttached;
        BGSMod::Attachment::LoadData* pLoadData;
    };
    struct AttachedFunctor
    {
        AttachedCapture* pCapture;
    };
    // Q14: Keep the three callback records together for the out-of-line visitors.
    struct LoadFunctors
    {
        ModCountCapture modCountCapture;
        AttachedFunctor attachedFunctor;
        AttachFunctor attachFunctor;
        ModCountFunctor modCountFunctor;
        AttachedCapture attachedCapture;
        AttachCapture attachCapture;
    };
    LoadFunctors functors;

    if (apParent != nullptr)
    {
        BGSMod::Attachment::LoadData loadData(apParent, &arArgs, apOwnerRef, apHandleList);

        state.modCount = 0;
        functors.modCountCapture.pModCount = &state.modCount;
        functors.modCountFunctor.pCapture = &functors.modCountCapture;
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_43a69a45(this, &functors.modCountFunctor);

        if (state.modCount != 0)
        {
            bool bhiResLOD = aForceHiResLOD;
            if (apOwnerRef != nullptr)
                bhiResLOD = (apOwnerRef == TESObjectREFR_pPlayerRefr) | aForceHiResLOD;

            functors.attachCapture.pLoadData = &loadData;
            functors.attachCapture.pHiResLOD = &bhiResLOD;
            functors.attachCapture.pFirstPerson = &abFirstPerson;
            functors.attachFunctor.pCapture = &functors.attachCapture;
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_16ba4b32(this, &functors.attachFunctor);
        }

        {
            InstanceDataHolder pinstancedata(apOverrideInstanceData);
            InstanceDataHolder& spinstanceDataRef = pinstancedata;   // Q14: Assign through the selection reference.
            BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spinstanceData;
            if (pinstancedata == nullptr && apOwnerRef != nullptr)
            {
                spinstanceDataRef = apOwnerRef->spExtraList.pPtr->GetInstanceData();
                if (pinstancedata == nullptr)
                {
                    TESBoundObject* pBoundObject = apOwnerRef->data.pObjectReference;
                    if (pBoundObject != nullptr && (pValues != nullptr || usItemIndex != 0xFFFF))
                        pBoundObject->ApplyMods(spinstanceData, this);
                    spinstanceDataRef = spinstanceData;
                }
            }

            if (pinstancedata != nullptr)
            {
                state.applyMaterials(apParent, pinstancedata);
                if (loadData.uiStackCount != 0)
                {
                    unsigned int index = loadData.uiStackCount - 1;
                    if (index != 0)
                    {
                        do
                        {
                            --index;
                            state.applyMaterials(loadData.pStackA[index], pinstancedata);
                        }
                        while (index != 0);
                    }

                    unsigned int forwardIndex = 0;
                    if (loadData.uiStackCount != 0)
                    {
                        do
                        {
                            state.applyMaterials(loadData.pStackA[forwardIndex], pinstancedata);
                            ++forwardIndex;
                        }
                        while (forwardIndex < loadData.uiStackCount);
                    }
                }
            }

            functors.attachedCapture.pAttached = &state.attached;
            functors.attachedCapture.pLoadData = &loadData;
            functors.attachedFunctor.pCapture = &functors.attachedCapture;
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_cf4c8134(this, &functors.attachedFunctor);
        }
        loadData.ReleaseModels();
    }

    return state.attached;
}
