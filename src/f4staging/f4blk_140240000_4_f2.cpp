// src/f4staging/f4blk_140240000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include <cmath>
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140244840
namespace f4m_140244840 {
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
    void Scale3(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        w = 0.0f;
    }
};

class NiMatrix3 {
    NiPoint4 m_pEntry[3];
public:
    bool Inverse(NiMatrix3& inv) const;
};

// src: PC_PDB_2019 0x140244840
bool NiMatrix3::Inverse(NiMatrix3& inv) const {
    inv.m_pEntry[0].x = m_pEntry[1].y * m_pEntry[2].z - m_pEntry[1].z * m_pEntry[2].y;
    inv.m_pEntry[0].y = m_pEntry[0].z * m_pEntry[2].y - m_pEntry[0].y * m_pEntry[2].z;
    inv.m_pEntry[0].z = m_pEntry[0].y * m_pEntry[1].z - m_pEntry[0].z * m_pEntry[1].y;
    inv.m_pEntry[1].x = m_pEntry[1].z * m_pEntry[2].x - m_pEntry[1].x * m_pEntry[2].z;
    inv.m_pEntry[1].y = m_pEntry[0].x * m_pEntry[2].z - m_pEntry[0].z * m_pEntry[2].x;
    inv.m_pEntry[1].z = m_pEntry[0].z * m_pEntry[1].x - m_pEntry[0].x * m_pEntry[1].z;
    inv.m_pEntry[2].x = m_pEntry[1].x * m_pEntry[2].y - m_pEntry[1].y * m_pEntry[2].x;
    inv.m_pEntry[2].y = m_pEntry[0].y * m_pEntry[2].x - m_pEntry[0].x * m_pEntry[2].y;
    inv.m_pEntry[2].z = m_pEntry[0].x * m_pEntry[1].y - m_pEntry[0].y * m_pEntry[1].x;
    float determinant = m_pEntry[0].x * inv.m_pEntry[0].x + m_pEntry[0].y * inv.m_pEntry[1].x + m_pEntry[0].z * inv.m_pEntry[2].x;
    if (fabsf(determinant) <= 1.0e-6f)
        return false;
    float scale = 1.0f / determinant;
    for (int row = 0; row < 3; ++row)
        inv.m_pEntry[row].Scale3(scale);
    return true;
}
}   // namespace f4m_140244840

// @f4 0x140244aa0
namespace f4m_140244aa0 {
class ActorValueInfo;
class BGSKeyword;
class TBO_InstanceData;

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase() throw();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const throw();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner() throw();
    virtual float GetActorValue(const ActorValueInfo &arInfo) const throw();
};

class TESObjectREFREventSinks {
public:
    virtual ~TESObjectREFREventSinks() throw();
    void *otherSinks[3];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public TESObjectREFREventSinks, public IKeywordFormBase, public ActorValueOwner {
public:
    bool IsSpline() const throw();
    BSExtraData *GetExtraData(unsigned char aType) const throw();
};

class ActorValue {
public:
    char avData[0x400];
    ActorValueInfo *workshopPowerConnection;
};
template <class T> class BSTSingletonImplicit {
public:
    static T &QInstance() throw();
};

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    bool AreDirectlyConnected(TESObjectREFR &arRefr0, TESObjectREFR &arRefr1) throw();
};
}

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) throw() : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject) throw()
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) throw() : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


extern BGSKeyword *DAT_1458df8e0;
extern ObjectRefHandle DAT_1458df96c;
extern ObjectRefHandle DAT_1458dfdb8;
extern ObjectRefHandle DAT_1458dfdbc;

namespace Workshop {
class FindCurrentPowerGenerator {
public:
    bool IsValid(TESObjectREFR &arRefr) const;
};

// src: PC_PDB_2019 0x140244aa0
bool FindCurrentPowerGenerator::IsValid(TESObjectREFR &arRefr) const {
    const ActorValueInfo *pinfo = BSTSingletonImplicit<ActorValue>::QInstance().workshopPowerConnection;
    bool bValid = arRefr.GetActorValue(*pinfo) != 0.0f || arRefr.HasKeyword(DAT_1458df8e0, 0);
    NiPointer<TESObjectREFR> spplacementItem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458df96c, spplacementItem);
    if (bValid && spplacementItem && spplacementItem->IsSpline()) {
        NiPointer<TESObjectREFR> spotherEnd;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdb8, spotherEnd);
        if (spotherEnd && spotherEnd != &arRefr) {
            NiPointer<TESObjectREFR> spworkshop;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(DAT_1458dfdbc, spworkshop);
            if (spworkshop) {
                ExtraData *pextra = static_cast<ExtraData *>(spworkshop->GetExtraData(0xbf));
                if (pextra && pextra->AreDirectlyConnected(arRefr, *spotherEnd))
                    bValid = false;
            }
        }
    }
    return bValid;
}
}
}   // namespace f4m_140244aa0
