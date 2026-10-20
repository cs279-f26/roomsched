# roomsched

Meeting-room booking for one day, for a small office. Six rooms, twelve
half-hour slots from 09:00. It runs behind a kiosk front end, which sends one
command per line, and it can also load a day's bookings from the calendar
export with `IMPORT`.

```
$ ./roomsched
roomsched ready
BOOK 0 3 standup
OK room 0 slot 3
SHOW 0
OK 0 Aurora: slot 3 standup
FREE 0
OK 0 Aurora: 0 1 2 4 5 6 7 8 9 10 11
```

## Commands

| Command | Effect |
|---|---|
| `BOOK <room> <slot> <who>` | books a free slot |
| `CANCEL <room> <slot>` | frees a slot |
| `SHOW <room>` | the bookings of a room |
| `FREE <room>` | the free slots of a room |
| `IMPORT <room>,<slot>,<who>` | one line of the calendar export |
| `ROOMS` | the room names |
| `QUIT` | ends the session |

Rooms are 0 to 5, slots 0 to 11, and `<who>` is up to 23 characters.

## Building

`make` builds `./roomsched`; `make test` runs the tests. `make fuzz CC=clang`
builds a libFuzzer harness for the command handler.
