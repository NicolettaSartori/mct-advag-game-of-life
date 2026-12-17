#include <iostream>

#include <SFML/Graphics.hpp>

#include "GolSimulator.h"
#include "StateIO.hpp"

int main(int argc, char* argv[]) {
    GridState state = StateIO::load_state("../TestData/easy/input.bin");
    std::cout << "Loaded " << state.width << "x" << state.height << "\n";

    GolSimulator gol(state);

    for (int i = 0; i < 50; ++i) {
        gol.nextStateBasic();
    }
    StateIO::save_state("../Results/output.bin", gol.getActive());

    std::cout << "Done " << "\n";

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
