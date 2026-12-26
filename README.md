# Parking Management in C

Console application in C that simulates a parking lot with 100 spaces.
Academic project, first year (Bachelor's degree in industrial computing and robotics, UPV, 2026-2027).

## Features
- Vehicle entry (assigned to the first free space)
- Vehicle lookup by plate
- Vehicle exit with cost calculation (rate per minute)
- Occupancy display

## Concepts used
Structs, arrays, string handling, input validation, modular design with functions.

## Compile and run
    gcc parking.c -o parking
    ./parking

## Notes
Plates use the Spanish format: 4 digits + 3 uppercase letters (e.g. 1234BCD).
Times use the HH:MM format (24 hours).
