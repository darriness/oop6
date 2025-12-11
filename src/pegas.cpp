#include "pegas.h"
#include "khight.h"
#include "belka.h"

Pegas::Pegas(int x, int y, std::string name) : NPC(PegasType, x, y, name) {}

Pegas::Pegas(std::istream& is) : NPC(PegasType, 0, 0, "") {
    is >> x >> y >> name;
}

void Pegas::print() { std::cout << *this; }

void Pegas::save(std::ostream& os) {
    os << PegasType << std::endl;
    NPC::save(os);
}

bool Pegas::accept(std::shared_ptr<NPC> visitor) {
    return visitor->fight(std::static_pointer_cast<Pegas>(shared_from_this()));
}

bool Pegas::fight(std::shared_ptr<Knight> other) {
    fight_notify(other, false);
    return false;
}
bool Pegas::fight(std::shared_ptr<Belka> other) {
    fight_notify(other, false);
    return false;
}
bool Pegas::fight(std::shared_ptr<Pegas> other) {
    fight_notify(other, false);
    return false;
}

std::ostream& operator<<(std::ostream& os, Pegas& p) {
    os << "Pegas: " << *static_cast<NPC*>(&p) << std::endl;
    return os;
}