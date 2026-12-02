#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "appstore.h"
#include "io.h"
#include "kernel.h"

static const char *app_names[] = {
    "calculator", "textedit", "fileman", "clock", "notepad", "make", "var"
};

static const char *app_desc[] = {
    "Simple calculator", "Simple text editor", "File manager",
    "Digital clock", "Notepad app", "Shell script maker", "Variable manager"
};

int appstore_init(AppStore *store, FileSystem *fs, MemoryManager *mm, ProcTable *pt) {
    if (!store || !fs || !mm || !pt) return -1;
    memset(store, 0, sizeof(*store));
    store->fs = fs;
    store->mm = mm;
    store->pt = pt;
    store->count = 0;
    store->capacity = MAX_APPS;
    for (unsigned i = 0; i < 7; i++)
        appstore_add(store, app_names[i], "1.0", app_desc[i], 1024);
    return 0;
}

AppEntry *appstore_find(AppStore *store, const char *name) {
    if (!store || !name) return NULL;
    for (uint32_t i = 0; i < store->count; i++)
        if (store->apps[i] && strcmp(store->apps[i]->name, name) == 0)
            return store->apps[i];
    return NULL;
}

AppEntry *appstore_add(AppStore *store, const char *name, const char *version,
                       const char *desc, uint64_t size) {
    if (!store || !name || store->count >= store->capacity) return NULL;
    AppEntry *app = (AppEntry *)kmem_alloc(sizeof(AppEntry));
    if (!app) return NULL;
    memset(app, 0, sizeof(*app));
    strncpy(app->name, name, APP_NAME_MAX - 1);
    strncpy(app->version, version ? version : "1.0", APP_VERSION_MAX - 1);
    strncpy(app->description, desc ? desc : "", APP_DESC_MAX - 1);
    app->size_bytes = (uint32_t)size;
    app->status = APPSTORE_AVAILABLE;
    snprintf(app->path, sizeof(app->path), "/apps/%s", name);
    snprintf(app->store_path, sizeof(app->store_path), "/apps/store/%s", name);
    store->apps[store->count++] = app;
    return app;
}

int appstore_list(AppStore *store, char *buf, uint64_t size) {
    if (!store || !buf || size == 0) return -1;
    buf[0] = 0;
    uint64_t offset = 0;
    for (uint32_t i = 0; i < store->count; i++) {
        AppEntry *app = store->apps[i];
        if (!app) continue;
        int n = snprintf(buf + offset, (size_t)(size - offset),
                         "%s\tv%s\t%s\n", app->name, app->version, app->description);
        if (n < 0 || (uint64_t)n >= size - offset) break;
        offset += (uint64_t)n;
    }
    return (int)offset;
}

int appstore_install(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) return -1;
    app->status = APPSTORE_INSTALLED;
    return 0;
}

int appstore_uninstall(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) return -1;
    app->status = APPSTORE_AVAILABLE;
    return 0;
}

int appstore_run(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) return -1;
    if (app->status != APPSTORE_INSTALLED)
        appstore_install(store, name);
    app->status = APPSTORE_RUNNING;
    return create_process(store->pt, name, 0, 0, 0);
}

int appstore_status(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) return -1;
    return (int)app->status;
}
