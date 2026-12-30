#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "types/hkbEventPayload.h"
class hkbEventProperty {public:int m_id;hkRefPtr<hkbEventPayload> m_payload;
 __forceinline void operator=(hkbEventProperty const& rhs){m_id=rhs.m_id;m_payload=rhs.m_payload.val();}
};
class hkbClipTrigger {public:
 float m_localTime;hkbEventProperty m_event;
 hkBool m_relativeToEndOfClip,m_acyclic,m_isAnnotation;
};
// src: PC_PDB_2019 0x1418b0690
template void hkArrayBase<hkbClipTrigger>::copy(hkbClipTrigger*,hkbClipTrigger const*,int);

