// bnet::EventLogType
// src: PC_PDB_2019
#pragma once

namespace bnet
{
namespace EventLogType
{
    enum EventType : unsigned __int64
    {
        GameStart,
        GameStop,
        UserLogin,
        UserLogout,
        GameHeartbeat,
    };
}
}
