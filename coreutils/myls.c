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
#define SIX_MONTHS 15778800

static int cmp_names(const void *a, const void *b) {
    const char *sa = *(char *const *)a;
    const char *sb = *(char *const *)b;
    return strcmp(sa, sb);
}

static void get_user(uid_t uid, char *out, size_t n) {
    struct passwd *pw = getpwuid(uid);
    if (pw != NULL) {
        snprintf(out, n, "%s", pw->pw_name);
    } else {
        snprintf(out, n, "%ju", (uintmax_t)uid);
    }
}

static void get_group(gid_t gid, char *out, size_t n) {
    struct group *gr = getgrgid(gid);
    if (gr != NULL) {
        snprintf(out, n, "%s", gr->gr_name);
    } else {
        snprintf(out, n, "%ju", (uintmax_t)gid);
    }
}

static void format_date(time_t t, char *out, size_t n) {
    time_t curt;
    time(&curt);
    struct tm *modt = localtime(&t);
    if (curt - t <= SIX_MONTHS) {
        strftime(out, n, "%b %e %H:%M", modt);
    } else {
        strftime(out, n, "%b %e  %Y", modt);
    }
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

int main(int argc, char *argv[]) {
    DIR *dir;
    const char *wd = argc == 1 ? "." : argv[1];
    struct dirent *entry;
    struct stat st;
    int err = 0;
    size_t count = 0, cap = 8;
    char **names = malloc(sizeof(char *) * cap);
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

    char path[PATH_MAX];
    char mode[11];
    char user[64], group[64];
    char date[64];
    for (size_t i = 0; i < count; i++) {
        if (join_path(path, sizeof path, wd, names[i]) == -1) {
            fprintf(stderr, "Joining path failed\n");
            err = 1;
            goto cleanup;
        }
        if (lstat(path, &st) != 0) {
            perror("lstat() failed");
            err = 1;
            goto cleanup;
        }
        get_user(st.st_uid, user, sizeof user);
        get_group(st.st_gid, group, sizeof group);
        mode_string(st.st_mode, mode);
        format_date(st.st_mtim.tv_sec, date, sizeof date);
        printf("%s %ju %s %s %ju %s %s\n", mode, (uintmax_t)st.st_nlink, user, group,
               (intmax_t)st.st_size, date, names[i]);
    }

cleanup:
    if (dir != NULL) {
        closedir(dir);
    }
    for (size_t i = 0; i < count; i++) {
        free(names[i]);
    }
    free(names);

    return err;
}
