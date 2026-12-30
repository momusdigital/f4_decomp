#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkbEventPayload.h"
#undef copy


// Event id plus its payload, reference counted by hand.
// src: PDB 1.10.155
struct hkbEventBase
{
		hkInt32 m_id;                    // 0x00
		hkbEventPayload* m_payload;      // 0x08

		__forceinline hkbEventBase& operator=(const hkbEventBase& o)
		{
			m_id = o.m_id;
			hkbEventPayload* payload = o.m_payload;
			if (payload)
			{
				payload->addReference();
			}
			if (m_payload)
			{
				m_payload->removeReference();
			}
			m_payload = payload;
			return *this;
		}
};

// src: PDB 1.10.155
struct hkbEventProperty : hkbEventBase
{
		__forceinline hkbEventProperty& operator=(const hkbEventProperty& o)
		{
			hkbEventBase::operator=(o);
			return *this;
		}
};

// An event fired when a ranged value enters [lowerBound, upperBound].
// src: PDB 1.10.155
struct hkbEventRangeData
{
		enum EventRangeMode
		{
			EVENT_MODE_UPPER_BOUND = 0,
			EVENT_MODE_BOTH_BOUNDS = 1
		};

		hkReal m_upperBound;                        // 0x00
		hkbEventProperty m_event;                   // 0x08
		hkEnum<EventRangeMode, hkInt8> m_eventMode; // 0x18

		__forceinline hkbEventRangeData& operator=(const hkbEventRangeData& o)
		{
			m_upperBound = o.m_upperBound;
			m_event = o.m_event;
			m_eventMode = o.m_eventMode;
			return *this;
		}
};

// Copies n elements, reference counting the event payloads.
// src: PC_PDB_2019 0x141ed4b60
template void hkArrayBase<hkbEventRangeData>::copy(hkbEventRangeData*, const hkbEventRangeData*, int);
