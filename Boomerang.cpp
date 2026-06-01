#include "Boomerang.h"
#include "Monkey.h"

// Name: Boomerang() - Default Constructor
// Description: Creates a new Boomerang Monkey
// Preconditions: None
// Postconditions: Can create a Boomerang Monkey
Boomerang::Boomerang(){
}

// Name: Boomerang(string type, int damage, int location)
// Description: Creates a new Boomerang Monkey
// Preconditions: None
// Postconditions: Can create a Boomerang Monkey
Boomerang::Boomerang(string type, int damage, int location):Monkey(type, damage, location){
}

// Name: ~Boomerang - Virtual Destructor
// Description: Makes sure everything in child class is deallocated
// Preconditions: None
// Postconditions: Everything dynamically allocated is deallocated
Boomerang::~Boomerang(){
}

// Name: Attack
// Description: Iterates through all bloons. For each bloon in the same location as boomerang,
//              hits each bloon twice (once out and once back)
//              Returns total bloon health or damage (whichever is less) for earnings (money)
// Preconditions: Bloons must be in same location as Boomerang Monkey
// Postconditions: Damages each bloon and returns earnings (total pops)
int Boomerang::Attack(vector<Bloon*> balloons){
  int totalPops= 0;
  for(unsigned int i = 0; i < balloons.size(); i++){
    if(balloons.at(i)->GetLocation() == GetLocation()){
      cout << "The boomerang monkey throws a boomerang!" << endl;
      totalPops += balloons.at(i)->Pop(GetDamage());
    }
  }
  for(unsigned int i = 0; i < balloons.size(); i++){
    if(balloons.at(i)->GetLocation() == GetLocation()){
      totalPops += balloons.at(i)->Pop(GetDamage());
    }
  }
  return totalPops;
}
