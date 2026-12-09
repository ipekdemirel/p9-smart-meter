/* input.c - Module 1: CSV okuma ve dogrulama */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "input.h"

/* Satirin sonundaki \n, \r ve bosluklari siler */
static void trim_end(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && isspace((unsigned char)s[n - 1])) {
        s[--n] = '\0';
    }
}

/* Satir sadece bosluk mu? */
static int is_blank(const char *s)
{
    while (*s) {
        if (!isspace((unsigned char)*s)) return 0;
        s++;
    }
    return 1;
}

/* Bir satiri 5 alana ayirir: day,hour,voltage,current,pf
 * Basarili: 1, hatali bicim: 0 (aralik kontrolu burada yok) */
static int parse_line(const char *line, Record *r)
{
    const char *p = line;
    char *end;

    errno = 0;
    long day = strtol(p, &end, 10);
    if (errno == ERANGE || end == p || *end != ',' || day < DAY_MIN || day > DAY_MAX)
        return 0;
    r->day = (int)day;
    p = end + 1;

    errno = 0;
    long hour = strtol(p, &end, 10);
    if (errno == ERANGE || end == p || *end != ',' || hour < HOUR_MIN || hour > HOUR_MAX)
        return 0;
    r->hour = (int)hour;
    p = end + 1;

    r->voltage_V = strtod(p, &end);
    if (end == p || *end != ',') return 0;
    p = end + 1;

    r->current_A = strtod(p, &end);
    if (end == p || *end != ',') return 0;
    p = end + 1;

    r->power_factor = strtod(p, &end);
    if (end == p || *end != '\0') return 0;   /* son alandan sonra fazla bir sey olmamali */

    return 1;
}

/* Aralik kontrolu (R2). Gecerli: 1, gecersiz: 0.
 * NaN gelirse kosullar yanlis cikar -> "gecersiz" sayilir (bilerek bu sekilde yazildi). */
static int check_ranges(const Record *r)
{
    if (!(r->voltage_V >= VOLTAGE_MIN && r->voltage_V <= VOLTAGE_MAX)) return 0;
    if (!(r->current_A >= CURRENT_MIN && r->current_A <= CURRENT_MAX)) return 0;
    if (!(r->power_factor > PF_MIN_EXCL && r->power_factor <= PF_MAX)) return 0;
    return 1;
}

static int fail_line(int line_no)
{
    fprintf(stderr, "ERROR: invalid record at line %d\n", line_no);
    return -1;
}

int read_records(const char *filename, Record records[], int max_records)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open input file '%s'\n", filename);
        return -1;
    }

    char line[MAX_LINE_LEN];
    int  line_no = 0;
    int  count = 0;
    int  prev_key = -1;        /* onceki kaydin day*24+hour degeri */
    int  blank_line_no = 0;    /* araya giren bos satir varsa numarasi */

    while (fgets(line, sizeof(line), fp) != NULL) {
        line_no++;

        /* cok uzun satir: sonunda '\n' yok ve dosya bitmedi */
        if (strchr(line, '\n') == NULL && !feof(fp)) {
            fclose(fp);
            return fail_line(line_no);
        }

        if (line_no == 1) continue;           /* baslik satiri */

        trim_end(line);

        if (is_blank(line)) {                 /* dosya sonundaki bos satirlar serbest */
            if (blank_line_no == 0) blank_line_no = line_no;
            continue;
        }
        if (blank_line_no != 0) {             /* bos satirdan sonra veri var -> bos satir hatali */
            fclose(fp);
            return fail_line(blank_line_no);
        }

        if (count >= max_records) {           /* tasma korumasi */
            fclose(fp);
            return fail_line(line_no);
        }

        Record r;
        memset(&r, 0, sizeof(r));
        if (!parse_line(line, &r) || !check_ranges(&r)) {
            fclose(fp);
            return fail_line(line_no);
        }

        int key = r.day * 24 + r.hour;        /* zaman artmali (R2) */
        if (key <= prev_key) {
            fclose(fp);
            return fail_line(line_no);
        }
        prev_key = key;

        records[count++] = r;
    }
    int read_failed = ferror(fp);
    fclose(fp);

    if (read_failed) {
        fprintf(stderr, "ERROR: cannot read input file '%s'\n", filename);
        return -1;
    }
    /* Eksik veri icin ilk beklenen kaydin satirini bildir. */
    if (count < MIN_RECORDS) {
        return fail_line(line_no + 1);
    }
    return count;
}
