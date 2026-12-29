// SPDX-License-Identifier: GPL-3.0-or-later
/* Independently installed calendar. No Calendar application ABI is exported. */
#include <infiltratr/core.h>
#include <infiltratr/temporal_calendar.h>
#ifndef _WIN32
#include <langinfo.h>
#endif
#include "calendar-engine-types.h"
#include "calendar-arithmetic.h"
#include "calendar-custom.h"
#include "calendar-historical.h"
#include "calendar-swedish.h"
#include "catalogue.h"
#include "julian-day.h"
#include <string.h>

typedef struct ResourceCalendar ResourceCalendar;
typedef gint64 (*ResourceNavigateFunc)(const ResourceCalendar *, gint64, gint);
struct ResourceCalendar {
    CalendarCalendarMode mode;
    gboolean (*fields_from_jdn)(const ResourceCalendar *,gint64,CalendarCalendarFields *);
    gint64 (*period_start)(const ResourceCalendar *,gint64);
    ResourceNavigateFunc add_periods;
    ResourceNavigateFunc add_years;
};

static gboolean
arithmetic_fields(const ResourceCalendar *provider,
                  gint64 jdn,
                  CalendarCalendarFields *fields)
{
    const ResourceCalendar *builtin = provider;

    return calendar_arithmetic_fields_from_jdn(
        builtin->mode, jdn, fields);
}

static gint64
arithmetic_period_start(const ResourceCalendar *provider,
                        gint64 jdn)
{
    const ResourceCalendar *builtin = provider;

    return calendar_arithmetic_month_start(builtin->mode, jdn);
}

static gint64
arithmetic_add_periods(const ResourceCalendar *provider,
                       gint64 jdn,
                       gint amount)
{
    const ResourceCalendar *builtin = provider;

    return calendar_arithmetic_add_months(
        builtin->mode, jdn, amount);
}

static gint64
arithmetic_add_years(const ResourceCalendar *provider,
                     gint64 jdn,
                     gint amount)
{
    const ResourceCalendar *builtin = provider;

    return calendar_arithmetic_add_years(
        builtin->mode, jdn, amount);
}

#define RESOURCE_OPERATIONS arithmetic_fields, arithmetic_period_start, arithmetic_add_periods, arithmetic_add_years
static const ResourceCalendar native = {
    RESOURCE_MODE, RESOURCE_OPERATIONS
};
/* Keep the established conversion limits on all operations. */
static bool provider_jdn_supported(int64_t jdn)
{
    return jdn >= INT64_C(2440588) - INT64_C(100000000) &&
           jdn <= INT64_C(2440588) + INT64_C(99999999);
}

static bool fields(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn, InfiltratrTemporalCalendarFields *result)
{
    CalendarCalendarFields value;
    (void)self;
    if (result == NULL || !provider_jdn_supported(jdn) ||
        !native.fields_from_jdn(&native,jdn,&value))
        return false;
    *result = (InfiltratrTemporalCalendarFields){
        value.year, value.month, value.day, value.auxiliary, value.special != FALSE };
    return true;
}
static bool format(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn, InfiltratrTemporalCalendarDatePart part,
    char *buffer, size_t capacity, size_t *length)
{
    // Format the very same fields used for conversion and navigation.
    InfiltratrTemporalCalendarFields date;
    if (!buffer || capacity == 0U || part < INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY ||
        part > INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL ||
        !fields(self, jdn, &date)) return false;
    static const char *const months[] = {"Meskerem", "Tikimt", "Hidar", "Tahsas", "Tir", "Yekatit", "Megabit", "Miyazya", "Ginbot", "Sene", "Hamle", "Nehase", "Pagume"};
    if (date.month < 1 || (size_t)date.month > G_N_ELEMENTS(months)) return false;
    const int w = (int)((jdn % 7 + 7) % 7);
    static const char *const days[] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
    const char *weekday = days[w];
    const char *month = months[date.month - 1];
#ifndef _WIN32
    const char *day_name = nl_langinfo((nl_item)(DAY_1 + ((w + 1) % 7)));
    if (day_name && *day_name && g_utf8_validate(day_name, -1, NULL)) weekday = day_name;
#endif
    const char *language = g_get_language_names()[0];
    const gboolean local = language && strncmp(language, "am", 2U) == 0;
    if (local) {
        static const char *const translated[] = {"መስከረም", "ጥቅምት", "ኅዳር", "ታኅሣሥ", "ጥር", "የካቲት", "መጋቢት", "ሚያዝያ", "ግንቦት", "ሰኔ", "ሐምሌ", "ነሐሴ", "ጳጉሜን"};
        static const char *const names[] = {"ሰኞ", "ማክሰኞ", "ረቡዕ", "ሐሙስ", "ዓርብ", "ቅዳሜ", "እሑድ"};
        weekday = names[w];
        month = translated[date.month - 1];
    }
    char year[96];
    const char *prefix = "";
    g_snprintf(year, sizeof year, "%s%s%" G_GINT64_FORMAT, prefix, "", (gint64)date.year);
    gchar *result = NULL;
    switch (part) {
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_DAY: result = g_strdup_printf("%d", date.day); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_MONTH: result = g_strdup(month); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_YEAR: result = g_strdup(year); break;
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_SHORT:
    case INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL: {
        const gboolean full = part == INFILTRATR_TEMPORAL_CALENDAR_DATE_PART_FULL;
        result = g_strdup_printf("%s%s%d %s %s%s", full ? weekday : "", full ? ", " : "",
                                 date.day, month, year, "");
        break;
    }
    default: return false;
    }
    const size_t size = strlen(result);
    if (size >= capacity) { g_free(result); return false; }
    memcpy(buffer, result, size + 1U);
    if (length) *length = size;
    g_free(result);
    return true;
}
static bool start(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn, int64_t *result)
{
    CalendarCalendarFields value;
    if (result == NULL || !fields(self,jdn,&(InfiltratrTemporalCalendarFields){0}))
        return false;
    const int64_t candidate=native.period_start(&native,jdn);
    if (!provider_jdn_supported(candidate) ||
        !native.fields_from_jdn(&native,candidate,&value)) return false;
    *result=candidate;
    return true;
}
static bool navigate(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn,int32_t amount,int64_t *result,ResourceNavigateFunc operation)
{
    CalendarCalendarFields value;
    if (result == NULL || !fields(self,jdn,&(InfiltratrTemporalCalendarFields){0}))
        return false;
    const int64_t candidate=operation(&native,jdn,amount);
    if (!provider_jdn_supported(candidate) ||
        !native.fields_from_jdn(&native,candidate,&value)) return false;
    *result=candidate;
    return true;
}
static bool periods(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn,int32_t amount,int64_t *result)
{ return navigate(self,jdn,amount,result,native.add_periods); }
static bool years(const InfiltratrTemporalCalendarProvider *self,
    int64_t jdn,int32_t amount,int64_t *result)
{ return navigate(self,jdn,amount,result,native.add_years); }
static const InfiltratrTemporalResourceMetadata metadata = {
    sizeof(InfiltratrTemporalResourceMetadata),
    INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    INFILTRATR_TEMPORAL_RESOURCE_CALENDAR,RESOURCE_ID,INFILTRATR_TEMPORAL_DISPLAY_NAME,false,false,false
};
static const InfiltratrTemporalCalendarProvider provider = {
    sizeof(InfiltratrTemporalCalendarProvider),
    INFILTRATR_TEMPORAL_CALENDAR_PROVIDER_ABI,RESOURCE_ID,
    fields,format,start,periods,years
};
#if defined(_WIN32)
#define RESOURCE_EXPORT __declspec(dllexport)
#else
#define RESOURCE_EXPORT __attribute__((visibility("default")))
#endif
RESOURCE_EXPORT const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1(void);
RESOURCE_EXPORT const InfiltratrTemporalCalendarProvider *infiltratr_temporal_calendar_provider_v1(void);
RESOURCE_EXPORT const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1(void) { return &metadata; }
RESOURCE_EXPORT const InfiltratrTemporalCalendarProvider *infiltratr_temporal_calendar_provider_v1(void) { return &provider; }
