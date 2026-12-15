#ifndef SPACEINVADERS_GAME_H
#define SPACEINVADERS_GAME_H


#include <SFML/Graphics.hpp>
#include "Vector2.h"
#include "Ship.h"
#include "GameObject.h"
#include "Table.h"
class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseClicked(sf::Event event);
  void keyPressed(sf::Event event);
  void keyReleased(sf::Event event);
 void resetGame();

 private:
  sf::Font font;
  sf::Text menuTitle;
  sf::Text menuPlay;
  sf::Text menuQuit;
  int menuIndex = 0;



  enum GameState
  {
    MENU,
    CURVE,
    PLAYING,
    GAMEOVER,
    PAUSE,
    EXIT
  };
  GameState state = MENU;
  sf::RenderWindow& window;
  Ship ship;
  sf::Texture ship_texture;
  void sortSprites(int* order, double* dist, int amount);
  void raycasting();
  void drawMinimap();

  bool loadImage(
    std::vector<sf::Uint32>& texture, unsigned long& width,
    unsigned long& height, const std::string& filename);
  void shoot();
  void createLaser(double posX, double dirX, double posY, double dirY);
  void createAlienLaser(double posX, double dirX, double posY, double dirY);

  bool left                         = false;
  bool right                        = false;
  int w                             = screenWidth;
  int h                             = screenHeight;
  bool three_d                      = false;
  //int worldMap[mapWidth][mapHeight] = {
  //  { 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 4, 4, 6, 4, 4, 6, 4, 6, 4, 4, 4, 6, 4 },
  //  { 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4 },
  //  { 8, 0, 3, 3, 0, 0, 0, 0, 0, 8, 8, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6 },
  //  { 8, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6 },
  //  { 8, 0, 3, 3, 0, 0, 0, 0, 0, 8, 8, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4 },
  //  { 8, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 4, 0, 0, 0, 0, 0, 6, 6, 6, 0, 6, 4, 6 },
  //  { 8, 8, 8, 8, 0, 8, 8, 8, 8, 8, 8, 4, 4, 4, 4, 4, 4, 6, 0, 0, 0, 0, 0, 6 },
  //  { 7, 7, 7, 7, 0, 7, 7, 7, 7, 0, 8, 0, 8, 0, 8, 0, 8, 4, 0, 4, 0, 6, 0, 6 },
  //  { 7, 7, 0, 0, 0, 0, 0, 0, 7, 8, 0, 8, 0, 8, 0, 8, 8, 6, 0, 0, 0, 0, 0, 6 },
  //  { 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 6, 0, 0, 0, 0, 0, 4 },
  //  { 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 8, 6, 0, 6, 0, 6, 0, 6 },
  //  { 7, 7, 0, 0, 0, 0, 0, 0, 7, 8, 0, 8, 0, 8, 0, 8, 8, 6, 4, 6, 0, 6, 6, 6 },
  //  { 7, 7, 7, 7, 0, 7, 7, 7, 7, 8, 8, 4, 0, 6, 8, 4, 8, 3, 3, 3, 0, 3, 3, 3 },
  //  { 2, 2, 2, 2, 0, 2, 2, 2, 2, 4, 6, 4, 0, 0, 6, 0, 6, 3, 0, 0, 0, 0, 0, 3 },
  //  { 2, 2, 0, 0, 0, 0, 0, 2, 2, 4, 0, 0, 0, 0, 0, 0, 4, 3, 0, 0, 0, 0, 0, 3 },
  //  { 2, 0, 0, 0, 0, 0, 0, 0, 2, 4, 0, 0, 0, 0, 0, 0, 4, 3, 0, 0, 0, 0, 0, 3 },
  //  { 1, 0, 0, 0, 0, 0, 0, 0, 1, 4, 4, 4, 4, 4, 6, 0, 6, 3, 3, 0, 0, 0, 3, 3 },
  //  { 2, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 1, 2, 2, 2, 6, 6, 0, 0, 5, 0, 5, 0, 5 },
  //  { 2, 2, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 2, 2, 0, 5, 0, 5, 0, 0, 0, 5, 5 },
  //  { 2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 5, 0, 5, 0, 5, 0, 5, 0, 5 },
  //  { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5 },
  //  { 2, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 5, 0, 5, 0, 5, 0, 5, 0, 5 },
  //  { 2, 2, 0, 0, 0, 0, 0, 2, 2, 2, 0, 0, 0, 2, 2, 0, 5, 0, 5, 0, 0, 0, 5, 5 },
  //  { 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 5, 5, 5, 5, 5, 5, 5, 5, 5 }
  //};
  int worldMap[mapWidth][mapHeight] = { { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
                           { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } };
  struct Laser
  {
    double x, y;
    bool active;
    int texture;
    double speed;
  
  };

    struct AlienLaser
  {
    double x, y;
    bool active;
    int texture;
    double speed;
 
  };

    struct Enemy
    {
      sf::Sprite sprite;
      sf::Texture texture;
      bool active = true;
    
    };
    std::vector<Enemy> enemies;
    int count = 0;
    int curveIndex = -1;
   // sf::Sprite laser_sprite;
    sf::Texture laser_texture;
    float laserSpeed = 500.0f;
    struct LaserInfo
    {
      sf::Sprite sprite;
      sf::Texture texture;
      bool active = true;
    
    };
    LaserInfo laser_sprite[10];
    LaserInfo alien_laser_sprite[10];
    sf::Clock clock;
    float t = 0;
    float min_point = 0;
    sf::Texture alien_laser_texture;
  std::vector<Laser> lasers;
  std::vector<AlienLaser> alien_lasers;
  sf::Text normalModeText;
  
  float laserCooldown             = 0.0f;
  float LASER_COOLDOWN_TIME = 1.f;
  float alienLaserCooldown        = 0.0f;
  float ALIEN_COOLDOWN_TIME       = 3.0f;
  int score                       = 0;
  bool quad                       = false;
  bool sine                        = false;
  bool gravity                    = false;
  sf::Text score_text;
  sf::Text menuToggle;

  double posX    = 9;
  double posY    = 5;
  double dirX    = -1;
  double dirY    = 0; // initial direction vector
  double planeX = 0;
  float planeY  = 0.66; // the 2d raycaster version of camera plane
  float moveSpeed = 0.05; // the constant value is in squares/second
  float rotSpeed  = 0.03; // the constant value is in radians/second
  std::vector<sf::Uint8> pixels;
  sf::Texture texture;

  sf::Sprite sprite;
   // y-coordinate first because it
                                           // works per scanline
  std::vector<sf::Uint32> texture_array[11];
 // sf::Uint32 buffer[screenHeight][screenWidth];// causing stackoverflow becuase of vscode 1mb of stack
  std::vector<sf::Uint32> buffer;
  struct Sprite
  {
    double x;
    double y;
    int texture;
  };
  struct Alien
  {
    double x, y;
    int texture;
    double vx, vy;
    bool active;
  
  
  };

  std::vector<Alien> aliens;
  std::vector<Sprite> sprites;
  std::vector<int> spriteOrder; // indices for sorted rendering
  std::vector<double> spriteDistance;
  int fleetDirection      = 1;   // 1 = right, -1 = left
  double fleetMoveSpeed   = 2.0; // world units per second
  double fleetStepDown    = 0.5; 
  double fleetLeftBound   = 2.0;
  double fleetRightBound  = 11.0; 
  double fleetBottomBound = 11.0;  

 int num = 0;
  double ZBuffer[screenWidth];
 int lives = 3;
  sf::Sprite life_sprite[3];
 sf::Texture life_texture;

 Table table;
};

#endif // SPACEINVADERS_GAME_H
