#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class GraphView;
class Function;

class Plot {
public:
    Plot(Function& f, GraphView& gv);
    void draw(sf::RenderWindow& win);
    void sample();

private:
    Function& func;
    GraphView& graph;
    std::vector<sf::Vertex> vertices;
};
