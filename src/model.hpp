#ifndef MODEL_HPP
#define MODEL_HPP

#include "observer.hpp"
#include <string>
#include <vector>

class Task : public Subject<Task> {
  public:
    Task(Observer<Task> *observer, std::string description, unsigned int hours);
    std::string getDescription();
    unsigned int getHours();
    void setDescription(std::string description);
    void setHours(unsigned int hours);
  private:
    std::string m_description;
    unsigned int m_hours;
};

class Question : public Subject<Question> {
  public:
    Question(Observer<Question> *observer, std::string question, std::string answer);
    std::string getQuestion();
    std::string getAnswer();
    void setQuestion(std::string question);
    void setAnswer(std::string answer);
  private:
    std::string m_question;
    std::string m_answer;
};

class Model : public Subject<Model>, public Observer<Task>, public Observer<Question> {
  public:
    Model(Observer<Model> *observer);
    ~Model();
    void update(const Task &value) override;
    void update(const Question &value) override;
    std::vector<Task *> getTasks();
    std::vector<Question *> getQuestions();
    unsigned int getBuffer();
    void addTask(Task *task);
    void addQuestion(Question *question);
    void setBuffer(unsigned int buffer);
    unsigned long getSubtotal();
    unsigned long getTotal();
  private:
    std::vector<Task *> m_tasks;
    std::vector<Question *> m_questions;
    unsigned int m_buffer;
};

#endif
