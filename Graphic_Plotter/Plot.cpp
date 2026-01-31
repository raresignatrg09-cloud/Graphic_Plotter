#include "Plot.h"
#include "GraphView.h"
#include "Function.h"

Plot::Plot(Function& f, GraphView& gv)
    : func(f), graph(gv)
{
    sample();
}

void Plot::sample() {
    vertices.clear();

    float xmin = -graph.getOffset().x / graph.getZoom() - 5;
    float xmax = (graph.window.getSize().x - graph.getOffset().x) / graph.getZoom() + 5;
    float step = 0.01f;

    for (float x = xmin; x < xmax; x += step) {
        float y = static_cast<float>(func.evaluate(x));
        sf::Vector2f screen = graph.worldToScreen({ x, y });
        vertices.emplace_back(screen, sf::Color::Black);
    }
}

void Plot::draw(sf::RenderWindow& win) {
    sample();
    if (!vertices.empty()) {
        win.draw(vertices.data(), vertices.size(), sf::LineStrip);
    }
}
