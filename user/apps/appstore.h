#ifndef APPSTORE_H
#define APPSTORE_H

#include "types.h"
#include "process.h"
#include "fs.h"
#include "memory.h"

#define APP_NAME_MAX 64
#define APP_DESC_MAX 256
#define APP_VERSION_MAX 32
#define APP_PATH_MAX 1024

// App registry entry
typedef struct AppEntry {
    char    name[APP_NAME_MAX];
    char    version[APP_VERSION_MAX];
    char    description[APP_DESC_MAX];
    uint32_t  size_bytes;
    uint8_t   status;         // installed, available, error
    char    path[APP_PATH_MAX];
    char    store_path[APP_PATH_MAX];
    uint32_t  refcount;
    struct AppEntry *next;
} AppEntry;

// App store
typedef struct {
    AppEntry *apps[MAX_APPS];
    uint32_t count;
    uint32_t capacity;
    FileSystem *fs;
    MemoryManager *mm;
    ProcTable *pt;
} AppStore;

// App status
enum {
    APP_AVAILABLE = 0,
    APP_INSTALLED,
    APP_RUNNING,
    APP_ERROR,
};

// Declare functions
int appstore_init(AppStore *store, FileSystem *fs, MemoryManager *mm, ProcTable *pt);
AppEntry* appstore_find(AppStore *store, const char *name);
AppEntry* appstore_add(AppStore *store, const char *name, const char *version, const char *desc, uint64_t size);
int    appstore_list(AppStore *store, char *buf, uint64_t size);
int    appstore_install(AppStore *store, const char *name);
int    appstore_uninstall(AppStore *store, const char *name);
int    appstore_run(AppStore *store, const char *name);
int    appstore_status(AppStore *store, const char *name);

#endif
