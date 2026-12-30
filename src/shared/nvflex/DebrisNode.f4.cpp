// Functions of shared/nvflex/DebrisNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiMatrix3.h"
#include "NiBound.h"
#include "NiTransform.h"
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiAVObject.h"
#include "NiObjectNET.h"
#include "types/NiTimeController.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCollisionObject.h"

// @f4 0x140265bd0  shared/nvflex/DebrisNode.cpp:57
namespace ns_NVFlex_DebrisNode_ctor {
struct DebrisNode;
struct DebrisInstanceManager;

class BSFixedString
{
public:
	BSFixedString(const char*);
	~BSFixedString();

	void* data;
};

struct DebrisNode
{
	void** pVtable;
	char pad08[0x138];
	DebrisInstanceManager* p140;
};

struct DebrisInstanceManager
{
	char pad00[0x8];
	volatile long u8;
};

extern DebrisInstanceManager* BSTSingletonSDMBase_pinstanceS_NVFlex;
extern char str_FLEX[];
extern void* NVFlex_DebrisNode_vftable[];
void BSNiNode_ctor();
void NiObjectNET_SetName_2(DebrisNode*, const BSFixedString&);

DebrisNode* NVFlex_DebrisNode_ctor(DebrisNode* apThis)
{
	BSNiNode_ctor();
	apThis->pVtable = NVFlex_DebrisNode_vftable;
	DebrisInstanceManager* v0 = BSTSingletonSDMBase_pinstanceS_NVFlex;
	apThis->p140 = v0;
	if (v0)
	{
	_InterlockedIncrement(&v0->u8);
	}
	NiObjectNET_SetName_2(apThis, BSFixedString(str_FLEX));
	return apThis;
}
}   // namespace ns_NVFlex_DebrisNode_ctor

// @f4 0x140265cb0  shared/nvflex/DebrisNode.cpp:75
namespace ns_NVFlex_DebrisNode_dtor {
class NiNode;


template<class T> class NiPointer {
public:
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

template<class T> class NiTArray {
public:
    virtual ~NiTArray();
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
    unsigned short GetSize() const { return m_usSize; }
    bool TryGet(unsigned int i, NiAVObject*& apOut) const {
        if (i >= m_usSize)
            return false;
        apOut = m_pBase[i].m_pObject;
        return true;
    }
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};
class NiNode : public NiAVObject {
public:
    NiTArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned int DirtyState;
    float fMeshLODFadeAmount;
};
class BSNiNode : public NiNode {
public:
    virtual ~BSNiNode();
};
namespace NVFlex {
class DebrisInstanceManager : public NiObject {
public:
    void RemoveDebrisInstance(NiAVObject* apObject);
};
class DebrisNode : public BSNiNode {
public:
    virtual ~DebrisNode();
    NiPointer<DebrisInstanceManager> m_instanceManager;
};
}

// src: PDB 1.10.155
NVFlex::DebrisNode::~DebrisNode()
{
    NiAVObject* pChild = 0;
    for (unsigned int i = 0; m_kChildren.TryGet(i, pChild); ++i) {
        if (pChild)
            m_instanceManager.m_pObject->RemoveDebrisInstance(pChild);
    }
}
}   // namespace ns_NVFlex_DebrisNode_dtor
