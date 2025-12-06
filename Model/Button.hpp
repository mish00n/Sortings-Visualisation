//
//  Button.hpp
//  SFMLtest
//
//  Created by Michael Lebedev on 05.12.2025.
//

#ifndef Button_hpp
#define Button_hpp


#include "SFML/Graphics.hpp"
#include "Tiles.hpp"


class Button {
public:
      sf::RenderWindow *window;
      sf::Vector2f pos;
      sf::Vector2f size = {200, 100};
      sf::Color color = sf::Color::Green;
      std::string text;
      SortAlgorithm *algo;
      int framesToSkip;
      
      void (*sortDisplay)(SortAlgorithm *algo, int framesToSkip, sf::RenderWindow *window);
      
      void draw(sf::RenderWindow *window);
      Button(SortAlgorithm *algo, int framesToSkip, sf::RenderWindow *window, sf::Vector2f pos, void (*sortDisplay)(SortAlgorithm *algo, int framesToSkip, sf::RenderWindow *window), std::string text);
      bool checkPress(sf::Vector2f click);
};



#endif /* Button_hpp */
