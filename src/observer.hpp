#ifndef OBSERVER_HPP
#define OBSERVER_HPP

template <typename T>
class Observer {
  public:
    virtual void update(const T &value) = 0;
};

template <typename T>
class Subject {
  public:
    Subject(Observer<T> *observer) {
      m_observer = observer;
    }
  protected:
    void notify(const T &value) {
      m_observer->update(value);
    }
  private:
    Observer<T> *m_observer;
};

#endif
