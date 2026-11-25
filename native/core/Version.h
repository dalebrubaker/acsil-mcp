// Version.h — wire protocol version shared by the AcsilMcp DLL and the acsil-mcp server.
//
// core/ never includes sierrachart.h, so it builds and is unit-tested without Sierra Chart.
// The server's companion constant is AcsilMcp.Server.ServerInfo.ProtocolVersion; bump both together.

#pragma once

namespace acsilmcp
{
    // 2: GET_SUMMARY, GET_BARS, GET_STUDIES (CP2). 3: GET_FILLS, SNAPSHOT, cursor in GET_SUMMARY (CP3).
    // 4: SCROLL_TO (CP4).
    inline constexpr int kProtocolVersion = 4;
}
