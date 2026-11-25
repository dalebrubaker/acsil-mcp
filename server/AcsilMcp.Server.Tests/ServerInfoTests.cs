using Xunit;

namespace AcsilMcp.Server.Tests;

public class ServerInfoTests
{
    /// <summary>Companion of native/tests/VersionTests.cpp; both sides must agree.</summary>
    [Fact]
    public void ProtocolVersionMatchesNative()
    {
        Assert.Equal(4, ServerInfo.ProtocolVersion);
    }

    [Fact]
    public void VersionComesFromTheProjectWithoutBuildMetadata()
    {
        Assert.Matches(@"^\d+\.\d+\.\d+(-[0-9A-Za-z.-]+)?$", ServerInfo.Version);
        Assert.NotEqual("0.0.0", ServerInfo.Version);
    }
}
