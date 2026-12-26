#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

inline void* operator new(size_t auiSize)
{
    return MemoryManager::GetSingleton().Allocate(auiSize, 0, false);
}

class NiColorA
{
public:
    NiColorA(float fR = 0.0f, float fG = 0.0f, float fB = 0.0f, float fA = 0.0f) : r(fR), g(fG), b(fB), a(fA) {}

    float r;
    float g;
    float b;
    float a;
};

// Opaque black (0, 0, 0, 1); the real symbol name is not in the map.
extern const NiColorA DAT_143848cb0;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf(); // inferred name

    long uiRefCount;
};

class NiNode;
class NiRTTI;
class BSGeometry;
class NiSwitchNode;
class BSFadeNode;
class NiCloningProcess;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual class BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    // Intervening virtual entries in the NiObject interface (not used here).
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
};

class NiExtraData : public NiObject
{
public:
    NiExtraData();
    void CopyMembers(NiExtraData* pkDest, NiCloningProcess& kCloning);

    BSFixedString m_kName;
};

class NiColorExtraData : public NiExtraData
{
public:
    NiColorExtraData() { m_kColorA = DAT_143848cb0; }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    NiColorA m_kColorA;
};

// src: PC_PDB_2019 0x141bd0d70
NiObject* NiColorExtraData::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x3c), false, 0, 0);
    NiColorExtraData* pkClone = new NiColorExtraData;
    CopyMembers(pkClone, kCloning);
    pkClone->m_kColorA = m_kColorA;
    return pkClone;
}
