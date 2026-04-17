#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// A simple XOR encryption key
// If a user tries to open the save file in a text editor, it will look like gibberish.
const char ENCRYPTION_KEY = 'G'; 

class Player {
private:
    string name;
    int health;
    float x_coord;
    float y_coord;
    vector<string> inventory;

    // Helper function to encrypt/decrypt data
    // XORing twice with the same key returns the original character
    string xorEncryptDecrypt(const string& input) {
        string output = input;
        for (size_t i = 0; i < input.size(); i++) {
            output[i] = input[i] ^ ENCRYPTION_KEY;
        }
        return output;
    }

public:
    // Constructor
    Player(string n = "Unknown", int h = 100, float x = 0.0f, float y = 0.0f) 
        : name(n), health(h), x_coord(x), y_coord(y) {}

    void addItem(const string& item) {
        inventory.push_back(item);
        cout << "Added '" << item << "' to inventory.\n";
    }

    void displayState() {
        cout << "\n=== PLAYER STATUS ===\n";
        cout << "Name:    " << name << "\n";
        cout << "Health:  " << health << "/100\n";
        cout << "Coords:  (" << x_coord << ", " << y_coord << ")\n";
        cout << "Inventory:\n";
        if (inventory.empty()) {
            cout << "  - (Empty)\n";
        } else {
            for (size_t i = 0; i < inventory.size(); i++) {
                cout << "  " << i + 1 << ". " << inventory[i] << "\n";
            }
        }
        cout << "=====================\n\n";
    }

    // --- FILE HANDLING: WRITE ---
    bool saveGame(const string& filename) {
        // 1. Serialize data into a single string stream
        stringstream ss;
        ss << name << "\n" << health << "\n" << x_coord << "\n" << y_coord << "\n";
        ss << inventory.size() << "\n";
        for (const string& item : inventory) {
            ss << item << "\n";
        }

        // 2. Encrypt the data string
        string encryptedData = xorEncryptDecrypt(ss.str());

        // 3. Write to file in binary mode to prevent text formatting issues
        ofstream outFile(filename, ios::binary);
        if (!outFile) {
            cerr << "Error: Could not open file for writing.\n";
            return false;
        }

        outFile.write(encryptedData.c_str(), encryptedData.size());
        outFile.close();
        
        cout << "Game saved successfully to " << filename << "\n";
        return true;
    }

    // --- FILE HANDLING: READ ---
    bool loadGame(const string& filename) {
        // 1. Open file in binary mode and read to the end
        ifstream inFile(filename, ios::binary | ios::ate);
        if (!inFile) {
            cerr << "Error: Save file not found.\n";
            return false;
        }

        // Get file size and read the contents into a string
        streamsize size = inFile.tellg();
        inFile.seekg(0, ios::beg);
        string fileContents(size, ' ');
        if (inFile.read(&fileContents[0], size)) {
            // 2. Decrypt the data (XOR again with the same key)
            string decryptedData = xorEncryptDecrypt(fileContents);

            // 3. Parse the decrypted string back into variables
            stringstream ss(decryptedData);
            
            getline(ss, name);
            ss >> health >> x_coord >> y_coord;
            
            size_t inventorySize;
            ss >> inventorySize;
            ss.ignore(); // Ignore the newline character after the number

            inventory.clear();
            for (size_t i = 0; i < inventorySize; i++) {
                string item;
                getline(ss, item);
                inventory.push_back(item);
            }
            
            cout << "Game loaded successfully from " << filename << "\n";
            return true;
        }
        
        return false;
    }

    // Functions to simulate gameplay
    void takeDamage(int damage) { health = max(0, health - damage); }
    void movePlayer(float x, float y) { x_coord += x; y_coord += y; }
};

int main() {
    const string SAVE_FILE = "savegame.sav";
    Player p1;
    int choice;

    do {
        cout << "--- GAME MENU ---\n";
        cout << "1. Create New Player\n";
        cout << "2. View Player Stats\n";
        cout << "3. Simulate Gameplay (Move, Take Damage, Find Loot)\n";
        cout << "4. Save Game\n";
        cout << "5. Load Game\n";
        cout << "6. Exit\n";
        cout << "Choose an option: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        cin.ignore(); // Clear newline buffer

        switch (choice) {
            case 1: {
                string name;
                cout << "Enter player name: ";
                getline(cin, name);
                p1 = Player(name, 100, 0.0f, 0.0f);
                cout << "New player created!\n";
                break;
            }
            case 2:
                p1.displayState();
                break;
            case 3:
                cout << "Moving player (+10.5x, -5.0y)...\n";
                p1.movePlayer(10.5f, -5.0f);
                cout << "Player stepped on a trap! Taking 15 damage...\n";
                p1.takeDamage(15);
                p1.addItem("Health Potion");
                p1.addItem("Iron Sword");
                break;
            case 4:
                p1.saveGame(SAVE_FILE);
                break;
            case 5:
                p1.loadGame(SAVE_FILE);
                break;
            case 6:
                cout << "Exiting system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
