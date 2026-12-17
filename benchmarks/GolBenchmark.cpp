#include <benchmark/benchmark.h>

#include <filesystem>
#include <string>
#include <utility>

#include "GolSimulator.h"
#include "StateIO.hpp"

namespace {

void BM_StepBasicNoWrap(benchmark::State& state, const std::string& relative_path) {
    GridState initial = StateIO::load_state(std::filesystem::path(GOL_TESTDATA_DIR) / relative_path);
    const std::uint32_t width = initial.width;
    const std::uint32_t height = initial.height;
    const double cells_per_step = static_cast<double>(width) * static_cast<double>(height);

    GolSimulator gol(std::move(initial));

    for (auto _ : state) {
        gol.nextStateBasicNoWrap();
        benchmark::DoNotOptimize(gol.getActive().cells.data());
        benchmark::ClobberMemory();
    }

    state.counters["MCells/s"] = benchmark::Counter(
        cells_per_step * static_cast<double>(state.iterations()) / 1e6,
        benchmark::Counter::kIsRate
    );
    state.SetLabel(std::to_string(width) + "x" + std::to_string(height));
}

void BM_StepSWARNoWrap(benchmark::State& state, const std::string& relative_path) {
    GridState initial = StateIO::load_state(std::filesystem::path(GOL_TESTDATA_DIR) / relative_path);
    const std::uint32_t width = initial.width;
    const std::uint32_t height = initial.height;
    const double cells_per_step = static_cast<double>(width) * static_cast<double>(height);

    GolSimulator gol(std::move(initial));

    for (auto _ : state) {
        gol.nextStateSWARNoWrap();
        benchmark::DoNotOptimize(gol.getActive().cells.data());
        benchmark::ClobberMemory();
    }

    state.counters["MCells/s"] = benchmark::Counter(
        cells_per_step * static_cast<double>(state.iterations()) / 1e6,
        benchmark::Counter::kIsRate
    );
    state.SetLabel(std::to_string(width) + "x" + std::to_string(height));
}

void BM_StepBasicWrap(benchmark::State& state, const std::string& relative_path) {
    GridState initial = StateIO::load_state(std::filesystem::path(GOL_TESTDATA_DIR) / relative_path);
    const std::uint32_t width = initial.width;
    const std::uint32_t height = initial.height;
    const double cells_per_step = static_cast<double>(width) * static_cast<double>(height);

    GolSimulator gol(std::move(initial));

    for (auto _ : state) {
        gol.nextStateBasic();
        benchmark::DoNotOptimize(gol.getActive().cells.data());
        benchmark::ClobberMemory();
    }

    state.counters["MCells/s"] = benchmark::Counter(
        cells_per_step * static_cast<double>(state.iterations()) / 1e6,
        benchmark::Counter::kIsRate
    );
    state.SetLabel(std::to_string(width) + "x" + std::to_string(height));
}

BENCHMARK_CAPTURE(BM_StepBasicNoWrap, easy, std::string("easy/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepBasicNoWrap, medium, std::string("medium/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepBasicNoWrap, hard, std::string("hard/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepBasicNoWrap, very_hard, std::string("very-hard/input.bin"))
    ->Unit(benchmark::kMillisecond);

BENCHMARK_CAPTURE(BM_StepSWARNoWrap, easy, std::string("easy/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepSWARNoWrap, medium, std::string("medium/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepSWARNoWrap, hard, std::string("hard/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepSWARNoWrap, very_hard, std::string("very-hard/input.bin"))
    ->Unit(benchmark::kMillisecond);

BENCHMARK_CAPTURE(BM_StepBasicWrap, easy, std::string("easy/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepBasicWrap, medium, std::string("medium/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepBasicWrap, hard, std::string("hard/input.bin"))
    ->Unit(benchmark::kMillisecond);
BENCHMARK_CAPTURE(BM_StepBasicWrap, very_hard, std::string("very-hard/input.bin"))
    ->Unit(benchmark::kMillisecond);

} // namespace
