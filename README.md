# Conway's Game of Life (Single-Threaded)

Single-threaded C++23 implementation of Conway's Game of Life for **Assignment 3.1** (FH Technikum Wien), featuring a decoupled headless simulation core (`gol_core`), CLI **Performance Mode**, **SFML Visual Mode**, Docker support, and a **Google Benchmark** suite.

---

## Requirements & Libraries

- **Compiler:** C++23 compiler (tested with MinGW GCC `15.2.0` bundled with CLion and GCC `14` in Docker)
- **Build tools:** CMake `>= 3.28`, Ninja, Git (for `FetchContent`)
- **External libraries** (downloaded automatically by CMake `FetchContent`):
  - **[SFML](https://github.com/SFML/SFML) `3.1.0`** (`SFML::Graphics`, static build; audio and network disabled) — used only by `ConwaysGameOfLife` for Visual Mode.
  - **[Google Benchmark](https://github.com/google/benchmark) `v1.9.5`** (`benchmark::benchmark_main`) — used only by `ConwaysGameOfLifeBench`.

---

## Project Structure

```text
ConwaysGameOfLife/
├── CMakeLists.txt
├── Dockerfile                  # Multi-stage dev & runtime container (Ubuntu 24.04 + GCC 14)
├── main.cpp                    # CLI dispatch, Performance Mode & Visual Mode
├── src/
│   ├── CliArgs.hpp / .cpp      # Command-line argument parsing
│   ├── GolSimulator.h / .cpp   # Double-buffered Game of Life engine (Basic + SWAR)
│   ├── GolVisualizer.hpp/.cpp  # Interactive SFML Visual Mode renderer
│   ├── GridState.h             # Row-major grid state struct
│   └── StateIO.hpp / .cpp      # Binary state file loader & writer
├── benchmarks/
│   └── GolBenchmark.cpp        # Google Benchmark suite (easy → very-hard)
└── TestData/                   # Reference input/expected_output binaries
```

---

## Building

### Option A: CLion
1. Open the project folder in CLion.
2. Add a **Release** CMake profile (recommended for Performance Mode and benchmarking):
   - Go to **Settings → Build, Execution, Deployment → CMake**
   - Click **`+`** → set **Build type** to `Release` (build directory `cmake-build-release`) → **OK**.
3. Select the target (`ConwaysGameOfLife` or `ConwaysGameOfLifeBench`) and the **`Release`** profile in the top toolbar, then build/run.

### Option B: Command Line (Windows PowerShell)
Ensure MinGW (e.g. CLion's `mingw\bin`) is on `PATH` so `try_run` and `windres` work during configure/build:

```powershell
cmake -B cmake-build-release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build cmake-build-release --target ConwaysGameOfLife ConwaysGameOfLifeBench
```

### Option C: Docker Setup

**Prerequisites:** Windows 11 with Docker Desktop (WSL2 backend) and WSLg enabled so the SFML window can display.

- **Build image:**
  ```powershell
  docker compose build
  ```
- **Run app:**
  ```powershell
  docker compose run --rm app
  ```
- **Dev container (source mounted as volume):**
  ```powershell
  docker compose run --rm dev
  ```
  Inside the container:
  ```bash
  cmake --build build-docker && ./build-docker/ConwaysGameOfLife --mode visual --input TestData/medium/input.bin --fps 1000
  ```
- **Headless in container (no window):**
  ```powershell
  docker compose run --rm dev xvfb-run -a ./build-docker/ConwaysGameOfLife
  ```

**Container notes:**
- `Setting vertical sync not supported` is harmless: inside the container Mesa renders in software without VSync (`setFramerateLimit(...)` handles pacing).
- `Failed to open X11 display` indicates WSLg is not running or Docker Desktop is not using the WSL2 backend.

---

## Usage (`ConwaysGameOfLife`)

> **CLion Working Directory Note:** By default, CLion runs targets from `cmake-build-debug/` or `cmake-build-release/`. Use `../TestData/...` for relative paths, or set **Working Directory** to `$ProjectFileDir$` under **Run → Edit Configurations...**.

### Performance Mode
Headless simulation (no SFML window, pre-allocated buffers before timing):

```text
ConwaysGameOfLife --mode perf --input <state.bin> --steps <N> --output <result.bin> [--wrap]
```

- `--input <path>`: Input binary state file.
- `--steps <N>`: Exact number of generations to simulate.
- `--output <path>`: Output binary state file.
- `--wrap` *(optional)*: Enable toroidal wrap-around boundaries (left↔right, top↔bottom). Omitting `--wrap` uses non-wrapping boundaries (dead outside the grid), which matches the `TestData` reference outputs.

Example (from the project root):

```powershell
.\cmake-build-release\ConwaysGameOfLife.exe --mode perf --input TestData\easy\input.bin --steps 5000 --output result.bin
```

Output printed to `stdout`:

```text
steps=5000 time=123ms grid=512x512
```

### Visual Mode
Live SFML window rendering at a target simulation rate (`--fps` sets generations per second):

```text
ConwaysGameOfLife --mode visual [--fps <N>] [--wrap] --input <state.bin>
```

- `--fps <N>` *(optional, default `60`)*: Target generations per second (`>= 1`).
- `--wrap` *(optional)*: Enable toroidal boundary wrapping.
- **Controls:**
  - `Space`: Pause / resume
  - `→` / `N`: Single step (while paused)
  - `↑` / `↓`: Double / halve simulation speed
  - **Mouse wheel:** Zoom
  - **Left mouse drag:** Pan
  - `Home`: Reset view
  - `Esc` / `Q` (or window close): Exit

Example:

```powershell
.\cmake-build-release\ConwaysGameOfLife.exe --mode visual --fps 10 --input TestData\easy\input.bin
```

---

## Correctness Validation (Binary Diff)

`TestData/` contains four test suites with their step counts in `test.txt`:

| Suite | Grid Size | Steps | Input | Expected Output |
| :--- | :--- | ---: | :--- | :--- |
| `easy` | 512 × 512 | 5,000 | `TestData/easy/input.bin` | `TestData/easy/expected_output.bin` |
| `medium` | 1024 × 1024 | 6,000 | `TestData/medium/input.bin` | `TestData/medium/expected_output.bin` |
| `hard` | 2048 × 2048 | 100,000 | `TestData/hard/input.bin` | `TestData/hard/expected_output.bin` |
| `very-hard` | 4096 × 4096 | 100,000 | `TestData/very-hard/input.bin` | `TestData/very-hard/expected_output.bin` |

Run Performance Mode (without `--wrap`) and verify the output is bit-for-bit identical:

**PowerShell (`fc.exe` or `Get-FileHash`):**
```powershell
fc.exe /b result.bin TestData\easy\expected_output.bin
# Expected: FC: no differences encountered

Get-FileHash result.bin, TestData\easy\expected_output.bin
```

**Git Bash / Linux (`diff`):**
```bash
diff result.bin TestData/easy/expected_output.bin
# Expected: no output, exit code 0
```

---

## Benchmarking (`ConwaysGameOfLifeBench`)

Always run benchmarks using the **Release** build so compiler optimizations are enabled.

### In CLion
1. Switch the run configuration dropdown to **`ConwaysGameOfLifeBench` | `Release`** (not `ConwaysGameOfLife`).
2. *(Optional)* In **Run → Edit Configurations... → ConwaysGameOfLifeBench → Program arguments**, add Google Benchmark flags such as:
   ```text
   --benchmark_out=../results.csv --benchmark_out_format=csv
   ```

### From Terminal
Run all benchmarks (`BM_StepBasicNoWrap`, `BM_StepSWARNoWrap`, and `BM_StepBasicWrap` across `easy`, `medium`, `hard`, `very_hard`), reporting **ms/step** and **MCells/s**:

```powershell
.\cmake-build-release\ConwaysGameOfLifeBench.exe
```

Useful Google Benchmark flags:
- **Export CSV:** `--benchmark_out=results.csv --benchmark_out_format=csv`
- **Export JSON:** `--benchmark_out=results.json --benchmark_out_format=json`
- **Filter benchmarks:** `--benchmark_filter=BM_StepSWARNoWrap`
- **Adjust minimum run time per case:** `--benchmark_min_time=0.5s`

---

## Binary State File Format

All `.bin` files use an uncompressed, unpadded little-endian binary layout:

- **Header (16 bytes, fixed):**
  - `uint32_t width`
  - `uint32_t height`
  - `uint32_t num_states` (always `2` for Game of Life)
  - `uint32_t reserved` (always written as `0`)
- **Body (`width * height` bytes, row-major):**
  - `uint8_t[width * height]` (`0` = dead, `1` = alive)
