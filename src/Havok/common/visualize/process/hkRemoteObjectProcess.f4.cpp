// Functions of Havok/common/visualize/process/hkRemoteObjectProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8f240  Havok/common/visualize/process/hkRemoteObjectProcess.cpp:70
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

		HK_LIVE_OBJECT = 0x40,
	};
}

// Havok 2014.1 hkSerializeUtil.h
namespace hkSerializeUtil
{
	struct ErrorDetails
	{
		ErrorDetails() : id(ERRORID_NONE) {}

		enum ErrorID
		{
			ERRORID_NONE,
			ERRORID_READ_FAILED,
			ERRORID_UNSUPPORTED_FORMAT,
			ERRORID_PACKFILE_PLATFORM,
			ERRORID_VERSIONING_FAILED,
			ERRORID_NONHEAP_OBJECT,
			ERRORID_LOAD_FAILED,
			ERRORID_DEPRECATED_NOT_INITIALIZED,
			ERRORID_MAX_ID,
		};

		hkEnum<ErrorID, hkInt32> id;
		hkStringPtr defaultMessage;
	};
}

// Havok 2014.1 hkObjectSerialize.h
class hkDisplaySerializeIStream;
class hkObjectSerialize
{
	public:
		static hkReferencedObject* __cdecl readObject( hkDisplaySerializeIStream* stream, hkSerializeUtil::ErrorDetails& errorDetails );
};

// Havok 2014.1 hkVtableClassRegistry.h
class hkVtableClassRegistry : public hkReferencedObject
{
	public:
		virtual void registerVtable( const void* vtable, const hkClass* klass );
		virtual const hkClass* getClassFromVtable( const void* vtable );
		virtual const hkClass* getClassFromVirtualInstance( const void* obj ) const;
};

// Havok 2014.1 hkBuiltinTypeRegistry.h
class hkTypeInfoRegistry;
class hkClassNameRegistry;
class hkBuiltinTypeRegistry : public hkReferencedObject
{
	public:
		virtual hkTypeInfoRegistry* getTypeInfoRegistry() = 0;
		virtual hkClassNameRegistry* getClassNameRegistry() = 0;
		virtual hkVtableClassRegistry* getVtableClassRegistry() = 0;
};

// hkSingleton<hkBuiltinTypeRegistry>::s_instance (not in the shared map)
extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

// hkError::messageWarning (not in the shared map)
int hkError_messageWarning(int id, const char* description, const char* file, int line);

// Havok 2014.1 hkProcess.h
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcessHandler;
class hkProcess
{
	public:
		hkProcess( hkBool selectable ) : m_selectable(selectable) {}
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

// Havok 2014.1 hkRemoteObjectProcess.h
class hkRemoteObjectServerSideListener
{
	public:
		virtual ~hkRemoteObjectServerSideListener() {}
		virtual void receiveObjectCallback( hkReferencedObject* object, const hkClass* klass ) = 0;
};

class hkRemoteObjectProcess : public hkReferencedObject, public hkProcess
{
	public:
		virtual void consumeCommand( hkUint8 command );
		virtual int getProcessTag() { return m_tag; }

	protected:
		hkArray<hkRemoteObjectServerSideListener*> m_listeners;
		static int m_tag;
};

// src: PC_PDB_2019 0x141a8f240
void hkRemoteObjectProcess::consumeCommand( hkUint8 command )
{
	switch ( command )
	{
		case hkVisualDebuggerProtocol::HK_LIVE_OBJECT:
		{
			hkSerializeUtil::ErrorDetails errorDetails;
			hkReferencedObject* object = hkObjectSerialize::readObject( m_inStream, errorDetails );
			const hkClass* klass = object ? hkSingleton_hkBuiltinTypeRegistry_s_instance->getVtableClassRegistry()->getClassFromVirtualInstance( object ) : 0;
			if ( object && klass )
			{
				for ( int i = 0; i < m_listeners.getSize(); ++i )
				{
					m_listeners[i]->receiveObjectCallback( object, klass );
				}
				object->removeReference();
			}
			else if ( errorDetails.id != hkSerializeUtil::ErrorDetails::ERRORID_NONE )
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << errorDetails.defaultMessage.cString();
				hkError_messageWarning(0x6345fed, assertBuf, "Process\\hkRemoteObjectProcess.cpp", 92);
			}
			else
			{
				char assertBuf[512];
				hkErrStream ostr(assertBuf, sizeof(assertBuf));
				ostr << "Could not load object from network for unknown reason";
				hkError_messageWarning(0x6345fed, assertBuf, "Process\\hkRemoteObjectProcess.cpp", 96);
			}
			break;
		}
	}
}
