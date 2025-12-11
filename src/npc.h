#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <cmath>

class Knight;
class Belka;
class Pegas;
class NPC;

enum NpcType {
    Unknown = 0,
    KnightType = 1,
    BelkaType = 2,
    PegasType = 3
};

class IFightObserver{
    public:
    virtual void on_fight(const std::shared_ptr<NPC> attacker, 
                          const std::shared_ptr<NPC> defender, 
                          bool win) = 0;
    virtual ~IFightObserver() = default;
};

class NPC : public std::enable_shared_from_this<NPC> {
public:
    NPC(NpcType t, int _x, int _y, std::string _name);
    virtual ~NPC() = default;

    virtual bool accept(std::shared_ptr<NPC> visitor) = 0;


    virtual bool fight(std::shared_ptr<Knight> other) = 0;
    virtual bool fight(std::shared_ptr<Belka> other) = 0;
    virtual bool fight(std::shared_ptr<Pegas> other) = 0;


    bool is_close(const std::shared_ptr<NPC>& other, size_t distance) const;
    void subscribe(std::shared_ptr<IFightObserver> observer);
    void fight_notify(const std::shared_ptr<NPC> defender, bool win);
    virtual void print() = 0;
    virtual void save(std::ostream& os);

    NpcType get_type() const { return type; }
    std::pair<int, int> get_coords() const { return {x, y}; }
    std::string get_name() const { return name; }

    friend std::ostream& operator<<(std::ostream& os, NPC& npc);

protected:
    NpcType type;
    int x{0};
    int y{0};
    std::string name;
    std::vector<std::shared_ptr<IFightObserver>> observers;
};