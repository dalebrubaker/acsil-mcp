@echo off
rem Runs the acsil-mcp server from a private copy of its Release build output, so Rider/msbuild can
rem overwrite server\AcsilMcp.Server\bin\Release while an MCP client is connected. Reconnecting the
rem client picks up the latest build. Arguments (for example --port 22921) pass through.
rem Register it with the MCP client as:  cmd /c <repo>\scripts\run-mcp-server.cmd
rem stdout carries the MCP protocol: nothing else may write to it.
setlocal
set "SRC=%~dp0..\server\AcsilMcp.Server\bin\Release\net10.0"
if not exist "%SRC%\acsil-mcp.dll" (
    echo acsil-mcp: %SRC%\acsil-mcp.dll not found; build AcsilMcp.sln Release first. 1>&2
    exit /b 1
)
set "DST=%TEMP%\acsil-mcp-server\%RANDOM%%RANDOM%%RANDOM%"
robocopy "%SRC%" "%DST%" /E /NFL /NDL /NJH /NJS /NP >nul 2>&1
if errorlevel 8 (
    echo acsil-mcp: could not copy the server to %DST%. 1>&2
    exit /b 1
)
dotnet "%DST%\acsil-mcp.dll" %*
