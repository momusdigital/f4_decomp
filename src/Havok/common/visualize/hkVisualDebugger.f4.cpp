// Functions of Havok/common/visualize/hkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include "types/hkSocket.h"
#include "types/hkProcessContext.h"

// @f4 0x1419c4de0  Havok/common/visualize/hkVisualDebugger.cpp:29
namespace ns_hkVisualDebugger_ctor {
extern hkError *hkSingleton_hkError_s_instance;
class hkSocket;
class hkProcessContext;
class hkServerProcessHandler;
class hkVtableClassRegistry : public hkReferencedObject {};
struct hkVisualDebuggerClient {
  hkSocket *m_socket;
  hkServerProcessHandler *m_processHandler;
};
struct hkVisualDebuggerTrackedObject {
  void *m_ptr;
  const hkClass *m_class;
  hkUlong m_tag;
};
struct hkStopwatch {
  hkUint64 m_ticks_at_start, m_ticks_total, m_ticks_at_split, m_split_total;
  hkBool m_running_flag;
  int m_num_timings;
  const char *m_name;
  hkStopwatch(const char *name) : m_name(name) {
    m_ticks_at_start = 0;
    m_ticks_total = 0;
    m_ticks_at_split = 0;
    m_split_total = 0;
    m_running_flag = false;
    m_num_timings = 0;
  }
};
class hkProcessRegisterUtil {
public:
  static void registerAllCommonProcesses();
};
class hkVisualDebugger : public hkReferencedObject {
  hkSocket *m_server;
  bool s_SuppressPollForNewClients;
  hkArray<hkVisualDebuggerClient> m_clients;
  hkArray<hkProcessContext *> m_contexts;
  hkArray<hkVisualDebuggerTrackedObject> m_trackedObjects;
  typedef void (*TrackCallback)(void *, const hkClass *, hkBool, hkUlong,
                                void *);
  hkArray<TrackCallback> m_trackCallbacks;
  hkArray<void *> m_trackCallbackHandles;
  const hkVtableClassRegistry *m_classReg;
  hkArray<hkStringPtr> m_defaultProcesses, m_requiredProcesses;
  hkBool m_amTimingFrame;
  hkStopwatch m_frameTimer;
  hkBool m_overrideFrameTimeIfZero;

public:
  hkVisualDebugger(const hkArray<hkProcessContext *> &contexts,
                   const hkVtableClassRegistry *classReg);
  virtual ~hkVisualDebugger();
  void addContext(hkProcessContext *);
  void addDefaultProcess(const char *);
};
// src: PC_PDB_2019 0x1419c4de0
hkVisualDebugger::hkVisualDebugger(const hkArray<hkProcessContext *> &contexts,
                                   const hkVtableClassRegistry *reg)
    : m_server(0), s_SuppressPollForNewClients(false), m_classReg(reg),
      m_amTimingFrame(false), m_frameTimer("Frame Timer"),
      m_overrideFrameTimeIfZero(true) {
  for (int i = 0; i < contexts.getSize(); ++i)
    addContext(contexts[i]);
  hkSingleton_hkError_s_instance->sectionBegin(0x1293adef, "Visual Debugger");
  {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "VDB Server instance has been created";
    hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 37);
  }
  hkProcessRegisterUtil::registerAllCommonProcesses();
  addDefaultProcess("Debug Display");
  addDefaultProcess("Shapes");
  addDefaultProcess("Mouse Picking");
  addDefaultProcess("RemoteObject");
  if (m_classReg)
    m_classReg->addReference();
  hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_ctor

// @f4 0x1419c5010  Havok/common/visualize/hkVisualDebugger.cpp:99

// hkSocket::create (static function pointer, not in the shared map)
extern hkSocket* (*hkSocket_create)();
// hkSingleton<hkError>::s_instance (static member name not in the shared map)
extern hkError* hkSingleton_hkError_s_instance;

// Havok 2014.1 hkVisualDebugger.h
class hkVisualDebugger : public hkReferencedObject
{
	public:
		void serve(int listenPort);

	protected:
		hkSocket* m_server;
};

// src: PC_PDB_2019 0x1419c5010
void hkVisualDebugger::serve(int listenPort)
{
	hkSingleton_hkError_s_instance->sectionBegin(0x1293ade8, "Serving");

	if( m_server == 0 )
	{
		hkResult result = HK_FAILURE;
		m_server = hkSocket_create();
		if( m_server )
		{
			result = m_server->listen(listenPort);
			if( result == HK_SUCCESS )
			{
				char reportBuf[512];
				hkErrStream ostr(reportBuf, sizeof(reportBuf));
				ostr << "Server created and will poll for new client(s) on port " << listenPort << " every frame";
				hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 111);
			}
			else
			{
				m_server->removeReference();
				m_server = 0;
			}
		}
		if( result != HK_SUCCESS )
		{
			char reportBuf[512];
			hkErrStream ostr(reportBuf, sizeof(reportBuf));
			ostr << "Server could not be created, please check that you platform supports sockets with the hkBase library";
			hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 122);
		}
	}
	else
	{
		char reportBuf[512];
		hkErrStream ostr(reportBuf, sizeof(reportBuf));
		ostr << "Server has already been created, only one server allowed per visual debugger instance";
		hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 127);
	}

	hkSingleton_hkError_s_instance->sectionEnd();
}

// @f4 0x1419c51e0  Havok/common/visualize/hkVisualDebugger.cpp:165
namespace ns_hkVisualDebugger_capture_char {
extern hkError *hkSingleton_hkError_s_instance;
class hkFileSystem : public hkReferencedObject {
public:
  virtual void openReader();
  virtual hkRefNew<hkStreamWriter> openWriter(const char *, int) = 0;
};
extern hkFileSystem *hkSingleton_hkFileSystem_s_instance;
extern char str_empty_41[];
class hkSocket;
class hkStreamReader;
class hkServerProcessHandler;
struct hkVisualDebuggerClient {
  hkSocket *m_socket;
  hkServerProcessHandler* m_processHandler;
};
class hkVisualDebugger : public hkReferencedObject {
  char contextState[16];
  hkArray<hkVisualDebuggerClient> m_clients;

protected:
  void createClient(hkSocket *, hkStreamReader *, hkStreamWriter *);

public:
  void capture(const char *captureFilename);
  void createRequiredAndDefaultProcessList(hkVisualDebuggerClient &,
                                           hkStringBuf &);
};
// src: PC_PDB_2019 0x1419c51e0
void hkVisualDebugger::capture(const char *captureFilename) {
  hkSingleton_hkError_s_instance->sectionBegin(0x1293ade7, "Capturing");
  hkRefPtr<hkStreamWriter> writer =
      hkSingleton_hkFileSystem_s_instance->openWriter(captureFilename, 3);
  if (writer && writer->isOk()) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "Capturing simulation state to '" << captureFilename
           << str_empty_41;
      hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 171);
    }
    createClient(0, 0, writer);
    hkVisualDebuggerClient &client = m_clients.back();
    hkStringBuf viewerNames;
    createRequiredAndDefaultProcessList(client, viewerNames);
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << viewerNames.cString();
      hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 182);
    }
  } else {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Capture file '" << captureFilename
         << "' could not be opened for writing";
    hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 186);
  }
  hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_capture_char

// @f4 0x1419c5990  Havok/common/visualize/hkVisualDebugger.cpp:393
namespace ns_hkVisualDebugger_removeDefaultProcess {
// hkVisualDebugger::removeDefaultProcess
// src: PC_PDB_2019 0x1419c5990

extern hkError*   hkSingleton_hkError_s_instance;
extern const char str_cannot_not_be_removed_from_the_default_p[];

class hkVisualDebugger {
public:
    void removeDefaultProcess(const char* processName);

    char                 pad00[0x78];
    hkArray<hkStringPtr> m_defaultProcesses;  // 78
};

void hkVisualDebugger::removeDefaultProcess(const char* processName)
{
    for (int i = 0; i < m_defaultProcesses.getSize(); ++i) {
        if (hkString::strCmp(m_defaultProcesses[i], processName) == 0) {
            m_defaultProcesses.removeAtAndCopy(i);
            return;
        }
    }
    hkSingleton_hkError_s_instance->sectionBegin(0x76565454, "removeDefaultProcess");
    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, sizeof(reportBuf));
        ostr << "The default Process'" << processName << str_cannot_not_be_removed_from_the_default_p;
        hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 0x196);
    }
    hkSingleton_hkError_s_instance->sectionEnd();
}
}   // namespace ns_hkVisualDebugger_removeDefaultProcess

// @f4 0x1419c5f50  Havok/common/visualize/hkVisualDebugger.cpp:337
namespace ns_hkVisualDebugger_step {
extern "C" hkUint64 hkStopwatch_getTickCounter();
extern "C" hkUint64 hkStopwatch_getTicksPerSecond();

class hkStopwatch {
public:
    hkUint64 m_ticks_at_start;  // +0x00
    hkUint64 m_running_total;   // +0x08
    hkUint64 m_ticks_at_split;  // +0x10
    hkUint64 m_split_total;     // +0x18
    bool m_running_flag;        // +0x20
    int m_num_timings;          // +0x24

protected:
    static float divide64(hkUint64 a, hkUint64 b);

public:
    inline hkUint64 getElapsedTicks() const {
        hkUint64 t = m_running_total;
        if (m_running_flag) {
            t += hkStopwatch_getTickCounter() - m_ticks_at_start;
        }
        return t;
    }

    inline float getElapsedSeconds() const {
        return divide64(getElapsedTicks(), hkStopwatch_getTicksPerSecond());
    }

    inline void stop() {
        hkUint64 now = hkStopwatch_getTickCounter();
        m_running_flag = false;
        m_running_total += now - m_ticks_at_start;
        m_split_total += now - m_ticks_at_split;
        ++m_num_timings;
    }

    inline void reset() {
        m_ticks_at_start = 0;
        m_running_total = 0;
        m_ticks_at_split = 0;
        m_split_total = 0;
        m_num_timings = 0;
    }

    inline void start() {
        m_running_flag = true;
        m_ticks_at_start = hkStopwatch_getTickCounter();
        m_ticks_at_split = m_ticks_at_start;
    }
};

class hkVdbError {
public:
    virtual ~hkVdbError() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual void p5() {}
    virtual void p6() {}
    virtual void p7() {}
    virtual void p8() {}
    virtual void p9() {}
    virtual void sectionBegin(int id, const char* name) = 0; // +0x50
    virtual void sectionEnd() = 0;                            // +0x58
};

extern hkVdbError* hkSingleton_hkError_s_instance;

class hkProcessHandler {
public:
    virtual ~hkProcessHandler() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual bool isOk() const { return false; } // +0x28
    virtual void p6() {}
    virtual void step(float frameTimeMs) {} // +0x38
};

class hkServerProcessHandler {
public:
    hkUint8 m_pad[0x18];
    hkProcessHandler* m_handler; // wait: secondary base at +0x18
};

struct hkVdbProcessHandler : public hkReferencedObject {
    hkUint8 m_pad[8];
    hkProcessHandler m_iface; // +0x18
};

struct hkVdbClient {
    void* m_socket;
    hkVdbProcessHandler* m_handler;
};

static inline float hkFabsF(float r) {
    __m128i v = _mm_castps_si128(_mm_load_ss(&r));
    v = _mm_slli_epi32(v, 1);
    v = _mm_srli_epi32(v, 1);
    return _mm_cvtss_f32(_mm_castsi128_ps(v));
}

class hkVisualDebugger {
public:
    virtual ~hkVisualDebugger() {}
    virtual void p1() {}
    virtual void p2() {}
    virtual void p3() {}
    virtual void p4() {}
    virtual void pollForNewClients() = 0; // +0x28

    hkUint8 m_pad0[0x18];
    hkArray<hkVdbClient> m_clients;       // +0x20
    hkUint8 m_pad1[0x68];
    bool m_useDefaultTimer;               // +0x98
    hkStopwatch m_frameTimer;             // +0xa0
    hkUint8 m_pad2[0x08];
    bool m_suppressTimerWarning;          // +0xd0

protected:
    void writeStep(int clientIndex, float frameTimeMs);
    void deleteClient(int clientIndex);
public:
    void step(float frameTimeInMs);
};

void hkVisualDebugger::step(float frameTimeInMs) {
    float timeMs = 16.0f;
    if (m_useDefaultTimer) {
        timeMs = m_frameTimer.getElapsedSeconds() * 1000.0f;
        m_frameTimer.stop();
    }
    m_useDefaultTimer = true;
    if (hkFabsF(frameTimeInMs) > 1.1920928955078125e-07f || !m_suppressTimerWarning) {
        timeMs = frameTimeInMs;
    }

    pollForNewClients();

    for (int i = m_clients.getSize() - 1; i >= 0; --i) {
        hkVdbClient* clients = m_clients.begin();
        if (clients[i].m_handler->m_iface.isOk()) {
            clients[i].m_handler->m_iface.step(timeMs);
            writeStep(i, timeMs);
        }
        if (!clients[i].m_handler->m_iface.isOk()) {
            hkSingleton_hkError_s_instance->sectionBegin(0x76e3a642, "Client Dies");
            {
                char buf[512];
                hkErrStream err(buf, 512);
                err << "Client has died, cleaning up (host name not available at present)";
                hkError::messageReport(-1, buf, "hkVisualDebugger.cpp", 0x170);
            }
            hkSingleton_hkError_s_instance->sectionEnd();
            deleteClient(i);
        }
    }

    if (m_useDefaultTimer) {
        m_frameTimer.reset();
        m_frameTimer.start();
    }
}
}   // namespace ns_hkVisualDebugger_step

// @f4 0x1419c61a0  Havok/common/visualize/hkVisualDebugger.cpp:299
namespace ns_hkVisualDebugger_pollForNewClients {
// Minimal Havok stand-ins. Field offsets and the virtual slot come from the
// original type layout; only members used by this function are modelled.
// src: PC_PDB_2019 0x1419c61a0

extern "C" unsigned __int64 hkStopwatch_getTickCounter();

class hkStreamReader { public: char m_firstByte; };
class hkStreamWriter { public: char m_firstByte; };




class hkStopwatch {
public:
    static unsigned __int64 getTicksPerSecond() { return hkStopwatch_getTickCounter(); }

    void stop() {
        if (m_running) {
            const unsigned __int64 now = getTicksPerSecond();
            const unsigned __int64 totalDelta = now - m_startTicks;
            const unsigned __int64 elapsedDelta = now - m_stopTicks;
            m_running = false;
            m_totalTicks += totalDelta;
            m_elapsedTicks += elapsedDelta;
            ++m_numFrames;
        }
    }

    void start() {
        m_running = true;
        const unsigned __int64 now = getTicksPerSecond();
        m_startTicks = now;
        m_stopTicks = now;
    }

    unsigned __int64 m_startTicks;    // +0x00
    unsigned __int64 m_totalTicks;    // +0x08
    unsigned __int64 m_stopTicks;     // +0x10
    unsigned __int64 m_elapsedTicks;  // +0x18
    bool m_running;                   // +0x20
    int m_numFrames;                  // +0x24
};

class hkSocket {
public:
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void isOk() = 0;
    virtual void close() = 0;
    virtual void read() = 0;
    virtual void write() = 0;
    virtual void connect() = 0;
    virtual void listen() = 0;
    virtual void asyncSelect() = 0;
    virtual void canRead() = 0;
    virtual hkSocket* accept() = 0;      // vtable +0x60

    hkStreamReader* getReader() { return &m_reader; }
    hkStreamWriter* getWriter() { return &m_writer; }

    char m_pad0[8];                    // +0x08
    hkStreamReader m_reader;           // +0x10
    char m_pad1[0x17];                 // +0x18
    hkStreamWriter m_writer;           // +0x28
};

class hkVisualDebugger {
public:
    virtual void pollForNewClients();  // src: PC_PDB_2019 0x1419c61a0

protected:
    void createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer);

private:
    char m_basePad[8];                         // +0x08
    hkSocket* m_server;                        // +0x10
    bool s_SuppressPollForNewClients;          // +0x18
    char m_clientsPad[0x98 - 0x19];            // +0x19 .. +0x98
    bool m_amTimingFrame;                      // +0x98
    char m_timerPad[0xa0 - 0x99];              // +0x99 .. +0xa0
    hkStopwatch m_frameTimer;                  // +0xa0
};

// src: PC_PDB_2019 0x1419c61a0
void hkVisualDebugger::pollForNewClients()
{
    if (s_SuppressPollForNewClients)
    {
        return;
    }

    if (m_amTimingFrame)
    {
        m_frameTimer.stop();
    }

    if (m_server)
    {
        hkSocket* newClient = m_server->accept();
        if (newClient)
        {
            {
                char reportBuf[0x200];
                hkErrStream ostr(reportBuf, sizeof(reportBuf));
                ostr << "A new network client has been received (host name not available at present)";
                hkError::messageReport(-1, reportBuf, "hkVisualDebugger.cpp", 0x138);
            }
            createClient(newClient, newClient->getReader(), newClient->getWriter());
        }
    }

    if (m_amTimingFrame)
    {
        m_frameTimer.start();
    }
}
}   // namespace ns_hkVisualDebugger_pollForNewClients

// @f4 0x1419c62b0  Havok/common/visualize/hkVisualDebugger.cpp:52
namespace ns_hkVisualDebugger_dtor {

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};




template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void clear() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        m_size = 0;
    }

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};


struct hkVdbClient {
    uint8_t unk00[0x10];
};

struct hkVdbProcess {
    uint8_t unk00[0x18];
};

class hkVisualDebugger : public hkReferencedObject {
public:
    void shutdown();
    virtual ~hkVisualDebugger();

    uint8_t unk10[0x10];
    hkPodArray<hkVdbClient> m_clients;
    hkPodArray<hkProcessContext*> m_contexts;
    hkPodArray<hkVdbProcess> m_trackedObjects;
    hkPodArray<void*> m_trackedObjectListeners;
    hkPodArray<void*> m_processHandlers;
    hkReferencedObject* m_trackNode;
    hkObjArray<hkStringPtr> m_defaultProcesses;
    hkObjArray<hkStringPtr> m_overrideProcesses;
};

// src: PC_PDB_2019 0x1419c62b0
hkVisualDebugger::~hkVisualDebugger() {
    shutdown();
    for (int i = 0; i < m_contexts.m_size; ++i) {
        m_contexts.m_data[i]->setOwner(0);
    }
    m_defaultProcesses.clear();
    m_overrideProcesses.clear();
    if (m_trackNode) {
        m_trackNode->removeReference();
    }
}
}   // namespace ns_hkVisualDebugger_dtor

// @f4 0x1419c6650  Havok/common/visualize/hkVisualDebugger.cpp:483
namespace ns_hkVisualDebugger_getCurrentProcessByName {
// src: PC_PDB_2019 0x1419c6650

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename Allocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~hkArray() {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator_s_alloc;
            alloc.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
    }
};

class hkProcess {
public:
    virtual ~hkProcess();
    virtual int getProcessTag();
};

class hkProcessFactory {
public:
    int getProcessId(const char* name);
};

extern "C" hkProcessFactory* hkSingleton_hkProcessFactory_s_instance;

class hkVisualDebugger {
public:
    hkProcess* getCurrentProcessByName(const char* name) const;
    void getCurrentProcesses(hkArray<hkProcess*, hkContainerHeapAllocator>& processes) const;
};

hkProcess* hkVisualDebugger::getCurrentProcessByName(const char* name) const {
    int pid = hkSingleton_hkProcessFactory_s_instance->getProcessId(name);
    if (pid != -1) {
        hkArray<hkProcess*, hkContainerHeapAllocator> processes;
        getCurrentProcesses(processes);
        for (int i = 0; i < processes.m_size; ++i) {
            if (processes.m_data[i]->getProcessTag() == pid) {
                return processes.m_data[i];
            }
        }
    }
    return 0;
}
}   // namespace ns_hkVisualDebugger_getCurrentProcessByName

// @f4 0x1419c6a70  Havok/common/visualize/hkVisualDebugger.cpp:254
namespace ns_hkVisualDebugger_createClient {
class hkSocket;
class hkStreamReader;
class hkProcessContext;
class hkDisplaySerializeIStream;
class hkDisplaySerializeOStream;
class hkDebugDisplayHandler;
class hkProcess;
class hkProcessHandler;
class hkCommandRouter;
class hkServerProcessHandler;

struct hkVisualDebuggerClient
{
	hkSocket* m_socket;
	hkServerProcessHandler* m_processHandler;
};

struct hkVisualDebuggerTrackedObject
{
	void* m_ptr;
	const hkClass* m_class;
	hkUlong m_tag;
};

typedef void (__cdecl* hkVisualDebuggerTrackedObjectCallback)(void* ptr, const hkClass* klass, hkBool wasAdded,
															 hkUlong tagId, void* userCallbackHandle);

struct __declspec(align(8)) hkStopwatch
{
	char m_data[0x30];
};

class hkProcess
{
public:
	enum ProcessType
	{
		PROCESS_TYPE_UNKNOWN
	};

	virtual ~hkProcess() {}
	virtual int getProcessTag();
	virtual ProcessType getType();
	virtual void getConsumableCommands(hkUint8*& commands, int& numCommands);
	virtual void consumeCommand(hkUint8 command);
	virtual bool isOk();
	virtual void init();
	virtual void step(float frameTimeInMs);

	hkBool m_selectable;
	hkDisplaySerializeIStream* m_inStream;
	hkDisplaySerializeOStream* m_outStream;
	hkDebugDisplayHandler* m_displayHandler;
	hkProcessHandler* m_processHandler;
};

class hkProcessHandler
{
public:
	virtual ~hkProcessHandler() {}
	virtual hkResult registerProcess(const char* name, int id);
	virtual int getProcessId(const char* name);
	virtual const char* getProcessName(int id);
	virtual hkProcess* getProcessByName(const char* name);
	virtual void getProcessesByType(int type, hkArray<hkProcess*>& processes);
	virtual hkResult selectProcess(int id);
	virtual hkResult createProcess(int id);
	virtual hkResult deleteProcess(int id);
};

class hkCommandRouter : public hkReferencedObject
{
};

class hkServerProcessHandler : public hkReferencedObject, public hkProcessHandler, public hkProcess
{
public:
	hkServerProcessHandler(hkArray<hkProcessContext*>& contexts, hkStreamReader* inStream,
						   hkStreamWriter* outStream);

	hkResult registerAllAvailableProcesss();

protected:
	hkCommandRouter m_commandRouter;
	hkArray<hkProcess*> m_processList;
	hkArray<hkProcessContext*> m_contexts;
	char m_padding[24];
};

class hkVersionReporter
{
public:
	static hkResult sendStructureLayout(hkStreamWriter* writer);
	static hkResult sendVersionInformation(hkStreamWriter* writer);
};

class hkVisualDebugger : public hkReferencedObject
{
public:
	virtual ~hkVisualDebugger() {}
	virtual void step(float frameTimeInMs = 0) {}
	virtual void pollForNewClients() {}

protected:
	void deleteClient(int i);
	void createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer);
	void writeStep(int i, float t);

	hkSocket* m_server;
	bool s_SuppressPollForNewClients;
	hkArray<hkVisualDebuggerClient, hkContainerHeapAllocator> m_clients;
	hkArray<hkProcessContext*, hkContainerHeapAllocator> m_contexts;
	hkArray<hkVisualDebuggerTrackedObject, hkContainerHeapAllocator> m_trackedObjects;
	hkArray<hkVisualDebuggerTrackedObjectCallback, hkContainerHeapAllocator> m_trackCallbacks;
	hkArray<void*, hkContainerHeapAllocator> m_trackCallbackHandles;
	const hkVtableClassRegistry* m_classReg;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_defaultProcesses;
	hkArray<hkStringPtr, hkContainerHeapAllocator> m_requiredProcesses;
	hkBool m_amTimingFrame;
	hkStopwatch m_frameTimer;
	hkBool m_overrideFrameTimeIfZero;
};

// src: PC_PDB_2019 0x1419c6a70
void hkVisualDebugger::createClient(hkSocket* socket, hkStreamReader* reader, hkStreamWriter* writer)
{
	if (writer != NULL)
	{
		hkVersionReporter::sendStructureLayout(writer);
		hkVersionReporter::sendVersionInformation(writer);
	}

	hkVisualDebuggerClient* client = m_clients.expandBy(1);
	client->m_socket = socket;

	hkServerProcessHandler* processHandler = static_cast<hkServerProcessHandler*>(
		hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkServerProcessHandler)));
	if (processHandler != NULL)
	{
		processHandler = new (processHandler) hkServerProcessHandler(m_contexts, reader, writer);
	}
	client->m_processHandler = processHandler;

	client->m_processHandler->registerAllAvailableProcesss();

	for (int i = 0; i < m_requiredProcesses.getSize(); ++i)
	{
		int processId = client->m_processHandler->getProcessId(m_requiredProcesses[i].cString());
		if (processId >= 0)
		{
			client->m_processHandler->createProcess(processId);
			client->m_processHandler->selectProcess(processId);
		}
	}

	for (int i = 0; i < m_defaultProcesses.getSize(); ++i)
	{
		int processId = client->m_processHandler->getProcessId(m_defaultProcesses[i].cString());
		if (processId >= 0 && m_requiredProcesses.indexOf(m_defaultProcesses[i]) == -1)
		{
			client->m_processHandler->selectProcess(processId);
		}
	}

	writeStep(m_clients.getSize() - 1, 0.0f);
}
}   // namespace ns_hkVisualDebugger_createClient

// @f4 0x1419c7b50  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_expandOne {

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;


class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};


template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c7b50
template <>
hkStringPtr& hkArray<hkStringPtr, hkContainerHeapAllocator>::expandOne()
{
    const int capacityMask = 0x3fffffff;
    if (m_size == (m_capacityAndFlags & capacityMask))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkStringPtr));
    new (m_data + m_size) hkStringPtr;
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_expandOne
