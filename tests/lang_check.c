/* Every compiled language loads as it does on the Q2, and a damaged one never reads out of bounds. */
#include "q2_lang.h"

#include <assert.h>
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static const char *config = "", *lang_dir;
static int copy_there = 1;
static unsigned char damaged[Q2L_FILE_MAX];
static long damaged_size = -1;
static unsigned long inked;

static long reader(const char *path, void *to, unsigned long cap)
{
    if (!strcmp(path, "/mnt/data/config.ini")) {
        unsigned long n = strlen(config);
        assert(n <= cap);
        memcpy(to, config, n);
        return (long)n;
    }
    if (!strncmp(path, "/mnt/data/q2-lang-", 18)) {
        *(char *)to = '#';
        return copy_there ? 1 : -1;
    }
    if (damaged_size >= 0) {
        memcpy(to, damaged, (size_t)damaged_size);
        return damaged_size;
    }
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    long n = (long)fread(to, 1, cap, f);
    fclose(f);
    return n;
}

static void ink(void *context, int x, int y, unsigned alpha)
{
    (void)context; (void)x; (void)y;
    assert(alpha && alpha < 256);
    ++inked;
}

static char english[256][96];
static int widths[256], pxs[256], texts;

static int load(const char *ini) { config = ini; return q2l_init(reader, "/mnt/data", lang_dir); }

int main(int argc, char **argv)
{
    (void)argc;
    lang_dir = argv[1];
    char path[512], line[256];
    snprintf(path, sizeof path, "%s/texts.txt", lang_dir);
    FILE *f = fopen(path, "r");
    assert(f && fgets(line, sizeof line, f));
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "%95[^\t]\t%d\t%d", english[texts], &pxs[texts], &widths[texts]) == 3)
            ++texts;
    fclose(f);
    assert(texts);

    /* English: no key, an empty key, another section, a bad code, no firmware copy, no file. */
    assert(!load("") && !q2l_tr(english[0]));
    assert(!load("[Q2POD]\nLANG=\n") && !load("[SYSSET]\nLANG=vi\n"));
    assert(!load("[Q2POD]\nLANG=../vi\n") && !load("[Q2POD]\nLANGUAGE=vi\n"));
    assert(!load("[Q2POD]\nLANG=xx\n"));
    copy_there = 0;
    assert(!load("[Q2POD]\nLANG=vi\n"));
    copy_there = 1;
    assert(load("[SYSSET]\r\nLANG=de\r\n[Q2POD]\r\n LANG = vi \r\n"));
    assert(!q2l_tr("no such text"));

    DIR *dir = opendir(lang_dir);
    int languages = 0;
    for (struct dirent *e; (e = readdir(dir));) {
        char *dot = strstr(e->d_name, ".q2l"), ini[64];
        if (!dot)
            continue;
        snprintf(ini, sizeof ini, "[Q2POD]\nLANG=%.*s\n", (int)(dot - e->d_name), e->d_name);
        assert(load(ini));
        for (int i = 0; i < texts; ++i) {
            const char *t = q2l_tr(english[i]);
            assert(t);
            int size = q2l_fit(t, pxs[i], widths[i]);
            assert(q2l_width(t, size) > 0 && q2l_width(t, size) <= widths[i]);
            inked = 0;
            q2l_draw(t, size, 0, 0, ink, 0);
            assert(inked);
        }
        ++languages;
    }
    closedir(dir);
    assert(languages);

    snprintf(path, sizeof path, "%s/th.q2l", lang_dir);
    f = fopen(path, "rb");
    static unsigned char good[Q2L_FILE_MAX];
    long n = (long)fread(good, 1, sizeof good, f);
    fclose(f);
    srand(1);
    for (int round = 0; round < 3000; ++round) {
        memcpy(damaged, good, (size_t)n);
        damaged_size = round % 3 ? n : rand() % n;
        for (int k = 0; k < 4; ++k)
            damaged[rand() % (round % 2 ? 1200 : n)] = (unsigned char)rand();
        if (load("[Q2POD]\nLANG=th\n"))
            for (int i = 0; i < texts; ++i) {
                const char *t = q2l_tr(english[i]);
                if (t)
                    q2l_draw(t, q2l_fit(t, 20, 200), 0, 0, ink, 0);
            }
    }
    printf("%d languages load, %d texts fit\n", languages, texts);
    return 0;
}
