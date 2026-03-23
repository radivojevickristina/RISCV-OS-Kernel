#ifndef SEM_HPP
#define SEM_HPP
#include "../h/tcb.hpp"

class Sem{
public:
    typedef Sem* sem_t;

    static int open(sem_t *handle, unsigned init) ;
    static int wait (sem_t handle); //dekrementira vrednost semafora, blokira se ako je vrednost nula a ako nije nastavlja izvrsavanje
    static int signal (sem_t handle); //inkrementira vrednost semafora, aktivira proces na semaforu
    static int close(sem_t handle);
    static int sem_trywait(sem_t handle);

    bool isClosed(){return closed;}
    void setClosed(bool c){closed=c;}

    static unsigned getValue(sem_t handle){return handle->value;}
    static void setValue(sem_t handle, unsigned val){handle->value = val;}

    //static Sem *createSem(unsigned init=1);
    int time_sleep (time_t){
        return 1;
    }

private:
    Sem (unsigned init = 1) {
        this->value = init;
        this->closed=false;
    }
    unsigned value;
    bool closed;  //da li je sem zatvoren
    List<TCB> blockedThreads; //lista blokiranih niti na semaforu

};

#endif
