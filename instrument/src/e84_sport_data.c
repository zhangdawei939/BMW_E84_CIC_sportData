/* CIC PluginApp ABI from the E84 AppFramework and CoreFramework exports. */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <spawn.h>
#include <unistd.h>

#ifndef E84_PRD_DIR
#define E84_PRD_DIR "/mnt/hbdebug/e84_dash_prd"
#endif

typedef struct { void *data; } BmwString;
typedef struct {
    void *object;
    bool (*callback)(void *, const void *);
} BmwHandler;

extern void *_Znwj(unsigned size);
extern void _ZN3bmw11BasicStringIcEC1EPKc(BmwString *, const char *);
extern void _ZN3bmw11BasicStringIcED1Ev(BmwString *);
extern void _ZN3bmw9PluginAppC1ERNS_11IDispatcherENS_11BasicStringIcEERKNS_6BundleES7_(
    void *, void *, const BmwString *, const void *, const void *);
extern void _ZN3bmw9PluginAppD0Ev(void *);
extern void _ZN3bmw9PluginApp10addHandlerEjRKNS_8DelegateIbRKNS_6ParcelEvvvEE(
    void *, unsigned, const BmwHandler *);

enum { OPEN_DASHBOARD = 813, PLUGIN_APP_STORAGE = 512 };

static bool open_dashboard(void *app, const void *parcel)
{
    (void)app;
    (void)parcel;
    const int fds[] = {0, 1, 2};
    const struct inheritance inherit = {.flags = SPAWN_NOZOMBIE | SPAWN_SETSID};
    char pid[16];
    int len = snprintf(pid, sizeof(pid), "%ld", (long)getpid());
    if (len <= 0 || (size_t)len >= sizeof(pid)) return false;
    char *const args[] = {"ksh", E84_PRD_DIR "/watchdog_boot_dual.sh", "--sport-data", pid, NULL};
    char *const env[] = {
        "PATH=/bin:/usr/bin:/opt/bin:/proc/boot",
        "LD_LIBRARY_PATH=/proc/boot:/lib:/usr/lib:/lib/dll",
        NULL
    };
    return spawn("/bin/ksh", 3, fds, &inherit, args, env) > 0;
}

static void *create_app(void *dispatcher, const char *name, const void *dependencies,
                        const void *parameters)
{
    if (!dispatcher || !name || !*name || !dependencies || !parameters) return NULL;
    void *app = _Znwj(PLUGIN_APP_STORAGE);
    if (!app) return NULL;
    memset(app, 0, PLUGIN_APP_STORAGE);
    BmwString app_name;
    _ZN3bmw11BasicStringIcEC1EPKc(&app_name, name);
    _ZN3bmw9PluginAppC1ERNS_11IDispatcherENS_11BasicStringIcEERKNS_6BundleES7_(
        app, dispatcher, &app_name, dependencies, parameters);
    _ZN3bmw11BasicStringIcED1Ev(&app_name);
    const BmwHandler handler = {app, open_dashboard};
    _ZN3bmw9PluginApp10addHandlerEjRKNS_8DelegateIbRKNS_6ParcelEvvvEE(
        app, OPEN_DASHBOARD, &handler);
    return app;
}

static void destroy_app(void *app)
{
    if (app) _ZN3bmw9PluginAppD0Ev(app);
}

struct plugin_app_info {
    uint32_t reserved[3];
    void *(*create)(void *, const char *, const void *, const void *);
    void (*destroy)(void *);
};

typedef char plugin_info_requires_20_bytes[sizeof(struct plugin_app_info) == 20 ? 1 : -1];

__attribute__((visibility("default")))
struct plugin_app_info pluginAppInfo = {{0, 0, 0}, create_app, destroy_app};
