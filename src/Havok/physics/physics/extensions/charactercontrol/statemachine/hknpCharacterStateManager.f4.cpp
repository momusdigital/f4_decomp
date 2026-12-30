// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_ActiveEffect_BSTSmartPointerIntrusiveRefCount.h"
#include <string.h>
#include "havok_base.h"

// @f4 0x141721010  Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager.cpp:22
namespace ns_hknpCharacterStateManager_dtor {
// Reference: saved FNV hkpcharacterstatemanager.cpp eleven-state teardown; packed Havok reference release adapted from original target and local task0007 helper.
struct hkReferencedObject {virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteReferencedObject();union Count {long raw;struct {unsigned short references,size;} words;} count;void RemoveReference(){if(count.words.size){long expected,desired;do{expected=count.raw;desired=(expected&~0xffff)|((expected-1)&0xffff);}while(_InterlockedCompareExchange(&count.raw,desired,expected)!=expected);if((desired&0xffff)==0)DeleteReferencedObject();}}};
// src: original RTTI vtables identify hknpCharacterStateManager -> hkBaseObject.
struct hknpCharacterStateManager:hkBaseObject {void* field8;hkReferencedObject* states[11];virtual ~hknpCharacterStateManager();};
hknpCharacterStateManager::~hknpCharacterStateManager(){for(int i=0;i<11;++i){hkReferencedObject* state=states[i];if(state){state->RemoveReference();states[i]=0;}}}
}   // namespace ns_hknpCharacterStateManager_dtor
