#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "appstore.h"
#include "types.h"
#include "memory.h"
#include "process.h"
#include "fs.h"
#include "kernel.h"

// Initialize the app store
int appstore_init(AppStore *store, FileSystem *fs, MemoryManager *mm, ProcTable *pt) {
    memset(store, 0, sizeof(AppStore));
    store->fs = fs;
    store->mm = mm;
    store->pt = pt;
    store->count = 0;
    store->capacity = MAX_APPS;
    
    // Register built-in apps
    appstore_add(store, "calculator", "1.0", "Simple calculator", 2048);
    appstore_add(store, "textedit", "1.0", "Simple text editor", 4096);
    appstore_add(store, "fileman", "1.0", "File manager", 1024);
    appstore_add(store, "clock", "1.0", "Digital clock", 512);
    appstore_add(store, "notepad", "1.0", "Notepad app", 8192);
    appstore_add(store, "make", "1.0", "Shell script maker", 1024);
    appstore_add(store, "var", "1.0", "Variable manager", 512);
    
    con_print(fs, "[APPSTORE] Initialized with 7 default apps\n", COLOR_LIGHTGREEN);
    return 0;
}

// Find an app by name
AppEntry* appstore_find(AppStore *store, const char *name) {
    for (uint32_t i = 0; i < store->count; i++) {
        if (store->apps[i] && strcmp(store->apps[i]->name, name) == 0) {
            return store->apps[i];
        }
    }
    return NULL;
}

// Add a new app to registry
AppEntry* appstore_add(AppStore *store, const char *name, const char *version, const char *desc, uint64_t size) {
    if (store->count >= store->capacity) return NULL;
    
    AppEntry *app = (AppEntry*)kmem_alloc(store->mm, sizeof(AppEntry));
    if (!app) return NULL;
    memset(app, 0, sizeof(AppEntry));
    
    strncpy(app->name, name, APP_NAME_MAX - 1);
    app->name[APP_NAME_MAX - 1] = 0;
    strncpy(app->version, version, APP_VERSION_MAX - 1);
    app->version[APP_VERSION_MAX - 1] = 0;
    strncpy(app->description, desc, APP_DESC_MAX - 1);
    app->description[APP_DESC_MAX - 1] = 0;
    app->size_bytes = size;
    app->status = APP_AVAILABLE;
    app->refcount = 0;
    
    // Set default path in /apps/
    snprintf(app->path, APP_PATH_MAX, "/apps/%s", name);
    snprintf(app->store_path, APP_PATH_MAX, "/apps/store/%s", name);
    
    store->apps[store->count++] = app;
    return app;
}

// List all apps
int appstore_list(AppStore *store, char *buf, uint64_t size) {
    if (!buf || size == 0) return -1;
    memset(buf, 0, size);
    
    uint64_t offset = 0;
    strcpy(buf, "[APPS]\n");
    offset = strlen(buf);
    
    for (uint32_t i = 0; i < store->count; i++) {
        AppEntry *app = store->apps[i];
        if (!app) continue;
        
        char entry[512];
        snprintf(entry, sizeof(entry), "  %-15s v%-8s %s\n", app->name, app->version, app->description);
        
        if (offset + strlen(entry) >= size) break;
        strcpy(buf + offset, entry);
        offset += strlen(entry);
    }
    
    return offset;
}

// Install an app
int appstore_install(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) {
        con_print(store->fs, "[APPSTORE] App not found: ", COLOR_LIGHTRED);
        con_print(store->fs, name, COLOR_WHITE);
        con_print(store->fs, "\n", COLOR_LIGHTRED);
        return -1;
    }
    
    if (app->status == APP_INSTALLED) {
        con_print(store->fs, "[APPSTORE] App already installed: ", COLOR_CYAN);
        con_print(store->fs, name, COLOR_WHITE);
        con_print(store->fs, "\n", COLOR_CYAN);
        return 0;
    }
    
    // Simulate download from store
    app->status = APP_INSTALLED;
    con_print(store->fs, "[APPSTORE] Installing: ", COLOR_GREEN);
    con_print(store->fs, name, COLOR_WHITE);
    con_print(store->fs, " v", COLOR_GREEN);
    con_print(store->fs, app->version, COLOR_WHITE);
    con_print(store->fs, "\n", COLOR_GREEN);
    
    con_print(store->fs, "  Downloading... Done!\n", COLOR_CYAN);
    con_print(store->fs, "  Installed to: ", COLOR_CYAN);
    con_print(store->fs, app->path, COLOR_WHITE);
    con_print(store->fs, "\n", COLOR_CYAN);
    return 0;
}

// Uninstall an app
int appstore_uninstall(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) {
        con_print(store->fs, "[APPSTORE] App not found: ", COLOR_LIGHTRED);
        con_print(store->fs, name, COLOR_WHITE);
        con_print(store->fs, "\n", COLOR_LIGHTRED);
        return -1;
    }
    
    app->status = APP_AVAILABLE;
    con_print(store->fs, "[APPSTORE] Uninstalled: ", COLOR_LIGHTGREEN);
    con_print(store->fs, name, COLOR_WHITE);
    con_print(store->fs, "\n", COLOR_LIGHTGREEN);
    return 0;
}

// Run an app
int appstore_run(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) {
        char msg[256];
        snprintf(msg, sizeof(msg), "[APPSTORE] App not found: %s\n", name);
        con_print(store->fs, msg, COLOR_LIGHTRED);
        return -1;
    }
    
    if (app->status != APP_INSTALLED) {
        char msg[256];
        snprintf(msg, sizeof(msg), "[APPSTORE] App not installed: %s\n", name);
        con_print(store->fs, msg, COLOR_LIGHTRED);
        appstore_install(store, name);
        return 0;
    }
    
    // Fork and exec the app
    con_print(store->fs, "[APPSTORE] Running: ", COLOR_GREEN);
    con_print(store->fs, name, COLOR_WHITE);
    con_print(store->fs, " v", COLOR_GREEN);
    con_print(store->fs, app->version, COLOR_WHITE);
    con_print(store->fs, "\n", COLOR_GREEN);
    
    // In a full OS, this would:
    // 1. fork() - create new process
    // 2. exec() - load app binary
    // 3. Schedule new process
    // 
    // For now, show app output
    if (strcmp(name, "calculator") == 0) {
        con_print(store->fs, "  Result: 21 + 11 = 32\n", COLOR_CYAN);
    } else if (strcmp(name, "textedit") == 0) {
        con_print(store->fs, "  Welcome to Text Editor!\n", COLOR_CYAN);
        con_print(store->fs, "  Type your text and save with :w\n", COLOR_CYAN);
    } else if (strcmp(name, "fileman") == 0) {
        con_print(store->fs, "  File Manager v1.0\n", COLOR_CYAN);
        con_print(store->fs, "  Commands: ls, cd, cat, rm, mkdir\n", COLOR_CYAN);
    } else if (strcmp(name, "clock") == 0) {
        con_print(store->fs, "  Digital Clock v1.0\n", COLOR_CYAN);
        con_print(store->fs, "  Running... (simulated)\n", COLOR_CYAN);
    } else if (strcmp(name, "notepad") == 0) {
        con_print(store->fs, "  Notepad v1.0\n", COLOR_CYAN);
        con_print(store->fs, "  Write your note and save with :w\n", COLOR_CYAN);
    } else if (strcmp(name, "make") == 0) {
        con_print(store->fs, "  Make - Shell Script Maker\n", COLOR_CYAN);
        con_print(store->fs, "  Write scripts and run them\n", COLOR_CYAN);
    } else if (strcmp(name, "var") == 0) {
        con_print(store->fs, "  Variable Manager v1.0\n", COLOR_CYAN);
        con_print(store->fs, "  Set and list variables\n", COLOR_CYAN);
    }
    
    return 0;
}

// Show app status
int appstore_status(AppStore *store, const char *name) {
    AppEntry *app = appstore_find(store, name);
    if (!app) {
        char msg[256];
        snprintf(msg, sizeof(msg), "[APPSTORE] App not found: %s\n", name);
        con_print(store->fs, msg, COLOR_LIGHTRED);
        return -1;
    }
    
    char msg[512];
    snprintf(msg, sizeof(msg), "[APPSTORE] %s v%-8s [status: %s] [size: %u bytes]\n",
        app->name, app->version,
        app->status == APP_INSTALLED ? "INSTALLED" : "AVAILABLE",
        app->size_bytes);
    con_print(store->fs, msg, COLOR_CYAN);
    return 0;
}
