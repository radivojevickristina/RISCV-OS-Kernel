#include "../h/sem.hpp"


int Sem::wait(sem_t  handle) {
    if(handle->isClosed() || !handle) return -1; //semafor zatvoren?
    setValue(handle, getValue(handle) - 1);
    if((int)getValue(handle)<0){ //dekrementiranje
        TCB::running->setBlocked(true); //trenutnu running nit blokiramo i dodajemo u red blokiranih na ovom semaforu
        handle->blockedThreads.addLast(TCB::running);
        TCB::yield(); //uzimamo drugu nit i izvrsavanje prebacujemo na nju

        if(handle->isClosed()) return -1; //proveravamo da li se sem zatvorio u trenutku wait-a
    }
    return 0;
}

int Sem::open(sem_t *handle, unsigned init) {
    *handle = new Sem(init);
    if(*handle == nullptr) return -1;
    return 0;
}

int Sem::signal(sem_t handle) {
    if(handle->isClosed() || !handle) return -1;
    setValue(handle, getValue(handle) + 1);
    if((int)getValue(handle)<=0) { //inkrementiramo semafor
        TCB* thread=handle->blockedThreads.removeFirst(); //izbacujemo prvu blokiranu nit iz liste za semafor i setujemo da nije vise blokirana
        thread->setBlocked(false);
        Scheduler::put(thread);
    }

    return 0;

}
/*Sem *Sem::createSem(unsigned init) {
    return new Sem(init);
}
*/

int Sem::close(sem_t handle) {
    if(!handle || handle->isClosed()) return -1;
    while(handle->blockedThreads.peekFirst()){
        TCB* thread = handle->blockedThreads.removeFirst();
        thread->setBlocked(false);
        Scheduler::put(thread);
    }
    handle->setClosed(true);
    return 0;
}

int Sem::sem_trywait(sem_t handle) {
    if (handle->isClosed() || !handle) return -1;

    int value = getValue(handle);

    if (value <= 0) {
        return 1;
    }
    setValue(handle, getValue(handle)-1);

    return 0;
}
