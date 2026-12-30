typedef unsigned __int64 SOCKET;
extern "C" {
__declspec(dllimport) int __stdcall recv(SOCKET socket, char *buffer, int count,
                                         int flags);
__declspec(dllimport) unsigned long __stdcall ntohl(unsigned long netlong);
__declspec(dllimport) int __stdcall WSAGetLastError();
}
enum SocketError {
  WSAEINTR = 10004,
  WSAENETRESET = 10052,
  WSAECONNRESET = 10054,
  WSAETIMEDOUT = 10060
};

namespace hkbInternal {
namespace hks {

class Debugger;
class netTransport {
public:
  virtual ~netTransport();
  virtual int Receive(unsigned __int64 &len, char *&data) = 0;
  virtual int Send(unsigned __int64 len, const char *data) = 0;
  virtual int Poll(int msTimeout) = 0;
  virtual int CheckForNewClient() = 0;
  virtual void Shutdown() = 0;
  virtual int Disconnect() = 0;

protected:
  void testBufferOverFlow(unsigned __int64 reqSize, bool copyContents);
  Debugger *m_parent;
  int m_status;
  char *m_recvBuffer;
  unsigned __int64 m_recvBufferSize;
  bool m_haveDataOnSock;
};

class netTransportTCPIP : public netTransport {
public:
  virtual int Receive(unsigned __int64 &len, char *&data);

private:
  SOCKET m_sock;
  int m_port;
  int m_errorCode;
};

struct PacketHeader {
  unsigned __int64 type;
  unsigned __int64 length;
};

static inline unsigned __int64 NetworkToHost64(unsigned __int64 value) {
  union {
    unsigned __int64 whole;
    unsigned long words[2];
  } converted;
  converted.whole = value;
  converted.words[0] = ntohl(static_cast<unsigned long>(value >> 32));
  converted.words[1] = ntohl(static_cast<unsigned long>(value));
  return converted.whole;
}

// src: PC_PDB_2019 0x141a143a0
int netTransportTCPIP::Receive(unsigned __int64 &len, char *&data) {
  PacketHeader packHeader;
  if (recv(m_sock, reinterpret_cast<char *>(&packHeader), sizeof(packHeader), 0) <
      static_cast<int>(sizeof(PacketHeader)))
    return Disconnect();
  const unsigned __int64 size = NetworkToHost64(packHeader.length);
  testBufferOverFlow(size, false);
  unsigned __int64 received = 0;
  while (received < size) {
    const int count = recv(m_sock, m_recvBuffer + received,
                           static_cast<int>(size - received), 0);
    if (count <= 0) {
      const int error = WSAGetLastError();
      switch (error) {
      case 0:
      case WSAEINTR:
      case WSAENETRESET:
      case WSAECONNRESET:
      case WSAETIMEDOUT:
        return Disconnect();
      }
      Shutdown();
      return Disconnect();
    }
    received += count;
  }
  if (received != size)
    return Disconnect();
  len = received;
  data = m_recvBuffer;
  return 0;
}
} // namespace hks
} // namespace hkbInternal
