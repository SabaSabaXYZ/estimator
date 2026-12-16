#include "model.hpp"
#include <cmath>
#include <numeric>

ModelManager::ModelManager() : Subject::Subject(), m_undo(std::stack<Model>()), m_redo(std::stack<Model>()), m_current(std::make_unique<Model>()) {
  m_current->subscribe(this);
}

void ModelManager::preUpdate() {
  m_undo.push(*m_current);
}

void ModelManager::update() {
  m_redo = {};
  notify();
}

std::unique_ptr<Model> &ModelManager::getModel() {
  return m_current;
}

void ModelManager::undo() {
  if (m_undo.empty()) {
    return;
  }
  m_redo.push(*m_current);
  m_current = std::make_unique<Model>(m_undo.top());
  m_undo.pop();
  notify();
}

void ModelManager::redo() {
  if (m_redo.empty()) {
    return;
  }
  m_undo.push(*m_current);
  m_current = std::make_unique<Model>(m_redo.top());
  m_redo.pop();
  notify();
}

bool ModelManager::hasUndo() {
  return !m_undo.empty();
}

bool ModelManager::hasRedo() {
  return !m_redo.empty();
}

Model::Model() : Subject::Subject(), m_tasks(std::vector<Task>()), m_questions(std::vector<Question>()), m_buffer(0) {
}

void Model::update() {
  notify();
}

void Model::preUpdate() {
  preNotify();
}

unsigned long Model::getSubtotal() const {
  return std::transform_reduce(m_tasks.begin(), m_tasks.end(), 0L, std::plus<unsigned long>(), [](const Task &task) { return static_cast<unsigned long>(task.getHours()); });
}

unsigned long Model::getTotal() const {
  return std::ceil(getSubtotal() * (1.0 + static_cast<double>(m_buffer) / 100.0));
}

unsigned int Model::getBuffer() const {
  return m_buffer;
}

const std::vector<Task> &Model::getTasks() const {
  return m_tasks;
}

const std::vector<Question> &Model::getQuestions() const {
  return m_questions;
}

void Model::addTask(Task task) {
  preNotify();
  task.subscribe(this);
  m_tasks.push_back(task);
  notify();
}

void Model::addQuestion(Question question) {
  preNotify();
  question.subscribe(this);
  m_questions.push_back(question);
  notify();
}

void Model::updateDescription(int index, std::string description) {
  Task &task = m_tasks.at(index);
  task.setDescription(description);
}

void Model::updateHours(int index, int hours) {
  Task &task = m_tasks.at(index);
  task.setHours(hours);
}

void Model::updateQuestion(int index, std::string question) {
  Question &currentQuestion = m_questions.at(index);
  currentQuestion.setQuestion(question);
}

void Model::updateAnswer(int index, std::string answer) {
  Question &currentQuestion = m_questions.at(index);
  currentQuestion.setAnswer(answer);
}

void Model::deleteTask(int index) {
  preNotify();
  m_tasks.erase(m_tasks.begin() + index);
  notify();
}

void Model::deleteQuestion(int index) {
  preNotify();
  m_questions.erase(m_questions.begin() + index);
  notify();
}

void Model::setBuffer(unsigned int buffer) {
  preNotify();
  m_buffer = buffer;
  notify();
}

void Model::reset() {
  preNotify();
  m_tasks.clear();
  m_questions.clear();
  m_buffer = 0;
  notify();
}

template<typename T, typename = std::enable_if<std::is_base_of<Serializable, T>::value>>
const std::string joinAsText(const std::vector<T> &values) {
  std::string result;
  for (char c : values | std::views::transform([](const T &value) { return value.toText(); }) | std::views::join_with(std::string_view("\n"))) {
    result.push_back(c);
  }
  return result;
}

std::string Model::toText() const {
  std::vector<std::string> lines;
  lines.push_back(joinAsText(m_questions));
  lines.push_back(joinAsText(m_tasks));
  lines.push_back("\nSubtotal: " + std::to_string(getSubtotal()));
  lines.push_back("Total: " + std::to_string(getTotal()));
  std::string result;
  for (char c : lines | std::views::filter([](std::string &str) { return !str.empty(); }) | std::views::join_with(std::string_view("\n"))) {
    result.push_back(c);
  }
  return result;
}

void Model::fromJson(const std::string &value) {
  using nlohmann::json;
  preNotify();
  json parsed = json::parse(value);
  parsed.get_to(*this);
  notify();
}

std::string Model::toJson() const {
  nlohmann::json json = *this;
  return json.dump(2);
}

Task::Task(std::string description, unsigned int hours) : Subject::Subject(), m_description(description), m_hours(hours) {
}

Task::Task() : Subject::Subject(), m_description(""), m_hours(0) {
}

std::string Task::getDescription() const {
  return m_description;
}

unsigned int Task::getHours() const {
  return m_hours;
}

void Task::setDescription(std::string description) {
  preNotify();
  m_description = description;
  notify();
}

void Task::setHours(unsigned int hours) {
  preNotify();
  m_hours = hours;
  notify();
}

std::string Task::toText() const {
  return "- " + m_description + " -> " + std::to_string(m_hours);
}

Question::Question(std::string question, std::string answer) : Subject::Subject(), m_question(question), m_answer(answer) {
}

Question::Question() : Subject::Subject(), m_question(""), m_answer("") {
}

std::string Question::getQuestion() const {
  return m_question;
}

std::string Question::getAnswer() const {
  return m_answer;
}

void Question::setQuestion(std::string question) {
  preNotify();
  m_question = question;
  notify();
}

void Question::setAnswer(std::string answer) {
  preNotify();
  m_answer = answer;
  notify();
}

std::string Question::toText() const {
  return "Q: " + m_question + "\nA: " + m_answer + "\n";
}

void to_json(nlohmann::json &json, const Model &model) {
  json = nlohmann::json {
    { "buffer", model.m_buffer },
    { "questionAnswerList", model.m_questions },
    { "estimationItemList", model.m_tasks }
  };
}

void to_json(nlohmann::json &json, const Task &task) {
  json = nlohmann::json {
    { "description", task.m_description },
    { "hours", task.m_hours }
  };
}

void to_json(nlohmann::json &json, const Question &question) {
  json = nlohmann::json {
    { "question", question.m_question },
    { "answer", question.m_answer }
  };
}

void from_json(const nlohmann::json &json, Model &model) {
  json.at("buffer").get_to(model.m_buffer);
  json.at("questionAnswerList").get_to(model.m_questions);
  json.at("estimationItemList").get_to(model.m_tasks);
}

void from_json(const nlohmann::json &json, Task &task) {
  json.at("description").get_to(task.m_description);
  json.at("hours").get_to(task.m_hours);
}

void from_json(const nlohmann::json &json, Question &question) {
  json.at("question").get_to(question.m_question);
  json.at("answer").get_to(question.m_answer);
}
