#pragma once
#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <functional>

class UIView
{
public:
	~UIView();
	void Init(sf::RenderWindow& _window);

	void HandleInput(const sf::RenderWindow& _window, const sf::Event& _event);
	void Update(sf::RenderWindow& _window, const sf::Time& _time);
	void Render(sf::RenderWindow& _window);

	void AddButton(const std::string& _label, std::function<void()> _function);
	void AddWidget(std::function<void()> _function);
	void WatchFloat(const std::string& _label, float& _value);
	void WatchInt(const std::string& _label, int& _value);
	void AddFloatSlider(const std::string& _label, float& _value, const float _min, const float _max);
	void AddIntSlider(const std::string& _label, int& _value, const int _min, const int _max);

private:
	sf::Vector2u ui_size_ = { 0, 0 }; // How wide the UI thing is gonna be.
	int ui_pos_ = 0;
	ImGuiWindowFlags flags_ =
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoCollapse | 
		ImGuiWindowFlags_NoTitleBar;

	std::vector<std::function<void()>> values_;
};