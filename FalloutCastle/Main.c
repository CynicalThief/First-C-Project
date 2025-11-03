#include<stdio.h>
#include<time.h>
#include<stdlib.h>

//This is for cutscenes
void intro();
void tavern_intro();
void tavern_dialogue();
void arms_dealer_dialogue();
void arms_dealer_dialogue01();
void shop_dialogue();
void guard_dialogue();
void castle_cutscene();

//NPC - Template_Library

//Damage - Template_Library

struct limb_health {
    int head;
    int total_head;
    int body;
    int total_body;
    int arms;
    int total_arms;
    int legs;
    int total_legs;
};

//LIMB HEALTH CALC = l1 to l4 (ex; l1 = int head/int total head), then T= total_health * (l1 + l2 + l3 + l4) / 4
struct NPC{
    char name_value[20];
    int health_value;
    int total_health;
    int armor_value;
    int speed_value;
    int attack_value;
    struct limb_health limb_target_value[200];
    int cash_dropped;
};

struct player {
    char name[50];
    int health;
    int max_health;
    int defense;
    int speed;
};

struct player protagonist() {
    struct player Bob = {"Bob", 30, 30, 0, 0};
    return Bob;
}

struct item {
    char name[50];
    int quantity;
    int power;
};


//Weapon - Template_Library
struct ammo{
    int nclip;
    int bullets;
    int max_bullets;
};

struct ranged_weapon{
    char name_value[20];
    char description[200];
    int damage_value;
    char ammo_type[20];
    struct ammo clip;
    int speed_value;
    int cost;
};

struct melee_weapon{
    char name_value[20];
    char description[200];
    int damage_value;
    int speed_value;
    int cost;
};

// ranged weapons ptrs, see text for demo
struct ranged_weapon gun1; //basically, future matt, how this works is that we use struct ranged_weapon to indicate we want a blueprint. gun1 is the manufacturer, then when we declare that gun1 = pistol(), we say that "Hey, build pistol with the ranged_weapon struct template, now we can use it globally.". -XOXO past matt
struct ranged_weapon gun2;
struct ranged_weapon gun3;
struct ranged_weapon gun4;
struct ranged_weapon gun5;
// melee weapons ptrs
struct melee_weapon melee1;
struct melee_weapon melee2;
struct melee_weapon melee3;
struct melee_weapon melee4;
// NPC ptrs
struct NPC enemy1;
struct NPC enemy2;
struct NPC enemy3;
//item
struct item item1;
struct item item2;
struct item item3;
struct item item4;


//map
void map();
char map_use();


//NPC-list
struct NPC Enemy_Bandit();
struct NPC Enemy_Mutant_mongrels();
struct NPC Enemy_Mad_men();

//BOSS - list
struct NPC Boss_Bridge_keeper();
struct NPC Boss_Mutant_Werewolf_Miranda();
struct NPC Boss_Jobal();

//Weapon - list
//-------RANGED----------
struct ranged_weapon Pistol();
struct ranged_weapon Sniper_rifle();
struct ranged_weapon Shotgun();
struct ranged_weapon SMG();
struct ranged_weapon Bazooka();

//-------MELEE------------
struct melee_weapon Knife();
struct melee_weapon Hardy_bat();
struct melee_weapon Katana();
struct melee_weapon Power_hammer();

//------ITEM-----------------
struct item medkit();
struct item grenade();
struct item shield();
struct item flashbang();

//----------AI-------------
int AI();

void library_ofstuf() {
    //global shit
    gun1 = Pistol();
    gun2 = Sniper_rifle();
    gun3 = Shotgun();
    gun4 = SMG();
    gun5 = Bazooka();
    /////////////////
    melee1 = Knife();
    melee2 = Hardy_bat();
    melee3 = Katana();
    melee4 = Power_hammer();
    /////////////////
    enemy1 = Enemy_Bandit();
    enemy2 = Enemy_Mutant_mongrels();
    enemy3 = Enemy_Mad_men();
    /////////////////
    item1 = medkit();
    item2 = grenade();
    item3 = shield();
    item4 = flashbang();
    ////////////////
}

//=============================================================================
 

// main storyline right here
int main() {
    library_ofstuf();
    //inventory
    int currency = 0;
    struct ranged_weapon player_gun[1];
    struct melee_weapon player_melee[1];
    struct item player_consumables[4];
    //
    srand(time(NULL));
    char intro_choice;
    char tavern_choice;
    char arms_dealer_choice;
    char arms_dealer_weaponchoice;
    char arms_dealerranged;
    //main shit right here
    intro();
    scanf("%c", &intro_choice);
    if (intro_choice == 'A' || intro_choice == 'a') {
        printf("===================================================\n");
        printf("You: Yeah.. I took the handgun..\n");
        player_gun[0] = gun1; 
    } else if (intro_choice == 'B' || intro_choice == 'b') {
        printf("===================================================\n");
        printf("You: Actually, I took the shield..\n");
    } else if (intro_choice == 'C' || intro_choice == 'c'){
        printf("===================================================\n");
        printf("You: No.. I took the medkit..\n");
        player_consumables[0] = item1; 
    } else if (intro_choice == 'D' || intro_choice == 'd'){
        printf("===================================================\n");
        printf("You: I took the flashbangs...\n");
    }
    getchar();
    printf("===================================================\n");
    tavern_intro();
    scanf("%c", &tavern_choice);
    getchar();
    if (tavern_choice == 'A' || tavern_choice == 'a') {
        printf("===================================================\n");
        tavern_dialogue();
    } else if (tavern_choice == 'B' || tavern_choice == 'b') {
        printf("===================================================\n");
        arms_dealer_dialogue();
        do{
            printf("=========================================================================================\n");
            printf("A. Barter.\nB. Talk about his business.\nC. Inquire about Jobal's whereabouts.\nD. Talk about his tribe.\nE. Leave\n");
            printf("I..");
            scanf("%c", &arms_dealer_choice);
            getchar();
            arms_dealer_dialogue();
            if (arms_dealer_choice == 'A' || arms_dealer_choice == 'a') {
                arms_dealer_dialogue01();
                scanf("%c", &arms_dealer_weaponchoice);
                getchar();
                do{
                    if (arms_dealer_weaponchoice == 'A' || arms_dealer_weaponchoice == 'a') {
                        printf("=========================================================================================\n");
                            printf(">Arms dealer: Finest guns of this dump\n");
                            printf("<ARM'S DEALER SURPLUS | Your Rubles: %d>\n", currency);
                            printf("<%s | %s | Damage: %d | Ammo type: %s | Speed: %d | Cost: %d Rubles>\n",gun1.name_value, gun1.description, gun1.damage_value, gun1.ammo_type, gun1.speed_value, gun1.cost);
                            printf("<%s | %s | Damage: %d | Ammo type: %s | Speed: %d | Cost: %d Rubles>\n",gun2.name_value, gun2.description, gun2.damage_value, gun2.ammo_type, gun2.speed_value, gun2.cost);
                            printf("<%s | %s | Damage: %d | Ammo type: %s | Speed: %d | Cost: %d Rubles>\n",gun3.name_value, gun3.description, gun3.damage_value, gun3.ammo_type, gun3.speed_value, gun3.cost);
                            printf("<%s | %s | Damage: %d | Ammo type: %s | Speed: %d | Cost: %d Rubles>\n",gun4.name_value, gun4.description, gun4.damage_value, gun4.ammo_type, gun4.speed_value, gun4.cost);
                            printf("<%s | %s | Damage: %d | Ammo type: %s | Speed: %d | Cost: %d Rubles>\n", gun5.name_value, gun5.description, gun5.damage_value, gun5.ammo_type, gun5.speed_value, gun5.cost);
                            printf("Make your own purchase: ");
                            scanf("%c", &arms_dealerranged);
                        }
                }while(arms_dealer_weaponchoice != 'C' && arms_dealer_weaponchoice != 'c');
            }
        }while(arms_dealer_choice != 'D');
    }
}

//===================================================================




//Inventory

void Openinv(struct item inv[], int size) {
    printf("Inventory: /n");
    for (int i = 0; i <= size ; i++) {
        printf("%d. %s x%d | Power: %d\n", i, inv[i].name , inv[i].quantity, inv[i].power ); //we stopped here lol, btw do while is good for battles
    }
}

void weaponInv() {
   
}

void InvSystem() {
    int choice = '\0';
    struct player data;
    do{
    printf("Name: %s\n", data.name);
    printf("Health: %s\n", data.health);
    printf("Option: A. Access inventory.\nB. Access equipped weapons\nC. Access equipped armor\nD. Access map.\nE. Leave.\nCommand: \n");
    scanf("%c",&choice);
    if (choice == 'A') {
        
    } else if (choice == 'B') {

    }
    } while (choice != 'E');
}






// defined weapons
//RANGED WEAPONS
struct ranged_weapon Pistol() {
    struct ranged_weapon pistol = {"Pistol", "Your trusty pocket sized defender, chambered in 9mm.", 2, "9mm", {4, 6, 6}, 4, 12};
    return pistol;
}
struct ranged_weapon Sniper_rifle() {
    struct ranged_weapon rifle = {"Sniper rifle", "A powerful long range rifle, with a downside that it needs aiming, chambered in 50 cal.", 10, "50 cal.", {2, 4, 4}, 2, 30};
    return rifle;
}
struct ranged_weapon Shotgun() {
    struct ranged_weapon shotty = {"Pump-action shotgun", "A powerful close ranged weapon, chambered in 12 gauge.", 8, "12 Gauge", {3, 6, 6}, 3, 22};
    return shotty;
}
struct ranged_weapon SMG() {
    struct ranged_weapon smg = {"Grease gun", "A cheap metal stamped submachine gun of the apocalypse, chambered in 45 ACP.", 1, "45 ACP", {3, 30, 30}, 5, 26};
    return smg;
}
struct ranged_weapon Bazooka() {
    struct ranged_weapon rpg = {"Bazooka", "The father of mayhem, reign destruction to your enemies, uses HE missiles.", 20, "HE missile", {2, 1, 1}, 2, 40};
}
//MELEE WEAPONS
struct melee_weapon Knife() {
    struct melee_weapon knife= {"Combat knife","Your trusty combat knife, good for cutting apples and fingers.",  6, 4, 12};
    return knife;
}
struct melee_weapon Hardy_bat() { 
    struct melee_weapon bat = {"Metal bat", "A bat made from hard aliminium, can give someones a concussion and head trauma.", 8, 3, 15};
    return bat;
}
struct melee_weapon Katana() {
    struct melee_weapon katana = {"Steel-lapped Katana", "A katana made from steel scrap, through blacksmithing techniques its almost comparable to the real thing.", 7, 5, 18};
    return katana;
}
struct melee_weapon Power_hammer() {
    struct melee_weapon hammer = {"Power hammer", "A big sledgehammer infused with a prototype energy generator. Destroy skulls and fries their brains.", 15, 3, 22};
    return hammer;
}



// defined NPC's
struct NPC Enemy_Bandit() {
    struct NPC bandit = {"Bandit", 25, 25, 30, 2, 5, {30, 30, 60, 60, 45, 45, 45, 45}, 16};
    return bandit;
}
struct NPC Enemy_Mutant_mongrels() {
    struct NPC Mongrel = {"Mutated Mongrel",18, 18, 0, 4, 8, {25, 25, 45, 45, 30, 30, 30, 30}, 10};
    return Mongrel;
}
struct NPC Enemy_Mad_men() {
    struct NPC madmen = {"Insane Lunatic",20, 20, 40, 4, 6, {28, 28, 50, 50, 44, 44, 44, 44}, 20};
}

// defined itemss
struct item medkit() {
    struct item health_stim = {"Health stim", 0, 10};
    return health_stim;
}
struct item grenade() {
    struct item bomb = {"Frag grenade", 0, 14};
    return bomb;
}
struct item shield() {
    struct item tem_shield = {"Scrap shield", 0, 3};
    return tem_shield;
}
struct item flashbang() {
    struct item flash = {"Flash bang", 0, 5};
    return flash;
}


//Ai
int rng() {
    int rng = 0;
    rng = (rand() % 2 + 1);
    return rng;
}

int AI() {
    int generator = 0;
    generator = (rand() % 4) + 1;
    if (generator == 1) {
        //attack, takes in their attack attribute from their defined struct then uses it to subtract player health
    } else if (generator == 2) {
        //defend (raise defense by 2 points), adds it to their defense pts attribute
    } else if (generator == 3) {
        //evade, decreases player attack damage to 0 temporarily, simulating they miss their shot
    } else if (generator == 4) {
        //fucks up, either miss their shot in scene, decreases their base attack by 0 temporarily.
    }
}

//battle sequence
int battle() {

}

//=======================================================================================

// cutscenes
void intro() {
    printf("==================================Chapter 1==============================================\n");
    printf("You awaken to find that your carriage had dropped you into your destination, Dogtown.\n");
    printf("This place was once a mining town.. now just a shanty filled with all sorts of filth..\n");
    printf("The stench of decay and shit-ridden gutters of the street hit you hard. Almost making you vomit out of disgust.\n");
    printf("You held back that feeling, kept yourself together, you have one mission in mind: Storm the castle and kill Jobal. That bastard who massacred your village.\n");
    printf("However, you tried to remember what you took before you left..\n");
    printf("'Hmm.. I took my trusty knife.. backpack.. canteen.. and map.. but what did my driver gave me?..' You ruffled your hair, what did he gave me?.. hmm, lets try to remember..\n");
    printf("=========================================================================================\n");
    printf("\nMake your choice, decide what your driver gave you:\n");
    printf("1. 9mm handgun - '2 clips, take it or leave it.'\n2. Scrap shield - 'Protects ya only a bit, but should absorb some strikes.'\n3. Medkit - 'This outa ease future pains.. but not past ones..'\n4. Flashbang - 'Useful if you blind targets..'\n");
    printf("I took... ");
}
void tavern_intro() {
    printf("As you scour around dogtown, you happen to find yourself upon a tavern.\n");
    printf("It was a big concrete building, so far as you can say that these people do have respect for socail gus.\n");
    printf("As you step throught the door, some of the customers looked at you up and down, gauging you already.\n");
    printf("As quickly as your gaze met, they quickly went back to what they were doing. Bartering, chattering and gambling.\n");
    printf("Your eyes are suddenly drawn to 2 figures, the ever so big burly yet friendly looking bartender.\n");
    printf("And that arms dealer, surrounded by prostitutes and guns and all sort of mayhem money can buy.\n");
    printf("=========================================================================================\n");
    printf("Make your choice: \n");
    printf("A. Converse with the bartender.\nB. Converse with the arms dealer.\nC. Go to the bathroom.\nD. Go outside\n");
    printf("I...");
}
void tavern_dialogue() {
    printf("You make your way to the bartender..\n");
    printf("His eyes flicked at you, seeing your outfit and mannerism, he concluded that you're not a native to this tow.\n");
    printf("> Bartender: Hello there friend! What can I get you? Beer? Moonshine? Directions?\n");
    printf("> Bartender: My name is Brad, Brad the bartender! I keep on forgetting to introduce my name firsst..\n");
    printf("=========================================================================================\n");
    printf("Make your next choice: \n");
    printf("A. Barter\nB. Talk about the town.\nC. Inquire about Jobal's whereabouts.\nD. Inquire about the arms dealer.\nE. Leave\n");
    printf("I...");
}
void arms_dealer_dialogue() {
    printf("=========================================================================================\n");
    printf("You nervouly walked toward the arms dealer..\n");
    printf("His goons blocked your path, thinking you'd be a nuisance than customer.\n");
    printf("> Arms dealer: Let da man through, I can sense his good spirit.");
    printf("Hiss goons obliged, moving clear from your path.\n");
    printf("The arms dealer rubbed his hand, already seeing that you're a serious man and not a drunkard.\n");
    printf("> Arms dealer: Ahh, maowe. A real man. Good man too. Say, what business are we talking? Guns? bombs?\n");
}
void arms_dealer_dialogue01() {
    printf("=========================================================================================\n");
    printf(
    "> Arms dealer: Business? Now we talking.\n"
    "> Arms dealer: So, what are we talking? Swords? Guns?\n"
    "> Arms dealer: Browse da armory if ya want.\n"
    "The arms dealer signals to one of his goons, to open the armory cabinet near him.\n"
    "You are greeted with an array of weapons. So much carnage with a price.\n"
    "A. Let's see melee.\nB. Let's see guns.\nC. Go back.\n"
    );
}

/*--------------------TO DO LIST-------------------------------
- Use 2d arrays for a map
- inventory sssystem
- we already made some pointer
- battle sequence func
- AI(WIP)
- STORY (WIP)
- Bosses (WIP) 
*/