#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <map>
#include <vector>

#include "../Attributes/Attributes.h"

class CharacterClasses {
public:
    struct CharacterClass {
        std::string className;
        std::string classDescription;
        std::map<std::string, int> classAttributeBonuses;
    };

private:
    std::vector<CharacterClass> classList;

public:

    CharacterClasses(const Attributes& attributeCatalog) {
        std::ifstream classesFile("Classes/Classes.csv");

        if (!classesFile.is_open()) {
            throw std::runtime_error("Failed to open Classes.csv!");
        }

        std::cout << "Classes.csv opened successfully!\n";

        std::string currentLine;
        std::getline(classesFile, currentLine); // Skip header

        while (std::getline(classesFile, currentLine)) {

            std::stringstream classStream(currentLine);
            CharacterClass currentClass;
            std::string attributeValue;

            std::getline(classStream, currentClass.className, ',');
            std::getline(classStream, currentClass.classDescription, ',');

            for (const auto& baseAttribute : attributeCatalog.getAllAttributes()) {
                std::getline(classStream, attributeValue, ',');

                try {
                    currentClass.classAttributeBonuses[baseAttribute.name] =
                        std::stoi(attributeValue);
                }
                catch (const std::exception& error) {
                    throw std::runtime_error(
                        "Invalid " + baseAttribute.name +
                        " bonus for class: " + currentClass.className
                    );
                }
            }

            classList.push_back(currentClass);
        }
    }

    int getClassCount() const {
        return static_cast<int>(classList.size());
    }

    std::string getClassName(int classIndex) const {
        return classList[classIndex].className;
    }

    std::string getClassDescription(int classIndex) const {
        return classList[classIndex].classDescription;
    }

    int getClassAttribute(int classIndex, const std::string& attributeName) const {
        return classList[classIndex].classAttributeBonuses.at(attributeName);
    }

    const CharacterClass& getClass(int classIndex) const {
        return classList[classIndex];
    }
};