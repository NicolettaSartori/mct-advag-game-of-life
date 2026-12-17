#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

class GolSimulator;

/// Interactive SFML view for a GolSimulator
///
/// Controls:
///   Space        pause / resume
///   Right / N    single step (while paused)
///   Up / Down    double / halve generations per second
///   Mouse wheel  zoom around the cursor
///   Left drag    pan
///   Home         reset view
///   Esc / Q      quit
class GolVisualizer {
public:
    GolVisualizer(GolSimulator& simulator, bool wrap, std::uint32_t generationsPerSecond);

    /// Opens the window and runs until it is closed.
    void run();

private:
    void handleEvent(const sf::Event& event);
    void step();
    void updateTexture();
    void resetView();
    void applyView();
    void zoomAt(sf::Vector2i pixel, float factor);
    void updateTitle();

    GolSimulator& m_sim;
    bool m_wrap;
    std::uint32_t m_gps; // generations per second
    std::uint64_t m_generation = 0;
    bool m_paused = false;
    bool m_dirty = true;

    sf::RenderWindow m_window;
    std::vector<std::uint8_t> m_pixels; // RGBA, one pixel per cell
    sf::Texture m_texture;
    sf::View m_view;
    float m_scale = 1.f;      // screen pixels per cell
    sf::Vector2f m_center;    // view centre in cell coordinates
    bool m_dragging = false;
    sf::Vector2i m_lastMouse;
    std::string m_lastTitle;
};
