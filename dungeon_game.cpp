#include <iostream>
#include <string>
#include <cstdlib>
#include <thread>
#include <chrono>
#include <ctime>
#include <limits>
#include <windows.h>  // For colors and Beep
#include <iomanip>    // For setw in health bars
using namespace std;
using namespace std;


/*
More rooms (e.g., corridor → courtyard → gate)
More items (torch, rope, sword)
A monster or guard that appears if you make noise
A dark room you can't enter without a torch
Multiple endings (escape, get caught, die, find treasure)
*/
int options;
bool torch = false;
bool rope = false;
bool sword = false;
bool shield = false;
bool dragonkey = false;
bool first_tresure = false;
string first = "notused";
bool second_tresure = false;
string second = "notused";
bool third_tresure = false;
string third = "notused";


int tresurecount = 0;

int nextmove(string option,int numbers);
void dragonFight();
void gameover(string whathappened);
void room1();
void room2();
void room3();
void sleepingdragon();
void exitarea();
void maindoor();


void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void resetColor() {
    setColor(7);  // White/gray default
}

void typeText(const string& text, int delay = 30) {
    for (char c : text) {
        cout << c;
        Sleep(delay);  // Milliseconds delay for typing effect
    }
    cout << endl;
}

void printHealthBar(int current, int max, int width = 20) {
    float percent = (float)current / max;
    int filled = percent * width;
    
    setColor(12);  // Red background for empty
    cout << "[";
    for (int i = 0; i < filled; ++i) cout << "█";
    for (int i = filled; i < width; ++i) cout << "░";
    cout << "]";
    resetColor();
    
    cout << " " << current << "/" << max << " HP";
}

void shakeScreen() {
    for (int i = 0; i < 3; ++i) {
        COORD pos = {1, 1};  // Shake cursor
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
        Sleep(50);
    }
}

void playSound(int freq, int duration) {
    Beep(freq, duration);
}


void waitForEnter() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}



int main() {
    SetConsoleOutputCP(CP_UTF8);
    // SET GREEN CONSOLE
    system("cls");
    system("color 0A");
    
    bool hasKey = false;
    bool hasTorch = false;
    cout << "\n";
    setColor(11);
    typeText("=== ESCAPE THE DUNGEON: LEGENDS AWAKEN ===", 40);
    resetColor();
    typeText("You awaken in a cold, dark cell...", 35);
    typeText("A rusty door north. Loose stone in the wall.", 35);
    typeText("Press ENTER to begin your quest.", 35);
    waitForEnter();
    maindoor();
    return 0;
}

int nextmove(string option,int numbers){
int optn;

do{
system("cls");

cout << "\n Items:";
if (torch){
cout << " [Torch]";
};
if (rope){
cout << " [Rope]";
};
if (sword){
cout << " [sword]";
};
if (shield){
cout << " [shield]";
};
if (dragonkey){
cout << " [dragon key]";
};

if (first_tresure){
    if (first == "notused"){
      first = "used";
      tresurecount += 10;
    };
      
};
if (second_tresure){
    if (second == "notused"){
      second = "used";
      tresurecount += 10;
    };
      
};
if (third_tresure){
    if (third == "notused"){
      third = "used";
      tresurecount += 10;
    };
      
};

cout << " Tresures:" << tresurecount << endl;

cout << option << " \nSelect number (Max " << numbers << ")\n";
cout << "What is your next move? ";
cin >> optn;  
}
while (optn < 0 || optn > numbers);


return optn;


};

void dragonFight() {
    srand(time(nullptr));

    int playerHP = 100;
    int playerStamina = 50;
    int heals = 2;

    int dragonHP = 150;

    bool blocking = false;

    // EPIC INTRO
    system("cls");
    setColor(14);  // Yellow
    cout << "\n\n          /\\_/\\\n";
    cout << "         / 0 0 \\\n";
    cout << "        (   \"   )\n";
    cout << "         \\~(*)~/\n";
    cout << "          // \\ \\\n";
    resetColor();
    
    setColor(12); typeText("          THE DRAGON AWAKENS AND ROARS!", 50);
    setColor(10); typeText("          Sword in hand. Shield raised. This ends NOW.", 40);
    resetColor();
    playSound(800, 300);  // Dramatic roar
    waitForEnter();

    while (playerHP > 0 && dragonHP > 0) {
        system("cls");
        
        // FANCY BORDERED SCREEN
        setColor(11);  // Cyan
        cout << "╔══════════════════════════════════════════════╗\n";
        cout << "║           DRAGON CHAMBER BATTLE              ║\n";
        cout << "╠══════════════════════════════════════════════╣\n";
        resetColor();
        
        // HEALTH BARS
        setColor(14);

        cout << "PLAYER: ";
        printHealthBar(playerHP, 100);
        cout << endl << endl;
        resetColor();

        setColor(14);
        cout << "DRAGON: ";
        printHealthBar(dragonHP, 150, 25);
        cout << endl << endl;
        resetColor();
        setColor(14);  // Yellow
        cout << "STAMINA: ";
        printHealthBar(playerStamina, 50, 15);
        cout << " | HEALS: " << heals << " ";
        resetColor();
        cout << endl << endl;

        cout << "\nYour move:\n";
        setColor(10);
        cout << "1) Slash with sword\n";
        setColor(13);
        cout << "2) Raise shield\n";
        setColor(14);
        cout << "3) Heavy strike (10 stamina)\n";
        setColor(9);
        cout << "4) Drink healing potion\n";
        resetColor();
        cout << "Choice: ";
        
        int choice;
        cin >> choice;

        blocking = false;
        bool attacked = false;

        // PLAYER TURN (with colors & sounds)
        if (choice == 1) {
            attacked = true;
            int dmg = 15 + rand() % 6;
            if (dragonHP < 50) {
                setColor(14);
                cout << "The dragon is weakened — your strike CRITS!\n";
                dmg += 10;
            }
            dragonHP -= dmg;
            setColor(10);
            cout << "SLASH! You deal " << dmg << " damage!\n";
            playSound(1000, 150);  // Sword hit
        }
        else if (choice == 2) {
            blocking = true;
            setColor(13);
            cout << "SHIELD UP! You brace for impact.\n";
            playSound(600, 200);  // Metal clang
        }
        else if (choice == 3) {
            if (playerStamina >= 10) {
                attacked = true;
                playerStamina -= 10;
                int dmg = 30 + rand() % 11;
                dragonHP -= dmg;
                setColor(12);
                cout << "HEAVY STRIKE! Brutal " << dmg << " damage!\n";
                shakeScreen();
                playSound(1200, 300);  // Power hit
            } else {
                setColor(8);
                cout << "Too exhausted — strike fails!\n";
            }
        }
        else if (choice == 4) {
            if (heals > 0) {
                heals--;
                playerHP += 25;
                if (playerHP > 100) playerHP = 100;
                setColor(10);
                cout << "Potion glugs down — +25 HP!\n";
                playSound(900, 200);  // Heal sound
            } else {
                setColor(12);
                cout << "No potions left!\n";
            }
        }
        else {
            attacked = true;
            setColor(8);
            cout << "You hesitate… opening yourself up!\n";
        }

        if (dragonHP <= 0) break;

        // DRAGON COUNTER (50% chance)
        if (attacked) {
            setColor(12);
            cout << "\n🐉 DRAGON REACTS!\n";
            resetColor();
            
            int counterChance = rand() % 2;

            if (counterChance == 1) {
                // STRIKE BACK!
                int attackType = rand() % 2;
                int damage;

                if (attackType == 0) {
                    damage = 15 + rand() % 6;
                    setColor(12);
                    cout << "Claws rake across your armor!\n";
                } else {
                    damage = 20 + rand() % 8;
                    setColor(13);
                    cout << "FLAMES ERUPT — FIRE BREATH!\n";
                }

                if (blocking) {
                    damage /= 2;
                    if (damage < 5) damage = 5;
                    setColor(10);
                    cout << "Shield holds! Damage halved.\n";
                }

                playerHP -= damage;
                cout << "You take " << damage << " damage!\n";
                playSound(400, 250);  // Pain grunt
                shakeScreen();
            }
            else {
                // DRAGON STAGGERS!
                int staggerText = rand() % 5;
                setColor(14);
                switch (staggerText) {
                case 0: typeText("The dragon STAGGERS backward, roaring in agony!"); break;
                case 1: typeText("The mighty beast FALLS to one knee, shaking the cavern!"); break;
                case 2: typeText("Dragon REELS, wings thrashing wildly in pain!"); break;
                case 3: typeText("Smoke billows from nostrils — it struggles to rise!"); break;
                case 4: typeText("DEAFENING bellow! The dragon stumbles heavily!"); break;
                }
                playSound(500, 400);  // Roar stagger
            }
            resetColor();
        }

        playerStamina += 5;
        if (playerStamina > 50) playerStamina = 50;

        waitForEnter();
    }

    // EPIC ENDING
    system("cls");
    setColor(12);
    cout << "\n\n          /\\_/\\\n";
    cout << "         / X X \\\n";
    cout << "        (   \"   )\n";
    cout << "         \\~(*)~/\n";
    cout << "          // \\ \\\n";
    resetColor();
    
    if (playerHP > 0) {
        setColor(10);
        typeText("THE DRAGON COLLAPSES IN THUNDEROUS DEFEAT!", 60);
        typeText("Smoke rises. Silence falls. VICTORY IS YOURS.", 50);
        typeText("You seize the Dragon Key from its hoard.", 40);
        dragonkey = true;
        playSound(1500, 800);  // Victory fanfare
    } else {
        setColor(12);
        typeText("YOUR VISION FADES TO BLACK...", 80);
        typeText("Flames consume you. The dragon triumphs.", 60);
        waitForEnter();
        gameover("SLAYEN BY THE DRAGON'S WRATH");
    }
    resetColor();
    waitForEnter();
}

void gameover(string whathappened){
  cout << whathappened;
  cout << "\n============ GAME OVER ============ [:(]";
  exit(1);
}


void room1(){
    options = nextmove("\n You entered the door followed a passage and found two doors and a torch at the middle \n1) Enter door 1 \n2) Enter door 2 \n3)Take the torch and enter door 1 \n4) Take the torch and enter door 2",4);
    if (options == 1){
        room2();
    };
    if (options == 2){
        room3();
    };
    if (options == 3){
       torch = true;
       room2();
    };
    if (options == 4){
       torch = true;
       room3(); 
    };
};

void room2(){
    options = nextmove("\n This room is so scary,There are many skull all over the place and a recently fallen knight. \n1) Keep moving. \n2) Take his sword and keep moving.",2);
    if (options == 2){
        sword = true;
    }
    options = nextmove("\n Hey!! look what i found a tresure chest. \n1) Keep moving. \n2) Open tresure chest.",2);
    if (options == 2){
        first_tresure = true;
        cout << "CONGRATS !!!!! YOU FOUND YOUR FIRST TRESURE  COINS + 10 [:)]";
        waitForEnter();

    }
    options = nextmove("\n Passed through tunnels and keep moving detemined to find a way out of here, i looked at my left and saw a rope. \n1) Pick the rope. \n2) Keep moving",2);
    if (options == 1){
        rope = true;
        
    };
    options = nextmove("\n Finally at the end of the road standing at the front of a very dark cave. \n1) Enter dark cave. \n2) Go back ",2);
    if (options == 1){
        while (!torch){
           options = nextmove("\n YOU NEED A TORCH TO ENTER CAVE \nFinally at the end of the road standing at the front of a very dark cave. \n1) Enter dark cave. \n2) Go get a torch.",2);
           if (options == 2){
              room1();
              break;
           };

        }
        
        options = nextmove("\n Am out of this dark cave at last. Look a guard is guarding that door, I need to go in there it might be a way out, I need to talk to him.\n1) Talk to the guard. \n2) Attack the guard",2); 
        if (options == 1){
           string n;
           cout << "\nYou: Hi i woke up today only to find myself in this dungeon, Can you please let me pass\n";
           waitForEnter();
           cout << "\nGuard: You are not the only one stranded here, But you get to decide if you survive or die here\n";
           waitForEnter();
           cout << "\nYou: How can i make it out?\n";
           waitForEnter();
           cout << "\nGuard: It's simple make the right choice\n";
           waitForEnter();
           cout << "\nYou: And what is the right choice now?\n";
           waitForEnter();
           cout << "\nGuard: This door will lead you to the tower of the sleeping dragon which you will find the dragon key with it you can open the dragon gate which is the only way out of here.\n";
           waitForEnter();
           cout << "\nYou: Thanks now can you please let me pass\n";
           waitForEnter();
           cout << "\nGuard: Ok but it will cost you 10 coins\n";
           waitForEnter();
           options = nextmove("\n1) Pay 10 coins. \n2) go back",2); 
           if (options == 1){
             if (tresurecount  >= 10){
                    tresurecount -= 10;
             }else{
                while (true){
                     options = nextmove("\nNot enough coins \n 1) Pay 10 coins. \n2) go back",2); 
                     if (options == 2){
                        room2();
                        break;
                     }
                };
                
             }
             
             cout << "\nGuard: Thank you, you can now pass GOOD LUCK!!\n";
             waitForEnter();
             room3();
           };
           if (options == 2){
            room2();
           };

        };
        
        if (options == 2){
             if(!sword){
                gameover("You attacked the armed guard without a wepon and died before you even had the chance to fight.");
             }
             string n;
             cout << "You attacked and killed the guard which caused an alarm, some other guards came out with their wepons\n";
             cout << "and got you arrested took your sword and throw you into an empty well.\n";
             waitForEnter();
             sword = false;
             if (!rope){
                gameover("You died of hunger while staying in the well for 20years without food or water");
             }
             cout << "press enter to climb back up with your rope.\n";
             waitForEnter();
             
             options = nextmove("\n You escaped the well with your rope an ran back to the door ,no one is guarding it now , the guard is gone!! , I still need to go in there it might be a way out.\n1) Enter the door",1); 
             if (options == 1){
                room3();
             } 
        };
    
    }; 



    if (options == 2){
        room1();
    };

};

void room3(){
   options = nextmove("\n Wow this tower is beautiful. Look i found another tresure chest. \n1) Keep moving. \n2) open chest.",2);
    if (options == 2){
        second_tresure =  true;
        cout << "\nCONGRATS  coins + 10\n";
    };
    options = nextmove("\n Hours climbing this tower i am really tired but the astonishing beauty of the tower keeps me going ,LOOK!! another chest. \n1) Keep moving. \n2) open chest.",2);
    if (options == 2){
        third_tresure =  true;
        cout << "\nCONGRATS coins + 10\n";
    };
    options = nextmove("\n Finally i am at the top of the tower. OHH NO not another guard \n1) Talk to guard. \n2) Attack.",2);
    if (options == 1){
      string n;
           cout << "\nYou: Hi i woke up today only to find myself in this dungeon, Can you please let me pass\n";
           waitForEnter();
           cout << "\nGuard: You are not the only one stranded here, But you get to decide if you survive or die here\n";
           waitForEnter();
           cout << "\nYou: How can i make it out?\n";
           waitForEnter();
           cout << "\nGuard: It's simple make the right choice\n";
           waitForEnter();
           cout << "\nYou: And what is the right choice now?\n";
           waitForEnter();
           cout << "\nGuard: This door will lead you into the chamber of the sleeping dragon where the dragon key dwells, the sleeping dragon is the one guarding the dragon key if you can take the key only then can you leave this place.\n";
           waitForEnter();
           cout << "\nYou: Thanks now can you please let me pass\n";
           waitForEnter();
           cout << "\nGuard: Ok but it will cost you 5 coins\n";
           waitForEnter();
           options = nextmove("\n1) Pay 5 coins. \n2) go back",2); 
           if (options == 1){
             if (tresurecount  >= 5){
                    tresurecount -= 5;
             }else{
                while (true){
                     options = nextmove("\nNot enough coins \n 1) Pay 5 coins. \n2) go back",2); 
                     if (options == 2){
                        room3();
                        break;
                     }
                };
                
             }
             
             options = nextmove("\n I have a shield i want to trade for 15 coins it might help you in your quest \n1) Buy shield. \n2) Not intrested",2); 
             if (options == 1){
             if (tresurecount  >= 15){
                    shield = true;
                    tresurecount -= 15;   
             }else{
              cout << "\nYou: I will love to buy your shield but i don't have enough money with me!\n";
              waitForEnter();
             }
            }
             
             
             cout << "\nGuard: Thank you, you can now pass, remember make the right choices and do not wake the sleeping dragon. GOOD LUCK!!\n";
             waitForEnter();
             sleepingdragon();
            }
    };
    if (options == 2){
      if(!sword){
                gameover("You attacked the armed guard without a wepon and died before you even had the chance to fight.");
             }
             string n;
             cout << "You attacked and killed the guard which caused an alarm, some other guards came out with their wepons\n";
             cout << "and got you arrested took your sword and throw you into an empty well.\n";
             waitForEnter();
             sword = false;
             if (!rope){
                gameover("You died of hunger while staying in the well for 20years without food or water");
             }
             cout << "press enter to climb back up with your rope.\n";
             waitForEnter();
             
             options = nextmove("\n You escaped the well with your rope an ran back to the door ,no one is guarding it now , the guard is gone!! , I still need to go in there it might be a way out.\n1) Enter the door",1); 
             if (options == 1){
                sleepingdragon();
             } 
    };
};


void sleepingdragon(){
options = nextmove("\n There is a sleeping dragon in the center of the room giving only a little space at the right and left. \nThe right path is full of skulls and bones.\nThe left path is full of tiny rocks and tree branches \n1) go right. \n2) go left.",2);
    if (options == 1){
        if(!shield){
             gameover("\nYou step on a weak skull and it broke into pieces, the sound woke the dragon and you immediately \nentered into a battle with the dragon without a shield and got burnt alive by the dragon's flame");
        };
        if(!sword){
             gameover("\nYou step on a weak skull and it broke into pieces, the sound woke the dragon and you immediately \nentered into a battle with the dragon without a sword and got squashed by the dragon's strength");
        };
         
        string i;
        cout << "\nYou step on a weak skull and it broke into pieces, the sound woke the dragon the dragon spot you and was angry, You draw out your sword ready for battle";
        cout << "\n PRESS ENTER TO ENTER BATTLE WITH THE DRAGON \n";
        waitForEnter();

        dragonFight();
        options = nextmove("\n Congrats you defeated the dragon now you can take the dragon key in peace \n1) Take dragon key. \n2) go to the dragon gate.",2);
       if (options == 1){
         dragonkey = true;
       };
      exitarea();
    };
    if (options == 2){
      options = nextmove("\n You sneak passed the slepping dragon peacefully and successfully reached the dragon key \n1) Take dragon key. \n2) go to the dragon gate.",2);
      if (options == 1){
         dragonkey = true;
       };
      exitarea();
       options = nextmove("\n You sneak passed the slepping dragon peacefully and successfully reached the dragon key \n1) Take dragon key. \n2) go to the dragon gate.",2);
      if (options == 1){
         dragonkey = true;
       };
    };
};

void exitarea(){
 options = nextmove("\n Finally i am at the end of the dongeon there is a big gate standing before me and it needs the dragon to open the gate reached the dragon gate \n1) open the gate with the dragon key.",1);
      if (options == 1){
         if (!dragonkey){
             gameover("You failed to retrieve the dragon key and the dragon gate took your soul");
         }
          
         cout << "\n======== You escaped the dungeon alive - game completed. ========= \n";
         string n;
         waitForEnter();
         exit(0);
       };
};



void maindoor(){
    
    options = nextmove("\n1) Examine stone \n2) Go back to sleep",2);

    if (options == 1){
         options = nextmove("\n Found a key!! \n1) Open the door \n2)Raise an alarm",2);
         if (options == 1){
           options = nextmove("\n You opened the door the guards were asleep!! there is an open door at the far left of the sleeping guards.\n1) Enter the door.  \n2) Wake the guards\n",2);
           if (options == 1){
               room1();
           };
          
           if (options == 2){
               gameover("You woke the bad guards and got executed");
           };
        
        };
         if (options == 2){
           gameover("Sorry you raised an alarm and the guards wake up and got you executed.");

         };

    }else if (options == 2){
        gameover("You went to sleep and got executed by the bad guards");

    }else{
     maindoor();
    };
};





