// Functions of Havok/physics/physics/dynamics/motion/hknpMotionManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/hknpSolverIdDiscriminant.h"

// @f4 0x14175ebb0  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:85
namespace ns_hknpMotionManager_dtor {
// Destroying the physics motion manager: free the motion buffer unless the user owns it, then the motion grid and
// motion arrays release themselves.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// The memory router's thread-local slot (hkMemoryRouter::s_memoryRouter) is not in the symbol map; read the router
// through its TLS index placeholder, as the shared havok_base.h does.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hknpBodyManager;



class hknpMotionManager
{
public:
    struct CellData
    {
        hkArray<hknpMotionId, ContainerHeap> m_solverIdToMotionId;
    };

    ~hknpMotionManager();

    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, ContainerHeap> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    hkUint32 m_numAllocatedMotions;
    hkUint32 m_numMarkedMotions;
    hkUint32 m_peakMotionIndex;
    hkArray<CellData, ContainerHeap> m_activeMotionGrid;
    hkBool m_isLocked;
};

// src: PC_PDB_2019 0x14175ebb0
hknpMotionManager::~hknpMotionManager()
{
    if (!m_motionBufferIsUserOwned)
    {
        hkMemoryRouter::alignedFree(static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap(), m_motions.begin());
    }
}
}   // namespace ns_hknpMotionManager_dtor

// @f4 0x14175f1b0  Havok/physics/physics/dynamics/motion/hknpMotionManager.cpp:271
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpMotionManager_allocateMotion {
#define g_vectorfConstants g_vectorfConstants_2
struct MotionPropertiesIdTag; struct hknpMotion {
 hknpMotionId m_nextFreeId;unsigned field04;unsigned __int64 field08;
 hkQuaternionf m_orientation;unsigned __int64 field20;unsigned field28;
 hkHandle<unsigned,0x7fffffff,hknpSolverIdDiscriminant> m_solverId;
 unsigned __int64 field30;hknpMotionPropertiesId m_motionPropertiesId;unsigned short field3a,field3c;
 unsigned char m_cellIndex,m_spaceSplitterWeight;
 hkVector4f m_linearVelocity,m_angularVelocity,m_previousStepLinearVelocity,m_previousStepAngularVelocity;
};
class hknpBodyManager;
class hknpMotionManager {public:
 hknpBodyManager* m_bodyManager;hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
 hkBool m_motionBufferIsUserOwned;hknpMotionId m_firstFreeMotionId,m_firstMarkedMotionId;
 unsigned m_numAllocatedMotions,m_numMarkedMotions,m_peakMotionIndex;
 hknpMotionId allocateMotion();
};
extern const char str_Motion_buffer_is_full[];
extern const char str_Dynamics_Motion_hknpMotionManager_cpp[];
// src: PC_PDB_2019 0x14175f1b0
hknpMotionId hknpMotionManager::allocateMotion(){
 if(m_firstFreeMotionId.isValid()) {
  hknpMotionId id=m_firstFreeMotionId;
  m_motions[int(id.value())].m_spaceSplitterWeight=1;
  m_firstFreeMotionId=m_motions[int(id.value())].m_nextFreeId;
  m_peakMotionIndex=hkMath::max2(m_peakMotionIndex,id.value());
  ++m_numAllocatedMotions;
  return id;
 }
 char assertBuf[512];
 { hkErrStream ostr(assertBuf,sizeof(assertBuf));
 ostr<<str_Motion_buffer_is_full;
 if(hkError::messageError(0x606609a5,assertBuf,str_Dynamics_Motion_hknpMotionManager_cpp,0x11b)) __debugbreak();
 }
 hknpMotionId invalid; invalid.m_value=0x7fffffff; return invalid;
}
}   // namespace ns_hknpMotionManager_allocateMotion
#pragma pop_macro("g_vectorfConstants")
