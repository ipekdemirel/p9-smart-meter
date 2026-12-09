/* main.c - Tum ekip: modulleri sirayla cagirir */
#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "input.h"
#include "analysis.h"
#include "control.h"
#include "report.h"

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input.csv output.txt\n", argv[0]);
        return EXIT_FAILURE;
    }

    static Record records[MAX_RECORDS];   /* static: yigin (stack) yerine veri alaninda */

    int count = read_records(argv[1], records, MAX_RECORDS);
    if (count < 0) return EXIT_FAILURE;   /* hata mesaji input.c'de yazildi */

    analyse_records(records, count);
    control_records(records, count);

    if (write_report(argv[2], records, count) != 0) return EXIT_FAILURE;

    return EXIT_SUCCESS;
}
