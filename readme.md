# Lab work 2: ratio_t
Authors (team):
- [Mykyta Yahoda](https://github.com/yagodanr)

## Prerequisites

- CMake 3.15 or newer and a build tool such as Make.
- GCC or Clang with C++20 support.
- GoogleTest and Boost 1.71.0 or newer, including `program_options` and `system`.
- An x86 processor with SSE4.1 support for the SIMD benchmark. Its CMake target
  uses GCC/Clang-style `-msse4.1` and `-O0` compiler flags.
- Python 3 and Matplotlib for visualizing benchmark results.

### Installation

On Ubuntu/Debian, install the build and plotting prerequisites:

```bash
sudo apt install build-essential cmake libgtest-dev libboost-program-options-dev libboost-system-dev python3-venv
python3 -m venv .venv
source .venv/bin/activate
python -m pip install -r requirements.txt
```

### Compilation

Run from the repository root:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j 2
```

This builds `ratio_t`, the GoogleTest executable, and `benchmark-simd`, the
multiplication benchmark. The test executable uses the build type's optimization
settings; `benchmark-simd` explicitly uses `-O0`, even in a Release build.

The provided wrapper is another way to build:

```bash
./compile.sh -o
```

It builds into `cmake-build-release/` and installs the test executable into
`bin/` under the repository root. The benchmark remains in the build directory.

### Usage

Run the complete test suite or select a group using GoogleTest's options:

```bash
./build/ratio_t
```


Run the SIMD benchmark and visualize its log once both implementation labels
are present:

```bash
./build/benchmark-simd
python3 plot_benchmark.py
python3 plot_benchmark.py --show
```

The benchmark appends results to `log/ratio_multiplication.csv`, relative to the
working directory. The plotting script saves `log/ratio_multiplication.png` by
default. To reproduce the report from the saved data instead:

```bash
python3 plot_benchmark.py data/ratio_multiplication.csv --output data/ratio_multiplication.png
```

Each invocation performs 100 runs of 1,000,000 multiplications. Neither benchmark
accepts workload parameters through command-line arguments. The plotting script
requires at least two runs for each implementation and reads CSV files with or
without a header.

### Important limitations

- Conversion from `double` uses continued fractions with a denominator limit of
  1,000,000, so some values are approximated. Very large finite inputs are not
  safely range-checked before conversion to an integer.

### Results

The implementation provides constructors, automatic reduction, arithmetic and
compound-assignment operators, equality, implicit conversion from `double`, and
the helper functions `abs`, `pow`, `floor`, and `ceil`.

The GoogleTest suite in `tests/test_ratio_t.cpp` contains 77 tests across 11 test
suites. All 77 passed when run during preparation of this report. Coverage
includes fraction normalization, special-value representations, positive and
negative arithmetic, chained assignments, preservation of expression operands,
conversion from common floating-point values, equality, and mathematical helpers.
Passing these tests does not establish correctness for the limitations above.

The main learning outcomes are maintaining a normalized representation,
implementing value-like arithmetic through operator overloading, and separating
exact integer fraction operations from approximate floating-point conversion.
Returning a reference from compound assignments permits chaining, while binary
operators work on a copy to preserve the original operands.

## Additional tasks

- SIMD
### SIMD performance

As an additional experiment, multiplication was implemented using SSE4.1 SIMD
intrinsics and compared with the basic scalar implementation.

Both versions performed the same operation:

```text
result = lhs * rhs
```

The benchmark used 1,000,000 multiplications per run and 200 recorded runs for
each implementation.
![ratio_multiplication.png](data/ratio_multiplication.png)

 
The SIMD implementation was about 24.5% slower than the basic implementation
(40.69 ns compared with 32.68 ns per multiplication).
This result is expected because SIMD is not well suited for multiplying only
one ratio_t at a time.
A ratio_t multiplication requires only two integer multiplications, 
but SIMD benefits from doing same operations on 4|8 floats at once

Therefore, the SIMD version introduces additional packing and extraction
operations without enough parallel work to compensate for their cost.
Another reason is that SSE can process four 32-bit integers at once, but this
implementation uses only two lanes:
`[ numerator | denominator | unused | unused ]`
so half of the SIMD register is unused.

The experiment shows that SIMD does not automatically make an operation faster.
It is most useful when the same operation is performed on many independent
values at once. A batch implementation processing multiple ratio_t objects
could use all SIMD lanes and would be a more suitable case for vectorization.
