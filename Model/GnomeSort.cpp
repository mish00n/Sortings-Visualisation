//
//  GnomeSort.cpp
//  SFMLtestPoly
//
//  Created by Michael Lebedev on 05.12.2025.
//

#include "Tiles.hpp"


GnomeSort::GnomeSort(int len) : SortAlgorithm(len) {
      pos = 1;
      posMem = 0;
      direction = 1;
      i = 0;
      state = INIT;
}

void GnomeSort::swap(int i, int j) {
      std::swap(tiles[i], tiles[j]);
      tiles[i].updatePos(i);
      tiles[j].updatePos(j);
}


void GnomeSort::step() {
      printf("Current Step: State: %d; indeces (pos = %d, posMem = %d) \n", state, pos, posMem);
      if (state == INIT) {
            pos = 1;
            posMem = 0;
            direction = 1;
            i = 0;
            state = SELECT;
            sleep(1);
      }
      else if (state == SELECT) {
            if (pos == tiles.size()) {
                  state = CHECK;
                  return;
            }
            if (pos - 2 >= 0) tiles[pos - 2].color = sf::Color::White;;
            tiles[pos].color = sf::Color::Red;
            tiles[posMem].color = sf::Color::Red;
            // if (pos - 1 >= 0) tiles[pos - 1].color = sf::Color::Red;
            if (pos == 0) pos++;
            else if (tiles[pos].value < tiles[pos - 1].value) {
                  if (direction == 1) {
                        tiles[posMem].color = sf::Color::White;
                        posMem = pos;
                  }
                  state = SWAP;
            }
            else {
                  if (direction == -1) {
                        tiles[pos].color = sf::Color::White;
                        pos = posMem;
                        direction = 1;
                  }
                  pos++;
            }
            
      }
      else if (state == SWAP) {
            this->swap(pos, pos - 1);
            tiles[pos].color = sf::Color::White;
            pos--;
            direction = -1;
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


