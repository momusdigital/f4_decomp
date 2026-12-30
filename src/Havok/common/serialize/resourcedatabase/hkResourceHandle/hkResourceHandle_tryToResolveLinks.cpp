#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkClass.h"
#include "types/hkClassMemberAccessor.h"
#include "types/hkResourceMap.h"


// hkError::messageWarning (not in the shared symbol map)
extern "C" int hkError_messageWarning(int id, const char* description, const char* file, int line);



// Havok 2014.1 hkResourceHandle.h
class hkResourceBase : public hkReferencedObject
{
	public:
		enum Type
		{
			TYPE_RESOURCE,
			TYPE_CONTAINER
		};

		virtual Type getType() const = 0;
		virtual const char* getName(hkStringBuf& buffer) const = 0;
};

class hkResourceHandle : public hkResourceBase
{
	public:
		virtual Type getType() const { return TYPE_RESOURCE; }

		struct Link
		{
			const char* m_memberName;
			const char* m_externalId;
			hkClassMemberAccessor m_memberAccessor;
		};

		virtual void setName(const char* name) = 0;
		virtual void* getObject() const = 0;
		virtual const hkClass* getClass() const = 0;
		virtual void setObject(void* object, const hkClass* klass) = 0;
		virtual void addExternalLink(const char* memberName, const char* m_externalId) = 0;
		virtual void removeExternalLink(const char* memberName) = 0;
		virtual void getExternalLinks(hkArray<Link>& linksOut) = 0;
		virtual void clearExternalLinks() = 0;
		virtual void tryToResolveLinks(hkResourceMap& map);
		virtual ~hkResourceHandle() {}
};


// src: PC_PDB_2019 0x141ef7700
void hkResourceHandle::tryToResolveLinks(hkResourceMap& map)
{
	hkArray<Link> links;
	getExternalLinks(links);

	for (int i = links.getSize() - 1; i >= 0; i--)
	{
		Link& link = links[i];
		const hkClass* externalClass;
		void* object = map.findObjectByName(link.m_externalId, &externalClass);
		if (!object)
		{
			continue;
		}

		const hkClassMember& member = link.m_memberAccessor.getClassMember();
		const hkClass* memberClass = member.getClass();
		if (!memberClass->isSuperClass(*externalClass) && externalClass != memberClass)
		{
			char assertBuf[512];
			hkErrStream ostr(assertBuf, sizeof(assertBuf));
			ostr << "Class mismatch, cannot resolve link: " << externalClass->getName() << " != " << memberClass->getName();
			hkError_messageWarning(0xf034ed21, assertBuf, "ResourceDatabase\\hkResourceHandle.cpp", 178);
			continue;
		}

		if (object == getObject())
		{
			break;
		}
		link.m_memberAccessor.asPointer(0) = object;
		removeExternalLink(member.getName());
	}
}
