#include "GameObject.h"

GameObject::GameObject()
{
  sprite = new sf::Sprite;
}

GameObject::~GameObject()
{
  delete sprite;
}

bool GameObject::initSprite(sf::Texture& texture, std::string filename)
{
  if (!texture.loadFromFile(filename))
  {
    std::cout << "Failed to load texture from file: " << filename << std::endl;
    return false;
  }

  sprite->setTexture(texture);

  return true;
}

sf::Sprite* GameObject::getSprite()
{
  return sprite;
}

bool GameObject::AABB(sf::Sprite& sprite1, sf::Sprite& sprite2)
{
  sf::FloatRect box1 = sprite1.getGlobalBounds();
  sf::FloatRect box2 = sprite2.getGlobalBounds();

  return (
    box1.left < box2.left + box2.width && box1.left + box1.width > box2.left &&
    box1.top < box2.top + box2.height && box1.top + box1.height > box2.top);
}
sf::Vector2f GameObject::rotateVec( sf::Vector2f& newNormal, float deg)
{
  float r = deg * 3.14159265f / 180.f;
  
  float c = std::cos(r);
  float s = std::sin(r);
  

  return { newNormal.x * c - newNormal.y * s,
           newNormal.x * s + newNormal.y * c };
}

char GameObject::overlap(
  const sf::FloatRect& sprite1, const sf::FloatRect& sprite2)
{
  sf::FloatRect ballBounds = sprite1;
  float bLeft              = ballBounds.left;
  float bRight             = ballBounds.left + ballBounds.width;
  float bTop               = ballBounds.top;
  float bBottom            = ballBounds.top + ballBounds.height;
  sf::FloatRect brBounds   = sprite2;
  float rLeft              = brBounds.left;
  float rRight             = brBounds.left + brBounds.width;
  float rTop               = brBounds.top;
  float rBottom            = brBounds.top + brBounds.height;
  // penetration amounts
  float overlapLeft   = bRight - rLeft; // how far penetrates from left
  float overlapRight  = rRight - bLeft; // from right
  float overlapTop    = bBottom - rTop; // from top
  float overlapBottom = rBottom - bTop; // from bottom
  float minOverlap    = std::min(
    std::min(overlapLeft, overlapRight), std::min(overlapTop, overlapBottom));
  char type = 'x'; // default to horizontal
  if (minOverlap == overlapTop)
  {
    return 't';

    // Hit the top of the brick
  }
  else if (minOverlap == overlapBottom)
  {
    return 'b';
    // Hit the bottom of the brick
  }
  else if (minOverlap == overlapLeft)
  {
    return 'l';
    // Hit the left of the brick
  }
  else if (minOverlap == overlapRight)
  {
    return 'r';

    // Hit the right of the brick
  }
  if (type == 'x')
    return (overlapLeft < overlapRight) ? 'l' : 'r';
  else
    return (overlapTop < overlapBottom) ? 't' : 'b';
}

bool GameObject::SAT(sf::Sprite& sprite1, sf::Sprite& sprite2)
{
  return false;
}

float GameObject::radToDeg(float rad)
{
  return rad * 180.f / 3.14159265f;
}

float GameObject::degToRad(float deg)
{
  return deg * 3.14159265f / 180.f;
}