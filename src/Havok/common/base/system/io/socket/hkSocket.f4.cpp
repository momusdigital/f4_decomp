// Functions of Havok/common/base/system/io/socket/hkSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkSeekableStreamReader.h"
#include "types/hkStreamReader.h"

// @f4 0x141997700  Havok/common/base/system/io/socket/hkSocket.cpp:160


// hkSocket::s_platformNetInitialized (not in the shared map)
extern hkBool hkSocket_s_platformNetInitialized;
// hkSocket::s_platformNetInit (not in the shared map)
extern void (__cdecl *hkSocket_s_platformNetInit)(void);

// Havok 2014.1 hkSocket.h
class hkSocket : public hkReferencedObject
{
	public:
		enum SOCKET_EVENTS
		{
			SOCKET_NOEVENTS = 0,
			SOCKET_CAN_READ = 1,
			SOCKET_CAN_WRITE = 2,
			SOCKET_CONNECT = 4,
			SOCKET_CLOSED = 8,
			SOCKET_ALLEVENTS = 0xff
		};

		virtual hkBool isOk() const = 0;
		virtual void close() = 0;
		virtual int read( void* buf, int nbytes) = 0;
		virtual int write( const void* buf, int nbytes) = 0;
		virtual hkResult connect( const char* remote, int port) = 0;
		virtual hkResult listen(int port) = 0;
		virtual hkResult asyncSelect(void* notificationHandle, hkUint32 message, SOCKET_EVENTS events);
		virtual bool canRead() { return false; }
		virtual hkSocket* pollForNewClient() = 0;
		virtual void getAddress( hkStringBuf& hostOut, int& portOut ) const;

	protected:
		hkSocket();

	private:
		class ReaderAdapter : public hkStreamReader
		{
			public:
				ReaderAdapter() : m_socket(0) { }
				virtual int read( void* buf, int nbytes );
				virtual hkBool isOk() const;

				hkSocket* m_socket;
		};

		class WriterAdapter : public hkStreamWriter
		{
			public:
				WriterAdapter() : m_socket(0) { }
				virtual int write( const void* buf, int nbytes );
				virtual hkBool isOk() const;

				hkSocket* m_socket;
		};

		ReaderAdapter m_reader;
		WriterAdapter m_writer;
};

// src: PC_PDB_2019 0x141997700
hkSocket::hkSocket()
{
	m_reader.m_socket = this;
	m_writer.m_socket = this;
	if ( hkSocket_s_platformNetInitialized == false && hkSocket_s_platformNetInit )
	{
		hkSocket_s_platformNetInit();
		hkSocket_s_platformNetInitialized = true;
	}
}
