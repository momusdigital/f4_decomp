// Functions of gamebryo/corelibs/nianimation/NiControllerSequence in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <float.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <new>
#include <string.h>
#include <stddef.h>
#include "NiObject.h"
#include "NiAVObject.h"
#include "BSFixedString.h"
#include "shared/NiBinaryStream.h"
#include "shared/BSStreamHeader.h"
#include "NiPointer.h"
#include "NiObjectNET.h"
#include "types/BSAnimNote.h"
#include "types/NiObjectGroup.h"
#include "types/NiTextKeyExtraData.h"
#include "types/NiControllerManager.h"
#include "types/NiStringPalette.h"
#include "types/NiInterpolator.h"
#include "types/NiBlendInterpolator.h"

// @f4 0x141c121f0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:2492
namespace ns_NiControllerSequence_LoadBinary {
class BSFixedString {
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();

    void* pData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject) {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    T* m_pObject;
};


class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual void Unk01();
    virtual void Seek();
    virtual void GetPosition();
    virtual void GetBufferInfo();
    virtual unsigned __int64 DoRead(void* pvBuffer, unsigned int uiBytes);

    void BinaryRead(void* pvBuffer, unsigned int uiBytes) { m_uiAbsoluteCurrentPos += DoRead(pvBuffer, uiBytes); }

    unsigned __int64 m_uiAbsoluteCurrentPos;
};

class BSStreamHeader {
public:
    unsigned int m_uiVersion;
    char m_acAuthor[64];
    char m_acProcessScript[64];
    char m_acExportScript[64];
    char m_acMaxFilePath[260];
};

class NiObjectGroup;
class NiSearchPath;

// stand-in for BSTSmallArray<NiObjectGroup*, 4>
class NiObjectGroupSmallArray {
public:
    unsigned int m_uiCapacityAndLocal;
    NiObjectGroup* m_apLocal[4];
    unsigned int m_uiSize;
};

template <class T>
class NiTLargeArray {
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream {
public:
    virtual ~NiStream();

    void LoadFixedString(BSFixedString& kString);
    void ReadLinkID();
    NiBinaryStream& Istr() { return *m_pkIstr; }

    BSStreamHeader m_BSStreamHeader;
    NiObjectGroupSmallArray m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeArray<NiPointer<NiObject> > m_kObjects;
    NiTLargeArray<unsigned int> m_kObjectSizes;
    NiTLargeArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
};

template <class T>
inline void NiStreamLoadBinary(NiStream& kStream, T& kValue)
{
    kStream.Istr().BinaryRead(&kValue, sizeof(T));
}

class NiInterpolator : public NiObject {
};
class NiInterpController : public NiObject {
};
class NiTextKeyExtraData : public NiObject {
};
class NiStringPalette : public NiObject {
};
class NiControllerManager;

void NiObject_LoadBinary(NiObject* pkThis, NiStream& kStream);

// Q14: NiBlendInterpolator::INVALID_INDEX has no name in the symbol map
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}
        void LoadBinary(NiStream& kStream);

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        IDTag();   // the game calls the closure that gives all five strings their default
        void LoadBinary(NiStream& kStream)
        {
            kStream.LoadFixedString(m_kAVObjectName);
            kStream.LoadFixedString(m_kPropertyType);
            kStream.LoadFixedString(m_kCtlrType);
            kStream.LoadFixedString(m_kCtlrID);
            kStream.LoadFixedString(m_kInterpolatorID);
        }

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    virtual void LoadBinary(NiStream& kStream);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    int m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiPointer<NiStringPalette> m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    NiPointer<BSAnimNote>* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c121f0
void NiControllerSequence::LoadBinary(NiStream& kStream)
{
    NiObject_LoadBinary(this, kStream);
    kStream.LoadFixedString(m_kName);
    NiStreamLoadBinary(kStream, m_uiArraySize);
    NiStreamLoadBinary(kStream, m_uiArrayGrowBy);
    m_pkInterpArray = new InterpArrayItem[m_uiArraySize];
    m_pkIDTagArray = new IDTag[m_uiArraySize];
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        m_pkInterpArray[ui].LoadBinary(kStream);
        m_pkIDTagArray[ui].LoadBinary(kStream);
    }
    NiStreamLoadBinary(kStream, m_fSeqWeight);
    kStream.ReadLinkID();
    NiStreamLoadBinary(kStream, m_eCycleType);
    NiStreamLoadBinary(kStream, m_fFrequency);
    NiStreamLoadBinary(kStream, m_fBeginKeyTime);
    NiStreamLoadBinary(kStream, m_fEndKeyTime);
    kStream.ReadLinkID();
    kStream.LoadFixedString(m_kAccumRootName);
    m_spDeprecatedStringPalette = 0;
    if (kStream.m_BSStreamHeader.m_uiVersion >= 22 && kStream.m_BSStreamHeader.m_uiVersion <= 28)
        kStream.ReadLinkID();
    if (kStream.m_BSStreamHeader.m_uiVersion > 28) {
        NiStreamLoadBinary(kStream, usNumNotes);
        if (usNumNotes)
            spAnimNotesA = new NiPointer<BSAnimNote>[usNumNotes];
        for (unsigned short us = 0; us < usNumNotes; us++)
            kStream.ReadLinkID();
    }
}
}   // namespace ns_NiControllerSequence_LoadBinary

// @f4 0x141c132b0  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:167
namespace ns_NiControllerSequence_CreateSequenceFromFile_NiStream {
class NiRTTI
{
public:
    const char* m_pcName;
    NiRTTI* m_pkParent;
    unsigned int m_uiVersion;
    unsigned int m_uiPad;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkThisRTTI = GetRTTI();
        while (pkThisRTTI)
        {
            if (pkThisRTTI == pkRTTI)
                return true;
            pkThisRTTI = pkThisRTTI->m_pkParent;
        }
        return false;
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer(T* pObject) : m_pObject(pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        T* pOld = m_pObject;
        T* pNew = rhs.m_pObject;
        if (pOld != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class NiControllerSequence;

template<class T>
class NiTLargeObjectArray
{
public:
    virtual ~NiTLargeObjectArray();
    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

class NiStream
{
public:
    const NiTLargeObjectArray<NiPointer<NiObject> >& GetTopObjects() const
    {
        // m_kTopObjects is at 0x358 in the PC layout; NiStream has no shared header yet.
        return *reinterpret_cast<const NiTLargeObjectArray<NiPointer<NiObject> >*>(
            this + 0x358);
    }
};
extern NiRTTI NiControllerSequence_ms_RTTI;

class NiControllerSequence : public NiObject
{
public:
    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
        NiPointer<NiControllerSequence>& aspControllerSequence);
};

// src: PC_PDB_2019 0x141c132b0
void NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream,
    unsigned int uiIndex, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    if (uiIndex >= kStream.GetTopObjects().m_uiSize)
    {
        aspControllerSequence = 0;
        return;
    }

    NiObject* pkObject = kStream.GetTopObjects().m_pBase[uiIndex].m_pObject;
    NiControllerSequence* pkSequence;
    if (!pkObject)
        pkSequence = 0;
    else
    {
        bool bIsSequence = pkObject->IsKindOf(&NiControllerSequence_ms_RTTI);
        pkSequence = bIsSequence ? static_cast<NiControllerSequence*>(pkObject) : 0;
    }
    aspControllerSequence = NiPointer<NiControllerSequence>(pkSequence);
}
}   // namespace ns_NiControllerSequence_CreateSequenceFromFile_NiStream

// @f4 0x141c13420  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:194
namespace ns_NiControllerSequence_CreateAllSequencesFromFile_NiStream {
class NiSearchPath;

class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 BSTSmallArrayHeapAllocator<32> (size 40, ExtendedBuffer)
template<> class BSTSmallArrayHeapAllocator<32>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x28];
};

// src: PC_PDB_2019 BSTSmallArray<NiObjectGroup *,4> (size 48)
template<class T0, int V1> class BSTSmallArray;
template<> class BSTSmallArray<NiObjectGroup *,4> : public BSTArray<NiObjectGroup *,BSTSmallArrayHeapAllocator<32> >
{
};

// src: PC_PDB_2019 NiObject (base NiRefObject)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: PC_PDB_2019 NiPointer<T> (size 8, m_pObject)
template<class T> class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer<T>& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            m_pObject = pObject;
            if (pObject)
                pObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    NiPointer<T>& operator=(const NiPointer<T>& ptr)
    {
        if (m_pObject != ptr.m_pObject)
        {
            if (ptr.m_pObject)
                ptr.m_pObject->IncRefCount();
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = ptr.m_pObject;
        }
        return *this;
    }
    bool operator==(const NiPointer<T>& ptr) const { return m_pObject == ptr.m_pObject; }
    bool operator!=(const NiPointer<T>& ptr) const { return m_pObject != ptr.m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template<class T> class NiTNewInterface;
template<class T> class NiTMallocInterface;

// src: PC_PDB_2019 NiTArray<T,TAlloc> (size 24, vtable)
template<class T, class TAlloc> class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int uiMaxSize);
    void SetAt(unsigned int uiIndex, const T& element);

    void RemoveAll()
    {
        for (unsigned short i = 0; i < m_usSize; i++)
            m_pBase[i] = 0;
        m_usSize = 0;
        m_usESize = 0;
    }

    unsigned int Add(const T& element)
    {
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(uiIndex + m_usGrowBy);
        SetAt(uiIndex, element);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template<class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PC_PDB_2019 NiTLargeArray<T,TAlloc> (size 32, vtable)
template<class T, class TAlloc> class NiTLargeArray
{
public:
    virtual ~NiTLargeArray();

    T* m_pBase;
    unsigned int m_uiMaxSize;
    unsigned int m_uiSize;
    unsigned int m_uiESize;
    unsigned int m_uiGrowBy;
};

template<class T> class NiTLargeObjectArray : public NiTLargeArray<T, NiTNewInterface<T> >
{
};

template<class T> class NiTLargePrimitiveArray : public NiTLargeArray<T, NiTMallocInterface<T> >
{
};


// src: PC_PDB_2019 NiStream (size up to m_pkOstr, vtable)
class NiStream
{
public:
    virtual ~NiStream();

    unsigned int GetObjectCount() const { return m_kTopObjects.m_uiSize; }
    NiObject* GetObjectAt(unsigned int uiIndex) const;

    BSStreamHeader m_BSStreamHeader;
    BSTSmallArray<NiObjectGroup *,4> m_kGroups;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    NiSearchPath* m_pkSearchPath;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kObjects;
    NiTLargePrimitiveArray<unsigned int> m_kObjectSizes;
    NiTLargeObjectArray<NiPointer<NiObject> > m_kTopObjects;
    NiTLargeObjectArray<BSFixedString> m_kFixedStrings;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};

// src: PC_PDB_2019 NiControllerSequence (base NiObject)
class NiControllerSequence : public NiObject
{
public:
    static const NiRTTI ms_RTTI;

    static void CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
        NiPointer<NiControllerSequence>& spSequence);
    static bool CreateAllSequencesFromFile(const NiStream& kStream,
        NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences);
};

template<class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int uiIndex, const T& element)
{
    static const T kNull(0);
    if (uiIndex >= m_usSize)
    {
        m_usSize = static_cast<unsigned short>(uiIndex + 1);
        if (element != kNull)
            m_usESize++;
    }
    else
    {
        if (element != kNull)
        {
            if (m_pBase[uiIndex] == kNull)
                m_usESize++;
        }
        else if (m_pBase[uiIndex] != kNull)
        {
            m_usESize--;
        }
    }
    m_pBase[uiIndex] = element;
}

// Companion static member in NiControllerSequence.cpp (0x141c132b0)
void NiControllerSequence::CreateSequenceFromFile(const NiStream& kStream, unsigned int uiIndex,
    NiPointer<NiControllerSequence>& spSequence)
{
    static const NiPointer<NiControllerSequence> kNull(0);
    if (uiIndex >= kStream.GetObjectCount())
    {
        spSequence = kNull;
        return;
    }
    NiObject* pkObject = kStream.GetObjectAt(uiIndex);
    if (!pkObject)
    {
        spSequence = kNull;
        return;
    }
    for (const NiRTTI* pkRTTI = pkObject->GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI)
    {
        if (pkRTTI == &NiControllerSequence::ms_RTTI)
        {
            spSequence = static_cast<NiControllerSequence*>(pkObject);
            return;
        }
    }
    spSequence = kNull;
}

// src: PC_PDB_2019 0x141c13420
bool NiControllerSequence::CreateAllSequencesFromFile(const NiStream& kStream,
    NiTObjectArray<NiPointer<NiControllerSequence> >& kSequences)
{
    kSequences.RemoveAll();
    for (unsigned int ui = 0; ui < kStream.GetObjectCount(); ui++)
    {
        NiPointer<NiControllerSequence> spSequence;
        CreateSequenceFromFile(kStream, ui, spSequence);
        if (spSequence)
            kSequences.Add(spSequence);
    }
    return true;
}
}   // namespace ns_NiControllerSequence_CreateAllSequencesFromFile_NiStream

// @f4 0x141c13520  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:212
namespace ns_NiControllerSequence_ConvertOldSequence {
class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    static const BSFixedString& QEmptyString();

    void* pData;
};

// The function-local static of QEmptyString ("empty", its guard and its atexit destructor) at the game's addresses.
extern BSFixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char str_empty[];
void atexit_BSFixedString_QEmptyString_empty();

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


class NiObject : public NiRefObject {
public:
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pMem) { MemoryManager::Instance().Deallocate(pMem, false); }
};



class NiTimeController : public NiObject {
public:
    enum CycleType { LOOP, REVERSE, CLAMP, MAX_CYCLE_TYPES };
    CycleType GetCycleType() const { return static_cast<CycleType>((m_uFlags >> 1) & 3); }
    float GetFrequency() const { return m_fFrequency; }
    float GetBeginKeyTime() const { return m_fLoKeyTime; }
    float GetEndKeyTime() const { return m_fHiKeyTime; }

    unsigned short m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

class NiTransformController : public NiTimeController {
};

template <class T>
class NiTArray {
public:
    virtual ~NiTArray();
    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

class NiSequence : public NiObject {
public:
    const char* GetName() const { return m_pcName; }
    unsigned int GetNumControllers() const { return m_kObjectName.GetSize(); }
    const char* GetObjectName(unsigned int uiIndex) const { return m_kObjectName.GetAt(uiIndex); }
    NiTimeController* GetController(unsigned int uiIndex) const { return m_kCtrl.GetAt(uiIndex); }
    NiTextKeyExtraData* GetTextKeys() const { return m_spTextKeys; }

    char* m_pcName;
    NiTArray<char*> m_kObjectName;
    NiTArray<NiPointer<NiTransformController> > m_kCtrl;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    unsigned int m_uiTextKeyReference;
};


class NiControllerSequence : public NiObject {
public:
    NiControllerSequence(const BSFixedString& kName, unsigned int uiArraySize, unsigned int uiArrayGrowBy);
    bool AddNameControllerPair(const char* pcName, NiTimeController* pkCtlr);
    void SetTextKeys(NiTextKeyExtraData* pkKeys) { m_spTextKeys = pkKeys; }
    bool SetCycleType(NiTimeController::CycleType eCycleType)
    {
        if (eCycleType == NiTimeController::CLAMP || eCycleType == NiTimeController::LOOP) {
            m_eCycleType = eCycleType;
            return true;
        }
        return false;
    }
    void SetAccumRootName(const BSFixedString& kAccumRootName) { m_kAccumRootName = kAccumRootName; }
    static void ConvertOldSequence(NiSequence* pkOldSequence, NiPointer<NiControllerSequence>& aspControllerSequence);

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    void* m_pkInterpArray;
    void* m_pkIDTagArray;
    float m_fSeqWeight;
    NiPointer<NiTextKeyExtraData> m_spTextKeys;
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
    NiControllerManager* m_pkOwner;
    int m_eState;
    float m_fOffset;
    float m_fStartTime;
    float m_fEndTime;
    float m_fDestFrame;
    NiControllerSequence* m_pkPartnerSequence;
    BSFixedString m_kAccumRootName;
    NiAVObject* m_pkAccumRoot;
    NiStringPalette* m_spDeprecatedStringPalette;
    short ssCurAnimNIdx;
    void* spAnimNotesA;
    unsigned short usNumNotes;
    bool bRemovableObjects;
};

// src: PC_PDB_2019 0x141c13520
void NiControllerSequence::ConvertOldSequence(NiSequence* pkOldSequence, NiPointer<NiControllerSequence>& aspControllerSequence)
{
    NiPointer<NiControllerSequence> spNewSequence = new NiControllerSequence(BSFixedString(pkOldSequence->GetName()),
        pkOldSequence->GetNumControllers(), pkOldSequence->GetNumControllers());
    bool bFirstController = true;
    for (unsigned int ui = 0; ui < pkOldSequence->GetNumControllers(); ui++) {
        const char* pcName = pkOldSequence->GetObjectName(ui);
        NiTimeController* pkCtlr = pkOldSequence->GetController(ui);
        if (pcName && pkCtlr) {
            if (bFirstController) {
                NiTimeController::CycleType eCycleType = pkCtlr->GetCycleType();
                if (eCycleType != NiTimeController::CLAMP && eCycleType != NiTimeController::LOOP)
                    eCycleType = NiTimeController::LOOP;
                spNewSequence->SetCycleType(eCycleType);
                spNewSequence->m_fFrequency = pkCtlr->GetFrequency();
                spNewSequence->m_fBeginKeyTime = pkCtlr->GetBeginKeyTime();
                spNewSequence->m_fEndKeyTime = pkCtlr->GetEndKeyTime();
                bFirstController = false;
            }
            spNewSequence->AddNameControllerPair(pcName, pkCtlr);
        }
    }
    spNewSequence->SetTextKeys(pkOldSequence->GetTextKeys());
    spNewSequence->SetAccumRootName(BSFixedString::QEmptyString());
    aspControllerSequence = spNewSequence;
}
}   // namespace ns_NiControllerSequence_ConvertOldSequence

// @f4 0x141c17790  gamebryo/corelibs/nianimation/NiControllerSequence.cpp:1703
namespace ns_NiControllerSequence_ConvertOldNameControllerPair {
class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    BSFixedString& operator=(BSFixedString&& arOther);
    static const BSFixedString& QEmptyString();

    void* pData;
};

// QEmptyString's function-local static: the object, its guard and its atexit thunk
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
void __cdecl atexit_BSFixedString_QEmptyString_empty();

inline const BSFixedString& BSFixedString::QEmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        ::new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}


inline int NiStrcpy(char* pcDest, size_t stDestSize, const char* pcSrc)
{
    return strcpy_s(pcDest, stDestSize, pcSrc);
}

class NiRTTI {
public:
    const char* GetName() const { return m_pcName; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual void v03();
    virtual void v04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
};


class NiTimeController : public NiObject {
public:
    virtual void Start();
    virtual void Stop();
    virtual void Update();
    virtual void SetTarget();
    virtual void IsTransformController();
    virtual void IsVertexController();
    virtual void ComputeScaledTime();
    virtual void OnPreDisplay();
};

class NiInterpController : public NiTimeController {
public:
    virtual void IsStreamable();
    virtual void TargetIsRequiredType();
    virtual unsigned short GetInterpolatorCount() const;
    virtual const char* GetInterpolatorID(unsigned short usIndex);
    virtual void GetInterpolatorIndex();
    virtual void GetInterpolatorIndexFx();
    virtual NiInterpolator* GetInterpolator(unsigned short usIndex) const;
    virtual void SetInterpolator();
    virtual void ResetTimeExtrema();
    virtual const char* GetCtlrID();
};

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        NiPointer<NiInterpolator> m_spInterpolator;
        NiPointer<NiInterpController> m_spInterpCtlr;
        NiBlendInterpolator* m_pkBlendInterp;
        unsigned char m_ucBlendIdx;
        unsigned char m_ucPriority;
    };

    class IDTag {
    public:
        IDTag(const BSFixedString& kAVObjectName = BSFixedString::QEmptyString(),
            const BSFixedString& kPropertyType = BSFixedString::QEmptyString(),
            const BSFixedString& kCtlrType = BSFixedString::QEmptyString(),
            const BSFixedString& kCtlrID = BSFixedString::QEmptyString(),
            const BSFixedString& kInterpolatorID = BSFixedString::QEmptyString())
        {
            ClearValues();
            SetAVObjectName(kAVObjectName);
            SetPropertyType(kPropertyType);
            SetCtlrType(kCtlrType);
            SetCtlrID(kCtlrID);
            SetInterpolatorID(kInterpolatorID);
        }
        void ClearValues()
        {
            m_kAVObjectName = BSFixedString(0);
            m_kPropertyType = BSFixedString(0);
            m_kCtlrType = BSFixedString(0);
            m_kCtlrID = BSFixedString(0);
            m_kInterpolatorID = BSFixedString(0);
        }
        void SetAVObjectName(const BSFixedString& kAVObjectName) { m_kAVObjectName = kAVObjectName; }
        void SetPropertyType(const BSFixedString& kPropertyType) { m_kPropertyType = kPropertyType; }
        void SetCtlrType(const BSFixedString& kCtlrType) { m_kCtlrType = kCtlrType; }
        void SetCtlrID(const BSFixedString& kCtlrID) { m_kCtlrID = kCtlrID; }
        void SetInterpolatorID(const BSFixedString& kInterpolatorID) { m_kInterpolatorID = kInterpolatorID; }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    unsigned int AddInterpolator(NiInterpolator* pkInterpolator, const IDTag& kIDTag, unsigned char ucPriority);

protected:
    bool ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController);

public:
    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
};

// src: PC_PDB_2019 0x141c17790
bool NiControllerSequence::ConvertOldNameControllerPair(const char* pcObjectName, NiInterpController* pkController)
{
    char acTargetType[260];
    char acTargetName[260];
    char acObjectName[260];
    NiStrcpy(acObjectName, 260, pcObjectName);
    acTargetType[0] = 0;
    acTargetName[0] = 0;
    char* pcPtr = strchr(acObjectName, '\n');
    if (pcPtr) {
        NiStrcpy(acTargetType, 260, pcPtr + 1);
        *pcPtr = 0;
        pcPtr = strchr(acTargetType, '\n');
        NiStrcpy(acTargetName, 260, pcPtr + 1);
        *pcPtr = 0;
    }
    for (unsigned short us = 0; us < pkController->GetInterpolatorCount(); us++) {
        IDTag kIDTag;
        kIDTag.SetAVObjectName(BSFixedString(acObjectName));
        if (strcmp(acTargetType, "PROP") == 0)
            kIDTag.SetPropertyType(BSFixedString(acTargetName));
        kIDTag.SetCtlrType(BSFixedString(pkController->GetRTTI()->GetName()));
        kIDTag.SetCtlrID(BSFixedString(pkController->GetCtlrID()));
        kIDTag.SetInterpolatorID(BSFixedString(pkController->GetInterpolatorID(us)));
        unsigned int uiIndex = AddInterpolator(pkController->GetInterpolator(us), kIDTag, 0xff);
        if (uiIndex == 0xffffffff)
            return false;
        m_pkInterpArray[uiIndex].m_spInterpCtlr = pkController;
    }
    return true;
}
}   // namespace ns_NiControllerSequence_ConvertOldNameControllerPair
