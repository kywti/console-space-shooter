#include <iostream>
#include <chrono>
#include <windows.h>
#include <random>
#include <ctime>
#include <cstdlib>
#include <list>
#include <cmath>


struct Entity {
    int row;
    int col;
    int speed;
};

int generate_row(int low, int high) {
  std::mt19937 gen_row(std::random_device{}());
  std::uniform_int_distribution<> dist_row(low, high);
  return dist_row(gen_row);
}

int generate_spd(int low, int high) {
  std::mt19937 gen_spd(std::random_device{}());
  std::uniform_int_distribution<> dist_spd(low, 7);
  return dist_spd(gen_spd);
}

void move_player(Entity* player){
  if (GetAsyncKeyState('D') & 0x8000) {
    player->col += player->speed;
  }
  if (GetAsyncKeyState('A') & 0x8000) {
    player->col -= player->speed;
  }
  if (GetAsyncKeyState('W') & 0x8000) {
    player->row -= player->speed;
  }
  if (GetAsyncKeyState('S') & 0x8000) {
    player->row += player->speed;
  }
  if(GetAsyncKeyState(VK_SHIFT)) {
    player->speed = 2;
  } else {
    player->speed = 1;
  }
      COORD coord {.X = player->col, .Y = player->row};
      SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
      std::cout << "\033[34mL\033[0m";
}

void move_enemy(std::list<Entity>* enemies, Entity player, int* health) {
  for(auto& enemy : *enemies) {
    enemy.col -= enemy.speed;
    if(enemy.col <= 0) {
        enemy.col = 180;
        enemy.row = generate_row(2, 20);
        enemy.speed = generate_spd(1, 7);
      }
      if (player.row == enemy.row && std::abs((enemy.col - player.col)/enemy.speed) < 0.8 ) {
        *health -= 1;
        enemy.col = 180;
        enemy.row = generate_row(2, 20);
        enemy.speed = generate_spd(1, 7);
      }
      COORD coord {.X = enemy.col, .Y = enemy.row};
      SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
      std::cout << '*';
    }
}

void shoot_enemy(std::list<Entity>* enemies, Entity ammo, int* score) {
  for(auto& enemy : *enemies) {
      if (ammo.row == enemy.row && std::abs((enemy.col - ammo.col)/enemy.speed) < 0.8 ) {
        *score += 1;
        enemy.col = 180;
        enemy.row = generate_row(2, 20);
        enemy.speed = generate_spd(1, 7);
      }
    }
}

void move_coin (std::list<Entity>* coins, Entity player, int* score) {
    for(auto& coin : *coins) {
        coin.col -= coin.speed;
        if(coin.col <= 0) {
            coin.col = 180;
            coin.row = generate_row(0, 20);
            coin.speed = generate_spd(1, 3);
          }
          
          if (player.row == coin.row && std::abs((coin.col - player.col)/coin.speed) < 0.8 ) {
            *score += 1;
            coin.col = 180;
            coin.row = generate_row(0, 20);
            coin.speed = generate_spd(1, 3);
          }
          COORD coord {.X = coin.col, .Y = coin.row};
          SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
          std::cout << "\033[93mo\033[0m";
    }
}

int main() {

  int score = 0;
  int health = 3;

  bool fired = false;
  bool ammoLocked = false;

  Entity player{10, 10, 1};

  Entity ammo{900, 900, 2};

  Entity enemy1{10, 180, 4};
  Entity enemy2{7, 180, 5};
  Entity enemy3{15, 180, 7};
  Entity enemy4{22, 180, 2};

  Entity coin1{10, 180, 1};
  Entity coin2{7, 180, 4};

  std::list<Entity> enemies;
  enemies.push_back(enemy1);
  enemies.push_back(enemy2);
  enemies.push_back(enemy3);
  enemies.push_back(enemy4);

  std::list<Entity> coins;
  coins.push_back(coin1);
  coins.push_back(coin2);

  float step = static_cast<double>(1)/30;
  float delta_time{};
  float total_time{};

  auto previous_time = std::chrono::steady_clock::now();

  while(!GetAsyncKeyState(VK_ESCAPE)) {

    
  //while(0) {
    auto current_time = std::chrono::steady_clock::now();
    delta_time = std::chrono::duration<float>(current_time - previous_time).count();
    previous_time = current_time;

    total_time += delta_time;
    if(total_time >= step)  {
      total_time = 0;
      system("cls");
      if(health == 0) {
            system("cls");
            std::cout << "GAME OVER\nSCORE: " << score << "\n\n\n\n\n";
            return 0;
          } 
      std::cout << "SCORE: " << score << '\n';
      for(int i=0; i< health; i++) {
        std::cout << 'H';
      }

      move_player(&player);
      move_coin(&coins, player, &score);
      move_enemy(&enemies, player, &health);

      if(GetAsyncKeyState(VK_SPACE) && !ammoLocked) {
        ammo.col = player.col;
        ammo.row = player.row;
        fired = true;
        ammoLocked = true;
      }

      if(fired) {
        ammo.col += ammo.speed;
        shoot_enemy(&enemies, ammo, &score);
        if(ammo.col > 150) {
          ammoLocked = false;
          fired = false;
        }
        COORD coord {.X = ammo.col, .Y = ammo.row};
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
        std::cout << "-";
      }
    }
  }

  return 0;
}
