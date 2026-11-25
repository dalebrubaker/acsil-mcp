using System.Drawing;
using System.Drawing.Drawing2D;
using System.Drawing.Imaging;
using System.Runtime.Versioning;

namespace AcsilMcp.Server;

/// <summary>
/// The chart PNG that Sierra Chart writes after the agent asks for it (SNAPSHOT). The write happens
/// after the study function returns, so the server waits for the file to appear and stop growing,
/// reads it, and scales it down to the requested width.
/// </summary>
public static class ChartImage
{
    public sealed record Png(byte[] Bytes, int Width, int Height, int OriginalWidth, int OriginalHeight);

    /// <summary>
    /// Waits until <paramref name="path"/> exists, has the same nonzero length on two polls in a row,
    /// and can be opened exclusively; then returns its bytes. Throws <see cref="TimeoutException"/>.
    /// </summary>
    public static async Task<byte[]> WaitForFileAsync(string path, TimeSpan timeout, TimeSpan pollInterval, CancellationToken cancellationToken)
    {
        var deadline = DateTime.UtcNow + timeout;
        long lastLength = -1;
        while (DateTime.UtcNow < deadline)
        {
            var info = new FileInfo(path);
            if (info.Exists && info.Length > 0 && info.Length == lastLength)
            {
                try
                {
                    await using var stream = new FileStream(path, FileMode.Open, FileAccess.Read, FileShare.None);
                    var bytes = new byte[stream.Length];
                    await stream.ReadExactlyAsync(bytes, cancellationToken).ConfigureAwait(false);
                    return bytes;
                }
                catch (IOException)
                {
                    // Still being written.
                }
            }
            lastLength = info.Exists ? info.Length : -1;
            await Task.Delay(pollInterval, cancellationToken).ConfigureAwait(false);
        }
        throw new TimeoutException($"Sierra Chart did not write the chart image within {timeout.TotalSeconds:0} s.");
    }

    /// <summary>Scales a PNG down (never up) to at most <paramref name="maxWidth"/> pixels wide.</summary>
    [SupportedOSPlatform("windows")]
    public static Png Resize(byte[] png, int maxWidth)
    {
        using var input = new MemoryStream(png);
        using var source = Image.FromStream(input);
        if (source.Width <= maxWidth)
        {
            return new Png(png, source.Width, source.Height, source.Width, source.Height);
        }

        var height = Math.Max(1, (int)Math.Round((double)source.Height * maxWidth / source.Width));
        using var scaled = new Bitmap(maxWidth, height, PixelFormat.Format24bppRgb);
        using (var graphics = Graphics.FromImage(scaled))
        {
            graphics.InterpolationMode = InterpolationMode.HighQualityBicubic;
            graphics.PixelOffsetMode = PixelOffsetMode.HighQuality;
            graphics.SmoothingMode = SmoothingMode.HighQuality;
            graphics.DrawImage(source, 0, 0, maxWidth, height);
        }

        using var output = new MemoryStream();
        scaled.Save(output, ImageFormat.Png);
        return new Png(output.ToArray(), maxWidth, height, source.Width, source.Height);
    }
}
