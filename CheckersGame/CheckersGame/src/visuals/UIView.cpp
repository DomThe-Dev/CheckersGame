#include "UIView.h"

UIView::~UIView()
{
	ImGui::SFML::Shutdown();
}

void UIView::Init(sf::RenderWindow& _window)
{
	ui_size_.x = _window.getSize().x - 800;
	ui_size_.y = _window.getSize().y;
	
	if (!ImGui::SFML::Init(_window))
		__debugbreak();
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
	ImGui::Begin("Debug Window", nullptr, flags_);

	for (const auto& bit : values_)
		bit();

	ImGui::Button("Look at this pretty button");
	ImGui::End();

	ImGui::SFML::Render(_window);
}

void UIView::AddButton(const std::string& _label, std::function<void()> _function)
{
	values_.push_back([_label, _function]()
		{
			if (ImGui::Button(_label.c_str()))
				_function();
		});
}

void UIView::AddWidget(std::function<void()> _function)
{
	values_.push_back(_function);
}

void UIView::WatchFloat(const std::string& _label, float& _value)
{
	values_.push_back([_label, &_value]()
		{
			ImGui::Text("%s: %.5f", _label.c_str(), _value);
		});
}

void UIView::WatchInt(const std::string& _label, int& _value)
{
	values_.push_back([_label, &_value]()
		{
			ImGui::Text("%s: %d", _label.c_str(), _value);
		});
}

void UIView::AddFloatSlider(const std::string& _label, float& _value, const float _min, const float _max)
{
	values_.push_back([_label, &_value, _min, _max]()
		{
			ImGui::SliderFloat(_label.c_str(), &_value, _min, _max);
		});
}

void UIView::AddIntSlider(const std::string& _label, int& _value, const int _min, const int _max)
{
	values_.push_back([_label, &_value, _min, _max]()
		{
			ImGui::SliderInt(_label.c_str(), &_value, _min, _max);
		});
}
