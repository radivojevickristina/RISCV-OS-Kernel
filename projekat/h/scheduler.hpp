#ifndef SCHELUDER_HPP
#define SCHEDULER_HPP
#include "list.hpp"

class TCB;

class Scheduler
{
private:
    static List<TCB> threads; // red spremnih korutina

public:
    static TCB *get();

    static void put(TCB *tcb);

};

#endif
