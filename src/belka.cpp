#include "belka.h"
#include "khight.h"
#include "pegas.h"

Belka::Belka(int x, int y, std::string name) : NPC(BelkaType, x, y, name) {}

Belka::Belka(std::istream& is) : NPC(BelkaType, 0, 0, "") {
    is >> x >> y >> name;
}

void Belka::print() { std::cout << *this; }

void Belka::save(std::ostream& os) {
    os << BelkaType << std::endl;
    NPC::save(os);
}

bool Belka::accept(std::shared_ptr<NPC> visitor) {
    return visitor->fight(std::static_pointer_cast<Belka>(shared_from_this()));
}


bool Belka::fight(std::shared_ptr<Knight> other) {
    fight_notify(other, false);
    return false;
}

bool Belka::fight(std::shared_ptr<Belka> other) {
    fight_notify(other, false);
    return false;
}

bool Belka::fight(std::shared_ptr<Pegas> other) {
    fight_notify(other, true);
    return true;
}

std::ostream& operator<<(std::ostream& os, Belka& s) {
    os << "Belka: " << *static_cast<NPC*>(&s) << std::endl;
    return os;
}