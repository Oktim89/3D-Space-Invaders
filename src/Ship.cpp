#include "Ship.h"

Ship::Ship() 
{

}

Ship::~Ship() 
{

}


void Ship::init() 
{

    window.x = screenWidth;
  window.y = screenHeight;
    sprite->setOrigin(
    sprite->getLocalBounds().width / 2.f,
    sprite->getLocalBounds().height / 2.f);
  sprite->setPosition(window.x * 0.5, window.y * 0.9);
}
void Ship::movement(float x) 
{
  sprite->move(x, 0);



}

void Ship::changeLeft(bool val)
{
  left = val;
}


void Ship::changeRight(bool val)
{
  right = val;
}

void Ship::changeUp(bool val) 
{



}

void Ship::changeDown(bool val) 

{




}

void Ship::update(float dt) 
{
  if (left)
  {
    movement(-x_speed * dt);
  }

  if (right)
  {
    movement(x_speed * dt);

  }

  else
  {
    movement(0);
  }



}

void Ship::render(sf::RenderWindow& window) 
{



}
