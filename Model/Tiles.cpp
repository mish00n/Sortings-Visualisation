//
//  Tiles.cpp
//  SFMLtest
//
//  Created by Michael Lebedev on 04.12.2025.
//

#include "Tiles.hpp"

SortTile::SortTile(float val, int num, int len) {
      this->value = val;
      this->size = {(float)HSIZE / len, -value};
      this->pos = {num * size.x, VSIZE - DOWN_BORDER};
}


void SortTile::draw(sf::RenderWindow* window) {
      sf::RectangleShape rectangle;
      rectangle.setSize(size);
      rectangle.setPosition(pos);
      rectangle.setFillColor(color);
      window->draw(rectangle);
}


void SortTile::updatePos(int num) {
    pos = {num * size.x, VSIZE - DOWN_BORDER};
}


void SortAlgorithm::draw(sf::RenderWindow* window) {
      for (SortTile t : tiles) {
            t.draw(window);
      }
}

SortAlgorithm::SortAlgorithm(int len) {
      srand((unsigned int)time(NULL));
      tiles = std::vector<SortTile>();
      for (int i = 0; i < len; i++) {
            float r = rand() % VSIZE;
            tiles.push_back(SortTile(r, i, len));
      }
      state = INIT;
}
