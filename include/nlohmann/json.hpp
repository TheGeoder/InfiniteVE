class EffectPanel {
private:
    std::vector<Effect> effects;

#ifdef USE_SDL_TTF
    TTF_Font* font = nullptr;
#endif

public:
    EffectPanel();
    ~EffectPanel();

    bool loadEffects(const std::string& directory);
    bool loadFont(const std::string& path);

    void addEffect(const Effect& effect);
    void removeEffect(const std::string& id);
    void toggleEffect(const std::string& id);

    bool setParameter(
        const std::string& effectID,
        const std::string& parameterName,
        const nlohmann::json& newValue
    );

    void resetEffect(const std::string& id);

    Effect* findEffect(const std::string& id);

    const std::vector<Effect>& getEffects() const;
    void display() const;
};
