#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
class hkbHandle:public hkReferencedObject {public:
 unsigned __int64 m_frame;void* field18;unsigned __int64 field20,field28;
 hkbHandle():field18(0){}
 virtual ~hkbHandle();
};
class hkbHandIkDriver {public:struct InternalHandData {
 hkbHandle m_handle,m_previousHandle;
 hkVector4f field60,field70,field80,field90,fielda0,fieldb0,fieldc0,fieldd0,fielde0;
 ~InternalHandData();
};};
// src: PC_PDB_2019 0x14187d320
template void hkArrayBase<hkbHandIkDriver::InternalHandData>::_setSize(hkMemoryAllocator&,int);

