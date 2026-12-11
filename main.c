/*
 * Group 11 - Assignment PA (Final Project)
 * Adila Rafa Oktodio      2606777830
 * Advait Shinde           2606818742
 * Cycilia Yuniarti        2606819676
 * Fathidhia Athamaheera   2606819695
 * Description: Digital alarm clock simulation (based on Casio DQ-748)
 *              with alarm, snooze, safety conditions and usage history.
 *
 * Compile: gcc main.c -o alarm_clock -Wall
 */

#include <stdio.h>

#define MAX_NAME_LEN 50
#define MAX_HISTORY 50
#define MAX_SNOOZE_COUNT 3
#define SNOOZE_SECONDS 300
#define MENU_COUNT 9

/* ---------- Enums ---------- */

typedef enum {
    MODE_OFF, MODE_DISPLAYING_TIME, MODE_SETTING, MODE_RINGING, MODE_SNOOZED
} ClockMode;

typedef enum {
    SAFETY_OK, SAFETY_INVALID_ALARM_TIME, SAFETY_MAX_SNOOZE_EXCEEDED
} SafetyStatus;

/* ---------- Strings (indexed by the enums / menu number - 1) ---------- */

const char *MODE_NAMES[] = {"Off", "Displaying Time", "Setting", "Ringing", "Snoozed"};

const char *SAFETY_NAMES[] = {"OK", "Invalid alarm time", "Snoozed more than three times"};

const char *MENU_NAMES[MENU_COUNT] = {
    "Power On / Off",
    "Run One Second (Enter)",
    "Set Time",
    "Set Alarm",
    "Enable / Disable Alarm",
    "Snooze",
    "Stop / Dismiss Alarm",
    "12 / 24 Hour Mode",
    "View Usage History"
};

/* ---------- Structs ---------- */

typedef struct {
    int hour;     /* 0-23 */
    int minute;   /* 0-59 */
    int second;   /* 0-59 */
} TimeOfDay;

typedef struct {
    ClockMode mode;
    char setting[MAX_NAME_LEN];   /* e.g. "24H, alarm 07:00 ON", "Snooze #2" */
    int duration_seconds;
} UsageRecord;

typedef struct {
    char appliance_name[MAX_NAME_LEN];  /* "Digital Alarm Clock" */
    double power_watts;                 /* rated power, assumed 3.0 W */
    ClockMode mode;
    TimeOfDay current_time;
    TimeOfDay alarm_time;
    int alarm_enabled;                  /* 1 = ON, 0 = OFF */
    int is_24_hour;                     /* 1 = 24-hour, 0 = 12-hour AM/PM */
    int snooze_count;                   /* 0-3 */
    int remaining_time;                 /* snooze countdown in seconds */
    int mode_seconds;                   /* seconds spent in the current mode */
    SafetyStatus safety_status;
    UsageRecord history[MAX_HISTORY];   /* usage history: array of structs */
    int history_count;                  /* never exceeds MAX_HISTORY */
} AlarmClock;

/* ---------- Prototypes ---------- */

/* Fathidhia */
void init_clock(AlarmClock *clock);
void display_status_and_menu(const AlarmClock *clock);
int read_menu_choice(int min, int max);
void power_toggle(AlarmClock *clock);
/* helpers added by Fathidhia (not in TK-4 list) */
void print_time(const TimeOfDay *t, int is_24_hour, int show_seconds);
int is_choice_allowed(const AlarmClock *clock, int choice);

/* Cycilia */
const char *get_mode_name(ClockMode mode);
void record_usage(UsageRecord history[], int *count, ClockMode mode, const char *setting, int duration);
void change_mode(AlarmClock *clock, ClockMode new_mode);
void display_usage_history(const UsageRecord history[], int count, double power_watts);

/* Adila */
int validate_time_input(int hour, int minute);
void set_current_time(AlarmClock *clock);
void set_alarm_time(AlarmClock *clock);
void toggle_alarm_enabled(AlarmClock *clock);

/* Advait */
void advance_one_second(AlarmClock *clock);
void handle_snooze(AlarmClock *clock);
void dismiss_alarm(AlarmClock *clock);
void toggle_hour_format(AlarmClock *clock);

/* ---------- main ---------- */

int main(void)
{
    AlarmClock clock;
    int choice;
    int running = 1;

    init_clock(&clock);
    printf("===== %s =====\n", clock.appliance_name);

    while (running)
    {
        display_status_and_menu(&clock);
        choice = read_menu_choice(1, MENU_COUNT);

        if (!is_choice_allowed(&clock, choice))
        {
            printf("That button is not available now.\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                power_toggle(&clock);
                if (clock.mode == MODE_OFF)
                {
                    running = 0;
                }
                break;
            case 2:
                advance_one_second(&clock);
                break;
            case 3:
                set_current_time(&clock);
                break;
            case 4:
                set_alarm_time(&clock);
                break;
            case 5:
                toggle_alarm_enabled(&clock);
                break;
            case 6:
                handle_snooze(&clock);
                break;
            case 7:
                dismiss_alarm(&clock);
                break;
            case 8:
                toggle_hour_format(&clock);
                break;
            case 9:
                display_usage_history(clock.history, clock.history_count, clock.power_watts);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    /* usage summary and goodbye message when the clock is turned off */
    display_usage_history(clock.history, clock.history_count, clock.power_watts);
    printf("Goodbye!\n");
    return 0;
}

/* ================= Fathidhia (TODO) ================= */

/* Fills the starting state of the clock. */
void init_clock(AlarmClock *clock)
{
    const char *name = "Digital Alarm Clock";
    int i = 0;

    /* copy the name without going past the end of the array */
    while (name[i] != '\0' && i < MAX_NAME_LEN - 1)
    {
        clock->appliance_name[i] = name[i];
        i++;
    }
    clock->appliance_name[i] = '\0';

    clock->power_watts = 3.0;
    clock->mode = MODE_OFF;
    clock->current_time.hour = 0;
    clock->current_time.minute = 0;
    clock->current_time.second = 0;
    clock->alarm_time.hour = 0;
    clock->alarm_time.minute = 0;
    clock->alarm_time.second = 0;
    clock->alarm_enabled = 0;
    clock->is_24_hour = 1;
    clock->snooze_count = 0;
    clock->remaining_time = 0;
    clock->mode_seconds = 0;
    clock->safety_status = SAFETY_OK;
    clock->history_count = 0;
}

/* Prints a time as HH:MM[:SS] in 24-hour or 12-hour AM/PM format. */
void print_time(const TimeOfDay *t, int is_24_hour, int show_seconds)
{
    int h = t->hour;
    const char *suffix = "";

    if (!is_24_hour)
    {
        suffix = (h >= 12) ? " PM" : " AM";
        h = h % 12;
        if (h == 0)
        {
            h = 12;
        }
    }

    printf("%02d:%02d", h, t->minute);
    if (show_seconds)
    {
        printf(":%02d", t->second);
    }
    printf("%s", suffix);
}

/* Returns 1 if the menu button can be used in the clock's current mode. */
int is_choice_allowed(const AlarmClock *clock, int choice)
{
    ClockMode m = clock->mode;

    if (choice == 1)
    {
        return 1;               /* power button works in every mode */
    }
    if (m == MODE_OFF)
    {
        return 0;               /* nothing else works while Off */
    }

    switch (choice)
    {
        case 2:
            return (m == MODE_DISPLAYING_TIME || m == MODE_RINGING || m == MODE_SNOOZED);
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
            return (m == MODE_DISPLAYING_TIME);
        case 6:
            return (m == MODE_RINGING);
        case 7:
            return (m == MODE_RINGING || m == MODE_SNOOZED);
        default:
            return 0;
    }
}

/* Prints the clock status and only the buttons allowed in the current mode. */
void display_status_and_menu(const AlarmClock *clock)
{
    int i;

    printf("\n----------------------------------------\n");
    printf("Time   : ");
    print_time(&clock->current_time, clock->is_24_hour, 1);
    printf("\nMode   : %s\n", get_mode_name(clock->mode));

    printf("Alarm  : %s (", clock->alarm_enabled ? "ON" : "OFF");
    print_time(&clock->alarm_time, clock->is_24_hour, 0);
    printf(")\n");

    printf("Snooze : %d of %d used", clock->snooze_count, MAX_SNOOZE_COUNT);
    if (clock->mode == MODE_SNOOZED)
    {
        printf(", %d s left", clock->remaining_time);
    }
    printf("\nSafety : %s\n", SAFETY_NAMES[clock->safety_status]);

    if (clock->mode == MODE_RINGING)
    {
        printf("*** ALARM RINGING! ***\n");
    }

    printf("Buttons:\n");
    for (i = 1; i <= MENU_COUNT; i++)
    {
        if (is_choice_allowed(clock, i))
        {
            printf("  %d. %s\n", i, MENU_NAMES[i - 1]);
        }
    }
}

/* Reads a menu number; asks again until it is an integer from min to max. */
int read_menu_choice(int min, int max)
{
    int choice = 0;
    int valid = 0;
    int ch;

    while (!valid)
    {
        printf("Choose (%d-%d): ", min, max);
        if (scanf("%d", &choice) == 1 && choice >= min && choice <= max)
        {
            valid = 1;
        }
        else
        {
            printf("Invalid choice.\n");
        }

        /* throw away the rest of the line, e.g. letters like "abc" */
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
    }
    return choice;
}

/* Turns the clock on (Displaying Time) or off (logs the last period). */
void power_toggle(AlarmClock *clock)
{
    if (clock->mode == MODE_OFF)
    {
        change_mode(clock, MODE_DISPLAYING_TIME);
        printf("Clock turned ON.\n");
    }
    else
    {
        change_mode(clock, MODE_OFF);
        printf("Clock turned OFF.\n");
    }
}

/* ================= Cycilia (TODO) ================= */

/* TODO Cycilia: add the "Unknown" check for a mode outside the array. */
/* Returns the mode name from MODE_NAMES, or "Unknown" if the value is
 * outside the array. */
const char *get_mode_name(ClockMode mode)
{
    int m = (int)mode;

    if (m < 0 || m > MODE_SNOOZED)
    {
        return "Unknown";
    }
    return MODE_NAMES[m];
}

/* TODO Cycilia: add one record if there is space, else print "history full". */
/* Adds one record to the history if there is space, otherwise prints a
 * "history full" warning. The array is never written out of bounds. */
void record_usage(UsageRecord history[], int *count, ClockMode mode, const char *setting, int duration)
{
    int i = 0;

    if (*count >= MAX_HISTORY)
    {
        printf("Warning: history full, this record was not saved.\n");
        return;
    }

    history[*count].mode = mode;

    /* copy the setting text without going past the end of the array */
    while (setting[i] != '\0' && i < MAX_NAME_LEN - 1)
    {
        history[*count].setting[i] = setting[i];
        i++;
    }
    history[*count].setting[i] = '\0';

    history[*count].duration_seconds = duration;
    (*count)++;
}

/* TODO Cycilia: log the old mode's period with record_usage, reset mode_seconds. */
/* Logs the period of the old mode with record_usage (if it lasted at least
 * one second), then switches to new_mode and resets mode_seconds. */
void change_mode(AlarmClock *clock, ClockMode new_mode)
{
    char setting[MAX_NAME_LEN];

    if (clock->mode_seconds > 0)
    {
        snprintf(setting, MAX_NAME_LEN, "%s, alarm %02d:%02d %s",
                 clock->is_24_hour ? "24H" : "12H",
                 clock->alarm_time.hour,
                 clock->alarm_time.minute,
                 clock->alarm_enabled ? "ON" : "OFF");
        record_usage(clock->history, &clock->history_count,
                     clock->mode, setting, clock->mode_seconds);
    }

    clock->mode = new_mode;
    clock->mode_seconds = 0;
}


/* TODO Cycilia: print every record, number of uses, total time and kWh. */
/* Prints every record, then the number of uses, the total time and the
 * estimated energy in kWh. */
void display_usage_history(const UsageRecord history[], int count, double power_watts)
{
    int i;
    int total_seconds = 0;
    double kwh;

    printf("\n===== Usage History =====\n");
    if (count == 0)
    {
        printf("No usage recorded yet.\n");
    }
    else
    {
        printf("%-4s %-16s %-26s %s\n", "No", "Mode", "Setting", "Duration (s)");
        for (i = 0; i < count; i++)
        {
            printf("%-4d %-16s %-26s %d\n", i + 1,
                   get_mode_name(history[i].mode),
                   history[i].setting,
                   history[i].duration_seconds);
            total_seconds += history[i].duration_seconds;
        }
    }

    kwh = power_watts * total_seconds / 3600.0 / 1000.0;
    printf("Number of uses : %d\n", count);
    printf("Total time     : %d s\n", total_seconds);
    printf("Energy used    : %.6f kWh\n", kwh);
    printf("=========================\n");
}


/* ================= Adila (TODO) ================= */

/* TODO Adila: return 1 if hour is 0-23 and minute is 0-59, otherwise 0. */
/* Reads one integer from the keyboard. Returns 1 if a number was typed,
 * 0 if not (for example letters). The rest of the line is thrown away.
 * It is written before the functions that use it, so it needs no prototype. */
int read_integer(int *value)
{
    int ok;
    int ch;

    ok = (scanf("%d", value) == 1);
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
    return ok;
}
/* Returns 1 if hour is 0-23 and minute is 0-59, otherwise 0. */
int validate_time_input(int hour, int minute)
{
    if (hour >= 0 && hour <= 23 && minute >= 0 && minute <= 59)
    {
        return 1;
    }
    return 0;
}

/* TODO Adila: enter Setting, read hour and minute, validate, update the clock. */
/* Enters Setting, reads and validates hour and minute, updates the clock,
 * then returns to Displaying Time. An invalid entry leaves the time unchanged. */
void set_current_time(AlarmClock *clock)
{
    int h = 0, m = 0;
    int valid = 0;

    change_mode(clock, MODE_SETTING);

    printf("Enter hour (0-23): ");
    if (read_integer(&h))
    {
        printf("Enter minute (0-59): ");
        if (read_integer(&m) && validate_time_input(h, m))
        {
            valid = 1;
        }
    }

    if (valid)
    {
        clock->current_time.hour = h;
        clock->current_time.minute = m;
        clock->current_time.second = 0;   /* start from 0 seconds */
        printf("Time is now ");
        print_time(&clock->current_time, clock->is_24_hour, 1);
        printf("\n");
    }
    else
    {
        printf("Invalid time Hour must be 0-23 and minute 0-59.\n");
    }

    change_mode(clock, MODE_DISPLAYING_TIME);
}

/* TODO Adila: read alarm time; store it if valid, else INVALID_ALARM_TIME. */
/* Reads the alarm time. If valid: stores it and clears the safety fault.
 * If invalid: sets INVALID_ALARM_TIME, disarms the alarm, keeps the old time. */
void set_alarm_time(AlarmClock *clock)
{
    int h = 0, m = 0;
    int valid = 0;

    change_mode(clock, MODE_SETTING);

    printf("Enter alarm hour (0-23): ");
    if (read_integer(&h))
    {
        printf("Enter alarm minute (0-59): ");
        if (read_integer(&m) && validate_time_input(h, m))
        {
            valid = 1;
        }
    }

    if (valid)
    {
        clock->alarm_time.hour = h;
        clock->alarm_time.minute = m;
        clock->alarm_time.second = 0;
        clock->safety_status = SAFETY_OK;
        printf("Alarm set to ");
        print_time(&clock->alarm_time, clock->is_24_hour, 0);
        printf("\n");
    }
    else
    {
        clock->safety_status = SAFETY_INVALID_ALARM_TIME;
        clock->alarm_enabled = 0;   /* dont let a wrong alarm ring */
        printf("Invalid alarm time Alarm is turned off.\n");
    }

    change_mode(clock, MODE_DISPLAYING_TIME);
}

/* TODO Adila: arm or disarm the alarm (refuse while the alarm time is invalid). */
/* Arms or disarms the alarm. Arming is refused while the alarm time is invalid.
 * Arming also clears the max-snooze fault and resets the snooze counter. */
void toggle_alarm_enabled(AlarmClock *clock)
{
    /* alarm is on so turn it off */
    if (clock->alarm_enabled == 1)
    {
        clock->alarm_enabled = 0;
        printf("Alarm is OFF\n");
        return;
    }

    /* cannot turn on if the alarm time is invalid */
    if (clock->safety_status == SAFETY_INVALID_ALARM_TIME)
    {
        printf("Cannot turn on the alarm, set a valid alarm time first.\n");
        return;
    }

    clock->alarm_enabled = 1;
    clock->snooze_count = 0;
    clock->safety_status = SAFETY_OK;   /* clears the snooze warnning if there was one */
    printf("Alarm is ON (");
    print_time(&clock->alarm_time, clock->is_24_hour, 0);
    printf(")\n");
}

/* ================= Advait (TODO) ================= */

/* Moves the clock forward one second (with minute/hour/day roll-over),
 * counts the snooze down, and starts Ringing when the alarm time is reached
 * or the snooze time is over. */
/* Moves the clock forward one second (with minute/hour/day roll-over),
 * counts the snooze down, and starts Ringing when the alarm time is reached
 * or the snooze time is over. */
void advance_one_second(AlarmClock *clock)
{
    TimeOfDay *t = &clock->current_time;

    if (clock->mode == MODE_OFF)
    {
        return;    /* the clock does not run while it is Off */
    }

    /* 1. the clock moves forward one second */
    t->second++;
    if (t->second >= 60)
    {
        t->second = 0;
        t->minute++;
        if (t->minute >= 60)
        {
            t->minute = 0;
            t->hour++;
            if (t->hour >= 24)
            {
                t->hour = 0;
            }
        }
    }
    clock->mode_seconds++;

    /* 2. check what this second changes */
    if (clock->mode == MODE_SNOOZED)
    {
        clock->remaining_time--;
        if (clock->remaining_time <= 0)
        {
            clock->remaining_time = 0;
            printf("Snooze time is over!\n");
            change_mode(clock, MODE_RINGING);
        }
    }
    else if (clock->mode == MODE_DISPLAYING_TIME
             && clock->alarm_enabled
             && t->hour == clock->alarm_time.hour
             && t->minute == clock->alarm_time.minute
             && t->second == 0)
    {
        printf("Alarm time reached!\n");
        change_mode(clock, MODE_RINGING);
    }
}

/* Starts a 300 s snooze if fewer than three snoozes were used.
 * On the 4th snooze (more than three) the alarm is stopped and disarmed. */
void handle_snooze(AlarmClock *clock)
{
    if (clock->mode != MODE_RINGING)
    {
        printf("Snooze only works while the alarm is ringing.\n");
        return;
    }

    if (clock->snooze_count < MAX_SNOOZE_COUNT)
    {
        clock->snooze_count++;
        clock->remaining_time = SNOOZE_SECONDS;
        change_mode(clock, MODE_SNOOZED);
        printf("Snoozed (%d of %d). The alarm rings again in %d s.\n",
               clock->snooze_count, MAX_SNOOZE_COUNT, SNOOZE_SECONDS);
    }
    else
    {
        /* safety condition: snoozed more than three times */
        clock->safety_status = SAFETY_MAX_SNOOZE_EXCEEDED;
        clock->alarm_enabled = 0;
        clock->snooze_count = 0;
        clock->remaining_time = 0;
        change_mode(clock, MODE_DISPLAYING_TIME);
        printf("Snoozed more than three times, alarm cancelled.\n");
    }
}

/* Stops a ringing or snoozed alarm, resets the snooze counter and the
 * remaining time, and returns to Displaying Time. */
void dismiss_alarm(AlarmClock *clock)
{
    if (clock->mode != MODE_RINGING && clock->mode != MODE_SNOOZED)
    {
        printf("There is no active alarm to dismiss.\n");
        return;
    }

    clock->snooze_count = 0;
    clock->remaining_time = 0;
    change_mode(clock, MODE_DISPLAYING_TIME);
    printf("Alarm dismissed.\n");
}

/* Switches between 24-hour and 12-hour AM/PM display. */
/* Switches between 24-hour and 12-hour AM/PM display. */
void toggle_hour_format(AlarmClock *clock)
{
    clock->is_24_hour = !clock->is_24_hour;
    printf("Time format: %s\n", clock->is_24_hour ? "24-hour" : "12-hour AM/PM");
}