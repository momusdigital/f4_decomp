// Functions of shared/pathfinding/searches/PathingRequestFly in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include "TESFileContainer.h"
#include "BSPointerHandle.h"
#include "shared/BSPathingStreamRead.h"

// @f4 0x140792700  shared/pathfinding/searches/PathingRequestFly.cpp:92
namespace ns_PathingRequestFly_Write {
// src: RTTI (TESForm and TESIdleForm); modding community (TESForm layout)

class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019 0x14000ac90 (handle and smart pointer types)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
    uint32_t value;
};


// src: reasoned name (the handle resolver writes an owned reference)
template <class T>
struct ResolvedHandle
{
    T* pointer;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& handle,
    ResolvedHandle<TESObjectREFR>& resolved);

template <class T>
class NiPointer
{
public:
    explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle)
    {
        ResolvedHandle<T> resolved = { nullptr };
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, resolved);
        pointer = resolved.pointer;
    }

    ~NiPointer()
    {
        if (pointer)
            pointer->DecRefCount();
    }

    operator T*() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI (stream type); reasoned names (serialization methods)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual bool WriteFloat(float value) = 0;
    virtual void UnmappedSlot2() = 0;
    virtual void UnmappedSlot3() = 0;
    virtual void UnmappedSlot4() = 0;
    virtual void UnmappedSlot5() = 0;
    virtual void UnmappedSlot6() = 0;
    virtual void UnmappedSlot7() = 0;
    virtual void UnmappedSlot8() = 0;
    virtual void UnmappedSlot9() = 0;
    virtual bool WriteBool(bool value) = 0;
    virtual bool WriteNumericID(uint32_t formID) = 0;

    template <class FormPointer>
    void WriteForm(const FormPointer& form)
    {
        const bool hasForm = form != nullptr;
        WriteBool(hasForm);
        if (hasForm)
            WriteNumericID(form->iFormID);
    }
};


// src: PC_PDB_2019 0x140792700 (base type and extent)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    virtual void UnmappedSlot1() = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;

private:
    std::aligned_storage<0x140 - sizeof(void*), 8>::type requestState;
};

// src: PC_PDB_2019 0x140792700 (class layout)
class PathingRequestFly : public PathingRequest
{
public:
    virtual void Write(BSPathingStreamWrite& arStream) const;

private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    const TESIdleForm* pIdle;
    float fIdleTargetSpeed;
    float fHeightOffsetMin;
    float fHeightOffsetMax;
    bool bUseHeightOffset;
};

void PathingRequest_Write(const PathingRequest* request, BSPathingStreamWrite& stream);

// src: PC_PDB_2019 0x140792700
void PathingRequestFly::Write(BSPathingStreamWrite& arStream) const
{
    PathingRequest_Write(this, arStream);

    const NiPointer<TESObjectREFR> spref(hRef);

    arStream.WriteForm(spref);
    arStream.WriteForm(pIdle);

    arStream.WriteFloat(fIdleTargetSpeed);
    arStream.WriteBool(bUseHeightOffset);
    arStream.WriteFloat(fHeightOffsetMin);
    arStream.WriteFloat(fHeightOffsetMax);
}
}   // namespace ns_PathingRequestFly_Write
