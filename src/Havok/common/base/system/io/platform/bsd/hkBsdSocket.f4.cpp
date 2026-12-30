// Functions of Havok/common/base/system/io/platform/bsd/hkBsdSocket in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a60830  Havok/common/base/system/io/platform/bsd/hkBsdSocket.cpp:364
namespace ns_hkBsdSocket_listen {
extern "C" {
    __declspec(dllimport) unsigned short __stdcall htons(unsigned short hostshort);
    __declspec(dllimport) int __stdcall setsockopt(unsigned long long s, int level, int optname, const char* optval, int optlen);
    __declspec(dllimport) int __stdcall bind(unsigned long long s, const void* name, int namelen);
    __declspec(dllimport) int __stdcall listen(unsigned long long s, int backlog);
}

struct hkSockAddrIn {
    short sin_family;
    unsigned short sin_port;
    unsigned int sin_addr;
    char sin_zero[8];
};

struct hkBsdSocket : public hkReferencedObject {
    hkUint8 m_pad[0x30];
    unsigned long long m_socket;

    virtual ~hkBsdSocket() {}
    virtual void pad4() {}
    virtual void close() = 0;
    virtual void pad6() {}
    virtual void pad7() {}
    virtual void pad8() {}
    virtual void pad9() {}
    virtual void pad10() {}
    virtual void pad11() {}
    virtual void pad12() {}
    virtual void getLocalAddress(hkStringBuf& hostOut, int& portOut) = 0;

protected:
    hkResult createSocket();

public:
    hkResult listenSocket(int port);
};

hkResult hkBsdSocket::listenSocket(int port) {
    if (createSocket() != HK_SUCCESS) {
        return HK_FAILURE;
    }

    hkSockAddrIn local;
    local.sin_family = 2;
    local.sin_addr = 0;
    local.sin_port = htons((unsigned short)port);

    int option = 1;
    setsockopt(m_socket, 0xffff, 4, (const char*)&option, sizeof(option));

    if (bind(m_socket, &local, sizeof(local)) == -1) {
        close();
        return HK_FAILURE;
    }

    if (listen(m_socket, 2) == -1) {
        close();
        return HK_FAILURE;
    }

    hkStringBuf addrString;
    int portDummy;
    getLocalAddress(addrString, portDummy);

    {
        char reportBuf[512];
        hkErrStream ostr(reportBuf, 512);
        ostr << "Listening on host [" << addrString << "] port " << port;
        hkError::messageReport(-1, reportBuf, "System\\Io\\Platform\\Bsd\\hkBsdSocket.cpp", 0x193);
    }

    return HK_SUCCESS;
}
}   // namespace ns_hkBsdSocket_listen

// @f4 0x141a60a10  Havok/common/base/system/io/platform/bsd/hkBsdSocket.cpp:436
#pragma push_macro("INVALID_SOCKET")
typedef unsigned __int64 SOCKET;
#define INVALID_SOCKET ((SOCKET)(~0))

struct fd_set {
    unsigned int fd_count;
    SOCKET fd_array[64];
};

struct timeval {
    long tv_sec;
    long tv_usec;
};

struct in_addr {
    unsigned int s_addr;
};

struct sockaddr {
    unsigned short sa_family;
    char sa_data[14];
};

struct sockaddr_in {
    short sin_family;
    unsigned short sin_port;
    in_addr sin_addr;
    char sin_zero[8];
};

extern "C" {
    __declspec(dllimport) int __stdcall select(int nfds, fd_set* readfds, fd_set* writefds, fd_set* exceptfds, const timeval* timeout);
    int __stdcall __WSAFDIsSet(SOCKET fd, fd_set* set);
    __declspec(dllimport) SOCKET __stdcall accept(SOCKET s, sockaddr* addr, int* addrlen);
    __declspec(dllimport) unsigned short __stdcall ntohs(unsigned short netshort);
    __declspec(dllimport) char* __stdcall inet_ntoa(in_addr in);
    __declspec(dllimport) int __stdcall setsockopt(SOCKET s, int level, int optname, const char* optval, int optlen);
}

class hkBsdSocket {
public:
    hkUint8 m_pad[0x40];
    SOCKET m_socket; // +0x40

    hkBsdSocket(SOCKET s);

    void* operator new(size_t sz) {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)sz);
    }
    void operator delete(void* p) {}

    hkBsdSocket* pollForNewClient();
};

hkBsdSocket* hkBsdSocket::pollForNewClient() {
    if (m_socket != INVALID_SOCKET) {
        fd_set readFds;
        readFds.fd_count = 1;
        readFds.fd_array[0] = m_socket;

        fd_set exceptFds;
        exceptFds.fd_count = 1;
        exceptFds.fd_array[0] = m_socket;

        timeval tv;
        tv.tv_sec = 0;
        tv.tv_usec = 0;

        if (select((int)m_socket + 1, &readFds, 0, &exceptFds, &tv) > 0 && __WSAFDIsSet(m_socket, &readFds)) {
            sockaddr_in addr;
            int addrLen = sizeof(addr);
            SOCKET s = accept(m_socket, (sockaddr*)&addr, &addrLen);

            hkStringBuf msg;
            msg.printf("Socket got connection from [%s:%d]\n", inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));
            {
                char buf[512];
                hkErrStream err(buf, 512);
                err << msg;
                hkError::messageReport(-1, buf, "System\\Io\\Platform\\Bsd\\hkBsdSocket.cpp", 0x1d6);
            }

            if (s == INVALID_SOCKET) {
            } else {
                int flag = 1;
                setsockopt(s, 6, 1, (const char*)&flag, sizeof(flag));
                return new hkBsdSocket(s);
            }
        }
    }
    return 0;
}
#pragma pop_macro("INVALID_SOCKET")
