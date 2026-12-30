#pragma once
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "shared/ScriptObjectTypePtr.h"

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr& a_type);
};
