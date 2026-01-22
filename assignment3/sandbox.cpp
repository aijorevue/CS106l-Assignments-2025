/*
 * CS106L Assignment 3: Make a Class
 * Created by Fabio Ibanez with modifications by Jacob Roberts-Baca.
 */
#include "class.h"
#include<iostream>
void sandbox() {
  // STUDENT TODO: Construct an instance of your class!
  Aijo<int> obj1;
  Aijo<std::string> obj2("Hello Aijo");

  obj1.setter(100);
  std::cout << obj1.get_data() << std::endl;
}