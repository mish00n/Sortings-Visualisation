//
//  BubbleSort.cpp
//  SFMLtest
//
//  Created by Michael Lebedev on 04.12.2025.
//

#include "Tiles.hpp"


BubbleSort::BubbleSort(int len) : SortAlgorithm(len) {
      j = 0;
      i = len - 1;
}

void BubbleSort::swap(int i, int j) {
      std::swap(tiles[i], tiles[j]);
      tiles[i].updatePos(i);
      tiles[j].updatePos(j);
}


void BubbleSort::step() {
      printf("Current Step: State: %d; indeces (i = %d, j = %d) \n", state, i, j);
      if (state == INIT) {
            i = (int)tiles.size() - 1;
            printf("WAITING \n");
            state = SELECT;
            sleep(1);
      }
      else if (state == SELECT) {
            if (i <= 0) {
                  state = CHECK;
                  return;
            }
            if (i + 1 != tiles.size() && i != 1)
                  tiles[(j - 1 % i == -1 ? i + 1: j - 1)].color = sf::Color::White;
            tiles[j].color = sf::Color::Red;
            tiles[j + 1].color = sf::Color::Red;
            if (tiles[j].value > tiles[j + 1].value) state = SWAP;
            else {
                  j += 1;
                  j %= i;
                  i = (j != 0 ? i : i - 1);
            }
      }
      else if (state == SWAP) {
            this->swap(j, j + 1);
            j += 1;
            j %= i;
            i = (j != 0 ? i : i - 1);
            state = SELECT;
      }
      else if (state == CHECK) {
            if (i + 1 < tiles.size() && tiles[i].value <= tiles[i + 1].value) {
                  tiles[i].color = sf::Color::Green;
                  tiles[i + 1].color = sf::Color::Green;
                  i++;
            } else
                  state = FINISH;
      }

}

