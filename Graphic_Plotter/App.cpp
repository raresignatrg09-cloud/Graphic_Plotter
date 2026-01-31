#include "App.h"

App::App()
    : window(sf::VideoMode(1280, 720), "SFML Graph Plotter"),
    graph(window)
{
    window.setFramerateLimit(60);

    font.loadFromFile("Font/OpenSans-Regular.ttf");
    graph.setFont(font);

    inputDisplay.setFont(font);
    inputDisplay.setCharacterSize(24);
    inputDisplay.setFillColor(sf::Color::Black);
    inputDisplay.setPosition(10, 10);

    tempFunction = nullptr;
    tempPlot = nullptr;
}

void App::run() {
    while (window.isOpen()) {
        handleEvents();
        draw();
    }
}

void App::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            window.close();

        // Start typing
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::T)
                isTyping = true;
        }

        // Handle text input
        if (event.type == sf::Event::TextEntered && isTyping) {
            char c = static_cast<char>(event.text.unicode);

            if (event.text.unicode == '\b') { // Backspace
                if (!inputText.empty()) inputText.pop_back();
            }
            else if (event.text.unicode == '\r') { // Enter
                if (!inputText.empty()) {
                    graph.addFunction(inputText);
                    inputText.clear();
                    tempFunction.reset();
                    tempPlot.reset();
                }
                isTyping = false;
            }
            else if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                c == '+' || c == '-' || c == '*' || c == '/' || c == '^' ||
                c == '(' || c == ')' || c == ' ' || c == '.' || c == '%') {
                inputText += c;
            }

            // Live preview
            if (!inputText.empty()) {
                try {
                    tempFunction = std::make_unique<Function>(inputText);
                    tempPlot = std::make_unique<Plot>(*tempFunction, graph);
                    inputDisplay.setFillColor(sf::Color::Black);
                }
                catch (...) {
                    tempFunction.reset();
                    tempPlot.reset();
                    inputDisplay.setFillColor(sf::Color::Red); // invalid expression
                }
            }
            else {
                tempFunction.reset();
                tempPlot.reset();
                inputDisplay.setFillColor(sf::Color::Black);
            }

            inputDisplay.setString("f(x) = " + inputText);
        }

        graph.handleEvent(event);
    }
}

void App::draw()
{
    window.clear(sf::Color::White);

    graph.draw();
    if (tempPlot)
		tempPlot->draw(window);
    window.draw(inputDisplay);

    window.display();
}
