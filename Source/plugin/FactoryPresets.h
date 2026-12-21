// Factory preset table — framework-free so it can be validated by the core tests.
#pragma once
#include <utility>
#include <vector>

struct FactoryPreset
{
    const char* name;
    const char* category;
    std::vector<std::pair<const char*, float>> values; // param id -> native value (all others = default)
};
const std::vector<FactoryPreset>& factoryPresets();
