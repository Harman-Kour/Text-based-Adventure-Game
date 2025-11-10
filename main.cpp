#include <iostream>
#include <string>
#include <map>
#include <vector>
#include <fstream>
using namespace std;

// ---------- ITEM CLASS ----------
class Item {
public:
    string name;
    string description;

    Item(string n = "", string d = "") : name(n), description(d) {}
};

// ---------- LOCATION CLASS ----------
class Location {
public:
    string name;
    string description;
    map<string, Location*> exits;
    vector<Item> items;
    string npc;

    Location(string n = "", string d = "", string npcName = "")
        : name(n), description(d), npc(npcName) {}

    void describe() {
        cout << "\nYou are at " << name << ".\n" << description << endl;

        if (!npc.empty())
            cout << "You see " << npc << " here.\n";

        if (!items.empty()) {
            cout << "Items available: ";
            for (auto &i : items)
                cout << i.name << " ";
            cout << endl;
        }

        cout << "Exits: ";
        for (auto &exit : exits)
            cout << exit.first << " ";
        cout << endl;
    }
};

// ---------- PLAYER CLASS ----------
class Player {
public:
    string name;
    Location *currentLocation;
    vector<Item> inventory;

    Player(string n = "Player") : name(n), currentLocation(nullptr) {}

    void move(string direction) {
        if (currentLocation->exits.count(direction)) {
            currentLocation = currentLocation->exits[direction];
            currentLocation->describe();
        } else {
            cout << "You can't go that way!\n";
        }
    }

    void pickItem(string itemName) {
        bool found = false;
        for (size_t i = 0; i < currentLocation->items.size(); ++i) {
            if (currentLocation->items[i].name == itemName) {
                inventory.push_back(currentLocation->items[i]);
                cout << "You picked up " << itemName << ".\n";
                currentLocation->items.erase(currentLocation->items.begin() + i);
                found = true;
                break;
            }
        }
        if (!found)
            cout << "No such item here.\n";
    }

    void showInventory() {
        if (inventory.empty())
            cout << "Your inventory is empty.\n";
        else {
            cout << "Inventory: ";
            for (auto &i : inventory)
                cout << i.name << " ";
            cout << endl;
        }
    }

    void talk() {
        if (!currentLocation->npc.empty())
            cout << currentLocation->npc << " says: 'Stay safe on your adventure!'\n";
        else
            cout << "There’s no one to talk to here.\n";
    }

    void saveGame() {
        ofstream file("save.txt");
        if (file.is_open()) {
            file << currentLocation->name << endl;
            for (auto &item : inventory)
                file << "ITEM " << item.name << endl;
            file.close();
            cout << "Game saved successfully!\n";
        } else
            cout << "Error saving game.\n";
    }

    void loadGame(Location *forest, Location *cave, Location *village, Location *lake) {
        ifstream file("save.txt");
        if (file.is_open()) {
            string line;
            getline(file, line);
            if (line == "Forest") currentLocation = forest;
            else if (line == "Cave") currentLocation = cave;
            else if (line == "Village") currentLocation = village;
            else if (line == "Lake") currentLocation = lake;

            inventory.clear();
            while (getline(file, line)) {
                if (line.rfind("ITEM ", 0) == 0) {
                    string itemName = line.substr(5);
                    inventory.push_back(Item(itemName, "Restored item"));
                }
            }
            file.close();
            cout << "Game loaded successfully!\n";
            currentLocation->describe();
        } else
            cout << "No saved game found.\n";
    }
};

// ---------- MAIN FUNCTION ----------
int main() {
    // Create locations
    Location forest("Forest", "Tall trees surround you. Birds are chirping.", "Old Hermit");
    Location cave("Cave", "A dark and damp cave. You hear dripping water.");
    Location lake("Lake", "A peaceful lake reflecting the sunlight.");
    Location village("Village", "A small village with friendly people.");

    // Connect locations
    forest.exits["north"] = &cave;
    forest.exits["east"] = &lake;
    cave.exits["south"] = &forest;
    lake.exits["west"] = &forest;
    forest.exits["west"] = &village;
    village.exits["east"] = &forest;

    // Add items
    forest.items.push_back(Item("Stick", "A sturdy wooden stick."));
    cave.items.push_back(Item("Stone", "A shiny gray stone."));
    lake.items.push_back(Item("Bottle", "An empty glass bottle."));
    village.items.push_back(Item("Map", "A map of nearby areas."));

    // Create player
    Player player("Hero");
    player.currentLocation = &forest;

    // Welcome message
    cout << "Welcome, " << player.name << ", to the Adventure Game!\n";
    cout << "Type commands like:\n"
         << "➡ move <direction> | pick <item> | talk | inventory | save | load | quit\n";

    player.currentLocation->describe();

    string command, argument;

    while (true) {
        cout << "\n> ";
        cin >> command;

        if (command == "move") {
            cin >> argument;
            player.move(argument);
        } else if (command == "pick") {
            cin >> argument;
            player.pickItem(argument);
        } else if (command == "talk") {
            player.talk();
        } else if (command == "inventory") {
            player.showInventory();
        } else if (command == "save") {
            player.saveGame();
        } else if (command == "load") {
            player.loadGame(&forest, &cave, &village, &lake);
        } else if (command == "quit") {
            cout << "Thanks for playing, adventurer!\n";
            break;
        } else {
            cout << "Unknown command.\n";
        }
    }

    return 0;
}
