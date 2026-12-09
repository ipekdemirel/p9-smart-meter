/* control.c - Module 3: maliyet, ceza ve uyari */
#include "control.h"

const char *period_name(Period p)
{
    switch (p) {
        case PERIOD_NIGHT: return "NIGHT";
        case PERIOD_DAY:   return "DAY";
        default:           return "PEAK";
    }
}

const char *alert_name(Alert a)
{
    switch (a) {
        case ALERT_OVERLOAD:    return "OVERLOAD";
        case ALERT_LOW_VOLTAGE: return "LOW_VOLTAGE";
        case ALERT_LOW_PF:      return "LOW_PF";
        default:                return "NONE";
    }
}

/* Oncelik sirasi (R6): OVERLOAD > LOW_VOLTAGE > LOW_PF > NONE */
static Alert choose_alert(const Record *r)
{
    if (r->power_kW > CONTRACT_POWER_KW + TOLERANCE)       return ALERT_OVERLOAD;
    if (r->voltage_V < LOW_VOLTAGE_LIMIT - TOLERANCE)      return ALERT_LOW_VOLTAGE;
    if (r->power_factor < PF_LIMIT - TOLERANCE)            return ALERT_LOW_PF;
    return ALERT_NONE;
}

void control_records(Record records[], int count)
{
    for (int i = 0; i < count; i++) {
        Record *r = &records[i];

        r->base_cost_TL = r->energy_kWh * r->price_TL;                 /* R5 */

        if (r->power_factor < PF_LIMIT - TOLERANCE)                    /* ceza sadece PF'ye bagli */
            r->penalty_TL = PF_PENALTY_RATE * r->base_cost_TL;
        else
            r->penalty_TL = 0.0;

        r->cost_TL = r->base_cost_TL + r->penalty_TL;
        r->alert   = choose_alert(r);                                  /* R6 */
    }
}
