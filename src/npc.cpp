#include "npc.h"

NPC::NPC(NpcType t, int _x, int _y, std::string _name) 
    : type(t), x(_x), y(_y), name(_name) {}

bool NPC::is_close(const std::shared_ptr<NPC>& other, size_t distance) const {
    auto [ox, oy] = other->get_coords();
    if (std::pow(x - ox, 2) + std::pow(y - oy, 2) <= std::pow(distance, 2))
        return true;
    return false;
}

void NPC::subscribe(std::shared_ptr<IFightObserver> observer) {
    observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC> defender, bool win) {
    for (auto& o : observers)
        o->on_fight(shared_from_this(), defender, win);
}

void NPC::save(std::ostream& os) {
    os << x << " " << y << " " << name << std::endl;
}

std::ostream& operator<<(std::ostream& os, NPC& npc) {
    os << npc.name << " (" << npc.x << ", " << npc.y << ")";
    return os;
}