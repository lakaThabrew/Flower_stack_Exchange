# LSEG C++ Trading Engine (Mini Project)

A small flower exchange matching engine written in C++ for LSEG cpp Course.

It reads client orders from a CSV file, validates them, matches orders per instrument, and writes execution reports to an output CSV.

## Supported Instruments

- Rose
- Lavender
- Lotus
- Tulip
- Orchid

## Input CSV Format

Expected columns:

- `ClientOrderID`
- `Instrument`
- `Side` (`1 = Buy`, `2 = Sell`)
- `Quantity`
- `Price`

Default input file: `orders.csv`

## Output

Execution reports are written to:

- `execution_rep.csv` (default)

## Build and Run (Windows + g++)

Compile with debugging:

```cpp
g++ -g main.cpp -o main.exe
```

Compile for final build:

```cpp
g++ main.cpp -o main.exe
```

Run with default files:

```cpp
./main.exe
```

Run with custom files:

```cpp
./main.exe test.csv test_output.csv
```
