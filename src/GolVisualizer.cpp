#include "GolVisualizer.hpp"

#include <algorithm>
#include <cmath>
#include <optional>
#include <stdexcept>
#include <utility>
#include <string>

#include "GolSimulator.h"

namespace {
constexpr sf::Color kAlive{235, 235, 235};
constexpr sf::Color kDead{18, 18, 18};
constexpr std::uint32_t kMaxGps = 100000;
constexpr int kMaxStepsPerFrame = 8;
constexpr unsigned kFallbackWindow = 1200;
constexpr float kDesktopFraction = 0.9f;
} // namespace

GolVisualizer::GolVisualizer(GolSimulator& simulator, bool wrap, std::uint32_t generationsPerSecond)
    : m_sim(simulator), m_wrap(wrap), m_gps(std::clamp<std::uint32_t>(generationsPerSecond, 1, kMaxGps)) {
    const GridState& grid = m_sim.getActive();
    const unsigned w = std::max<std::uint32_t>(grid.width, 1);
    const unsigned h = std::max<std::uint32_t>(grid.height, 1);

    // Initial window: as large as fits on the desktop (90 %), grid scaled by an
    // integer factor if possible.
    const auto desktop = sf::VideoMode::getDesktopMode().size;
    const unsigned maxWindow = desktop.x > 0 && desktop.y > 0
        ? static_cast<unsigned>(static_cast<float>(std::min(desktop.x, desktop.y)) * kDesktopFraction)
        : kFallbackWindow;
    const float fit = static_cast<float>(maxWindow) / static_cast<float>(std::max(w, h));
    const float s = fit >= 1.f ? std::floor(fit) : fit;
    const unsigned winW = std::max(1u, static_cast<unsigned>(static_cast<float>(w) * s));
    const unsigned winH = std::max(1u, static_cast<unsigned>(static_cast<float>(h) * s));

    m_window.create(sf::VideoMode({winW, winH}), "Conway's Game of Life");
    m_window.setFramerateLimit(60);

    m_pixels.assign(static_cast<std::size_t>(w) * h * 4, 255);
    if (!m_texture.resize({w, h})) {
        throw std::runtime_error("GolVisualizer: failed to create texture (grid too large for GPU?)");
    }
    m_texture.setSmooth(false);
    resetView();
}

void GolVisualizer::run() {
    sf::Clock clock;
    float accumulator = 0.f;

    while (m_window.isOpen()) {
        while (const std::optional event = m_window.pollEvent()) {
            handleEvent(*event);
        }
        if (!m_window.isOpen()) {
            break;
        }

        accumulator += clock.restart().asSeconds();
        const float interval = 1.f / static_cast<float>(m_gps);
        if (m_paused) {
            accumulator = 0.f;
        } else {
            int steps = 0;
            while (accumulator >= interval && steps < kMaxStepsPerFrame) {
                step();
                accumulator -= interval;
                ++steps;
            }
            // Simulation is slower than requested: drop the backlog.
            if (steps == kMaxStepsPerFrame) {
                accumulator = 0.f;
            }
        }

        if (m_dirty) {
            updateTexture();
        }

        m_window.clear(sf::Color(40, 40, 40));
        m_window.setView(m_view);
        m_window.draw(sf::Sprite(m_texture));
        m_window.display();

        updateTitle();
    }
}

void GolVisualizer::handleEvent(const sf::Event& event) {
    if (event.is<sf::Event::Closed>()) {
        m_window.close();
    } else if (const auto* resized = event.getIf<sf::Event::Resized>()) {
        (void)resized;
        applyView();
    } else if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        using Sc = sf::Keyboard::Scancode;
        switch (key->scancode) {
            case Sc::Escape:
            case Sc::Q:
                m_window.close();
                break;
            case Sc::Space:
                m_paused = !m_paused;
                break;
            case Sc::Right:
            case Sc::N:
                if (m_paused) {
                    step();
                }
                break;
            case Sc::Up:
                m_gps = std::min<std::uint32_t>(m_gps * 2, kMaxGps);
                break;
            case Sc::Down:
                m_gps = std::max<std::uint32_t>(m_gps / 2, 1);
                break;
            case Sc::Home:
                resetView();
                break;
            default:
                break;
        }
    } else if (const auto* wheel = event.getIf<sf::Event::MouseWheelScrolled>()) {
        zoomAt(wheel->position, wheel->delta > 0 ? 1.2f : 1.f / 1.2f);
    } else if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (press->button == sf::Mouse::Button::Left) {
            m_dragging = true;
            m_lastMouse = press->position;
        }
    } else if (const auto* release = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (release->button == sf::Mouse::Button::Left) {
            m_dragging = false;
        }
    } else if (const auto* move = event.getIf<sf::Event::MouseMoved>()) {
        if (m_dragging) {
            const sf::Vector2i delta = move->position - m_lastMouse;
            m_center -= sf::Vector2f(static_cast<float>(delta.x), static_cast<float>(delta.y)) / m_scale;
            m_lastMouse = move->position;
            applyView();
        }
    }
}

void GolVisualizer::step() {
    if (m_wrap) {
        m_sim.nextStateBasic();
    } else {
        m_sim.nextStateBasicNoWrap();
    }
    ++m_generation;
    m_dirty = true;
}

void GolVisualizer::updateTexture() {
    const GridState& grid = m_sim.getActive();
    const std::uint32_t w = grid.width;
    const std::uint32_t h = grid.height;

    std::uint8_t* px = m_pixels.data();
    const std::uint8_t* cells = grid.cells.data();
    const std::size_t count = static_cast<std::size_t>(w) * h;
    for (std::size_t i = 0; i < count; ++i) {
        const sf::Color c = cells[i] ? kAlive : kDead;
        px[i * 4 + 0] = c.r;
        px[i * 4 + 1] = c.g;
        px[i * 4 + 2] = c.b;
        px[i * 4 + 3] = 255;
    }
    m_texture.update(px);
    m_dirty = false;
}

void GolVisualizer::resetView() {
    const GridState& grid = m_sim.getActive();
    const auto winSize = m_window.getSize();
    m_scale = std::min(static_cast<float>(winSize.x) / static_cast<float>(grid.width),
                       static_cast<float>(winSize.y) / static_cast<float>(grid.height));
    m_center = {static_cast<float>(grid.width) / 2.f, static_cast<float>(grid.height) / 2.f};
    applyView();
}

void GolVisualizer::applyView() {
    const auto winSize = m_window.getSize();
    m_view.setSize({static_cast<float>(winSize.x) / m_scale, static_cast<float>(winSize.y) / m_scale});
    m_view.setCenter(m_center);
}

void GolVisualizer::zoomAt(sf::Vector2i pixel, float factor) {
    m_window.setView(m_view);
    const sf::Vector2f before = m_window.mapPixelToCoords(pixel, m_view);
    m_scale = std::clamp(m_scale * factor, 0.05f, 200.f);
    applyView();
    const sf::Vector2f after = m_window.mapPixelToCoords(pixel, m_view);
    m_center += before - after;
    applyView();
}

void GolVisualizer::updateTitle() {
    std::string title = "Conway's Game of Life | gen " + std::to_string(m_generation) + " | " +
                        std::to_string(m_gps) + " gen/s" + (m_paused ? " | PAUSED" : "");
    if (title != m_lastTitle) {
        m_window.setTitle(title);
        m_lastTitle = std::move(title);
    }
}
