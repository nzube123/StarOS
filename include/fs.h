#ifndef FS_H
#define FS_H

#include "types.h"
#include <sys/types.h>
#include "memory.h"
#include "process.h"

#define MAX_FILESYSTEM_FILES  256
#define MAX_FILENAME          256
#define MAX_PATHS             1024

typedef struct FileNode {
    char        name[MAX_FILENAME];
    uint64_t    size;
    uint64_t    timestamp;
    uint32_t    flags;
    uint32_t    refcount;
    struct FileNode *next;
} FileNode;

typedef struct {
    char            mount_point[MAX_PATHS];
    FileNode       *files[MAX_FILESYSTEM_FILES];
    uint32_t        file_count;
    uint32_t        capacity;
    char            cwd[MAX_PATHS];
    MemoryManager  *mm;
    ProcTable      *pt;
} FileSystem;

#define FD_STDIN  0
#define FD_STDOUT 1
#define FD_STDERR 2
#define FD_MAX    64

#define O_RDONLY  0
#define O_WRONLY  1
#define O_RDWR    2
#define O_CREAT   0x100
#define O_TRUNC   0x200
#define O_APPEND  0x400

typedef struct OpenFile {
    char        path[MAX_PATHS];
    uint64_t    position;
    uint32_t    flags;
    uint32_t    refcount;
} OpenFile;

int    fs_init(FileSystem *fs, MemoryManager *mm, ProcTable *pt);
int    fs_mount(FileSystem *fs, const char *path, MemoryManager *mm, ProcTable *pt);
int    fs_open(FileSystem *fs, const char *path, uint32_t flags, uint32_t mode);
ssize_t fs_read(FileSystem *fs, int fd, void *buf, uint64_t count);
ssize_t fs_write(FileSystem *fs, int fd, const void *buf, uint64_t count);
int     fs_close(FileSystem *fs, int fd);
int64_t fs_lseek(FileSystem *fs, int fd, int offset, int whence);
int     fs_chdir(FileSystem *fs, const char *path);
char   *fs_getcwd(FileSystem *fs, char *buf, uint64_t size);
int     fs_stat(FileSystem *fs, const char *path, uint64_t *size, uint32_t *flags);
int     fs_remove(FileSystem *fs, const char *path);
int     fs_mkdir(FileSystem *fs, const char *path);
int     fs_listdir(FileSystem *fs, char *buf, uint64_t size);
int    fd_alloc(FileSystem *fs, OpenFile *of);
void   fd_free(FileSystem *fs, int fd);
int     fs_exec(FileSystem *fs, const char *path, uint64_t argc, uint64_t argv);
FileNode* fs_find_file(FileSystem *fs, const char *name);

#endif
