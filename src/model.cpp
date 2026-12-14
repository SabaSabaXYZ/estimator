#include "model.hpp"
#include <cmath>
#include <numeric>

Model::Model() : Subject::Subject(), m_tasks(std::vector<std::unique_ptr<Task>>()), m_questions(std::vector<std::unique_ptr<Question>>()), m_buffer(0) {
}

void Model::update() {
  notify();
}

unsigned long Model::getSubtotal() {
  return std::transform_reduce(m_tasks.begin(), m_tasks.end(), 0L, std::plus<unsigned long>(), [](const std::unique_ptr<Task> &task) { return static_cast<unsigned long>(task->getHours()); });
}

unsigned long Model::getTotal() {
  return std::ceil(getSubtotal() * (1.0 + static_cast<double>(m_buffer) / 100.0));
}

unsigned int Model::getBuffer() {
  return m_buffer;
}

std::vector<std::unique_ptr<Task>> &Model::getTasks() {
  return m_tasks;
}

std::vector<std::unique_ptr<Question>> &Model::getQuestions() {
  return m_questions;
}

void Model::addTask(std::unique_ptr<Task> task) {
  task->subscribe(this);
  m_tasks.push_back(std::move(task));
  notify();
}

void Model::addQuestion(std::unique_ptr<Question> question) {
  question->subscribe(this);
  m_questions.push_back(std::move(question));
  notify();
}

void Model::setBuffer(unsigned int buffer) {
  m_buffer = buffer;
  notify();
}

Task::Task(std::string description, unsigned int hours) : Subject::Subject(), m_description(description), m_hours(hours) {
}

std::string Task::getDescription() {
  return m_description;
}

unsigned int Task::getHours() {
  return m_hours;
}

void Task::setDescription(std::string description) {
  m_description = description;
  notify();
}

void Task::setHours(unsigned int hours) {
  m_hours = hours;
  notify();
}

Question::Question(std::string question, std::string answer) : Subject::Subject(), m_question(question), m_answer(answer) {
}

std::string Question::getQuestion() {
  return m_question;
}

std::string Question::getAnswer() {
  return m_answer;
}

void Question::setQuestion(std::string question) {
  m_question = question;
  notify();
}

void Question::setAnswer(std::string answer) {
  m_answer = answer;
  notify();
}
