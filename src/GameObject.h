
#ifndef SPACEINVADERS_GAMEOBJECT_H
#define SPACEINVADERS_GAMEOBJECT_H
#define mapWidth 12
#define mapHeight 12
#define screenWidth 1080
#define screenHeight 720
#define texWidth 64
#define texHeight 64
#define numSprites 19
#include <SFML/Graphics.hpp>
#include <cmath>
#include <deque>
#include <iostream>
class GameObject
{
 public:
  GameObject();
  ~GameObject();
  bool initSprite(sf::Texture& texture, std::string filename);
  sf::Sprite* getSprite();
  static bool AABB(sf::Sprite& sprite1, sf::Sprite& sprite2);
  static sf::Vector2f rotateVec( sf::Vector2f& v, float deg);
  char overlap(const sf::FloatRect& sprite1, const sf::FloatRect& sprite2);
  static bool SAT(sf::Sprite& sprite1, sf::Sprite& sprite2);

  static float radToDeg(float rad);
  static float degToRad(float deg);

 protected:
  sf::Sprite* sprite = nullptr;
};	

#endif // SPACEINVADERS_GAMEOBJECT_H
