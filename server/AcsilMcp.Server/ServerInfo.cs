using System.Reflection;

namespace AcsilMcp.Server;

public static class ServerInfo
{
    public const string Name = "acsil-mcp";

    /// <summary>The package version (csproj &lt;Version&gt;, or -p:Version from release.yml), without build metadata.</summary>
    public static string Version { get; } =
        typeof(ServerInfo).Assembly.GetCustomAttribute<AssemblyInformationalVersionAttribute>()?.InformationalVersion
            .Split('+')[0] ?? "0.0.0";

    /// <summary>
    /// Wire protocol version spoken with the AcsilMcp DLL. Must equal
    /// <c>acsilmcp::kProtocolVersion</c> in native/core/Version.h; bump both together.
    /// </summary>
    public const int ProtocolVersion = 4;
}
