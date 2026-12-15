#pragma once
#include "GameObject.h"
class Ship: public GameObject
{
 public:
	 Ship();
  ~Ship();
     void init();

     void movement(float x);

     void changeLeft(bool val);

     void changeRight(bool val);

     void changeUp(bool val);

     void changeDown(bool val);

     void update(float dt);

     void render(sf::RenderWindow& window);

     private:
     int x_speed = 400;
     bool left   = false;
     bool right  = false;
     bool up     = false;
     bool down   = false;
     sf::Vector2f window;

};
