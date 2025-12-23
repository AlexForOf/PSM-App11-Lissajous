#include <SFML/Graphics.hpp>

class LissajousCurve : public sf::Drawable, public sf::Transformable
{
public:
 LissajousCurve(float a, float b, float phaseShift, float amplitude) : frequencyX(a), frequencyY(b), phaseShift(phaseShift), amplitude(amplitude)
 {
  vertices.setPrimitiveType(type);

  recalculateGeometry();
 }
 void update(float dt);

 void changeFrequencyX(float amnt);
 void changeFrequencyY(float amnt);
 void playPause();

 float getFrequencyX() const { return frequencyX; };
 float getFrequencyY() const { return frequencyY; };
 bool isPaused() const { return paused; }

private:
 float frequencyX, frequencyY, phaseShift, amplitude, colorPhase;
 bool paused;
 sf::VertexArray vertices;
 static const sf::PrimitiveType type = sf::PrimitiveType::LineStrip;

 void recalculateGeometry();
 virtual void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
};