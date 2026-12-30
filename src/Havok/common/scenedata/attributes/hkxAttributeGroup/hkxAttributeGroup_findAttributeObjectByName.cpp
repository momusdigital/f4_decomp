#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"


// Havok 2014.1 hkxAttributeGroup.h
struct hkxAttributeGroup
{
	hkStringPtr m_name;
	hkArray<struct hkxAttribute> m_attributes;

	hkRefVariant findAttributeVariantByName( const char* name ) const;
	hkReferencedObject* findAttributeObjectByName( const char* name, const hkClass* type = 0 ) const;
};

// src: PC_PDB_2019 0x141a99e40
hkReferencedObject* hkxAttributeGroup::findAttributeObjectByName( const char* name, const hkClass* type ) const
{
	hkRefVariant var = findAttributeVariantByName( name );
	if ( var && ( !type || hkString::strCasecmp( type->getName(), var.getClass()->getName() ) == 0 ) )
	{
		return var;
	}
	return 0;
}
