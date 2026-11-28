#pragma once

#include <string>
#include <vector>

class EffectParameter {
public:
    std::string name;
    std::string type;

    float value;
    float minValue;
    float maxValue;

    EffectParameter(
        std::string name,
        std::string type,
        float value,
        float minValue,
        float maxValue
    );

    void setValue(float newValue);
};

class Effect {
public:
    std::string id;
    std::string name;
    std::string category;

    bool enabled = true;

    std::vector<EffectParameter> parameters;

    Effect(std::string id, std::string name, std::string category);

    void addParameter(
        std::string name,
        std::string type,
        float value,
        float minValue,
        float maxValue
    );

    void reset();
};

class EffectPanel {
private:
    std::vector<Effect> effects;

public:
    void addEffect(const Effect& effect);
    void removeEffect(const std::string& id);
    void toggleEffect(const std::string& id);
    void display();

    Effect* findEffect(const std::string& id);
};
