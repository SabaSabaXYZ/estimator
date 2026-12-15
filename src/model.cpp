#include "model.hpp"
#include <cmath>
#include <nlohmann/json.hpp>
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

const std::vector<std::unique_ptr<Task>> &Model::getTasks() {
  return m_tasks;
}

const std::vector<std::unique_ptr<Question>> &Model::getQuestions() {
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

void Model::updateDescription(int index, std::string description) {
  std::unique_ptr<Task> &task = m_tasks.at(index);
  task->setDescription(description);
}

void Model::updateHours(int index, int hours) {
  std::unique_ptr<Task> &task = m_tasks.at(index);
  task->setHours(hours);
}

void Model::updateQuestion(int index, std::string question) {
  std::unique_ptr<Question> &currentQuestion = m_questions.at(index);
  currentQuestion->setQuestion(question);
}

void Model::updateAnswer(int index, std::string answer) {
  std::unique_ptr<Question> &currentQuestion = m_questions.at(index);
  currentQuestion->setAnswer(answer);
}

void Model::deleteTask(int index) {
  m_tasks.erase(m_tasks.begin() + index);
  notify();
}

void Model::deleteQuestion(int index) {
  m_questions.erase(m_questions.begin() + index);
  notify();
}

void Model::setBuffer(unsigned int buffer) {
  m_buffer = buffer;
  notify();
}

void Model::reset() {
  m_tasks.clear();
  m_questions.clear();
  m_buffer = 0;
  notify();
}

void Model::fromJson(std::string input) {
  using nlohmann::json;
  notify();
}

std::string Model::toJson() {
  using nlohmann::json;
  return "";
}

std::string Model::toText() {
  return "";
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

void Task::fromJson(std::string input) {
  using nlohmann::json;
}

std::string Task::toJson() {
  using nlohmann::json;
  return "";
}

std::string Task::toText() {
  return "- " + m_description + " → " + std::to_string(m_hours) + "\n";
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

void Question::fromJson(std::string input) {
  using nlohmann::json;
}

std::string Question::toJson() {
  using nlohmann::json;
  return "";
}

std::string Question::toText() {
  return "Q: " + m_question + "\nA: " + m_answer + "\n";
}
