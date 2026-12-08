// OS-specific window calls. Kept in a separate file because windows.h and X11
// define names (Window, None, Status) that clash with this project and SFML.
#include <SFML/Window/WindowHandle.hpp>

#if defined(_WIN32)
#include <windows.h>

void MinimizeNativeWindow(sf::WindowHandle handle) {
	ShowWindow(handle, SW_MINIMIZE);
}
#elif defined(__linux__)
#include <X11/Xlib.h>

void MinimizeNativeWindow(sf::WindowHandle handle) {
	Display* display = XOpenDisplay(nullptr);
	if (!display)
		return;
	XIconifyWindow(display, handle, DefaultScreen(display));
	XFlush(display);
	XCloseDisplay(display);
}
#else
void MinimizeNativeWindow(sf::WindowHandle) {}
#endif
