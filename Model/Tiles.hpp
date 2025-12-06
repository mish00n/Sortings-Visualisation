//
//  SoringVisual.hpp
//  SFMLtest
//
//  Created by Michael Lebedev on 04.12.2025.
//

#ifndef SoringVisual_hpp
#define SoringVisual_hpp
// #pragma once

#include <stdio.h>
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include <algorithm>
#include <unistd.h>



enum SortStates {
      INIT,
      SELECT,
      SWAP,
      CHECK,
      FINISH,
};

enum WindowSize{
      HSIZE = 1600,
      VSIZE = 1000,
      DOWN_BORDER = 10
};

class SortTile {
public:
      float value;
      sf::Vector2f size;
      sf::Vector2f pos;
      sf::Color color = sf::Color::White;
      
      SortTile(float val, int num, int len);
      
      void draw(sf::RenderWindow* window);
      
      void updatePos(int num);
};


class SortAlgorithm {
public:
      std::vector<SortTile> tiles;
      int state = INIT;
      virtual void step() = 0;
      virtual void swap(int i, int j) = 0;
      void draw(sf::RenderWindow* window);
      
      SortAlgorithm(int len);
};

class BubbleSort: public SortAlgorithm {
public:
      int i = 0;
      int j = 0;
      BubbleSort(int len);
      
      void step() override;
      
      void swap(int i, int j) override;
};

class SelectionSort: public SortAlgorithm {
public:
      int i = 0;
      int j = 0;
      int maxInd;
      SelectionSort(int len);
      
      void step() override;
      
      void swap(int i, int j) override;
};

class GnomeSort: public SortAlgorithm {
public:
      int pos = 1;
      int posMem = 0;
      int direction = 1;
      int i = 0;
      
      GnomeSort(int len);
      
      void step() override;
      
      void swap(int i, int j) override;
      
};

#endif /* SoringVisual_hpp */
