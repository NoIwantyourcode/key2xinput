#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <stdbool.h>
#include <ViGEm/ViGEmClient.h>

int main(void) {
    PVIGEM_CLIENT client = vigem.alloc();
    if (client == NULL) {
        printf("Failed to allocate ViGEm client.\n");
        return 1;
    }

    const VIGEM_ERROR retval = vigem.connect(client);
    if (!VIGEM_SUCCESS(retval)) {
        printf("Failed to connect to ViGEm bus: 0x%08x\n", retval);
        vigem.free(client);
        return 1;
    }

    PVIGEM_TARGET pad = vigem.target_x360_alloc();
    vigem_target_add(client, pad);
    printf("Virtual Xbox 360 controller created.\n");

    XUSB_REPORT report;
    XUSB_REPORT_INIT(&report);

    while (true) {
        report.wButtons = XUSB_GAMEPAD_A;
        report.sThumbLX = 32767;
        vigem_target_x360_update(client, pad, report);
        Sleep(500);

        report.wButtons = 0;
        report.sThumbLX = 0;
        vigem_target_x360_update(client, pad, report);
        Sleep(500);
    }

    vigem_target_remove(client, pad);
    vigem_target_free(pad);
    vigem_disconnect(client);
    vigem_free(client);
    return 0;
}