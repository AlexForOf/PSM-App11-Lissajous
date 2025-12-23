#include <SFML/Graphics.hpp>

#include "lissajous/lissajous_curve.h"

static const int WINDOW_WIDTH = 1280;
static const int WINDOW_HEIGHT = 720;

int main()
{
 sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Lissajous Curve");
 window.setFramerateLimit(60);
 sf::Clock deltaClock;
 LissajousCurve curve(1.0f, 2.0f, 0.0f, 200.0f);
 bool isPaused = false;

 curve.setPosition(sf::Vector2f(static_cast<float>(WINDOW_WIDTH) / 2, static_cast<float>(WINDOW_HEIGHT) / 2));
 while (window.isOpen())
 {
  while (const std::optional event = window.pollEvent())
  {
   if (event->is<sf::Event::Closed>())
   {
    window.close();
   }

   if (const auto *keyEvent = event->getIf<sf::Event::KeyPressed>())
   {
    if (keyEvent->code == sf::Keyboard::Key::Right)
     curve.changeFrequencyX(1.0f);

    else if (keyEvent->code == sf::Keyboard::Key::Left)
     curve.changeFrequencyX(-1.0f);

    else if (keyEvent->code == sf::Keyboard::Key::Up)
     curve.changeFrequencyY(1.0f);

    else if (keyEvent->code == sf::Keyboard::Key::Down)
     curve.changeFrequencyY(-1.0f);

    else if (keyEvent->code == sf::Keyboard::Key::Space)
     curve.playPause();
   }
  }

  float dt = deltaClock.getElapsedTime().asSeconds();
  deltaClock.restart();

  curve.update(dt);

  window.clear(sf::Color::Black);
  window.draw(curve);

  window.display();
 }

 return 0;
}