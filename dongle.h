#include <hidsdi.h>
/* AJ139 Pro (25A7:FA7C dongle, FA7B cable). Returns 0-100, or -1 if no reply. */
static int ajazz(void) {
    GUID g; HidD_GetHidGuid(&g);
    HDEVINFO set = SetupDiGetClassDevsW(&g, NULL, NULL, DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (set == INVALID_HANDLE_VALUE) return -1;
    HANDLE out[2], in[2]; out[0] = out[1] = in[0] = in[1] = INVALID_HANDLE_VALUE;
    SP_DEVICE_INTERFACE_DATA it = { sizeof it };
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(set, NULL, &g, i, &it); i++) {
        union { SP_DEVICE_INTERFACE_DETAIL_DATA_W d; BYTE raw[1024]; } u;
        u.d.cbSize = sizeof u.d;
        if (!SetupDiGetDeviceInterfaceDetailW(set, &it, &u.d, sizeof u, NULL, NULL)) continue;
        HANDLE h = CreateFileW(u.d.DevicePath, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, NULL);
        if (h == INVALID_HANDLE_VALUE) continue;
        HIDD_ATTRIBUTES a = { sizeof a }; PHIDP_PREPARSED_DATA pp; HIDP_CAPS c; int used = 0;
        if (HidD_GetAttributes(h, &a) && a.VendorID == 0x25A7 && (a.ProductID == 0xFA7C || a.ProductID == 0xFA7B)
            && HidD_GetPreparsedData(h, &pp)) {
            int k = a.ProductID == 0xFA7C ? 0 : 1;
            if (HidP_GetCaps(pp, &c) == HIDP_STATUS_SUCCESS) {
                if (c.UsagePage == 0xFF02 && c.FeatureReportByteLength == 17 && out[k] == INVALID_HANDLE_VALUE) { out[k] = h; used = 1; }
                else if (c.UsagePage == 0xFF01 && c.InputReportByteLength == 17 && in[k] == INVALID_HANDLE_VALUE) { in[k] = h; used = 1; }
            }
            HidD_FreePreparsedData(pp);
        }
        if (!used) CloseHandle(h);
    }
    SetupDiDestroyDeviceInfoList(set);

    int level = -1;
    for (int k = 0; k < 2; k++) {
        if (level < 0 && out[k] != INVALID_HANDLE_VALUE && in[k] != INVALID_HANDLE_VALUE) {
            BYTE cmd[17] = {0x08, 0x04}; cmd[16] = 0x49;
            OVERLAPPED ov = {0}; ov.hEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
            if (HidD_SetFeature(out[k], cmd, 17)) {
                for (int tries = 0; tries < 5 && level < 0; tries++) {
                    BYTE r[17] = {0}; DWORD n = 0;
                    ResetEvent(ov.hEvent);
                    if (!ReadFile(in[k], r, 17, NULL, &ov) && GetLastError() != ERROR_IO_PENDING) break;
                    if (WaitForSingleObject(ov.hEvent, 500) != WAIT_OBJECT_0) {
                        CancelIo(in[k]); GetOverlappedResult(in[k], &ov, &n, TRUE); break;
                    }
                    if (GetOverlappedResult(in[k], &ov, &n, FALSE) && n == 17 && r[0] == 0x09 && r[1] == 0x04
                        && r[2] == 0 && r[6] <= 100) level = r[6];
                }
            }
            CloseHandle(ov.hEvent);
        }
        if (out[k] != INVALID_HANDLE_VALUE) CloseHandle(out[k]);
        if (in[k] != INVALID_HANDLE_VALUE) CloseHandle(in[k]);
    }
    return level;
}

