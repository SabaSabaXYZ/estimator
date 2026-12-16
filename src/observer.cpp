#include "observer.hpp"
#include <algorithm>

void Observer::preUpdate() {
}

Subject::Subject() : m_observers(std::vector<Observer *>()) {
}

void Subject::subscribe(Observer *observer) {
  m_observers.push_back(observer);
}

void Subject::notify() {
  std::for_each(m_observers.begin(), m_observers.end(), [](Observer *observer) { observer->update(); });
}

void Subject::preNotify() {
  std::for_each(m_observers.begin(), m_observers.end(), [](Observer *observer) { observer->preUpdate(); });
}
