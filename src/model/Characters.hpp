#pragma once

#include "Character.hpp"

#include <memory>
#include <string>
#include <vector>

class AdlerAsas : public Character {
public:
    AdlerAsas();
    void fini_tech(Battle& battle, Unit* target) override;
    std::string ultDescription() const override;
};

class Chen : public Character {
public:
    Chen();
    void fini_tech(Battle& battle, Unit* target) override;
    std::string ultDescription() const override;
};

class DawnSpring : public Character {
public:
    DawnSpring();
    void fini_tech(Battle& battle, Unit* target) override;
    std::string ultDescription() const override;
};

class Winston : public Character {
public:
    Winston();
    void fini_tech(Battle& battle, Unit* target) override;
    std::string ultDescription() const override;
};

class Sun : public Character {
public:
    Sun();
    void fini_tech(Battle& battle, Unit* target) override;
    std::string ultDescription() const override;
};

class Algernon : public Character {
public:
    Algernon();
    void fini_tech(Battle& battle, Unit* target) override;
    std::string ultDescription() const override;
};

class CharacterFactory {
public:
    static std::unique_ptr<Character> create(const std::string& id);
    static std::vector<std::string> allIds();
    static std::string displayName(const std::string& id);
    static Element elementOf(const std::string& id);
};
