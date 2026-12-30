// Functions of Havok/common/visualize/hkServerProcessHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkMultiMap.h"
#include "types/hkProcessContext.h"
#include "types/hkProcessHandler.h"
#include "types/hkStreamReader.h"

// @f4 0x141a77390  Havok/common/visualize/hkServerProcessHandler.cpp:18
namespace ns_hkServerProcessHandler_ctor {
class hkDisplaySerializeIStream : public hkReferencedObject {
  char streamState[0x20 - sizeof(hkReferencedObject)];

public:
  hkDisplaySerializeIStream(hkStreamReader *);
};
class hkDisplaySerializeOStream : public hkReferencedObject {
  char streamState[0x20 - sizeof(hkReferencedObject)];

public:
  hkDisplaySerializeOStream(hkStreamWriter *);
};
class hkDebugDisplayHandler {
public:
  virtual ~hkDebugDisplayHandler();
};
class hkProcess {
public:
  virtual ~hkProcess();
  bool m_selectable;
  hkDisplaySerializeIStream *m_inStream;
  hkDisplaySerializeOStream *m_outStream;
  hkDebugDisplayHandler *m_displayHandler;
  hkProcessHandler *m_processHandler;
  hkProcess(bool selectable) : m_selectable(selectable) {}
};
class hkServerDebugDisplayHandler : public hkReferencedObject,
                                    public hkProcess,
                                    public hkDebugDisplayHandler {
  char displayState[0x98 - 0x48];

public:
  hkServerDebugDisplayHandler(hkDisplaySerializeOStream *,
                              hkDisplaySerializeIStream *);
};
template <class K, class V, class Ops, class Alloc> class hkMultiMap {
  void *m_elem;
  int m_numElems, m_hashMod;

public:
  hkMultiMap();
};
class hkCommandRouter : public hkReferencedObject {
  hkMultiMap<hkUlong, hkUlong, hkMultiMapOperations<hkUlong>,
             hkContainerHeapAllocator>
      m_handlers;

public:
  virtual ~hkCommandRouter();
  void registerProcess(hkProcess *);
};
class hkServerProcessHandler : public hkReferencedObject,
                               public hkProcessHandler,
                               public hkProcess {
  hkCommandRouter m_commandRouter;
  void *m_context;
  hkArray<hkProcess *> m_processes;
  hkArray<hkProcessContext *> m_contexts;

public:
  virtual ~hkServerProcessHandler();
  hkServerProcessHandler(hkArray<hkProcessContext *> &contexts,
                         hkStreamReader *reader, hkStreamWriter *writer);
};
hkServerProcessHandler::hkServerProcessHandler(
    hkArray<hkProcessContext *> &contexts, hkStreamReader *inStream,
    hkStreamWriter *outStream)
    : hkProcess(false) {
  m_commandRouter.registerProcess(this);
  m_contexts = contexts;
  m_inStream = inStream ? new hkDisplaySerializeIStream(inStream) : 0;
  m_outStream = outStream ? new hkDisplaySerializeOStream(outStream) : 0;
  hkServerDebugDisplayHandler *display =
      new hkServerDebugDisplayHandler(m_outStream, m_inStream);
  m_displayHandler = display;
  m_commandRouter.registerProcess(display);
  m_processHandler = this;
}
}   // namespace ns_hkServerProcessHandler_ctor
