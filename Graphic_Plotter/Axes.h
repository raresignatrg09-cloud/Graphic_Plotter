#pragma once
#include <SFML/Graphics.hpp>

class GraphView;

class Axes {
public:
    Axes(GraphView& gv);
    void draw(sf::RenderWindow& win);

private:
    GraphView& graph;
};
