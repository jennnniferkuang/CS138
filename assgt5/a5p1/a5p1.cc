#include <vector>
#include <string>
#include <iostream>
#include "a5p1.h"

using namespace std;

/* ************************************************************** */
// Class Animal
// -----------------------------------------------------------------
Animal::Animal(string name) : name(move(name)) {}

Animal::~Animal() {}

string Animal::getName() const {
    return name;
}
/* ************************************************************** */

/* ************************************************************** */
// Class Dog
// -----------------------------------------------------------------
Dog::Dog(string name) : Animal(move(name)) {}

Dog::~Dog() {}

string Dog::speak() const {
    return "    Dog " + getName() + " says \"woof\".";
}
/* ************************************************************** */

/* ************************************************************** */
// Class Sheep
// -----------------------------------------------------------------
Sheep::Sheep(string name) : Animal(move(name)) {}

Sheep::~Sheep() {}

string Sheep::speak() const {
    return "    Sheep " + getName() + " says \"baaa\".";
}
/* ************************************************************** */

/* ************************************************************** */
// Class Flock
// -----------------------------------------------------------------
Flock::Flock(string dogName) {
    dog = new Dog(move(dogName));
}

Flock::~Flock() {
    delete dog;
    for (Sheep* sheep : sheepList) {
        delete sheep;
    }
}

void Flock::addSheep(string name) {
    sheepList.push_back(new Sheep(move(name)));
}

string Flock::soundOff() const {
    string result = "The flock of " + to_string(sheepList.size()) + " sheep speaks!\n";
    result += dog->speak() + "\n";
    for (const Sheep* sheep : sheepList) {
        result += sheep->speak() + "\n";
    }
    return result;
}
/* ************************************************************** */
