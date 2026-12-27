#ifndef E84_QNX_OWNER_H
#define E84_QNX_OWNER_H

#define E84_UI_OWNER_NAME "e84-dash-ui"

/* The community QNX 6.3 sysroot exports these in libc but omits sys/dispatch.h.
 * Keep the types opaque; only the process-lifetime name reservation is used. */
struct _dispatch;
struct _name_attach;
struct _name_attach *name_attach(struct _dispatch *dpp, const char *path, unsigned flags);
int name_detach(struct _name_attach *attach, unsigned flags);

#endif
