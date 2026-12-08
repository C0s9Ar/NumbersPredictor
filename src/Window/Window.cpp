#include "../Widget/Canvas/Canvas.h"
#include "../Widget/Widget.h"
#include "Window.h"
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

// OS-specific helpers, see NativeWindow.cpp
void MinimizeNativeWindow(sf::WindowHandle handle);
void SetupNativeWindow(sf::WindowHandle handle);

Window::Window(const WindowConfig& config) : window_(std::make_shared<sf::RenderWindow>(sf::VideoMode(config.WIDTH, config.HEIGHT), 
											config.TITLE, config.CUSTOM_MENU ? sf::Style::None : sf::Style::Close)) {
	window_->setFramerateLimit(60);
	clear_color_ = config.CLEAR_COLOR;
	if (config.CUSTOM_MENU)
		SetupNativeWindow(window_->getSystemHandle());
}

bool Window::IsOpen() const {
	return window_->isOpen();
}

// Handles every queued event, not one per frame: on Linux a mouse sends hundreds of
// move events per second, so taking one per frame left the UI lagging further and further behind.
// Several moves within one frame are merged into the last one.
void Window::ProcessEvents() {
	sf::Event event;
	sf::Event pending_move{};
	bool has_pending_move = false;

	while (window_->isOpen() && window_->pollEvent(event)) {
		if (event.type == sf::Event::MouseMoved) {
			pending_move = event;
			has_pending_move = true;
			continue;
		}
		if (has_pending_move) {
			DispatchEvent(pending_move);
			has_pending_move = false;
		}
		DispatchEvent(event);
	}
	if (has_pending_move && window_->isOpen())
		DispatchEvent(pending_move);
}

void Window::DispatchEvent(const sf::Event& event) {
	switch (event.type) {
	case sf::Event::Closed:
		Close();
		return;
	case sf::Event::MouseMoved:
		mouse_pos_ = { event.mouseMove.x, event.mouseMove.y };
		break;
	case sf::Event::MouseButtonPressed:
	case sf::Event::MouseButtonReleased:
		mouse_pos_ = { event.mouseButton.x, event.mouseButton.y };
		if (event.mouseButton.button == sf::Mouse::Left)
			left_button_down_ = event.type == sf::Event::MouseButtonPressed;
		break;
	case sf::Event::MouseLeft:
		mouse_pos_ = { -1, -1 };
		break;
	case sf::Event::LostFocus:
		left_button_down_ = false;
		break;
	default:
		break;
	}

	for (const auto& widget : handle_events_widgets_) {
		if (widget)
			widget->HandleEvents(event);
	}
}


void Window::Clear() {
	window_->clear(clear_color_);
}

void Window::DrawObject(const sf::Drawable& drawable) {
	window_->draw(drawable);
}
void Window::DrawWidgets() {
	for (const auto widget : drawable_widgets_) {
		if (widget)
			widget->Draw();
	}
}

void Window::Display() {
	window_->display();
}

// SFML has no "minimize window" call, so it goes through the OS API (see NativeWindow.cpp).
void Window::Minimize() {
	MinimizeNativeWindow(window_->getSystemHandle());
}
