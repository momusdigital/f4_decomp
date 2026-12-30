#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESObjectREFR.h"
class NiAVObject:public NiRefObject {};
class NiNode:public NiAVObject {};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer():m_pObject(0) {}
    NiPointer(T* object):m_pObject(object){if(object)object->IncRefCount();}
};
namespace BSModelDB {struct DBTraits {struct ArgsType;};class HandleListHead;}
namespace BGSMod {namespace Attachment {
template<unsigned N> class LoadDataT {
public:
    const BSModelDB::DBTraits::ArgsType& Args;
    NiPointer<NiAVObject> spStackA[N];
    BSModelDB::HandleListHead* pHandleList;
    TESObjectREFR* pOwner;
    NiPointer<NiNode> spParent;
    unsigned int uiStackCount,uiIterator;
    LoadDataT(TESObjectREFR*,NiNode*,const BSModelDB::DBTraits::ArgsType&,BSModelDB::HandleListHead*);
};
// src: PC_PDB_2019 0x1400423d0
template<>
LoadDataT<100>::LoadDataT(TESObjectREFR* owner,NiNode* parent,const BSModelDB::DBTraits::ArgsType& args,BSModelDB::HandleListHead* handles)
    :Args(args),pHandleList(handles),pOwner(owner),spParent(parent),uiStackCount(0),uiIterator(0) {}
}}
