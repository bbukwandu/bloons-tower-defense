#include "Game.h"

// Name: Game() - Default Constructor
// Description: Creates a new Game and populates money, round, and health
// Preconditions: None
// Postconditions: Initializes all game variables to defaults (constants)
// including rounds played
Game::Game(){
  m_curRound = START_ROUND; //Tracks number of rounds played in game
  m_curMoney = START_MONEY; //Tracks current money for upgrades
  m_curLife = START_LIFE;
}

// Name: ~Game
// Description: Destructor
// Preconditions: None
// Postconditions: Deallocates anything dynamically allocated in Game
Game::~Game(){
  for(unsigned int i = 0; i < m_bloons.size(); i++){
    delete m_bloons[i];
  }
  m_bloons.clear();
  
  for(unsigned int i = 0; i < m_monkeys.size(); i++){
    delete m_monkeys[i];
  }
  m_monkeys.clear();
}
// Name: PrintMap()
// Description: For each location on the path, outputs the bloons and the monkeys (or none)
// Precondition: None
// Postcondition: None
void Game::PrintMap(){
  for(int i = 0; i < PATH_LENGTH; i++){
    cout << endl << "**Location " << i+1 << "**" << endl << "--Monkeys--" << endl;

    if(m_monkeys.size() == 0){
      cout << "None" << endl;
    }
    else{
      for(unsigned int j = 0; j < m_monkeys.size(); j++){
	if(m_monkeys.at(j)->GetLocation() == i){
	  cout << j+1 << ". "<< *m_monkeys.at(j) << endl; 
	}
      }
    }
    cout << "<<Bloons>>" << endl;
    
    if(m_bloons.size() == 0){
      cout << "None" << endl;
    }
    else{
      for(unsigned int k = 0; k < m_bloons.size(); k++){
	if(m_bloons.at(k)->GetLocation() == i){
	  cout << *m_bloons.at(k) << endl;
	}
      }
    }
  }
}

// Name: ImproveMonkey
// Description: Asks the user which monkey they would like to improve
//              Increases chosen monkey's damage by IMPROVE_VALUE above
// Precondition: Must have monkeys in m_monkeys and have enough money to pay (COST_IMPROVE)
// Postcondition: Monkey's damage is permanently improved
void Game::ImproveMonkey(){
  int choice = 0;
  if( m_monkeys.size() == 0){
    cout << "You dont have any Monkeys to improve, buy a mokey!" << endl;
    return;
  }
  if(m_curMoney - COST_IMPROVE < 0){
    cout << "You dont have enough Money to improve a mokey, get more pops!" << endl;
    return;
  }
  while(choice < 1 or (unsigned)choice > m_monkeys.size()){
    cout << "Which monkey would you like to improve (1-" << m_monkeys.size() << ")" << endl;
    for(unsigned int i = 0; i < m_monkeys.size(); i++ ){
      cout << i+1 << ". " << *m_monkeys.at(i) << endl; 
    }
    cin >> choice;
  }
  choice -=1;
  m_curMoney-=COST_IMPROVE;
  m_monkeys[choice] -> SetDamage(m_monkeys[choice] -> GetDamage() + IMPROVE_VALUE);
  cout << m_monkeys[choice] -> GetType() << " in position " << m_monkeys[choice] -> GetLocation()+1 << " improved!" << endl;
}

// Name: BuyMonkey
// Description: Asks the user which monkey they would like to buy
//            Reduces m_curMoney and then calls PlaceMonkey (which creates and places new monkey)
// Precondition: Must have enough money to pay (COST_DART, COST_BOOMERANG, or COST_BOMB)
// Postcondition: Specified monkey is added a chosen location on the path
void Game::BuyMonkey(){
  int choice = 0;
  while(choice < 1 or choice > 4){
    cout << "What type of monkey would you like to buy?" << endl << "1. Dart Monkey" << endl
	 << "2. Boomerang Monkey" << endl << "3. Bomb Monkey" << endl << "4. Cancel" << endl;
    cin >> choice;
  }
  if (choice == 4){
    return;
  }
  else{
    
    PlaceMonkey(choice);
  }
  
}

// Name: PlaceMonkey(int choice)
// Description: Based on monkey purchased in BuyMonkey, asks user where to place new monkey
//              Dynamically allocates new monkey and populates location and adds to m_monkey
// Preconditions: Successfully purchased new monkey
// Postconditions: New monkey is added to m_monkey at chosen location
void Game::PlaceMonkey(int choice){
  int position = 0;
  //while(position < 1 or position > PATH_LENGTH){
  // cout << "Where would you like to place the new monkey? (1-" << PATH_LENGTH << ")" << endl;
  //cin >> position;
  //}
  
  switch(choice){
  case 1:
    if((m_curMoney - COST_DART) >=0){
      m_curMoney-=COST_DART;
      
      while(position < 1 or position > PATH_LENGTH){
	cout << "Where would you like to place the new monkey? (1-" << PATH_LENGTH << ")" << endl;
	cin >> position;
      }
      Dart *temp = new Dart("Dart", DAMAGE_DART ,position - 1);
      m_monkeys.push_back(temp);
      cout << "New Dart monkey placed in location " << position << endl;
    }
    else{
      cout << "You do not have enough money, get more pops." << endl;
    }
    break;
  case 2:
    if((m_curMoney - COST_BOOMERANG) >=0){
      m_curMoney-=COST_BOOMERANG;

      while(position < 1 or position > PATH_LENGTH){
        cout << "Where would you like to place the new monkey? (1-" << PATH_LENGTH << ")" << endl;
        cin >> position;
      }
      Boomerang *temp = new Boomerang("Boomerang", DAMAGE_BOOM ,position - 1);
      m_monkeys.push_back(temp);
      cout << "New Boomerang monkey placed in location " << position << endl;
    }
    else{
      cout << "You do not have enough money, get more pops." << endl;
    }
    break;
    case 3:
      if((m_curMoney - COST_BOOMERANG) >=0){
      m_curMoney-=COST_BOOMERANG;

      while(position < 1 or position > PATH_LENGTH){
        cout << "Where would you like to place the new monkey? (1-" << PATH_LENGTH << ")" << endl;
        cin >> position;
      }
      Bomb *temp = new Bomb("Bomb", DAMAGE_BOMB ,position - 1);
      m_monkeys.push_back(temp);
      cout << "New Bomb monkey placed in location " << position << endl;
    }
    else{
      cout << "You do not have enough money, get more pops." << endl;
    }
      break;
  }
}

// Name: StartGame()
// Description: Welcomes the player to the game. Continually calls MainMenu until user quits
// Preconditions: None
// Postconditions: Thanks user when quitting
void Game::StartGame(){
  bool inGame = true;
  int choice;
  //continually calls mainmenu and uses switch statement to call functions depending on user input until inGame is false which occurs when choice is 6 or user life reaches 0
  cout << "Welcome to UMBC Bloons!" << endl;
  do {
  choice = MainMenu();

    switch (choice){
    case 1:
      PrintMap();
      break;
    case 2:
      BuyMonkey();
      break;
    case 3:
      ImproveMonkey();
      break;
    case 4:
      PlayRound();
      if(m_curLife <= 0){
	cout << "Sorry, you have lost the game." << endl;
	inGame = false;
      }
      break;
    case 5:
      Stats();
      break;
    case 6:
      inGame = false;
      break;
    }
  }
  while(inGame);
  cout << "Thanks for playing!" << endl;
}


// Name: MainMenu()
// Description: Checks to see if player still has life. If m_curLife <= 0, game ends with loss.
//              Display menu (View Map, Buy New Monkey, Improve Existing Monkey
//              Progress Round, Check Stats, or Quit).
//              Calls function related to user choice.
// Preconditions: None
// Postconditions: Game continues until quit or player runs out of life
int Game::MainMenu(){
  int choice;
  cout << "What would you like to do?" << endl;
  cout << "1. View Map" << endl << "2. Buy New Monkey" << endl << "3. Improve Existing Monkey"
       << endl << "4. Progress Round" << endl << "5. Check Stats" << endl << "6. Quit" << endl;
  cin >> choice;
  return choice;
}

// Name: Stats()
// Description: Displays the information about the game
//              (current round, number of monkeys, money, and lives left)
// Preconditions: None
// Postconditions: None
void Game::Stats(){
  cout << "**CURRENT STATS**" << endl << "Current Round: " << m_curRound << endl << "Monkeys Working: " << m_monkeys.size()
       << endl << "Current Money: " << m_curMoney << endl << "Current Life: " << m_curLife << endl;
}

// Name: PlayRound()
// Description: Announces beginning and end of round
//              Calls PopulateBloons once then ResolveBattle once.
//              Calls RemovePopped (5 times due to erase function)
//              Calls MoveBloons once then calls CheckPath (5 times due to erase call)
//              Increments curRound
// Preconditions: None
// Postconditions: Round progresses
void Game::PlayRound(){
  cout << "Starting Round " << m_curRound << endl;
  PopulateBloons();
  ResolveBattle();
  for(int i = 0; i < 5; i++){
    RemovePopped(); 
  }
  MoveBloons();
  for(int i = 0; i < 5; i++){
    CheckPath();
  }
  cout << "Round " << m_curRound << " Completed"<< endl;
  m_curRound += 1;
}

// Name: PopulateBloons
// Description: Each round, dynamically allocated bloons added to path in position START_BLOON
//              Bloons have a minimum of 1 health.
//              For each round, the number of new bloons increases matching the round number
//              For example: Round 1 = 1 red bloon (health 1)
//              Round 2 = 1 red bloon (health 1) and 1 blue bloon (health 2)
//              Round 3 = 1 red (health 1) and 1 blue (health 2) and 1 green (health 3)
//              Round 4 = 1 red, 1 blue, 1 green, and 1 yellow (health 4) and so forth
//              Notifies user that a new bloon (with color) has appeared.
// Preconditions: Round is at least 1
// Postconditions: All new bloons populated
void Game::PopulateBloons(){
  for(int i = 0; i < m_curRound; i++){
    Basic *temp = new Basic(i+1, START_BLOON);
    m_bloons.push_back(temp);
    cout << "A new " << temp -> GetColor() << " balloon appears!" << endl;
  }
}

// Name: ResolveBattle()
// Description: Each monkey attacks the whole bloon vector.
//              For each pop, curMoney is increased.
// Preconditions: Monkeys and bloons exist
// Postconditions: Damage is dealt to bloons
void Game::ResolveBattle(){
  for(unsigned int i = 0; i < m_monkeys.size(); i++){
    m_curMoney += EARN_POP*(m_monkeys[i] -> Attack(m_bloons));
  }

}

// Name: RemovePopped()
// Description: Iterates through m_bloons and if health is <= 0, bloon is deallocated and
//              removed from m_bloons
//         HINT: m_bloons.erase(m_bloons.begin() + counter) will erase at location
// Preconditions: Monkeys and bloons exist
// Postconditions: Bloons are removed
void Game::RemovePopped(){
  for(unsigned int i = 0; i < m_bloons.size(); i++){
    if(m_bloons[i]->GetHealth() <= 0){
      delete m_bloons[i];
      m_bloons.erase(m_bloons.begin() + i);
    }
  }
}
// Name: MoveBloons
// Description: For each bloon that still lives, it moves one location down the path
// Preconditions: Monkeys and bloons exist
// Postconditions: Bloons increment their location
void Game::MoveBloons(){
  for(unsigned int i = 0; i < m_bloons.size(); i++){
    if(m_bloons[i]->GetHealth() > 0){
      m_bloons[i]-> SetLocation(m_bloons[i]->GetLocation()+1);
    }
  }
  cout << "The bloons move along the path" << endl;
}

// Name: CheckPath
// Description: Iterates over m_bloons to see if location is equal to (or greater than)
//              PATH_LENGTH. If location is equal to PATH_LENGTH, causes damage to player.
//              Damage to player is one per health of bloon.
//              If 10 green bloons (health 3) hit player, player takes 30 damage
//              Bloons that hurt player are deallocated and erased from m_bloons
//              HINT: m_bloons.erase(m_bloons.begin() + counter) will erase at location
// Preconditions: Monkeys and bloons exist
// Postconditions: Bloons are removed
void Game::CheckPath(){
  for(unsigned int i = 0; i < m_bloons.size(); i++){
    if(m_bloons[i]->GetLocation() >= PATH_LENGTH){
      m_curLife -= m_bloons[i] -> GetHealth();
      cout << "A bloon made it to the end of the path and you took " << m_bloons[i] -> GetHealth() << " damage." << endl;
      delete m_bloons[i];
      m_bloons.erase(m_bloons.begin() + i);
    }
}
}
