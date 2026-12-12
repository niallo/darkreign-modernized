struct AllocationCounterValues {
    unsigned currentCount;
    unsigned currentBytes;
    unsigned peakCount;
    unsigned peakBytes;
    unsigned totalCount;
    unsigned totalBytes;
};

extern "C" void __fastcall Debug_ClearAllocationCounters(AllocationCounterValues *counters)
{
    counters->currentCount = 0;
    counters->currentBytes = 0;
    counters->peakCount = 0;
    counters->peakBytes = 0;
    counters->totalCount = 0;
    counters->totalBytes = 0;
}

extern "C" void __fastcall Debug_AddAllocationCounters(AllocationCounterValues *counters, unsigned bytes)
{
    unsigned currentBytes = counters->currentBytes + bytes;
    unsigned currentCount = counters->currentCount + 1;
    counters->currentBytes = currentBytes;
    counters->currentCount = currentCount;
    if (counters->peakCount < currentCount)
        counters->peakCount = currentCount;
    if (counters->peakBytes < currentBytes)
        counters->peakBytes = currentBytes;
    ++counters->totalCount;
    counters->totalBytes += bytes;
}

extern "C" void __fastcall Debug_RemoveAllocationCounters(AllocationCounterValues *counters, unsigned bytes)
{
    unsigned currentCount = counters->currentCount - 1;
    unsigned currentBytes = counters->currentBytes - bytes;
    counters->currentCount = currentCount;
    counters->currentBytes = currentBytes;
}
