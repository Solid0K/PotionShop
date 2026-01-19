#include <iostream>
#include <array>
#include <random>
#include "Random.h"

namespace Potion {
    enum Type {
        healing,
        mana,
        speed,
        invisibility,
        max_potion,
    };
    constexpr std::array<Type,4> potionType{healing,mana,speed,invisibility};
    static_assert(std::size(potionType)==static_cast<std::size_t>(max_potion));
    std::array<int,4> potionCost{40,60,150,75};
    static_assert(std::size(potionCost)==static_cast<std::size_t>(max_potion));
    std::array<std::string_view,4> potionName{"healing","mana","speed","invisibility"};
    static_assert(std::size(potionName)==static_cast<std::size_t>(max_potion));
    int getGold() {
        return std::uniform_int_distribution<int>{80,120}(Random::mt);
    }
}

class Player {
private:
    std::string m_name{};
    int m_gold{Potion::getGold()};
    std::array<int,Potion::max_potion> m_potionInventory{};
public:
    void setName(std::string& name) {
        m_name=name;
    }
    std::string& getName() {
        return m_name;
    }
    int getGold() const {
        return m_gold;
    }
    bool BuyPotion(const int i, const int quantity) {
        int price{quantity*Potion::potionCost[static_cast<std::size_t>(i)]};
        if (price<=m_gold) {
            m_gold-=(quantity*Potion::potionCost[static_cast<std::size_t>(i)]);
            m_potionInventory[static_cast<std::size_t>(i)]=quantity;
            return true;;
        }
        return false;
    }
    int getPotionQuantity(int i) const {
        return m_potionInventory[static_cast<std::size_t>(i)];
    }
};

void displayHeading() {
    std::cout<<"Welcome to Roscoe's Potion shop:\n";
}

void inputName(Player& p) {
    while (true) {
        std::cout<<"Enter your Name: ";
        std::string temp{};
        std::cin>>temp;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"Invalid name\n";
            continue;
        }
        p.setName(temp);
        break;
    }
}

void displayMenu(Player& p) {
    std::cout<<"Hello, "<<p.getName()<<", you have "<<p.getGold()<<" Gold\n";
    std::cout<<'\n';
    std::cout<<"Here is our selection for today:\n";
    for (Potion::Type temp:Potion::potionType) {
        std::cout<<static_cast<int>(temp)<<") "<<Potion::potionName[temp]<<" costs "<<Potion::potionCost[temp]<<'\n';
    }
    std::cout<<'\n';
}

void getQuantity(Player& p,int potion_no) {
    std::cout<<"Enter Quantity of potion: ";
    int quantity{};
    while (true) {
        std::cin>>quantity;
        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout<<"Its a invalid input";
            continue;
        }
        if ((quantity>='a' && quantity<='z') || (quantity>='A' && quantity<='Z')) {
            std::cout<<"Its a invalid input\n";
            continue;
        }
        break;
    }
    if (p.BuyPotion(potion_no,quantity)) {
        std::cout<<"Purchase Completed\n";
    }else {
        std::cout<<"OPPS you dont have enough gold\n";
    }
    std::cout<<'\n';
}

void getOrder(Player& p) {
    char WantToBuy{'Y'};
    while (WantToBuy=='Y') {
        int choice{};
        while (true) {
            std::cout<<"Enter your Choice: ";
            std::cin>>choice;
            if (std::cin.fail()) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout<<"Its a invalid input";
                continue;
            }
            if ((choice>='a' && choice<='z') || (choice>='A' && choice<='Z')) {
                std::cout<<"Its a invalid input\n";
                continue;
            }
            break;
        }
        getQuantity(p,choice);
        std::cout<<"Want to Buy something else(Y/n): ";
        std::cin>>WantToBuy;
    }
    std::cout<<"Thanks for shopping at Roscoe's potion emporium!\n";
    std::cout<<'\n';
}

void showStats(Player& p) {
    std::cout<<"Your Stats\n";
    std::cout<<"Name: "<<p.getName()<<'\n';
    std::cout<<"Potions:\n";
    for (Potion::Type temp:Potion::potionType) {
        std::cout<<Potion::potionName[temp]<<": "<<p.getPotionQuantity(temp)<<'\n';
    }
    std::cout<<"Gold: "<<p.getGold()<<'\n';
}

int main() {
    displayHeading();
    Player p{};
    inputName(p);
    displayMenu(p);
    getOrder(p);
    showStats(p);
    return 0;
}