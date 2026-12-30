// Functions of Havok/physics/physics/extensions/physicssystem/hknpPhysicsSceneData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"

// @f4 0x141f93870  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSceneData.cpp:27
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpPhysicsSceneData_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;


class hknpPhysicsSystemData : public hkReferencedObject {
};
class hknpRefWorldCinfo : public hkReferencedObject {
};
// A set of physics systems and the world settings they go with.  src: PC_PDB_2019 0x141f93870
class hknpPhysicsSceneData : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpPhysicsSceneData();

    hkArray<hkRefPtr<hknpPhysicsSystemData> > m_systemDatas;   // +10
    hknpRefWorldCinfo* m_worldCinfo;                           // +20
};

// Releases the world settings; the array releases the systems.  src: PC_PDB_2019 0x141f93870
hknpPhysicsSceneData::~hknpPhysicsSceneData()
{
    if (m_worldCinfo) {
        m_worldCinfo->removeReference();
        m_worldCinfo = 0;
    }
}
}   // namespace ns_hknpPhysicsSceneData_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141f93b90  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSceneData.cpp:63
namespace ns_hknpPhysicsSceneData_getBodyByName {
struct hknpBodyCinfo;
class hknpPhysicsSystemData {public:
 unsigned __int64 field00,field08,field10,field18,field20,field28,field30,field38;
 hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
 hknpBodyId findBodyByName(char const*)const;
};
class hknpRefWorldCinfo;
class hknpPhysicsSceneData:public hkReferencedObject {public:
 hkArray<hkRefPtr<hknpPhysicsSystemData>,hkContainerHeapAllocator> m_systemDatas;
 hknpRefWorldCinfo* m_worldCinfo;
 hknpBodyId getBodyByName(hkStringPtr name)const;
};
// src: PC_PDB_2019 0x141f93b90
hknpBodyId hknpPhysicsSceneData::getBodyByName(hkStringPtr name)const{
 unsigned offset=0;
 int count=m_systemDatas.getSize();
 for(int i=0;i<count;++i){
  hknpPhysicsSystemData* system=m_systemDatas[i];
  hknpBodyId bodyId=system->findBodyByName(name.cString());
  if(bodyId.isValid())return hknpBodyId(bodyId.value()+offset);
  offset+=system->m_bodyCinfos.getSize();
 }
 return hknpBodyId(0x7fffffff);
}
}   // namespace ns_hknpPhysicsSceneData_getBodyByName
