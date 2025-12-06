//
//  SelectionSort.cpp
//  SFMLtest
//
//  Created by Michael Lebedev on 04.12.2025.
//

#include "Tiles.hpp"


SelectionSort::SelectionSort(int len) : SortAlgorithm(len) {
      i = len - 1;
      maxInd = 0;
}

void SelectionSort::swap(int i, int j) {
      std::swap(tiles[i], tiles[j]);
      tiles[i].updatePos(i);
      tiles[j].updatePos(j);
}


void SelectionSort::step() {
      printf("Current Step: State: %d; indeces (i = %d, j = %d) \n", state, i, j);
      if (state == INIT) {
            i = (int)tiles.size() - 1;
            maxInd = 0;
            state = SELECT;
            sleep(1);
      }
      else if (state == SELECT) {
            if (i <= 0) {
                  state = CHECK;
                  return;
            }
            if (j - 1 >= 0) tiles[j - 1].color = sf::Color::White;
            if (i + 1 < tiles.size()) tiles[i + 1].color = sf::Color::White;
            tiles[j].color = sf::Color::Red;
            tiles[maxInd].color = sf::Color::Red;
            if (j == i) state = SWAP;
            if (tiles[j].value > tiles[maxInd].value) {
                  tiles[maxInd].color = sf::Color::White;
                  maxInd = j;
            }
            j++;
      }
      else if (state == SWAP) {
            this->swap(i, maxInd);
            i--;
            j = 0;
            maxInd = 0;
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

