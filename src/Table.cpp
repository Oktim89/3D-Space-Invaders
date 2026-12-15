#include "Table.h"

Table::Table() {}

Table::~Table() {}

void Table::init()
{
  cols = screenWidth / w;


}


void Table::render(sf::RenderWindow& window)
{
  for (int i = 0; i < cols; i++)
  {
    float paddingX = 20;
    float x = w + i * w + w / 2 + paddingX;
     
    float y = w / 2;
    std::cout << "X: " << x << " Y: " << y << std::endl;
    sf::CircleShape circle(w / 2);
    circle.setPosition(x, y);
    circle.setFillColor(sf::Color(0, 0, 255, 0));
    circle.setOutlineColor(sf::Color::Green);
    circle.setOutlineThickness(4);
    window.draw(circle);
  }


}
