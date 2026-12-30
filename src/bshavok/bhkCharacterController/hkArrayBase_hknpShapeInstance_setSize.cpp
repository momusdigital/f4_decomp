#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"

// hkString::memSet (the shared map names its neighbour)
void hkString_memSet(void* dst, const int c, int n);


struct hknpShapeInstance
{
public:
	enum Flags
	{
		IS_ENABLED = 1 << 6,
		DEFAULT_FLAGS = IS_ENABLED
	};

	__forceinline hknpShapeInstance()
		: m_transform(hkTransform::getIdentity())
		, m_scale(hkVector4::getConstant<HK_QUADREAL_1>())
	{
		m_shapeTag = 0xffff;
		m_destructionTag = 0xffff;
		setFlags(DEFAULT_FLAGS);
		hkString_memSet(m_padding, 0, sizeof(m_padding));
	}

	__forceinline void setFlags(int flags) { m_transform.getColumn(0).setInt24W(flags); }

protected:
	hkTransform m_transform;
	hkVector4 m_scale;
	hkRefPtr<const hknpShape> m_shape;
	hkUint16 m_shapeTag;
	hkUint16 m_destructionTag;
	hkUint8 m_padding[30];
};

// src: PC_PDB_2019 0x141da5350
template void hkArrayBase<hknpShapeInstance>::_setSize(hkMemoryAllocator& alloc, int n);
