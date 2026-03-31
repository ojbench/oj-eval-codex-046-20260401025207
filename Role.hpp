#include <string>
#include <iostream>
#ifndef ROLE_HPP
#define ROLE_HPP
namespace final{

    class Fighter;
    class Protector;
    class Caster;

    class Base{
        friend class Fighter;
        friend class Protector;
        friend class Caster;
    private:
        // WARNING: NO OTHER MEMBER VARIABLE IS ALLOWED TO BE ADDED HERE.
        std::string name;
        int health, attack;
        bool alive, defensive;
        // you only need to define aliveNumber here.
        static int aliveNumber;
        // role tag for printing; keep non-public
        virtual const char* roleTag() const = 0;
        // utility to print killed message
        static void printKilled(Base* who){
            std::cout << who->roleTag() << " " << who->name << " is killed\n";
        }

    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THIS CLASS(Base) CAN NOT BE INSTANTIATED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        // the function you need to implement or define is as follows.
        //(1) getAliveNumber
        static int getAliveNumber(){ return aliveNumber; }

        //(2) Constructor
        Base (const std::string& name, const int health, const int attack)
            : name(name), health(health), attack(attack), alive(true), defensive(false)
        {
            ++aliveNumber;
        }

        virtual ~Base(){
            if (alive) {
                --aliveNumber;
            }
        }

        //(3) launch_attack
        virtual void launch_attack(Base* target) = 0;

        //(4) defend
        virtual void defend(bool flag) = 0;

        bool isAlive(){
            return alive;
        }

        bool isDefensive(){
            return defensive;
        }
    };

    class Fighter:public Base{
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Fighter (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 3;
                attack += 2;
            } else {
                defensive = 0;
            }
        }
    private:
        const char* roleTag() const override { return "Fighter"; }
    };

    class Protector:public Base{
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Protector (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 7;
                attack += 1;
            } else {
                defensive = 0;
            }
        }
    private:
        const char* roleTag() const override { return "Protector"; }
    };

    class Caster:public Base{
    public:
        // WARNING: NO OTHER PUBLIC FUNCTION IS ALLOWED TO BE ADDED.
        // WARNING: THE FUNCTION PROVIDED NEED NO MODIFICATION
        Caster (const std::string& name, const int health,const int attack):Base(name,health,attack){}

        void launch_attack(Base* target);

        void defend(bool flag){
            if (flag) {
                defensive = 1;
                health += 5;
            } else {
                defensive = 0;
            }
        }
    private:
        const char* roleTag() const override { return "Caster"; }
    };

    inline int restraint_multiplier(const Fighter*, const Base* target){
        return dynamic_cast<const Caster*>(target) ? 2 : 1;
    }
    inline int restraint_multiplier(const Protector*, const Base* target){
        return dynamic_cast<const Fighter*>(target) ? 2 : 1;
    }
    inline int restraint_multiplier(const Caster*, const Base* target){
        return dynamic_cast<const Protector*>(target) ? 2 : 1;
    }

    void Fighter::launch_attack(Base *target) {
        if (!alive || !target || !target->alive) return;
        int mult = restraint_multiplier(this, target);
        int dmg_to_target = attack * mult;
        bool target_def = target->defensive;
        if (target_def) {
            int net = dmg_to_target - target->attack;
            if (net < 0) net = 0;
            target->health -= net;
        } else {
            target->health -= dmg_to_target;
        }

        bool target_died_now = false;
        if (target->alive && target->health <= 0) {
            target->alive = false;
            --aliveNumber;
            printKilled(target);
            target_died_now = true;
        }

        if (target_def) {
            // counter damage (not applied to caster attacker)
            health -= target->attack;
        }

        if (alive && health <= 0) {
            alive = false;
            --aliveNumber;
            // If both died, we already printed target's death above.
            std::cout << "Fighter " << name << " is killed\n";
        }
    }

    void Protector::launch_attack(Base *target) {
        if (!alive || !target || !target->alive) return;
        int mult = restraint_multiplier(this, target);
        int dmg_to_target = attack * mult;
        bool target_def = target->defensive;
        if (target_def) {
            int net = dmg_to_target - target->attack;
            if (net < 0) net = 0;
            target->health -= net;
        } else {
            target->health -= dmg_to_target;
        }

        if (target->alive && target->health <= 0) {
            target->alive = false;
            --aliveNumber;
            printKilled(target);
        }

        if (target_def) {
            // counter damage (not applied to caster attacker)
            health -= target->attack;
        }

        if (alive && health <= 0) {
            alive = false;
            --aliveNumber;
            std::cout << "Protector " << name << " is killed\n";
        }
    }

    void Caster::launch_attack(Base *target) {
        if (!alive || !target || !target->alive) return;
        int mult = restraint_multiplier(this, target);
        int dmg_to_target = attack * mult;
        bool target_def = target->defensive;
        if (target_def) {
            int net = dmg_to_target - target->attack;
            if (net < 0) net = 0;
            target->health -= net;
        } else {
            target->health -= dmg_to_target;
        }

        if (target->alive && target->health <= 0) {
            target->alive = false;
            --aliveNumber;
            printKilled(target);
        }

        // Caster does not take counter damage
        if (alive && health <= 0) {
            alive = false;
            --aliveNumber;
            std::cout << "Caster " << name << " is killed\n";
        }
    }

    // define static member
    int Base::aliveNumber = 0;
}
#endif //ROLE_HPP
