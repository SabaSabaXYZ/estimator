#ifndef MODEL_HPP
#define MODEL_HPP

#include "observer.hpp"
#include <memory>
#include <string>
#include <vector>

class Serializable {
  public:
    virtual void fromJson(std::string input) = 0;
    virtual std::string toJson() = 0;
    virtual std::string toText() = 0;
};

class Task : public Subject, public Serializable {
  public:
    Task(std::string description, unsigned int hours);
    std::string getDescription();
    unsigned int getHours();
    void setDescription(std::string description);
    void setHours(unsigned int hours);
    void fromJson(std::string input) override;
    std::string toJson() override;
    std::string toText() override;
  private:
    std::string m_description;
    unsigned int m_hours;
};

class Question : public Subject, public Serializable {
  public:
    Question(std::string question, std::string answer);
    std::string getQuestion();
    std::string getAnswer();
    void setQuestion(std::string question);
    void setAnswer(std::string answer);
    void fromJson(std::string input) override;
    std::string toJson() override;
    std::string toText() override;
  private:
    std::string m_question;
    std::string m_answer;
};

class Model : public Subject, public Observer, public Serializable {
  public:
    Model();
    void update() override;
    unsigned int getBuffer();
    const std::vector<std::unique_ptr<Task>> &getTasks();
    const std::vector<std::unique_ptr<Question>> &getQuestions();
    void addTask(std::unique_ptr<Task> task);
    void addQuestion(std::unique_ptr<Question> question);
    void updateDescription(int index, std::string description);
    void updateHours(int index, int hours);
    void updateQuestion(int index, std::string question);
    void updateAnswer(int index, std::string answer);
    void deleteTask(int index);
    void deleteQuestion(int index);
    void setBuffer(unsigned int buffer);
    void reset();
    void fromJson(std::string input) override;
    std::string toJson() override;
    std::string toText() override;
    unsigned long getSubtotal();
    unsigned long getTotal();
  private:
    std::vector<std::unique_ptr<Task>> m_tasks;
    std::vector<std::unique_ptr<Question>> m_questions;
    unsigned int m_buffer;
};

#endif
