#ifndef __NF_UTIL_MOUNT_H__
#define __NF_UTIL_MOUNT_H__

gboolean fwup_tmpfs_mount(void);
gboolean fwup_ubifs_mount(void);
gboolean fwup_ubifs_unmount(void);
gboolean fwup_u_unmount(char *path);

#endif

