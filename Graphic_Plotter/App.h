#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include "GraphView.h"
#include "Function.h"
#include "Plot.h"

class App {
public:
    App();
    void run();

private:
    sf::RenderWindow window;
    GraphView graph;
    sf::Font font;

    // Text input
    sf::Text inputDisplay;
    std::string inputText;
    bool isTyping = false;

    std::unique_ptr<Function> tempFunction;
    std::unique_ptr<Plot> tempPlot;

    void handleEvents();
    void draw();
};
