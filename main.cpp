#include <iostream>

#include <SFML/Graphics.hpp>

#include "StateIO.hpp"

int main(int argc, char* argv[]) {
    GridState state = StateIO::load_state("../TestData/easy/input.bin");

    try {

        std::uint32_t w = state.width;
        std::uint32_t h = state.height;

        // Row-major indexing: cell at (x, y) is cells[y * width + x]
        // Value is 0 (dead) or 1 (alive)
        // std::uint8_t cell = state.cells[y * w + x];

        std::cout << "Loaded " << w << "x" << h << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Conway's Game of Life");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color::Black);
        window.display();
    }

    return 0;
}
