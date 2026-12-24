// Blood calls `lstat`, `fstat` and `fstatat` by these plain names. On Intel Macs those fill in the layout
// `struct stat` had before inodes grew to 64 bits, and Blood reads the current one. Apple's header gives
// the calls below their current names, `_lstat$INODE64` and so on, so these do not call themselves.
#include <sys/stat.h>

// LTO does not see that Blood's code calls these, and would drop them.
#define PLAIN(name) __asm("_" #name) __attribute__((used))

int plain_lstat(const char *path, struct stat *out) PLAIN(lstat);
int plain_fstat(int fd, struct stat *out) PLAIN(fstat);
int plain_fstatat(int dir, const char *path, struct stat *out, int flags) PLAIN(fstatat);

int plain_lstat(const char *path, struct stat *out) { return lstat(path, out); }
int plain_fstat(int fd, struct stat *out) { return fstat(fd, out); }
int plain_fstatat(int dir, const char *path, struct stat *out, int flags) { return fstatat(dir, path, out, flags); }
