#pragma once
#include <SFML/Graphics.hpp>

class GraphView;

class Grid {
public:
    Grid(GraphView& gv);
    void draw(sf::RenderWindow& win);

private:
    GraphView& graph;
};
