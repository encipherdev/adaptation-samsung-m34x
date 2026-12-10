#define _GNU_SOURCE
#include <dlfcn.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* HWC2 power modes */
#define HWC2_POWER_MODE_OFF 0
#define HWC2_POWER_MODE_ON  2

static int saved_brightness = 128;

static void write_brightness(int val) {
    int fd = open("/sys/class/backlight/panel/brightness", O_WRONLY);
    if (fd >= 0) {
        char buf[16];
        int len = snprintf(buf, sizeof(buf), "%d", val);
        if (len > 0) (void)write(fd, buf, len);
        close(fd);
    }
}

static int read_brightness(void) {
    int fd = open("/sys/class/backlight/panel/brightness", O_RDONLY);
    if (fd < 0) return -1;
    char buf[16] = {0};
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    close(fd);
    if (n <= 0) return -1;
    int v = atoi(buf);
    return v > 0 ? v : -1;
}

int hwc2_compat_display_set_power_mode(void *display, int mode) {
    typedef int (*fn_t)(void *, int);
    static fn_t real_fn = NULL;
    if (!real_fn) {
        real_fn = (fn_t)dlsym(RTLD_NEXT, "hwc2_compat_display_set_power_mode");
    }

    if (mode == HWC2_POWER_MODE_OFF) {
        int cur = read_brightness();
        if (cur > 0) saved_brightness = cur;
        write_brightness(0);
        return 0; /* Avoid Exynos 1280 exynos_drm HWC2_POWER_MODE_OFF hardware reset */
    }

    if (mode == HWC2_POWER_MODE_ON) {
        write_brightness(saved_brightness > 0 ? saved_brightness : 128);
    }

    return real_fn ? real_fn(display, mode) : 0;
}
