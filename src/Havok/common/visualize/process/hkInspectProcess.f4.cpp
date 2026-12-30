// Functions of Havok/common/visualize/process/hkInspectProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8db60  Havok/common/visualize/process/hkInspectProcess.cpp:238
#pragma push_macro("HK_INSPECT_FLAG_AUTOUPDATE")
#pragma push_macro("HK_INSPECT_FLAG_RECURSE")
namespace ns_hkInspectProcess_consumeCommand {
// Havok 2014.1 hkClass.h
class hkClass
{
	public:
		hkClassMember& getMember(int memberIndex);
};

// Havok 2014.1 hkIArchive.h, hkIArchive.inl
class hkIArchive : public hkReferencedObject
{
	public:
		__forceinline hkUchar read8u()		{	hkUchar t; readArrayGeneric(&t, sizeof(hkUchar), 1); return t;	}
		__forceinline hkUint16 read16u()	{	hkUint16 t; readArrayGeneric(&t, sizeof(hkUint16), 1); return t;	}
		__forceinline hkInt32 read32()		{	hkInt32 t; readArrayGeneric(&t, sizeof(hkInt32), 1); return t;	}
		__forceinline hkUint64 read64u()	{	hkUint64 t; readArrayGeneric(&t, sizeof(hkUint64), 1); return t;	}

		void readArrayGeneric(void* buf, int sizeelem, int nelem);
		int readRaw(void* buf, int nbytes);
};

// Havok 2014.1 hkDisplaySerializeIStream.h
class hkDisplaySerializeIStream : public hkIArchive
{
};

class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;

		virtual void getConsumableCommands( hkUint8*& commands, int& numCommands ) { commands = 0; numCommands = 0; }
		virtual void consumeCommand( hkUint8 command ) { }
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
	enum BidirectionalCommands
	{
		HK_ADD_TOPLEVEL = 0x21,
		HK_REMOVE_TOPLEVEL,
		HK_REQUEST_OBJECT,
		HK_ADD_OBJECT,
		HK_UPDATE_MEMBER,
	};
}

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache;
};

// Havok 2014.1 hkInspectProcess.h
#define HK_INSPECT_FLAG_AUTOUPDATE 0x01
#define HK_INSPECT_FLAG_RECURSE    0x02

class hkInspectProcess : public hkReferencedObject, public hkProcess
{
	public:
		virtual void consumeCommand( hkUint8 command );
		virtual int getProcessTag();

		struct ObjectPair
		{
			const void* obj;
			const hkClass* klass;
		};

		int writeObject( const void* ptr, const hkClass& klass, hkBool recur, hkPointerMap<const void*, const hkClass*>& writtenObjects );

		hkArray<ObjectPair> m_autoUpdateList;
		class hkVisualDebugger* m_vdb;

	protected:
		hkPlatformObjectWriter::Cache* m_cache;
};

extern "C" const hkClass hkClassClass;	// hkClassClass (not in the shared map)

// Member data address for a member path (static helper in hkInspectProcess.cpp, not in the shared map)
void* FindMemberItem(void* memberData, const hkArray<hkUint16>& memberPath, int pathIndex, hkClassMember::Type type, hkClassMember::Type subType, const hkClassMember& member);

// hkString::memCpy (the shared map names this folded address memSet)
void hkString_memCpy(void* dst, const void* src, int nBytes);

// src: PC_PDB_2019 0x141a8db60
void hkInspectProcess::consumeCommand( hkUint8 command )
{
	switch ( command )
	{
		case hkVisualDebuggerProtocol::HK_REQUEST_OBJECT:
		{
			const hkUint64 id		= m_inStream->read64u();
			const hkUint64 classId	= m_inStream->read64u();
			const hkUint8 flags		= m_inStream->read8u();

			if ( id && classId )
			{
				const void* obj			= reinterpret_cast<const void*>(id);
				const hkClass* klass	= reinterpret_cast<const hkClass*>(classId);
				hkPointerMap<const void*, const hkClass*> writtenObjects;
				const hkBool recur = (klass == &hkClassClass) || (flags & HK_INSPECT_FLAG_RECURSE);
				writeObject(obj, *klass, recur, writtenObjects);

				const int numObjs = m_autoUpdateList.getSize();
				int oi;
				for (oi = 0; oi < numObjs; oi++)
				{
					if ( m_autoUpdateList[oi].obj == obj )
					{
						break;
					}
				}
				const bool inList = (oi != numObjs);

				if ( flags & HK_INSPECT_FLAG_AUTOUPDATE )
				{
					if ( !inList )
					{
						ObjectPair& p = m_autoUpdateList.expandOne();
						p.klass = klass;
						p.obj = obj;
					}
				}
				else if ( inList )
				{
					m_autoUpdateList.removeAt(oi);
				}
			}
			break;
		}

		case hkVisualDebuggerProtocol::HK_UPDATE_MEMBER:
		{
			const hkUint64 id		= m_inStream->read64u();
			const hkUint64 classId	= m_inStream->read64u();
			const hkUint16 numMembers = m_inStream->read16u();

			hkArray<hkUint16> memberPath(numMembers);
			memberPath.setSize(numMembers);
			for (int mi = 0; mi < numMembers; mi++)
			{
				memberPath[mi] = m_inStream->read16u();
			}

			const int dataSize = m_inStream->read32();
			hkArray<char> data(dataSize);
			data.setSize(dataSize);
			m_inStream->readRaw(data.begin(), dataSize);

			void* obj		= reinterpret_cast<void*>(id);
			hkClass* klass	= reinterpret_cast<hkClass*>(classId);
			if ( obj && klass && (memberPath.getSize() > 0) && dataSize )
			{
				hkClassMember& member = klass->getMember(memberPath[0]);
				void* memberData = FindMemberItem(static_cast<char*>(obj) + member.getOffset(), memberPath, 0, member.getType(), member.getSubType(), member);
				if ( memberData )
				{
					hkString_memCpy(memberData, data.begin(), dataSize);
				}
			}
			break;
		}

		default:
			break;
	}
}
}   // namespace ns_hkInspectProcess_consumeCommand
#pragma pop_macro("HK_INSPECT_FLAG_AUTOUPDATE")
#pragma pop_macro("HK_INSPECT_FLAG_RECURSE")

// @f4 0x141a8e520  Havok/common/visualize/process/hkInspectProcess.cpp:62
namespace ns_hkInspectProcess_dtor {
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkProcessContext;
class hkSocket;
class hkClass;

// Havok 2014.1 hkProcess.h
class hkProcess
{
	public:
		virtual ~hkProcess() {}
		virtual int getProcessTag() = 0;

		hkBool m_selectable;
		hkDisplaySerializeIStream* m_inStream;
		hkDisplaySerializeOStream* m_outStream;
		hkDebugDisplayHandler* m_displayHandler;
		hkProcessHandler* m_processHandler;

		virtual void getConsumableCommands( hkUint8*& commands, int& numCommands ) { commands = 0; numCommands = 0; }
		virtual void consumeCommand( hkUint8 command ) { }
};

// Havok 2014.1 hkVisualDebugger.h
struct hkVisualDebuggerClient
{
	class hkSocket* m_socket;
	class hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const class hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)( void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle );

class hkVisualDebugger : public hkReferencedObject
{
	public:
		const hkArray<hkVisualDebuggerTrackedObject>& getTrackedObjects() const { return m_trackedObjects; }
		void removeTrackedObjectCallback( hkVisualDebuggerTrackedObjectCallback callback );

	protected:
		hkSocket* m_server;
		bool s_SuppressPollForNewClients;
		hkArray<hkVisualDebuggerClient> m_clients;
		hkArray<hkProcessContext*> m_contexts;
		hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
};

// Havok 2014.1 hkPlatformObjectWriter.h
class hkPlatformObjectWriter
{
	public:
		class Cache : public hkReferencedObject
		{
		};
};

// Havok 2014.1 hkInspectProcess.h
class hkInspectProcess : public hkReferencedObject, public hkProcess
{
	public:
		virtual int getProcessTag() { return m_tag; }

		struct ObjectPair
		{
			const void* obj;
			const hkClass* klass;
		};

		int removeTopLevelObject( void* ptr );

		hkArray<ObjectPair> m_autoUpdateList;
		class hkVisualDebugger* m_vdb;

		virtual ~hkInspectProcess();

	protected:
		static int m_tag;
		hkPlatformObjectWriter::Cache* m_cache;
};

// tracked object callback (file-local in hkInspectProcess.cpp, not in the shared map)
void myTrackedObjectCallback( void* ptr, const hkClass* klass, hkBool wasAdded, hkUlong tagId, void* userCallbackHandle );

// src: PC_PDB_2019 0x141a8e520
hkInspectProcess::~hkInspectProcess()
{
	if (m_vdb)
	{
		const hkArray<hkVisualDebuggerTrackedObject>& objects = m_vdb->getTrackedObjects();
		for (int i = 0; i < objects.getSize(); ++i)
		{
			removeTopLevelObject(objects[i].m_ptr);
		}
		m_vdb->removeTrackedObjectCallback(myTrackedObjectCallback);
		m_vdb->removeReference();
	}
	m_cache->removeReference();
}
}   // namespace ns_hkInspectProcess_dtor
