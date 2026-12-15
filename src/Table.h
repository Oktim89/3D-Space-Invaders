#pragma once
#include "GameObject.h"
class Table : public GameObject
{
 public:
  Table();
  ~Table();

  void init();
  void render(sf::RenderWindow& window);

  private:
	int cols;
	int rows;
	int w = 64;//diameter of the circle

};
