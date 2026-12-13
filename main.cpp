#include <iostream>
#include <chrono>
#include <windows.h>
#include <random>
#include <ctime>
#include <cstdlib>
#include <list>
#include <cmath>

#define offset 0.1

struct Enemy {
    int row;
    int col;
    int speed;
    char shape;
};

struct Player{
    int row;
    int col;
    int speed;
    char shape;
};

struct Coin{
    int row;
    int col;
    int speed;
    char shape;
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

void move_player(Player* player){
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
      //std::cout << player->shape;
      std::cout << "\033[32mL\033[0m";
}

void move_enemy(Enemy* enemy) {
    enemy->col -= enemy->speed;
    if(enemy->col <= 0) {
        enemy->col = 180;
        enemy->row = generate_row(2, 20);
        enemy->speed = generate_spd(1, 7);
      }
      COORD coord {.X = enemy->col, .Y = enemy->row};
      SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
      std::cout << enemy->shape;
}

void moveCoin (std::list<Coin>* coins, Player player, int* score) {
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

void isColliding(Enemy enemy, Player player, bool* collisionDetected) {
  if (player.row == enemy.row && std::abs((enemy.col - player.col)/enemy.speed) < 0.8 ) {
    *collisionDetected = true;
  }
}

int main() {

  int score = 0;
  int health = 3;
  bool collisionDetected = false;

  Player player{10, 10, 1, 'L'};

  Enemy enemy1{10, 180, 4, '*'};
  Enemy enemy2{7, 180, 5, '*'};
  Enemy enemy3{15, 180, 7, '*'};
  Enemy enemy4{22, 180, 2, '*'};

  Coin coin1{10, 180, 1, 'o'};
  Coin coin2{7, 180, 4, 'o'};

  std::list<Enemy> enemies;
  enemies.push_back(enemy1);
  enemies.push_back(enemy2);
  enemies.push_back(enemy3);
  enemies.push_back(enemy4);

  std::list<Coin> coins;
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
      for(auto& enemy : enemies) {
        isColliding(enemy, player, &collisionDetected);
        if(collisionDetected){
            collisionDetected = false;
            health--;
        }
      }


      move_player(&player);
      moveCoin(&coins, player, &score);

      

      for(auto& enemy : enemies) {
        move_enemy(&enemy);
      }
    }
  }

  return 0;
}
