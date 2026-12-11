# Group-11-TK4-Digital-Alarm-Clock

Final project for Basic Programming in C. A console simulation of a digital alarm clock (reference appliance: Casio DQ-748). The program shows the clock state and a numbered menu. The user presses buttons to turn the clock on and off, set the time and the alarm, advance time by one second, snooze or dismiss the alarm, switch between 12-hour and 24-hour display, and view the usage history and energy use.

## Members

| Name | NPM |
|------|-----|
| Fathidhia Athamaheera | 2606819695 |
| Adila Rafa Oktodio | 2606777830 |
| Advait Shinde | 2606818742 |
| Cycilia Yuniarti | 2606819676 |

## How to compile and run

```
gcc main.c -o alarm_clock -Wall
./alarm_clock
```

On Windows (Git Bash or MinGW) run `./alarm_clock.exe` instead.

## Demo video

[![Watch the video] (https://i9.ytimg.com/vi/fIqgi7PnKSk/mqdefault.jpg?sqp=CJz27dgG-oaymwEmCMACELQB8quKqQMa8AEB-AH-DoACuAiKAgwIABABGBYgLSh_MA8=&rs=AOn4CLBvnWondhEQRpOHQcnjNL_Uyat5XQ)] (youtube.com/watch?v=fIqgi7PnKSk&feature=youtu.be)
### [Full video] (youtube.com/watch?v=fIqgi7PnKSk&feature=youtu.be)|

## Features

- Modes: Off, Displaying Time, Setting, Ringing, Snoozed
- Safety conditions: invalid alarm time, and more than three snoozes
- Snooze of 300 seconds, at most three times in a row
- Usage history (up to 50 records) with total time and energy in kWh (assumed power: 3.0 W)

## Files

- `main.c`: the whole program
- `README.md`: this file