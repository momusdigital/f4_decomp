#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkClass.h"

class hkVtableClassRegistry;


// hkError::messageWarning (name missing from the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkVariantDataUtil.h, only what this function uses.
struct hkVariantDataUtil
{
	static const hkClass* __cdecl findMostDerivedClass(const void* object, const hkVtableClassRegistry* vtable, const hkClassNameRegistry* classReg);
	static hkVariant __cdecl getVariantWithMostDerivedClass(const hkClass* klass, const void* object, const hkVtableClassRegistry* vtable, const hkClassNameRegistry* classReg);
};

// src: PC_PDB_2019 0x141933490
hkVariant hkVariantDataUtil::getVariantWithMostDerivedClass(const hkClass* klass, const void* object, const hkVtableClassRegistry* vtable, const hkClassNameRegistry* classReg)
{
	hkVariant v = { 0, 0 };
	if (klass && object)
	{
		if (klass->hasVtable())
		{
			const hkClass* mostDerived = findMostDerivedClass(object, vtable, classReg);
			if (mostDerived)
			{
				v.m_object = const_cast<void*>(object);
				v.m_class = mostDerived;
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Could not find the most derived class for virtual object " << klass->getName() << " at " << object << ". The object is replaced with HK_NULL.";
				hkError_messageWarning(0x3476d70f, assertBuf, "Reflection\\Util\\hkVariantDataUtil.cpp", 651);
				return v;
			}
		}
		else
		{
			v.m_object = const_cast<void*>(object);
			v.m_class = klass;
		}
	}
	return v;
}
