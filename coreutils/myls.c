#define _XOPEN_SOURCE 700
#include <stdint.h>
#include <limits.h>
#include <dirent.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <unistd.h>
#define SIX_MONTHS 15778800

static int cmp_names(const void *a, const void *b) {
    const char *sa = *(char *const *)a;
    const char *sb = *(char *const *)b;
    return strcmp(sa, sb);
}

static int get_user(uid_t uid, char *out, size_t n) {
    struct passwd *pw = getpwuid(uid);
    if (pw != NULL) {
        return snprintf(out, n, "%s", pw->pw_name);
    } else {
        return snprintf(out, n, "%ju", (uintmax_t)uid);
    }
}

static int get_group(gid_t gid, char *out, size_t n) {
    struct group *gr = getgrgid(gid);
    if (gr != NULL) {
        return snprintf(out, n, "%s", gr->gr_name);
    } else {
        return snprintf(out, n, "%ju", (uintmax_t)gid);
    }
}

static void format_date(time_t t, char *out, size_t n) {
    time_t curt;
    time(&curt);
    struct tm *modt = localtime(&t);
    if ((curt - t <= SIX_MONTHS) & (curt - t >= 0)) {
        strftime(out, n, "%b %e %H:%M", modt);
    } else {
        strftime(out, n, "%b %e  %Y", modt);
    }
}

static int spacing(size_t sp) {
    int w = 1;
    while (sp >= 10) {
        sp /= 10;
        w++;
    }
    return w;
}

static void mode_string(mode_t mode, char out[11]) {
    // type
    if (S_ISDIR(mode)) {
        out[0] = 'd';
    } else if (S_ISLNK(mode)) {
        out[0] = 'l';
    } else {
        out[0] = '-';
    }

    // permissions
    static const mode_t masks[9] = {
        S_IRUSR, S_IWUSR, S_IXUSR, S_IRGRP, S_IWGRP, S_IXGRP, S_IROTH, S_IWOTH, S_IXOTH,
    };
    static const char letters[] = "rwxrwxrwx";

    for (int i = 0; i < 9; i++) {
        if (mode & masks[i]) {
            out[1 + i] = letters[i];
        } else {
            out[1 + i] = '-';
        }
    }

    if (mode & S_ISUID) {
        out[3] = out[3] == 'x' ? 's' : 'S';
    }
    if (mode & S_ISGID) {
        out[6] = out[6] == 'x' ? 's' : 'S';
    }
    if (mode & S_ISVTX) {
        out[9] = out[9] == 'x' ? 't' : 'T';
    }

    out[10] = '\0';
}

int join_path(char *out, size_t out_size, const char *dir, const char *name) {
    int res = snprintf(out, out_size, "%s/%s", dir, name);
    if (res < 0 || (size_t)res >= out_size) {
        return -1;
    }

    return 0;
}

typedef struct {
    struct stat st;
    char        mode[11];
    char        user[64];
    char        group[64];
    char        date[64];
    char        link[PATH_MAX];
} Entry;

int main(int argc, char *argv[]) {
    DIR           *dir;
    const char    *wd = argc == 1 ? "." : argv[1];
    struct dirent *entry;
    int            err = 0;
    size_t         count = 0, cap = 8;
    Entry         *entries = NULL;
    char         **names = malloc(sizeof(char *) * cap);
    if (names == NULL) {
        perror("malloc() failed");
        return 1;
    }

    dir = opendir(wd);
    if (dir == NULL) {
        fprintf(stderr, "myls: cannot access '%s': %s\n", wd, strerror(errno));
        err = 2;
        goto cleanup;
    }

    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') {
            continue;
        }
        if (count == cap) {
            size_t new_cap = cap * 2;
            char **grown = realloc(names, new_cap * sizeof(char *));
            if (grown == NULL) {
                perror("realloc() failed");
                err = 1;
                goto cleanup;
            }
            names = grown;
            cap = new_cap;
        }
        if ((names[count] = strdup(entry->d_name)) == NULL) {
            perror("strdup() failed");
            err = 1;
            goto cleanup;
        }
        count++;
    }

    qsort(names, count, sizeof *names, cmp_names);

    entries = malloc(count * sizeof *entries);

    char     path[PATH_MAX];
    int      max_bw = 1, max_uw = 1, max_gw = 1, max_lw = 1;
    blkcnt_t total = 0;
    for (size_t i = 0; i < count; i++) {
        if (join_path(path, sizeof path, wd, names[i]) == -1) {
            fprintf(stderr, "Joining path failed\n");
            err = 1;
            goto cleanup;
        }
        if (lstat(path, &entries[i].st) != 0) {
            perror("lstat() failed");
            err = 1;
            goto cleanup;
        }
        entries[i].link[0] = '\0';
        int uw = get_user(entries[i].st.st_uid, entries[i].user, sizeof entries[i].user);
        if (uw > max_uw) {
            max_uw = uw;
        }
        int gw = get_group(entries[i].st.st_gid, entries[i].group, sizeof entries[i].group);
        if (gw > max_gw) {
            max_gw = gw;
        }
        mode_string(entries[i].st.st_mode, entries[i].mode);
        format_date(entries[i].st.st_mtim.tv_sec, entries[i].date, sizeof entries[i].date);
        int lw = spacing(entries[i].st.st_nlink);
        if (lw > max_lw) {
            max_lw = lw;
        }
        int bw = spacing(entries[i].st.st_size);
        if (bw > max_bw) {
            max_bw = bw;
        }
        total += entries[i].st.st_blocks;
        if (S_ISLNK(entries[i].st.st_mode)) {
            ssize_t ll;
            if ((ll = readlink(path, entries[i].link, sizeof entries[i].link - 1)) == -1) {
                perror("readlink() failed");
                err = 1;
                goto cleanup;
            }
            entries[i].link[ll] = '\0';
        }
    }

    printf("total %ju\n", (uintmax_t)(total / 2));

    for (size_t i = 0; i < count; i++) {
        printf("%s %*ju %-*s %-*s %*jd %s %s", entries[i].mode, max_lw,
               (uintmax_t)entries[i].st.st_nlink, max_uw, entries[i].user, max_gw, entries[i].group,
               max_bw, (intmax_t)entries[i].st.st_size, entries[i].date, names[i]);
        if (entries[i].link[0] != '\0') {
            printf(" -> %s", entries[i].link);
        }
        putchar('\n');
    }

cleanup:
    if (dir != NULL) {
        closedir(dir);
    }
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
    free(names);
    free(entries);

    return err;
}
