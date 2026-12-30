// Functions of bsaudio/BSSoundMessageContainers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "MemoryManager.h"

// @f4 0x141aee6c0  bsaudio/BSSoundMessageContainers.cpp:131
// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiObjectGarbage)
class NiObjectGarbage
{
public:
    static bool Add(const NiPointer<NiRefObject>& arObject);
};

// src: PC_PDB_2019 (BSSoundMessage: one queued sound message; field names assumed): the object it holds at 0x20, the next message at 0x28.
struct BSSoundMessage
{
    // Lets go of the held object through the garbage list, so it is freed on the main thread.
    ~BSSoundMessage()
    {
        if (spObject)
        {
            NiObjectGarbage::Add(NiPointer<NiRefObject>(spObject));
            spObject = 0;
        }
    }

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    char cData00[0x20];
    NiPointer<NiRefObject> spObject;   // 0x20
    BSSoundMessage* pNext;               // 0x28
};

// src: PC_PDB_2019 (SoundMessageList: the first and the last message)
class SoundMessageList
{
public:
    void Clear();

    // Takes the first message off the list.
    BSSoundMessage* PopFront()
    {
        BSSoundMessage* pMessage = pHead;
        pHead = pHead->pNext;
        return pMessage;
    }

    BSSoundMessage* pHead;   // 0x00
    BSSoundMessage* pTail;   // 0x08
};

// Frees every queued message.
// src: PC_PDB_2019 0x141aee6c0
void SoundMessageList::Clear()
{
    while (pHead)
    {
        BSSoundMessage* pMessage = PopFront();
        delete pMessage;
    }
    pTail = 0;
}
