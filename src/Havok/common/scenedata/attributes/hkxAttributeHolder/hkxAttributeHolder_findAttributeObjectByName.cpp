#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"


// Havok 2014.1 hkxAttributeGroup.h
struct hkxAttributeGroup;

// Havok 2014.1 hkxAttributeHolder.h
class hkxAttributeHolder : public hkReferencedObject
{
	public:
		hkReferencedObject* findAttributeObjectByName( const char* name, const hkClass* type = 0 ) const;
		hkRefVariant findAttributeVariantByName( const char* name ) const;

		hkArray<struct hkxAttributeGroup> m_attributeGroups;
};

// src: PC_PDB_2019 0x141a87a10
hkReferencedObject* hkxAttributeHolder::findAttributeObjectByName( const char* name, const hkClass* type ) const
{
	if ( !name )
	{
		return 0;
	}

	hkRefVariant var = findAttributeVariantByName( name );
	if ( var && ( !type || hkString::strCasecmp( type->getName(), var.getClass()->getName() ) == 0 ) )
	{
		return var;
	}
	return 0;
}
