//
//  main.cpp
//  SFMLtest
//
//  Created by Michael Lebedev on 04.12.2025.
//

#include "Model/Tiles.hpp"
#include "time.h"
#include "Model/Button.hpp"
// #define delay 5000

enum {
      delay = 5000,
      framesToSkip = 100,
      len = 1000,
};

void displaySort(SortAlgorithm *tiles, int framesToSkip, sf::RenderWindow *window) {
      // printf("Size: %d \n", tiles->tiles.size());
      struct timespec req;
      req.tv_sec = 0;
      req.tv_nsec = delay;
      
      // sf::RenderWindow window(sf::VideoMode({HSIZE, VSIZE}), "SortTiles");
      // window.setVerticalSyncEnabled(false);
      
      int flag = 1;
      int cnt = 0;
      while (window->isOpen()) {
            
            flag = 1;
            if (cnt % framesToSkip == 0 || tiles->state == FINISH) {
                  cnt = 0;
                  window->clear();
                  tiles->draw(window);
                  window->display();
            }
            if (tiles->state == FINISH) {
                  flag = 0;
                  sleep(1);
                  return;
            }
            while (const std::optional event = window->pollEvent()) {
                  if (event->is<sf::Event::Closed>())
                        window->close();
                  
                  if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                              window->close();
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Enter) {
                              tiles->state = FINISH;
                              return;
                        }
                  }
            }
            
            if (flag) tiles->step();
            nanosleep(&req, NULL);
            cnt++;
      }
      
}
/*
int main(void) {
      sf::RenderWindow window(sf::VideoMode({HSIZE, VSIZE}), "SortTiles");
      window.setVerticalSyncEnabled(false);
      while (window.isOpen()) {
            GnomeSort algo = GnomeSort(len);
            displaySort(&algo, framesToSkip, &window);
      }
      
      
      return 0;
}
*/

enum {
      BUBBLE_SORT = 0,
      SELECTION_SORT,
      GNOME_SORT,
};

int main(void) {
      int len = 1000;
      int framesToSkip = 100;
      sf::RenderWindow window(sf::VideoMode({HSIZE, VSIZE}), "SortTiles");
      window.setVerticalSyncEnabled(false);
      
      BubbleSort bs = BubbleSort(len);
      SelectionSort ss = SelectionSort(len);
      GnomeSort gs = GnomeSort(len);
      Button butt0 = Button(&bs, framesToSkip, &window, {200, 200}, displaySort, "Bubble Sort");
      Button butt1 = Button(&ss, framesToSkip, &window, {450, 200}, displaySort, "Insertion Sort");
      Button butt2 = Button(&gs, framesToSkip, &window, {700, 200}, displaySort, "Gnome Sort");
      
      std::vector<Button> buttons;
      buttons.push_back(butt0);
      buttons.push_back(butt1);
      buttons.push_back(butt2);
      
      
      
      while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                  if (event->is<sf::Event::Closed>())
                        window.close();
                  
                  if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                        if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                              window.close();
                  }
                  if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
                        for (int i = 0; i < buttons.size(); i++) {
                              Button butt = buttons[i];
                              sf::Vector2i posi =  sf::Mouse::getPosition(window);
                              sf::Vector2f pos = {static_cast<float>(posi.x), static_cast<float>(posi.y)};
                              if (butt.checkPress(pos)) {
                                    
                                    butt.sortDisplay(butt.algo, butt.framesToSkip, butt.window);
                                    switch (i) {
                                          case BUBBLE_SORT:
                                                *butt.algo = BubbleSort(len);
                                                break;
                                          case SELECTION_SORT:
                                                *butt.algo = SelectionSort(len);
                                                break;
                                          case GNOME_SORT:
                                                *butt.algo = GnomeSort(len);
                                                break;
                                          default:
                                                break;
                                    }
                                    break;
                              }
                              
                        }
                  }
            }
            
            window.clear();
            for (Button butt : buttons) {
                  butt.draw(&window);
            }
            window.display();
            
      }
      
      return 0;
}

