#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "types/NiInterpolator.h"
#include "types/NiInterpController.h"
#include "types/NiBlendInterpolator.h"

void* NiMalloc(size_t stSizeInBytes);
void NiFree(void* pvMem);

class BSFixedString {
public:
    BSFixedString(const char* pcString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& kString);

    void* pData;
};
bool operator==(const BSFixedString& kLHS, const char* pcRHS);


template <class T>
class NiTPrimitiveSet {
public:
    NiTPrimitiveSet(unsigned int uiInitialSize = 1)
    {
        if (uiInitialSize > 0)
            m_pBase = static_cast<T*>(NiMalloc(sizeof(T) * uiInitialSize));
        else
            m_pBase = 0;
        m_uiUsed = 0;
        m_uiAlloced = uiInitialSize;
    }
    ~NiTPrimitiveSet() { NiFree(m_pBase); }

    unsigned int GetSize() const { return m_uiUsed; }
    unsigned int Add(const T& element)
    {
        if (m_uiUsed == m_uiAlloced)
            Realloc(m_uiAlloced > 0 ? (2 * m_uiAlloced) : 1);
        m_pBase[m_uiUsed++] = element;
        return m_uiUsed - 1;
    }
    int Find(const T& element) const
    {
        unsigned int i;
        for (i = 0; i < m_uiUsed; i++) {
            if (m_pBase[i] == element)
                return i;
        }
        return -1;
    }
    void Realloc(unsigned int uiNewSize)
    {
        if (uiNewSize != m_uiAlloced) {
            T* pNewBase;
            unsigned int ui;
            if (uiNewSize > 0) {
                pNewBase = static_cast<T*>(NiMalloc(sizeof(T) * uiNewSize));
                for (ui = 0; ui < m_uiUsed; ui++)
                    pNewBase[ui] = m_pBase[ui];
            } else {
                pNewBase = 0;
            }
            NiFree(m_pBase);
            m_pBase = pNewBase;
            m_uiAlloced = uiNewSize;
        }
    }

    T* m_pBase;
    unsigned int m_uiAlloced;
    unsigned int m_uiUsed;
};


// Q14: NiBlendInterpolator::INVALID_INDEX has no name in the symbol map
extern const unsigned char NiBlendInterpolator_INVALID_INDEX;

class NiControllerSequence : public NiObject {
public:
    class InterpArrayItem {
    public:
        InterpArrayItem() : m_pkBlendInterp(0), m_ucBlendIdx(NiBlendInterpolator_INVALID_INDEX), m_ucPriority(0xff) {}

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

        static void* operator new[](size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
        static void operator delete[](void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

        BSFixedString m_kAVObjectName;
        BSFixedString m_kPropertyType;
        BSFixedString m_kCtlrType;
        BSFixedString m_kCtlrID;
        BSFixedString m_kInterpolatorID;
    };

    void CompactArray();

    BSFixedString m_kName;
    unsigned int m_uiArraySize;
    unsigned int m_uiArrayGrowBy;
    InterpArrayItem* m_pkInterpArray;
    IDTag* m_pkIDTagArray;
};

// src: PC_PDB_2019 0x141c13a30
void NiControllerSequence::CompactArray()
{
    NiTPrimitiveSet<unsigned int> removeIdxSet(0);
    for (unsigned int ui = 0; ui < m_uiArraySize; ui++) {
        InterpArrayItem& kItem = m_pkInterpArray[ui];
        if (kItem.m_spInterpolator == 0 && kItem.m_spInterpCtlr == 0 && kItem.m_pkBlendInterp == 0 &&
            kItem.m_ucBlendIdx == NiBlendInterpolator_INVALID_INDEX && kItem.m_ucPriority == 0xff) {
            IDTag& kTag = m_pkIDTagArray[ui];
            if (kTag.m_kAVObjectName == 0 && kTag.m_kPropertyType == 0 && kTag.m_kCtlrType == 0 && kTag.m_kCtlrID == 0 &&
                kTag.m_kInterpolatorID == 0)
                removeIdxSet.Add(ui);
        }
    }
    unsigned int uiNewSize = m_uiArraySize - removeIdxSet.GetSize();
    InterpArrayItem* pkNewInterpArray = new InterpArrayItem[uiNewSize];
    IDTag* pkNewIDTagArray = new IDTag[uiNewSize];
    unsigned int uj = 0;
    unsigned int uiNew = 0;
    for (; uj < m_uiArraySize; uj++) {
        if (removeIdxSet.Find(uj) == -1) {
            pkNewInterpArray[uiNew] = m_pkInterpArray[uj];
            pkNewIDTagArray[uiNew] = m_pkIDTagArray[uj];
            uiNew++;
        }
    }
    delete[] m_pkInterpArray;
    delete[] m_pkIDTagArray;
    m_uiArraySize = uiNewSize;
    m_pkInterpArray = pkNewInterpArray;
    m_pkIDTagArray = pkNewIDTagArray;
}
