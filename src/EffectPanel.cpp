#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <EffectPanel.hpp>

class EffectParameter {
public:
    std::string name;
    std::string type;

    float value;
    float minValue;
    float maxValue;

    EffectParameter(
        std::string n,
        std::string t,
        float v,
        float min,
        float max
    ) {
        name = n;
        type = t;
        value = v;
        minValue = min;
        maxValue = max;
    }

    void setValue(float newValue) {
        if (newValue < minValue)
            newValue = minValue;

        if (newValue > maxValue)
            newValue = maxValue;

        value = newValue;
    }
};

class Effect {
public:
    std::string id;
    std::string name;
    std::string category;

    bool enabled = true;

    std::vector<EffectParameter> parameters;

    Effect(std::string effectID, std::string effectName,
           std::string effectCategory) {
        id = effectID;
        name = effectName;
        category = effectCategory;
    }

    void addParameter(
        std::string name,
        std::string type,
        float value,
        float min,
        float max
    ) {
        parameters.emplace_back(
            name, type, value, min, max
        );
    }

    void reset() {
        for (auto& parameter : parameters) {
            // Actual defaults are restored by the loader.
            parameter.value = 0.0f;
        }
    }
};

class EffectPanel {
private:
    std::vector<Effect> effects;

public:
    void addEffect(const Effect& effect) {
        effects.push_back(effect);
    }

    void removeEffect(const std::string& id) {
        for (auto it = effects.begin(); it != effects.end(); ++it) {
            if (it->id == id) {
                effects.erase(it);
                return;
            }
        }
    }

    void toggleEffect(const std::string& id) {
        for (auto& effect : effects) {
            if (effect.id == id) {
                effect.enabled = !effect.enabled;
                return;
            }
        }
    }

    void display() {
        std::cout << "\n=== EFFECTS PANEL ===\n";

        for (const auto& effect : effects) {
            std::cout
                << "\nEffect: " << effect.name
                << "\nCategory: " << effect.category
                << "\nStatus: "
                << (effect.enabled ? "Enabled" : "Disabled")
                << "\n";

            for (const auto& parameter : effect.parameters) {
                std::cout
                    << "  " << parameter.name
                    << " = " << parameter.value
                    << "\n";
            }
        }
    }

    Effect* findEffect(const std::string& id) {
        for (auto& effect : effects) {
            if (effect.id == id)
                return &effect;
        }

        return nullptr;
    }
};
