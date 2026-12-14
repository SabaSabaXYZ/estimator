#ifndef OBSERVER_HPP
#define OBSERVER_HPP

#include <vector>

class Observer {
  public:
    virtual void update() = 0;
};

class Subject {
  public:
    Subject();
    void subscribe(Observer *observer);
  protected:
    void notify();
  private:
    std::vector<Observer *> m_observers;
};

#endif
