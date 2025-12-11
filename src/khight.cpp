#include "khight.h"
#include "belka.h"
#include "pegas.h"

Knight::Knight(int x, int y, std::string name) : NPC(KnightType, x, y, name) {}

Knight::Knight(std::istream& is) : NPC(KnightType, 0, 0, "") {
    is >> x >> y >> name;
}

void Knight::print() {
    std::cout << *this;
}

void Knight::save(std::ostream& os) {
    os << KnightType << std::endl;
    NPC::save(os);
}

bool Knight::accept(std::shared_ptr<NPC> visitor) {
    return visitor->fight(std::static_pointer_cast<Knight>(shared_from_this()));
}


bool Knight::fight(std::shared_ptr<Knight> other) {
    fight_notify(other, false); 
    return false;
}

bool Knight::fight(std::shared_ptr<Belka> other) {
    fight_notify(other, true); 
    return true;
}

bool Knight::fight(std::shared_ptr<Pegas> other) {
    fight_notify(other, false);
    return false;
}

std::ostream& operator<<(std::ostream& os, Knight& knight) {
    os << "Knight: " << *static_cast<NPC*>(&knight) << std::endl;
    return os;
}