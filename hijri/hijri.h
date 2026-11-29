/************************************************************************
 *  Copyright (c) 2004, Arabeyes, Nadim Shaikli
 *
 *  A Hijri (Islamic) to/from Gregorian (Christian) date conversion library.
 *  This file contains various structures/prototypes to be used within the
 *  library itself.  Some of these structs are of interest to the user others
 *  shouldn't be.
 *
 *  Notes of importance for correct use:
 *  Tabular conversions are valid down to Hijri civil epoch (622-07-19 C.E)
 *    and return 0 on success
 *  Umm-AlQura conversions are valid between 1420-1450 A.H (1999-04-17 -
 *    2029-05-13 C.E) and return 1 on success
 *  The sDate.event field may be a new heap pointer after every successful
 *    conversion. Free it (but not its elements) before overwriting.
 *  Assume no input validation
 *
 * (www.arabeyes.org - under LGPL license - see COPYING file)
 ************************************************************************/

#ifndef _HIJRI_H
#define _HIJRI_H

/* User-viewable Date structure */
typedef struct
{
    int day;		/* Calendar day */
    int month;		/* Calendar month */
    int year;		/* Calendar year */
    int weekday;        /* Day of the week (0:Sunday, 1:Monday...) */
    int frm_numdays;    /* Number of days in specified input  month */
    int to_numdays;     /* Number of days in resulting output month */
    int to_numdays2;    /* Number of days in resulting output month+1 */
    char *units;	/* Units used to denote before/after epoch */
    char *frm_dname;	/* Converting from - Name of day */
    char *frm_mname;	/* Converting from - Name of month */
    char *frm_dname_sh;	/* Converting from - Name of day   in short format */
    char *frm_mname_sh;	/* Converting from - Name of month in short format */
    char *to_dname;	/* Converting to   - Name of day */
    char *to_mname;	/* Converting to   - Name of month */
    char *to_mname2;	/* Converting to   - Name of month+1 */
    char *to_dname_sh;	/* Converting to   - Name of day   in short format */
    char *to_mname_sh;	/* Converting to   - Name of month in short format */
    char **event;	/* Important events pertaining to date at hand, NULL-terminated */
} sDate;

/* Table populated structure */
typedef struct
{
    int day;
    int month;
    char *event;
} sEvent;

/* Prototypes */

/* Tabular [Dershowitz & Reingold (1990)] */
int h_date(sDate *cdate, int day, int month, int year);
int g_date(sDate *cdate, int day, int month, int year);

/* Umm-AlQura [Alhargan (2003)] */
int G2H(sDate *cdate, int day, int month, int year);
int H2G(sDate *cdate, int day, int month, int year);

/*  Proleptic Gregorian day number */
int g_absolute(int day, int month, int year);

/* days in a month */
int g_numdays(int month, int year);

int fill_datestruct(sDate *fdate, int weekday, int frm_month_num,
		int to_month_num, char *frm_day[], char *frm_day_short[],
		char *frm_month[], char *frm_month_short[], char *to_day[],
		char *to_day_short[], char *to_month[], char *to_month_short[],
		sEvent *farr_table, int farr_size);

#endif  /* _HIJRI_H */
