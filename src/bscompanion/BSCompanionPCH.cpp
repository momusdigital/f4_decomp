// Functions of bscompanion/BSCompanionPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aecaa0  bscompanion/BSCompanionPCH.cpp:13
namespace ns_init_iKeepAliveSendDelayMs {
// src: PC_PDB_2019 0x142aecaa0: iKeepAliveSendDelayMs. One definition, two functions: its dynamic initializer 0x142aecaa0 and its atexit
// destructor 0x142bfd1d0.
SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);
}   // namespace ns_init_iKeepAliveSendDelayMs

// @f4 0x142aecb00  bscompanion/BSCompanionPCH.cpp:16
namespace ns_init_iMaxIncomingMessageSize {
// src: PC_PDB_2019 0x142aecb00: iMaxIncomingMessageSize. One definition, two functions: its dynamic initializer 0x142aecb00 and its atexit
// destructor 0x142bfd210.
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
}   // namespace ns_init_iMaxIncomingMessageSize

// @f4 0x142aecb60  bscompanion/BSCompanionPCH.cpp:17
namespace ns_init_iReceiveBufferInitialSize {
// src: PC_PDB_2019 0x142aecb60: iReceiveBufferInitialSize. One definition, two functions: its dynamic initializer 0x142aecb60 and its atexit
// destructor 0x142bfd250.
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
}   // namespace ns_init_iReceiveBufferInitialSize

// @f4 0x142aecbc0  bscompanion/BSCompanionPCH.cpp:19
namespace ns_init_iSmartglassReceiveTimeoutMs {
// src: PC_PDB_2019 0x142aecbc0: iSmartglassReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecbc0 and its atexit
// destructor 0x142bfd290.
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
}   // namespace ns_init_iSmartglassReceiveTimeoutMs

// @f4 0x142aecc20  bscompanion/BSCompanionPCH.cpp:21
namespace ns_init_iSocketAcceptTimeoutMs {
// src: PC_PDB_2019 0x142aecc20: iSocketAcceptTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc20 and its atexit
// destructor 0x142bfd2d0.
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
}   // namespace ns_init_iSocketAcceptTimeoutMs

// @f4 0x142aecc80  bscompanion/BSCompanionPCH.cpp:23
namespace ns_init_iSocketReceiveTimeoutMs {
// src: PC_PDB_2019 0x142aecc80: iSocketReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc80 and its atexit
// destructor 0x142bfd310.
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
}   // namespace ns_init_iSocketReceiveTimeoutMs

// @f4 0x142aecce0  bscompanion/BSCompanionPCH.cpp:22
namespace ns_init_iSocketSendTimeoutMs {
// src: PC_PDB_2019 0x142aecce0: iSocketSendTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecce0 and its atexit
// destructor 0x142bfd350.
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
}   // namespace ns_init_iSocketSendTimeoutMs

// @f4 0x142bfd190
// src: PC_PDB_2019 0x142aeca30: fKeepAliveReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aeca30 and its atexit
// destructor 0x142bfd190.
SettingT<INISettingCollection> fKeepAliveReceiveTimeoutMs("fKeepAliveReceiveTimeoutMs:Companion", 10000.0f);

// @f4 0x142bfd1d0
// src: PC_PDB_2019 0x142aecaa0: iKeepAliveSendDelayMs. One definition, two functions: its dynamic initializer 0x142aecaa0 and its atexit
// destructor 0x142bfd1d0.
SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);

// @f4 0x142bfd210
namespace ns_atexit_iMaxIncomingMessageSize {
// src: PC_PDB_2019 0x142aecb00: iMaxIncomingMessageSize. One definition, two functions: its dynamic initializer 0x142aecb00 and its atexit
// destructor 0x142bfd210.
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
}   // namespace ns_atexit_iMaxIncomingMessageSize

// @f4 0x142bfd250
namespace ns_atexit_iReceiveBufferInitialSize {
// src: PC_PDB_2019 0x142aecb60: iReceiveBufferInitialSize. One definition, two functions: its dynamic initializer 0x142aecb60 and its atexit
// destructor 0x142bfd250.
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
}   // namespace ns_atexit_iReceiveBufferInitialSize

// @f4 0x142bfd290
namespace ns_atexit_iSmartglassReceiveTimeoutMs {
// src: PC_PDB_2019 0x142aecbc0: iSmartglassReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecbc0 and its atexit
// destructor 0x142bfd290.
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
}   // namespace ns_atexit_iSmartglassReceiveTimeoutMs

// @f4 0x142bfd2d0
namespace ns_atexit_iSocketAcceptTimeoutMs {
// src: PC_PDB_2019 0x142aecc20: iSocketAcceptTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc20 and its atexit
// destructor 0x142bfd2d0.
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
}   // namespace ns_atexit_iSocketAcceptTimeoutMs

// @f4 0x142bfd310
namespace ns_atexit_iSocketReceiveTimeoutMs {
// src: PC_PDB_2019 0x142aecc80: iSocketReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc80 and its atexit
// destructor 0x142bfd310.
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
}   // namespace ns_atexit_iSocketReceiveTimeoutMs

// @f4 0x142bfd350
namespace ns_atexit_iSocketSendTimeoutMs {
// src: PC_PDB_2019 0x142aecce0: iSocketSendTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecce0 and its atexit
// destructor 0x142bfd350.
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
}   // namespace ns_atexit_iSocketSendTimeoutMs
