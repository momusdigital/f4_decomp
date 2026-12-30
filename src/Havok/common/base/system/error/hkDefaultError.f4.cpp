// Functions of Havok/common/base/system/error/hkDefaultError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141997440  Havok/common/base/system/error/hkDefaultError.cpp:65
// Havok 2014.1 hkStackTracer.h, only what this function uses.
class hkStackTracer
{
	public:

		hkStackTracer();
		virtual ~hkStackTracer();

		typedef void (__cdecl *printFunc)(const char*, void* context);

		void dumpStackTrace( const hkUlong* trace, int numtrace, printFunc pfunc, void* context=0 ) const;
		int getStackTrace( hkUlong* trace, int maxtrace, int framesToSkip = 0 );
};

// Havok 2014.1 hkDefaultError.h, only what this function uses.
class hkDefaultError : public hkError
{
	protected:

		virtual void showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace=true);

	public:

		hkPointerMap<int, int> m_disabledAssertIds;
		hkArray<int> m_sectionIds;
		hkErrorReportFunction m_errorFunction;
		void* m_errorObject;
		hkError::Message m_minimumMessageLevel;
};

// Formats one error message, sends it to the report function, then optionally a stack trace.
// src: PC_PDB_2019 0x141997440
void hkDefaultError::showMessage(const char* what, int id, const char* desc, const char* file, int line, hkBool stackTrace)
{
	char buffer[0x2000];

	if ( id == 0 && file == 0 )
	{
		hkString::snprintf(buffer, sizeof(buffer), "%s", desc);
	}
	else if ( id == 0 || id == -1 )
	{
		hkString::snprintf(buffer, sizeof(buffer), "%s(%d): %s: %s", file, line, what, desc);
	}
	else
	{
		hkString::snprintf(buffer, sizeof(buffer), "%s(%d): [0x%08X] %s: %s", file, line, id, what, desc);
	}
	buffer[sizeof(buffer) - 1] = 0;

	(*m_errorFunction)(buffer, m_errorObject);

	if ( stackTrace )
	{
		hkStackTracer tracer;
		hkUlong trace[128];
		int ntrace = tracer.getStackTrace(trace, 128);
		if ( ntrace > 2 )
		{
			(*m_errorFunction)("Stack trace is:\n", m_errorObject);
			// first two frames are in this file
			tracer.dumpStackTrace(trace + 2, ntrace - 2, m_errorFunction, m_errorObject);
		}
	}
}
