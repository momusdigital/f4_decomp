// src: PC_PDB_2019 0x1417dfae0 (Copier::toPackfile)
// src: Havok 2013.2 Common/Serialize/Data/Util/hkDataObjectUtil.cpp:439-462
// src: Havok 2013.2 Common/Serialize/Data/hkDataObject.h, hkDataObject.inl
// src: Havok 2013.2 Common/Serialize/Packfile/hkPackfileData.h
// src: Havok 2013.2 Common/Serialize/Resource/hkResource.h
// src: Havok 2013.2 Common/Base/Reflection/hkClass.h

#include "hkPlanarPrelude.h"
#include "types/hkClassNameRegistry.h"
#include "types/hkDataObjectImpl.h"
#include "types/hkClass.h"

class hkTypeInfoRegistry;


class hkDataObject
{
public:
	hkBool32 isNull() const { return m_impl == 0; }

private:
	hkDataObjectImpl* m_impl;
};

class hkResource : public hkReferencedObject
{
public:
	struct Export
	{
		const char* name;
		void* data;
	};

	struct Import
	{
		const char* name;
		void** location;
	};

	virtual const char* getName() const = 0;
	virtual ~hkResource() {}
	virtual void callDestructors() {}
	virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const = 0;
	virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* typeRegistry) const = 0;
	virtual const char* getContentsTypeName() const = 0;
};

class hkPackfileData : public hkResource
{
public:
	hkPackfileData(const hkClassNameRegistry* reg = 0);
	virtual ~hkPackfileData();
	virtual void callDestructors();
	virtual void getImportsExports(hkArray<Import>& impOut, hkArray<Export>& expOut) const;
	virtual const char* getName() const { return m_name; }
	virtual void* getContentsPointer(const char* typeName, const hkTypeInfoRegistry* finishRegistry) const;
	virtual const char* getContentsTypeName() const;

	void setContentsWithName(void* topLevelObject, const char* typeName);

protected:
	struct Chunk
	{
		void* pointer;
		int numBytes;
		HK_MEMORY_CLASS memClass;
	};

	void* m_topLevelObject;                                      // 0x10
	char* m_name;                                                // 0x18
	hkPointerMap<void*, const char*> m_trackedObjects;           // 0x20 (0x10)
	hkUint64 m_trackedTypes[3];                                  // 0x30 (0x18, PDB: hkStringMap)
	hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry; // 0x48
	hkBool32 m_destructorsEnabled;                               // 0x50
	hkArray<void*> m_memory;                                     // 0x58
	hkArray<Chunk> m_chunks;                                     // 0x68
	hkArray<Export> m_exports;                                   // 0x78
	hkArray<Import> m_imports;                                   // 0x88
	hkArray<hkVariant> m_postFinishObjects;                      // 0x98
};

struct Copier
{
	hkUint8 m_todos[0x10];                                       // 0x00
	hkUint8 m_pointerPatchesFromHandle[0x28];                    // 0x10
	hkUint8 m_liveInfoFromHandle[0x10];                          // 0x38
	hkUint8 m_copyStack[0x10];                                   // 0x48
	hkUint8 m_postFinishObjects[0x10];                           // 0x58

	hkRefPtr<const hkClassNameRegistry> m_classReg;              // 0x68
	hkRefPtr<hkPackfileData> m_trackedData;                      // 0x70
	hkBool32 m_allocatedOnHeap;                                  // 0x78
	hkBool32 m_destroyOnCopy;                                    // 0x7c

	hkVariant deepCopyToNative(const hkDataObject& topObj);
	void finishAndTrackObjectsInPackfile(hkPackfileData* trackedData);
	hkPackfileData* toPackfile(const hkDataObject& topObj);
};

hkPackfileData* Copier::toPackfile(const hkDataObject& topObj)
{
	if (topObj.isNull())
	{
		return 0;
	}
	m_trackedData.setAndDontIncrementRefCount(new hkPackfileData(m_classReg));

	hkVariant contents = deepCopyToNative(topObj);
	if (contents.m_object)
	{
		const hkClass* klass = contents.m_class;
		if (klass)
		{
			finishAndTrackObjectsInPackfile(m_trackedData);
			m_trackedData->setContentsWithName(contents.m_object, klass->getName());
			hkPackfileData* resource = m_trackedData;
			resource->addReference();
			m_trackedData = 0;
			return resource;
		}
	}
	m_trackedData = 0;
	return 0;
}
