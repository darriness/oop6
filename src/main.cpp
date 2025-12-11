#include "npc.h"
#include "khight.h"
#include "belka.h"
#include "pegas.h"
#include <sstream>
#include <set>
#include <algorithm>
#include <fstream>
#include <cstring>

using set_t = std::set<std::shared_ptr<NPC>>;

class TextObserver : public IFightObserver {
private:
    TextObserver() {};
public:
    static std::shared_ptr<IFightObserver> get() {
        static TextObserver instance;
        return std::shared_ptr<IFightObserver>(&instance, [](IFightObserver*) {});
    }

    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) override {
        if (win) {
            std::cout << "\nMurder --------" << std::endl;
            attacker->print();
            std::cout << " killed ";
            defender->print();
        }
    }
};

class FileObserver : public IFightObserver {
private:
    FileObserver() {};
public:
    static std::shared_ptr<IFightObserver> get() {
        static FileObserver instance;
        return std::shared_ptr<IFightObserver>(&instance, [](IFightObserver*) {});
    }

    void on_fight(const std::shared_ptr<NPC> attacker, const std::shared_ptr<NPC> defender, bool win) override {
        if (win) {
            std::ofstream file("log.txt", std::ios::app);
            if (file.is_open()) {
                file << attacker->get_name() << " killed " << defender->get_name() << std::endl;
                file.close();
            }
        }
    }
};

std::shared_ptr<NPC> factory(std::istream& is) {
    std::shared_ptr<NPC> result;
    int type{0};
    if (is >> type) {
        switch (type) {
        case KnightType:
            result = std::make_shared<Knight>(is);
            break;
        case BelkaType:
            result = std::make_shared<Belka>(is);
            break;
        case PegasType:
            result = std::make_shared<Pegas>(is);
            break;
        default:
            std::cerr << "unexpected NPC type:" << type << std::endl;
            break;
        }
    }

    if (result) {
        result->subscribe(TextObserver::get());
        result->subscribe(FileObserver::get());
    }

    return result;
}

std::shared_ptr<NPC> factory(NpcType type, int x, int y) {
    std::shared_ptr<NPC> result;
    static int counter = 0;
    std::string name = "NPC_" + std::to_string(++counter);

    switch (type) {
    case KnightType:
        result = std::make_shared<Knight>(x, y, name);
        break;
    case BelkaType:
        result = std::make_shared<Belka>(x, y, name);
        break;
    case PegasType:
        result = std::make_shared<Pegas>(x, y, name);
        break;
    default:
        break;
    }

    if (result) {
        result->subscribe(TextObserver::get());
        result->subscribe(FileObserver::get());
    }

    return result;
}

void save(const set_t& array, const std::string& filename) {
    std::ofstream fs(filename);
    fs << array.size() << std::endl;
    for (auto& n : array)
        n->save(fs);
    fs.flush();
    fs.close();
}

set_t load(const std::string& filename) {
    set_t result;
    std::ifstream is(filename);
    if (is.good() && is.is_open()) {
        int count;
        is >> count;
        for (int i = 0; i < count; ++i)
            result.insert(factory(is));
        is.close();
    } else {
        std::cerr << "Error loading file: " << std::strerror(errno) << std::endl;
    }
    return result;
}

std::ostream& operator<<(std::ostream& os, const set_t& array) {
    for (auto& n : array)
        n->print();
    return os;
}

set_t fight(const set_t& array, size_t distance) {
    set_t dead_list;

    for (const auto& attacker : array) {
        for (const auto& defender : array) {
            if ((attacker != defender) && (attacker->is_close(defender, distance))) {
                bool success = defender->accept(attacker);

                if (success)
                    dead_list.insert(defender);
            }
        }
    }
    return dead_list;
}

int main() {
    std::ofstream("log.txt", std::ios::trunc).close();

    set_t array;

    std::cout << "Generating ..." << std::endl;
    
    for (size_t i = 0; i < 50; ++i) 
        array.insert(factory(NpcType(std::rand() % 3 + 1),
                             std::rand() % 500,
                             std::rand() % 500));
    
    std::cout << "Saving ..." << std::endl;
    save(array, "npc.txt");

    std::cout << "Loading ..." << std::endl;
    array = load("npc.txt");

    std::cout << "Initial list:" << std::endl << array;

    for (size_t distance = 20; (distance <= 500) && !array.empty(); distance += 50) {
        auto dead_list = fight(array, distance);
        
        for (auto& d : dead_list)
            array.erase(d);
        
        std::cout << "Fight stats ----------" << std::endl
                  << "distance: " << distance << std::endl
                  << "killed: " << dead_list.size() << std::endl
                  << std::endl;
    }

    std::cout << "Survivors:" << std::endl << array;

    return 0;
}