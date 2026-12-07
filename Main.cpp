#include <iostream>
#include <string>
#include <stdexcept>

#include "Attributes/Attributes.h"
#include "Races/Races.h"
#include "Classes/Classes.h"

/*******************************************************************/
struct CharacterStats {
    int health = 100;
    int stamina = 100;
    int mana = 100;

    double defense = 10.00;
    double evasion = 7.00;
    double magicResistance = 7.00;
    double experience = 0.00;
};
/*******************************************************************/
class Character {
private:
    Attributes characterAttributes;
    Races::Race selectedRace;
    CharacterClasses::CharacterClass selectedClass;
    std::string characterName;

    CharacterStats characterStats;

    void applyRaceBonuses();
    void applyClassBonuses();
    void calculateStats();

public:
    Character(
        const Attributes& attributeCatalog,
        const Races::Race& race,
        const CharacterClasses::CharacterClass& characterClass,
        const std::string& name ):

        characterAttributes(attributeCatalog),
        selectedRace(race),
        selectedClass(characterClass),
        characterName(name) {

        applyRaceBonuses();
        applyClassBonuses();
        calculateStats();
    }

    const Attributes& getAttributes() const {
        return characterAttributes;
    }

    const Races::Race& getRace() const {
        return selectedRace;
    }

    const CharacterClasses::CharacterClass& getCharacterClass() const {
        return selectedClass;
    }

    const std::string& getName() const {
        return characterName;
    }

    const CharacterStats& getStats() const {
        return characterStats;
    }
};

    void Character::applyRaceBonuses() {
        for (const auto& currentAttribute : characterAttributes.getAllAttributes()) {
            characterAttributes.setAttribute(
                currentAttribute.name,
                selectedRace.raceAttributeValues.at(currentAttribute.name)
            );
        }
    }

    void Character::applyClassBonuses() {
        for (const auto& currentAttribute : characterAttributes.getAllAttributes()) {
            characterAttributes.setAttribute(
                currentAttribute.name,
                characterAttributes.getAttribute(currentAttribute.name) +
                selectedClass.classAttributeBonuses.at(currentAttribute.name)
            );
        }
    }

    void Character::calculateStats() {

        int vitality = characterAttributes.getAttribute("Vitality");
        int agility = characterAttributes.getAttribute("Agility");
        int intelligence = characterAttributes.getAttribute("Intelligence");
        int strength = characterAttributes.getAttribute("Strength");

        characterStats.health = vitality * 10;
        characterStats.stamina = agility * 10;
        characterStats.mana = intelligence * 10;

        double effectiveStrength;

        effectiveStrength = (strength <= 40) ? strength :
        (strength <= 60) ? 40 + (strength - 40) * 0.6 :
        (strength <= 100) ? 52 + (strength - 60) * 0.3 : 64;

        if (effectiveStrength < 10) {
            effectiveStrength = 10;
        }

        characterStats.defense = 10 + ((60 * (effectiveStrength - 10)) / 54);
        characterStats.evasion = agility * 0.7;
        characterStats.magicResistance = intelligence * 0.7;
    }
/*******************************************************************/
class CharacterDisplay {
public:
    void display(const Character& character);
};

    void CharacterDisplay::display(const Character& character) {
        std::cout << "\n==============================================\n";
        std::cout << "                 CHARACTER IDENTITY\n";
        std::cout << "==============================================\n\n";

        std::cout << "  Name  : " << character.getName() << '\n';
        std::cout << "  Race  : " << character.getRace().raceName << '\n';
        std::cout << "  Class : " << character.getCharacterClass().className << '\n';

        std::cout << "\n==============================================\n";
        std::cout << "                   ATTRIBUTES\n";
        std::cout << "==============================================\n\n";

        int attributeIndex = 1;

        for (const auto& currentAttribute : character.getAttributes().getAllAttributes()) {
            std::cout << "  [" << attributeIndex << "] "
                << currentAttribute.name << " : "
                << currentAttribute.value << '\n';

            attributeIndex++;
        }

        std::cout << "\n==============================================\n";
        std::cout << "                 CHARACTER STATS\n";
        std::cout << "==============================================\n\n";

        const CharacterStats& characterStats = character.getStats();

        std::cout << "  Health           : " << characterStats.health << '\n';
        std::cout << "  Stamina          : " << characterStats.stamina << '\n';
        std::cout << "  Mana             : " << characterStats.mana << '\n';
        std::cout << "  Defense          : " << characterStats.defense << '\n';
        std::cout << "  Evasion          : " << characterStats.evasion << "%\n";
        std::cout << "  Magic Resistance : " << characterStats.magicResistance << "%\n";
        std::cout << "  Experience       : " << characterStats.experience << '\n';

        std::cout << "\n==============================================\n";
    }
/*******************************************************************/
class CharacterCreator {
private:
    Attributes attributeCatalog;
    Races raceCatalog;
    CharacterClasses classCatalog;

public:
    CharacterCreator():
        raceCatalog(attributeCatalog), classCatalog(attributeCatalog) {}

    Races::Race selectRace();
    CharacterClasses::CharacterClass selectClass();
    std::string getCharacterName();

    Character createCharacter();
};

    Races::Race CharacterCreator::selectRace() {
        int raceChoice = 0;

        std::cout << "\n==============================================\n";
        std::cout << "                 SELECT YOUR RACE\n";
        std::cout << "==============================================\n\n";

        for (int raceIndex = 0; raceIndex < raceCatalog.getRaceCount(); raceIndex++) {
            std::cout << "  [" << raceIndex + 1 << "] "
                << raceCatalog.getRaceName(raceIndex) << " | "
                << raceCatalog.getRaceDescription(raceIndex) << '\n';
        }

        do {
            std::cout << "\n----------------------------------------------\n";
            std::cout << "Enter your choice (1-" << raceCatalog.getRaceCount() << "): ";

            std::cin >> raceChoice;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "Invalid input! Try again.\n";
                continue;
            }

        } while (raceChoice < 1 || raceChoice > raceCatalog.getRaceCount());

        return raceCatalog.getRace(raceChoice - 1);
    }

    CharacterClasses::CharacterClass CharacterCreator::selectClass() {
        int classChoice = 0;

        std::cout << "\n==============================================\n";
        std::cout << "                 SELECT YOUR CLASS\n";
        std::cout << "==============================================\n\n";

        for (int classIndex = 0; classIndex < classCatalog.getClassCount(); classIndex++) {
            std::cout << "  [" << classIndex + 1 << "] "
                << classCatalog.getClassName(classIndex) << " | "
                << classCatalog.getClassDescription(classIndex) << '\n';
        }

        do {
            std::cout << "\n----------------------------------------------\n";
            std::cout << "Enter your choice (1-" << classCatalog.getClassCount() << "): ";

            std::cin >> classChoice;

            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "Invalid input! Try again.\n";
                continue;
            }

        } while (classChoice < 1 || classChoice > classCatalog.getClassCount());

        return classCatalog.getClass(classChoice - 1);
    }

    std::string CharacterCreator::getCharacterName() {
        std::string characterName;

        std::cout << "  >> Enter your character name: ";

        std::cin.ignore(1000, '\n');
        std::getline(std::cin, characterName);

        return characterName;
    }

    Character CharacterCreator::createCharacter() {
        Races::Race selectedRace = selectRace();

        CharacterClasses::CharacterClass selectedClass = selectClass();

        std::string characterName = getCharacterName();

        return Character(
            attributeCatalog,
            selectedRace,
            selectedClass,
            characterName
        );
    }
/*******************************************************************/
int main() {
    try {
        CharacterCreator characterCreator;

        Character playerCharacter = characterCreator.createCharacter();

        CharacterDisplay characterDisplay;
        characterDisplay.display(playerCharacter);
    }
    catch (const std::exception& error) {
        std::cout << "Error: " << error.what() << '\n';
    }

    std::cout << "\nPress Enter to exit...";
    std::cin.get();

    return 0;
}
/*******************************************************************/