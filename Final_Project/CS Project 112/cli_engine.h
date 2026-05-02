#ifndef CLI_ENGINE_H
#define CLI_ENGINE_H

#include <vector>
#include <string>

// Utility functions
double conditionToDouble(const std::string& cond);
std::string getPropertyType(int prop_id);
bool isValidSeller(int ownerId);

// Setup
void setupDirectories();

// CLI helpers
std::vector<std::string> tokenize(const std::string& input);

// Command handler

#endif