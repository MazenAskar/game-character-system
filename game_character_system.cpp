#include <iostream>
#include <string>
#include <memory>
#include <vector>

// ============================================================
//  PATTERN 1: PROTOTYPE
//  Base Character class with clone() interface
// ============================================================

class Character {
protected:
    std::string name;
    int health;
    int attackPower;
    std::string type;

public:
    Character(const std::string& name, int health, int attackPower, const std::string& type)
        : name(name), health(health), attackPower(attackPower), type(type) {}

    virtual ~Character() = default;

    // Prototype: each subclass clones itself
    virtual std::unique_ptr<Character> clone() const = 0;

    virtual void display() const {
        std::cout << "[" << type << "] " << name
                  << " | HP: " << health
                  << " | ATK: " << attackPower << "\n";
    }

    void setName(const std::string& n) { name = n; }
    std::string getName() const { return name; }
    std::string getType() const { return type; }
};

// ---- Concrete Characters (Prototype participants) ----

class Warrior : public Character {
public:
    Warrior(const std::string& name = "Warrior", int hp = 150, int atk = 40)
        : Character(name, hp, atk, "Warrior") {}

    std::unique_ptr<Character> clone() const override {
        return std::make_unique<Warrior>(*this);   // deep copy via copy-constructor
    }
};

class Mage : public Character {
public:
    Mage(const std::string& name = "Mage", int hp = 90, int atk = 80)
        : Character(name, hp, atk, "Mage") {}

    std::unique_ptr<Character> clone() const override {
        return std::make_unique<Mage>(*this);
    }
};

class Archer : public Character {
public:
    Archer(const std::string& name = "Archer", int hp = 110, int atk = 60)
        : Character(name, hp, atk, "Archer") {}

    std::unique_ptr<Character> clone() const override {
        return std::make_unique<Archer>(*this);
    }
};


// ============================================================
//  PATTERN 2: FACTORY METHOD
//  CharacterFactory hierarchy — subclasses decide which
//  Character type to instantiate.
// ============================================================

class CharacterFactory {
public:
    virtual ~CharacterFactory() = default;
    // Factory Method
    virtual std::unique_ptr<Character> createCharacter(const std::string& name) const = 0;
};

class WarriorFactory : public CharacterFactory {
public:
    std::unique_ptr<Character> createCharacter(const std::string& name) const override {
        return std::make_unique<Warrior>(name);
    }
};

class MageFactory : public CharacterFactory {
public:
    std::unique_ptr<Character> createCharacter(const std::string& name) const override {
        return std::make_unique<Mage>(name);
    }
};

class ArcherFactory : public CharacterFactory {
public:
    std::unique_ptr<Character> createCharacter(const std::string& name) const override {
        return std::make_unique<Archer>(name);
    }
};


// ============================================================
//  PATTERN 3: SINGLETON
//  GameManager — exactly one instance manages the session.
// ============================================================

class GameManager {
private:
    int score;
    int wave;
    std::vector<std::unique_ptr<Character>> activeCharacters;

    // Private constructor — no one can create this directly
    GameManager() : score(0), wave(1) {
        std::cout << "[GameManager] Session started.\n";
    }

    // Delete copy & move to enforce single instance
    GameManager(const GameManager&) = delete;
    GameManager& operator=(const GameManager&) = delete;

public:
    // Lazy-initialized singleton accessor
    static GameManager& getInstance() {
        static GameManager instance;   // created once, destroyed at program exit
        return instance;
    }

    void addCharacter(std::unique_ptr<Character> ch) {
        std::cout << "  + Added " << ch->getName() << " (" << ch->getType() << ") to the game.\n";
        activeCharacters.push_back(std::move(ch));
    }

    void addScore(int points) { score += points; }
    void nextWave()           { ++wave; }

    void showStatus() const {
        std::cout << "\n=== Game Status | Wave " << wave
                  << " | Score: " << score << " ===\n";
        for (const auto& ch : activeCharacters)
            ch->display();
        std::cout << std::string(45, '=') << "\n\n";
    }
};


// ============================================================
//  MAIN — demonstrates all three patterns together
// ============================================================

int main() {
    std::cout << "====  Game Character System  ====\n\n";

    // ---- Factory Method: create characters via factories ----
    std::cout << "-- Creating characters via Factory --\n";
    WarriorFactory wf;
    MageFactory    mf;
    ArcherFactory  af;

    auto warrior = wf.createCharacter("Thorin");
    auto mage    = mf.createCharacter("Gandalf");
    auto archer  = af.createCharacter("Legolas");

    warrior->display();
    mage->display();
    archer->display();
    std::cout << "\n";

    // ---- Prototype: clone an existing character ----
    std::cout << "-- Cloning characters via Prototype --\n";
    auto warriorClone = warrior->clone();
    warriorClone->setName("Thorin-Clone");

    auto mageClone = mage->clone();
    mageClone->setName("Gandalf-Clone");

    warriorClone->display();
    mageClone->display();
    std::cout << "\n";

    // ---- Singleton: register everything with GameManager ----
    std::cout << "-- Registering with GameManager (Singleton) --\n";
    GameManager& gm = GameManager::getInstance();

    gm.addCharacter(std::move(warrior));
    gm.addCharacter(std::move(mage));
    gm.addCharacter(std::move(archer));
    gm.addCharacter(std::move(warriorClone));
    gm.addCharacter(std::move(mageClone));

    gm.addScore(500);
    gm.showStatus();

    // Advance wave, add score, verify same singleton instance
    gm.nextWave();
    gm.addScore(300);

    // Confirm it's the same instance
    GameManager& gm2 = GameManager::getInstance();
    gm2.addScore(200);   // total should be 1000
    gm2.showStatus();

    std::cout << "Same instance? " << (&gm == &gm2 ? "YES" : "NO") << "\n";

    return 0;
}
