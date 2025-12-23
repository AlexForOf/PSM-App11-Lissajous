#include "lissajous/lissajous_curve.h"
#include <cmath>

void LissajousCurve::recalculateGeometry()
{
 vertices.clear();

 float maxFreq = std::max(frequencyX, frequencyY);
 float step = 0.01f / (maxFreq * 0.5f);
 if (step > 0.01f)
  step = 0.01f;
 float maxT = (float)2.0f * M_PI + step;

 for (float t = 0; t < maxT; t += step)
 {
  float x = amplitude * std::sin(frequencyX * t + phaseShift);
  float y = amplitude * std::sin(frequencyY * t);

  float colorAngle = (t * 3.0f) + colorPhase;

  uint8_t r = static_cast<uint8_t>(std::sin(colorAngle) * 127 + 128);
  uint8_t g = static_cast<uint8_t>(std::sin(colorAngle + 2.0f) * 127 + 128);
  uint8_t b = static_cast<uint8_t>(std::sin(colorAngle + 4.0f) * 127 + 128);

  sf::Color color(r, g, b);

  vertices.append(sf::Vertex{{x, y}, color});
 }
}

void LissajousCurve::update(float dt)
{
 if (paused)
  return;

 float rotationSpeed = 2.0f;
 phaseShift += rotationSpeed * dt;
 if (phaseShift > 2 * M_PI)
 {
  phaseShift -= 2 * M_PI;
 }

 colorPhase += 3.0f * dt;
 if (colorPhase > 2 * M_PI)
  colorPhase -= 2 * M_PI;

 recalculateGeometry();
}

void LissajousCurve::changeFrequencyX(float amnt)
{
 frequencyX += amnt;

 if (frequencyX < 1.0f)
  frequencyX = 1.0f;

 recalculateGeometry();
}

void LissajousCurve::changeFrequencyY(float amnt)
{
 frequencyY += amnt;

 if (frequencyY < 1.0f)
  frequencyY = 1.0f;

 recalculateGeometry();
}

void LissajousCurve::draw(sf::RenderTarget &target, sf::RenderStates states) const
{
 states.transform *= getTransform();

 target.draw(vertices, states);
}

void LissajousCurve::playPause()
{
 paused = !paused;
}