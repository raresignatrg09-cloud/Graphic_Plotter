#include "Grid.h"
#include "GraphView.h"

Grid::Grid(GraphView& gv)
    : graph(gv)
{
}

void Grid::draw(sf::RenderWindow& win) {
    float spacing = graph.getZoom();

    sf::Color color(200, 200, 200);

    for (float x = fmod(graph.getOffset().x, spacing); x < win.getSize().x; x += spacing) {
        sf::Vertex line[] = {
            sf::Vertex({x, 0}, color),
            sf::Vertex({x, (float)win.getSize().y}, color)
        };
        win.draw(line, 2, sf::Lines);
    }

    for (float y = fmod(graph.getOffset().y, spacing); y < win.getSize().y; y += spacing) {
        sf::Vertex line[] = {
            sf::Vertex({0, y}, color),
            sf::Vertex({(float)win.getSize().x, y}, color)
        };
        win.draw(line, 2, sf::Lines);
    }
}