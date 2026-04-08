# ZEISS Take-Home Assessment

## Part 1: Data Plotter (Qt6 / C++)

A two-tab application for entering and visualizing numeric data.

- **Input Tab**: 6 fields accepting values 0–50 (up to 2 decimal places). Custom `RangeValidator` enforces bounds at input time.
- **Chart Tab**: Line chart with red scatter marker highlighting the current data point. Prev/Next navigation across all 6 field positions, displaying "No data" for empty fields.

Empty fields are treated as absent data (`std::nullopt`), not zero.

### Build

Requires Qt6 with Charts module, CMake 3.16+, C++17 compiler.

```bash 
cd part1-data-plotter
mkdir build && cd build
cmake -DCMAKE_PREFIX_PATH=/path/to/qt6 .. && make
./DataPlotter
```

### Architecture

See `uml/class_diagram.puml` and `uml/Diagram.png` for the class diagram.

## Part 2: BDD Tests for EmbeddedPeripheralBoard (Python)

Behavior-driven tests covering all EPB requirements: stimulus configuration, trigger modes, peripheral power, B-Mode/M-Mode scanning, data buffer collection, and speaker control.

Mock-based — no physical hardware required.

20 scenarios, 69 steps across 7 feature files.

### Run

Requires Python 3, behave, numpy.

```bash
pip install behave numpy
cd part2-bdd-tests
behave
```
