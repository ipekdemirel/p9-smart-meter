/* report.c - Module 4: saatlik tablo ve SUMMARY */
#include <stdio.h>
#include "report.h"
#include "control.h"     /* period_name(), alert_name() */

int write_report(const char *filename, const Record records[], int count)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        fprintf(stderr, "ERROR: cannot open output file '%s'\n", filename);
        return -1;
    }

    fprintf(fp, "SMART METER BILLING REPORT\n");
    fprintf(fp, "Prices TL/kWh: NIGHT %.2f, DAY %.2f, PEAK %.2f. Contract power: %.2f kW\n",
            PRICE_NIGHT, PRICE_DAY, PRICE_PEAK, CONTRACT_POWER_KW);
    fprintf(fp, "Day,Hour,Power_kW,Energy_kWh,Period,Price_TL,Cost_TL,Alert\n");

    /* Toplamlar: hesap sirasinda yuvarlama YOK, sadece yazdirirken */
    double total_energy = 0.0, e_night = 0.0, e_day = 0.0, e_peak = 0.0;
    double base_cost = 0.0, penalty = 0.0;
    int n_overload = 0, n_lowv = 0, n_lowpf = 0;
    int peak_idx = 0;

    for (int i = 0; i < count; i++) {
        const Record *r = &records[i];

        fprintf(fp, "%d,%d,%.2f,%.2f,%s,%.2f,%.2f,%s\n",
                r->day, r->hour, r->power_kW, r->energy_kWh,
                period_name(r->period), r->price_TL, r->cost_TL,
                alert_name(r->alert));

        total_energy += r->energy_kWh;
        if (r->period == PERIOD_NIGHT)      e_night += r->energy_kWh;
        else if (r->period == PERIOD_DAY)   e_day   += r->energy_kWh;
        else                                e_peak  += r->energy_kWh;

        base_cost += r->base_cost_TL;
        penalty   += r->penalty_TL;

        if (r->alert == ALERT_OVERLOAD)         n_overload++;
        else if (r->alert == ALERT_LOW_VOLTAGE) n_lowv++;
        else if (r->alert == ALERT_LOW_PF)      n_lowpf++;

        /* esitlikte ilk kayit kalsin: sadece kesin buyukse degistir */
        if (r->power_kW > records[peak_idx].power_kW + 1e-9) peak_idx = i;
    }

    fprintf(fp, "SUMMARY\n");
    fprintf(fp, "Total energy: %.2f kWh\n", total_energy);
    fprintf(fp, "Energy by period: NIGHT=%.2f kWh, DAY=%.2f kWh, PEAK=%.2f kWh\n",
            e_night, e_day, e_peak);
    fprintf(fp, "Energy cost: %.2f TL\n", base_cost);
    fprintf(fp, "Power factor penalty: %.2f TL\n", penalty);
    fprintf(fp, "Total bill: %.2f TL\n", base_cost + penalty);
    fprintf(fp, "Peak power: %.2f kW at day %d hour %d\n",
            records[peak_idx].power_kW, records[peak_idx].day, records[peak_idx].hour);
    fprintf(fp, "Alert counts: OVERLOAD=%d, LOW_VOLTAGE=%d, LOW_PF=%d\n",
            n_overload, n_lowv, n_lowpf);

    if (fclose(fp) != 0) {
        fprintf(stderr, "ERROR: cannot write output file '%s'\n", filename);
        return -1;
    }
    return 0;
}
