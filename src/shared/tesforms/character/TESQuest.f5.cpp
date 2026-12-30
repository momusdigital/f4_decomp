// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1405e3a70  shared/tesforms/character/TESQuest.cpp:3560

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope;
// the looked-up pointer is kept as a member)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : m_sp(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (m_sp.m_pObject)
            m_sp.m_pObject->DecRefCount();
    }

    operator T*() const { return m_sp.m_pObject; }
    T* operator->() const { return m_sp.m_pObject; }

    NiPointer<T> m_sp;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (the closure of a lambda in Shared/TESForms/Character/TESQuest.cpp)
// src: reasoned name (the captured member: the reference both distances are measured to, held by reference)
struct lambda_f1dca0982ef383869c212adeb9bd1aea
{
    const NiPointer<TESObjectREFR>& rspTarget;

    int operator()(BSPointerHandle<TESObjectREFR>& ahRef1, BSPointerHandle<TESObjectREFR>& ahRef2) const;
};

// src: PC_PDB_2019 0x1405e3a70
// Orders two references by their distance to the captured reference: 0 when equally far, 1 when the first is
// farther, -1 when it is closer.
int lambda_f1dca0982ef383869c212adeb9bd1aea::operator()(BSPointerHandle<TESObjectREFR>& ahRef1,
    BSPointerHandle<TESObjectREFR>& ahRef2) const
{
    // Look both references up by their handles and measure how far each one is from the target, squared.
    // Q14: each lookup goes through an inline helper whose pointer is copied into a holder that keeps it as a
    // member; one smart pointer with a destructor filled directly reloads the pointers from the stack after every
    // call, and a holder derived from the pointer swaps the two saved registers that hold them.
    BSScopedHandleRef<TESObjectREFR> sptestref1(LookupRefByHandle(ahRef1));
    float fDist1 = sptestref1->GetDistanceSqFromReference(rspTarget, false, false, true);
    BSScopedHandleRef<TESObjectREFR> sptestref2(LookupRefByHandle(ahRef2));
    float fDist2 = sptestref2->GetDistanceSqFromReference(rspTarget, false, false, true);
    // Compare the two distances.
    if (fDist1 == fDist2)
        return 0;
    else if (fDist1 > fDist2)
        return 1;
    else
        return -1;
}
