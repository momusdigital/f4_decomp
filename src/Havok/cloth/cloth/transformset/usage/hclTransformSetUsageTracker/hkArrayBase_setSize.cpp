#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "shared/hkBitFieldBase.h"

// Havok 2014.1 hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
	public:
		__forceinline hkBitFieldStorage()
		:	m_words(0)
		,	m_numBits(0)
		{}

	public:
		Storage m_words;
		int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> > hkBitFieldArrayStorage;


// Havok 2014.1 hkBitField.h
class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
	public:
		typedef hkBitFieldBase< hkBitFieldArrayStorage > Base;

		__forceinline hkBitField() : Base() {}
};

// Havok cloth hclTransformSetUsage.h
struct hclTransformSetUsage
{
	enum Component
	{
		COMPONENT_TRANSFORM = 0,
		COMPONENT_INVERSE_TRANSFORM = 1,
		COMPONENT_MAX = 2
	};

	struct TransformTracker
	{
		~TransformTracker();

		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
};

// Havok cloth hclTransformSetUsageTracker.h
class hclTransformSetUsageTracker
{
	public:
		struct ComponentTransformTrackers
		{
			hclTransformSetUsage::TransformTracker m_trackers[hclTransformSetUsage::COMPONENT_MAX];
		};
};

// Havok 2014.1 hkArray.h
// src: PC_PDB_2019 0x141fb2120
template void hkArrayBase<hclTransformSetUsageTracker::ComponentTransformTrackers>::_setSize(hkMemoryAllocator& alloc, int n);
