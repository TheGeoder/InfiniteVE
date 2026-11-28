```cpp
#include "EffectPanel.hpp"

#include <nlohmann/json.hpp>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <string>
#include <vector>

#ifdef USE_SDL_TTF
#include <SDL2/SDL_ttf.h>
#endif

using json = nlohmann::json;
namespace fs = std::filesystem;

static const std::vector<std::string> EFFECT_FILES = {
    "swirl.json",
    "pinch.json",
    "bulge.json",
    "hue-shift.json",
    "wave.json",
    "vhs.json",
    "gradient-map.json",
    "pitch-shift.json"
};

EffectPanel::EffectPanel() {
    loadEffects(".");
    loadFont("fonts/archivo-black.ttf");
}

EffectPanel::~EffectPanel() {
#ifdef USE_SDL_TTF
    if (font != nullptr) {
        TTF_CloseFont(font);
        font = nullptr;
    }
#endif
}

void EffectPanel::loadEffects(const std::string& directory) {
    effects.clear();

    for (const auto& filename : EFFECT_FILES) {
        fs::path filePath = fs::path(directory) / filename;

        std::ifstream file(filePath);

        if (!file.is_open()) {
            std::cerr << "Could not open effect: "
                      << filePath << '\n';
            continue;
        }

        try {
            json data;
            file >> data;

            Effect effect;

            effect.id = data.value("id", "");
            effect.name = data.value("name", filename);
            effect.category = data.value("category", "General");
            effect.enabled = false;

            if (data.contains("parameters") &&
                data["parameters"].is_object()) {

                for (auto it = data["parameters"].begin();
                     it != data["parameters"].end(); ++it) {

                    const json& parameterData = it.value();

                    EffectParameter parameter;

                    parameter.name = it.key();
                    parameter.type =
                        parameterData.value("type", "float");

                    parameter.defaultValue =
                        parameterData.value("default", json());

                    parameter.value = parameter.defaultValue;

                    parameter.minimum =
                        parameterData.value("min", json());

                    parameter.maximum =
                        parameterData.value("max", json());

                    effect.parameters.push_back(parameter);
                }
            }

            effects.push_back(effect);

            std::cout << "Loaded effect: "
                      << effect.name << '\n';

        } catch (const std::exception& e) {
            std::cerr << "Invalid JSON in "
                      << filename << ": "
                      << e.what() << '\n';
        }
    }
}

void EffectPanel::loadFont(const std::string& path) {
#ifdef USE_SDL_TTF
    font = TTF_OpenFont(path.c_str(), 18);

    if (font == nullptr) {
        std::cerr << "Could not load Archivo Black: "
                  << TTF_GetError() << '\n';
    }
#else
    std::cerr << "SDL_ttf support is not enabled.\n";
#endif
}

void EffectPanel::setParameter(
    const std::string& effectId,
    const std::string& parameterName,
    const json& value
) {
    Effect* effect = findEffect(effectId);

    if (effect == nullptr)
        return;

    for (auto& parameter : effect->parameters) {
        if (parameter.name != parameterName)
            continue;

        parameter.value = value;
        return;
    }
}

void EffectPanel::toggleEffect(const std::string& effectId) {
    Effect* effect = findEffect(effectId);

    if (effect != nullptr)
        effect->enabled = !effect->enabled;
}

void EffectPanel::resetEffect(const std::string& effectId) {
    Effect* effect = findEffect(effectId);

    if (effect == nullptr)
        return;

    for (auto& parameter : effect->parameters)
        parameter.value = parameter.defaultValue;
}

void EffectPanel::removeEffect(const std::string& effectId) {
    effects.erase(
        std::remove_if(
            effects.begin(),
            effects.end(),
            [&](const Effect& effect) {
                return effect.id == effectId;
            }
        ),
        effects.end()
    );
}

Effect* EffectPanel::findEffect(const std::string& effectId) {
    for (auto& effect : effects) {
        if (effect.id == effectId)
            return &effect;
    }

    return nullptr;
}

const std::vector<Effect>& EffectPanel::getEffects() const {
    return effects;
}

void EffectPanel::display() const {
    for (const auto& effect : effects) {
        std::cout << effect.name
                  << " [" << (effect.enabled ? "ON" : "OFF")
                  << "]\n";

        for (const auto& parameter : effect.parameters) {
            std::cout << "  "
                      << parameter.name
                      << ": "
                      << parameter.value
                      << '\n';
        }
    }
}
```
