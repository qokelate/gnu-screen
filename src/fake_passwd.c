#include <pwd.h>
#include <string.h>
#include <sys/types.h>

/* 静态缓冲区，保证返回指针有效 */
static struct passwd g_pw;
static char g_name[] = "root";
static char g_pass[] = "x";
static char g_gecos[] = "root";
static char g_dir[] = "/root";
static char g_shell[] = "/system/bin/sh";

static struct passwd *fill_pw(void)
{
    g_pw.pw_name = g_name;
    g_pw.pw_passwd = g_pass;
    g_pw.pw_uid = 0;
    g_pw.pw_gid = 0;
    g_pw.pw_gecos = g_gecos;
    g_pw.pw_dir = g_dir;
    g_pw.pw_shell = g_shell;
    return &g_pw;
}

struct passwd *fake_getpwuid(uid_t uid);
struct passwd *fake_getpwnam(const char *name);

/* 替换 getpwuid：只对 uid==0 返回记录，其他返回 NULL */
struct passwd *fake_getpwuid(uid_t uid)
{
    if (uid == 0)
        return fill_pw();
    return NULL;
}

/* 替换 getpwnam：只对 "root" 返回记录，其他返回 NULL */
struct passwd *fake_getpwnam(const char *name)
{
    if (name && strcmp(name, "root") == 0)
        return fill_pw();
    return NULL;
}
