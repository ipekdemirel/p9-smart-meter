/* analysis.c - Module 2: guc, enerji, fiyat donemi */
#include "analysis.h"

/* Saate gore donem (R4): 22-05 NIGHT, 06-16 DAY, 17-21 PEAK */
static Period find_period(int hour)
{
    if (hour >= 17 && hour <= 21) return PERIOD_PEAK;
    if (hour >= 6  && hour <= 16) return PERIOD_DAY;
    return PERIOD_NIGHT;
}

static double find_price(Period p)
{
    switch (p) {
        case PERIOD_NIGHT: return PRICE_NIGHT;
        case PERIOD_DAY:   return PRICE_DAY;
        default:           return PRICE_PEAK;
    }
}

void analyse_records(Record records[], int count)
{
    for (int i = 0; i < count; i++) {
        Record *r = &records[i];
        r->power_kW   = r->voltage_V * r->current_A * r->power_factor / 1000.0;  /* R3 */
        r->energy_kWh = r->power_kW * 1.0;                                       /* 1 saat */
        r->period     = find_period(r->hour);
        r->price_TL   = find_price(r->period);
    }
}
