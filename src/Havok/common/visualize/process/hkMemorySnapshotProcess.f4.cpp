// Functions of Havok/common/visualize/process/hkMemorySnapshotProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a8eda0  Havok/common/visualize/process/hkMemorySnapshotProcess.cpp:37
// Havok 2014.1 hkOArchive.h
class hkOArchive : public hkReferencedObject
{
public:
    hkStreamWriter* getStreamWriter();
    hkBool isOk() const;
};

// Havok 2014.1 hkDisplaySerializeOStream.h
class hkDisplaySerializeOStream : public hkOArchive
{
};

class hkDisplaySerializeIStream;
class hkDebugDisplayHandler;

// Havok 2014.1 hkVdbCommandWriter.h
class hkVdbCommandWriter : public hkStreamWriter
{
public:
    hkVdbCommandWriter(hkStreamWriter* writer, hkUint8 command, hkUint32 size = 2048);
    virtual void flush();
    ~hkVdbCommandWriter();
    virtual hkBool isOk() const;
    virtual int write(const void* buf, int nbytes);

protected:
    hkArray<char>::Debug m_buffer;
    hkStreamWriter* m_writer;
    int m_writePos;
    hkUint8 m_command;
};

// Havok 2014.1 hkVisualDebuggerProtocol.h
namespace hkVisualDebuggerProtocol
{
    enum ServerToClientCommands
    {
        MEMORY_SNAPSHOT = 0xD1
    };
}

// Havok 2014.1 hkTrackerScanSnapshot.h
class hkTrackerScanSnapshot : public hkReferencedObject
{
};

// Havok 2014.1 hkTrackerSnapshotUtil.h
class hkTrackerSnapshotUtil
{
public:
    static hkTrackerScanSnapshot* __cdecl createSnapshot();
};

// Havok 2014.1 hkVdbStreamReportUtil.h
class hkVdbStreamReportUtil
{
public:
    static void __cdecl generateReport(const hkTrackerScanSnapshot* scanSnapshot, hkOstream& stream);
};

class hkProcess;

// Havok 2014.1 hkProcessHandler.h
class hkProcessHandler
{
public:
    virtual ~hkProcessHandler() {}
    virtual hkResult registerProcess(const char* name, int id) = 0;
    virtual int getProcessId(const char* name) = 0;
    virtual const char* getProcessName(int id) = 0;
    virtual hkProcess* getProcessByName(const char* name) = 0;
    virtual void getProcessesByType(int type, hkArray<hkProcess*>& processes) = 0;
    virtual hkResult selectProcess(int id) = 0;
    virtual hkResult createProcess(int id) = 0;
    virtual hkResult deleteProcess(int id) = 0;
};

// Havok 2014.1 hkProcess.h
class hkProcess
{
public:
    enum ProcessType
    {
        HK_PROCESS_TYPE_UNKNOWN = -1,
        HK_PROCESS_TYPE_BEHAVIOR = 1,
    };

    hkProcess(hkBool selectable) : m_selectable(selectable) {}
    virtual ~hkProcess() {}
    virtual int getProcessTag() = 0;
    virtual ProcessType getType() const { return HK_PROCESS_TYPE_UNKNOWN; }

    hkBool m_selectable;
    hkDisplaySerializeIStream* m_inStream;
    hkDisplaySerializeOStream* m_outStream;
    hkDebugDisplayHandler* m_displayHandler;
    hkProcessHandler* m_processHandler;

    virtual void getConsumableCommands(hkUint8*& commands, int& numCommands) { commands = 0; numCommands = 0; }
    virtual void consumeCommand(hkUint8 command) {}
    virtual bool isOk() { return m_outStream && m_outStream->isOk(); }
    virtual void init() {}
    virtual void step(hkReal frameTimeInMs) {}
};

// Havok 2014.1 hkMemorySnapshotProcess.h
class hkMemorySnapshotProcess : public hkReferencedObject, public hkProcess
{
public:
    virtual int getProcessTag();
    virtual void step(hkReal frameTimeInMs);

};

extern int hkMemorySnapshotProcess_m_tag;   // hkMemorySnapshotProcess::m_tag (static member name not in the symbol map)

// Sends one memory snapshot report to the VDB, then removes this process.
// src: PC_PDB_2019 0x141a8eda0
void hkMemorySnapshotProcess::step(hkReal frameTimeInMs)
{
    if (m_outStream)
    {
        hkVdbCommandWriter writer(m_outStream->getStreamWriter(), hkVisualDebuggerProtocol::MEMORY_SNAPSHOT);
        hkOstream stream(&writer);

        hkTrackerScanSnapshot* snapshot = hkTrackerSnapshotUtil::createSnapshot();
        hkVdbStreamReportUtil::generateReport(snapshot, stream);
        snapshot->removeReference();
    }

    if (m_processHandler)
    {
        m_processHandler->deleteProcess(hkMemorySnapshotProcess_m_tag);
    }
}
