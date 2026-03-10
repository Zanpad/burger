#include <iostream>
#include <string>
#include <vector>
using namespace std;

/* Builder предпочтительнее конструктора, так как:
    1. Исключает "телескопические конструкторы с длинным списком параметров.
    2. Повышает читаемость кода через именованные методы.
    3. Позволяет гибко изменять состав объекта на этапе сборки.
*/

class Burger
{
private:
    string bun;
    int countBun = 0;
    string patty;
    int countPatty = 0;
    string cheese;
    int countCheese = 0;
    string veggies;
    int countVeggies = 0;
    string sauce;
    int countSauce = 0;
    string drink;
    int countDrink = 0;
public:
    void setBun(const string& bun)
    {
        countBun++;
        this->bun = bun;
    }
    void setPatty(const string& patty)
    {
        countPatty++;
        this->patty = patty;
    }
    void setCheese(const string& cheese)
    {
        countCheese++;
        this->cheese = cheese;
    }
    void setVeggies(const string& veggies)
    {
        countVeggies++;
        this->veggies = veggies;
    }
    void setSauce(const string& sauce)
    {
        countSauce++;
        this->sauce = sauce;
    }
    void setDrink(const string& drink)
    {
        countDrink++;
        this->drink = drink;
    }

    void showOrder() const {
        cout << "Состав бургера: " << endl;
        cout << "\t- Булочка: " << "x" << countBun << " " << bun << endl;
        cout << "\t- Котлета: " << "x" << countBun << " " << patty << endl;
        cout << "\t- Сыр: " << "x" << countBun << " " << cheese << endl;
        cout << "\t- Овощи: " << "x" << countBun << " " << veggies << endl;
        cout << "\t- Соус: " << "x" << countBun << " " << sauce << endl;
        cout << "\t- Напиток: " << "x" << countDrink << " " << drink << endl;
    }
};

class BurgerBuilder {
protected:
    Burger* burger = nullptr;
public:
    virtual ~BurgerBuilder() {};
    void createBurger() { if (burger == nullptr) { burger = new Burger(); } }
    
    Burger* getBurger() { return burger; }

    virtual void BuildBun() = 0;
    virtual void BuildPatty() = 0;
    virtual void BuildCheese() = 0;
    virtual void BuildVeggies() = 0;
    virtual void BuildSauce() = 0;
    virtual void BuildDrink() = 0;
};

class ClassicBurger : public BurgerBuilder{
public:
    void BuildBun() override { burger->setBun(" Классическая с кунжутом"); }
    void BuildPatty() override { burger->setPatty(" Говяжья котлета"); }
    void BuildCheese() override { burger->setCheese(" Чеддер"); }
    void BuildVeggies() override { burger->setVeggies(" Салат, помидор, огурец"); }
    void BuildSauce() override { burger->setSauce(" Кетчуп и майонез"); }
    void BuildDrink() override { burger->setDrink(" Кола"); }
};

class VeganBurger : public BurgerBuilder {
public:
    void BuildBun() override { burger->setBun(" Цельнозерновая булка"); }
    void BuildPatty() override { burger->setPatty(" Соевая котлета"); }
    void BuildCheese() override { burger->setCheese(" Веганский сыр"); }
    void BuildVeggies() override { burger->setVeggies(" Авокадо, шпинат, грибы"); }
    void BuildSauce() override { burger->setSauce(" Веганский майонез и горчица"); }
    void BuildDrink() override { burger->setDrink(" Зелёный чай"); }
};

class SpicyBurger : public BurgerBuilder {
public:
    void BuildBun() override { burger->setBun(" Острая булка с перцем"); }
    void BuildPatty() override { burger->setPatty(" Куриная котлета с чили"); }
    void BuildCheese() override { burger->setCheese(" Пеппер джек"); }
    void BuildVeggies() override { burger->setVeggies(" Салат, халапеньо, лук"); }
    void BuildSauce() override { burger->setSauce(" Острый соус"); }
    void BuildDrink() override { burger->setDrink(" Острый лимонад"); }
};

class Cashier {
private:
    BurgerBuilder* builder;
public:
    void setBurger(BurgerBuilder* builder) { this->builder = builder; }
    Burger* assemble()
    {
        builder->createBurger();
        builder->BuildBun();
        builder->BuildCheese();
        builder->BuildPatty();
        builder->BuildVeggies();
        builder->BuildSauce();
        builder->BuildDrink();
        return builder->getBurger();
    }
};

int main()
{
    setlocale(0, "");
    srand(time(0));
    Cashier cashier;
    ClassicBurger classicBurger;
    cashier.setBurger(&classicBurger);
    Burger* classicBuilder = cashier.assemble();
    classicBuilder->showOrder();

    VeganBurger veganBurger;
    cashier.setBurger(&veganBurger);
    Burger* veganBuilder = cashier.assemble();
    veganBuilder->showOrder();

    SpicyBurger spicyBurger;
    cashier.setBurger(&spicyBurger);
    Burger* spicyBuilder = cashier.assemble();
    spicyBuilder->showOrder();

    delete classicBuilder, veganBuilder;
}