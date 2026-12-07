#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <map>
#include <vector>

#include "../Attributes/Attributes.h"

class Races {
public:
    struct Race {
        std::string raceName;
        std::string raceDescription;
        std::map<std::string, int> raceAttributeValues;
    };

private:
    std::vector<Race> raceList;

public:

    Races(const Attributes& attributeCatalog) {
        std::ifstream racesFile("Races/Races.csv");

        if (!racesFile.is_open()) {
            throw std::runtime_error("Failed to open Races.csv!");
        }

        std::cout << "Races.csv opened successfully!\n";

        std::string currentLine;
        std::getline(racesFile, currentLine); // Skip header

        while (std::getline(racesFile, currentLine)) {

            std::stringstream raceStream(currentLine);
            Race currentRace;
            std::string attributeValue;

            std::getline(raceStream, currentRace.raceName, ',');
            std::getline(raceStream, currentRace.raceDescription, ',');

            for (const auto& baseAttribute : attributeCatalog.getAllAttributes()) {
                std::getline(raceStream, attributeValue, ',');

                try {
                    currentRace.raceAttributeValues[baseAttribute.name] =
                        std::stoi(attributeValue);
                }
                catch (const std::exception& error) {
                    throw std::runtime_error(
                        "Invalid " + baseAttribute.name +
                        " value for race: " + currentRace.raceName
                    );
                }
            }

            raceList.push_back(currentRace);
        }
    }

    int getRaceCount() const {
        return static_cast<int>(raceList.size());
    }

    std::string getRaceName(int raceIndex) const {
        return raceList[raceIndex].raceName;
    }

    std::string getRaceDescription(int raceIndex) const {
        return raceList[raceIndex].raceDescription;
    }

    int getRaceAttribute(int raceIndex, const std::string& attributeName) const {
        return raceList[raceIndex].raceAttributeValues.at(attributeName);
    }

    const Race& getRace(int raceIndex) const {
        return raceList[raceIndex];
    }
};