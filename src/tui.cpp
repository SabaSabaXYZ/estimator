#include "tui.hpp"

int main(int argc, char **argv) {
  Tui tui;
  tui.initialize();
  return EXIT_SUCCESS;
}

Tui::Tui() : m_manager(std::make_shared<ModelManager>()) {
  initialize();
}

void Tui::initialize() {
  ftxui::ScreenInteractive app = ftxui::ScreenInteractive::Fullscreen();
  app.ForceHandleCtrlC(false);
  app.CaptureMouse();
  app.Loop(drawUi());
}

ftxui::Component Tui::drawUi() {
  using namespace ftxui;
  Component container = Container::Vertical({});
  Component menu = initializeMenu();
  container->Add(menu);
  return container;
}

ftxui::Component Tui::initializeMenu() {
  const std::vector<std::string> menuEntries = { "Estimate", "Analysis", "Summary" };
  return ftxui::Menu({ .entries = menuEntries, .selected = &m_selectedTab });
}
