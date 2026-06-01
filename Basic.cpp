#include "Basic.h"
#include "Bloon.h"

// Name: Basic() - Default Constructor
// Description: Creates a new Basic Bloon
// Preconditions: None
// Postconditions: Can create a Basic Bloon
Basic::Basic(){
}

// Name: Basic(int health, int location)
// Description: Creates a new basic bloon with health at a specific location
// if health = 1, red, 2=blue, 3=green, 4=yellow, 5=pink, >=6=black
// Preconditions: None
// Postconditions: Can create a basic bloon
Basic::Basic(int health, int location):Bloon(health, location){
  m_color = GetColor();
}
 
// Name: ~Basic - Virtual Destructor
// Description: Makes sure everything in child class is deallocated
// Preconditions: None
// Postconditions: Everything dynamically allocated is deallocated
Basic::~Basic(){
}

// Name: Pop
// Description: Changes the color of the bloon based on how many health it has left
// red = 1, blue = 2, green = 3, yellow = 4, pink = 5, black >=6
// Preconditions: None
// Postconditions: Returns number of pops that occurred.
// Number of pops is the lesser of (health left of bloon) or (damage caused by monkey).
int Basic::Pop(int damage){
  int health = GetHealth();
  if (health > 0){
    cout << "The " << GetColor() << "  bloon pops!" << endl;
    if(damage < health){
      SetHealth(health - damage);
      cout << "The bloon is now " << GetColor() << endl;
      return damage;
    }
    else{
      SetHealth(0);
      cout << "The bloon is now gone!" << endl;
      return health;
    }
  }
  return health;
}

// Name: GetColor()
// Description: Returns the current color of a bloon
// Preconditions: None
// Postconditions: None
string Basic::GetColor(){
  string color;
  if(GetHealth() > 0){
    switch(GetHealth()){
    case 1:
      color ="red";
      break;
    case 2:
      color ="blue";
      break;
    case 3:
      color ="green";
      break;
    case 4:
      color ="yellow";
      break;
    case 5:
      color ="pink";
      break;
    default:
      color = "black";
    
    }
    return color;
  }
  return "dead";
}
