#include "EffectPanel.hpp"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <nlohmann/json.hpp>

#ifdef USE_SDL_TTF
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#endif

namespace fs = std::filesystem;
using json = nlohmann::json;

EffectPanel::EffectPanel() {
    loadEffects("effects");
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

bool EffectPanel::loadEffects(const std::string& directory) {
    effects.clear();

    if (!fs::exists(directory)) {
        std::cerr << "Effects directory not found: "
                  << directory << '\n';
        return false;
    }

    const std::vector<std::string> allowed = {
        "swirl.json",
        "pinch.json",
        "bulge.json",
        "hue-shift.json",
        "wave.json",
        "vhs.json",
        "gradient-map.json",
        "pitch-shift.json"
    };

    for (const auto& filename : allowed) {
        fs::path path = fs::path(directory) / filename;

        if (!fs::exists(path)) {
            std::cerr << "Missing effect: "
                      << filename << '\n';
            continue;
        }

        try {
            std::ifstream file(path);

            if (!file.is_open())
                continue;

            json data;
            file >> data;

            Effect effect;

            effect.id = data.value("id", "");
            effect.name = data.value("name", effect.id);
            effect.category = data.value("category", "Other");
            effect.enabled = true;

            if (data.contains("parameters") &&
                data["parameters"].is_object()) {

                for (auto& [key, config] :
                     data["parameters"].items()) {

                    EffectParameter parameter;

                    parameter.name = key;
                    parameter.type =
                        config.value("type", "float");

                    parameter.defaultValue =
                        config.value("default", json(nullptr));

                    parameter.value = parameter.defaultValue;

                    parameter.minimum =
                        config.value("min", json(nullptr));

                    parameter.maximum =
                        config.value("max", json(nullptr));

                    effect.parameters.push_back(parameter);
                }
            }

            effects.push_back(effect);

            std::cout << "Loaded effect: "
                      << effect.name << '\n';
        }
        catch (const std::exception& e) {
            std::cerr << "Failed to load "
                      << filename << ": "
                      << e.what() << '\n';
        }
    }

    return !effects.empty();
}

bool EffectPanel::loadFont(const std::string& path) {
#ifdef USE_SDL_TTF
    if (!TTF_WasInit() && TTF_Init() != 0) {
        std::cerr << "SDL_ttf initialization failed: "
                  << TTF_GetError() << '\n';
        return false;
    }

    if (font != nullptr) {
        TTF_CloseFont(font);
        font = nullptr;
    }

    font = TTF_OpenFont(path.c_str(), 24);

    if (font == nullptr) {
        std::cerr << "Could not load Archivo Black: "
                  << TTF_GetError() << '\n';
        return false;
    }

    std::cout << "Archivo Black loaded successfully.\n";
    return true;
#else
    std::cerr << "SDL_ttf support is not enabled.\n";
    return false;
#endif
}

void EffectPanel::addEffect(const Effect& effect) {
    effects.push_back(effect);
}

void EffectPanel::removeEffect(const std::string& id) {
    effects.erase(
        std::remove_if(
            effects.begin(),
            effects.end(),
            [&](const Effect& effect) {
                return effect.id == id;
            }
        ),
        effects.end()
    );
}

void EffectPanel::toggleEffect(const std::string& id) {
    for (auto& effect : effects) {
        if (effect.id == id) {
            effect.enabled = !effect.enabled;
            return;
        }
    }
}

bool EffectPanel::setParameter(
    const std::string& effectID,
    const std::string& parameterName,
    const json& newValue
) {
    Effect* effect = findEffect(effectID);

    if (effect == nullptr)
        return false;

    for (auto& parameter : effect->parameters) {
        if (parameter.name != parameterName)
            continue;

        try {
            if (parameter.type == "float" ||
                parameter.type == "integer") {

                if (!newValue.is_number())
                    return false;

                double value = newValue.get<double>();

                if (parameter.minimum.is_number())
                    value = std::max(
                        value,
                        parameter.minimum.get<double>()
                    );

                if (parameter.maximum.is_number())
                    value = std::min(
                        value,
                        parameter.maximum.get<double>()
                    );

                if (parameter.type == "integer")
                    parameter.value = static_cast<int>(value);
                else
                    parameter.value = value;
            }
            else if (parameter.type == "boolean") {
                if (!newValue.is_boolean())
                    return false;

                parameter.value = newValue;
            }
            else {
                parameter.value = newValue;
            }

            return true;
        }
        catch (...) {
            return false;
        }
    }

    return false;
}

void EffectPanel::resetEffect(const std::string& id) {
    Effect* effect = findEffect(id);

    if (effect == nullptr)
        return;

    for (auto& parameter : effect->parameters)
        parameter.value = parameter.defaultValue;
}

Effect* EffectPanel::findEffect(const std::string& id) {
    for (auto& effect : effects) {
        if (effect.id == id)
            return &effect;
    }

    return nullptr;
}

const std::vector<Effect>& EffectPanel::getEffects() const {
    return effects;
}

void EffectPanel::display() const {
    std::cout << "\n===== EFFECTS PANEL =====\n";

    for (const auto& effect : effects) {
        std::cout << "\n" << effect.name
                  << " [" << effect.category << "]"
                  << "\nStatus: "
                  << (effect.enabled ? "ON" : "OFF")
                  << '\n';

        for (const auto& parameter : effect.parameters) {
            std::cout << "  "
                      << parameter.name << ": "
                      << parameter.value.dump()
                      << '\n';
        }
    }
}
