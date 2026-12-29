#include "model.hpp"
#include <algorithm>
#include <cmath>
#include <numeric>

ModelManager::ModelManager() : Subject::Subject(), m_undo(std::stack<Model>()), m_redo(std::stack<Model>()), m_current(std::make_unique<Model>()), m_dirty(false) {
  m_current->subscribe(this);
}

void ModelManager::preUpdate() {
  m_undo.push(*m_current);
}

void ModelManager::update() {
  m_redo = {};
  m_dirty = true;
  notify();
}

std::unique_ptr<Model> &ModelManager::getModel() {
  return m_current;
}

bool ModelManager::isDirty() const {
  return m_dirty;
}

void ModelManager::undo() {
  if (m_undo.empty()) {
    return;
  }
  m_redo.push(*m_current);
  m_current = std::make_unique<Model>(m_undo.top());
  m_undo.pop();
  m_dirty = true;
  notify();
}

void ModelManager::redo() {
  if (m_redo.empty()) {
    return;
  }
  m_undo.push(*m_current);
  m_current = std::make_unique<Model>(m_redo.top());
  m_redo.pop();
  m_dirty = true;
  notify();
}

void ModelManager::clearUndoRedo() {
  m_undo = {};
  m_redo = {};
  m_dirty = false;
  notify();
}

void ModelManager::markClean() {
  m_dirty = false;
}

bool ModelManager::hasUndo() const {
  return !m_undo.empty();
}

bool ModelManager::hasRedo() const {
  return !m_redo.empty();
}

Model::Model() : Subject::Subject(), m_tasks(std::vector<Task>()), m_questions(std::vector<Question>()), m_buffer(0) {
}

unsigned long Model::getSubtotal() const {
  return std::transform_reduce(m_tasks.begin(), m_tasks.end(), 0L, std::plus<unsigned long>(), [](const Task &task) { return static_cast<unsigned long>(task.getHours()); });
}

unsigned long Model::getTotal() const {
  return std::ceil(getSubtotal() * (1.0 + static_cast<double>(m_buffer) / 100.0));
}

unsigned int Model::getAnalysisCompletion() const {
  if (m_questions.empty()) {
    return 100;
  }
  unsigned int answeredQuestions = std::accumulate(m_questions.begin(), m_questions.end(), 0, [](unsigned int acc, const Question &question) { return acc + (question.getAnswer().empty() ? 0 : 1); });
  return (100 * answeredQuestions) / m_questions.size();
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
  m_tasks.push_back(task);
  notify();
}

void Model::addQuestion(Question question) {
  preNotify();
  m_questions.push_back(question);
  notify();
}

void Model::updateDescription(std::size_t index, std::string description) {
  preNotify();
  Task &task = m_tasks.at(index);
  task.setDescription(description);
  notify();
}

void Model::updateHours(std::size_t index, int hours) {
  preNotify();
  Task &task = m_tasks.at(index);
  task.setHours(hours);
  notify();
}

void Model::updateQuestion(std::size_t index, std::string question) {
  preNotify();
  Question &currentQuestion = m_questions.at(index);
  currentQuestion.setQuestion(question);
  notify();
}

void Model::updateAnswer(std::size_t index, std::string answer) {
  preNotify();
  Question &currentQuestion = m_questions.at(index);
  currentQuestion.setAnswer(answer);
  notify();
}

void Model::deleteTask(std::size_t index) {
  preNotify();
  m_tasks.erase(m_tasks.begin() + index);
  notify();
}

void Model::deleteQuestion(std::size_t index) {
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
  lines.push_back("\nSubtotal: " + std::to_string(getSubtotal()) + " hours");
  lines.push_back("Total: " + std::to_string(getTotal()) + " hours");
  std::string result;
  for (char c : lines | std::views::filter([](std::string &str) { return !str.empty(); }) | std::views::join_with(std::string_view("\n"))) {
    result.push_back(c);
  }
  return result;
}

void Model::fromJson(const std::string &value) {
  using nlohmann::json;
  json parsed = json::parse(value);
  preNotify();
  parsed.get_to(*this);
  notify();
}

std::string Model::toJson() const {
  nlohmann::json json = *this;
  return json.dump(2);
}

template<typename T>
void moveValue(std::vector<T> &vec, std::size_t from, std::size_t to) {
  if (from == to || from >= vec.size() || to >= vec.size()) {
    return;
  }
  if (from < to) {
    std::rotate(vec.begin() + from, vec.begin() + from + 1, vec.begin() + to + 1);
  } else {
    std::rotate(vec.begin() + to, vec.begin() + from, vec.begin() + from + 1);
  }
}

void Model::moveTask(std::size_t from, std::size_t to) {
  preNotify();
  moveValue(m_tasks, from, to);
  notify();
}

void Model::moveQuestion(std::size_t from, std::size_t to) {
  preNotify();
  moveValue(m_questions, from, to);
  notify();
}

Task::Task(std::string description, unsigned int hours) : m_description(description), m_hours(hours) {
}

Task::Task() : m_description(""), m_hours(0) {
}

std::string Task::getDescription() const {
  return m_description;
}

unsigned int Task::getHours() const {
  return m_hours;
}

void Task::setDescription(std::string description) {
  m_description = description;
}

void Task::setHours(unsigned int hours) {
  m_hours = hours;
}

std::string Task::toText() const {
  return "- " + m_description + " -> " + std::to_string(m_hours);
}

Question::Question(std::string question, std::string answer) : m_question(question), m_answer(answer) {
}

Question::Question() : m_question(""), m_answer("") {
}

std::string Question::getQuestion() const {
  return m_question;
}

std::string Question::getAnswer() const {
  return m_answer;
}

void Question::setQuestion(std::string question) {
  m_question = question;
}

void Question::setAnswer(std::string answer) {
  m_answer = answer;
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
  nlohmann::json questionsJson = json.at("questionAnswerList");
  nlohmann::json tasksJson = json.at("estimationItemList");
  for (std::size_t i = 0; i < questionsJson.size(); ++i) {
    questionsJson.at(i)["id"] = i + 1;
  }
  for (std::size_t i = 0; i < tasksJson.size(); ++i) {
    tasksJson.at(i)["id"] = i + 1;
  }
  json["questionAnswerList"] = questionsJson;
  json["estimationItemList"] = tasksJson;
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
