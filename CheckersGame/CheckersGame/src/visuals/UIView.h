#pragma once
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>

class UIView
{
public:
	~UIView();
	void Init(sf::RenderWindow& _window);

	void HandleInput(const sf::RenderWindow& _window, const sf::Event& _event);
	void Update(sf::RenderWindow& _window, const sf::Time& _time);
	void Render(sf::RenderWindow& _window);

private:
	sf::Vector2u ui_size_ = { 0, 0 }; // How wide the UI thing is gonna be.
	int ui_pos_ = 0.f;
	ImGuiWindowFlags flags =
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoCollapse;
};