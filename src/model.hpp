#ifndef MODEL_HPP
#define MODEL_HPP

#include "observer.hpp"
#include <memory>
#include <nlohmann/json.hpp>
#include <stack>
#include <string>
#include <vector>

class Serializable {
  public:
    [[nodiscard]] virtual std::string toText() const = 0;
};

class Task : public Serializable {
  public:
    Task(std::string description, unsigned int hours);
    Task();
    [[nodiscard]] std::string getDescription() const;
    [[nodiscard]] unsigned int getHours() const;
    void setDescription(std::string description);
    void setHours(unsigned int hours);
    [[nodiscard]] std::string toText() const override;
    friend void to_json(nlohmann::json &json, const Task &task);
    friend void from_json(const nlohmann::json &json, Task &task);
  private:
    std::string m_description;
    unsigned int m_hours;
};

class Question : public Serializable {
  public:
    Question(std::string question, std::string answer);
    Question();
    [[nodiscard]] std::string getQuestion() const;
    [[nodiscard]] std::string getAnswer() const;
    void setQuestion(std::string question);
    void setAnswer(std::string answer);
    [[nodiscard]] std::string toText() const override;
    friend void to_json(nlohmann::json &json, const Question &question);
    friend void from_json(const nlohmann::json &json, Question &question);
  private:
    std::string m_question;
    std::string m_answer;
};

class Model : public Subject, public Serializable {
  public:
    Model();
    [[nodiscard]] unsigned int getBuffer() const;
    [[nodiscard]] const std::vector<Task> &getTasks() const;
    [[nodiscard]] const std::vector<Question> &getQuestions() const;
    void addTask(Task task);
    void addQuestion(Question question);
    void updateDescription(std::size_t index, std::string description);
    void updateHours(std::size_t index, int hours);
    void updateQuestion(std::size_t index, std::string question);
    void updateAnswer(std::size_t index, std::string answer);
    void deleteTask(std::size_t index);
    void deleteQuestion(std::size_t index);
    void setBuffer(unsigned int buffer);
    void moveTask(std::size_t from, std::size_t to);
    void moveQuestion(std::size_t from, std::size_t to);
    void reset();
    [[nodiscard]] std::string toText() const override;
    [[nodiscard]] unsigned long getSubtotal() const;
    [[nodiscard]] unsigned long getTotal() const;
    [[nodiscard]] unsigned int getAnalysisCompletion() const;
    void fromJson(const std::string &value);
    [[nodiscard]] std::string toJson() const;
    friend void to_json(nlohmann::json &json, const Model &model);
    friend void from_json(const nlohmann::json &json, Model &model);
  private:
    std::vector<Task> m_tasks;
    std::vector<Question> m_questions;
    unsigned int m_buffer;
};

class ModelManager : public Subject, public Observer {
  public:
    ModelManager();
    void update() override;
    void preUpdate() override;
    [[nodiscard]] std::unique_ptr<Model> &getModel();
    [[nodiscard]] bool isDirty() const;
    void undo();
    void redo();
    void clearUndoRedo();
    void markClean();
    [[nodiscard]] bool hasUndo() const;
    [[nodiscard]] bool hasRedo() const;
  private:
    std::stack<Model> m_undo;
    std::stack<Model> m_redo;
    std::unique_ptr<Model> m_current;
    bool m_dirty;
};

#endif
