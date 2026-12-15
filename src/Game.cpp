#include "Game.h"
#include <iostream>
#include "Ship.h"

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL));
}

Game::~Game()
{

}

bool Game::init()
{
  table.init();
  enemies.resize(10);
  for (int i = 0; i < 10; i++)
  {
    enemies[i].texture.loadFromFile("../Data/Images/SpaceShooterRedux/PNG/"
                                    "Enemies/enemyRed1.png");
    enemies[i].sprite.setTexture(enemies[i].texture);
    enemies[i].sprite.setScale(0.5, 0.5);
    enemies[i].sprite.setPosition(100.f + i * 70.f, 50.f);
    
  }
  laser_texture.loadFromFile("../Data/Images/SpaceShooterRedux/PNG/"
                             "Lasers/laserRed01.png");
   alien_laser_texture.loadFromFile("../Data/Images/SpaceShooterRedux/PNG/"
                                   "Lasers/laserGreen01.png");
  for (int i = 0; i < 10; i++)
  {
    laser_sprite[i].sprite.setTexture(laser_texture);
   // laser_sprite[i].sprite.setScale(0.5, 0.5);
    laser_sprite[i].active = false;
    alien_laser_sprite[i].sprite.setTexture(alien_laser_texture);
    alien_laser_sprite[i].active = false;

    
  }
   
   
  if (!font.loadFromFile("../Data/Fonts/OpenSans-Bold.ttf"))

  {
    std::cout << "Font not found" << std::endl;
  }
  life_texture.loadFromFile("../Data/Images/SpaceShooterRedux/PNG/"
                            "playerShip3_blue.png");
  for (int i = 0; i < lives; i++)
  {
    life_sprite[i].setTexture(life_texture);
    life_sprite[i].setPosition(10 + i * 33, 150);
    life_sprite[i].setScale(0.5, 0.5);
  }
 
    ship.initSprite(
    ship_texture, "../Data/Images/SpaceShooterRedux/PNG/playerShip3_blue.png");
  ship.init();
  menuTitle.setFont(font);
  menuTitle.setString("Space Invaders!");
  menuTitle.setCharacterSize(64);
  menuTitle.setFillColor(sf::Color::White);
  menuTitle.setPosition(window.getSize().x / 2.f - 220.f, 150.f);

  menuPlay.setFont(font);
  menuPlay.setString("2D");
  menuPlay.setCharacterSize(40);
  menuPlay.setPosition(window.getSize().x / 2.f - 50.f, 300.f);


  menuQuit.setFont(font);
  menuQuit.setString("Quit");
  menuQuit.setCharacterSize(40);
  menuQuit.setPosition(window.getSize().x / 2.f - 50.f, 420.f);

  normalModeText.setFont(font);
  normalModeText.setString("Normal Mode");
  normalModeText.setCharacterSize(40);
  normalModeText.setPosition(window.getSize().x / 2.f - 50.f, 480.f);

    menuToggle.setFont(font);
  menuToggle.setString("3D");
    menuToggle.setCharacterSize(40);
  menuToggle.setPosition(window.getSize().x / 2.f - 50.f, 360.f);


  menuPlay.setFillColor(sf::Color::Yellow);
  menuQuit.setFillColor(sf::Color::White);
  texture.create(screenWidth, screenHeight);
  sprite.setTexture(texture);
  score_text.setFont(font);
  score_text.setString("Score:" + std::to_string(score));
  score_text.setCharacterSize(30);
  score_text.setFillColor(sf::Color(255, 255, 0, 255));
  score_text.setPosition(
    window.getSize().x - score_text.getGlobalBounds().width -
      score_text.getLetterSpacing()- 20.f,
    10.f);




  for (int i = 0; i < 11; i++)
  {
    texture_array[i].resize(texWidth * texHeight);
  }
    


  unsigned long tw, th;
  loadImage(
    texture_array[0],
    tw,
    th, "../Data/pics/mossy.png");
  loadImage(
    texture_array[1],
    tw,
    th, "../Data/pics/ship.png");
  loadImage(
    texture_array[2],
    tw,
    th, "../Data/pics/redbrick.png");
  loadImage(
    texture_array[3],
    tw,
    th, "../Data/pics/bluestone.png");
  loadImage(
    texture_array[4],
    tw,
    th, "../Data/pics/mossy.png");
  loadImage(
    texture_array[5],
    tw,
    th, "../Data/pics/purplestone.png");
  loadImage(
    texture_array[6],
    tw,
    th, "../Data/pics/wood.png");
  loadImage(
    texture_array[7],
    tw,
    th,
    "../Data/pics/greystone.png");
  loadImage(texture_array[8], tw, th, "../Data/pics/barrel.png");
  loadImage(texture_array[9], tw, th, "../Data/pics/pillar.png");
  loadImage(texture_array[10], tw, th, "../Data/pics/greenlight.png");

int rows        = 3;
  int cols        = 3;
double startX   = 3.0; 
double startY   = 5.0; 
double spacingX = 1.2;
double spacingY = 0.8;


  for (int r = 0; r < rows; ++r)
  {
    for (int c = 0; c < cols; ++c)
    {
      Alien a;
      a.x       = startX + c * spacingX;
      a.y       = startY + r * spacingY;
      a.texture = 8; 
      a.active  = true;
      aliens.push_back(a);
    }
  }


  buffer.resize(screenHeight * screenWidth);
  
  return true;
}

void Game::sortSprites(int* order, double* dist, int amount)
{
  std::vector<std::pair<double, int>> sprites(amount);
  for (int i = 0; i < amount; i++)
  {
    sprites[i].first  = dist[i];
    sprites[i].second = order[i];
  }
  std::sort(sprites.begin(), sprites.end());
  // restore in reverse order to go from farthest to nearest
  for (int i = 0; i < amount; i++)
  {
    dist[i]  = sprites[amount - i - 1].first;
    order[i] = sprites[amount - i - 1].second;
  }
}

void Game::update(float dt)
{
  //
  if (state == PLAYING && three_d)
  {
    int c = 0;
    score_text.setPosition(
      window.getSize().x - score_text.getGlobalBounds().width -
        score_text.getLetterSpacing() - 20.f,
      10.f);
    for (auto& a : aliens)
    {
      if (!a.active)
      {
        continue;
      }
      if (a.y + fleetDirection * fleetMoveSpeed * dt >= fleetRightBound)
      {
        for (auto& a : aliens)
        {
          a.x += 1;
        }
        fleetDirection = fleetDirection * -1;
        
      }

      if (a.y + fleetDirection * fleetMoveSpeed * dt <= fleetLeftBound)
      {
        for (auto& a : aliens)
        {
          a.x += 1;
        }
        fleetDirection = fleetDirection * -1;
      }
      if (a.x >= fleetBottomBound)
      {
        a.active = false;
      }
      else
      {
        a.y += fleetDirection * fleetMoveSpeed * dt * 0.5;
      }
    }

    if (laserCooldown > 0)
    {
      laserCooldown -= dt;

      {
        for (auto& laser : lasers)
        {
          if (!laser.active)
            continue;

          // Move laser forward in the direction the player is facing
          laser.x += dirX * laser.speed * dt;
          laser.y += dirY * laser.speed * dt;

          // Check collision with aliens
          for (auto& alien : aliens)
          {
            if (!alien.active)
              continue;
            double dx   = laser.x - alien.x;
            double dy   = laser.y - alien.y;
            double dist = std::sqrt(dx * dx + dy * dy);
            if (dist < 0.5) // threshold – adjust based on sprite size
            {
              alien.active = false;
              laser.active = false;
              score += 10;
              c++;
              score_text.setString("Score:" + std::to_string(score));
              break;
            }
          }

          // Deactivate if out of bounds (optional)
          if (
            laser.x < 0 || laser.x >= mapWidth || laser.y < 0 ||
            laser.y >= mapHeight)
            laser.active = false;
        }
      }
    }

    if (alienLaserCooldown <= 0)
    {
      int selected = rand() % 9;
      auto& a      = aliens[selected];
      if (a.active)
      {
        createAlienLaser(a.x, 1, a.y, 0);
      }

      alienLaserCooldown = ALIEN_COOLDOWN_TIME;
    }
    else
    {
      alienLaserCooldown -= dt;
    }

    for (auto& laser : alien_lasers)
    {
      if (!laser.active)
        continue;

      laser.x += laser.speed * dt * 0.1;
      
      double dx   = laser.x - posX;
      double dy   = laser.y - posY;
      double dist = std::sqrt(dx * dx + dy * dy);
      if (dist < 0.3) // threshold – adjust based on sprite size
      {
        laser.active = false;
        lives -= 1;

        break;
      }
      if (laser.x < 0 || laser.x >= mapWidth || laser.y < 0 || laser.y >= mapHeight)
      {
        laser.active = false;
        laser.speed += 30;
      
      }
        
      
    }

    // Remove inactive lasers
    lasers.erase(
      std::remove_if(
        lasers.begin(), lasers.end(), [](const Laser& l) { return !l.active; }),
      lasers.end());

    alien_lasers.erase(
      std::remove_if(
        alien_lasers.begin(),
        alien_lasers.end(),
        [](const AlienLaser& l) { return !l.active; }),
      alien_lasers.end());

    sprites.clear();
    for (const auto& a : aliens)
      if (a.active)
        sprites.push_back({ a.x, a.y, a.texture });

    for (const auto& l : lasers)
      if (l.active)
        sprites.push_back({ l.x, l.y, l.texture });

    for (const auto& l : alien_lasers)
      if (l.active)
        sprites.push_back({ l.x, l.y, l.texture });

    int n = sprites.size();
    num   = n;
    spriteOrder.resize(n);
    spriteDistance.resize(n);
    for (int i = 0; i < n; i++)
    {
      spriteOrder[i]    = i;
      double dx         = sprites[i].x - posX;
      double dy         = sprites[i].y - posY;
      spriteDistance[i] = dx * dx + dy * dy; // squared distance (no sqrt
    }

    // Sort from farthest to nearest

    sortSprites(spriteOrder.data(), spriteDistance.data(), n);

    raycasting();
    if (lives <= 0)
    {
      state = GAMEOVER;
    }
    if (left)
    {
      sf::Vector2f v_dirX;
      v_dirX.x = dirX;
      v_dirX.y = dirY;

      if (worldMap[int(posX)][int(posY + dirX * moveSpeed)] == false)
      {
        posY += dirX * moveSpeed;
      }
    }

    if (right)
    {
      if (worldMap[int(posX)][int(posY - dirX * moveSpeed)] == false)
      {
        posY -= dirX * moveSpeed;
      }
    }

    if (c == 10)
    {
      menuTitle.setString("You Win");
      state = GAMEOVER;
    }
    if (lives <= 0)
    {
      menuTitle.setString("You Lose");
      state = GAMEOVER;
    }
  }
  


  if (state == PLAYING && !three_d)
  {
    int c = 0;
    t = clock.getElapsedTime().asSeconds();
    ship.update(dt);
    int i = 1;
    for (auto& enemy : enemies)
    {
      if (enemy.active)
      {
        float s = std::sin(5*t + i);
        float c = std::cos(2 * t + i);
        if (sine)
        {
          enemy.sprite.move(70 * fleetDirection * dt, s);
        }
        else if (quad)
        {
          float x = enemy.sprite.getPosition().x + 70 * fleetDirection * dt;
          float y = -0.001 * pow(x - 500, 2);

          /*float quad = pow(10*sin(t), 2);*/

          std::cout << t << std::endl;
          /*enemy.sprite.move(70 * fleetDirection * dt, quad * dt);*/
          enemy.sprite.setPosition(x + 70 * fleetDirection * dt, y + min_point);

        }
        else if (gravity)
        {
        
        
          
          enemy.sprite.move(70 * fleetDirection * dt, 9.81* dt);
        }
        else
        {
        
        enemy.sprite.move(70 * fleetDirection * dt, 0);
        }
        if (enemy.sprite.getPosition().x < 0)
        {
          fleetDirection = fleetDirection * -1;
          for (auto& e : enemies)
          {
            e.sprite.setPosition(e.sprite.getPosition().x, e.sprite.getPosition().y + 50.f);
            min_point = min_point + 5.f;
          }
        }
        if (enemy.sprite.getPosition().x + enemy.sprite.getGlobalBounds().width > window.getSize().x)
        {
          
          fleetDirection = fleetDirection * -1;
          for (auto& e : enemies)
          {
            e.sprite.setPosition(e.sprite.getPosition().x, e.sprite.getPosition().y + 50.f);
            
          }
          ALIEN_COOLDOWN_TIME -= 0.65f;
        }
        if (enemy.sprite.getPosition().y + enemy.sprite.getGlobalBounds().height > ship.getSprite()->getPosition().y)
        {
          lives = 0;
          break;
        }
      }
      if (!enemy.active)
      {
        c++;
      
      }
      i++;
    }
    if (laserCooldown > 0)
    {
      laserCooldown -= dt;
    
    }
    if (alienLaserCooldown <= 0)
    {
      int selected = rand() % 10;
     
      for (auto& laser : alien_laser_sprite)
      {
        if (!laser.active && enemies[selected].active)
        {
          laser.sprite.setPosition(enemies[selected].sprite.getPosition());
          laser.active = true;
          break;
        }
  
      }
      alienLaserCooldown = ALIEN_COOLDOWN_TIME;
    }
    else
    {
    
      alienLaserCooldown -= dt;
    }

      sf::Vector2f movement(0, -laserSpeed * dt);
    sf::Vector2f alienMovement(0, laserSpeed * dt);
      for (auto& laser : alien_laser_sprite)
      {
        if (laser.active)
        {
          laser.sprite.move(alienMovement);
          if (laser.sprite.getPosition().y > window.getSize().y)
          {
            laser.active = false;
          }
          if (laser.sprite.getGlobalBounds().intersects(ship.getSprite()->getGlobalBounds()))
          {
            laser.active = false;
            lives -= 1;
            break;
          }
        }
      }
    for (auto& laser : laser_sprite)
    {
      if (laser.active)
      {
        laser.sprite.move(movement);
        for (auto& enemy : enemies)
        {
          if (
            enemy.active && laser.sprite.getGlobalBounds().intersects(
                              enemy.sprite.getGlobalBounds()))
          {
            enemy.active = false;
            laser.active = false;
            score += 10;
            score_text.setString("Score:" + std::to_string(score));
            break;
          }
        }
        if (laser.sprite.getPosition().y < 0)
        {
          laser.active = false;
        }
      }
    }
    if (c == 10)
    {
      menuTitle.setString("You Win");
      state = GAMEOVER;
      
    }
   
  }
  if (lives <= 0)
  {
    menuTitle.setString("You Lose");
    state = GAMEOVER;
  }
}

void Game::render()
{
  if (state == MENU)
  {
    menuTitle.setString("Space Invaders!");
    menuToggle.setString("3D");
    menuPlay.setString("2D");
    menuQuit.setString("Quit");
    window.draw(menuTitle);
    window.draw(menuPlay);
    window.draw(menuQuit);
    window.draw(menuToggle);
    return;
  }

  if (state == GAMEOVER)
  {
    
    menuTitle.setPosition(window.getSize().x / 2.f - 150.f, 150.f);
    menuPlay.setString("Restart");
    menuQuit.setString("Quit");
    menuPlay.setPosition(window.getSize().x / 2.f - 50.f, 300.f);
    menuQuit.setPosition(window.getSize().x / 2.f - 50.f, 420.f);
    window.draw(menuTitle);
    window.draw(menuPlay);
    window.draw(menuQuit);
    return;
  }

  if (state == CURVE)
  {
    menuTitle.setString("Select Enemy Movement");
    menuTitle.setPosition(window.getSize().x / 2.f - 250.f, 150.f);
    window.draw(menuTitle);
    window.draw(menuPlay);
    window.draw(menuQuit);
    window.draw(menuToggle);
    window.draw(normalModeText);
    return;
  }
 
  if (three_d && state == PLAYING)
  {
    texture.update(
      reinterpret_cast<const sf::Uint8*>(buffer.data()),
      screenWidth,
      screenHeight,
      0,
      0);
    window.draw(sprite);
    drawMinimap();
    window.draw(score_text);
    for (int i = 0; i < lives; i++)
    {
      window.draw(life_sprite[i]);
    }
  }
  else
  {
    //table.render(window);
    
    for (const auto& laser : laser_sprite)
    {
      if (laser.active)
      {
        window.draw(laser.sprite);
      }
    }
    for (const auto& laser : alien_laser_sprite)
    {
      if (laser.active)
      {
        window.draw(laser.sprite);
      }
    }
    window.draw(*ship.getSprite());


    for (int i = 0; i < enemies.size(); i++)
    {
      if (enemies[i].active)
      {
        window.draw(enemies[i].sprite);
      }
    }
    window.draw(score_text);
    for (int i = 0; i < lives; i++)
    {
      window.draw(life_sprite[i]);
    }
    
  }
  
 
}

void Game::mouseClicked(sf::Event event)
{
  //get the click position
  sf::Vector2i click = sf::Mouse::getPosition(window);


}

void Game::keyPressed(sf::Event event)
{
  if (event.key.code == sf::Keyboard::P && state != PAUSE && state == PLAYING)
  {
    state = PAUSE;
  }
  else if (event.key.code == sf::Keyboard::P && state == PAUSE)
  {
    state = PLAYING;
  }
  if (state == MENU)
  {
    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S)
    {
      menuIndex--;
      if (menuIndex < 0)
      {
        menuIndex = 2;
      }

      menuPlay.setFillColor(
        menuIndex == 0 ? sf::Color::Yellow : sf::Color::White);
      menuQuit.setFillColor(
        menuIndex == 1 ? sf::Color::Yellow : sf::Color::White);
      menuToggle.setFillColor(
        menuIndex == 2 ? sf::Color::Yellow : sf::Color::White);
    
    }
    if (
      event.key.code == sf::Keyboard::Up ||
      event.key.code == sf::Keyboard::W)
    {
      
      menuIndex++;
      if (menuIndex> 2)
      {
        menuIndex = 0;
      }
     

     
      
      menuPlay.setFillColor(
        menuIndex == 0 ? sf::Color::Yellow : sf::Color::White);
      menuQuit.setFillColor(
        menuIndex == 1 ? sf::Color::Yellow : sf::Color::White);
      menuToggle.setFillColor(
        menuIndex == 2 ? sf::Color::Yellow : sf::Color::White);
    }

    if (event.key.code == sf::Keyboard::Enter)
    {
      std::cout << menuIndex << std::endl;
      if (menuIndex == 0)
      {
        curveIndex = -1;
        state = CURVE;
        menuPlay.setString("Sine");
        menuQuit.setString("Quadratic");
        menuToggle.setString("Gravity");
        
      }
       
        
      if (menuIndex==1)
        state = EXIT;
      if (menuIndex == 2)
      {
        state   = PLAYING;
        three_d = true;
      }
    }
  }

  if (state ==CURVE)
  {
    
    if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S)
    {
      curveIndex++;
      if (curveIndex > 3)
      {
        curveIndex               = 0;
      }

      menuPlay.setFillColor(
        curveIndex == 0 ? sf::Color::Yellow : sf::Color::White);
      menuQuit.setFillColor(
        curveIndex == 2 ? sf::Color::Yellow : sf::Color::White);
      menuToggle.setFillColor(
        curveIndex == 1 ? sf::Color::Yellow : sf::Color::White);
      normalModeText.setFillColor(
        curveIndex == 3 ? sf::Color::Yellow : sf::Color::White);
    }
     if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W)
    {
      curveIndex--;
      if (curveIndex < 0)
      {
        curveIndex = 3;
      }

      menuPlay.setFillColor(
        curveIndex == 0 ? sf::Color::Yellow : sf::Color::White);
      menuQuit.setFillColor(
        curveIndex == 2 ? sf::Color::Yellow : sf::Color::White);
      menuToggle.setFillColor(
        curveIndex == 1 ? sf::Color::Yellow : sf::Color::White);
      normalModeText.setFillColor(
        curveIndex == 3 ? sf::Color::Yellow : sf::Color::White);
    }
    std::cout << "Again " << curveIndex << std::endl;
    if (event.key.code == sf::Keyboard::Enter)
    {
     
        
      if (curveIndex     == 0)
      {
        sine    = true;
        quad    = false;
        gravity = false;
        state   = PLAYING;
      }

      if (curveIndex == 1)
      {
        sine    = false;
        quad    = false;
        gravity = true;
        state   = PLAYING;

      }

      if (curveIndex == 2)
      {
        sine    = false;
        quad    = true;
        gravity = false;
        state   = PLAYING;

      }
      if (curveIndex == 3)
      {
        sine    = false;
        quad    = false;
        gravity = false;
        state   = PLAYING;
       

      }
    }
  }
  if (state == GAMEOVER)
  {
    if (
      event.key.code == sf::Keyboard::Up ||
      event.key.code == sf::Keyboard::Down ||
      event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::S)
    {
      menuIndex = 1 - menuIndex; // toggle 0 <-> 1

      menuPlay.setFillColor(
        menuIndex == 0 ? sf::Color::Yellow : sf::Color::White);
      menuQuit.setFillColor(
        menuIndex == 1 ? sf::Color::Yellow : sf::Color::White);
    }

    if (event.key.code == sf::Keyboard::Enter)
    {
      if (menuIndex == 0)
      {
        std::cout << "Restarting game..." << std::endl;
        resetGame();
        state = MENU;
      }

      else
      {
        state = EXIT;
      }
    }
  }
  if (state == PLAYING)
  {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1))
    {
      sine = true;
      quad = false;
      gravity = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2))
    {
        sine = false;
      quad = true;
        gravity = false;
 
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num3))
    {
        sine = false;
      quad = false;
        gravity = true;
      
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && laserCooldown <= 0)
    {
      if (three_d)
      {
        createLaser(posX, dirX, posY, dirY);
      }
    
      
      for (auto& laser: laser_sprite)
      {
        if (!laser.active)
        {
          laser.sprite.setPosition(ship.getSprite()->getPosition() + sf::Vector2f(0,-30));
          laser.active = true;
          break;
        }
      }
      laserCooldown = LASER_COOLDOWN_TIME;

    }
    if (
      sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::A))
    {
  
      ship.changeLeft(true);
      left = true;
    
    
    }
      

    if (
      sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::D))
    {
      ship.changeRight(true);
   
      right            = true;
    }
     

    if (
      sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::W))
    {
      double oldDirX   = dirX;
      dirX             = dirX * cos(rotSpeed) - dirY * sin(rotSpeed);
      dirY             = oldDirX * sin(rotSpeed) + dirY * cos(rotSpeed);
      double oldPlaneX = planeX;
      planeX           = planeX * cos(rotSpeed) - planeY * sin(rotSpeed);
      planeY           = oldPlaneX * sin(rotSpeed) + planeY * cos(rotSpeed);
      ship.changeUp(true);
    
    }
     

    if (
      sf::Keyboard::isKeyPressed(sf::Keyboard::Down) ||
      sf::Keyboard::isKeyPressed(sf::Keyboard::S))
    {
      double oldDirX   = dirX;
      dirX             = dirX * cos(-rotSpeed) - dirY * sin(-rotSpeed);
      dirY             = oldDirX * sin(-rotSpeed) + dirY * cos(-rotSpeed);
      double oldPlaneX = planeX;
      planeX           = planeX * cos(-rotSpeed) - planeY * sin(-rotSpeed);
      planeY           = oldPlaneX * sin(-rotSpeed) + planeY * cos(-rotSpeed);

      ship.changeDown(true);
    
    
    }
    if (event.key.code == sf::Keyboard::Escape)
    {
      resetGame();
      state = MENU;
    }
      
  }
  if (state == EXIT || event.key.code == sf::Keyboard::Q)
  {
    window.close();
  }
}

void Game::keyReleased(sf::Event event)
{


  if (event.key.code == sf::Keyboard::A || event.key.code == sf::Keyboard::Left)
  {
    ship.changeLeft(false);
    left = false;
 
  }

  if (event.key.code == sf::Keyboard::D || event.key.code == sf::Keyboard::Right)
  {
    ship.changeRight(false);
    right = false;
  }

  if (event.key.code == sf::Keyboard::W || event.key.code == sf::Keyboard::Up)
  {
  
    ship.changeUp(false);
  }

  if (event.key.code == sf::Keyboard::S || event.key.code == sf::Keyboard::Down)
  {

    ship.changeDown(false);
  }

 
}

void Game::raycasting()
{
  
 std::fill(buffer.begin(), buffer.end(), sf::Color::Blue.toInteger());
  for (int y = screenHeight / 2 + 1; y < screenHeight; ++y)
  {
    // rayDir for leftmost ray (x = 0) and rightmost ray (x = w)
    float rayDirX0 = dirX - planeX;
    float rayDirY0 = dirY - planeY;
    float rayDirX1 = dirX + planeX;
    float rayDirY1 = dirY + planeY;

    // Current y position compared to the center of the screen (the horizon)
    int p = y - screenHeight / 2;

    // Vertical position of the camera.
    float posZ = 0.5 * screenHeight;

    // Horizontal distance from the camera to the floor for the current row.
    // 0.5 is the z position exactly in the middle between floor and ceiling.
    float rowDistance = posZ / p;

    // calculate the real world step vector we have to add for each x (parallel
    // to camera plane) adding step by step avoids multiplications with a weight
    // in the inner loop
    float floorStepX = rowDistance * (rayDirX1 - rayDirX0) / screenWidth;
    float floorStepY = rowDistance * (rayDirY1 - rayDirY0) / screenWidth;

    // real world coordinates of the leftmost column. This will be updated as we
    // step to the right.
    float floorX = posX + rowDistance * rayDirX0;
    float floorY = posY + rowDistance * rayDirY0;

    for (int x = 0; x < screenWidth; ++x)
    {
      // the cell coord is simply got from the integer parts of floorX and
      // floorY
      int cellX = (int)(floorX);
      int cellY = (int)(floorY);

      // get the texture coordinate from the fractional part
      int tx = (int)(texWidth * (floorX - cellX)) & (texWidth - 1);
      int ty = (int)(texHeight * (floorY - cellY)) & (texHeight - 1);

      floorX += floorStepX;
      floorY += floorStepY;

      // choose texture and draw the pixel
      int checkerBoardPattern = (int(cellX + cellY)) & 1;
      int floorTexture;
      if (checkerBoardPattern == 0)
        floorTexture = 3;
      else
        floorTexture = 4;
      int ceilingTexture = 6;
      sf::Uint32 color;

  // Floor
      color          = texture_array[floorTexture][texWidth * ty + tx];
      sf::Uint32 rgb = color & 0x00FFFFFF; // keep only RGB
      sf::Uint32 a   = color & 0xFF000000; // keep only alpha
      rgb   = (rgb >> 1) & 0x007F7F7F;     // darken RGB, mask to avoid overflow
      color = a | rgb;                     // recombine with original alpha
      buffer[y * screenWidth + x] = color;

      // Ceiling (same)
      color = texture_array[ceilingTexture][texWidth * ty + tx];
      rgb   = color & 0x00FFFFFF;
      a     = color & 0xFF000000;
      rgb   = (rgb >> 1) & 0x007F7F7F;
      color = a | rgb;
      buffer[(screenHeight - y - 1) * screenWidth + x] = color;
    }
  }

 
  // WALL CASTING
  for (int x = 0; x < w; x++)
  {
    // calculate ray position and direction
    double cameraX = 2 * x / double(w) - 1; // x-coordinate in camera space
    double rayDirX = dirX + planeX * cameraX;
    double rayDirY = dirY + planeY * cameraX;

    // which box of the map we're in
    int mapX = int(posX);
    int mapY = int(posY);

    // length of ray from current position to next x or y-side
    double sideDistX;
    double sideDistY;

    // length of ray from one x or y-side to next x or y-side
    double deltaDistX = (rayDirX == 0) ? 1e30 : std::abs(1 / rayDirX);
    double deltaDistY = (rayDirY == 0) ? 1e30 : std::abs(1 / rayDirY);
    double perpWallDist;

    // what direction to step in x or y-direction (either +1 or -1)
    int stepX;
    int stepY;

    int hit = 0; // was there a wall hit?
    int side;    // was a NS or a EW wall hit?

    // calculate step and initial sideDist
    if (rayDirX < 0)
    {
      stepX     = -1;
      sideDistX = (posX - mapX) * deltaDistX;
    }
    else
    {
      stepX     = 1;
      sideDistX = (mapX + 1.0 - posX) * deltaDistX;
    }
    if (rayDirY < 0)
    {
      stepY     = -1;
      sideDistY = (posY - mapY) * deltaDistY;
    }
    else
    {
      stepY     = 1;
      sideDistY = (mapY + 1.0 - posY) * deltaDistY;
    }
    // perform DDA
    while (hit == 0)
    {
      // jump to next map square, either in x-direction, or in y-direction
      if (sideDistX < sideDistY)
      {
        sideDistX += deltaDistX;
        mapX += stepX;
        side = 0;
      }
      else
      {
        sideDistY += deltaDistY;
        mapY += stepY;
        side = 1;
      }
      // Check if ray has hit a wall
      if (worldMap[mapX][mapY] > 0)
        hit = 1;
    }

    // Calculate distance of perpendicular ray (Euclidean distance would give
    // fisheye effect!)
    if (side == 0)
      perpWallDist = (sideDistX - deltaDistX);
    else
      perpWallDist = (sideDistY - deltaDistY);

    // Calculate height of line to draw on screen
    int lineHeight = (int)(h / perpWallDist);

    // calculate lowest and highest pixel to fill in current stripe
    int drawStart = -lineHeight / 2 + h / 2;
    if (drawStart < 0)
      drawStart = 0;
    int drawEnd = lineHeight / 2 + h / 2;
    if (drawEnd >= h)
      drawEnd = h - 1;
    // texturing calculations
    int texNum = worldMap[mapX][mapY] - 1; // 1 subtracted from it so that
                                           // texture 0 can be used!

    // calculate value of wallX
    double wallX; // where exactly the wall was hit
    if (side == 0)
      wallX = posY + perpWallDist * rayDirY;
    else
      wallX = posX + perpWallDist * rayDirX;
    wallX -= floor((wallX));

    // x coordinate on the texture
    int texX = int(wallX * double(texWidth));
    if (side == 0 && rayDirX > 0)
      texX = texWidth - texX - 1;
    if (side == 1 && rayDirY < 0)
      texX = texWidth - texX - 1;

    // TODO: an integer-only bresenham or DDA like algorithm could make the
    // texture coordinate stepping faster How much to increase the texture
    // coordinate per screen pixel
    double step = 1.0 * texHeight / lineHeight;
    // Starting texture coordinate
    double texPos = (drawStart - h / 2 + lineHeight / 2) * step;
    for (int y = drawStart; y < drawEnd; y++)
    {
      // Cast the texture coordinate to integer, and mask with (texHeight - 1)
      // in case of overflow
      int texY = (int)texPos & (texHeight - 1);
      texPos += step;
      sf::Uint32 color = texture_array[texNum][texHeight * texY + texX];
      // make color darker for y-sides: R, G and B byte each divided through two
      // with a "shift" and an "and"
      if (side == 1)
      {
        sf::Uint32 rgb = color & 0x00FFFFFF;
        sf::Uint32 a   = color & 0xFF000000;
        rgb            = (rgb >> 1) & 0x007F7F7F;
        color          = a | rgb;
      }
      buffer[y * screenWidth + x] = color;
    }

    // SET THE ZBUFFER FOR THE SPRITE CASTING
    ZBuffer[x] = perpWallDist; // perpendicular distance is used
  }
  // SPRITE CASTING
  // 
  // sort sprites from far to close


  for (int i = 0; i < num; i++)
  {
    // translate sprite position to relative to camera
    double spriteX = sprites[spriteOrder[i]].x - posX;
    double spriteY = sprites[spriteOrder[i]].y - posY;

    // transform sprite with the inverse camera matrix
    //  [ planeX   dirX ] -1                                       [ dirY -dirX
    //  ] [               ]       =  1/(planeX*dirY-dirX*planeY) *   [ ] [
    //  planeY   dirY ]                                          [ -planeY
    //  planeX ]

    double invDet = 1.0 / (planeX * dirY - dirX * planeY); // required for
                                                           // correct matrix
                                                           // multiplication

    double transformX = invDet * (dirY * spriteX - dirX * spriteY);
    double transformY = invDet * (-planeY * spriteX +
                                  planeX * spriteY); // this is actually the
                                                     // depth inside the screen,
                                                     // that what Z is in 3D,
                                                     // the distance of sprite
                                                     // to player, matching
                                                     // sqrt(spriteDistance[i])

    int spriteScreenX = int((w / 2) * (1 + transformX / transformY));

// parameters for scaling and moving the sprites
#define uDiv 2
#define vDiv 2
#define vMove 64.0
    int vMoveScreen = int(vMove / transformY);

    // calculate height of the sprite on screen
    int spriteHeight = abs(int(h / (transformY))) / vDiv; // using "transformY"
                                                          // instead of the real
                                                          // distance prevents
                                                          // fisheye
    // calculate lowest and highest pixel to fill in current stripe
    int drawStartY = -spriteHeight / 2 + h / 2 + vMoveScreen;
    if (drawStartY < 0)
      drawStartY = 0;
    int drawEndY = spriteHeight / 2 + h / 2 + vMoveScreen;
    if (drawEndY >= h)
      drawEndY = h - 1;

    // calculate width of the sprite
    int spriteWidth = abs(int(h / (transformY))) / uDiv; // same as height of
                                                         // sprite, given that
                                                         // it's square
    int drawStartX = -spriteWidth / 2 + spriteScreenX;
    if (drawStartX < 0)
      drawStartX = 0;
    int drawEndX = spriteWidth / 2 + spriteScreenX;
    if (drawEndX > w)
      drawEndX = w;

    // loop through every vertical stripe of the sprite on screen
    for (int stripe = drawStartX; stripe < drawEndX; stripe++)
    {
      int texX = int(
                   256 * (stripe - (-spriteWidth / 2 + spriteScreenX)) *
                   texWidth / spriteWidth) /
                 256;
      // the conditions in the if are:
      // 1) it's in front of camera plane so you don't see things behind you
      // 2) ZBuffer, with perpendicular distance
      if (transformY > 0 && transformY < ZBuffer[stripe])
      {
      
        for (int y = drawStartY; y < drawEndY; y++) // for every pixel of the
                                                    // current stripe
        {
          int d = (y - vMoveScreen) * 256 - h * 128 +
                  spriteHeight * 128; // 256 and 128 factors to avoid floats
          int texY     = ((d * texHeight) / spriteHeight) / 256;
          sf::Uint32 color = texture_array[sprites[spriteOrder[i]].texture]
                                [texWidth * texY + texX]; // get current color
                                                          // from the texture
          if ((color & 0x00FFFFFF) != 0) // CORRECT: draws non‑black pixels
            buffer[y * screenWidth + stripe] = color; // paint pixel if it isn't
                                                      // black, black
                                       // is the invisible color
        }
      }
    }
  }


}

void Game::drawMinimap()
{
  // Minimap settings
  const int cellSize = 10; // pixels per map cell
  const int offsetX  = 10; // left margin
  const int offsetY  = 10; // top margin

  // Draw map cells
  for (int y = 0; y < mapHeight; ++y)
  {
    for (int x = 0; x < mapWidth; ++x)
    {
      if (worldMap[y][x] > 0) // wall
      {
        sf::RectangleShape cell(sf::Vector2f(cellSize - 1, cellSize - 1));
        cell.setPosition(offsetX + y * cellSize, offsetY + x * cellSize);

        // Choose color based on wall type (optional)
        int wallType = worldMap[y][x];
        sf::Color color;
        switch (wallType)
        {
          case 1:
            color = sf::Color(100, 100, 100);
            break; // dark grey
          case 2:
            color = sf::Color(150, 150, 150);
            break; // light grey
          case 3:
            color = sf::Color(200, 200, 200);
            break; // white
          case 4:
            color = sf::Color(139, 69, 19);
            break; // brown
          case 5:
            color = sf::Color(255, 0, 0);
            break; // red
          case 6:
            color = sf::Color(0, 255, 0);
            break; // green
          case 7:
            color = sf::Color(0, 0, 255);
            break; // blue
          default:
            color = sf::Color(128, 128, 128);
            break; // default grey
        }
        cell.setFillColor(color);
        window.draw(cell);
      }
    }
  }

   for (const auto& a : aliens)
  {
     sf::RectangleShape cell(sf::Vector2f(cellSize - 1, cellSize - 1));
   sf::Color  color = sf::Color::Red;
     cell.setFillColor(color);
     if (a.active)
     {
       cell.setPosition(offsetX + a.x * cellSize, offsetY + a.y * cellSize);

     }
     window.draw(cell);

       
  }
  // Draw player (a small circle)
  sf::CircleShape player(5);
  player.setFillColor(sf::Color::Yellow);
  player.setOrigin(5, 5); // center the circle on player position
  player.setPosition(offsetX + posX * cellSize, offsetY + posY * cellSize);
  window.draw(player);

  // Draw direction line
  float lineLength  = cellSize * 2.0f; // length of the direction indicator
  sf::Vertex line[] = {
    sf::Vertex(
      sf::Vector2f(offsetX + posX * cellSize, offsetY + posY * cellSize),
      sf::Color::Red),
    sf::Vertex(
      sf::Vector2f(
        offsetX + (posX + dirX * lineLength / cellSize) * cellSize,
        offsetY + (posY + dirY * lineLength / cellSize) * cellSize),
      sf::Color::Red)
  };
  window.draw(line, 2, sf::Lines);
}

bool Game::loadImage(std::vector<sf::Uint32>& texture, unsigned long& width, unsigned long& height, const std::string& filename)
{
    sf::Image image;
    if (!image.loadFromFile(filename))
    {
      
        return false;
    }
    width = image.getSize().x;
    height = image.getSize().y;
    texture.resize(width * height);
    for (unsigned long y = 0; y < height; ++y)
    {
        for (unsigned long x = 0; x < width; ++x)
        {
            sf::Color color = image.getPixel(x, y);
            texture[y * width + x] = color.toInteger();
        }
    }
    return true;
}

void Game::shoot()
{
  double closestDist = 1e30;
  int closestIndex   = -1;

  for (int i = 0; i < aliens.size(); ++i)
  {
    if (!aliens[i].active)
      continue;

    double dx   = aliens[i].x - posX;
    double dy   = aliens[i].y - posY;
    double dist = sqrt(dx * dx + dy * dy);
    double ndx  = dx / dist;
    double ndy  = dy / dist;
    double dot  = ndx * dirX + ndy * dirY; // dirX, dirY are fixed

    if (dot > 0.99 && dist < closestDist)
    {
      closestDist  = dist;
      closestIndex = i;
    }
  }

  if (closestIndex != -1)
  {
    aliens[closestIndex].active = false;
    // Increase score, maybe play sound
  }
}

void Game::createLaser(double posX, double dirX, double posY , double dirY) 
{
  Laser l;
  l.x = posX + dirX * 0.5; 
  l.y       = posY + dirY * 0.5;
  l.active  = true;
  l.texture = 10;  
  l.speed   = 8.0; 
  lasers.push_back(l);


}

void Game::createAlienLaser(double posX, double dirX, double posY, double dirY)
{
  AlienLaser l;
  l.x = posX + dirX * 0.5; 
  l.y       = posY + dirY * 0.5;
  l.active  = true;
  l.texture = 10;  
  l.speed   = 8.0; 
  alien_lasers.push_back(l);
}

void Game::resetGame()
{
  init();
  int i = 0;
  for (auto& enemy : enemies)
  {
  
   
    enemy.sprite.setPosition(100.f + i * 70.f, 50.f);
    enemy.active = true;
    i++;
  }
  
  posX   = 22.0;
  posY   = 12.0;
  dirX   = -1.0;
  dirY   = 0.0;
  planeX = 0.0;
  planeY = 0.66;
  
  score = 0;
  lives = 3;
  
  for (auto& alien : aliens)
    alien.active = true;
  
  lasers.clear();
  alien_lasers.clear();
  
  laserCooldown      = 0.0;
  alienLaserCooldown = ALIEN_COOLDOWN_TIME;
  ALIEN_COOLDOWN_TIME = 3.f;
  three_d			= false;
  sine               = false;


}




