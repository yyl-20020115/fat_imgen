/*
Author: Jelle Geerts

Usage of the works is permitted provided that this instrument is
retained with the works, so that any entity that uses the works is
notified of this instrument.

DISCLAIMER: THE WORKS ARE WITHOUT WARRANTY.
*/

#include "fat12.h"
#include "error.h"
#include <time.h>
#include <string.h>

/*
 * Gives the directory entry a date and time stamp.
 *
 * Parameters:
 *   e [in/out]
 *     A pointer to the directory entry.
 *   set_cdatetime [in]
 *     Update the creation date and time.
 *   set_adate [in]
 *     Update the access date.
 *   set_mdatetime [in]
 *     Update the modification date and time.
 *
 * Returns:
 *   Nothing.
 */
void
fat12_stamp_entry(struct fat12_dir_ent *e, int set_cdatetime, int set_adate,
                  int set_mdatetime) {

    time_t raw_time;
    struct tm *tm;
    struct fat12_dos_time t;
    struct fat12_dos_date d;

    if (time(&raw_time) == -1) {
        FERROR(("Could not get the current time.\n"));
        return;
    }

    tm = localtime(&raw_time);

    d.date = tm->tm_mday;
    d.month = tm->tm_mon + 1;
    d.year = tm->tm_year - 80;

    t.two_secs = tm->tm_sec >> 1;
    t.minutes = tm->tm_min;
    t.hours = tm->tm_hour;

    if (set_cdatetime) {
        memcpy(&e->cdate, &d, sizeof(e->cdate));
        memcpy(&e->ctime, &t, sizeof(e->ctime));
        e->ctime_ms = 0;
    }

    if (set_adate)
        memcpy(&e->adate, &d, sizeof(e->adate));

    if (set_mdatetime) {
        memcpy(&e->mdate, &d, sizeof(e->mdate));
        memcpy(&e->mtime, &t, sizeof(e->mtime));
    }
}
