#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>

struct AttributeData {
    std::string name;
    int value;
};

class Attributes {
public:

    Attributes() {
        std::ifstream attributesFile("Attributes/Attributes.csv");

        if (!attributesFile.is_open()) {
            throw std::runtime_error("Failed to open Attributes.csv!");
        }

        std::cout << "Attributes.csv opened successfully!\n";

        std::string currentLine;
        std::getline(attributesFile, currentLine); // Skip header

        while (std::getline(attributesFile, currentLine)) {
            std::stringstream attributeStream(currentLine);

            std::string attributeName;
            std::string attributeValue;

            std::getline(attributeStream, attributeName, ',');
            std::getline(attributeStream, attributeValue, ',');

            try {
                attributeList.push_back({
                    attributeName,
                    std::stoi(attributeValue)
                });
            }
            catch (const std::exception& error) {
                throw std::runtime_error(
                    "Invalid value for attribute: " + attributeName
                );
            }
        }
    }

    int getAttribute(const std::string& attributeName) const {
        for (const auto& currentAttribute : attributeList) {
            if (currentAttribute.name == attributeName) {
                return currentAttribute.value;
            }
        }

        throw std::runtime_error("Attribute not found: " + attributeName);
    }

    void setAttribute(const std::string& attributeName, int newValue) {
        for (auto& currentAttribute : attributeList) {
            if (currentAttribute.name == attributeName) {
                currentAttribute.value = newValue;
                return;
            }
        }

        throw std::runtime_error("Attribute not found: " + attributeName);
    }

    const std::vector<AttributeData>& getAllAttributes() const {
        return attributeList;
    }

private:
    std::vector<AttributeData> attributeList;
};