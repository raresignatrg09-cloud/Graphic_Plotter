#include "Axes.h"
#include "GraphView.h"

Axes::Axes(GraphView& gv)
    : graph(gv)
{
}

void Axes::draw(sf::RenderWindow& win) {
    sf::Color col(100, 100, 100);

    // X axis
    sf::Vertex xAxis[] = {
        sf::Vertex(graph.worldToScreen({-1000, 0}), col),
        sf::Vertex(graph.worldToScreen({+1000, 0}), col)
    };
    win.draw(xAxis, 2, sf::Lines);

    // Y axis
    sf::Vertex yAxis[] = {
        sf::Vertex(graph.worldToScreen({0, -1000}), col),
        sf::Vertex(graph.worldToScreen({0, +1000}), col)
    };
    win.draw(yAxis, 2, sf::Lines);
}
