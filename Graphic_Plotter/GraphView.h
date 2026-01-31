#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Function.h"
#include "Plot.h"

#include "Grid.h"
#include "Axes.h"

class Grid;
class Axes;

class GraphView {
public:
    GraphView(sf::RenderWindow& win);

    void draw();
    void handleEvent(const sf::Event&);

    void addFunction(const std::string& expr);
    void setFont(sf::Font& f);

    sf::Vector2f worldToScreen(sf::Vector2f) const;
    sf::Vector2f screenToWorld(sf::Vector2f) const;

    float getZoom() const { return zoom; }
    sf::Vector2f getOffset() const { return offset; }

    sf::RenderWindow& window;  // made public for Plot access

private:
    sf::Font* font = nullptr;

    float zoom;
    sf::Vector2f offset;

    bool dragging = false;
    sf::Vector2i prevMouse;

    std::vector<std::unique_ptr<Function>> functions;
    std::vector<std::unique_ptr<Plot>> plots;

    std::unique_ptr<Grid> grid;
    std::unique_ptr<Axes> axes;
};
