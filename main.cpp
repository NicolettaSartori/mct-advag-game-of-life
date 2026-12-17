#include <chrono>
#include <exception>
#include <iostream>
#include <utility>

#include <SFML/Graphics.hpp>

#include "CliArgs.hpp"
#include "GolSimulator.h"
#include "StateIO.hpp"

namespace {

int run_perf(const CliConfig& cfg) {
    GridState state = StateIO::load_state(cfg.input);
    GolSimulator gol(std::move(state));

    const std::uint32_t width = gol.getActive().width;
    const std::uint32_t height = gol.getActive().height;

    const auto start = std::chrono::steady_clock::now();
    if (cfg.wrap) {
        for (std::uint64_t step = 0; step < cfg.steps; ++step) {
            gol.nextStateBasic();
        }
    } else {
        for (std::uint64_t step = 0; step < cfg.steps; ++step) {
            gol.nextStateBasicNoWrap();
        }
    }
    const auto end = std::chrono::steady_clock::now();
    const auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

    StateIO::save_state(cfg.output, gol.getActive());

    std::cout << "steps=" << cfg.steps
              << " time=" << elapsed_ms << "ms"
              << " grid=" << width << "x" << height << "\n";
    return 0;
}

int run_visual(const CliConfig& cfg) {
    GridState state = StateIO::load_state(cfg.input);
    GolSimulator gol(std::move(state));

    sf::RenderWindow window(sf::VideoMode({800, 600}), "Conway's Game of Life");
    window.setFramerateLimit(cfg.fps);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            } else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (keyPressed->scancode == sf::Keyboard::Scancode::Escape ||
                    keyPressed->scancode == sf::Keyboard::Scancode::Q) {
                    window.close();
                }
            }
        }

        window.clear(sf::Color::Black);
        window.display();
    }

    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    try {
        const CliConfig cfg = parse_args(argc, argv);
        if (cfg.mode == RunMode::Perf) {
            return run_perf(cfg);
        }
        return run_visual(cfg);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n" << usage_string(argv[0]);
        return 1;
    }
}