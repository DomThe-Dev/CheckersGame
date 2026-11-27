#include "UIView.h"

UIView::~UIView()
{
	ImGui::SFML::Shutdown();
}

void UIView::Init(sf::RenderWindow& _window)
{
	ui_size_.x = _window.getSize().x - 800;
	ui_size_.y = _window.getSize().y;
	ImGui::SFML::Init(_window);
}

void UIView::HandleInput(const sf::RenderWindow& _window, const sf::Event& _event)
{
	ImGui::SFML::ProcessEvent(_window, _event);
}

void UIView::Update(sf::RenderWindow& _window, const sf::Time& _time)
{
	ImGui::SFML::Update(_window, _time);
}

void UIView::Render(sf::RenderWindow& _window)
{
	// Set to the right of the screen
	ImGui::SetNextWindowPos(ImVec2(800, 0.f), ImGuiCond_Always);
	ImGui::SetNextWindowSize(ui_size_, ImGuiCond_Always);

	// What to render
	ImGui::Begin("Hello, world!", nullptr, flags);
	ImGui::Button("Look at this pretty button");
	ImGui::End();

	ImGui::SFML::Render(_window);
}