# Smart Campus Parking System

A console-based parking management program written in C. It tracks vehicles entering and leaving a small campus car park, blocks duplicate entries, shows live availability, and prints a receipt with the parking fee when a vehicle exits.

**By APEX**
**Team Members -**
1. Akshat Taganiya - UI
2. Shriyansh Supaker - Billing and exit
3. Sushant Kumar - Management

---

## Features

- **Vehicle entry**: assigns the first free slot and records the entry time.
- **Vehicle exit**: calculates the fee, prints a formatted receipt, and frees the slot.
- **Live availability bar**: shows occupied/free slots, colour-coded (green = plenty, yellow = 2 or fewer left, red = full).
- **Status table**: lists every slot with its vehicle and entry time.
- **Input validation**: rejects bad time formats, out-of-range times, duplicate registrations, and exit times earlier than entry times.
- **Coloured terminal UI** using ANSI escape codes and box-drawing characters.

---

## Project Structure

| File | Owner | Responsibility |
|------|-------|----------------|
| `parking.h` | Shared | Constants, colour macros, `Vehicle` struct, function prototypes |
| `A1_Management.c` | Person 1 | Vehicle and parking management: input helpers, slot lookup, vehicle entry, and the shared `lot` array |
| `A2_Billing-and-exit.c` | Person 2 | Vehicle exit, fee calculation, and receipt printing |
| `A3_UI.c` | Person 3 | Banner, dashboard, status screen, main menu, and program integration (`main`) |
| `parking.exe` | n/a | Pre-built Windows executable |

---

## Building

All three `.c` files must be compiled together.

**Linux / macOS (GCC or Clang)**

```bash
gcc A1_Management.c A2_Billing-and-exit.c A3_UI.c -o parking
./parking
```

**Windows (MinGW / GCC)**

```bash
gcc -Wall -Wextra A1_Management.c A2_Billing-and-exit.c A3_UI.c -o parking.exe
./parking.exe 
```

---

## Usage

On launch you will see the main menu:

```
[1] Vehicle entry
[2] Vehicle exit
[3] Show status
[4] Quit
```

### 1. Vehicle entry
1. Enter the registration number (converted to uppercase automatically).
2. Enter the entry time in `HH:MM` (24-hour) format, e.g. `08:30`.
3. The vehicle is placed in the first free slot and the dashboard updates.

### 2. Vehicle exit
1. Enter the registration number of a parked vehicle.
2. Enter the exit time in `HH:MM`.
3. A receipt is printed showing vehicle, entry time, exit time, duration, and total fee. The slot is then freed.

### 3. Show status
Displays the availability bar and a table of all slots with their vehicle and entry time.

### 4. Quit
Exits the program.

---

## Configuration and Pricing

Settings are defined in `parking.h`:

| Constant | Default | Meaning |
|----------|---------|---------|
| `TOTAL_SPACES` | `5` | Number of parking slots |
| `FIRST_HOUR_FEE` | `2` | Fee for the first hour ($) |
| `EXTRA_HOUR_FEE` | `1` | Fee for each additional hour ($) |
| `MAX_FEE` | `10` | Maximum fee per visit ($) |

**How the fee is calculated**

- Time is **rounded up to whole hours** (e.g. 1h 01m is billed as 2 hours).
- The minimum charge is **1 hour**, even for a very short stay.
- Fee = `FIRST_HOUR_FEE + (hours - 1) × EXTRA_HOUR_FEE`, capped at `MAX_FEE`.

With the default settings:

|     Duration    |Billed hour| Fee    |
|-----------------|-----------|-----------|
| up to 1h 00m    |     1     |    $2     |
| 1h 01m – 2h 00m |     2     |    $3     |
| 2h 01m – 3h 00m |     3     |    $4     |
| ...             |    ...    |    ...    |
| over 8h 00m     | 9 or more | $10 (cap) |

---

## Example Session

```
VEHICLE ENTRY

  Registration number: abc123
  Entry time (HH:MM): 08:30

  ✔ ABC123 parked in slot 1 at 08:30
```

```
VEHICLE EXIT

  Registration number: ABC123
  Exit time (HH:MM): 10:45

  ┌────────────────────────────────┐
  │          PARKING RECEIPT       │
  ├────────────────────────────────┤
  │ Vehicle   : ABC123             │
  │ Entry     : 08:30              │
  │ Exit      : 10:45              │
  │ Duration  : 2h 15m             │
  ├────────────────────────────────┤
  │ TOTAL FEE : $4                 │
  └────────────────────────────────┘
```

---

## Known Limitations

- **No persistence**: all data is held in memory and is lost when the program closes.
- **Single-day only**: times are `HH:MM` with no date, so overnight stays are not supported; an exit time earlier than the entry time is rejected.
- **Registration format**: up to 19 characters with no spaces (input is read up to the first whitespace).
- **Fixed capacity**: changing the number of slots requires editing `TOTAL_SPACES` and recompiling.
---