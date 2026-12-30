#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkBufferedStreamWriter.h
class hkBufferedStreamWriter : public hkStreamWriter
{
	public:
		hkBufferedStreamWriter(void* mem, int memSize, hkBool memoryIsString);
		~hkBufferedStreamWriter();
		virtual int write(const void* buf, int nbytes);
		virtual void flush();
		virtual hkBool isOk() const;
		virtual hkBool seekTellSupported() const;
		virtual hkResult seek(int offset, SeekWhence whence);
		virtual int tell() const;
		virtual hkBool isBuffered() const;
		virtual const hkClass* getClassType() const;

	protected:
		hkStreamWriter* m_stream;
		char* m_buf;
		int m_bufSize;
		int m_bufCapacity;
		hkBool m_ownBuffer;
};

// Havok 2014.1 hkOStream.h
// src: PC_PDB_2019 0x14174cc40
hkOstream::hkOstream(void* mem, int memSize, hkBool isString)
{
	m_writer.setAndDontIncrementRefCount(new hkBufferedStreamWriter(mem, memSize, isString));
}
