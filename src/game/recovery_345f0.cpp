/*
 * Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x345f0 (96 bytes)
 * Queue symbol: provisional_sub_345f0
 */

#pragma pack(push, 2)
struct PcmWaveFormat {
    unsigned short formatTag;
    unsigned short channels;
    unsigned int samplesPerSec;
    unsigned int avgBytesPerSec;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
};
#pragma pack(pop)

extern "C" __declspec(dllimport) int __stdcall AIL_waveOutOpen(
    void **outDriver,
    void *hWaveOut,
    unsigned int deviceId,
    const PcmWaveFormat *format);

extern "C" int __fastcall Sound_OpenWaveOut(
    void **outDriver,
    int sampleRate,
    short bitsPerSample,
    short channels) {
    PcmWaveFormat format;
    short bytesPerSample = (short)(bitsPerSample / 8);

    format.formatTag = 1;
    format.channels = (unsigned short)channels;
    format.samplesPerSec = (unsigned int)sampleRate;
    format.avgBytesPerSec = (unsigned int)((int)channels * (int)bytesPerSample * sampleRate);
    format.blockAlign = (unsigned short)(channels * bytesPerSample);
    format.bitsPerSample = (unsigned short)bitsPerSample;

    return AIL_waveOutOpen(outDriver, 0, 0xFFFFFFFFU, &format);
}
