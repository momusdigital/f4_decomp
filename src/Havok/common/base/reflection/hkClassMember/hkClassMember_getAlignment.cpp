#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"


// file-static hkClassMember::TypeProperties table in hkClassMember.cpp (not in the shared symbol map)
extern "C" const hkClassMember::TypeProperties ClassMemberProperties[];

// src: PC_PDB_2019 0x1417c4860
int hkClassMember::getAlignment() const
{
	int align;
	Type type = getType();
	if ( type == TYPE_ENUM || type == TYPE_FLAGS )
	{
		type = getSubType();
	}

	if ( type == TYPE_STRUCT )
	{
		int structAlign = 1;
		for ( int i = 0; i < m_class->getNumMembers(); i++ )
		{
			if ( m_class->getMember( i ).getAlignment() > structAlign )
			{
				structAlign = m_class->getMember( i ).getAlignment();
			}
		}
		align = structAlign;
	}
	else
	{
		align = ClassMemberProperties[type].m_align;
	}

	if ( m_flags.anyIsSet( ALIGN_8 | ALIGN_16 | ALIGN_32 ) )
	{
		int flagAlign;
		if ( m_flags.anyIsSet( ALIGN_32 ) )
		{
			flagAlign = 32;
		}
		else
		{
			flagAlign = m_flags.anyIsSet( ALIGN_16 ) ? 16 : 8;
		}
		if ( flagAlign > align )
		{
			align = flagAlign;
		}
	}
	return align;
}
