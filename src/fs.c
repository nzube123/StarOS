#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "fs.h"
#include "types.h"
#include "memory.h"
#include "process.h"
#include "kernel.h"

int fs_init(FileSystem *fs, MemoryManager *mm, ProcTable *pt) {
    if (!fs || !mm || !pt) return -1;
    memset(fs, 0, sizeof(FileSystem));
    fs->mm = mm;
    fs->pt = pt;
    fs->file_count = 0;
    fs->capacity = MAX_FILESYSTEM_FILES;
    strncpy(fs->cwd, "/", MAX_PATHS - 1);
    fs->cwd[MAX_PATHS - 1] = 0;
    static const char *app_names[] = {
        "calculator", "textedit", "fileman", "clock", "notepad", "make", "var"
    };
    for (unsigned i = 0; i < 7 && fs->file_count < fs->capacity; i++) {
        FileNode *node = (FileNode *)kmem_alloc(sizeof(FileNode));
        if (!node) break;
        memset(node, 0, sizeof(*node));
        snprintf(node->name, sizeof(node->name), "/apps/%s", app_names[i]);
        node->refcount = 1;
        fs->files[fs->file_count++] = node;
    }
    fs_mount(fs, "/apps", mm, pt);
    con_print(&io, "[FS] File system initialized", COLOR_LIGHTGREEN);
    con_putchar(&io, 10, COLOR_WHITE);
    return 0;
}

int fs_mount(FileSystem *fs, const char *path, MemoryManager *mm, ProcTable *pt) {
    (void)path; (void)mm; (void)pt;
    con_print(&io, "[FS] Mounted: ", COLOR_CYAN);
    con_print(&io, path, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    strncpy(fs->mount_point, path, MAX_PATHS - 1);
    fs->mount_point[MAX_PATHS - 1] = 0;
    return 0;
}

int fs_open(FileSystem *fs, const char *path, uint32_t flags, uint32_t mode) {
    (void)mode;
    con_print(&io, "[FS_OPEN] ", COLOR_CYAN);
    con_print(&io, path, COLOR_WHITE);
    con_print(&io, " flags=0x", COLOR_CYAN);
    char hex[16];
    snprintf(hex, sizeof(hex), "%x", flags);
    con_print(&io, hex, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    if (strcmp(path, "/dev/stdin") == 0) return 0;
    if (strcmp(path, "/dev/stdout") == 0) return 1;
    if (strcmp(path, "/dev/stderr") == 0) return 2;
    if (strcmp(path, "-") == 0) return 1;
    char fname[MAX_PATHS];
    if (path[0] == '/' || path[0] == 92) {
        snprintf(fname, sizeof(fname), "/apps/%s", path + 1);
    } else {
        snprintf(fname, sizeof(fname), "/apps/%s", path);
    }
    FileNode* fn = fs_find_file(fs, fname);
    if (!fn) {
        snprintf(fname, sizeof(fname), "apps/%s", path);
        fn = fs_find_file(fs, fname);
    }
    con_print(&io, "[FS_OPEN] File: ", COLOR_CYAN);
    con_print(&io, fname, COLOR_WHITE);
    con_print(&io, " found=", COLOR_CYAN);
    char tf[32];
    snprintf(tf, sizeof(tf), "%d", fn ? 1 : 0);
    con_print(&io, tf, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    if (fn) {
        if (flags == O_RDONLY || flags == 0) return 1;
    }
    return -1;
}

ssize_t fs_read(FileSystem *fs, int fd, void *buf, uint64_t count) {
    (void)fs; (void)fd; (void)buf; (void)count;
    con_print(&io, "[FS_READ] fd=", COLOR_CYAN);
    char fd_c[32];
    snprintf(fd_c, sizeof(fd_c), "%d", fd);
    con_print(&io, fd_c, COLOR_WHITE);
    con_print(&io, " count=", COLOR_CYAN);
    char cnt[32];
    snprintf(cnt, sizeof(cnt), "%lu", count);
    con_print(&io, cnt, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    if (fd == 1) return 0;
    return -1;
}

ssize_t fs_write(FileSystem *fs, int fd, const void *buf, uint64_t count) {
    (void)fs; (void)buf; (void)count;
    con_print(&io, "[FS_WRITE] fd=", COLOR_CYAN);
    char fd_c[32];
    snprintf(fd_c, sizeof(fd_c), "%d", fd);
    con_print(&io, fd_c, COLOR_WHITE);
    con_print(&io, " bytes=", COLOR_CYAN);
    char cnt[32];
    snprintf(cnt, sizeof(cnt), "%lu", count);
    con_print(&io, cnt, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    if (fd == 1) return (ssize_t)count;
    return -1;
}

int fs_close(FileSystem *fs, int fd) {
    (void)fs; (void)fd;
    con_print(&io, "[FS_CLOSE] fd=", COLOR_CYAN);
    char fd_c[32];
    snprintf(fd_c, sizeof(fd_c), "%d", fd);
    con_print(&io, fd_c, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    return 0;
}

int64_t fs_lseek(FileSystem *fs, int fd, int offset, int whence) {
    (void)fs; (void)fd; (void)offset; (void)whence;
    return 0;
}

int fs_chdir(FileSystem *fs, const char *path) {
    (void)fs;
    if (path[0] == 0) {
        strncpy(fs->cwd, "/", MAX_PATHS - 1);
        return 0;
    }
    if (path[0] == '/') {
        snprintf(fs->cwd, MAX_PATHS - 1, "%s", path);
    } else {
        snprintf(fs->cwd, MAX_PATHS - 1, "%s/%s", fs->cwd, path);
    }
    return 0;
}

char *fs_getcwd(FileSystem *fs, char *buf, uint64_t size) {
    if (!buf || size == 0) return NULL;
    if (!fs) return NULL;
    snprintf(buf, size, "%s", fs->cwd);
    return buf;
}

int fs_stat(FileSystem *fs, const char *path, uint64_t *size, uint32_t *flags) {
    (void)fs; (void)path; (void)size; (void)flags;
    if (size) *size = 0;
    if (flags) *flags = 0;
    return 0;
}

int fs_remove(FileSystem *fs, const char *path) {
    (void)fs; (void)path;
    return 0;
}

int fs_mkdir(FileSystem *fs, const char *path) {
    (void)fs; (void)path;
    return 0;
}

int fs_listdir(FileSystem *fs, char *buf, uint64_t size) {
    if (!fs || !buf || size == 0) return -1;
    buf[0] = 0;
    uint64_t offset = 0;
    for (uint32_t i = 0; i < fs->file_count; i++) {
        FileNode *node = fs->files[i];
        if (!node) continue;
        int n = snprintf(buf + offset, (size_t)(size - offset), "%s\n", node->name);
        if (n < 0 || (uint64_t)n >= size - offset) break;
        offset += (uint64_t)n;
    }
    return (int)offset;
}

int fd_alloc(FileSystem *fs, OpenFile *of) {
    (void)fs; (void)of;
    return -1;
}

void fd_free(FileSystem *fs, int fd) {
    (void)fs; (void)fd;
}

int fs_exec(FileSystem *fs, const char *path, uint64_t argc, uint64_t argv) {
    (void)fs; (void)argc; (void)argv;
    con_print(&io, "[FS_EXEC] ", COLOR_CYAN);
    con_print(&io, path, COLOR_WHITE);
    con_putchar(&io, 10, COLOR_CYAN);
    return 0;
}

FileNode* fs_find_file(FileSystem *fs, const char *name) {
    if (!fs || !name) return NULL;
    for (uint32_t i = 0; i < fs->file_count; i++) {
        FileNode *node = fs->files[i];
        if (node && strcmp(node->name, name) == 0) return node;
    }
    return NULL;
}
