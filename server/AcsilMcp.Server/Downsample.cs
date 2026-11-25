namespace AcsilMcp.Server;

/// <summary>
/// Splits a run of consecutive bars into at most <c>maxBuckets</c> contiguous buckets of near-equal
/// size. Bars are merged per bucket (open of the first, highest high, lowest low, close of the last,
/// summed volume); a study value is taken at each bucket's last bar. Merging, unlike LTTB point
/// selection, never drops a high or low and keeps bars and studies on the same buckets.
/// </summary>
public static class Downsample
{
    public readonly record struct Bucket(int Start, int End)
    {
        public int Count => End - Start + 1;
    }

    /// <summary>Buckets over positions 0..count-1, inclusive. One bucket per bar when count ≤ maxBuckets.</summary>
    public static IReadOnlyList<Bucket> Buckets(int count, int maxBuckets)
    {
        ArgumentOutOfRangeException.ThrowIfNegative(count);
        ArgumentOutOfRangeException.ThrowIfLessThan(maxBuckets, 1);

        var bucketCount = Math.Min(count, maxBuckets);
        var buckets = new Bucket[bucketCount];
        for (var k = 0; k < bucketCount; k++)
        {
            var start = (int)((long)k * count / bucketCount);
            var end = (int)((long)(k + 1) * count / bucketCount) - 1;
            buckets[k] = new Bucket(start, end);
        }
        return buckets;
    }

    public static double? First(IReadOnlyList<double?> values, Bucket bucket)
    {
        for (var i = bucket.Start; i <= bucket.End; i++)
        {
            if (values[i] is { } value)
            {
                return value;
            }
        }
        return null;
    }

    public static double? Last(IReadOnlyList<double?> values, Bucket bucket)
    {
        for (var i = bucket.End; i >= bucket.Start; i--)
        {
            if (values[i] is { } value)
            {
                return value;
            }
        }
        return null;
    }

    public static double? Max(IReadOnlyList<double?> values, Bucket bucket) => Fold(values, bucket, Math.Max);

    public static double? Min(IReadOnlyList<double?> values, Bucket bucket) => Fold(values, bucket, Math.Min);

    public static double? Sum(IReadOnlyList<double?> values, Bucket bucket) => Fold(values, bucket, (a, b) => a + b);

    private static double? Fold(IReadOnlyList<double?> values, Bucket bucket, Func<double, double, double> combine)
    {
        double? result = null;
        for (var i = bucket.Start; i <= bucket.End; i++)
        {
            if (values[i] is { } value)
            {
                result = result is { } current ? combine(current, value) : value;
            }
        }
        return result;
    }
}
