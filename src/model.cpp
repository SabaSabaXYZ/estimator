#include "model.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>

Model::Model(Observer<Model> *observer) : Subject<Model>::Subject(observer) {
  m_tasks = std::vector<Task *>();
  m_questions = std::vector<Question *>();
  m_buffer = 0;
}

Model::~Model() {
  std::for_each(m_tasks.begin(), m_tasks.end(), [](Task *task) { delete task; });
  std::for_each(m_questions.begin(), m_questions.end(), [](Question *question) { delete question; });
  m_tasks.clear();
  m_questions.clear();
  notify(*this);
}

void Model::update(const Task &value) {
  notify(*this);
}

void Model::update(const Question &value) {
  notify(*this);
}

unsigned long Model::getSubtotal() {
  return std::transform_reduce(m_tasks.begin(), m_tasks.end(), 0L, std::plus<unsigned long>(), [](Task *task) { return static_cast<unsigned long>(task->getHours()); });
}

unsigned long Model::getTotal() {
  return std::ceil(getSubtotal() * (1.0 + static_cast<double>(m_buffer) / 100.0));
}

std::vector<Task *> Model::getTasks() {
  return m_tasks;
}

std::vector<Question *> Model::getQuestions() {
  return m_questions;
}

unsigned int Model::getBuffer() {
  return m_buffer;
}

void Model::addTask(Task *task) {
  m_tasks.push_back(task);
  notify(*this);
}

void Model::addQuestion(Question *question) {
  m_questions.push_back(question);
  notify(*this);
}

void Model::setBuffer(unsigned int buffer) {
  m_buffer = buffer;
  notify(*this);
}

Task::Task(Observer<Task> *observer, std::string description, unsigned int hours) : Subject<Task>::Subject(observer) {
  m_description = description;
  m_hours = hours;
}

std::string Task::getDescription() {
  return m_description;
}

unsigned int Task::getHours() {
  return m_hours;
}

void Task::setDescription(std::string description) {
  m_description = description;
  notify(*this);
}

void Task::setHours(unsigned int hours) {
  m_hours = hours;
  notify(*this);
}

Question::Question(Observer<Question> *observer, std::string question, std::string answer) : Subject<Question>::Subject(observer) {
  m_question = question;
  m_answer = answer;
}

std::string Question::getQuestion() {
  return m_question;
}

std::string Question::getAnswer() {
  return m_answer;
}

void Question::setQuestion(std::string question) {
  m_question = question;
  notify(*this);
}

void Question::setAnswer(std::string answer) {
  m_answer = answer;
  notify(*this);
}
