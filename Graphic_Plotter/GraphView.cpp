#include "GraphView.h"
#include "Grid.h"
#include "Axes.h"
#include "Plot.h"
#include <cmath>
#include <memory>

GraphView::GraphView(sf::RenderWindow& win)
    : window(win), zoom(80.f),
    offset(win.getSize().x / 2.f, win.getSize().y / 2.f)
{
    grid = std::make_unique<Grid>(*this);
    axes = std::make_unique<Axes>(*this);
}

void GraphView::addFunction(const std::string& expr) {
    functions.push_back(std::make_unique<Function>(expr));
    plots.push_back(std::make_unique<Plot>(*functions.back(), *this));
}

void GraphView::setFont(sf::Font& f) { font = &f; }

sf::Vector2f GraphView::worldToScreen(sf::Vector2f world) const {
    return { world.x * zoom + offset.x, -world.y * zoom + offset.y };
}

sf::Vector2f GraphView::screenToWorld(sf::Vector2f screen) const {
    return { (screen.x - offset.x) / zoom, -(screen.y - offset.y) / zoom };
}

void GraphView::handleEvent(const sf::Event& ev) {
    if (ev.type == sf::Event::MouseWheelScrolled) {
        sf::Vector2i mpos = sf::Mouse::getPosition(window);
        sf::Vector2f before = screenToWorld({ float(mpos.x), float(mpos.y) });
        float factor = (ev.mouseWheelScroll.delta > 0) ? 1.15f : 0.85f;
        zoom *= factor;
        sf::Vector2f after = screenToWorld({ float(mpos.x), float(mpos.y) });
        offset += (after - before) * zoom;
    }

    if (ev.type == sf::Event::MouseButtonPressed && ev.mouseButton.button == sf::Mouse::Left) {
        dragging = true;
        prevMouse = sf::Mouse::getPosition(window);
    }

    if (ev.type == sf::Event::MouseButtonReleased)
        dragging = false;

    if (dragging) {
        sf::Vector2i now = sf::Mouse::getPosition(window);
        offset += sf::Vector2f(now - prevMouse);
        prevMouse = now;
    }
}

void GraphView::draw() {
    grid->draw(window);
    axes->draw(window);
    for (auto& p : plots) p->draw(window);
}